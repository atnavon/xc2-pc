#include "PadResEvent.h"

#include "ml/Input.h"

#include "mm/BinaryImporter.h"

ml::PadButton fw::PadResEvent::GetPadButton(uint32 InKeyIndex)
{
	static ml::PadButton PadRawKeyMap[] =
	{
		ml::PadButton_Up,
		ml::PadButton_Right,
		ml::PadButton_Down,
		ml::PadButton_Left,
		ml::PadButton_X,
		ml::PadButton_A,
		ml::PadButton_B,
		ml::PadButton_Y,
		ml::PadButton_R1,
		ml::PadButton_R2,
		ml::PadButton_R3,
		ml::PadButton_L1,
		ml::PadButton_L2,
		ml::PadButton_L3,
		ml::PadButton_Plus,
		ml::PadButton_Minus,
		ml::PadButton_Home,
		ml::PadButton_LThumbUp,
		ml::PadButton_LThumbRight,
		ml::PadButton_LThumbDown,
		ml::PadButton_LThumbLeft,
		ml::PadButton_RThumbUp,
		ml::PadButton_RThumbRight,
		ml::PadButton_RThumbDown,
		ml::PadButton_RThumbLeft,
	};

	return PadRawKeyMap[InKeyIndex];
}

fw::PadResEvent* fw::PadResEvent::Import(const void* InBinData)
{
	return mm::BinaryImporter::Import<fw::PadResEvent>(InBinData, 'DDAP', 1);
}

fw::PadResEvent::PadResEvent(mm::BinarySerialize)
{
}

fw::PadResEvent::~PadResEvent()
{
}

const mm::BinaryArray<fw::PadResEventActionInfo>& fw::PadResEvent::GetActionInfos() const
{
	return ActionInfos;
}

const mm::BinaryArray<fw::PadResEventAxisInfo>& fw::PadResEvent::GetAxisInfos() const
{
	return AxisInfos;
}
