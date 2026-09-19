/*
 *  This file is part of the Trinity Desktop Environment (TDE) libraries.
 *
 *  This library is free software; you can redistribute it and/or
 *  modify it under the terms of the GNU Library General Public
 *  License as published by the Free Software Foundation; either
 *  version 2 of the License, or (at your option) any later version.
 */

#include "promise_object.h"
#include "error_object.h"

using namespace KJS;

namespace KJS {

class PromiseReaction {
public:
  PromiseReaction(const Value &fulfilled, const Value &rejected,
                  PromiseInstanceImp *nextPromise)
    : onFulfilled(fulfilled), onRejected(rejected), child(nextPromise), next(0)
  {
  }

  Value onFulfilled;
  Value onRejected;
  PromiseInstanceImp *child;
  PromiseReaction *next;
};

} // namespace KJS

const ClassInfo PromiseInstanceImp::info = { "Promise", 0, 0, 0 };
const ClassInfo PromisePrototypeImp::info = { "Promise", 0, 0, 0 };

static Value callableOrInvalid(const Value &value)
{
  if (!value.isA(ObjectType))
    return Value();

  Object object = Object::dynamicCast(value);
  if (!object.implementsCall())
    return Value();

  return object;
}

PromiseInstanceImp::PromiseInstanceImp(ExecState * /*exec*/, const Object &proto)
  : ObjectImp(proto), m_state(Pending), m_resolved(false), m_result(Undefined()),
    m_promisePrototype(proto), m_reactions(0)
{
}

PromiseInstanceImp::~PromiseInstanceImp()
{
  while (m_reactions) {
    PromiseReaction *reaction = m_reactions;
    m_reactions = reaction->next;
    delete reaction;
  }
}

void PromiseInstanceImp::mark()
{
  ObjectImp::mark();

  if (m_result.isValid() && m_result.imp() && !m_result.imp()->marked())
    m_result.imp()->mark();
  if (m_promisePrototype.isValid() && m_promisePrototype.imp() &&
      !m_promisePrototype.imp()->marked())
    m_promisePrototype.imp()->mark();

  for (PromiseReaction *reaction = m_reactions; reaction; reaction = reaction->next) {
    if (reaction->onFulfilled.isValid() && reaction->onFulfilled.imp() &&
        !reaction->onFulfilled.imp()->marked())
      reaction->onFulfilled.imp()->mark();
    if (reaction->onRejected.isValid() && reaction->onRejected.imp() &&
        !reaction->onRejected.imp()->marked())
      reaction->onRejected.imp()->mark();
    if (reaction->child && !reaction->child->marked())
      reaction->child->mark();
  }
}

void PromiseInstanceImp::appendReaction(const Value &onFulfilled,
                                        const Value &onRejected,
                                        PromiseInstanceImp *child)
{
  PromiseReaction *reaction = new PromiseReaction(onFulfilled, onRejected, child);
  if (!m_reactions) {
    m_reactions = reaction;
    return;
  }

  PromiseReaction *tail = m_reactions;
  while (tail->next)
    tail = tail->next;
  tail->next = reaction;
}

void PromiseInstanceImp::enqueueReaction(ExecState *exec, const Value &handler,
                                         PromiseInstanceImp *child,
                                         bool fulfilled)
{
  exec->dynamicInterpreter()->imp()->enqueuePromiseJob(handler, m_result,
                                                        child, fulfilled);
}

void PromiseInstanceImp::settle(ExecState *exec, State state, const Value &value)
{
  if (m_state != Pending)
    return;

  m_resolved = true;
  m_state = state;
  m_result = value;

  PromiseReaction *reaction = m_reactions;
  m_reactions = 0;
  while (reaction) {
    PromiseReaction *next = reaction->next;
    Value handler = state == Fulfilled ? reaction->onFulfilled : reaction->onRejected;
    enqueueReaction(exec, handler, reaction->child, state == Fulfilled);
    delete reaction;
    reaction = next;
  }
}

void PromiseInstanceImp::resolve(ExecState *exec, const Value &value)
{
  if (m_resolved || m_state != Pending)
    return;

  m_resolved = true;
  resolveValue(exec, value);
}

void PromiseInstanceImp::reject(ExecState *exec, const Value &reason)
{
  if (m_resolved || m_state != Pending)
    return;

  m_resolved = true;
  settle(exec, Rejected, reason);
}

void PromiseInstanceImp::resolveFromThenable(ExecState *exec, const Value &value)
{
  if (m_state != Pending)
    return;

  resolveValue(exec, value);
}

void PromiseInstanceImp::rejectFromThenable(ExecState *exec, const Value &reason)
{
  if (m_state != Pending)
    return;

  settle(exec, Rejected, reason);
}

void PromiseInstanceImp::resolveValue(ExecState *exec, const Value &value)
{
  if (m_state != Pending)
    return;

  if (value.isA(ObjectType)) {
    Object object = Object::dynamicCast(value);
    if (object.imp() == this) {
      reject(exec, Error::create(exec, TypeError,
             "A promise cannot be resolved with itself."));
      return;
    }

    if (object.inherits(&PromiseInstanceImp::info)) {
      PromiseInstanceImp *other = static_cast<PromiseInstanceImp *>(object.imp());
      if (other->state() == Pending) {
        PromiseInstanceImp *target = this;
        other->appendReaction(Value(), Value(), target);
      }
      else if (other->state() == Fulfilled) {
        settle(exec, Fulfilled, other->result());
      }
      else {
        settle(exec, Rejected, other->result());
      }
      return;
    }

    Value thenValue = object.get(exec, Identifier("then"));
    if (exec->hadException()) {
      Value exception = exec->exception();
      exec->clearException();
      settle(exec, Rejected, exception);
      return;
    }

    Object thenObject = Object::dynamicCast(thenValue);
    if (thenObject.isValid() && thenObject.implementsCall()) {
      PromiseResolutionState *state = new PromiseResolutionState();
      Object resolve(new PromiseResolveFunctionImp(exec, this, state, false, true));
      Object reject(new PromiseResolveFunctionImp(exec, this, state, true, true));
      exec->dynamicInterpreter()->imp()->enqueuePromiseThenableJob(value, thenValue,
                                                                    resolve, reject);
      return;
    }
  }

  settle(exec, Fulfilled, value);
}

Object PromiseInstanceImp::then(ExecState *exec, const Value &onFulfilled,
                                const Value &onRejected)
{
  PromiseInstanceImp *child = new PromiseInstanceImp(exec, m_promisePrototype);
  Object childObject(child);

  Value fulfilledHandler = callableOrInvalid(onFulfilled);
  Value rejectedHandler = callableOrInvalid(onRejected);

  if (m_state == Pending) {
    appendReaction(fulfilledHandler, rejectedHandler, child);
  }
  else {
    Value handler = m_state == Fulfilled ? fulfilledHandler : rejectedHandler;
    enqueueReaction(exec, handler, child, m_state == Fulfilled);
  }

  return childObject;
}

PromiseResolveFunctionImp::PromiseResolveFunctionImp(ExecState *exec,
                                                     PromiseInstanceImp *promise,
                                                     PromiseResolutionState *state,
                                                     bool reject, bool fromThenable)
  : InternalFunctionImp(exec), m_promise(promise), m_state(state),
    m_reject(reject), m_fromThenable(fromThenable)
{
  m_state->ref();
  putDirect(lengthPropertyName, NumberImp::one(), ReadOnly|DontDelete|DontEnum);
}

PromiseResolveFunctionImp::~PromiseResolveFunctionImp()
{
  m_state->deref();
}

Value PromiseResolveFunctionImp::call(ExecState *exec, Object & /*thisObj*/,
                                      const List &args)
{
  Value value = args.size() ? args[0] : Undefined();
  if (m_state->alreadyResolved)
    return Undefined();

  m_state->alreadyResolved = true;
  if (m_reject) {
    if (m_fromThenable)
      m_promise->rejectFromThenable(exec, value);
    else
      m_promise->reject(exec, value);
  }
  else {
    if (m_fromThenable)
      m_promise->resolveFromThenable(exec, value);
    else
      m_promise->resolve(exec, value);
  }
  return Undefined();
}

void PromiseResolveFunctionImp::mark()
{
  InternalFunctionImp::mark();
  if (m_promise && !m_promise->marked())
    m_promise->mark();
}

PromisePrototypeImp::PromisePrototypeImp(ExecState * /*exec*/,
                                         ObjectPrototypeImp *objProto,
                                         FunctionPrototypeImp *funcProto)
  : ObjectImp(objProto)
{
  putDirect("then", new PromiseProtoFuncImp(funcProto, PromiseProtoFuncImp::Then, 2),
            DontEnum);
  putDirect("catch", new PromiseProtoFuncImp(funcProto, PromiseProtoFuncImp::Catch, 1),
            DontEnum);
}

PromiseProtoFuncImp::PromiseProtoFuncImp(FunctionPrototypeImp *funcProto,
                                         Id id, int length)
  : InternalFunctionImp(funcProto), m_id(id)
{
  putDirect(lengthPropertyName, length, ReadOnly|DontDelete|DontEnum);
}

Value PromiseProtoFuncImp::call(ExecState *exec, Object &thisObj,
                                const List &args)
{
  if (!thisObj.inherits(&PromiseInstanceImp::info)) {
    Object err = Error::create(exec, TypeError,
                               "Promise method called on incompatible object.");
    exec->setException(err);
    return err;
  }

  PromiseInstanceImp *promise = static_cast<PromiseInstanceImp *>(thisObj.imp());
  if (m_id == Catch)
    return promise->then(exec, Undefined(), args.size() ? args[0] : Undefined());

  return promise->then(exec,
                       args.size() > 0 ? args[0] : Undefined(),
                       args.size() > 1 ? args[1] : Undefined());
}

PromiseObjectImp::PromiseObjectImp(ExecState *exec,
                                   FunctionPrototypeImp *funcProto,
                                   PromisePrototypeImp *promiseProto)
  : InternalFunctionImp(funcProto), m_promiseProto(promiseProto)
{
  putDirect(prototypePropertyName, promiseProto, DontEnum|DontDelete|ReadOnly);
  putDirect(lengthPropertyName, NumberImp::one(), ReadOnly|DontDelete|DontEnum);
  putDirect("resolve", new PromiseObjectFuncImp(funcProto, PromiseObjectFuncImp::Resolve,
                                                promiseProto), DontEnum);
  putDirect("reject", new PromiseObjectFuncImp(funcProto, PromiseObjectFuncImp::Reject,
                                               promiseProto), DontEnum);
}

Value PromiseObjectImp::call(ExecState *exec, Object & /*thisObj*/,
                             const List & /*args*/)
{
  Object err = Error::create(exec, TypeError,
                             "Promise constructor cannot be called without new.");
  exec->setException(err);
  return err;
}

Object PromiseObjectImp::construct(ExecState *exec, const List &args)
{
  Value executorValue = args.size() ? args[0] : Undefined();
  if (!executorValue.isA(ObjectType) ||
      !Object::dynamicCast(executorValue).implementsCall()) {
    Object err = Error::create(exec, TypeError, "Promise executor is not callable.");
    exec->setException(err);
    return err;
  }

  PromiseInstanceImp *promise = new PromiseInstanceImp(exec, Object(m_promiseProto));
  Object result(promise);

  PromiseResolutionState *state = new PromiseResolutionState();
  Object resolve(new PromiseResolveFunctionImp(exec, promise, state, false, false));
  Object reject(new PromiseResolveFunctionImp(exec, promise, state, true, false));
  List executorArgs;
  executorArgs.append(resolve);
  executorArgs.append(reject);

  Object executor = Object::dynamicCast(executorValue);
  Object thisObj = exec->dynamicInterpreter()->globalObject();
  executor.call(exec, thisObj, executorArgs);

  if (exec->hadException()) {
    Value exception = exec->exception();
    exec->clearException();
    promise->reject(exec, exception);
  }

  return result;
}

PromiseObjectFuncImp::PromiseObjectFuncImp(FunctionPrototypeImp *funcProto, Id id,
                                           PromisePrototypeImp *promiseProto)
  : InternalFunctionImp(funcProto), m_id(id), m_promiseProto(promiseProto)
{
  putDirect(lengthPropertyName, NumberImp::one(), ReadOnly|DontDelete|DontEnum);
}

Value PromiseObjectFuncImp::call(ExecState *exec, Object & /*thisObj*/,
                                 const List &args)
{
  Value value = args.size() ? args[0] : Undefined();

  if (m_id == Resolve && value.isA(ObjectType)) {
    Object object = Object::dynamicCast(value);
    if (object.inherits(&PromiseInstanceImp::info))
      return object;
  }

  PromiseInstanceImp *promise = new PromiseInstanceImp(exec, Object(m_promiseProto));
  Object result(promise);
  if (m_id == Resolve)
    promise->resolve(exec, value);
  else
    promise->reject(exec, value);
  return result;
}

void PromiseObjectFuncImp::mark()
{
  InternalFunctionImp::mark();
  if (m_promiseProto && !m_promiseProto->marked())
    m_promiseProto->mark();
}
