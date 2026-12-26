#include "GfScriptObjectBuiltin.h"

#include "GfGameEvent.h"

#include "vm/Script.h"

static void IsExistProperty(vm::Thread* InThread, uint32 InObjectIndex, void*)
{
	const char* Name = vm::ArgStringGet(InThread, 1);
	uint32 Index = vm::ObjectPropertySearch(InObjectIndex, Name);

	vm::RetValPushBool(InThread, Index != NO_INDEX);
}

static void IsExistFunction(vm::Thread* InThread, uint32 InObjectIndex, void*)
{
	const char* Name = vm::ArgStringGet(InThread, 1);
	uint32 Index = vm::ObjectFunctionSearch(InObjectIndex, Name);

	vm::RetValPushBool(InThread, Index != NO_INDEX);
}

static void GetName(vm::Thread* InThread, uint32 InObjectIndex, void*)
{
	const char* Name = vm::ObjectGetName(InObjectIndex);

	vm::RetValPushString(InThread, Name);
}

static vm::ObjectFunction Functions[] =
{
	{ "isExistProperty", IsExistProperty },
	{ "isExistSelector", IsExistFunction },
	{ "getOCName", GetName },
	{ nullptr, nullptr },
};

void gf::GfRegisterObjectBuiltin()
{
	vm::ObjectBuiltinRegister(Functions);
}
