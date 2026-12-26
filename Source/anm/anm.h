#pragma once

#include "mm/mm.h"

MM_NAMESPACE(anm)

constexpr inline uint32 FRAME_RATE = 30;

MM_NAMESPACE_END()

// FWDECL_START
MM_NAMESPACE(anm)
enum AnimationBlendMode : uint8;
enum AnimationPlayMode : uint8;
enum AnimationSpaceMode : uint8;
enum AnimationType : int8;
enum AsmBlendCurve : uint32;
enum AsmBlendMode : uint32;
enum AsmCmdType : uint32;
enum AsmEaseMode : uint32;
enum AsmListenerCallbackType : uint32;
enum AsmNotifyDataType : uint32;
enum AsmTransitionType : uint32;
enum AsmVariableType : uint32;
enum PoseFlag : uint8;
enum ResAsmBlendTreeType : uint32;
enum ResAsmClipFlags : uint32;
enum ResAsmStateType : uint32;
enum SkeletonBoneFlags : uint32;
struct AsmAutoTransition;
struct AsmBlendParams;
struct AsmCmdTransition;
struct AsmFrameNotify;
struct AsmNotify;
struct AsmTransitionParams;
struct CubicAnimationTrack;
struct CubicExtraAnimationTrack;
struct CubicFloatCurve;
struct CubicQuatCurve;
struct CubicVec3Curve;
struct ExtraTrackRange;
struct ExtraTrackSlotBinding;
struct FootIkSolverDesc;
struct FootIkSolverInput;
struct FootIkSolverOutput;
struct LookAtIkSolverLimit;
struct LookAtIkSolverRangeLimit;
struct Notify;
struct ResAsmAddClip;
struct ResAsmAddTree;
struct ResAsmAnimation;
struct ResAsmAnimationState;
struct ResAsmAppendix;
struct ResAsmBlendTree;
struct ResAsmClip;
struct ResAsmCmd;
struct ResAsmCmdList;
struct ResAsmCmdListNode;
struct ResAsmCmdSelect;
struct ResAsmCmdSelectNode;
struct ResAsmCmdSingle;
struct ResAsmComplexState;
struct ResAsmLerpAddTree;
struct ResAsmLerpClip;
struct ResAsmLerpTree;
struct ResAsmSimplexState;
struct ResAsmState;
struct ResAsmVariable;
struct SkeletonBone;
struct SkeletonLabel;
struct SphericalCoordinatesIkSolverLimit;
struct SpineIkSolverDesc;
struct SpineIkSolverInput;
struct SpineIkSolverOutput;
struct Transform;
struct TwoJointIkSolverDesc;
struct TwoJointIkSolverInput;
class Animation;
class AsmAddBlendTree;
class AsmAdditiveState;
class AsmBlender;
class AsmCallbackDetector;
class AsmClip;
class AsmClipData;
class AsmControl;
class AsmData;
class AsmFrozenState;
class AsmLerpAddBlendTree;
class AsmLerpBlendTree;
class AsmSimplexState;
class AsmSpeedLerpBlendTree;
class AsmState;
class AsmStateData;
class AsmVariable;
class Binding;
class Blender;
class BlendUtil;
class Control;
class CubicAnimation;
class CubicExtraTrackAnimation;
class EmptyAnimation;
class ExtraTrackAnimation;
class ExtraTrackBuffer;
class ExtraTrackSlot;
class Factory;
class FootIkSolver;
class IAsmListener;
class IRaycastInterface;
class IResResolver;
class Locomotion;
class LookAtIkSolver;
class MirrorAnimation;
class MirrorMapper;
class Pose;
class RawAnimation;
class RawExtraTrackAnimation;
class ReferencePoseAnimation;
class ResAsmStateArray;
class RetargetAnimation;
class RetargetMapper;
class Skeleton;
class SpaceUtil;
class SphericalCoordinatesIkSolver;
class SpineIkSolver;
class StateMachine;
class TwoJointIkSolver;
class Util;
MM_NAMESPACE_END()
// FWDECL_END
