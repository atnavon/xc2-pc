#pragma once

#include "fw.h"

#include "ColiUserData.h"

#include "mm/RTTI.h"

MM_NAMESPACE(fw)

class ColiObjUserData : public fw::ColiUserData
{
public:
	MM_RTTI_CHILD(fw::ColiObjUserData, fw::ColiUserData);

	ColiObjUserData();
	virtual ~ColiObjUserData() override;
	void SetHandle(uint32 InHandle);
	uint32 GetHandle() const;

private:
	uint32 Handle = 0;
};

MM_NAMESPACE_END()
