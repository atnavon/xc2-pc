#pragma once

#include "ui.h"

#include "InputLayer.h"

#include "ml/Input.h"

MM_NAMESPACE(ui)

enum PadSelectType : uint8
{
	PadSelectType_None,
	PadSelectType_UpDownPageLeftRight,
	PadSelectType_LeftRight,
	PadSelectType_L1R1,
	PadSelectType_LThumbUpDown,
	PadSelectType_LThumbLeftRight,
	PadSelectType_LeftRightLineUpDown,
	PadSelectType_L2R2,
	PadSelectType_RThumbUpDown,
	PadSelectType_RThumbLeftRight,
};

struct InputPadParams : ui::InputLayerParams
{
	bool bRepeat;
	bool bLoop;
	bool bLoopRepeat;
	bool bShift;
	uint8 KeySort;
	ui::PadSelectType SelectType;
	uint32 SelectTextId;
};

class InputPad : public ui::InputLayer
{
public:
	MM_RTTI_CHILD(ui::InputPad, ui::InputLayer);

	explicit InputPad(ui::ObjHandle InObjHandle, uint32 InPriority, const ui::InputPadParams& InParams);
	virtual ~InputPad() override;
	virtual bool Update() override;
	int32 MoveSelect(const fw::PadData& InPadData, int32 InMoveCount, int32 InStartIndex);
	int32 FixSelect(int32 InIndex, bool bInLineMove, bool bInNotRepeat);
	void SetLineSize(uint32 InSize);
	void SetLineSizeForce(uint32 InSize);
	void SetLoopLine(bool bInEnable);
	void SetPageSize(uint32 InSize);
	void SetHideSelect(bool bInEnable);
	uint8 GetKeySort() const;
	ui::PadSelectType GetSelectType() const;
	uint32 GetSelectTextId() const;

private:
	bool bRepeat = false;
	bool bLoop = false;
	bool bLoopRepeat = false;
	bool bLoopLine = false;
	bool bShift = false;
	bool bHideSelect = false;
	ui::PadSelectType SelectType = ui::PadSelectType_None;
	uint32 SelectTextId = 0;
	uint8 KeySort = 0;
	int32 LineSize = 0;
	int32 LineCount = 0;
	int32 PageSize = 0;
	uint32 ShiftFrameCounter = 0;
	ml::PadButtonBitmap NextButtonBitmap;
	ml::PadButtonBitmap PrevButtonBitmap;
	ml::PadButtonBitmap LineNextButtonBitmap;
	ml::PadButtonBitmap LinePrevButtonBitmap;
	ml::PadButtonBitmap PageNextButtonBitmap;
	ml::PadButtonBitmap PagePrevButtonBitmap;
};

MM_NAMESPACE_END()
