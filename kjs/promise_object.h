/*
 *  This file is part of the Trinity Desktop Environment (TDE) libraries.
 *
 *  This library is free software; you can redistribute it and/or
 *  modify it under the terms of the GNU Library General Public
 *  License as published by the Free Software Foundation; either
 *  version 2 of the License, or (at your option) any later version.
 */

#ifndef _PROMISE_OBJECT_H_
#define _PROMISE_OBJECT_H_

#include "internal.h"
#include "function_object.h"

namespace KJS {

class PromiseReaction;

class PromiseInstanceImp : public ObjectImp {
public:
  enum State { Pending, Fulfilled, Rejected };

  PromiseInstanceImp(ExecState *exec, const Object &proto);
  virtual ~PromiseInstanceImp();

  void resolve(ExecState *exec, const Value &value);
  void reject(ExecState *exec, const Value &reason);
  Object then(ExecState *exec, const Value &onFulfilled, const Value &onRejected);

  State state() const { return m_state; }
  Value result() const { return m_result; }
  Object promisePrototype() const { return m_promisePrototype; }

  virtual void mark();
  virtual const ClassInfo *classInfo() const { return &info; }
  static const ClassInfo info;

private:
  void settle(ExecState *exec, State state, const Value &value);
  void enqueueReaction(ExecState *exec, const Value &handler,
                       PromiseInstanceImp *child, bool fulfilled);
  void appendReaction(const Value &onFulfilled, const Value &onRejected,
                      PromiseInstanceImp *child);

  State m_state;
  Value m_result;
  Object m_promisePrototype;
  PromiseReaction *m_reactions;
};

class PromiseResolveFunctionImp : public InternalFunctionImp {
public:
  PromiseResolveFunctionImp(ExecState *exec, PromiseInstanceImp *promise,
                            bool reject);
  virtual bool implementsCall() const { return true; }
  virtual Value call(ExecState *exec, Object &thisObj, const List &args);
  virtual void mark();

private:
  PromiseInstanceImp *m_promise;
  bool m_reject;
};

class PromisePrototypeImp : public ObjectImp {
public:
  PromisePrototypeImp(ExecState *exec, ObjectPrototypeImp *objProto,
                      FunctionPrototypeImp *funcProto);
  virtual const ClassInfo *classInfo() const { return &info; }
  static const ClassInfo info;
};

class PromiseProtoFuncImp : public InternalFunctionImp {
public:
  enum Id { Then, Catch };

  PromiseProtoFuncImp(FunctionPrototypeImp *funcProto, Id id, int length);
  virtual bool implementsCall() const { return true; }
  virtual Value call(ExecState *exec, Object &thisObj, const List &args);

private:
  Id m_id;
};

class PromiseObjectImp : public InternalFunctionImp {
public:
  PromiseObjectImp(ExecState *exec, FunctionPrototypeImp *funcProto,
                   PromisePrototypeImp *promiseProto);

  virtual bool implementsConstruct() const { return true; }
  virtual bool implementsCall() const { return true; }
  virtual Value call(ExecState *exec, Object &thisObj, const List &args);
  virtual Object construct(ExecState *exec, const List &args);

private:
  PromisePrototypeImp *m_promiseProto;
};

class PromiseObjectFuncImp : public InternalFunctionImp {
public:
  enum Id { Resolve, Reject };

  PromiseObjectFuncImp(FunctionPrototypeImp *funcProto, Id id,
                       PromisePrototypeImp *promiseProto);
  virtual bool implementsCall() const { return true; }
  virtual Value call(ExecState *exec, Object &thisObj, const List &args);
  virtual void mark();

private:
  Id m_id;
  PromisePrototypeImp *m_promiseProto;
};

} // namespace KJS

#endif
