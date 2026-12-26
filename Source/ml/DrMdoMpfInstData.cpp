#include "DrMdoMpfInstData.h"

#include "DrCalcViewManager.h"
#include "DrManager.h"
#include "DrMdoMpfBinary.h"
#include "DrMdoMpfRenderData.h"
#include "DrMdoPointerAlphaManager.h"
#include "DrMdoSeamMpfInstanceList.h"
#include "DrPostParams.h"

ml::DrMdoMpfInstData::DrMdoMpfInstData()
{
}

ml::DrMdoMpfInstData::~DrMdoMpfInstData()
{
}

void ml::DrMdoMpfInstData::Initialize(const ml::bin::DrMdoMpfData* InBinData)
{
	BinObjects = mm::Mem::Offset<ml::bin::DrMdoMpfObject>(InBinData, InBinData->ObjectsOffset);
}

void ml::DrMdoMpfInstData::UpdateRenderList(const ml::DrCalcViewManager& InViewManager, ml::DrMdoMpfRenderData* InRenderData, ml::DrMdoSeamMpfInstanceList* InInstanceList)
{
	RenderData = InRenderData;
	InstanceList = InInstanceList;
	DistanceScale = ml::DrManager::Get().GetPostParams().MpfDistanceScale;

	for (uint32 i = 0; i < InInstanceList->GetRenderTreeRootNodeCount(); ++i)
	{
		const ml::bin::DrMdoMpfRenderTreeNode* BinNode = InInstanceList->GetBinRenderTreeNode(i);
		const ml::bin::DrMdoMpfObject* BinObject = &BinObjects[BinNode->ObjectIndex];

		TraverseRenderTree(InViewManager, BinNode, BinObject->ViewDistance * DistanceScale);
	}

	RenderData = nullptr;
	InstanceList = nullptr;
}

void ml::DrMdoMpfInstData::TraverseRenderTree(const ml::DrCalcViewManager& InViewManager, const ml::bin::DrMdoMpfRenderTreeNode* InBinNode, float InViewDistance)
{
	float CameraDistanceSqr = mm::Vec3::DistanceSqr(InViewManager.GetCameraPos(), InBinNode->BoundsCenter);

	if (CameraDistanceSqr > mm::Math::Sqr(InViewDistance + InBinNode->BoundsRadius))
	{
		return;
	}

	if (InBinNode->InstanceCount)
	{
		const uint32* InstanceIndices = InstanceList->GetRenderTreeNodeInstanceIndices(InBinNode);

		AddRenderInstances(InViewManager, InBinNode->ObjectIndex, InstanceIndices, InBinNode->InstanceCount);
	}

	const ml::DrCalcViewFrustumClipper& FrustumClipper = InViewManager.GetFrustumClipper();

	for (uint32 i = 0; i < InBinNode->ChildNodeCount; ++i)
	{
		uint32 ChildNodeIndex = InstanceList->GetRenderTreeNodeChildIndex(InBinNode, i);
		const ml::bin::DrMdoMpfRenderTreeNode* BinChildNode = InstanceList->GetBinRenderTreeNode(ChildNodeIndex);

		if (not FrustumClipper.ClipTestSphere(BinChildNode->BoundsCenter, BinChildNode->BoundsRadius))
		{
			continue;
		}

		TraverseRenderTree(InViewManager, BinChildNode, InViewDistance);
	}
}

void ml::DrMdoMpfInstData::AddRenderInstances(const ml::DrCalcViewManager& InViewManager, uint32 InObjectIndex, const uint32* InInstanceIndices, uint32 InInstanceCount)
{
	const ml::bin::DrMdoMpfObject* BinObject = &BinObjects[InObjectIndex];
	float ViewDistance = BinObject->ViewDistance * DistanceScale;
	float ViewDistanceSqr = mm::Math::Sqr(ViewDistance);
	float FarFadeOutRange = ViewDistance * 0.05f;
	float FarFadeOutDistance = ViewDistance - FarFadeOutRange;
	float FadeInStartDistanceSqr = mm::Math::Sqr(BinObject->BoundsRadius * 2.5f);
	float FadeInEndDistanceSqr = mm::Math::Sqr(BinObject->BoundsRadius * 3.3f);
	float NearFadeOutDistanceSqr = mm::Math::Sqr(BinObject->BoundsRadius * 1.7f);

	const ml::DrCalcViewFrustumClipper& FrustumClipper = InViewManager.GetFrustumClipper();
	ml::DrMdoPointerAlphaManager& PointerAlphaManager = RenderData->GetPointerAlphaManager();

	for (uint32 i = 0; i < InInstanceCount; ++i)
	{
		const ml::bin::DrMdoMpfInstance* BinInstance = InstanceList->GetBinInstance(InInstanceIndices[i]);
		float CameraDistanceSqr = mm::Vec3::DistanceSqr(InViewManager.GetCameraPos(), BinInstance->Position);

		if (CameraDistanceSqr > ViewDistanceSqr)
		{
			continue;
		}

		if (not FrustumClipper.ClipTestSphere(BinInstance->Position, BinObject->BoundsRadius))
		{
			continue;
		}

		if (CameraDistanceSqr >= FadeInEndDistanceSqr)
		{
			if (CameraDistanceSqr > mm::Math::Sqr(FarFadeOutDistance))
			{
				float Alpha = 1.0f - ((mm::Math::Sqrt(CameraDistanceSqr) - FarFadeOutDistance) / FarFadeOutRange);

				RenderData->AddInstance(InObjectIndex, BinInstance, Alpha);
			}
			else
			{
				RenderData->AddInstance(InObjectIndex, BinInstance);
			}
		}
		else if (CameraDistanceSqr >= FadeInStartDistanceSqr)
		{
			float Alpha;

			if (InViewManager.IsMpfAlphaReset())
			{
				Alpha = PointerAlphaManager.ResetAlpha(BinInstance, true);
			}
			else
			{
				Alpha = PointerAlphaManager.UpdateAlpha(BinInstance, true);
			}

			if (Alpha < 1.0f)
			{
				RenderData->AddInstance(InObjectIndex, BinInstance, Alpha);
			}
			else
			{
				RenderData->AddInstance(InObjectIndex, BinInstance);
			}
		}
		else
		{
			float Alpha;

			if (InViewManager.IsMpfAlphaReset())
			{
				Alpha = PointerAlphaManager.ResetAlpha(BinInstance, false);
			}
			else
			{
				Alpha = PointerAlphaManager.UpdateAlpha(BinInstance, false);
			}

			if (Alpha > 0.0f and CameraDistanceSqr > NearFadeOutDistanceSqr)
			{
				RenderData->AddInstance(InObjectIndex, BinInstance, Alpha);
			}
		}
	}
}
