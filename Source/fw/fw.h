#pragma once

#include "mm/mm.h"
#include "ml/ml.h"
#include "bdat/bdat.h"
#include "idcoli/idcoli.h"
#include "layer/layer.h"
#include "mov/mov.h"
#include "navi/navi.h"
#include "anm/anm.h"
#include "ptlib/ptlib.h"
#include "skd/skd.h"
#include "ssd/ssd.h"
#include "wnd/wnd.h"

MM_NAMESPACE(fw)

MM_HANDLE_TYPE(SoundHandle, uint32, 0, uint32 PlayerHandle : 24, uint32 Type : 8, );
MM_HANDLE_TYPE(EffectHandle, uint32, 0, uint32 Key : 31, uint32 KizunaLink : 1, );

inline mm::MemHandle Mem_Proc;
inline mm::MemHandle Mem_System;
inline mm::MemHandle Mem_Debug;
inline mm::MemHandle Mem_Temp;
inline mm::MemHandle Mem_SoundWave;
inline mm::MemHandle Mem_SoundCommon;
inline mm::MemHandle Mem_SoundPool;
inline mm::MemHandle Mem_SoundProc;
inline mm::MemHandle Mem_Movie;

inline constexpr uint32 LAYER_MAX = 32;
inline constexpr uint32 VOLUME_FADE_MESH_MAX = 6;
inline constexpr uint32 VOLUME_FADE_KEY_FRAME_MAX = 4;

struct UpdateInfo
{
	float ElapsedRealTime = 0.0f;
	float ElapsedGameTime = 0.0f;
	float GameUpdateSpeed = 1.0f;

	UpdateInfo()
	{
	}

	explicit UpdateInfo(float InElapsedTime, float InGameUpdateSpeed = 1.0f)
		: ElapsedRealTime(InElapsedTime)
		, ElapsedGameTime(InElapsedTime * InGameUpdateSpeed)
		, GameUpdateSpeed(InGameUpdateSpeed)
	{
	}
};

MM_NAMESPACE_END()

// FWDECL_START
MM_NAMESPACE(fw)
enum BdatLayerState : uint32;
enum ColiContactFlag : uint8;
enum ColiMaterialFlags : uint32;
enum ColiObjAttr : uint8;
enum ColiObjFlag : uint8;
enum ColiObjState : uint8;
enum ColiObjType : uint32;
enum ColiQueryFlags : uint32;
enum ColiQueryType : uint32;
enum ColiShapeType : uint32;
enum CommonResourceState : uint32;
enum ContactListenerFlag : uint8;
enum EffectAnimAttachType : uint16;
enum EffectCategory : uint8;
enum EffectCommandType : uint32;
enum EffectKizunaLoadState : uint8;
enum EffectNotifyType : uint32;
enum EffectResourceLoadState : uint8;
enum FadeIkType : uint32;
enum FootIkSolverFlag : uint8;
enum FrameworkLauncherFlag : uint8;
enum FrameworkState : uint32;
enum LanguageType : uint32;
enum LocalizeResourceState : uint32;
enum ManagerFlag : uint8;
enum PadResEventAxis : uint32;
enum PadResEventKeyAction : uint32;
enum PadVibration : uint32;
enum ReferenceFrameFlag : uint8;
enum ResourceType : uint32;
enum ScriptFlag : uint8;
enum ScriptState : uint32;
enum SoundCategory : uint8;
enum SoundDriverState : uint32;
enum SoundPanType : uint32;
enum SoundPitchType : uint32;
enum SoundPlayerFlag : uint8;
enum SoundResNotifyAction : uint32;
enum SoundResNotifyType : uint32;
enum SoundResourceState : uint32;
enum SoundResSourceType : uint32;
enum SoundSourceFlag : uint8;
enum SoundType : uint32;
enum SoundVolumeType : uint32;
enum UpdatableObjFlag : uint8;
struct AnimAfterModifyJob;
struct AnimationLayer;
struct AnimIkResolveJob;
struct AnimModifyPoseJob;
struct AnimPoseBoneFrame;
struct AnimSamplePoseJob;
struct BdatLayer;
struct BdatSheetInfo;
struct ColiCharacterParams;
struct ColiContact;
struct ColiContactListInfo;
struct ColiPhantomParams;
struct ColiQueryHit;
struct ColiQueryParams;
struct ColiQueryResult;
struct ColiShape;
struct ContactEnterInfo;
struct ContactLeaveInfo;
struct DynamicsLayer;
struct DynamicsUpdateCollisionJob;
struct DynamicsUpdateJob;
struct EffectCasterPoint;
struct EffectCommand;
struct EffectCommandBuffer;
struct EffectKizunaLink;
struct EffectKizunaLinkParams;
struct EffectKizunaResourceInfo;
struct EffectMapInstance;
struct EffectNotify;
struct EffectNotifyPackParams;
struct EffectNotifyTable;
struct EffectParams;
struct EffectPoint;
struct EffectPointPackParams;
struct EffectResNotify;
struct EffectResourceInfo;
struct EffectResParticleMesh;
struct EffectResRimBloom;
struct EffectResRimBloomCurve;
struct EffectResRimBloomKeyFrame;
struct EffectResVolumeFade;
struct FootIkParams;
struct FootIkSolverDesc;
struct FrameworkLauncherParams;
struct FrameworkParams;
struct Layer;
struct LookAtIkParams;
struct LookIkSolverDesc;
struct Message;
struct MessageHandle;
struct MessageInfo;
struct ModelLayer;
struct ModelObjParams;
struct PadButtonWork;
struct PadData;
struct PadEventKey;
struct PadResEventAction;
struct PadResEventActionInfo;
struct PadResEventAxisInfo;
struct PlacementGroundIkSolverDesc;
struct PointerMapEntry;
struct PointerMapIterator;
struct SafeObjInfo;
struct SensorLayer;
struct SensorUpdateJob;
struct SlopeGroundIkSolverDesc;
struct SoundBankParams;
struct SoundBankWaveParams;
struct SoundCategoryInfo;
struct SoundPackParams;
struct SoundPackSourceInfo;
struct SoundPlayerParams;
struct SoundResFrameNotify;
struct SoundResNotify;
struct SoundResourceParams;
struct SoundResSourceBase;
struct SoundResSourceComplex;
struct SoundResSourceComplexPermutation;
struct SoundResSourceData;
struct SoundResSourceSimple;
struct SoundSourceStreamParams;
struct SoundSourceWaveParams;
struct SphericalCoordinatesIkParams;
struct SpineIkParams;
struct SpineRotateIkParams;
struct Transform;
struct TwoCharaGroundIkSolverDesc;
struct VisibleObjParams;
class AnimAsmPoseSampler;
class AnimAsmUpdater;
class AnimationManager;
class AnimBlenderUpdater;
class AnimColiModifier;
class AnimControlUpdater;
class AnimIkResolver;
class AnimPoseModifier;
class AnimPoseSampler;
class AnimResAsmResolver;
class AnimSinglePoseSampler;
class AnimVolumeFadeModifier;
class Applet;
class Asset;
class AssetLoader;
class AssetManager;
class BdatManager;
class BlowRotateIkSolver;
class Camera;
class CameraLayer;
class CameraManager;
class CameraPlugin;
class CameraTarget;
class ColiCharacterProxy;
class ColiManager;
class ColiMoveObj;
class ColiObj;
class ColiObjUserData;
class ColiQuery;
class ColiUserData;
class CommonResource;
class ComponentObj;
class DynamicsCollisionUpdater;
class DynamicsForceCalculator;
class DynamicsManager;
class DynamicsUpdater;
class EffectCaster;
class EffectData;
class EffectKizunaManager;
class EffectManager;
class EffectMapManager;
class EffectNotifyPack;
class EffectPack;
class EffectPointPack;
class FadeIkSolver;
class FootIkSolver;
class Framework;
class FrameworkLauncherApp;
class IAnimAfterModifier;
class IAnimControlUpdater;
class IAnimPoseModifier;
class IAnimPoseSampler;
class IColiContactListener;
class IDynamicsCollisionUpdater;
class IDynamicsUpdater;
class IGroundIKInterface;
class IkSolver;
class IScriptEvent;
class Language;
class LayerManager;
class LocalizeResource;
class LookAtIkSolver;
class LookIkSolver;
class Manager;
class ManagerRegistry;
class MessageManager;
class MessageObj;
class ModelManager;
class ModelObj;
class MovieManager;
class NaviManager;
class NaviUtil;
class PadManager;
class PadRelay;
class PadResEvent;
class PadResEventManager;
class ParamList;
class PlacementGroundIkSolver;
class PointerMap;
class ReferenceFrame;
class RenderParam;
class RenderResource;
class Resource;
class ResourceManager;
class RotateIkSolver;
class RotateLocalIkSolver;
class Script;
class ScriptManager;
class SensorManager;
class SensorUpdater;
class SlopeGroundIkSolver;
class SoundBank;
class SoundDriver;
class SoundManager;
class SoundPack;
class SoundPlayer;
class SoundResNotifyPack;
class SoundResource;
class SoundResSource;
class SoundResSourceManager;
class SoundSource;
class SoundUpdater;
class SoundVariableTable;
class SphericalCoordinatesIkSolver;
class SpineIkSolver;
class SpineRotateIkSolver;
class TransformManager;
class TransformUpdater;
class TranslateIkSolver;
class TranslateLocalIkSolver;
class TwoCharaGroundIkSolver;
class UpdatableGroup;
class UpdatableObj;
class UpdatableObjManager;
class VisibleObj;
class WindForceCalculator;
class WindImpulse;
class WindManager;
class WindProbe;
class WindResource;
MM_NAMESPACE(bin)
struct Param;
struct ParamData;
MM_NAMESPACE_END()
MM_NAMESPACE_END()
// FWDECL_END
