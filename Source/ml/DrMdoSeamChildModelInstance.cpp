#include "DrMdoSeamChildModelInstance.h"

#include "DrCalcManager.h"
#include "DrCalcViewManager.h"
#include "DrManager.h"
#include "DrMdoCtlObj.h"
#include "DrMdoCtlSeamBinary.h"
#include "DrMdoManager.h"
#include "DrMdoSeamReadManager.h"
#include "DrMdoSeamResource.h"

#include "mm/InlineString.h"

ml::DrMdoSeamChildModelInstance::~DrMdoSeamChildModelInstance()
{
	Finalize();
}

void ml::DrMdoSeamChildModelInstance::Initialize(const void* InBinBase, const ml::bin::DrMdoSeamChildModel* InBinModel, const ml::bin::DrMdoSeamChildModelInstance* InBinInstance, const DirectX::XMFLOAT4X4* InBinMatrix)
{
	BinBase = InBinBase;
	BinModel = InBinModel;
	BinInstance = InBinInstance;
	BinMatrix = InBinMatrix;
}

void ml::DrMdoSeamChildModelInstance::Finalize()
{
	mm::SafeRelease(ModelObj);
}

void ml::DrMdoSeamChildModelInstance::Update(const ml::DrMdoSeamReadManager& InReadManager, const char* InStreamingFileDirectory, bool bInDisp, float InSpeed)
{
	ml::DrManager& DrawManager = ml::DrManager::Get();
	mm::Mat44 WorldMatrix(*BinMatrix);

	float ExtraDistance = 0.0f;

	if (ModelObj)
	{
		ExtraDistance = 10.0f;
	}

	bool bEnabled = InReadManager.IsReadPosInRange(mm::Mat44::GetTranslation(WorldMatrix), BinModel->CullDistance + ExtraDistance);

	if (ModelObj)
	{
		if (BinInstance->Flags & ml::bin::DrMdoSeamChildModelInstanceFlag_PartId)
		{
			if (DrawManager.IsPartIdHide(BinInstance->PartId1) or DrawManager.IsPartIdHide(BinInstance->PartId2))
			{
				ReleaseElapsed = ml::DrMdoSeamResource::RELEASE_FRAME;

				bEnabled = false;
			}
		}

		if (bEnabled)
		{
			ReleaseElapsed = 0.0f;
		}
		else
		{
			if (DrawManager.GetCalcManager().GetViewManager().IsSceneReset())
			{
				ReleaseElapsed = ml::DrMdoSeamResource::RELEASE_FRAME;
			}
			else
			{
				ReleaseElapsed += DrawManager.GetSpeed();
			}
		}
	}
	else
	{
		if (BinInstance->Flags & ml::bin::DrMdoSeamChildModelInstanceFlag_PartId)
		{
			if (DrawManager.IsPartIdHide(BinInstance->PartId1) or DrawManager.IsPartIdHide(BinInstance->PartId2))
			{
				bEnabled = false;
			}
		}

		if (bEnabled)
		{
			const char* BinStreamingFileName = mm::Mem::Offset<char>(BinBase, BinModel->StreamingFileNameOffset);

			mm::Str256 StreamingFilePath = mm::Str256::Concat(InStreamingFileDirectory, BinStreamingFileName, ".wismt");

			ModelObj = DrawManager.GetModelManager().CreateModel(mm::Mem::Offset(BinBase, BinModel->DataOffset), StreamingFilePath, DrawManager.GetActiveViewIndex());
			ModelObj->SetWorldMatrix(WorldMatrix);
			ModelObj->SetName(BinStreamingFileName);
		}

		ReleaseElapsed = 0.0f;
	}

	if (ReleaseElapsed >= ml::DrMdoSeamResource::RELEASE_FRAME)
	{
		ModelObj->Release();
		ModelObj = nullptr;
	}

	if (ModelObj)
	{
		ModelObj->SetDisp(bInDisp);
		ModelObj->SetSpeed(InSpeed);
	}
}
