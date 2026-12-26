#include "GfScriptPluginDebug.h"

#include "GfGameEvent.h"

#include "vm/Script.h"

static void Put(vm::Thread* InThread)
{
#if MM_DEBUG
	uint32 ArgCount = vm::ArgCountGet(InThread);
	mm::Str256 Text;

	for (uint32 i = 1; i <= ArgCount; ++i)
	{
		vm::Var ArgVar = vm::ArgGet(InThread, i);

		if (i > 1)
		{
			Text.AppendFormat(" ");
		}

		switch (ArgVar.Type)
		{
			case vm::VarType_Null:
				Text.AppendFormat("null");
				break;
			case vm::VarType_True:
				Text.AppendFormat("true");
				break;
			case vm::VarType_False:
				Text.AppendFormat("false");
				break;
			case vm::VarType_Int:
				Text.AppendFormat("%d", ArgVar.Int.Value);
				break;
			case vm::VarType_Fixed:
				Text.AppendFormat("%f", ArgVar.Fixed.Value);
				break;
			case vm::VarType_String:
				Text.AppendFormat("%s", ArgVar.String.Value);
				break;
			default:
				Text.AppendFormat("?");
				break;
		}
	}

	mm::Log::Debug("Script", Text);
#endif
}

static void Dummy(vm::Thread* InThread)
{
}

static vm::PluginFunction Functions[] =
{
	{ "put", Put },
	{ "dummy", Dummy },
	{ nullptr, nullptr },
};

void gf::GfRegisterPluginDebug()
{
	vm::PluginRegister("deb", Functions);
}
