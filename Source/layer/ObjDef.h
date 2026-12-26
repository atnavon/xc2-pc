#pragma once

#include "layer.h"

#include "Obj.h"
#include "TextureList.h"

MM_NAMESPACE(layer)

enum NodeFlag : uint8
{
	NodeFlag_Hide,
	NodeFlag_Blend,
	NodeFlag_COUNT,
};

MM_ENUM_BITMAP(NodeFlag, NodeFlags);

struct Node
{
	layer::Matrix Matrix;
	layer::Color Color;
	layer::NodeFlags Flags;
	uint16 PlaceKeyFrameIndex = 0;
	layer::BlendMode BlendMode = layer::BlendMode_Def;
};

struct Timer
{
	float Time = 0.0f;
	uint32 Frame = 0;
};

enum GaugeMode : uint32
{
	GaugeMode_None,
	GaugeMode_Left,
	GaugeMode_Up,
	GaugeMode_Right,
	GaugeMode_Down,
};

class ObjDef : public layer::Obj
{
public:
	ObjDef();
	virtual ~ObjDef() override;
	void UpdateTextures();
	void SetIconIndex(uint16 InIndex);
	void SetGaugeMode(layer::GaugeMode InMode);
	void SetGaugeValue(float InValue);
	void SetTextureData(uint32 InIndex, const void* InBinData);
	void SetTextureData(uint32 InIndex, grlib::Texture* InTexture);
	uint16 GetIconIndex() const;
	uint16 GetIconCount() const;
	layer::GaugeMode GetGaugeMode() const;
	float GetGaugeValue() const;

protected:
	const layer::bin::Def* BinDefData = nullptr;
	layer::ObjDefWork* DefWork = nullptr;
	layer::GeometryData* GeometryData = nullptr;
	layer::TextureData* TextureData = nullptr;
	grlib::Texture** Textures = nullptr;
	uint32 TextureCount = 0;
	uint16 IconIndex = 0;
	uint16 IconCount = 0;
	layer::GaugeMode GaugeMode = layer::GaugeMode_None;
	float GaugeValue = 1.0f;
	float PrevActionTime = 0.0f;
	layer::Timer* Timers = nullptr;
	layer::TextureList TextureList;
	void* DefWorkBuffer = nullptr;
};

struct NumberData
{
	grlib::InstanceBuffer1* InstanceBuffer = nullptr;
	uint32 InstanceCount = 0;
};

struct NumberInstance
{
	mm::Vec2 Size;
	mm::Vec2 Position;
	DirectX::XMFLOAT4 UV;
	uint32 Color;
};

struct ObjDefWork
{
	const layer::bin::DefInfoData* BinInfoData;
	const layer::bin::DefMesh* BinMeshes;
	const layer::bin::DefTexture* BinTextures;
	const layer::bin::DefDrawData* BinDrawData;
	const layer::bin::DefDraw* BinDraws;
	const layer::bin::DefNodeData* BinNodeData;
	const layer::bin::DefNode* BinNodes;
	const layer::bin::DefPlaceData* BinPlaceData;
	const layer::bin::DefPlace* BinPlaces;
	const layer::bin::DefPartData* BinPartData;
	const layer::bin::DefPart* BinParts;
	uint32 NodeCount;
	uint32 PartCount;
	float ActionStartTime;
	float ActionEndTime;
	bool* bPartDisp;
	layer::Node* Nodes;
	grlib::BufferArray2* PartUniformBlockArray;
	layer::View* View;
	layer::NumberData* NumberData = nullptr;
};

MM_NAMESPACE_END()
