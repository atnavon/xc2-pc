#pragma once

#include "anm.h"

#include "AsmCommon.h"

#include "mm/BinaryArray.h"

MM_NAMESPACE(anm)

enum AsmVariableType : uint32
{
	AsmVariableType_Int,
	AsmVariableType_Float,
};

struct ResAsmVariable
{
	anm::AsmVariableType Type;
	const char* Name;
};

enum AsmCmdType : uint32
{
	AsmCmdType_Single = 0,
	AsmCmdType_Multi = 1,
	AsmCmdType_Select = 2,
};

struct AsmCmdTransition
{
	const char* State;
	float TimeMin;
	float TimeMax;
	anm::AsmTransitionParams TransitionParams;
	anm::AsmBlendParams BlendParams;
};

struct ResAsmCmd
{
	const char* Name;
	anm::AsmCmdType Type;
};

struct ResAsmCmdSingle : ResAsmCmd
{
	anm::AsmCmdTransition Transition;
};

struct ResAsmCmdListNode
{
	const char* Command;
	MM_UNUSED_FIELD(uint32);
	anm::AsmCmdTransition Transition;
};

struct ResAsmCmdList : ResAsmCmd
{
	mm::BinaryArray<anm::ResAsmCmdListNode> Nodes;
};

struct ResAsmCmdSelectNode
{
	int32 VariableValue;
	anm::AsmCmdTransition Transition;
};

struct ResAsmCmdSelect : ResAsmCmd
{
	uint32 VariableIndex;
	mm::BinaryArray<anm::ResAsmCmdSelectNode> Nodes;
};

enum ResAsmClipFlags : uint32
{
	ResAsmClipFlag_None = 0x0,
	ResAsmClipFlag_Mirror = 0x1,
	ResAsmClipFlag_ExtraTrackOnly = 0x4,
	ResAsmClipFlag_Retarget = 0x8,
};

struct ResAsmClip
{
	const char* AnimationFileName;
	uint32 AnimationPackIndex;
	anm::ResAsmClipFlags Flags;
	float Speed;
	float Weight;
	float TimeMin;
	float TimeMax;
};

enum ResAsmStateType : uint32
{
	ResAsmStateType_Simplex = 0,
	ResAsmStateType_Frozen = 1,
	ResAsmStateType_Complex = 2,
};

struct AsmAutoTransition
{
	const char* NextState;
	uint32 LoopCountMin;
	uint32 LoopCountMax;
	anm::AsmTransitionParams TransitionParams;
	anm::AsmBlendParams BlendParams;
};

struct ResAsmState
{
	anm::ResAsmStateType Type;
	const char* Name;
	uint64 Attribute;
	uint32 LayerIndex;
	mm::BinaryArray<anm::ResAsmCmd*> Commands;
	anm::AsmAutoTransition* AutoTransition;
	mm::BinaryArray<anm::AsmNotify> EnterNotifies;
	mm::BinaryArray<anm::AsmNotify> LeaveNotifies;
	mm::BinaryArray<anm::AsmFrameNotify> FrameNotifies;
};

enum ResAsmBlendTreeType : uint32
{
	ResAsmBlendTreeType_Lerp = 0,
	ResAsmBlendTreeType_SpeedLerp = 2,
	ResAsmBlendTreeType_Add = 3,
	ResAsmBlendTreeType_LerpAdd = 4,
};

struct ResAsmAddClip
{
	uint32 VariableIndex;
	anm::ResAsmClip Clip;
};

struct ResAsmLerpClip
{
	float VariableValue;
	anm::ResAsmClip Clip;
};

struct ResAsmBlendTree
{
	anm::ResAsmBlendTreeType Type;
	uint32 VariableIndex;
};

struct ResAsmLerpTree : ResAsmBlendTree
{
	mm::BinaryArray<anm::ResAsmLerpClip> LerpClips;
};

struct ResAsmAddTree : ResAsmBlendTree
{
	mm::BinaryArray<anm::ResAsmClip> Clips;
	mm::BinaryArray<anm::ResAsmAddClip> AddClips;
};

struct ResAsmLerpAddTree : ResAsmBlendTree
{
	mm::BinaryArray<anm::ResAsmClip> Clips;
	mm::BinaryArray<anm::ResAsmLerpClip> LerpClips;
};

struct ResAsmSimplexState : ResAsmState
{
	anm::ResAsmClip Clip;
};

struct ResAsmComplexState : ResAsmState
{
	anm::ResAsmBlendTree* BlendTree;
};

struct ResAsmAnimationState
{
	uint16 StateIndex;
	uint16 ClipIndex;
	MM_UNUSED_FIELD(int32);
};

struct ResAsmAnimation
{
	const char* AnimationFileName;
	mm::BinaryArray<anm::ResAsmAnimationState> States;
};

struct ResAsmAppendix
{
	const char* Name;
	const char* Value;
};

class ResAsmStateArray : public mm::NoCopy
{
public:
	static anm::ResAsmStateArray* Import(const void* InBinData);

	explicit ResAsmStateArray(mm::BinarySerialize);
	const mm::BinaryArray<const char*>& GetPackFilePaths() const;
	const mm::BinaryArray<anm::ResAsmState*>& GetStates() const;
	const mm::BinaryArray<anm::ResAsmVariable>& GetVariables() const;
	const mm::BinaryArray<anm::ResAsmAppendix>& GetAppendices() const;
	const char* GetRetargetSkeletonFileName() const;

private:
	uint32 LayerCount;
	mm::BinaryArray<const char*> PackFilePaths;
	mm::BinaryArray<anm::ResAsmState*> States;
	mm::BinaryArray<anm::ResAsmVariable> Variables;
	mm::BinaryArray<anm::ResAsmAnimation> Animations;
	const char* RetargetSkeletonFileName;
	mm::BinaryArray<anm::ResAsmAppendix> Appendices;
};

MM_NAMESPACE_END()
