#pragma once

#include "ml.h"

MM_NAMESPACE(ml)
MM_NAMESPACE(bin)

struct DrMdoPosInstance
{
	DirectX::XMFLOAT4X4 Matrix;
	DirectX::XMFLOAT3 ShadowLodPos;
	float BoundsRadius;
	DirectX::XMFLOAT3 BoundsCenter;
	uint32 ModelGroupIndex;
	MM_UNUSED_FIELD(uint16);
	uint16 PartId;
	MM_UNUSED_FIELD(uint16);
	uint16 ClipGroup;
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
};

struct DrMdoPosModelLod
{
	float Radius;
	float ViewDistance;
	uint32 ModelIndex;
};

struct DrMdoPosModelGroup
{
	uint32 FirstLodIndex;
	uint32 LodCount;
};

struct DrMdoPosRenderTreeNode
{
	DirectX::XMFLOAT3 BoundsCenter;
	float BoundsRadius;
	float ViewDistanceSqr;
	uint32 ChildNodeIndicesOffset;
	uint32 InstanceIndicesOffset;
	uint16 ChildNodeCount;
	uint16 InstanceCount;
};

enum DrMdoPosPartDataFlags : uint16
{
	DrMdoPosPartDataFlag_None = 0x0,
	DrMdoPosPartDataFlag_WithSwitchData = 0x1,
};

struct DrMdoPosPartData
{
	uint32 PartsOffset;
	uint32 PartCount;
	uint32 AnimatedPartCount;
	uint32 AnimatedInstancesOffset;
	uint32 InstanceAnimsOffset;
	MM_UNUSED_FIELD(uint32);
	uint32 InstanceAnimCount;
	MM_UNUSED_FIELD(uint32);
	uint32 NodeAnimsOffset;
	uint32 NodeAnimCount;
	uint32 StaticPartCount;
	uint32 MatricesOffset;
	uint32 MatrixCount;
	uint32 MapPartCount;
	uint32 SwitchDataOffset;
	DrMdoPosPartDataFlags Flags;
};

enum DrMdoPosPartFlags : uint16
{
	DrMdoPosPartFlag_None = 0x0,
	DrMdoPosPartFlag_Loop = 0x1,
	DrMdoPosPartFlag_RandomStart = 0x2,
	DrMdoPosPartFlag_NodeAnim = 0x8,
	DrMdoPosPartFlag_InstanceAnim = 0x10,
	DrMdoPosPartFlag_Matrix = 0x20,
	DrMdoPosPartFlag_Switch = 0x80,
	DrMdoPosPartFlag_StartHide = 0x200,
};

struct DrMdoPosPart
{
	uint32 NameOffset;
	uint32 InstanceIndex;
	uint16 PartId;
	DrMdoPosPartFlags Flags;
	uint8 AnimationStart;
	uint8 AnimationSpeed;
	uint16 MatrixIndex;
	uint16 NodeAnimIndex;
	uint16 InstanceAnimIndex;
	uint16 SwitchGroupIndex;
	MM_UNUSED_FIELD(uint16);
};

struct DrMdoPosSwitchData
{
	uint32 GroupsOffset;
	uint32 GroupCount;
	uint32 SwitchesOffset;
	uint32 SwitchCount;
};

struct DrMdoPosSwitchGroup
{
	uint16 FirstSwitchIndex;
	uint16 SwitchCount;
};

enum DrMdoPosSwitchFlags : uint16
{
	DrMdoPosSwitchFlag_None = 0x0,
	DrMdoPosSwitchFlag_Anim = 0x1,
	DrMdoPosSwitchFlag_Loop = 0x2,
};

struct DrMdoPosSwitch
{
	DrMdoPosSwitchFlags Flags;
	uint8 Id;
	uint16 AnimTimeMin;
	uint16 AnimTimeMax;
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
};

struct DrMdoPosPartNodeAnim
{
	uint16 TimeMin;
	uint16 TimeMax;
	uint32 CollisionOffParamAnimOffset;
	MM_UNUSED_FIELD(uint32);
};

struct DrMdoPosPartParamAnim
{
	uint32 KeyFramesOffset;
	MM_UNUSED_FIELD(uint16);
	uint16 KeyFrameCount;
	uint16 TimeMin;
	uint16 TimeMax;
};

struct DrMdoPosPartParamAnimKeyFrame
{
	float Value;
	uint16 Time;
	MM_UNUSED_FIELD(uint16);
};

enum DrMdoPosAnimKeyFrameFlags : uint16
{
	DrMdoPosAnimKeyFrameFlag_None = 0x0,
	DrMdoPosAnimKeyFrameFlag_NoInterpolation = 0x100,
};

struct DrMdoPosAnimKeyFrame
{
	float SlopeOut;
	float SlopeIn;
	float Value;
	uint16 Time;
	DrMdoPosAnimKeyFrameFlags Flags;
};

enum DrMdoPosInstanceAnimFlags : uint32
{
	DrMdoPosInstanceAnimFlag_None = 0x0,
	DrMdoPosInstanceAnimFlag_Translation = 0x1,
	DrMdoPosInstanceAnimFlag_RotationX = 0x2,
	DrMdoPosInstanceAnimFlag_RotationY = 0x4,
	DrMdoPosInstanceAnimFlag_RotationZ = 0x8,
	DrMdoPosInstanceAnimFlag_Scale = 0x10,
};

struct DrMdoPosInstanceAnim
{
	DirectX::XMFLOAT3 Translation;
	DirectX::XMFLOAT3 Rotation;
	DirectX::XMFLOAT3 Scale;
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	DrMdoPosInstanceAnimFlags Flags;
	uint32 ChannelsOffset;
	uint32 ChannelCount;
	uint16 TimeMin;
	uint16 TimeMax;
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
};

enum DrMdoPosInstanceAnimChannelType : uint16
{
	DrMdoPosInstanceAnimChannelType_TranslationX,
	DrMdoPosInstanceAnimChannelType_TranslationY,
	DrMdoPosInstanceAnimChannelType_TranslationZ,
	DrMdoPosInstanceAnimChannelType_RotationX,
	DrMdoPosInstanceAnimChannelType_RotationY,
	DrMdoPosInstanceAnimChannelType_RotationZ,
	DrMdoPosInstanceAnimChannelType_ScaleX,
	DrMdoPosInstanceAnimChannelType_ScaleY,
	DrMdoPosInstanceAnimChannelType_ScaleZ,
};

struct DrMdoPosInstanceAnimChannel
{
	uint32 KeyFramesOffset;
	DrMdoPosInstanceAnimChannelType Type;
	uint16 KeyFrameCount;
	uint16 TimeMin;
	uint16 TimeMax;
};

struct DrMdoPosNodeAnimData
{
	uint32 AnimationCount;
	uint32 AnimationsOffset;
};

struct DrMdoPosNodeAnim
{
	MM_UNUSED_FIELD(uint32);
	uint32 NodeCount;
	uint32 NodesOffset;
	uint32 MatrixCount;
	uint32 MatrixIndicesOffset;
	uint32 TimeMin;
	uint32 TimeMax;
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
};

enum DrMdoPosNodeAnimNodeFlags : uint16
{
	DrMdoPosNodeAnimNodeFlag_None = 0x0,
	DrMdoPosNodeAnimNodeFlag_RotationX = 0x1,
	DrMdoPosNodeAnimNodeFlag_RotationY = 0x2,
	DrMdoPosNodeAnimNodeFlag_RotationZ = 0x4,
	DrMdoPosNodeAnimNodeFlag_Scale = 0x8,
	DrMdoPosNodeAnimNodeFlag_Origin = 0x10,
	DrMdoPosNodeAnimNodeFlag_Matrix = 0x20,
};

struct DrMdoPosNodeAnimNode
{
	DirectX::XMFLOAT4 Translation;
	DirectX::XMFLOAT4 Rotation;
	DirectX::XMFLOAT4 Scale;
	DirectX::XMFLOAT4 Origin;
	DirectX::XMFLOAT4X4 Matrix;
	uint16 ParentNodeIndex;
	DrMdoPosNodeAnimNodeFlags Flags;
	uint32 ChannelsOffset;
	uint32 ChannelCount;
	MM_UNUSED_FIELD(uint32);
};

enum DrMdoPosNodeAnimChannelType : uint16
{
	DrMdoPosNodeAnimChannelType_TranslationX,
	DrMdoPosNodeAnimChannelType_TranslationY,
	DrMdoPosNodeAnimChannelType_TranslationZ,
	DrMdoPosNodeAnimChannelType_RotationX,
	DrMdoPosNodeAnimChannelType_RotationY,
	DrMdoPosNodeAnimChannelType_RotationZ,
	DrMdoPosNodeAnimChannelType_ScaleX,
	DrMdoPosNodeAnimChannelType_ScaleY,
	DrMdoPosNodeAnimChannelType_ScaleZ,
};

struct DrMdoPosNodeAnimChannel
{
	DrMdoPosNodeAnimChannelType Type;
	MM_UNUSED_FIELD(uint16);
	uint32 TimeMin;
	uint32 TimeMax;
	uint32 KeyFramesOffset;
	uint32 KeyFrameCount;
};

MM_NAMESPACE_END()
MM_NAMESPACE_END()
