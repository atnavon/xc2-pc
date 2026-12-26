#pragma once

#include "ui.h"

#include "InputLayer.h"

MM_NAMESPACE(ui)

struct InputPointerParams : ui::InputLayerParams
{
	bool bSnap;
	uint16 Speed;
	uint8 KeySort;
	uint32 SelectTextId;
};

struct InputPointerSelectParams
{
	mm::Recti16 RegionRect = mm::Recti16::Zero;
	mm::Vec2i16 Border = mm::Vec2i16::Zero;
	ui::SelectObjList* SelectObjList = nullptr;
	bool bPickClosest = false;
};

class InputPointer : public ui::InputLayer
{
public:
	MM_RTTI_CHILD(ui::InputPointer, ui::InputLayer);

	explicit InputPointer(ui::ObjHandle InObjHandle, uint32 InPriority, const ui::InputPointerParams& InParams);
	virtual ~InputPointer() override;
	virtual bool Update() override;
	void SetPosition(const mm::Vec2i16& InPosition);
	void SetRegionRect(const mm::Recti16& InRect);
	void SetRegionScale(float InScale);
	void SetSpeedRate(float InRate);
	void SetupSelect(const ui::InputPointerSelectParams& InParams);
	bool UpdatePosition(const mm::Vec2i16& InNewPosition, bool bInSnapped, bool bInMoved);
	uint8 GetKeySort() const;
	uint32 GetSelectTextId() const;

private:
	bool bSnap = false;
	bool bPickClosest = false;
	bool bSnapped = false;
	uint16 Speed = 0;
	uint32 SelectTextId = 0;
	uint8 KeySort = 0;
	mm::Ref<ui::SelectObjList> SelectObjList;
	mm::Vec2 Direction = mm::Vec2::Zero;
	mm::Vec2 PendingMove = mm::Vec2::Zero;
	mm::Vec2i16 Position = mm::Vec2i16::Zero;
	mm::Vec2i16 Border = mm::Vec2i16::Zero;
	mm::Recti16 RegionRect = mm::Recti16::Zero;
	float RegionScale = 1.0f;
	bool bPendingPosition = false;
	bool bPendingRegionRect = false;
	bool bPendingRegionScale = false;
	mm::Vec2i16 PendingPosition = mm::Vec2i16::Zero;
	mm::Recti16 PendingRegionRect = mm::Recti16::Zero;
	float PendingRegionScale = 0.0f;
	float SpeedRate = 1.0f;
};

MM_NAMESPACE_END()
