#include "DrMdoSamplerManager.h"

#include "DrManager.h"
#include "DrMdoSamplerData.h"

ml::DrMdoSamplerManager::DrMdoSamplerManager()
{
	mm::Mem::Set(ViewLodBias, 0.0f);
}

ml::DrMdoSamplerManager::~DrMdoSamplerManager()
{
	for (uint32 i = 0; i < ml::RENDER_VIEW_MAX; ++i)
	{
		SamplerDataList[i].DeleteAll(ml::DrManager::Get().GetClassMem());
	}
}

void ml::DrMdoSamplerManager::BeginUpdate()
{
	for (uint32 i = 0; i < ml::RENDER_VIEW_MAX; ++i)
	{
		const ml::DrRenderView& View = ml::DrManager::Get().GetView(i);

		if (View.Flags.Test(ml::DrRenderViewFlag_Active) and ViewLodBias[i] != View.LodBias)
		{
			ViewLodBias[i] = View.LodBias;

			for (ml::DrMdoSamplerData* SamplerData : SamplerDataList[i])
			{
				SamplerData->SetLodBias(View.LodBias);
			}
		}
	}
}

ml::DrMdoSamplerData* ml::DrMdoSamplerManager::CreateSamplerData(const void* InBinSamplerData, uint8 InViewIndex)
{
	for (ml::DrMdoSamplerData* SamplerData : SamplerDataList[InViewIndex])
	{
		if (SamplerData->GetBinSamplerData() == InBinSamplerData)
		{
			SamplerData->AddRef();

			return SamplerData;
		}
	}

	ml::DrMdoSamplerData* SamplerData = mm::New<ml::DrMdoSamplerData>(MM_TAG_ALLOC(ml::DrManager::Get().GetClassMem()), InBinSamplerData, ViewLodBias[InViewIndex]);

	SamplerDataList[InViewIndex].Add(SamplerData);

	return SamplerData;
}

void ml::DrMdoSamplerManager::ReleaseSamplerData(ml::DrMdoSamplerData* InSamplerData, uint8 InViewIndex)
{
	if (not InSamplerData->DecRef())
	{
		SamplerDataList[InViewIndex].Delete(ml::DrManager::Get().GetClassMem(), InSamplerData);
	}
}
