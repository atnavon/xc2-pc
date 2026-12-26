#include "AsmData.h"

#include "AsmStateData.h"
#include "IResResolver.h"
#include "ResAsmStateArray.h"
#include "Skeleton.h"

anm::AsmData::AsmData(const anm::ResAsmStateArray* InResStateArray, anm::IResResolver* InResolver, mm::MemHandle InMemHandle)
	: mm::BinaryRefObj(InMemHandle)
{
	ResStateArray = InResStateArray;

	uint32 StateCount = InResStateArray->GetStates().GetSize();

	StateDatas.Create(MM_TAG_ALLOC(InMemHandle), StateCount);

	for (uint32 i = 0; i < StateCount; ++i)
	{
		StateDatas[i].Setup(InResStateArray->GetStates()[i], InResolver, InMemHandle);
	}

	Skeleton = InResolver->GetSkeleton();
	Skeleton->AddRef();
}

anm::AsmData::~AsmData()
{
	mm::Release(Skeleton);

	for (uint32 i = 0; i < StateDatas.GetSize(); ++i)
	{
		StateDatas[i].Cleanup();
	}

	StateDatas.Destroy(MemHandle);
}

anm::AsmStateData* anm::AsmData::FindStateData(const char* InName)
{
	return StateDatas.TryBinarySearch([InName](const anm::AsmStateData& IterStateData)
	{
		return mm::String::Compare(IterStateData.GetResState()->Name, InName);
	});
}

const anm::AsmStateData* anm::AsmData::FindStateData(const char* InName) const
{
	return StateDatas.TryBinarySearch([InName](const anm::AsmStateData& IterStateData)
	{
		return mm::String::Compare(IterStateData.GetResState()->Name, InName);
	});
}

bool anm::AsmData::SetEnterNotify(uint32 InLayerIndex, const char* InStateName, const anm::AsmNotify& InNotify)
{
	anm::AsmStateData* StateData = FindStateData(InStateName);

	if (not StateData)
	{
		return false;
	}

	StateData->SetEnterNotify(InLayerIndex, InNotify);

	return true;
}

bool anm::AsmData::SetLeaveNotify(uint32 InLayerIndex, const char* InStateName, const anm::AsmNotify& InNotify)
{
	anm::AsmStateData* StateData = FindStateData(InStateName);

	if (not StateData)
	{
		return false;
	}

	StateData->SetLeaveNotify(InLayerIndex, InNotify);

	return true;
}

bool anm::AsmData::SetFrameNotify(uint32 InLayerIndex, const char* InStateName, float InFrame, const anm::AsmNotify& InNotify)
{
	anm::AsmStateData* StateData = FindStateData(InStateName);

	if (not StateData)
	{
		return false;
	}

	StateData->SetFrameNotify(InLayerIndex, 0, InFrame, InNotify);

	return true;
}

void anm::AsmData::SortNotifies(uint32 InLayerIndex)
{
	for (anm::AsmStateData& StateData : StateDatas)
	{
		StateData.SortNotifies(InLayerIndex);
	}
}

const anm::ResAsmStateArray* anm::AsmData::GetResStateArray() const
{
	return ResStateArray;
}

const anm::Skeleton* anm::AsmData::GetSkeleton() const
{
	return Skeleton;
}

const mm::BinaryArray<anm::AsmStateData>& anm::AsmData::GetStateDatas() const
{
	return StateDatas;
}
