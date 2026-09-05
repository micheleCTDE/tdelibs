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

#ifndef _JSON_OBJECT_H_
#define _JSON_OBJECT_H_

#include "function.h"
#include "object.h"

namespace KJS {

  class JSONObjectImp : public ObjectImp {
  public:
    JSONObjectImp(ExecState *exec, ObjectPrototypeImp *objProto,
                  FunctionPrototypeImp *funcProto);
    virtual const ClassInfo *classInfo() const { return &info; }
    static const ClassInfo info;
  };

  class JSONFuncImp : public InternalFunctionImp {
  public:
    enum { Parse, Stringify };

    JSONFuncImp(FunctionPrototypeImp *funcProto, int id, int length,
                const Identifier &name);
    virtual bool implementsCall() const { return true; }
    virtual Value call(ExecState *exec, Object &thisObj, const List &args);

  private:
    int m_id;
  };

} // namespace KJS

#endif
