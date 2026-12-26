#pragma once

#include "mm/mm.h"

#include "ml/ml.h"

MM_NAMESPACE(ptlib)

class ForceManager;
struct AddForceParam;

inline mm::MemHandle Mem_System;
inline mm::MemHandle Mem_Resource;

inline uint8 DblNow = 0;
inline uint8 DblNext = 1;

inline constexpr uint32 CATEGORY_MAX = 8;
inline constexpr uint32 EMITTER_MAX = 2000;
inline constexpr uint32 PARTICLE_MAX = 10000;

inline constexpr uint32 ANIM_TIME_MAX = 32768;
inline constexpr uint32 ANIM_TIME_MAX_HALF = ANIM_TIME_MAX / 2;
inline constexpr uint32 LIFE_ENDLESS = INT16_MAX;

inline constexpr uint32 SPRITE_TESS_MAX = 6;
inline constexpr uint32 STRIP_VERTEX_MAX = 200;

inline constexpr uint32 KIZUNA_MAX = 8;
inline constexpr uint32 KIZUNA_POINT_MAX = 20;
inline constexpr uint32 KIZUNA_SECTION_MAX = 16;
inline constexpr uint32 KIZUNA_VERTEX_MAX = KIZUNA_POINT_MAX * KIZUNA_SECTION_MAX;
inline constexpr uint32 KIZUNA_INDEX_MAX = (KIZUNA_POINT_MAX - 1) * (KIZUNA_SECTION_MAX - 1) * 6;
inline constexpr uint32 KIZUNA_VERTEX_STRIDE = 28;

inline constexpr uint32 COLOR_INDEX_MAX = 14;

inline constexpr uint32 SCREEN_WIDTH = 1280;
inline constexpr uint32 SCREEN_HEIGHT = 720;

inline constexpr uint32 DEAD_HINT_STOP = 0;
inline constexpr uint32 DEAD_HINT_KILL = 1;
inline constexpr uint32 DEAD_HINT_REMOVE = UINT32_MAX;

inline uint32 Rand(uint32& InOutSeed)
{
	InOutSeed = 1103515245 * InOutSeed + 12345;

	return InOutSeed;
}

inline float RandUnit(uint32& InOutSeed)
{
	uint32 Value = (Rand(InOutSeed) & 0x7FFFFF) | 0x3F800000;

	return mm::BitCast<float>(Value) - 1.0f;
}

inline float RandUnitBall(uint32& InOutSeed)
{
	uint32 Value = (Rand(InOutSeed) & 0x7FFFFF) | 0x40000000;

	return mm::BitCast<float>(Value) - 3.0f;
}

inline float RandUnitBallHalf(uint32& InOutSeed)
{
	uint32 Value = (Rand(InOutSeed) & 0x7FFFFF) | 0x3F800000;

	return mm::BitCast<float>(Value) - 1.5f;
}

MM_NAMESPACE_END()

// FWDECL_START
MM_NAMESPACE(ptlib)
enum EmitterDrawType : uint8;
enum EmitterFadeType : uint8;
enum EmitterFieldType : uint8;
enum EmitterFlag : uint8;
enum ForceType : uint32;
enum ParticleFlag : uint8;
enum RenderTargetMode : uint8;
enum ShaderType : uint32;
enum TextureAddressType : uint8;
struct AddForceParam;
struct AnimKeyFrame;
struct AnimRandomStream;
struct CameraParams;
struct EmitterAliveInfo;
struct EmitterCaster;
struct EmitterData;
struct EmitterDrawInfo;
struct EmitterParams;
struct Force;
struct KizunaLink;
struct KizunaLinkParams;
struct MaterialTexture;
struct Particle;
struct ParticleExt;
struct ParticleParams;
struct RenderEmitterParams;
struct RenderKizunaParams;
struct ShaderInfo;
class Anim;
class Emitter;
class EmitterManager;
class ForceManager;
class ICasterCallback;
class MaterialManager;
class NoiseUtil;
class ParticleManager;
class RenderManager;
class RenderStreamEmitter;
class RenderStreamKizuna;
class SwtPackData;
MM_NAMESPACE(bin)
enum AlphaType : uint8;
enum AxisType : uint16;
enum ColorType : uint8;
enum DeadType : uint8;
enum EmitterArgFlags : uint8;
enum EmitterLoadState : uint8;
enum EmitterParticleOrder : uint8;
enum EmitterType : uint8;
enum FlipType : uint8;
enum FogType : uint8;
enum FollowType : uint8;
enum FxFileType : uint8;
enum GoalType : uint8;
enum PivotType : uint8;
enum RangeType : uint8;
enum RenderType : uint8;
enum RotationAnimType : uint8;
enum RotationType : uint8;
enum ScaleType : uint8;
enum TextureAnimType : uint8;
enum TextureSwizzle : uint32;
enum TimeType : uint8;
struct EmitterArg;
struct EmitterGravityData;
struct EmitterGroup;
struct EmitterNewtonData;
struct EmitterNoiseData;
struct EmitterSpeedData;
struct EmitterVortexData;
struct EmitterWindData;
struct FxHeader;
struct Model;
struct ModelData;
struct SwtData;
struct SwtKeyFrame;
struct SwtLocusData;
struct SwtStateData;
struct SwtStateInfo;
struct Texture;
struct TextureData;
union EmitterArgRes;
MM_NAMESPACE_END()
MM_NAMESPACE_END()
// FWDECL_END
