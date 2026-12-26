#pragma once

#include "mm/mm.h"
#include "grlib/grlib.h"

MM_NAMESPACE(cloud)

inline mm::MemHandle Mem_Work;
inline mm::MemHandle Mem_Data;

void ClampNoise1(mm::Vec3& InNoisePos);
void ClampNoise2(mm::Vec3& InNoisePos);

MM_NAMESPACE_END()

// FWDECL_START
MM_NAMESPACE(cloud)
enum ModelDataFlag : uint8;
enum SamplerType : uint32;
enum ShaderType : uint32;
enum VertexFetchType : uint32;
enum VertexType : uint32;
struct ModelGeometry;
struct ModelParams;
struct ObjParams;
struct PlaneParams;
struct SkyParams;
class DataManager;
class Manager;
class Model;
class ModelData;
class ModelManager;
class ObjManager;
class PlaneManager;
class ReductionManager;
class ShaderManager;
class SkyManager;
class TextureManager;
class VertexManager;
class ZSortObj;
MM_NAMESPACE(bin)
struct Model;
struct ModelData;
struct ModelGeometryBuffer;
struct ModelGeometryData;
struct ModelMesh;
MM_NAMESPACE_END()
MM_NAMESPACE_END()
// FWDECL_END
