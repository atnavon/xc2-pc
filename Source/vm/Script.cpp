#include "Script.h"

constexpr uint32 ARRAY_STACK_BIT = 0x8000000;

struct TypeInfo
{
	const char* Name;
};

static TypeInfo TypeInfos[] =
{
	{ "nil" },
	{ "true" },
	{ "false" },
	{ "int" },
	{ "fixed" },
	{ "string" },
	{ "array" },
	{ "function" },
	{ "plugin" },
	{ "OC" },
	{ "sys" },
};

struct OpcodeInfo
{
	const char* Name;
	uint8 DataSize;
};

static OpcodeInfo OpcodeInfos[] =
{
	{ "NOP", 0 },
	{ "CONST_0", 0 },
	{ "CONST_1", 0 },
	{ "CONST_2", 0 },
	{ "CONST_3", 0 },
	{ "CONST_4", 0 },
	{ "CONST_I", 1 },
	{ "CONST_I_W", 2 },
	{ "POOL_INT", 1 },
	{ "POOL_INT_W", 2 },
	{ "POOL_FIXED", 1 },
	{ "POOL_FIXED_W", 2 },
	{ "POOL_STR", 1 },
	{ "POOL_STR_W", 2 },
	{ "LD", 1 },
	{ "ST", 1 },
	{ "LD_ARG", 1 },
	{ "ST_ARG", 1 },
	{ "ST_ARG_OMIT", 1 },
	{ "LD_0", 0 },
	{ "LD_1", 0 },
	{ "LD_2", 0 },
	{ "LD_3", 0 },
	{ "ST_0", 0 },
	{ "ST_1", 0 },
	{ "ST_2", 0 },
	{ "ST_3", 0 },
	{ "LD_ARG_0", 0 },
	{ "LD_ARG_1", 0 },
	{ "LD_ARG_2", 0 },
	{ "LD_ARG_3", 0 },
	{ "ST_ARG_0", 0 },
	{ "ST_ARG_1", 0 },
	{ "ST_ARG_2", 0 },
	{ "ST_ARG_3", 0 },
	{ "LD_STATIC", 1 },
	{ "LD_STATIC_W", 2 },
	{ "ST_STATIC", 1 },
	{ "ST_STATIC_W", 2 },
	{ "LD_AR", 0 },
	{ "ST_AR", 0 },
	{ "LD_NIL", 0 },
	{ "LD_TRUE", 0 },
	{ "LD_FALSE", 0 },
	{ "LD_FUNC", 1 },
	{ "LD_FUNC_W", 2 },
	{ "LD_PLUGIN", 1 },
	{ "LD_PLUGIN_W", 2 },
	{ "LD_FUNC_FAR", 1 },
	{ "LD_FUNC_FAR_W", 2 },
	{ "MINUS", 0 },
	{ "NOT", 0 },
	{ "L_NOT", 0 },
	{ "ADD", 0 },
	{ "SUB", 0 },
	{ "MUL", 0 },
	{ "DIV", 0 },
	{ "MOD", 0 },
	{ "OR", 0 },
	{ "AND", 0 },
	{ "R_SHIFT", 0 },
	{ "L_SHIFT", 0 },
	{ "EQ", 0 },
	{ "NE", 0 },
	{ "GT", 0 },
	{ "LT", 0 },
	{ "GE", 0 },
	{ "LE", 0 },
	{ "L_OR", 0 },
	{ "L_AND", 0 },
	{ "JMP", 2 },
	{ "JPF", 2 },
	{ "CALL", 1 },
	{ "CALL_W", 2 },
	{ "CALL_IND", 0 },
	{ "RET", 0 },
	{ "NEXT", 0 },
	{ "PLUGIN", 1 },
	{ "PLUGIN_W", 2 },
	{ "CALL_FAR", 1 },
	{ "CALL_FAR_W", 2 },
	{ "GET_OC", 1 },
	{ "GET_OC_W", 2 },
	{ "GETTER", 1 },
	{ "GETTER_W", 2 },
	{ "SETTER", 1 },
	{ "SETTER_W", 2 },
	{ "SEND", 1 },
	{ "SEND_W", 2 },
	{ "TYPEOF", 0 },
	{ "SIZEOF", 0 },
	{ "SWITCH", 1 },
	{ "INC", 0 },
	{ "DEC", 0 },
	{ "EXIT", 0 },
	{ "BP", 0 },
};

static_assert(mm::CountOf(OpcodeInfos) == vm::Opcode_COUNT);

static vm::Var StackPop(vm::Thread* InThread)
{
	vm::Assert(InThread->SP > 0);

	return InThread->Stack[--InThread->SP];
}

static void StackPush(vm::Thread* InThread, const vm::Var& InVar)
{
	vm::Assert(InThread->SP < InThread->StackSize);

	InThread->Stack[InThread->SP++] = InVar;
}

static vm::Var StackPeek(vm::Thread* InThread)
{
	vm::Assert(InThread->SP > 0);

	return InThread->Stack[InThread->SP - 1];
}

static uint32 CallReturnCountGet(uint32 InPacked)
{
	return (InPacked >> 8) & 0xFF;
}

static uint32 CallArgCountGet(uint32 InPacked)
{
	return InPacked & 0xFF;
}

static int32 DataSignedGet(vm::Thread* InThread, uint32 InPC, uint32 InSize)
{
	switch (InSize)
	{
		case 1:
			return *mm::Mem::Offset<int8>(InThread->Code, InPC);
		case 2:
			return mm::Bit::SwapEndian(*mm::Mem::Offset<int16>(InThread->Code, InPC));
		case 4:
			return mm::Bit::SwapEndian(*mm::Mem::Offset<int32>(InThread->Code, InPC));
	}

	MM_UNREACHABLE();
}

static uint32 DataUnsignedGet(vm::Thread* InThread, uint32 InPC, uint32 InSize)
{
	switch (InSize)
	{
		case 1:
			return *mm::Mem::Offset<uint8>(InThread->Code, InPC);
		case 2:
			return mm::Bit::SwapEndian(*mm::Mem::Offset<uint16>(InThread->Code, InPC));
		case 4:
			return mm::Bit::SwapEndian(*mm::Mem::Offset<uint32>(InThread->Code, InPC));
	}

	MM_UNREACHABLE();
}

template <typename TType>
static TType* PoolGet(vm::Pool* InPool, uint32 InIndex)
{
	vm::Assert(InIndex < InPool->Count);

	return mm::Mem::Offset<TType>(InPool, InPool->Offset, InIndex);
}

static uint32 IndexPoolGet(vm::IndexPool* InPool, uint32 InIndex)
{
	vm::Assert(InIndex < InPool->Count);

	if (InPool->IndexSize == 2)
	{
		return *mm::Mem::Offset<uint16>(InPool, InPool->Offset, InIndex);
	}
	else
	{
		return *mm::Mem::Offset<uint32>(InPool, InPool->Offset, InIndex);
	}
}

static void Descramble(void* InAddr, uint32 InStartOffset, uint32 InEndOffset)
{
	uint32 Count = (InEndOffset - InStartOffset) / 4;

	for (uint32 i = 0; i < Count; ++i)
	{
		uint32* Ptr = mm::Mem::Offset<uint32>(InAddr, InStartOffset, i);

		*Ptr = mm::Bit::SwapEndian(mm::Bit::Rotr(mm::Bit::SwapEndian(*Ptr), 2));
	}
}

static const char* IdPoolGet(vm::Script* InScript, uint32 InIndex)
{
	vm::IndexPool* Pool = mm::Mem::Offset<vm::IndexPool>(InScript, InScript->IdsOffset);
	uint32 Offset = IndexPoolGet(Pool, InIndex);

	return mm::Mem::Offset<const char>(Pool, Pool->Offset + Offset);
}

static int32 IntPoolGet(vm::Script* InScript, uint32 InIndex)
{
	vm::Pool* Pool = mm::Mem::Offset<vm::Pool>(InScript, InScript->IntValuesOffset);

	return *PoolGet<int32>(Pool, InIndex);
}

static float FixedPoolGet(vm::Script* InScript, uint32 InIndex)
{
	vm::Pool* Pool = mm::Mem::Offset<vm::Pool>(InScript, InScript->FixedValuesOffset);

	return *PoolGet<float>(Pool, InIndex);
}

static const char* StringPoolGet(vm::Script* InScript, uint32 InIndex)
{
	vm::IndexPool* Pool = mm::Mem::Offset<vm::IndexPool>(InScript, InScript->StringsOffset);
	uint32 Offset = IndexPoolGet(Pool, InIndex);

	return mm::Mem::Offset<const char>(Pool, Pool->Offset + Offset);
}

static vm::Pool* LocalPoolGet(vm::Script* InScript, uint32 InIndex)
{
	vm::IndexPool* Pool = mm::Mem::Offset<vm::IndexPool>(InScript, InScript->LocalVarPoolsOffset);
	uint32 Offset = IndexPoolGet(Pool, InIndex);

	return mm::Mem::Offset<vm::Pool>(Pool, Pool->Offset + Offset);
}

static vm::Function* FunctionPoolGet(vm::Script* InScript, uint32 InIndex)
{
	vm::Pool* Pool = mm::Mem::Offset<vm::Pool>(InScript, InScript->FunctionsOffset);

	return PoolGet<vm::Function>(Pool, InIndex);
}

static vm::PluginImport* PluginImportPoolGet(vm::Script* InScript, uint32 InIndex)
{
	vm::Pool* Pool = mm::Mem::Offset<vm::Pool>(InScript, InScript->PluginImportsOffset);

	return PoolGet<vm::PluginImport>(Pool, InIndex);
}

static vm::FunctionImport* FunctionImportPoolGet(vm::Script* InScript, uint32 InIndex)
{
	vm::Pool* Pool = mm::Mem::Offset<vm::Pool>(InScript, InScript->FunctionImportsOffset);

	return PoolGet<vm::FunctionImport>(Pool, InIndex);
}

static vm::ObjectImport* ObjectImportPoolGet(vm::Script* InScript, uint32 InIndex)
{
	vm::Pool* Pool = mm::Mem::Offset<vm::Pool>(InScript, InScript->ObjectImportsOffset);

	return PoolGet<vm::ObjectImport>(Pool, InIndex);
}

static uint16 SysAttrPoolGet(vm::Script* InScript, uint32 InIndex)
{
	vm::IndexPool* Pool = mm::Mem::Offset<vm::IndexPool>(InScript, InScript->SysAttrsOffset);

	return IndexPoolGet(Pool, InIndex);
}

static vm::Var MakeNullVar()
{
	vm::Var Var;

	Var.Type = vm::VarType_Null;

	return Var;
}

static vm::Var MakeBoolVar(bool bInValue)
{
	vm::Var Var;

	Var.Type = bInValue ? vm::VarType_True : vm::VarType_False;

	return Var;
}

static vm::Var MakeIntVar(int32 InValue)
{
	vm::Var Var;

	Var.Type = vm::VarType_Int;
	Var.Int.Value = InValue;

	return Var;
}

static vm::Var MakeFixedVar(float InValue)
{
	vm::Var Var;

	Var.Type = vm::VarType_Fixed;
	Var.Fixed.Value = InValue;

	return Var;
}

static vm::Var MakeStringVar(const char* InValue)
{
	vm::Var Var;

	Var.Type = vm::VarType_String;
	Var.String.Length = mm::String::Length(InValue);
	Var.String.Value = InValue;

	return Var;
}

static vm::Var MakeObjectVar(uint32 InIndex, void* InValue)
{
	vm::Var Var;

	Var.Type = vm::VarType_Object;
	Var.Object.ObjectIndex = InIndex;
	Var.Object.Value = InValue;

	return Var;
}

static void FunctionCall(vm::Thread* InThread, uint32 InFunctionIndex, uint32 InReturnPackageIndex, uint32 InReturnPC)
{
	vm::Function* Function = FunctionPoolGet(InThread->ActiveScript, InFunctionIndex);
	vm::Var CallVar = StackPop(InThread);
	uint32 CallReturnCount = CallReturnCountGet(CallVar.Int.Value);
	uint32 CallArgCount = CallArgCountGet(CallVar.Int.Value);

	if (CallReturnCount > Function->ReturnCount)
	{
		vm::ExceptionThrow(InThread, vm::Exception_ReturnCountInvalid);

		return;
	}

	if (CallArgCount < Function->ArgCount)
	{
		int32 MissingArgCount = Function->ArgCount - CallArgCount;

		for (uint32 i = 0; i < Function->ArgCount; ++i)
		{
			if (i < CallArgCount)
			{
				InThread->Stack[InThread->SP + MissingArgCount - i - 1] = InThread->Stack[InThread->SP - i - 1];
			}
			else
			{
				InThread->Stack[InThread->SP + MissingArgCount - i - 1].Type = vm::VarType_Null;
			}
		}

		InThread->SP += MissingArgCount;

		CallArgCount = Function->ArgCount;
	}

	vm::Var CallFrameVar;

	CallFrameVar.Type = vm::VarType_SysAttr;
	CallFrameVar.SysAttr.Value1 = CallArgCount | (CallReturnCount << 8);
	CallFrameVar.SysAttr.Value2 = InThread->FrameSP;

	StackPush(InThread, CallFrameVar);

	vm::Var CallProgramVar;

	CallProgramVar.Type = vm::VarType_SysAttr;
	CallProgramVar.SysAttr.Value1 = InReturnPackageIndex;
	CallProgramVar.SysAttr.Value2 = InThread->PC;

	StackPush(InThread, CallProgramVar);

	vm::Var ReturnProgramVar;

	ReturnProgramVar.Type = vm::VarType_SysAttr;
	ReturnProgramVar.SysAttr.Value1 = InReturnPackageIndex;
	ReturnProgramVar.SysAttr.Value2 = InReturnPC;

	StackPush(InThread, ReturnProgramVar);

	InThread->FrameSP = InThread->SP;
	InThread->PC = Function->StartPC;

	if (Function->LocalPoolIndex != NO_INDEX)
	{
		vm::Pool* LocalPool = LocalPoolGet(InThread->ActiveScript, Function->LocalPoolIndex);

		mm::Mem::CopyN(&InThread->Stack[InThread->SP], PoolGet<vm::Var>(LocalPool, 0), LocalPool->Count);

		InThread->SP += LocalPool->Count;

		for (uint32 i = 0; i < LocalPool->Count; ++i)
		{
			vm::Var& Var = InThread->Stack[InThread->FrameSP + i];

			if (Var.Type == vm::VarType_Array)
			{
				Var.Array.StartIndex = (Var.Array.StartIndex + InThread->FrameSP) ^ ARRAY_STACK_BIT;
			}
		}
	}

	vm::Assert(InThread->SP >= 0 and InThread->SP < InThread->StackSize);

	InThread->CallDepth++;
}

template <C_Invocable<void> TFunction>
static vm::Result ExternalCall(vm::Thread* InThread, uint32 InReturnPC, const TFunction& InFunction)
{
	vm::Var CallVar = StackPeek(InThread);

	InThread->bWaitMode = false;
	InThread->ReturnCount = 0;

	InFunction();

	if (InThread->Exception != vm::Exception_None)
	{
		return vm::Result_ThreadExit;
	}

	if (InThread->bWaitMode)
	{
		return vm::Result_Wait;
	}

	uint32 CallReturnCount = CallReturnCountGet(CallVar.Int.Value);
	uint32 CallArgCount = CallArgCountGet(CallVar.Int.Value);
	uint32 ReturnCount = InThread->ReturnCount;

	if (ReturnCount < CallReturnCount)
	{
		vm::ExceptionThrow(InThread, vm::Exception_ReturnCountInvalid);

		return vm::Result_ThreadExit;
	}

	int32 PrevSP = InThread->SP;

	InThread->SP -= CallArgCount + ReturnCount + 1;

	if (CallReturnCount != 0)
	{
		StackPush(InThread, InThread->Stack[PrevSP - 1]);
	}

	vm::Assert(InThread->SP >= 0 and InThread->SP < InThread->StackSize);

	InThread->PC = InReturnPC;

	return vm::Result_Continue;
}

static vm::Context Ctx;

void vm::Init()
{
	mm::Mem::Zero(&Ctx, sizeof(vm::Context));
}

void vm::Fini()
{
	mm::Mem::Zero(&Ctx, sizeof(vm::Context));
}

bool vm::PluginRegister(const char* InName, vm::PluginFunction* InFunctions)
{
	if (vm::PluginExists(InName))
	{
		return true;
	}

	for (uint32 i = 0; i < vm::PLUGIN_MAX; ++i)
	{
		vm::Plugin& Plugin = Ctx.Plugins[i];

		if (not Plugin.Name)
		{
			Plugin.Name = InName;
			Plugin.Functions = InFunctions;

			return true;
		}
	}

	return false;
}

bool vm::PluginExists(const char* InName)
{
	for (uint32 i = 0; i < vm::PLUGIN_MAX; ++i)
	{
		const vm::Plugin& Plugin = Ctx.Plugins[i];

		if (Plugin.Name and mm::String::Equals(Plugin.Name, InName))
		{
			return true;
		}
	}

	return false;
}

bool vm::ObjectRegister(const char* InName, void(*InConstructor)(vm::Thread*, uint32), vm::ObjectProperty* InProperties, vm::ObjectFunction* InFunctions)
{
	if (vm::ObjectExists(InName))
	{
		return true;
	}

	for (uint32 i = 0; InProperties[i].Name; ++i)
	{
		InProperties[i].NameHash = mm::String::Hash(InProperties[i].Name);
	}

	for (uint32 i = 0; InFunctions[i].Name; ++i)
	{
		InFunctions[i].NameHash = mm::String::Hash(InFunctions[i].Name);
	}

	for (uint32 i = 0; i < vm::OBJECT_MAX; ++i)
	{
		vm::Object& Object = Ctx.Objects[i];

		if (not Object.Name)
		{
			Object.Name = InName;
			Object.Constructor = InConstructor;
			Object.Properties = InProperties;
			Object.Functions = InFunctions;

			return true;
		}
	}

	return false;
}

bool vm::ObjectExists(const char* InName)
{
	for (uint32 i = 0; i < vm::OBJECT_MAX; ++i)
	{
		const vm::Object& Object = Ctx.Objects[i];

		if (Object.Name and mm::String::Equals(Object.Name, InName))
		{
			return true;
		}
	}

	return false;
}

void vm::ObjectBuiltinRegister(vm::ObjectFunction* InFunctions)
{
	for (uint32 i = 0; InFunctions[i].Name; ++i)
	{
		InFunctions[i].NameHash = mm::String::Hash(InFunctions[i].Name);
	}

	Ctx.ObjectBuiltins = InFunctions;
}

static void VarInitLink(vm::Script* InScript, vm::Var& InOutVar)
{
	switch (InOutVar.Type)
	{
		case vm::VarType_String:
		{
			const char* Str = StringPoolGet(InScript, InOutVar.Int.Value);

			InOutVar.String.Value = Str;

			break;
		}
		case vm::VarType_Plugin:
		{
			vm::PluginImport* PluginImport = PluginImportPoolGet(InScript, InOutVar.Int.Value);

			InOutVar.Plugin.PluginIndex = PluginImport->PluginIndex;
			InOutVar.Plugin.FunctionIndex = PluginImport->FunctionIndex;

			break;
		}
		case vm::VarType_Function:
		{
			if (InOutVar.Function.PackageIndex)
			{
				vm::FunctionImport* FunctionImport = FunctionImportPoolGet(InScript, InOutVar.Int.Value);

				InOutVar.Function.PackageIndex = FunctionImport->PackageIndex;
				InOutVar.Function.FunctionIndex = FunctionImport->FunctionIndex;
			}
			else
			{
				InOutVar.Function.PackageIndex = vm::PackageSearchIndex(InScript);
			}

			break;
		}
	}
}

bool vm::Link(vm::Script* InScript, const char* InName)
{
	if (not InScript or InScript->Magic != SB_MAGIC or InScript->Version < 2)
	{
		vm::Halt();

		return false;
	}

	uint16 PackageIndex = vm::PackageRegister(InScript);

	if (PackageIndex == NO_INDEX)
	{
		return false;
	}

	if (InScript->LinkFlags & vm::ScriptLinkFlag_Linked)
	{
		return true;
	}

	InScript->LinkFlags |= vm::ScriptLinkFlag_Linked;

	if (InScript->Flags & vm::ScriptFlag_Scramble)
	{
		vm::IndexPool* IdPool = mm::Mem::Offset<vm::IndexPool>(InScript, InScript->IdsOffset);

		Descramble(InScript, InScript->IdsOffset + IdPool->Offset + IdPool->Count * IdPool->IndexSize, InScript->IntValuesOffset);

		vm::IndexPool* StringPool = mm::Mem::Offset<vm::IndexPool>(InScript, InScript->StringsOffset);

		Descramble(InScript, InScript->StringsOffset + StringPool->Offset + StringPool->Count * StringPool->IndexSize, InScript->FunctionsOffset);
	}

	vm::Pool* PluginImportsPool = mm::Mem::Offset<vm::Pool>(InScript, InScript->PluginImportsOffset);

	for (uint32 i = 0; i < PluginImportsPool->Count; ++i)
	{
		vm::PluginImport* Import = PoolGet<vm::PluginImport>(PluginImportsPool, i);
		const char* PluginName = IdPoolGet(InScript, Import->PluginIndex);
		const char* FunctionName = IdPoolGet(InScript, Import->FunctionIndex);
		vm::PluginImport ResolvedImport = vm::PluginSearch(PluginName, FunctionName);

		if (ResolvedImport.PluginIndex == NO_INDEX or ResolvedImport.FunctionIndex == NO_INDEX)
		{
			vm::Halt();

			return false;
		}

		*Import = ResolvedImport;
	}

	vm::Pool* ObjectImportsPool = mm::Mem::Offset<vm::Pool>(InScript, InScript->ObjectImportsOffset);

	for (uint32 i = 0; i < ObjectImportsPool->Count; ++i)
	{
		vm::ObjectImport* Import = PoolGet<vm::ObjectImport>(ObjectImportsPool, i);
		const char* ObjectName = IdPoolGet(InScript, Import->ObjectIndex);
		vm::ObjectImport ResolvedImport = vm::ObjectSearch(ObjectName);

		if (ResolvedImport.ObjectIndex == NO_INDEX)
		{
			vm::Halt();

			return false;
		}

		*Import = ResolvedImport;
	}

	vm::Pool* FunctionImportsPool = mm::Mem::Offset<vm::Pool>(InScript, InScript->FunctionImportsOffset);

	for (uint32 i = 0; i < FunctionImportsPool->Count; ++i)
	{
		vm::FunctionImport* Import = PoolGet<vm::FunctionImport>(FunctionImportsPool, i);
		const char* PackageName = IdPoolGet(InScript, Import->PackageIndex);
		const char* FunctionName = IdPoolGet(InScript, Import->FunctionIndex);
		vm::FunctionImport ResolvedImport = vm::FunctionSearch(PackageName, FunctionName);

		if (ResolvedImport.PackageIndex == NO_INDEX or ResolvedImport.FunctionIndex == NO_INDEX)
		{
			vm::Halt();

			return false;
		}

		*Import = ResolvedImport;
	}

	vm::Pool* StaticVarsPool = mm::Mem::Offset<vm::Pool>(InScript, InScript->StaticVarsOffset);

	for (uint32 i = 0; i < StaticVarsPool->Count; ++i)
	{
		vm::Var* Var = PoolGet<vm::Var>(StaticVarsPool, i);

		VarInitLink(InScript, *Var);
	}

	vm::Pool* LocalVarPoolsPool = mm::Mem::Offset<vm::Pool>(InScript, InScript->LocalVarPoolsOffset);

	for (uint32 i = 0; i < LocalVarPoolsPool->Count; ++i)
	{
		vm::Pool* LocalPool = LocalPoolGet(InScript, i);

		for (uint32 j = 0; j < LocalPool->Count; ++j)
		{
			vm::Var* Var = PoolGet<vm::Var>(LocalPool, j);

			VarInitLink(InScript, *Var);
		}
	}

	uint16 PackageNameIndex = SysAttrPoolGet(InScript, 1);
	const char* PackageName = nullptr;

	if (PackageNameIndex != NO_INDEX)
	{
		PackageName = IdPoolGet(InScript, PackageNameIndex);
	}
	else
	{
		PackageName = InName;
	}

	Ctx.Packages[PackageIndex].Name = PackageName;

	return true;
}

bool vm::Unlink(vm::Script* InScript)
{
	uint16 PackageIndex = vm::PackageSearchIndex(InScript);

	if (PackageIndex == NO_INDEX)
	{
		return false;
	}

	for (uint32 i = 0; i < vm::THREAD_MAX; ++i)
	{
		vm::Thread* Thread = &Ctx.Threads[i];

		if (Thread->EntryPackageIndex == PackageIndex)
		{
			Thread->ActiveScript = nullptr;
		}
	}

	Ctx.Packages[PackageIndex].Script = nullptr;
	Ctx.Packages[PackageIndex].Name = nullptr;

	return true;
}

void vm::Start(vm::Script* InScript)
{
	vm::Code* Code = mm::Mem::Offset<vm::Code>(InScript, InScript->CodeOffset);

	vm::ThreadCreate(InScript, Code->EntryFunctionIndex);
}

void vm::Halt()
{
	vm::Thread* Thread = Ctx.CurrentThread;

	if (Thread)
	{
		vm::ThreadDump(Thread);
	}

	__debugbreak();
}

void vm::Assert(bool bInCond)
{
	if (not bInCond)
	{
		vm::Halt();
	}
}

void vm::Exec()
{
	uint32 ActiveThreadCount = 0;

	for (uint32 i = 0; i < vm::THREAD_MAX; ++i)
	{
		vm::Thread* Thread = &Ctx.Threads[i];

		if (Thread->ActiveScript)
		{
			Ctx.ActiveThreads[ActiveThreadCount++] = Thread;
		}
	}

	for (uint32 i = ActiveThreadCount; i < vm::THREAD_MAX; ++i)
	{
		Ctx.ActiveThreads[i] = nullptr;
	}

	Ctx.CurrentThread = nullptr;

	for (uint32 i = 0; i < vm::THREAD_MAX; ++i)
	{
		vm::Thread* Thread = Ctx.ActiveThreads[i];

		if (not Thread)
		{
			continue;
		}

		if (not Thread->ActiveScript)
		{
			continue;
		}

		if (Thread->Flags & vm::ThreadFlag_Sleep)
		{
			continue;
		}

		Ctx.CurrentThread = Thread;

		vm::ThreadExec(Thread);
	}

	Ctx.CurrentThread = nullptr;
}

void vm::WaitModeSet(vm::Thread* InThread)
{
	InThread->bWaitMode = true;
}

void vm::ThreadExec(vm::Thread* InThread)
{
	if (vm::CodeExec(InThread) == vm::Result_ThreadExit)
	{
		vm::ThreadEnd(InThread->ThreadId);
	}
}

vm::Result vm::CodeExec(vm::Thread* InThread)
{
	vm::Result Result = vm::Result_Continue;

	while (Result == vm::Result_Continue)
	{
		uint32 PC = InThread->PC;
		int32 SP = InThread->SP;
		vm::Opcode Opcode = *mm::Mem::Offset<vm::Opcode>(InThread->Code, PC);
		uint32 DataSize = OpcodeInfos[Opcode].DataSize;
		int32 OffsetPC = DataSize + 1;

		switch (Opcode)
		{
			case vm::Opcode_NOP:
			{
				break;
			}
			case vm::Opcode_CONST_0:
			case vm::Opcode_CONST_1:
			case vm::Opcode_CONST_2:
			case vm::Opcode_CONST_3:
			case vm::Opcode_CONST_4:
			{
				int32 Value = (Opcode - vm::Opcode_CONST_0);

				StackPush(InThread, MakeIntVar(Value));

				break;
			}
			case vm::Opcode_CONST_I:
			case vm::Opcode_CONST_I_W:
			{
				int32 Value = DataSignedGet(InThread, PC + 1, DataSize);

				StackPush(InThread, MakeIntVar(Value));

				break;
			}
			case vm::Opcode_POOL_INT:
			case vm::Opcode_POOL_INT_W:
			{
				uint32 Index = DataUnsignedGet(InThread, PC + 1, DataSize);
				int32 Value = IntPoolGet(InThread->ActiveScript, Index);

				StackPush(InThread, MakeIntVar(Value));

				break;
			}
			case vm::Opcode_POOL_FIXED:
			case vm::Opcode_POOL_FIXED_W:
			{
				uint32 Index = DataUnsignedGet(InThread, PC + 1, DataSize);
				float Value = FixedPoolGet(InThread->ActiveScript, Index);

				StackPush(InThread, MakeFixedVar(Value));

				break;
			}
			case vm::Opcode_POOL_STR:
			case vm::Opcode_POOL_STR_W:
			{
				uint32 Index = DataUnsignedGet(InThread, PC + 1, DataSize);
				const char* Value = StringPoolGet(InThread->ActiveScript, Index);

				StackPush(InThread, MakeStringVar(Value));

				break;
			}
			case vm::Opcode_LD:
			{
				uint32 Index = DataUnsignedGet(InThread, PC + 1, DataSize);

				StackPush(InThread, InThread->Stack[InThread->FrameSP + Index]);

				break;
			}
			case vm::Opcode_ST:
			{
				uint32 Index = DataUnsignedGet(InThread, PC + 1, DataSize);
				vm::Var Var = StackPop(InThread);

				InThread->Stack[InThread->FrameSP + Index] = Var;

				break;
			}
			case vm::Opcode_LD_ARG:
			{
				uint32 Index = DataUnsignedGet(InThread, PC + 1, DataSize);

				StackPush(InThread, InThread->Stack[InThread->FrameSP - 4 - Index]);

				break;
			}
			case vm::Opcode_ST_ARG:
			{
				uint32 Index = DataUnsignedGet(InThread, PC + 1, DataSize);
				vm::Var Var = StackPop(InThread);

				InThread->Stack[InThread->FrameSP - 4 - Index] = Var;

				break;
			}
			case vm::Opcode_ST_ARG_OMIT:
			{
				uint32 Index = DataUnsignedGet(InThread, PC + 1, DataSize);
				vm::Var Var = StackPop(InThread);

				if (InThread->Stack[InThread->FrameSP - 4 - Index].Type == vm::VarType_Null)
				{
					InThread->Stack[InThread->FrameSP - 4 - Index] = Var;
				}

				break;
			}
			case vm::Opcode_LD_0:
			case vm::Opcode_LD_1:
			case vm::Opcode_LD_2:
			case vm::Opcode_LD_3:
			{
				uint32 Index = (Opcode - vm::Opcode_LD_0);

				StackPush(InThread, InThread->Stack[InThread->FrameSP + Index]);

				break;
			}
			case vm::Opcode_ST_0:
			case vm::Opcode_ST_1:
			case vm::Opcode_ST_2:
			case vm::Opcode_ST_3:
			{
				uint32 Index = (Opcode - vm::Opcode_ST_0);
				vm::Var Var = StackPop(InThread);

				InThread->Stack[InThread->FrameSP + Index] = Var;

				break;
			}
			case vm::Opcode_LD_ARG_0:
			case vm::Opcode_LD_ARG_1:
			case vm::Opcode_LD_ARG_2:
			case vm::Opcode_LD_ARG_3:
			{
				uint32 Index = (Opcode - vm::Opcode_LD_ARG_0);

				StackPush(InThread, InThread->Stack[InThread->FrameSP - 4 - Index]);

				break;
			}
			case vm::Opcode_ST_ARG_0:
			case vm::Opcode_ST_ARG_1:
			case vm::Opcode_ST_ARG_2:
			case vm::Opcode_ST_ARG_3:
			{
				uint32 Index = (Opcode - vm::Opcode_ST_ARG_0);
				vm::Var Var = StackPop(InThread);

				if (InThread->Stack[InThread->FrameSP - 4 - Index].Type == vm::VarType_Null)
				{
					InThread->Stack[InThread->FrameSP - 4 - Index] = Var;
				}

				break;
			}
			case vm::Opcode_LD_STATIC:
			case vm::Opcode_LD_STATIC_W:
			{
				uint32 Index = DataUnsignedGet(InThread, PC + 1, DataSize);

				StackPush(InThread, InThread->StaticVars[Index]);

				break;
			}
			case vm::Opcode_ST_STATIC:
			case vm::Opcode_ST_STATIC_W:
			{
				uint32 Index = DataUnsignedGet(InThread, PC + 1, DataSize);
				vm::Var Var = StackPop(InThread);

				InThread->StaticVars[Index] = Var;

				break;
			}
			case vm::Opcode_LD_AR:
			{
				vm::Var ArrayVar = StackPop(InThread);
				vm::Var IndexVar = StackPop(InThread);

				if (ArrayVar.Type != vm::VarType_Array)
				{
					vm::ExceptionThrow(InThread, vm::Exception_ArrayInvalid, ArrayVar);

					return vm::Result_ThreadExit;
				}

				if (IndexVar.Int.Value < 0 or IndexVar.Int.Value >= ArrayVar.Array.Count)
				{
					vm::ExceptionThrow(InThread, vm::Exception_ArrayIndexInvalid, ArrayVar, IndexVar);

					return vm::Result_ThreadExit;
				}

				vm::Var Var;

				if (ArrayVar.Array.StartIndex & ARRAY_STACK_BIT)
				{
					Var = InThread->Stack[(ArrayVar.Array.StartIndex & ~ARRAY_STACK_BIT) + IndexVar.Int.Value];
				}
				else
				{
					Var = InThread->StaticVars[ArrayVar.Array.StartIndex + IndexVar.Int.Value];
				}

				StackPush(InThread, Var);

				break;
			}
			case vm::Opcode_ST_AR:
			{
				vm::Var ArrayVar = StackPop(InThread);
				vm::Var IndexVar = StackPop(InThread);
				vm::Var Var = StackPop(InThread);

				if (ArrayVar.Type != vm::VarType_Array)
				{
					vm::ExceptionThrow(InThread, vm::Exception_ArrayInvalid, ArrayVar);

					return vm::Result_ThreadExit;
				}

				if (IndexVar.Int.Value < 0 or IndexVar.Int.Value >= ArrayVar.Array.Count)
				{
					vm::ExceptionThrow(InThread, vm::Exception_ArrayIndexInvalid, ArrayVar, IndexVar);

					return vm::Result_ThreadExit;
				}

				if (ArrayVar.Array.StartIndex & ARRAY_STACK_BIT)
				{
					InThread->Stack[(ArrayVar.Array.StartIndex & ~ARRAY_STACK_BIT) + IndexVar.Int.Value] = Var;
				}
				else
				{
					InThread->StaticVars[ArrayVar.Array.StartIndex + IndexVar.Int.Value] = Var;
				}

				break;
			}
			case vm::Opcode_LD_NIL:
			{
				StackPush(InThread, MakeNullVar());

				break;
			}
			case vm::Opcode_LD_TRUE:
			{
				StackPush(InThread, MakeBoolVar(true));

				break;
			}
			case vm::Opcode_LD_FALSE:
			{
				StackPush(InThread, MakeBoolVar(false));

				break;
			}
			case vm::Opcode_LD_FUNC:
			case vm::Opcode_LD_FUNC_W:
			{
				uint32 FunctionIndex = DataUnsignedGet(InThread, PC + 1, DataSize);
				vm::Var Var;

				Var.Type = vm::VarType_Function;
				Var.Function.PackageIndex = InThread->ActivePackageIndex;
				Var.Function.FunctionIndex = FunctionIndex;

				StackPush(InThread, Var);

				break;
			}
			case vm::Opcode_LD_PLUGIN:
			case vm::Opcode_LD_PLUGIN_W:
			{
				uint32 PluginIndex = DataUnsignedGet(InThread, PC + 1, DataSize);
				vm::PluginImport* PluginImport = PluginImportPoolGet(InThread->ActiveScript, PluginIndex);
				vm::Var Var;

				Var.Type = vm::VarType_Plugin;
				Var.Plugin.PluginIndex = PluginImport->PluginIndex;
				Var.Plugin.FunctionIndex = PluginImport->FunctionIndex;

				StackPush(InThread, Var);

				break;
			}
			case vm::Opcode_LD_FUNC_FAR:
			case vm::Opcode_LD_FUNC_FAR_W:
			{
				uint32 FunctionIndex = DataUnsignedGet(InThread, PC + 1, DataSize);
				vm::FunctionImport* FunctionImport = FunctionImportPoolGet(InThread->ActiveScript, FunctionIndex);
				vm::Var Var;

				Var.Type = vm::VarType_Function;
				Var.Function.PackageIndex = FunctionImport->PackageIndex;
				Var.Function.FunctionIndex = FunctionImport->FunctionIndex;

				StackPush(InThread, Var);

				break;
			}
			case vm::Opcode_MINUS:
			{
				vm::Var Var = StackPop(InThread);

				switch (Var.Type)
				{
					case vm::VarType_Int:
					{
						Var.Int.Value = -Var.Int.Value;

						break;
					}
					case vm::VarType_Fixed:
					{
						Var.Fixed.Value = -Var.Fixed.Value;

						break;
					}
					default:
					{
						vm::ExceptionThrow(InThread, vm::Exception_TypeInvalid, Var);

						return vm::Result_ThreadExit;
					}
				}

				StackPush(InThread, Var);

				break;
			}
			case vm::Opcode_NOT:
			{
				vm::Var Var = StackPop(InThread);

				switch (Var.Type)
				{
					case vm::VarType_Int:
					{
						Var.Int.Value = ~Var.Int.Value;

						break;
					}
					default:
					{
						vm::ExceptionThrow(InThread, vm::Exception_TypeInvalid, Var);

						return vm::Result_ThreadExit;
					}
				}

				StackPush(InThread, Var);

				break;
			}
			case vm::Opcode_L_NOT:
			{
				vm::Var Var = StackPop(InThread);

				switch (Var.Type)
				{
					case vm::VarType_True:
					{
						Var.Type = vm::VarType_False;

						break;
					}
					case vm::VarType_False:
					{
						Var.Type = vm::VarType_True;

						break;
					}
					default:
					{
						vm::ExceptionThrow(InThread, vm::Exception_TypeInvalid, Var);

						return vm::Result_ThreadExit;
					}
				}

				StackPush(InThread, Var);

				break;
			}
			case vm::Opcode_ADD:
			case vm::Opcode_SUB:
			case vm::Opcode_MUL:
			case vm::Opcode_DIV:
			case vm::Opcode_MOD:
			case vm::Opcode_OR:
			case vm::Opcode_AND:
			case vm::Opcode_R_SHIFT:
			case vm::Opcode_L_SHIFT:
			case vm::Opcode_EQ:
			case vm::Opcode_NE:
			case vm::Opcode_GT:
			case vm::Opcode_LT:
			case vm::Opcode_GE:
			case vm::Opcode_LE:
			case vm::Opcode_L_OR:
			case vm::Opcode_L_AND:
			{
				vm::Var Var1 = StackPop(InThread);
				vm::Var Var2 = StackPop(InThread);
				vm::Var ResultVar = MakeNullVar();

				if (Var1.Type == vm::VarType_Null or Var2.Type == vm::VarType_Null)
				{
					switch (Opcode)
					{
						case vm::Opcode_EQ:
						{
							ResultVar = MakeBoolVar(Var1.Type == Var2.Type);

							break;
						}
						case vm::Opcode_NE:
						{
							ResultVar = MakeBoolVar(Var1.Type != Var2.Type);

							break;
						}
					}
				}
				else if (mm::OneOf(Var1.Type, vm::VarType_True, vm::VarType_False) and mm::OneOf(Var2.Type, vm::VarType_True, vm::VarType_False))
				{
					bool bValue1 = Var1.Type == vm::VarType_True;
					bool bValue2 = Var2.Type == vm::VarType_True;

					switch (Opcode)
					{
						case vm::Opcode_EQ:
						{
							ResultVar = MakeBoolVar(bValue1 == bValue2);

							break;
						}
						case vm::Opcode_NE:
						{
							ResultVar = MakeBoolVar(bValue1 != bValue2);

							break;
						}
						case vm::Opcode_L_OR:
						{
							ResultVar = MakeBoolVar(bValue1 or bValue2);

							break;
						}
						case vm::Opcode_L_AND:
						{
							ResultVar = MakeBoolVar(bValue1 and bValue2);

							break;
						}
					}
				}
				else if (Var1.Type == vm::VarType_String and Var2.Type == vm::VarType_String)
				{
					const char* Value1 = Var1.String.Value;
					const char* Value2 = Var2.String.Value;

					switch (Opcode)
					{
						case vm::Opcode_EQ:
						{
							ResultVar = MakeBoolVar(mm::String::Equals(Value1, Value2));

							break;
						}
						case vm::Opcode_NE:
						{
							ResultVar = MakeBoolVar(not mm::String::Equals(Value1, Value2));

							break;
						}
					}
				}
				else if (Var1.Type == vm::VarType_Int and Var2.Type == vm::VarType_Int)
				{
					int32 Value1 = Var1.Int.Value;
					int32 Value2 = Var2.Int.Value;

					switch (Opcode)
					{
						case vm::Opcode_EQ:
						{
							ResultVar = MakeBoolVar(Value1 == Value2);

							break;
						}
						case vm::Opcode_NE:
						{
							ResultVar = MakeBoolVar(Value1 != Value2);

							break;
						}
						case vm::Opcode_GT:
						{
							ResultVar = MakeBoolVar(Value1 > Value2);

							break;
						}
						case vm::Opcode_LT:
						{
							ResultVar = MakeBoolVar(Value1 < Value2);

							break;
						}
						case vm::Opcode_GE:
						{
							ResultVar = MakeBoolVar(Value1 >= Value2);

							break;
						}
						case vm::Opcode_LE:
						{
							ResultVar = MakeBoolVar(Value1 <= Value2);

							break;
						}
						case vm::Opcode_ADD:
						{
							ResultVar = MakeIntVar(Value1 + Value2);

							break;
						}
						case vm::Opcode_SUB:
						{
							ResultVar = MakeIntVar(Value1 - Value2);

							break;
						}
						case vm::Opcode_MUL:
						{
							ResultVar = MakeIntVar(Value1 * Value2);

							break;
						}
						case vm::Opcode_DIV:
						{
							if (not Var2.Int.Value)
							{
								vm::ExceptionThrow(InThread, vm::Exception_DivideByZero, Var1, Var2);

								return vm::Result_ThreadExit;
							}

							ResultVar = MakeIntVar(Value1 / Value2);

							break;
						}
						case vm::Opcode_MOD:
						{
							if (not Value2)
							{
								vm::ExceptionThrow(InThread, vm::Exception_DivideByZero, Var1, Var2);

								return vm::Result_ThreadExit;
							}

							ResultVar = MakeIntVar(Value1 % Value2);

							break;
						}
						case vm::Opcode_OR:
						{
							ResultVar = MakeIntVar(Value1 | Value2);

							break;
						}
						case vm::Opcode_AND:
						{
							ResultVar = MakeIntVar(Value1 & Value2);

							break;
						}
						case vm::Opcode_L_SHIFT:
						{
							ResultVar = MakeIntVar(Value1 << Value2);

							break;
						}
						case vm::Opcode_R_SHIFT:
						{
							ResultVar = MakeIntVar(Value1 >> Value2);

							break;
						}
					}
				}
				else if (mm::OneOf(Var1.Type, vm::VarType_Int, vm::VarType_Fixed) and mm::OneOf(Var2.Type, vm::VarType_Int, vm::VarType_Fixed))
				{
					float Value1 = Var1.Type == vm::VarType_Int ? Var1.Int.Value : Var1.Fixed.Value;
					float Value2 = Var2.Type == vm::VarType_Int ? Var2.Int.Value : Var2.Fixed.Value;

					switch (Opcode)
					{
						case vm::Opcode_EQ:
						{
							ResultVar = MakeBoolVar(Value1 == Value2);

							break;
						}
						case vm::Opcode_NE:
						{
							ResultVar = MakeBoolVar(Value1 != Value2);

							break;
						}
						case vm::Opcode_GT:
						{
							ResultVar = MakeBoolVar(Value1 > Value2);

							break;
						}
						case vm::Opcode_LT:
						{
							ResultVar = MakeBoolVar(Value1 < Value2);

							break;
						}
						case vm::Opcode_GE:
						{
							ResultVar = MakeBoolVar(Value1 >= Value2);

							break;
						}
						case vm::Opcode_LE:
						{
							ResultVar = MakeBoolVar(Value1 <= Value2);

							break;
						}
						case vm::Opcode_ADD:
						{
							ResultVar = MakeFixedVar(Value1 + Value2);

							break;
						}
						case vm::Opcode_SUB:
						{
							ResultVar = MakeFixedVar(Value1 - Value2);

							break;
						}
						case vm::Opcode_MUL:
						{
							ResultVar = MakeFixedVar(Value1 * Value2);

							break;
						}
						case vm::Opcode_DIV:
						{
							if (not Value2)
							{
								vm::ExceptionThrow(InThread, vm::Exception_DivideByZero, Var1, Var2);

								return vm::Result_ThreadExit;
							}

							ResultVar = MakeFixedVar(Value1 / Value2);

							break;
						}
					}
				}

				if (ResultVar.Type == vm::VarType_Null)
				{
					vm::ExceptionThrow(InThread, vm::Exception_TypeMismatch, Var1, Var2);

					return vm::Result_ThreadExit;
				}

				StackPush(InThread, ResultVar);

				break;
			}
			case vm::Opcode_JMP:
			{
				OffsetPC = DataSignedGet(InThread, PC + 1, 2);

				break;
			}
			case vm::Opcode_JPF:
			{
				vm::Var CondVar = StackPop(InThread);

				switch (CondVar.Type)
				{
					case vm::VarType_True:
					{
						break;
					}
					case vm::VarType_False:
					{
						OffsetPC = DataSignedGet(InThread, PC + 1, 2);

						break;
					}
					default:
					{
						vm::ExceptionThrow(InThread, vm::Exception_JumpCondTypeInvalid, CondVar);

						return vm::Result_ThreadExit;
					}
				}

				break;
			}
			case vm::Opcode_CALL:
			case vm::Opcode_CALL_W:
			{
				uint32 FunctionIndex = DataUnsignedGet(InThread, PC + 1, DataSize);

				FunctionCall(InThread, FunctionIndex, InThread->ActivePackageIndex, PC + 1 + DataSize);

				OffsetPC = 0;

				break;
			}
			case vm::Opcode_CALL_IND:
			{
				vm::Var CallVar = StackPop(InThread);

				switch (CallVar.Type)
				{
					case vm::VarType_Plugin:
					{
						Result = ExternalCall(InThread, PC + 1, [&]()
						{
							Ctx.Plugins[CallVar.Plugin.PluginIndex].Functions[CallVar.Plugin.FunctionIndex].Callback(InThread);
						});

						OffsetPC = 0;

						break;
					}
					case vm::VarType_Function:
					{
						uint32 ReturnPackageIndex = InThread->ActivePackageIndex;

						if (InThread->ActivePackageIndex != CallVar.Function.PackageIndex)
						{
							vm::ThreadPackageSet(InThread, CallVar.Function.PackageIndex);
						}

						FunctionCall(InThread, CallVar.Function.FunctionIndex, ReturnPackageIndex, PC + 1);

						OffsetPC = 0;

						break;
					}
					default:
					{
						vm::ExceptionThrow(InThread, vm::Exception_IndCallTypeInvalid, CallVar);

						return vm::Result_ThreadExit;
					}
				}

				break;
			}
			case vm::Opcode_RET:
			{
				vm::Var CallFrameVar = InThread->Stack[InThread->FrameSP - 3];
				vm::Var ReturnProgramVar = InThread->Stack[InThread->FrameSP - 1];
				uint32 CallArgCount = CallArgCountGet(CallFrameVar.SysAttr.Value1);
				uint32 CallReturnCount = CallReturnCountGet(CallFrameVar.SysAttr.Value1);
				uint32 ReturnFrameSP = CallFrameVar.SysAttr.Value2;
				uint32 ReturnPackageIndex = ReturnProgramVar.SysAttr.Value1;
				uint32 ReturnPC = ReturnProgramVar.SysAttr.Value2;

				InThread->PC = ReturnPC;
				InThread->SP = InThread->FrameSP - 3 - CallArgCount;
				InThread->FrameSP = ReturnFrameSP;

				if (CallReturnCount)
				{
					StackPush(InThread, InThread->Stack[SP - 1]);
				}

				vm::ThreadPackageSet(InThread, ReturnPackageIndex);

				vm::Assert(InThread->PC <= mm::Mem::Offset<vm::Code>(InThread->ActiveScript, InThread->ActiveScript->CodeOffset)->Size);
				vm::Assert(InThread->SP >= 0 and InThread->SP < InThread->StackSize);

				--InThread->CallDepth;

				OffsetPC = 0;

				break;
			}
			case vm::Opcode_NEXT:
			{
				Result = vm::Result_Yield;

				break;
			}
			case vm::Opcode_PLUGIN:
			case vm::Opcode_PLUGIN_W:
			{
				uint32 ImportIndex = DataUnsignedGet(InThread, PC + 1, DataSize);
				vm::PluginImport* Import = PluginImportPoolGet(InThread->ActiveScript, ImportIndex);

				Result = ExternalCall(InThread, PC + 1 + DataSize, [&]()
				{
					Ctx.Plugins[Import->PluginIndex].Functions[Import->FunctionIndex].Callback(InThread);
				});

				OffsetPC = 0;

				break;
			}
			case vm::Opcode_CALL_FAR:
			case vm::Opcode_CALL_FAR_W:
			{
				uint32 ReturnPackageIndex = InThread->ActivePackageIndex;
				uint32 ImportIndex = DataUnsignedGet(InThread, PC + 1, DataSize);
				vm::FunctionImport* Import = FunctionImportPoolGet(InThread->ActiveScript, ImportIndex);

				if (InThread->ActivePackageIndex != Import->PackageIndex)
				{
					vm::ThreadPackageSet(InThread, Import->PackageIndex);
				}

				FunctionCall(InThread, Import->FunctionIndex, ReturnPackageIndex, PC + 1 + DataSize);

				OffsetPC = 0;

				break;
			}
			case vm::Opcode_GET_OC:
			case vm::Opcode_GET_OC_W:
			{
				uint32 ImportIndex = DataUnsignedGet(InThread, PC + 1, DataSize);
				vm::ObjectImport* Import = ObjectImportPoolGet(InThread->ActiveScript, ImportIndex);

				Result = ExternalCall(InThread, PC + 1 + DataSize, [&]()
				{
					Ctx.Objects[Import->ObjectIndex].Constructor(InThread, Import->ObjectIndex);
				});

				OffsetPC = 0;

				break;
			}
			case vm::Opcode_GETTER:
			case vm::Opcode_GETTER_W:
			{
				uint32 PropertyNameIndex = DataUnsignedGet(InThread, PC + 1, DataSize);
				const char* PropertyName = IdPoolGet(InThread->ActiveScript, PropertyNameIndex);
				vm::Var ObjectVar = StackPop(InThread);

				if (ObjectVar.Type != vm::VarType_Object)
				{
					vm::ExceptionThrow(InThread, vm::Exception_ObjectInvalid, ObjectVar);

					return vm::Result_ThreadExit;
				}

				uint32 PropertyIndex = vm::ObjectPropertySearch(ObjectVar.Object.ObjectIndex, PropertyName);

				if (PropertyIndex == NO_INDEX)
				{
					vm::ExceptionThrow(InThread, vm::Exception_ObjectPropertyInvalid, ObjectVar, MakeStringVar(PropertyName));

					return vm::Result_ThreadExit;
				}

				if (not Ctx.Objects[ObjectVar.Object.ObjectIndex].Properties[PropertyIndex].GetCallback)
				{
					vm::ExceptionThrow(InThread, vm::Exception_ObjectPropertyOperationInvalid, ObjectVar, MakeStringVar(PropertyName));

					return vm::Result_ThreadExit;
				}

				Result = ExternalCall(InThread, PC + 1 + DataSize, [&]()
				{
					Ctx.Objects[ObjectVar.Object.ObjectIndex].Properties[PropertyIndex].GetCallback(InThread, ObjectVar.Object.ObjectIndex, ObjectVar.Object.Value);
				});

				OffsetPC = 0;

				break;
			}
			case vm::Opcode_SETTER:
			case vm::Opcode_SETTER_W:
			{
				uint32 PropertyNameIndex = DataUnsignedGet(InThread, PC + 1, DataSize);
				const char* PropertyName = IdPoolGet(InThread->ActiveScript, PropertyNameIndex);
				vm::Var ObjectVar = StackPop(InThread);

				if (ObjectVar.Type != vm::VarType_Object)
				{
					vm::ExceptionThrow(InThread, vm::Exception_ObjectInvalid, ObjectVar);

					return vm::Result_ThreadExit;
				}

				uint32 PropertyIndex = vm::ObjectPropertySearch(ObjectVar.Object.ObjectIndex, PropertyName);

				if (PropertyIndex == NO_INDEX)
				{
					vm::ExceptionThrow(InThread, vm::Exception_ObjectPropertyInvalid, ObjectVar, MakeStringVar(PropertyName));

					return vm::Result_ThreadExit;
				}

				if (not Ctx.Objects[ObjectVar.Object.ObjectIndex].Properties[PropertyIndex].SetCallback)
				{
					vm::ExceptionThrow(InThread, vm::Exception_ObjectPropertyOperationInvalid, ObjectVar, MakeStringVar(PropertyName));

					return vm::Result_ThreadExit;
				}

				Result = ExternalCall(InThread, PC + 1 + DataSize, [&]()
				{
					Ctx.Objects[ObjectVar.Object.ObjectIndex].Properties[PropertyIndex].SetCallback(InThread, ObjectVar.Object.ObjectIndex, ObjectVar.Object.Value);
				});

				OffsetPC = 0;

				break;
			}
			case vm::Opcode_SEND:
			case vm::Opcode_SEND_W:
			{
				uint32 FunctionNameIndex = DataUnsignedGet(InThread, PC + 1, DataSize);
				const char* FunctionName = IdPoolGet(InThread->ActiveScript, FunctionNameIndex);
				vm::Var ObjectVar = StackPop(InThread);

				if (ObjectVar.Type != vm::VarType_Object)
				{
					vm::ExceptionThrow(InThread, vm::Exception_ObjectInvalid, ObjectVar);

					return vm::Result_ThreadExit;
				}

				uint32 FunctionIndex = vm::ObjectFunctionSearch(ObjectVar.Object.ObjectIndex, FunctionName);
				bool bBuiltin = false;

				if (FunctionIndex == NO_INDEX)
				{
					FunctionIndex = vm::ObjectBuiltinSearch(FunctionName);
					bBuiltin = true;
				}

				if (FunctionIndex == NO_INDEX)
				{
					vm::ExceptionThrow(InThread, vm::Exception_ObjectFunctionInvalid, ObjectVar, MakeStringVar(FunctionName));

					return vm::Result_ThreadExit;
				}

				Result = ExternalCall(InThread, PC + 1 + DataSize, [&]()
				{
					if (bBuiltin)
					{
						Ctx.ObjectBuiltins[FunctionIndex].Callback(InThread, ObjectVar.Object.ObjectIndex, ObjectVar.Object.Value);
					}
					else
					{
						Ctx.Objects[ObjectVar.Object.ObjectIndex].Functions[FunctionIndex].Callback(InThread, ObjectVar.Object.ObjectIndex, ObjectVar.Object.Value);
					}
				});

				OffsetPC = 0;

				break;
			}
			case vm::Opcode_TYPEOF:
			{
				vm::Var Var = StackPop(InThread);
				const char* TypeName = TypeInfos[Var.Type].Name;

				StackPush(InThread, MakeStringVar(TypeName));

				break;
			}
			case vm::Opcode_SIZEOF:
			{
				vm::Var Var = StackPop(InThread);
				uint32 Size = 1;

				if (Var.Type == vm::VarType_Array)
				{
					Size = Var.Array.Count;
				}

				StackPush(InThread, MakeIntVar(Size));

				break;
			}
			case vm::Opcode_SWITCH:
			{
				vm::Var SwitchVar = StackPop(InThread);
				int32 Start = 0;
				int32 End = DataSignedGet(InThread, PC + 1, 1);

				OffsetPC = DataSignedGet(InThread, PC + 2, 4);

				while (Start < End)
				{
					int32 Middle = (Start + End) / 2;
					int32 SwitchValue = DataSignedGet(InThread, PC + 6 + (8 * Middle), 4);

					if (SwitchVar.Int.Value > SwitchValue)
					{
						Start = Middle + 1;
					}
					else if (SwitchVar.Int.Value < SwitchValue)
					{
						End = Middle;
					}
					else
					{
						OffsetPC = DataSignedGet(InThread, PC + 6 + 4 + (8 * Middle), 4);

						break;
					}
				}

				break;
			}
			case vm::Opcode_INC:
			{
				vm::Var Var = StackPop(InThread);

				switch (Var.Type)
				{
					case vm::VarType_Int:
					{
						Var.Int.Value++;

						break;
					}
					default:
					{
						vm::ExceptionThrow(InThread, vm::Exception_TypeInvalid, Var);

						return vm::Result_ThreadExit;
					}
				}

				StackPush(InThread, Var);

				break;
			}
			case vm::Opcode_DEC:
			{
				vm::Var Var = StackPop(InThread);

				switch (Var.Type)
				{
					case vm::VarType_Int:
					{
						--Var.Int.Value;

						break;
					}
					default:
					{
						vm::ExceptionThrow(InThread, vm::Exception_TypeInvalid, Var);

						return vm::Result_ThreadExit;
					}
				}

				StackPush(InThread, Var);

				break;
			}
			case vm::Opcode_EXIT:
			{
				Result = vm::Result_ThreadExit;
				OffsetPC = 0;

				break;
			}
			case vm::Opcode_BP:
			{
				__debugbreak();

				break;
			}
			default:
			{
				vm::Halt();

				Result = vm::Result_ThreadExit;

				break;
			}
		}

		if (Result == vm::Result_Wait)
		{
			InThread->PC = PC;
			InThread->Flags |= vm::ThreadFlag_Wait;
		}
		else
		{
			InThread->PC += OffsetPC;
			InThread->Flags &= ~vm::ThreadFlag_Wait;
			InThread->WorkIndex = 0;
		}

		if (not InThread->ActiveScript)
		{
			Result = vm::Result_ThreadExit;
		}
	}

	return Result;
}

uint16 vm::PackageRegister(vm::Script* InScript)
{
	uint16 PackageIndex = vm::PackageSearchIndex(InScript);

	if (PackageIndex != NO_INDEX)
	{
		return PackageIndex;
	}

	for (uint32 i = 0; i < vm::PACKAGE_MAX; ++i)
	{
		if (not Ctx.Packages[i].Script)
		{
			Ctx.Packages[i].Script = InScript;

			return i;
		}
	}

	return NO_INDEX;
}

vm::Package* vm::PackageSearch(vm::Script* InScript)
{
	for (uint32 i = 0; i < vm::PACKAGE_MAX; ++i)
	{
		if (Ctx.Packages[i].Script == InScript)
		{
			return &Ctx.Packages[i];
		}
	}

	return nullptr;
}

uint16 vm::PackageSearchIndex(vm::Script* InScript)
{
	for (uint32 i = 0; i < vm::PACKAGE_MAX; ++i)
	{
		if (Ctx.Packages[i].Script == InScript)
		{
			return i;
		}
	}

	return NO_INDEX;
}

vm::Thread* vm::ThreadSearch(uint32 InThreadId)
{
	for (uint32 i = 0; i < vm::THREAD_MAX; ++i)
	{
		vm::Thread* Thread = &Ctx.Threads[i];

		if (Thread->ActiveScript and Thread->ThreadId == InThreadId)
		{
			return Thread;
		}
	}

	return nullptr;
}

bool vm::ThreadEnd(uint32 InThreadId)
{
	vm::Thread* Thread = ThreadSearch(InThreadId);

	if (not Thread)
	{
		return false;
	}

	Thread->ActiveScript = nullptr;

	return true;
}

bool vm::ThreadSleep(uint32 InThreadId)
{
	vm::Thread* Thread = ThreadSearch(InThreadId);

	if (not Thread)
	{
		return false;
	}

	Thread->Flags |= vm::ThreadFlag_Sleep;

	return true;
}

void vm::ThreadSleepAll(vm::Script* InScript)
{
	for (uint32 i = 0; i < vm::THREAD_MAX; ++i)
	{
		vm::Thread* Thread = &Ctx.Threads[i];

		if (Thread->ActiveScript == InScript)
		{
			Thread->Flags |= vm::ThreadFlag_Sleep;
		}
	}
}

bool vm::ThreadWake(uint32 InThreadId)
{
	vm::Thread* Thread = ThreadSearch(InThreadId);

	if (not Thread)
	{
		return false;
	}

	Thread->Flags &= ~vm::ThreadFlag_Sleep;

	return true;
}

void vm::ThreadWakeAll(vm::Script* InScript)
{
	for (uint32 i = 0; i < vm::THREAD_MAX; ++i)
	{
		vm::Thread* Thread = &Ctx.Threads[i];

		if (Thread->ActiveScript == InScript)
		{
			Thread->Flags &= ~vm::ThreadFlag_Sleep;
		}
	}
}

bool vm::ThreadIsAlive(uint32 InThreadId)
{
	return vm::ThreadSearch(InThreadId);
}

bool vm::ThreadIsFinish(vm::Script* InScript)
{
	for (uint32 i = 0; i < vm::THREAD_MAX; ++i)
	{
		vm::Thread* Thread = &Ctx.Threads[i];

		if (Thread->ActiveScript == InScript)
		{
			return false;
		}
	}

	return true;
}

void vm::ThreadPackageSet(vm::Thread* InThread, uint32 InPackageIndex)
{
	InThread->ActivePackageIndex = InPackageIndex;
	InThread->ActiveScript = Ctx.Packages[InPackageIndex].Script;

	vm::Pool* StaticVarsPool = mm::Mem::Offset<vm::Pool>(InThread->ActiveScript, InThread->ActiveScript->StaticVarsOffset);
	vm::Code* Code = mm::Mem::Offset<vm::Code>(InThread->ActiveScript, InThread->ActiveScript->CodeOffset);

	InThread->Code = mm::Mem::Offset<uint8>(Code, Code->Offset);

	if (StaticVarsPool->Count > 0)
	{
		InThread->StaticVars = PoolGet<vm::Var>(StaticVarsPool, 0);
	}
	else
	{
		InThread->StaticVars = nullptr;
	}
}

void vm::ThreadDump(vm::Thread* InThread)
{
	uint32 SP = InThread->FrameSP;
	uint32 PC = InThread->PC;
	uint32 PackageIndex = InThread->ActivePackageIndex;
	vm::Script* Script = InThread->ActiveScript;
	const OpcodeInfo& OpcodeInfo = OpcodeInfos[*mm::Mem::Offset<uint8>(InThread->Code, PC)];

	if (OpcodeInfo.DataSize)
	{
		mm::Log::Info("VM", "%s, %d", OpcodeInfo.Name, DataSignedGet(InThread, PC + 1, OpcodeInfo.DataSize));
	}
	else
	{
		mm::Log::Info("VM", "%s", OpcodeInfo.Name);
	}

	for (uint32 i = 0; i <= InThread->CallDepth; ++i)
	{
		vm::Function* Function = nullptr;
		vm::Pool* FunctionPool = mm::Mem::Offset<vm::Pool>(Script, Script->FunctionsOffset);

		for (uint32 j = 0; j < FunctionPool->Count; ++j)
		{
			vm::Function* IterFunction = PoolGet<vm::Function>(FunctionPool, j);

			if (PC >= IterFunction->StartPC and PC <= IterFunction->EndPC)
			{
				Function = IterFunction;

				break;
			}
		}

		if (not Function)
		{
			mm::Log::Info("VM", "[%04x]", PC);
		}
		else if (Ctx.Packages[PackageIndex].Name)
		{
			mm::Log::Info("VM", "[%04x] %s:%s", PC, Ctx.Packages[PackageIndex].Name, IdPoolGet(Script, Function->NameIndex));
		}
		else
		{
			mm::Log::Info("VM", "[%04x] %s", PC, IdPoolGet(Script, Function->NameIndex));
		}

		if (i < InThread->CallDepth)
		{
			vm::Var CallFrameVar = InThread->Stack[SP - 3];

			MM_ASSERT(CallFrameVar.Type == vm::VarType_SysAttr);

			vm::Var CallProgramVar = InThread->Stack[SP - 2];

			MM_ASSERT(CallProgramVar.Type == vm::VarType_SysAttr);

			SP = CallFrameVar.SysAttr.Value2;
			PC = CallProgramVar.SysAttr.Value2;
			PackageIndex = CallProgramVar.SysAttr.Value1;
			Script = Ctx.Packages[PackageIndex].Script;

			MM_ASSERT(Script);
		}
		else
		{
			MM_ASSERT(not SP);
		}
	}
}

bool vm::ArgOmitCheck(vm::Thread* InThread, uint32 InIndex)
{
	uint32 CallArgCount = ArgCountGet(InThread);

	vm::Assert(InIndex > 0);

	if (InIndex > CallArgCount)
	{
		return true;
	}

	vm::Var ArgVar = InThread->Stack[InThread->SP - InIndex - 1];

	return ArgVar.Type == vm::VarType_Null;
}

vm::Var vm::ArgGet(vm::Thread* InThread, uint32 InIndex)
{
	uint32 CallArgCount = ArgCountGet(InThread);

	vm::Assert(InIndex > 0 and InIndex <= CallArgCount);

	return InThread->Stack[InThread->SP - InIndex - 1];
}

int32 vm::ArgIntGet(vm::Thread* InThread, uint32 InIndex)
{
	vm::Var Var = vm::ArgGet(InThread, InIndex);

	switch (Var.Type)
	{
		case vm::VarType_Int:
			return Var.Int.Value;
		case vm::VarType_Fixed:
			return Var.Fixed.Value;
	}

	vm::ArgError(InThread, InIndex);

	return 0;
}

float vm::ArgFixedGet(vm::Thread* InThread, uint32 InIndex)
{
	vm::Var Var = vm::ArgGet(InThread, InIndex);

	switch (Var.Type)
	{
		case vm::VarType_Fixed:
			return Var.Fixed.Value;
		case vm::VarType_Int:
			return Var.Int.Value;
	}

	vm::ArgError(InThread, InIndex);

	return 0.0f;
}

bool vm::ArgBoolGet(vm::Thread* InThread, uint32 InIndex)
{
	vm::Var Var = vm::ArgGet(InThread, InIndex);

	switch (Var.Type)
	{
		case vm::VarType_True:
			return true;
		case vm::VarType_False:
			return false;
	}

	vm::ArgError(InThread, InIndex);

	return false;
}

const char* vm::ArgStringGet(vm::Thread* InThread, uint32 InIndex)
{
	vm::Var Var = vm::ArgGet(InThread, InIndex);

	switch (Var.Type)
	{
		case vm::VarType_String:
			return Var.String.Value;
	}

	vm::ArgError(InThread, InIndex);

	return nullptr;
}

int32 vm::ArgIntOptGet(vm::Thread* InThread, uint32 InIndex, int32 InDefault)
{
	if (vm::ArgOmitCheck(InThread, InIndex))
	{
		return InDefault;
	}
	else
	{
		return vm::ArgIntGet(InThread, InIndex);
	}
}

float vm::ArgFixedOptGet(vm::Thread* InThread, uint32 InIndex, float InDefault)
{
	if (vm::ArgOmitCheck(InThread, InIndex))
	{
		return InDefault;
	}
	else
	{
		return vm::ArgFixedGet(InThread, InIndex);
	}
}

bool vm::ArgBoolOptGet(vm::Thread* InThread, uint32 InIndex, bool bInDefault)
{
	if (vm::ArgOmitCheck(InThread, InIndex))
	{
		return bInDefault;
	}
	else
	{
		return vm::ArgBoolGet(InThread, InIndex);
	}
}

const char* vm::ArgStringOptGet(vm::Thread* InThread, uint32 InIndex, const char* InDefault)
{
	if (vm::ArgOmitCheck(InThread, InIndex))
	{
		return InDefault;
	}
	else
	{
		return vm::ArgStringGet(InThread, InIndex);
	}
}

uint32 vm::ArgCountGet(vm::Thread* InThread)
{
	vm::Var CallVar = StackPeek(InThread);

	return CallArgCountGet(CallVar.Int.Value);
}

void vm::ArgError(vm::Thread* InThread, uint32 InIndex)
{
	vm::Opcode Opcode = *mm::Mem::Offset<vm::Opcode>(InThread->Code, InThread->PC);

	if (mm::OneOf(Opcode, vm::Opcode_PLUGIN, vm::Opcode_PLUGIN_W))
	{
		vm::ExceptionThrow(InThread, vm::Exception_PluginArgError, InThread->Stack[InThread->SP - InIndex - 1]);
	}
	else
	{
		vm::ExceptionThrow(InThread, vm::Exception_ObjectArgError, InThread->Stack[InThread->SP - InIndex - 1]);
	}
}

void vm::RetValPushBool(vm::Thread* InThread, bool bInValue)
{
	vm::RetValPush(InThread, MakeBoolVar(bInValue));
}

void vm::RetValPushInt(vm::Thread* InThread, int32 InValue)
{
	vm::RetValPush(InThread, MakeIntVar(InValue));
}

void vm::RetValPushFixed(vm::Thread* InThread, float InValue)
{
	vm::RetValPush(InThread, MakeFixedVar(InValue));
}

void vm::RetValPushString(vm::Thread* InThread, const char* InValue)
{
	vm::RetValPush(InThread, MakeStringVar(InValue));
}

void vm::RetValPushObject(vm::Thread* InThread, uint32 InIndex, void* InValue)
{
	vm::RetValPush(InThread, MakeObjectVar(InIndex, InValue));
}

void vm::RetValPush(vm::Thread* InThread, const vm::Var& InVar)
{
	if (InThread->bWaitMode)
	{
		return;
	}

	InThread->ReturnCount++;

	StackPush(InThread, InVar);
}

static vm::FunctionImport vm::FunctionSearch(const char* InPackageName, const char* InFunctionName)
{
	vm::FunctionImport Import;

	Import.PackageIndex = NO_INDEX;
	Import.FunctionIndex = NO_INDEX;

	for (uint32 i = 0; i < vm::PACKAGE_MAX; ++i)
	{
		const vm::Package& Package = Ctx.Packages[i];

		if (Package.Name and mm::String::Equals(InPackageName, Package.Name))
		{
			Import.PackageIndex = i;

			vm::Pool* FunctionPool = mm::Mem::Offset<vm::Pool>(Package.Script, Package.Script->FunctionsOffset);

			for (uint32 j = 0; j < FunctionPool->Count; ++j)
			{
				vm::Function* Function = PoolGet<vm::Function>(FunctionPool, j);

				if (mm::String::Equals(InFunctionName, IdPoolGet(Package.Script, Function->NameIndex)))
				{
					Import.FunctionIndex = j;

					break;
				}
			}

			break;
		}
	}

	return Import;
}

static vm::PluginImport vm::PluginSearch(const char* InPluginName, const char* InFunctionName)
{
	vm::PluginImport Import;

	Import.PluginIndex = NO_INDEX;
	Import.FunctionIndex = NO_INDEX;

	for (uint32 i = 0; i < vm::PLUGIN_MAX; ++i)
	{
		const vm::Plugin& Plugin = Ctx.Plugins[i];

		if (Plugin.Name and mm::String::Equals(InPluginName, Plugin.Name))
		{
			Import.PluginIndex = i;

			for (uint32 j = 0; Plugin.Functions[j].Name; ++j)
			{
				if (mm::String::Equals(InFunctionName, Plugin.Functions[j].Name))
				{
					Import.FunctionIndex = j;

					break;
				}
			}

			break;
		}
	}

	return Import;
}

vm::ObjectImport vm::ObjectSearch(const char* InName)
{
	vm::ObjectImport Import;

	Import.ObjectIndex = NO_INDEX;

	for (uint32 i = 0; i < vm::OBJECT_MAX; ++i)
	{
		const vm::Object& Object = Ctx.Objects[i];

		if (Object.Name and mm::String::Equals(InName, Object.Name))
		{
			Import.ObjectIndex = i;

			break;
		}
	}

	return Import;
}

uint32 vm::ObjectPropertySearch(uint32 InObjectIndex, const char* InName)
{
	const vm::Object& Object = Ctx.Objects[InObjectIndex];

	if (not Object.Properties)
	{
		return NO_INDEX;
	}

	uint32 NameHash = mm::String::Hash(InName);

	for (uint32 i = 0; Object.Properties[i].Name; ++i)
	{
		if (NameHash == Object.Properties[i].NameHash)
		{
			return i;
		}
	}

	return NO_INDEX;
}

uint32 vm::ObjectFunctionSearch(uint32 InObjectIndex, const char* InName)
{
	const vm::Object& Object = Ctx.Objects[InObjectIndex];

	if (not Object.Functions)
	{
		return NO_INDEX;
	}

	uint32 NameHash = mm::String::Hash(InName);

	for (uint32 i = 0; Object.Functions[i].Name; ++i)
	{
		if (NameHash == Object.Functions[i].NameHash)
		{
			return i;
		}
	}

	return NO_INDEX;
}

uint32 vm::ObjectBuiltinSearch(const char* InName)
{
	if (not Ctx.ObjectBuiltins)
	{
		return NO_INDEX;
	}

	uint32 NameHash = mm::String::Hash(InName);

	for (uint32 i = 0; Ctx.ObjectBuiltins[i].Name; ++i)
	{
		if (NameHash == Ctx.ObjectBuiltins[i].NameHash)
		{
			return i;
		}
	}

	return NO_INDEX;
}

const char* vm::ObjectGetName(uint32 InObjectIndex)
{
	return Ctx.Objects[InObjectIndex].Name;
}

void vm::ExceptionThrow(vm::Thread* InThread, vm::Exception InException)
{
	InThread->Exception = InException;
	InThread->ExceptionPc = InThread->PC;

	mm::Log::Error("VM", "EXCEPTION: %d", InException);

	vm::ThreadDump(InThread);

	__debugbreak();
}

void vm::ExceptionThrow(vm::Thread* InThread, vm::Exception InException, const vm::Var& InVar1)
{
	InThread->ExceptionVar1 = InVar1;

	vm::ExceptionThrow(InThread, InException);
}

void vm::ExceptionThrow(vm::Thread* InThread, vm::Exception InException, const vm::Var& InVar1, const vm::Var& InVar2)
{
	InThread->ExceptionVar1 = InVar1;
	InThread->ExceptionVar2 = InVar2;

	vm::ExceptionThrow(InThread, InException);
}

uint16 vm::WorkIndexGet(vm::Thread* InThread)
{
	return InThread->WorkIndex;
}

void vm::WorkIndexSet(vm::Thread* InThread, uint16 InIndex)
{
	InThread->WorkIndex = InIndex;
}

uint32 vm::WorkValueGet(vm::Thread* InThread, uint16 InIndex)
{
	MM_ASSERT(InIndex < vm::WORK_VALUE_MAX);

	return InThread->WorkValues[InIndex];
}

void vm::WorkValueSet(vm::Thread* InThread, uint16 InIndex, uint32 InValue)
{
	MM_ASSERT(InIndex < vm::WORK_VALUE_MAX);

	InThread->WorkValues[InIndex] = InValue;
}

vm::Thread* vm::ThreadCreate(vm::Script* InScript, uint32 InFunctionIndex)
{
	uint32 ThreadIndex = NO_INDEX;

	for (uint32 i = 0; i < vm::THREAD_MAX; ++i)
	{
		if (not Ctx.Threads[i].ActiveScript)
		{
			ThreadIndex = i;

			break;
		}
	}

	if (ThreadIndex == NO_INDEX)
	{
		return nullptr;
	}

	uint16 PackageIndex = vm::PackageSearchIndex(InScript);

	if (PackageIndex == NO_INDEX)
	{
		return nullptr;
	}

	vm::Thread* Thread = &Ctx.Threads[ThreadIndex];

	for (uint32 i = 0; i < vm::THREAD_MAX; ++i)
	{
		if (not Ctx.ActiveThreads[i])
		{
			Ctx.ActiveThreads[i] = Thread;

			break;
		}
	}

	vm::Function* Function = FunctionPoolGet(InScript, InFunctionIndex);

	Thread->PC = Function->StartPC;
	Thread->SP = 0;
	Thread->FrameSP = 0;
	Thread->Exception = vm::Exception_None;
	Thread->ExceptionPc = 0;
	Thread->EntryPackageIndex = PackageIndex;
	Thread->EntryFunctionIndex = InFunctionIndex;

	vm::ThreadPackageSet(Thread, PackageIndex);

	Thread->Stack = Ctx.Stacks[ThreadIndex].Vars;
	Thread->StackSize = vm::STACK_MAX;
	Thread->ThreadId = Ctx.ThreadIdCounter.Next();
	Thread->Flags = vm::ThreadFlag_None;
	Thread->CallDepth = 0;
	Thread->bWaitMode = false;
	Thread->WorkIndex = 0;

	for (uint32 i = 0; i < vm::WORK_VALUE_MAX; ++i)
	{
		Thread->WorkValues[i] = 0;
	}

	return Thread;
}
