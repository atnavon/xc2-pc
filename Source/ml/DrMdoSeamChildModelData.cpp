#include "DrMdoSeamChildModelData.h"

#include "DrMdoCtlSeamBinary.h"
#include "DrMdoSeamChildModelInstance.h"

#include "mm/PackedBufferBuilder.h"
#include "mm/Path.h"

void ml::DrMdoSeamChildModelData::Reserve(mm::PackedBufferBuilder& InBuilder, const ml::bin::DrMdoSeamChildModelData* InBinData)
{
	InBuilder.Reserve<ml::DrMdoSeamChildModelData>();
	InBuilder.Reserve<ml::DrMdoSeamChildModelInstance>(InBinData->InstanceCount);
}

ml::DrMdoSeamChildModelData* ml::DrMdoSeamChildModelData::Create(mm::PackedBufferBuilder& InBuilder, const ml::bin::DrMdoSeamChildModelData* InBinData, const char* InFilePath)
{
	ml::DrMdoSeamChildModelData* ChildModelData = InBuilder.Add<ml::DrMdoSeamChildModelData>();

	ChildModelData->Instances = InBuilder.AddMany<ml::DrMdoSeamChildModelInstance>(InBinData->InstanceCount);
	ChildModelData->InstanceCount = InBinData->InstanceCount;
	ChildModelData->Initialize(InBinData, InFilePath);

	return ChildModelData;
}

void ml::DrMdoSeamChildModelData::Initialize(const ml::bin::DrMdoSeamChildModelData* InBinData, const char* InFilePath)
{
	BinData = InBinData;

	StreamingFileDirectory = InFilePath;

	mm::Path::RemoveFileName(StreamingFileDirectory);

	StreamingFileDirectory.Append('/');

	for (uint32 i = 0; i < BinData->ModelCount; ++i)
	{
		const ml::bin::DrMdoSeamChildModel* BinModel = mm::Mem::Offset<ml::bin::DrMdoSeamChildModel>(BinData, BinData->ModelsOffset, i);

		for (uint32 j = 0; j < BinModel->InstanceCount; ++j)
		{
			const ml::bin::DrMdoSeamChildModelInstance* BinInstance = mm::Mem::Offset<ml::bin::DrMdoSeamChildModelInstance>(BinData, BinData->InstancesOffset, BinModel->FirstInstanceIndex + j);
			const DirectX::XMFLOAT4X4* BinMatrix = mm::Mem::Offset<DirectX::XMFLOAT4X4>(BinData, BinData->MatricesOffset, BinModel->FirstInstanceIndex + j);

			Instances[BinModel->FirstInstanceIndex + j].Initialize(BinData, BinModel, BinInstance, BinMatrix);
		}
	}
}

void ml::DrMdoSeamChildModelData::Finalize()
{
	mm::SafeDestructN(Instances, InstanceCount);
}

void ml::DrMdoSeamChildModelData::Release()
{
	Finalize();

	Flags.Set(ml::DrMdoSeamChildModelDataFlag_PendingReleaseEven + ml::DrDblNext);
}

void ml::DrMdoSeamChildModelData::Update(const ml::DrMdoSeamReadManager& InReadManager, bool bInDisp, float InSpeed)
{
	if (Flags.Test(ml::DrMdoSeamChildModelDataFlag_PendingReleaseEven + ml::DrDblNow))
	{
		Flags.Set(ml::DrMdoSeamChildModelDataFlag_Release);
	}

	if (Flags.Test(ml::DrMdoSeamChildModelDataFlag_Release))
	{
		return;
	}

	for (uint32 i = 0; i < BinData->ModelCount; ++i)
	{
		const ml::bin::DrMdoSeamChildModel* BinModel = mm::Mem::Offset<ml::bin::DrMdoSeamChildModel>(BinData, BinData->ModelsOffset, i);

		for (uint32 j = 0; j < BinModel->InstanceCount; ++j)
		{
			Instances[BinModel->FirstInstanceIndex + j].Update(InReadManager, StreamingFileDirectory, bInDisp, InSpeed);
		}
	}
}
