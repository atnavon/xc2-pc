#pragma once

#include "anm.h"

#include "mm/BinaryArray.h"
#include "mm/BinaryRefObj.h"

MM_NAMESPACE(anm)

class AsmData : public mm::BinaryRefObj
{
public:
	explicit AsmData(const anm::ResAsmStateArray* InResStateArray, anm::IResResolver* InResolver, mm::MemHandle InMemHandle);
	virtual ~AsmData() override;
	anm::AsmStateData* FindStateData(const char* InName);
	const anm::AsmStateData* FindStateData(const char* InName) const;
	bool SetEnterNotify(uint32 InLayerIndex, const char* InStateName, const anm::AsmNotify& InNotify);
	bool SetLeaveNotify(uint32 InLayerIndex, const char* InStateName, const anm::AsmNotify& InNotify);
	bool SetFrameNotify(uint32 InLayerIndex, const char* InStateName, float InFrame, const anm::AsmNotify& InNotify);
	void SortNotifies(uint32 InLayerIndex);
	const anm::ResAsmStateArray* GetResStateArray() const;
	const anm::Skeleton* GetSkeleton() const;
	const mm::BinaryArray<anm::AsmStateData>& GetStateDatas() const;

private:
	const anm::ResAsmStateArray* ResStateArray = nullptr;
	const anm::Skeleton* Skeleton = nullptr;
	mm::BinaryArray<anm::AsmStateData> StateDatas;
};

MM_NAMESPACE_END()
