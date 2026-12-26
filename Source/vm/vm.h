#pragma once

#include "mm/mm.h"

MM_NAMESPACE(vm)

MM_NAMESPACE_END()

// FWDECL_START
MM_NAMESPACE(vm)
enum Exception : uint8;
enum Opcode : uint8;
enum Result : uint8;
enum ScriptFlags : uint8;
enum ScriptLinkFlags : uint8;
enum ThreadFlags : uint32;
enum VarType : uint8;
struct Code;
struct Context;
struct Function;
struct FunctionImport;
struct IndexPool;
struct Object;
struct ObjectFunction;
struct ObjectImport;
struct ObjectProperty;
struct Package;
struct Plugin;
struct PluginFunction;
struct PluginImport;
struct Pool;
struct Script;
struct Stack;
struct Thread;
struct VarArray;
struct VarFixed;
struct VarFunction;
struct VarInt;
struct VarObject;
struct VarPlugin;
struct VarString;
struct VarSysAttr;
union Var;
MM_NAMESPACE_END()
// FWDECL_END
