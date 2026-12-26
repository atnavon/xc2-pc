#pragma once

#include "mm/mm.h"

MM_NAMESPACE(idcoli)

inline mm::MemHandle Mem_Proc;

inline uint8 DblNow = 0;
inline uint8 DblNext = 1;

MM_NAMESPACE_END()

// FWDECL_START
MM_NAMESPACE(idcoli)
enum CheckType : uint8;
enum GrandMoveObjFlag : uint8;
enum MaterialFlags : uint32;
enum ObjAttr : uint8;
enum ObjFlag : uint8;
enum ObjState : uint8;
enum ObjType : uint8;
enum PrimitiveType : uint32;
enum ResultType : uint8;
struct AABB;
struct DataPart;
struct GrandPart;
struct GrandWork;
struct GridIterator;
struct Hit;
struct Input;
struct Material;
struct OBB;
struct ObjGrandCharPart;
struct PrimitiveBox;
struct PrimitiveCapsule;
struct PrimitiveLine;
struct PrimitivePoli;
struct PrimitiveRay;
struct PrimitiveSphere;
struct PrimitiveSubBase;
struct Result;
struct SweepIterator;
struct TreeCellBounds;
struct TreeCellList;
struct TreeIterator;
struct TreeObj;
union Primitive;
class InputUtil;
class IQueryCallback;
class Manager;
class MoveQuery;
class Obj;
class ObjBase;
class ObjChar;
class ObjData;
class ObjGrand;
class ObjGrandChar;
class ObjPhantom;
class Query;
class QueryGrand;
class QueryObj;
class QueryPhantom;
class Tree;
MM_NAMESPACE(bin)
enum ColliderFlags : uint32;
enum GrandFlags : uint32;
enum PrimitiveFlags : uint32;
enum PrimitiveType : uint16;
enum SubTreeFlags : uint8;
struct Bounds;
struct Collider;
struct ColliderBone;
struct ColliderHeader;
struct GrandHeader;
struct GrandPartData;
struct GrandPartInfo;
struct InstanceData;
struct InstanceInfo;
struct InstanceTree;
struct Normal;
struct PartData;
struct PartInfo;
struct Poli;
struct PrimitivePartData;
struct PrimitivePartInfo;
struct SubTree;
struct Table;
struct TreeNode;
struct TreeNodeBounds;
MM_NAMESPACE_END()
MM_NAMESPACE_END()
// FWDECL_END
