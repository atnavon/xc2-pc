#include "DrMdoCtlDummy.h"

ml::DrMdoCtlDummy::DrMdoCtlDummy(const void* InBinData, ml::DrManager* InDrawManager, uint8 InViewIndex)
	: ml::DrMdoCtlObj(InViewIndex)
{
	const ml::bin::DrMdoCtlMatData* BinControlData = mm::Cast<ml::bin::DrMdoCtlMatData>(InBinData);

	DrawManager = InDrawManager;
	Type = ml::DrMdoCtlType_Dummy;
	BinData = BinControlData;
}

ml::DrMdoCtlDummy::~DrMdoCtlDummy()
{
}
