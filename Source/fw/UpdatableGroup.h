#pragma once

#include "fw.h"

#include "mm/List.h"

MM_NAMESPACE(fw)

class UpdatableGroup : public mm::NoCopy
{
public:
	explicit UpdatableGroup(uint32 InIndex);
	~UpdatableGroup();
	void Update(const fw::UpdateInfo& InUpdateInfo, uint32 InLayerBitmap);
	void AfterUpdate(uint32 InLayerBitmap);
	void Tail();
	void RegisterObj(fw::UpdatableObj* InUpdatableObj);
	void DestroyAllObjects();

protected:
	uint32 Index = NO_INDEX;
	mm::List<fw::UpdatableObj*> Objects;
};

MM_NAMESPACE_END()
