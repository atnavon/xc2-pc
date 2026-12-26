#pragma once

#include "layer.h"

MM_NAMESPACE(layer)
MM_NAMESPACE(bin)

inline constexpr uint32 OBJ_LAYOUT_MAGIC = 'SPAL';
inline constexpr uint32 OBJ_DEF_MAGIC = 'DHAL';
inline constexpr uint32 OBJ_VERSION = 10001;

struct Obj
{
	uint32 Magic;
	uint32 Version;
};

enum DefFlags : uint32
{
	DefFlag_None = 0x0,
	DefFlag_Icon = 0x2,
	DefFlag_Number = 0x4,
	DefFlag_Tint = 0x10,
	DefFlag_Action = 0x20,
};

struct Def : Obj
{
	DefFlags Flags;
	uint32 InfoDataOffset;
	uint32 GeometryDataOffset;
	uint32 DrawDataOffset;
	uint32 PlaceDataOffset;
	uint32 NodeDataOffset;
	uint32 PartDataOffset;
	uint32 TextureDataOffset;
	uint32 TimerCount;
	uint32 IconDataOffset;
	uint32 Tint;
	uint32 ActionDataOffset;
	uint32 Type;
};

struct DefInfoData
{
	uint32 PixelX;
	uint32 PixelWidth;
	uint32 PixelY;
	uint32 PixelHeight;
	float Width;
	float Height;
	uint32 FrameCount;
	float FramesPerSecond;
};

struct DefDrawData
{
	uint32 MeshesOffset;
	uint32 MeshCount;
	uint32 DrawsOffset;
	uint32 DrawCount;
	uint32 TexturesOffset;
	uint32 TextureCount;
};

enum DefMeshFlags : uint16
{
	DefMeshFlag_None = 0x0,
	DefMeshFlag_Gauge = 0x20,
};

enum DefMeshUniformBlockUpdate : uint8
{
	DefMeshUniformBlockUpdate_Def,
	DefMeshUniformBlockUpdate_Win,
	DefMeshUniformBlockUpdate_WinHor,
	DefMeshUniformBlockUpdate_WinVert,
	DefMeshUniformBlockUpdate_Icon,
	DefMeshUniformBlockUpdate_Number,
	DefMeshUniformBlockUpdate_UVScale,
	DefMeshUniformBlockUpdate_NoImage,
	DefMeshUniformBlockUpdate_WinFrame,
	DefMeshUniformBlockUpdate_WinFrameStretch,
	DefMeshUniformBlockUpdate_WinHorStretch,
	DefMeshUniformBlockUpdate_WinVertStretch,
	DefMeshUniformBlockUpdate_HDR,
};

struct DefMesh
{
	DefMeshFlags Flags;
	uint8 UniformBlockType;
	DefMeshUniformBlockUpdate UniformBlockUpdateType;
	uint32 WindowPartsOffset;
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	uint16 FirstDrawIndex;
	uint16 DrawCount;
};

struct DefWindowPart
{
	uint16 Width;
	uint16 Height;
};

struct DefTexture
{
	MM_UNUSED_FIELD(uint16);
	uint16 TextureIndex;
	MM_UNUSED_FIELD(uint16);
};

enum DefDrawFlags : uint32
{
	DefDrawFlag_None = 0x0,
	DefDrawFlag_Quad = 0x1,
	DefDrawFlag_Texture = 0x2,
};

enum DefDrawType : uint8
{
	DefDrawType_Quad,
	DefDrawType_QuadTex,
	DefDrawType_Mesh,
	DefDrawType_MeshTex,
	DefDrawType_Win,
	DefDrawType_WinTex,
	DefDrawType_Icon,
	DefDrawType_Number,
	DefDrawType_HDR,
};

enum DefDrawSamplerType : uint8
{
	DefDrawSamplerType_None,
	DefDrawSamplerType_Clamp,
	DefDrawSamplerType_RepeatUClampV,
	DefDrawSamplerType_ClampURepeatV,
	DefDrawSamplerType_Repeat,
};

struct DefDraw
{
	DefDrawFlags Flags;
	uint16 VertexBufferIndex;
	uint16 IndexBufferIndex;
	uint32 FirstTextureIndex;
	uint8 TextureCount;
	DefDrawType Type;
	MM_UNUSED_FIELD(uint8);
	DefDrawSamplerType WindowSamplerType;
};

struct DefPlaceData
{
	MM_UNUSED_FIELD(uint32);
	uint32 PlacesOffset;
	uint32 PlaceCount;
};

enum DefPlaceFlags : uint16
{
	DefPlaceFlag_None = 0x0,
	DefPlaceFlag_NoKeyFrames = 0x1,
	DefPlaceFlag_NoTimer = 0x2,
};

enum DefPlaceChannelType : uint8
{
	DefPlaceChannelType_Position,
	DefPlaceChannelType_Scale,
	DefPlaceChannelType_Rotation,
	DefPlaceChannelType_ScaleRotation,
	DefPlaceChannelType_ColorAdd,
	DefPlaceChannelType_ColorMul,
	DefPlaceChannelType_Color,
	DefPlaceChannelType_Blend,
};

enum DefPlaceChannelFormat : uint8
{
	DefPlaceChannelFormat_UInt8,
	DefPlaceChannelFormat_UInt16,
	DefPlaceChannelFormat_UInt32,
};

struct DefPlace
{
	uint32 KeyFrameCount;
	uint32 KeyFramesOffset;
	uint32 ChannelDataOffsets[4];
	uint32 ChannelIndicesOffsets[4];
	DefPlaceChannelType ChannelTypes[4];
	DefPlaceChannelFormat ChannelFormats[4];
	uint16 ChannelCount;
	DefPlaceFlags Flags;
	uint16 KeyFrameTimeMax;
	uint16 KeyFrameTimeMin;
	uint16 ActionTimeMax;
	uint16 ActionTimeMin;
	uint16 ActionDuration;
};

enum DefPlaceKeyFrameFlags : uint16
{
	DefPlaceKeyFrameFlag_None = 0x0,
	DefPlaceKeyFrameFlag_Hide = 0x1,
};

struct DefPlaceKeyFrame
{
	uint16 Time;
	DefPlaceKeyFrameFlags Flags;
};

struct DefNodeData
{
	uint32 NodesOffset;
	uint32 NodeCount;
};

enum DefNodeFlags : uint8
{
	DefNodeFlag_None = 0x0,
	DefNodeFlag_TimerControl = 0x1,
};

enum DefNodeResetType : uint8
{
	DefNodeResetType_None,
	DefNodeResetType_Position,
	DefNodeResetType_ScaleRotation,
	DefNodeResetType_PositionScaleRotation,
	DefNodeResetType_Color,
	DefNodeResetType_PositionColor,
	DefNodeResetType_ScaleRotationColor,
	DefNodeResetType_PositionScaleRotationColor,
};

struct DefNode
{
	DefNodeFlags Flags;
	DefNodeResetType ResetType;
	uint16 TimerIndex;
	int16 ParentNodeIndex;
	uint16 PlaceIndex;
};

struct DefIconData
{
	uint32 IconCount;
	MM_UNUSED_FIELD(uint32);
	uint32 ColumnCount;
	uint32 RowCount;
	DirectX::XMFLOAT2 IconUVScale;
	uint32 IconsOffset;
};

struct DefIcon
{
	DirectX::XMFLOAT2 Scale;
	DirectX::XMFLOAT2 UVSize;
	DirectX::XMFLOAT2 UVPos;
	uint16 PixelWidth;
	uint16 PixelHeight;
};

struct DefPartData
{
	uint32 PartsOffset;
	uint32 PartCount;
};

struct DefPart
{
	uint16 MeshIndex;
	uint16 NodeIndex;
};

struct Layout : Obj
{
	uint32 Width;
	uint32 Height;
	uint32 ResourceDataOffset;
	uint32 RootsOffset;
	uint32 RootsCount;
	uint32 SlotsOffset;
	uint32 SlotCount;
};

struct LayoutResourceData
{
	uint32 ResourcesOffset;
	uint32 ResourcesCount;
};

struct LayoutResource
{
	uint32 NameOffset;
	uint32 DataOffset;
	uint32 DataSize;
};

struct LayoutRoot
{
	MM_UNUSED_FIELD(uint32);
	uint32 NameOffset;
	uint32 SlotsOffset;
	MM_UNUSED_FIELD(uint32);
};

enum LayoutSlotFlags : uint32
{
	LayoutSlotFlag_None = 0x0,
	LayoutSlotFlag_Resource = 0x2,
};

struct LayoutSlot
{
	LayoutSlotFlags Flags;
	uint32 NameOffset;
	MM_UNUSED_FIELD(uint32);
	uint32 ResourceIndex;
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	DirectX::XMFLOAT2 Scale;
	DirectX::XMFLOAT2 Position;
	float Rotation;
	int16 PixelLeft;
	int16 PixelBottom;
	int16 PixelRight;
	int16 PixelTop;
};

struct GeometryData
{
	uint32 VertexBuffersOffset;
	uint32 VertexBufferCount;
	uint32 IndexBuffersOffset;
	uint32 IndexBufferCount;
	uint32 RawDataOffset;
	uint32 RawDataSize;
};

struct VertexBuffer
{
	uint32 Offset;
	uint32 Count;
	uint8 Type;
};

struct IndexBuffer
{
	uint32 Offset;
	uint32 Count;
};

struct TextureData
{
	uint32 TexturesOffset;
	uint32 TextureCount;
};

struct Texture
{
	uint32 Id;
	uint32 DataOffset;
	uint32 DataSize;
};

enum ActionDataFlags : uint32
{
	ActionDataFlag_None = 0x0,
	ActionDataFlag_AutoStart = 0x1,
};

struct ActionData
{
	ActionDataFlags Flags;
	uint32 ActionsOffset;
	uint32 ActionCount;
	MM_UNUSED_FIELD(uint32);
	uint32 StartActionIndex;
};

enum ActionFlags : uint32
{
	ActionFlag_None = 0x0,
	ActionFlag_NextAction = 0x1,
	ActionFlag_LoopEnable = 0x2,
	ActionFlag_LoopDisable = 0x4,
	ActionFlag_DispEnable = 0x8,
	ActionFlag_DispDisable = 0x10,
	ActionFlag_PauseEnable = 0x20,
	ActionFlag_PauseDisable = 0x40,
};

struct Action
{
	ActionFlags Flags;
	uint16 NextActionIndex;
	uint16 EndType;
	uint32 ID;
	uint32 DataOffset;
	uint16 CommandCount;
	MM_UNUSED_FIELD(uint16);
	uint16 NameOffset;
	MM_UNUSED_FIELD(uint16);
	float Duration;
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
};

enum ActionCommandType : uint16
{
	ActionCommandType_None,
	ActionCommandType_Icon,
	ActionCommandType_IconAnim,
	ActionCommandType_Position,
	ActionCommandType_Rotation,
	ActionCommandType_Scale,
	ActionCommandType_RotationAdd,
	ActionCommandType_ColorMul,
	ActionCommandType_ColorAdd,
	ActionCommandType_Priority,
	ActionCommandType_Wait,
	ActionCommandType_TimerSet,
	ActionCommandType_TimerReset,
	ActionCommandType_ControlSpeed,
};

struct ActionCommand
{
	ActionCommandType Type;
};

struct ActionCommandNone : ActionCommand
{
	uint16 Pad;
};

struct ActionCommandIcon : ActionCommand
{
	uint16 IconIndex;
};

struct ActionCommandIconAnim : ActionCommand
{
	uint16 IconCount;
	float EndTime;
	float Speed;
};

struct ActionCommandPosition : ActionCommand
{
	DirectX::XMFLOAT2 Position;
	float EndTime;
};

struct ActionCommandRotation : ActionCommand
{
	float Rotation;
	float EndTime;
};

struct ActionCommandScale : ActionCommand
{
	DirectX::XMFLOAT2 Scale;
	float EndTime;
};

struct ActionCommandRotationAdd : ActionCommand
{
	float Speed;
	float EndTime;
};

struct ActionCommandColorAdd : ActionCommand
{
	DirectX::XMFLOAT3 Color;
	float EndTime;
};

struct ActionCommandColorMul : ActionCommand
{
	DirectX::XMFLOAT4 Color;
	float EndTime;
};

struct ActionCommandPriority : ActionCommand
{
	uint16 Priority;
};

struct ActionCommandWait : ActionCommand
{
	float EndTime;
};

struct ActionCommandTimerSet : ActionCommand
{
	uint16 Pad;
	uint16 StartTime;
	uint16 EndTime;
};

struct ActionCommandTimerReset : ActionCommand
{
	uint16 Pad;
};

struct ActionCommandControlSpeed : ActionCommand
{
	float ControlSpeed;
};

MM_NAMESPACE_END()
MM_NAMESPACE_END()
