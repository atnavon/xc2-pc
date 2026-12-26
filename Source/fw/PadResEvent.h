#pragma once

#include "fw.h"

#include "mm/BinaryArray.h"
#include "mm/BinaryRefObj.h"

MM_NAMESPACE(fw)

enum PadResEventKeyAction : uint32
{
	PadResEventKeyAction_Yes,
	PadResEventKeyAction_No,
	PadResEventKeyAction_Down,
	PadResEventKeyAction_Up,
	PadResEventKeyAction_Repeat,
	PadResEventKeyAction_DoubleClick,
	PadResEventKeyAction_LongPress,
	PadResEventKeyAction_Hold,
};

enum PadResEventAxis : uint32
{
	PadResEventAxis_LX,
	PadResEventAxis_LY,
	PadResEventAxis_RX,
	PadResEventAxis_RY,
};

struct PadEventKey
{
	fw::PadResEventKeyAction Action;
	uint32 RawKeyIndex;
};

struct PadResEventAction
{
	mm::BinaryArray<fw::PadEventKey> Keys;
};

struct PadResEventActionInfo
{
	const char* Name;
	mm::BinaryArray<fw::PadResEventAction> Actions;
};

struct PadResEventAxisInfo
{
	const char* Name;
	fw::PadResEventAxis Axis;
	float Scale;
};

class PadResEvent : public mm::BinaryRefObj
{
public:
	static ml::PadButton GetPadButton(uint32 InKeyIndex);
	static fw::PadResEvent* Import(const void* InBinData);

	explicit PadResEvent(mm::BinarySerialize);
	virtual ~PadResEvent() override;
	const mm::BinaryArray<fw::PadResEventActionInfo>& GetActionInfos() const;
	const mm::BinaryArray<fw::PadResEventAxisInfo>& GetAxisInfos() const;

private:
	mm::BinaryArray<fw::PadResEventActionInfo> ActionInfos;
	mm::BinaryArray<fw::PadResEventAxisInfo> AxisInfos;
};

MM_NAMESPACE_END()
