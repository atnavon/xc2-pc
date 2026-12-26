#pragma once

#include "vm.h"

#include "mm/Counter.h"

MM_NAMESPACE(vm)

#pragma pack(push, 4)

inline constexpr uint32 SB_MAGIC = '  BS';

enum Opcode : uint8
{
	Opcode_NOP,
	Opcode_CONST_0,
	Opcode_CONST_1,
	Opcode_CONST_2,
	Opcode_CONST_3,
	Opcode_CONST_4,
	Opcode_CONST_I,
	Opcode_CONST_I_W,
	Opcode_POOL_INT,
	Opcode_POOL_INT_W,
	Opcode_POOL_FIXED,
	Opcode_POOL_FIXED_W,
	Opcode_POOL_STR,
	Opcode_POOL_STR_W,
	Opcode_LD,
	Opcode_ST,
	Opcode_LD_ARG,
	Opcode_ST_ARG,
	Opcode_ST_ARG_OMIT,
	Opcode_LD_0,
	Opcode_LD_1,
	Opcode_LD_2,
	Opcode_LD_3,
	Opcode_ST_0,
	Opcode_ST_1,
	Opcode_ST_2,
	Opcode_ST_3,
	Opcode_LD_ARG_0,
	Opcode_LD_ARG_1,
	Opcode_LD_ARG_2,
	Opcode_LD_ARG_3,
	Opcode_ST_ARG_0,
	Opcode_ST_ARG_1,
	Opcode_ST_ARG_2,
	Opcode_ST_ARG_3,
	Opcode_LD_STATIC,
	Opcode_LD_STATIC_W,
	Opcode_ST_STATIC,
	Opcode_ST_STATIC_W,
	Opcode_LD_AR,
	Opcode_ST_AR,
	Opcode_LD_NIL,
	Opcode_LD_TRUE,
	Opcode_LD_FALSE,
	Opcode_LD_FUNC,
	Opcode_LD_FUNC_W,
	Opcode_LD_PLUGIN,
	Opcode_LD_PLUGIN_W,
	Opcode_LD_FUNC_FAR,
	Opcode_LD_FUNC_FAR_W,
	Opcode_MINUS,
	Opcode_NOT,
	Opcode_L_NOT,
	Opcode_ADD,
	Opcode_SUB,
	Opcode_MUL,
	Opcode_DIV,
	Opcode_MOD,
	Opcode_OR,
	Opcode_AND,
	Opcode_R_SHIFT,
	Opcode_L_SHIFT,
	Opcode_EQ,
	Opcode_NE,
	Opcode_GT,
	Opcode_LT,
	Opcode_GE,
	Opcode_LE,
	Opcode_L_OR,
	Opcode_L_AND,
	Opcode_JMP,
	Opcode_JPF,
	Opcode_CALL,
	Opcode_CALL_W,
	Opcode_CALL_IND,
	Opcode_RET,
	Opcode_NEXT,
	Opcode_PLUGIN,
	Opcode_PLUGIN_W,
	Opcode_CALL_FAR,
	Opcode_CALL_FAR_W,
	Opcode_GET_OC,
	Opcode_GET_OC_W,
	Opcode_GETTER,
	Opcode_GETTER_W,
	Opcode_SETTER,
	Opcode_SETTER_W,
	Opcode_SEND,
	Opcode_SEND_W,
	Opcode_TYPEOF,
	Opcode_SIZEOF,
	Opcode_SWITCH,
	Opcode_INC,
	Opcode_DEC,
	Opcode_EXIT,
	Opcode_BP,
	Opcode_COUNT,
};

enum VarType : uint8
{
	VarType_Null,
	VarType_True,
	VarType_False,
	VarType_Int,
	VarType_Fixed,
	VarType_String,
	VarType_Array,
	VarType_Function,
	VarType_Plugin,
	VarType_Object,
	VarType_SysAttr,
};

struct VarInt
{
	vm::VarType Type;
	int32 Value;
};

struct VarFixed
{
	vm::VarType Type;
	float Value;
};

struct VarString
{
	vm::VarType Type;
	uint16 Length;
	const char* Value;
};

struct VarArray
{
	vm::VarType Type;
	uint16 Count;
	uint32 StartIndex;
};

struct VarFunction
{
	vm::VarType Type;
	uint16 PackageIndex;
	uint32 FunctionIndex;
};

struct VarPlugin
{
	vm::VarType Type;
	uint16 PluginIndex;
	uint32 FunctionIndex;
};

struct VarObject
{
	vm::VarType Type;
	uint16 ObjectIndex;
	void* Value;
};

struct VarSysAttr
{
	vm::VarType Type;
	uint16 Value1;
	uint32 Value2;
};

union Var
{
	vm::VarType Type;
	vm::VarInt Int;
	vm::VarFixed Fixed;
	vm::VarString String;
	vm::VarArray Array;
	vm::VarFunction Function;
	vm::VarPlugin Plugin;
	vm::VarObject Object;
	vm::VarSysAttr SysAttr;
};

static_assert(sizeof(vm::Var) == 12);

struct Pool
{
	uint32 Offset;
	uint32 Count;
};

struct IndexPool
{
	uint32 Offset;
	uint32 Count;
	uint32 IndexSize;
};

struct Code
{
	uint32 Offset;
	uint32 EntryFunctionIndex;
	uint32 Size;
};

struct Function
{
	uint16 NameIndex;
	uint16 ArgCount;
	uint16 ReturnCount;
	uint16 LocalCount;
	uint16 LocalPoolIndex;
	MM_UNUSED_FIELD(uint16);
	uint32 StartPC;
	uint32 EndPC;
};

struct PluginImport
{
	uint16 PluginIndex;
	uint16 FunctionIndex;
};

struct ObjectImport
{
	uint16 ObjectIndex;
};

struct FunctionImport
{
	uint16 PackageIndex;
	uint16 FunctionIndex;
};

enum ScriptFlags : uint8
{
	ScriptFlag_None = 0x0,
	ScriptFlag_Scramble = 0x2,
};

enum ScriptLinkFlags : uint8
{
	ScriptLinkFlag_None = 0x0,
	ScriptLinkFlag_Linked = 0x1,
};

struct Script
{
	uint32 Magic;
	uint8 Version;
	MM_UNUSED_FIELD(uint8);
	vm::ScriptFlags Flags;
	vm::ScriptLinkFlags LinkFlags;
	uint32 CodeOffset;
	uint32 IdsOffset;
	uint32 IntValuesOffset;
	uint32 FixedValuesOffset;
	uint32 StringsOffset;
	uint32 FunctionsOffset;
	uint32 PluginImportsOffset;
	uint32 ObjectImportsOffset;
	uint32 FunctionImportsOffset;
	uint32 StaticVarsOffset;
	uint32 LocalVarPoolsOffset;
	uint32 SysAttrsOffset;
	uint32 UsrAttrsOffset;
	uint32 SymbolsOffset;
};

constexpr uint32 STACK_MAX = 128;

struct Stack
{
	vm::Var Vars[vm::STACK_MAX];
};

enum Result : uint8
{
	Result_Continue,
	Result_Wait,
	Result_Yield,
	Result_ThreadExit,
};

enum Exception : uint8
{
	Exception_None,
	Exception_PluginArgError,
	Exception_ObjectArgError,
	Exception_DivideByZero,
	Exception_ArrayInvalid,
	Exception_ArrayIndexInvalid,
	Exception_TypeInvalid,
	Exception_TypeMismatch,
	Exception_ReturnCountInvalid,
	Exception_JumpCondTypeInvalid,
	Exception_IndCallTypeInvalid,
	Exception_ObjectInvalid,
	Exception_ObjectFunctionInvalid,
	Exception_ObjectPropertyInvalid,
	Exception_ObjectPropertyOperationInvalid,
};

enum ThreadFlags : uint32
{
	ThreadFlag_None = 0x0,
	ThreadFlag_Wait = 0x1,
	ThreadFlag_Sleep = 0x80000000,
};

constexpr uint32 WORK_VALUE_MAX = 3;

struct Thread
{
	uint32 PC;
	int32 SP;
	int32 FrameSP;
	vm::Script* ActiveScript;
	uint16 ActivePackageIndex;
	uint16 EntryPackageIndex;
	uint32 EntryFunctionIndex;
	void* Code;
	vm::Var* Stack;
	int32 StackSize;
	vm::Var* StaticVars;
	vm::Exception Exception;
	uint32 ExceptionPc;
	vm::Var ExceptionVar1;
	vm::Var ExceptionVar2;
	uint32 ThreadId;
	vm::ThreadFlags Flags;
	bool bWaitMode;
	uint8 ReturnCount;
	uint16 CallDepth;
	uint16 WorkIndex;
	uint32 WorkValues[vm::WORK_VALUE_MAX];
};

struct Package
{
	vm::Script* Script;
	const char* Name;
};

struct PluginFunction
{
	const char* Name;
	void(*Callback)(vm::Thread*);
};

struct Plugin
{
	const char* Name;
	vm::PluginFunction* Functions;
};

struct ObjectProperty
{
	const char* Name;
	void(*GetCallback)(vm::Thread*, uint32, void*);
	void(*SetCallback)(vm::Thread*, uint32, void*);
	uint32 NameHash;
};

struct ObjectFunction
{
	const char* Name;
	void(*Callback)(vm::Thread*, uint32, void*);
	uint32 NameHash;
};

struct Object
{
	const char* Name;
	void(*Constructor)(vm::Thread*, uint32);
	vm::ObjectProperty* Properties;
	vm::ObjectFunction* Functions;
};

constexpr uint32 THREAD_MAX = 32;
constexpr uint32 PACKAGE_MAX = 32;
constexpr uint32 PLUGIN_MAX = 48;
constexpr uint32 OBJECT_MAX = 48;

struct Context
{
	vm::Package Packages[vm::PACKAGE_MAX];
	vm::Thread* CurrentThread = nullptr;
	vm::Thread* ActiveThreads[vm::THREAD_MAX];
	vm::Thread Threads[vm::THREAD_MAX];
	vm::Plugin Plugins[vm::PLUGIN_MAX];
	vm::Object Objects[vm::OBJECT_MAX];
	vm::Stack Stacks[vm::THREAD_MAX];
	vm::ObjectFunction* ObjectBuiltins = nullptr;
	mm::FixedCounter<uint32, 1, UINT32_MAX> ThreadIdCounter;
};

#pragma pack(pop)

MM_NAMESPACE_END()
