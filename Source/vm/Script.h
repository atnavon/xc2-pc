#pragma once

#include "vm.h"

#include "Types.h"

MM_NAMESPACE(vm)

void Init();
void Fini();
bool PluginRegister(const char* InName, vm::PluginFunction* InFunctions);
bool PluginExists(const char* InName);
bool ObjectRegister(const char* InName, void(*InConstructor)(vm::Thread*, uint32), vm::ObjectProperty* InProperties, vm::ObjectFunction* InFunctions);
bool ObjectExists(const char* InName);
void ObjectBuiltinRegister(vm::ObjectFunction* InFunctions);
bool Link(vm::Script* InScript, const char* InName);
bool Unlink(vm::Script* InScript);
void Start(vm::Script* InScript);
void Halt();
void Assert(bool bInCond);
void Exec();
void WaitModeSet(vm::Thread* InThread);
void ThreadExec(vm::Thread* InThread);
vm::Result CodeExec(vm::Thread* InThread);
uint16 PackageRegister(vm::Script* InScript);
vm::Package* PackageSearch(vm::Script* InScript);
uint16 PackageSearchIndex(vm::Script* InScript);
vm::Thread* ThreadSearch(uint32 InThreadId);
bool ThreadEnd(uint32 InThreadId);
bool ThreadSleep(uint32 InThreadId);
void ThreadSleepAll(vm::Script* InScript);
bool ThreadWake(uint32 InThreadId);
void ThreadWakeAll(vm::Script* InScript);
bool ThreadIsAlive(uint32 InThreadId);
bool ThreadIsFinish(vm::Script* InScript);
void ThreadPackageSet(vm::Thread* InThread, uint32 InPackageIndex);
void ThreadDump(vm::Thread* InThread);
bool ArgOmitCheck(vm::Thread* InThread, uint32 InIndex);
vm::Var ArgGet(vm::Thread* InThread, uint32 InIndex);
int32 ArgIntGet(vm::Thread* InThread, uint32 InIndex);
float ArgFixedGet(vm::Thread* InThread, uint32 InIndex);
bool ArgBoolGet(vm::Thread* InThread, uint32 InIndex);
const char* ArgStringGet(vm::Thread* InThread, uint32 InIndex);
int32 ArgIntOptGet(vm::Thread* InThread, uint32 InIndex, int32 InDefault);
float ArgFixedOptGet(vm::Thread* InThread, uint32 InIndex, float InDefault);
bool ArgBoolOptGet(vm::Thread* InThread, uint32 InIndex, bool bInDefault);
const char* ArgStringOptGet(vm::Thread* InThread, uint32 InIndex, const char* InDefault);
uint32 ArgCountGet(vm::Thread* InThread);
void ArgError(vm::Thread* InThread, uint32 InIndex);
void RetValPushBool(vm::Thread* InThread, bool bInValue);
void RetValPushInt(vm::Thread* InThread, int32 InValue);
void RetValPushFixed(vm::Thread* InThread, float InValue);
void RetValPushString(vm::Thread* InThread, const char* InValue);
void RetValPushObject(vm::Thread* InThread, uint32 InIndex, void* InValue);
void RetValPush(vm::Thread* InThread, const vm::Var& InVar);
vm::FunctionImport FunctionSearch(const char* InPackageName, const char* InFunctionName);
vm::PluginImport PluginSearch(const char* InPluginName, const char* InFunctionName);
vm::ObjectImport ObjectSearch(const char* InName);
uint32 ObjectPropertySearch(uint32 InObjectIndex, const char* InName);
uint32 ObjectFunctionSearch(uint32 InObjectIndex, const char* InName);
uint32 ObjectBuiltinSearch(const char* InName);
const char* ObjectGetName(uint32 InObjectIndex);
void ExceptionThrow(vm::Thread* InThread, vm::Exception InException);
void ExceptionThrow(vm::Thread* InThread, vm::Exception InException, const vm::Var& InVar1);
void ExceptionThrow(vm::Thread* InThread, vm::Exception InException, const vm::Var& InVar1, const vm::Var& InVar2);
uint16 WorkIndexGet(vm::Thread* InThread);
void WorkIndexSet(vm::Thread* InThread, uint16 InIndex);
uint32 WorkValueGet(vm::Thread* InThread, uint16 InIndex);
void WorkValueSet(vm::Thread* InThread, uint16 InIndex, uint32 InValue);
vm::Thread* ThreadCreate(vm::Script* InScript, uint32 InFunctionIndex);

MM_NAMESPACE_END()
