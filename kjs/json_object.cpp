/*
 *  This file is part of the KDE libraries
 *
 *  JSON support for KJS.
 *
 *  This library is free software; you can redistribute it and/or
 *  modify it under the terms of the GNU Library General Public
 *  License as published by the Free Software Foundation; either
 *  version 2 of the License, or (at your option) any later version.
 */

#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#include <tqptrlist.h>
#include <vector>

#include "array_instance.h"
#include "array_object.h"
#include "bool_object.h"
#include "error_object.h"
#include "function_object.h"
#include "interpreter.h"
#include "internal.h"
#include "json_object.h"
#include "list.h"
#include "operations.h"
#include "number_object.h"
#include "reference_list.h"
#include "string_object.h"
#include "value.h"

using namespace KJS;

const ClassInfo JSONObjectImp::info = { "JSON", 0, 0, 0 };

namespace {

static Value syntaxError(ExecState *exec, const char *message)
{
  Object err = Error::create(exec, SyntaxError, message);
  exec->setException(err);
  return err;
}

static Value typeError(ExecState *exec, const char *message)
{
  Object err = Error::create(exec, TypeError, message);
  exec->setException(err);
  return err;
}

static bool isJSONWhiteSpace(unsigned short c)
{
  return c == 0x20 || c == 0x09 || c == 0x0a || c == 0x0d;
}

static UString singleCharacter(unsigned short c)
{
  UChar ch(c);
  return UString(&ch, 1);
}

static int hexValue(unsigned short c)
{
  if (c >= '0' && c <= '9') return c - '0';
  if (c >= 'a' && c <= 'f') return c - 'a' + 10;
  if (c >= 'A' && c <= 'F') return c - 'A' + 10;
  return -1;
}

class JSONParser
{
public:
  JSONParser(ExecState *exec, const UString& source)
    : m_exec(exec), m_source(source), m_pos(0), m_failed(false)
  {
  }

  Value parse()
  {
    skipWhiteSpace();
    Value result = parseValue();
    if (m_failed)
      return m_error;
    skipWhiteSpace();
    if (m_pos != m_source.size())
      return fail("Unexpected characters after JSON value");
    return result;
  }

private:
  void skipWhiteSpace()
  {
    while (m_pos < m_source.size() && isJSONWhiteSpace(m_source[m_pos].unicode()))
      ++m_pos;
  }

  Value fail(const char *message)
  {
    if (!m_failed) {
      m_failed = true;
      m_error = syntaxError(m_exec, message);
    }
    return m_error;
  }

  bool consume(const char *literal)
  {
    int start = m_pos;
    for (const char *p = literal; *p; ++p, ++m_pos) {
      if (m_pos >= m_source.size() || m_source[m_pos].unicode() != (unsigned char)*p) {
        m_pos = start;
        return false;
      }
    }
    return true;
  }

  Value parseValue()
  {
    skipWhiteSpace();
    if (m_pos >= m_source.size())
      return fail("Unexpected end of JSON input");

    unsigned short c = m_source[m_pos].unicode();
    if (c == '"')
      return String(parseString());
    if (c == '{')
      return parseObject();
    if (c == '[')
      return parseArray();
    if (c == 't' && consume("true"))
      return Boolean(true);
    if (c == 'f' && consume("false"))
      return Boolean(false);
    if (c == 'n' && consume("null"))
      return Null();
    if (c == '-' || (c >= '0' && c <= '9'))
      return parseNumber();

    return fail("Invalid JSON value");
  }

  UString parseString()
  {
    UString out;
    if (m_source[m_pos].unicode() != '"') {
      fail("Expected JSON string");
      return out;
    }
    ++m_pos;

    while (m_pos < m_source.size()) {
      unsigned short c = m_source[m_pos++].unicode();
      if (c == '"')
        return out;
      if (c < 0x20) {
        fail("Unescaped control character in JSON string");
        return UString();
      }
      if (c != '\\') {
        out += singleCharacter(c);
        continue;
      }

      if (m_pos >= m_source.size()) {
        fail("Invalid escape sequence in JSON string");
        return UString();
      }

      unsigned short e = m_source[m_pos++].unicode();
      switch (e) {
      case '"': out += UString('"'); break;
      case '\\': out += UString('\\'); break;
      case '/': out += UString('/'); break;
      case 'b': out += singleCharacter(0x08); break;
      case 'f': out += singleCharacter(0x0c); break;
      case 'n': out += UString('\n'); break;
      case 'r': out += UString('\r'); break;
      case 't': out += UString('\t'); break;
      case 'u': {
        if (m_pos + 4 > m_source.size()) {
          fail("Incomplete Unicode escape in JSON string");
          return UString();
        }
        int value = 0;
        for (int i = 0; i < 4; ++i) {
          int h = hexValue(m_source[m_pos++].unicode());
          if (h < 0) {
            fail("Invalid Unicode escape in JSON string");
            return UString();
          }
          value = (value << 4) | h;
        }
        out += singleCharacter((unsigned short)value);
        break;
      }
      default:
        fail("Invalid escape sequence in JSON string");
        return UString();
      }
    }

    fail("Unterminated JSON string");
    return UString();
  }

  Value parseNumber()
  {
    int start = m_pos;

    if (m_source[m_pos].unicode() == '-')
      ++m_pos;
    if (m_pos >= m_source.size())
      return fail("Invalid JSON number");

    if (m_source[m_pos].unicode() == '0') {
      ++m_pos;
      if (m_pos < m_source.size() && m_source[m_pos].unicode() >= '0' && m_source[m_pos].unicode() <= '9')
        return fail("Leading zero in JSON number");
    } else if (m_source[m_pos].unicode() >= '1' && m_source[m_pos].unicode() <= '9') {
      while (m_pos < m_source.size() && m_source[m_pos].unicode() >= '0' && m_source[m_pos].unicode() <= '9')
        ++m_pos;
    } else {
      return fail("Invalid JSON number");
    }

    if (m_pos < m_source.size() && m_source[m_pos].unicode() == '.') {
      ++m_pos;
      if (m_pos >= m_source.size() || m_source[m_pos].unicode() < '0' || m_source[m_pos].unicode() > '9')
        return fail("Invalid JSON fraction");
      while (m_pos < m_source.size() && m_source[m_pos].unicode() >= '0' && m_source[m_pos].unicode() <= '9')
        ++m_pos;
    }

    if (m_pos < m_source.size() && (m_source[m_pos].unicode() == 'e' || m_source[m_pos].unicode() == 'E')) {
      ++m_pos;
      if (m_pos < m_source.size() && (m_source[m_pos].unicode() == '+' || m_source[m_pos].unicode() == '-'))
        ++m_pos;
      if (m_pos >= m_source.size() || m_source[m_pos].unicode() < '0' || m_source[m_pos].unicode() > '9')
        return fail("Invalid JSON exponent");
      while (m_pos < m_source.size() && m_source[m_pos].unicode() >= '0' && m_source[m_pos].unicode() <= '9')
        ++m_pos;
    }

    UString token = m_source.substr(start, m_pos - start);
    const char *ascii = token.ascii();
    double number = strtod(ascii, 0);
    return Number(number);
  }

  Value parseArray()
  {
    ++m_pos;
    Object array = Object::dynamicCast(m_exec->lexicalInterpreter()->builtinArray().construct(m_exec, List::empty()));
    unsigned index = 0;

    skipWhiteSpace();
    if (m_pos < m_source.size() && m_source[m_pos].unicode() == ']') {
      ++m_pos;
      return array;
    }

    while (!m_failed) {
      Value value = parseValue();
      if (m_failed)
        return m_error;
      array.put(m_exec, index++, value);

      skipWhiteSpace();
      if (m_pos >= m_source.size())
        return fail("Unterminated JSON array");
      unsigned short c = m_source[m_pos++].unicode();
      if (c == ']')
        return array;
      if (c != ',')
        return fail("Expected comma in JSON array");
      skipWhiteSpace();
      if (m_pos < m_source.size() && m_source[m_pos].unicode() == ']')
        return fail("Trailing comma in JSON array");
    }

    return m_error;
  }

  Value parseObject()
  {
    ++m_pos;
    Object object(new ObjectImp(m_exec->lexicalInterpreter()->builtinObjectPrototype().imp()));

    skipWhiteSpace();
    if (m_pos < m_source.size() && m_source[m_pos].unicode() == '}') {
      ++m_pos;
      return object;
    }

    while (!m_failed) {
      skipWhiteSpace();
      if (m_pos >= m_source.size() || m_source[m_pos].unicode() != '"')
        return fail("Expected property name in JSON object");
      UString name = parseString();
      if (m_failed)
        return m_error;

      skipWhiteSpace();
      if (m_pos >= m_source.size() || m_source[m_pos].unicode() != ':')
        return fail("Expected colon in JSON object");
      ++m_pos;

      Value value = parseValue();
      if (m_failed)
        return m_error;
      object.put(m_exec, Identifier(name), value);

      skipWhiteSpace();
      if (m_pos >= m_source.size())
        return fail("Unterminated JSON object");
      unsigned short c = m_source[m_pos++].unicode();
      if (c == '}')
        return object;
      if (c != ',')
        return fail("Expected comma in JSON object");
      skipWhiteSpace();
      if (m_pos < m_source.size() && m_source[m_pos].unicode() == '}')
        return fail("Trailing comma in JSON object");
    }

    return m_error;
  }

  ExecState *m_exec;
  UString m_source;
  int m_pos;
  bool m_failed;
  Value m_error;
};

static Value applyReviver(ExecState *exec, Object holder, const Identifier& name, Object reviver)
{
  Value value = holder.get(exec, name);
  if (exec->hadException())
    return exec->exception();

  if (value.type() == ObjectType) {
    Object object = Object::dynamicCast(value);
    if (object.inherits(&ArrayInstanceImp::info)) {
      unsigned length = object.get(exec, lengthPropertyName).toUInt32(exec);
      for (unsigned i = 0; i < length; ++i) {
        Identifier key = Identifier::from(i);
        Value replacement = applyReviver(exec, object, key, reviver);
        if (exec->hadException())
          return replacement;
        if (replacement.type() == UndefinedType)
          object.deleteProperty(exec, key);
        else
          object.put(exec, key, replacement);
      }
    } else {
      ReferenceList properties = object.propList(exec, false);
      for (ReferenceListIterator it = properties.begin(); it != properties.end(); it++) {
        Identifier key = it->getPropertyName(exec);
        Value replacement = applyReviver(exec, object, key, reviver);
        if (exec->hadException())
          return replacement;
        if (replacement.type() == UndefinedType)
          object.deleteProperty(exec, key);
        else
          object.put(exec, key, replacement);
      }
    }
  }

  List args;
  args.append(String(name.ustring()));
  args.append(value);
  Object thisObj = holder;
  return reviver.call(exec, thisObj, args);
}

static UString quoteJSONString(const UString& value)
{
  static const char hex[] = "0123456789abcdef";
  UString out("\"");

  for (int i = 0; i < value.size(); ++i) {
    unsigned short c = value[i].unicode();
    switch (c) {
    case '"': out += UString("\\\""); break;
    case '\\': out += UString("\\\\"); break;
    case 0x08: out += UString("\\b"); break;
    case 0x0c: out += UString("\\f"); break;
    case 0x0a: out += UString("\\n"); break;
    case 0x0d: out += UString("\\r"); break;
    case 0x09: out += UString("\\t"); break;
    default:
      if (c < 0x20) {
        char escape[7];
        escape[0] = '\\'; escape[1] = 'u';
        escape[2] = hex[(c >> 12) & 0xf];
        escape[3] = hex[(c >> 8) & 0xf];
        escape[4] = hex[(c >> 4) & 0xf];
        escape[5] = hex[c & 0xf];
        escape[6] = 0;
        out += UString(escape);
      } else {
        out += singleCharacter(c);
      }
      break;
    }
  }

  out += UString("\"");
  return out;
}

class JSONStringifier
{
public:
  JSONStringifier(ExecState *exec, const Value& replacer, const Value& space)
    : m_exec(exec), m_replacerFunction(), m_gap(), m_indent()
  {
    m_stack.setAutoDelete(false);
    if (replacer.type() == ObjectType) {
      Object replacerObject = Object::dynamicCast(replacer);
      if (replacerObject.implementsCall())
        m_replacerFunction = replacerObject;
      else if (replacerObject.inherits(&ArrayInstanceImp::info))
        buildPropertyList(replacerObject);
    }

    if (space.type() == NumberType) {
      int count = space.toInt32(exec);
      if (count < 0) count = 0;
      if (count > 10) count = 10;
      for (int i = 0; i < count; ++i)
        m_gap += UString(' ');
    } else if (space.type() == StringType) {
      UString s = space.toString(exec);
      m_gap = s.substr(0, s.size() > 10 ? 10 : s.size());
    }
  }

  Value stringify(const Value& value)
  {
    Object wrapper(new ObjectImp(m_exec->lexicalInterpreter()->builtinObjectPrototype().imp()));
    wrapper.put(m_exec, Identifier(""), value);
    bool produced = false;
    UString result = str(wrapper, Identifier(""), produced);
    if (m_exec->hadException())
      return m_exec->exception();
    return produced ? Value(String(result)) : Value(Undefined());
  }

private:
  void buildPropertyList(Object replacer)
  {
    unsigned length = replacer.get(m_exec, lengthPropertyName).toUInt32(m_exec);
    for (unsigned i = 0; i < length; ++i) {
      Value item = replacer.get(m_exec, i);
      UString key;
      bool use = false;
      if (item.type() == StringType || item.type() == NumberType) {
        key = item.toString(m_exec);
        use = true;
      } else if (item.type() == ObjectType) {
        Object itemObject = Object::dynamicCast(item);
        if (itemObject.inherits(&StringInstanceImp::info) ||
            itemObject.inherits(&NumberInstanceImp::info)) {
          key = itemObject.internalValue().toString(m_exec);
          use = true;
        }
      }
      if (use) {
        bool duplicate = false;
        for (std::vector<UString>::const_iterator it = m_propertyList.begin(); it != m_propertyList.end(); ++it) {
          if (*it == key) {
            duplicate = true;
            break;
          }
        }
        if (!duplicate)
          m_propertyList.push_back(key);
      }
    }
  }

  bool push(Object object)
  {
    for (ObjectImp *p = m_stack.first(); p; p = m_stack.next()) {
      if (p == object.imp()) {
        typeError(m_exec, "Converting circular structure to JSON");
        return false;
      }
    }
    m_stack.append(object.imp());
    return true;
  }

  void pop()
  {
    m_stack.removeLast();
  }

  UString str(Object holder, const Identifier& key, bool& produced)
  {
    produced = false;
    Value value = holder.get(m_exec, key);
    if (m_exec->hadException())
      return UString();

    if (value.type() == ObjectType) {
      Object object = Object::dynamicCast(value);
      Value toJSONValue = object.get(m_exec, Identifier("toJSON"));
      if (toJSONValue.type() == ObjectType) {
        Object toJSON = Object::dynamicCast(toJSONValue);
        if (toJSON.implementsCall()) {
          List args;
          args.append(String(key.ustring()));
          Object thisObj = object;
          value = toJSON.call(m_exec, thisObj, args);
          if (m_exec->hadException())
            return UString();
        }
      }
    }

    if (m_replacerFunction.isValid()) {
      List args;
      args.append(String(key.ustring()));
      args.append(value);
      Object thisObj = holder;
      value = m_replacerFunction.call(m_exec, thisObj, args);
      if (m_exec->hadException())
        return UString();
    }

    if (value.type() == ObjectType) {
      Object object = Object::dynamicCast(value);
      if (object.inherits(&NumberInstanceImp::info) ||
          object.inherits(&StringInstanceImp::info) ||
          object.inherits(&BooleanInstanceImp::info))
        value = object.internalValue();
    }

    switch (value.type()) {
    case NullType:
      produced = true;
      return UString("null");
    case BooleanType:
      produced = true;
      return value.toBoolean(m_exec) ? UString("true") : UString("false");
    case StringType:
      produced = true;
      return quoteJSONString(value.toString(m_exec));
    case NumberType: {
      double d = value.toNumber(m_exec);
      produced = true;
      if (KJS::isNaN(d) || KJS::isInf(d))
        return UString("null");
      return value.toString(m_exec);
    }
    case ObjectType: {
      Object object = Object::dynamicCast(value);
      if (object.implementsCall())
        return UString();
      produced = true;
      return object.inherits(&ArrayInstanceImp::info) ? ja(object) : jo(object);
    }
    case UndefinedType:
    case UnspecifiedType:
    default:
      return UString();
    }
  }

  UString ja(Object array)
  {
    if (!push(array))
      return UString();

    UString stepback = m_indent;
    m_indent += m_gap;
    UString partial;
    unsigned length = array.get(m_exec, lengthPropertyName).toUInt32(m_exec);

    for (unsigned i = 0; i < length; ++i) {
      bool produced = false;
      UString item = str(array, Identifier::from(i), produced);
      if (m_exec->hadException()) {
        pop();
        return UString();
      }
      if (!produced)
        item = UString("null");

      if (i)
        partial += m_gap.isEmpty() ? UString(",") : UString(",\n") + m_indent;
      else if (!m_gap.isEmpty())
        partial += UString("\n") + m_indent;
      partial += item;
    }

    UString result;
    if (!length)
      result = UString("[]");
    else if (m_gap.isEmpty())
      result = UString("[") + partial + UString("]");
    else
      result = UString("[") + partial + UString("\n") + stepback + UString("]");

    m_indent = stepback;
    pop();
    return result;
  }

  UString jo(Object object)
  {
    if (!push(object))
      return UString();

    UString stepback = m_indent;
    m_indent += m_gap;
    UString partial;
    unsigned count = 0;

    if (!m_propertyList.empty()) {
      for (std::vector<UString>::const_iterator it = m_propertyList.begin(); it != m_propertyList.end(); ++it) {
        Identifier key(*it);
        bool produced = false;
        UString value = str(object, key, produced);
        if (m_exec->hadException()) {
          pop();
          return UString();
        }
        if (!produced)
          continue;
        if (count++)
          partial += m_gap.isEmpty() ? UString(",") : UString(",\n") + m_indent;
        else if (!m_gap.isEmpty())
          partial += UString("\n") + m_indent;
        partial += quoteJSONString(key.ustring());
        partial += m_gap.isEmpty() ? UString(":") : UString(": ");
        partial += value;
      }
    } else {
      ReferenceList properties = object.propList(m_exec, false);
      for (ReferenceListIterator it = properties.begin(); it != properties.end(); it++) {
        Identifier key = it->getPropertyName(m_exec);
        bool produced = false;
        UString value = str(object, key, produced);
        if (m_exec->hadException()) {
          pop();
          return UString();
        }
        if (!produced)
          continue;
        if (count++)
          partial += m_gap.isEmpty() ? UString(",") : UString(",\n") + m_indent;
        else if (!m_gap.isEmpty())
          partial += UString("\n") + m_indent;
        partial += quoteJSONString(key.ustring());
        partial += m_gap.isEmpty() ? UString(":") : UString(": ");
        partial += value;
      }
    }

    UString result;
    if (!count)
      result = UString("{}");
    else if (m_gap.isEmpty())
      result = UString("{") + partial + UString("}");
    else
      result = UString("{") + partial + UString("\n") + stepback + UString("}");

    m_indent = stepback;
    pop();
    return result;
  }

  ExecState *m_exec;
  Object m_replacerFunction;
  std::vector<UString> m_propertyList;
  UString m_gap;
  UString m_indent;
  TQPtrList<ObjectImp> m_stack;
};

} // anonymous namespace

JSONObjectImp::JSONObjectImp(ExecState *exec, ObjectPrototypeImp *objProto,
                             FunctionPrototypeImp *funcProto)
  : ObjectImp(objProto)
{
  putDirect(Identifier("parse"),
            new JSONFuncImp(funcProto, JSONFuncImp::Parse, 2, Identifier("parse")),
            DontEnum);
  putDirect(Identifier("stringify"),
            new JSONFuncImp(funcProto, JSONFuncImp::Stringify, 3, Identifier("stringify")),
            DontEnum);
}

JSONFuncImp::JSONFuncImp(FunctionPrototypeImp *funcProto, int id, int length,
                         const Identifier &name)
  : InternalFunctionImp(funcProto), m_id(id)
{
  Value protect(this);
  putDirect(lengthPropertyName, NumberImp::create(length), DontDelete|ReadOnly|DontEnum);
  putDirect(namePropertyName, new StringImp(name.ustring()), DontDelete|ReadOnly|DontEnum);
}

Value JSONFuncImp::call(ExecState *exec, Object &/*thisObj*/, const List &args)
{
  if (m_id == Parse) {
    UString source = args[0].toString(exec);
    if (exec->hadException())
      return exec->exception();

    JSONParser parser(exec, source);
    Value result = parser.parse();
    if (exec->hadException())
      return result;

    Value reviverValue = args[1];
    if (reviverValue.type() == ObjectType) {
      Object reviver = Object::dynamicCast(reviverValue);
      if (reviver.implementsCall()) {
        Object holder(new ObjectImp(exec->lexicalInterpreter()->builtinObjectPrototype().imp()));
        holder.put(exec, Identifier(""), result);
        return applyReviver(exec, holder, Identifier(""), reviver);
      }
    }

    return result;
  }

  JSONStringifier stringifier(exec, args[1], args[2]);
  return stringifier.stringify(args[0]);
}
