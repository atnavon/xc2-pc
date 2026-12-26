#include "DrMdoCtlNode.h"

#include "DrCalcManager.h"
#include "DrCalcViewManager.h"
#include "DrManager.h"
#include "DrMdoModelBinary.h"

#include "grlib/Buffer3.h"
#include "grlib/BufferWriter.h"

ml::DrMdoCtlNode::DrMdoCtlNode(uint8 InViewIndex)
	: ml::DrMdoCtlMat(InViewIndex)
{
}

ml::DrMdoCtlNode::~DrMdoCtlNode()
{
}

void ml::DrMdoCtlNode::ReserveNodeWork(mm::PackedBufferBuilder& InBuilder)
{
	const ml::bin::DrMdoNodeData* BinNodeData = mm::Mem::Offset<ml::bin::DrMdoNodeData>(Work->BinModelData, Work->BinModelData->NodeDataOffset);

	NodeCount = BinNodeData->NodeCount;
	RenderNodeCount = BinNodeData->RenderNodeCount;

	InBuilder.Reserve<mm::Mat44>(NodeCount);
	InBuilder.Reserve<mm::Mat44>(NodeCount);
	InBuilder.Reserve<grlib::Buffer3>();
}

void ml::DrMdoCtlNode::InitNodeWork(mm::PackedBufferBuilder& InBuilder)
{
	const ml::bin::DrMdoNodeData* BinNodeData = mm::Mem::Offset<ml::bin::DrMdoNodeData>(Work->BinModelData, Work->BinModelData->NodeDataOffset);
	const DirectX::XMFLOAT4X4* BinMatrices = mm::Mem::Offset<DirectX::XMFLOAT4X4>(BinNodeData, BinNodeData->MatricesOffset);

	NodeMatrices_Dbl[0] = InBuilder.AddMany<mm::Mat44>(NodeCount);
	NodeMatrices_Dbl[1] = InBuilder.AddMany<mm::Mat44>(NodeCount);

	for (uint32 i = 0; i < NodeCount; ++i)
	{
		mm::Mat44 NodeMatrix = mm::Mat44::Invert(BinMatrices[i]);

		NodeMatrices_Dbl[0][i] = NodeMatrix;
		NodeMatrices_Dbl[1][i] = NodeMatrix;
	}

	Work->NodesUniformBlock = InBuilder.Add<grlib::Buffer3>();
	InitNodesUniformBlock(Work->NodesUniformBlock, RenderNodeCount);

	MatFlags.Set(ml::DrMdoCtlMatFlag_NodesReset);
}

void ml::DrMdoCtlNode::UpdateNode()
{
	ModelScale = mm::Mat44::Length(WorldMatrix);
	BoundsMin = mm::Vec3(100000);
	BoundsMax = mm::Vec3(-100000);

	if (NodeCount > 0)
	{
		const mm::Mat44* NodeMatricesArray = NodeMatrices_Dbl[ml::DrDblPauseNow];
		const ml::bin::DrMdoNodeData* BinNodeData = mm::Mem::Offset<ml::bin::DrMdoNodeData>(Work->BinModelData, Work->BinModelData->NodeDataOffset);

		for (uint32 i = 0; i < NodeCount; ++i)
		{
			const ml::bin::DrMdoNode* BinNode = mm::Mem::Offset<ml::bin::DrMdoNode>(BinNodeData, BinNodeData->NodesOffset, i);

			if (BinNode->BoundsRadius <= 0.0f)
			{
				continue;
			}

			const mm::Mat44& NodeMatrix = NodeMatricesArray[i];
			mm::Vec3 BoundsCenter;

			if (BinNode->Flags & ml::bin::DrMdoNodeFlag_BoundsOffset)
			{
				const ml::bin::DrMdoNodeBounds* BinBounds = mm::Mem::Offset<ml::bin::DrMdoNodeBounds>(BinNodeData, BinNodeData->BoundsOffset, BinNode->BoundsIndex);

				BoundsCenter = mm::Mat44::TransformPos(NodeMatrix, BinBounds->Center);
			}
			else
			{
				BoundsCenter = mm::Mat44::GetTranslation(NodeMatrix);
			}

			mm::Vec3 WorldBoundsCenter = mm::Mat44::TransformPos(WorldMatrix, BoundsCenter);
			float ScaledBoundsRadius = ModelScale * mm::Mat44::Length(NodeMatrix) * BinNode->BoundsRadius;

			BoundsMin = mm::Vec3::Min(BoundsMin, WorldBoundsCenter - mm::Vec3(ScaledBoundsRadius));
			BoundsMax = mm::Vec3::Max(BoundsMax, WorldBoundsCenter + mm::Vec3(ScaledBoundsRadius));
		}
	}
	else
	{
		mm::Vec3 Corners[8];

		mm::Math::GetBoxCornersMinMax(Corners, Work->BinModelData->BoundsMin, Work->BinModelData->BoundsMax);

		for (const mm::Vec3& Corner : Corners)
		{
			mm::Vec3 WorldCorner = mm::Mat44::TransformPos(WorldMatrix, Corner);

			BoundsMin = mm::Vec3::Min(BoundsMin, WorldCorner);
			BoundsMax = mm::Vec3::Max(BoundsMax, WorldCorner);
		}
	}

	mm::Vec3 PrevBoundsCenter = BoundsCenter;

	BoundsSize = (BoundsMax - BoundsMin) * 0.5f;
	BoundsCenter = BoundsMin + BoundsSize;
	BoundsRadius = mm::Vec3::Length(BoundsSize);

	if (mm::Vec3::DistanceSqr(BoundsCenter, PrevBoundsCenter) >= mm::Math::Sqr(BoundsRadius))
	{
		UpdateFlags.Set(ml::DrMdoCtlMatUpdateFlag_BoundsMoved);
	}

	UpdateCameraOverlap();
}

void ml::DrMdoCtlNode::UpdateCameraOverlap()
{
	if (not MatFlags.Test(ml::DrMdoCtlMatFlag_CameraOverlapFadeEnable))
	{
		CameraOverlapAlphaFactor = 0.0f;

		if (not MatFlags.Test(ml::DrMdoCtlMatFlag_CameraOverlapClipEnable))
		{
			CameraOverlapRemaining = 0.0f;
			MatFlags.Clear(ml::DrMdoCtlMatFlag_CameraOverlapClip);

			return;
		}
	}

	const ml::DrCalcViewManager& ViewManager = DrawManager->GetCalcManager().GetViewManager();
	bool bCameraOverlap = false;
	bool bForceFadeOut = false;

	if (mm::Vec3::IsWithin(ViewManager.GetCameraPos(), BoundsMin, BoundsMax, ViewManager.GetNear()))
	{
		if (NodeCount)
		{
			const mm::Mat44* NodeMatricesArray = NodeMatrices_Dbl[ml::DrDblPauseNow];
			const ml::bin::DrMdoNodeData* BinNodeData = mm::Mem::Offset<ml::bin::DrMdoNodeData>(Work->BinModelData, Work->BinModelData->NodeDataOffset);

			if (BinNodeData->BoundsOffset)
			{
				for (uint32 i = 0; i < NodeCount; ++i)
				{
					const ml::bin::DrMdoNode* BinNode = mm::Mem::Offset<ml::bin::DrMdoNode>(BinNodeData, BinNodeData->NodesOffset, i);

					if (BinNode->BoundsRadius <= 0.0f)
					{
						continue;
					}

					if (BinNode->Flags & ml::bin::DrMdoNodeFlag_NoCameraOverlap)
					{
						continue;
					}

					mm::Mat44 NodeMatrix = mm::Mat44::Mul(NodeMatricesArray[i], WorldMatrix);

					if (mm::Vec3::Dot(mm::Vec3::Cross(mm::Mat44::GetUp(NodeMatrix), mm::Mat44::GetForward(NodeMatrix)), mm::Mat44::GetSide(NodeMatrix)) <= 0.001f)
					{
						continue;
					}

					const ml::bin::DrMdoNodeBounds* BinBounds = mm::Mem::Offset<ml::bin::DrMdoNodeBounds>(BinNodeData, BinNodeData->BoundsOffset, BinNode->BoundsIndex);

					mm::Vec3 BoundsDistance = mm::Mat44::TransformPos(mm::Mat44::Invert(NodeMatrix), ViewManager.GetCameraPos()) - BinBounds->Center;
					mm::Vec3 BoundsSize = BinBounds->Size;

					if (mm::Vec3::IsWithin(BoundsDistance, -BoundsSize, BoundsSize, ViewManager.GetNear()))
					{
						bCameraOverlap = true;
						bForceFadeOut = mm::Vec3::IsWithin(BoundsDistance, -BoundsSize, BoundsSize);

						break;
					}
				}
			}
			else
			{
				bCameraOverlap = true;
			}
		}
		else
		{
			bCameraOverlap = true;
		}
	}
	else
	{
		bCameraOverlap = false;
	}

	if (MatFlags.Test(ml::DrMdoCtlMatFlag_CameraOverlapClipEnable))
	{
		if (mm::Vec3::IsWithin(ViewManager.GetCameraPos(), BoundsMin, BoundsMax, ViewManager.GetNear() + 1.0f))
		{
			CameraOverlapRemaining -= DrawManager->GetSpeed();
		}
		else
		{
			CameraOverlapRemaining -= 10.0f * DrawManager->GetSpeed();
		}

		if (CameraOverlapRemaining < 0.0f)
		{
			CameraOverlapRemaining = 0.0f;

			if (bCameraOverlap)
			{
				MatFlags.Set(ml::DrMdoCtlMatFlag_CameraOverlapClip);
			}
			else
			{
				MatFlags.Clear(ml::DrMdoCtlMatFlag_CameraOverlapClip);
			}
		}
		else
		{
			MatFlags.Set(ml::DrMdoCtlMatFlag_CameraOverlapClip);
		}

		if (bCameraOverlap)
		{
			CameraOverlapRemaining = 30.0f;
		}
	}
	else
	{
		CameraOverlapRemaining = 0.0f;
		MatFlags.Clear(ml::DrMdoCtlMatFlag_CameraOverlapClip);
	}

	if (MatFlags.Test(ml::DrMdoCtlMatFlag_CameraOverlapFadeEnable))
	{
		float Increment = 0.2f * DrawManager->GetSpeed();

		if (bCameraOverlap)
		{
			UpdateFlags.Set(ml::DrMdoCtlMatUpdateFlag_CameraOverlapAlpha);

			if (bForceFadeOut)
			{
				CameraOverlapAlphaFactor = 1.0f;
			}
			else
			{
				CameraOverlapAlphaFactor = mm::Math::Clamp(CameraOverlapAlphaFactor + Increment, 0.5f, 1.0f);
			}
		}
		else
		{
			CameraOverlapAlphaFactor = mm::Math::Max(CameraOverlapAlphaFactor - Increment, 0.0f);

			if (CameraOverlapAlphaFactor > 0.0f)
			{
				UpdateFlags.Set(ml::DrMdoCtlMatUpdateFlag_CameraOverlapAlpha);
			}
		}
	}
}

void ml::DrMdoCtlNode::UpdateNodesUniformBlock()
{
	mm::Mat44* NodeMatricesArray = NodeMatrices_Dbl[ml::DrDblPauseNow];
	const ml::bin::DrMdoNodeData* BinNodeData = mm::Mem::Offset<ml::bin::DrMdoNodeData>(Work->BinModelData, Work->BinModelData->NodeDataOffset);
	const DirectX::XMFLOAT4X4* BinMatrices = mm::Mem::Offset<DirectX::XMFLOAT4X4>(BinNodeData, BinNodeData->MatricesOffset);

	if (MatFlags.Test(ml::DrMdoCtlMatFlag_NodesReset))
	{
		MatFlags.Clear(ml::DrMdoCtlMatFlag_NodesReset);

		grlib::BufferWriter Writer(Work->NodesUniformBlock->GetBuffer());
		grlib::BufferWriter OldWriter(Work->NodesUniformBlock->GetOldBuffer());

		for (uint32 i = 0; i < RenderNodeCount; ++i)
		{
			const ml::bin::DrMdoNode* BinNode = mm::Mem::Offset<ml::bin::DrMdoNode>(BinNodeData, BinNodeData->NodesOffset, i);

			if (BinNode->Flags & ml::bin::DrMdoNodeFlag_FixedOffsetConstraint)
			{
				const ml::bin::DrMdoNodeConstraint* BinConstraint = mm::Mem::Offset<ml::bin::DrMdoNodeConstraint>(BinNodeData, BinNodeData->ConstraintsOffset, BinNode->ConstraintIndex);

				mm::Mat44::SetTranslationInline(NodeMatricesArray[i], mm::Mat44::TransformPos(NodeMatricesArray[BinNode->ParentNodeIndex], BinConstraint->FixedOffset));
			}

			mm::Mat44 NodeMatrix = mm::Mat44::Mul(BinMatrices[i], NodeMatricesArray[i]);

			Writer.Mat34Transpose(NodeMatrix);
			OldWriter.Mat34Transpose(NodeMatrix);
		}

		Work->NodesUniformBlock->Flush();
		Work->NodesUniformBlock->FlushOld();
	}
	else
	{
		grlib::BufferWriter Writer(Work->NodesUniformBlock->GetBuffer());

		bool bFirstPass = true;
		bool bRepeat = false;

		const ml::bin::DrMdoNode* BinNodes = mm::Mem::Offset<ml::bin::DrMdoNode>(BinNodeData, BinNodeData->NodesOffset);

		do
		{
			bRepeat = false;

			for (uint32 i = 0; i < RenderNodeCount; ++i)
			{
				const ml::bin::DrMdoNode* BinNode = &BinNodes[i];

				if (BinNode->Flags & (ml::bin::DrMdoNodeFlag_FixedOffsetConstraint | ml::bin::DrMdoNodeFlag_DistanceConstraint))
				{
					if (not bFirstPass
						or i >= BinNode->ParentNodeIndex
						or not (BinNodes[BinNode->ParentNodeIndex].Flags & (ml::bin::DrMdoNodeFlag_FixedOffsetConstraint | ml::bin::DrMdoNodeFlag_DistanceConstraint)))
					{
						const ml::bin::DrMdoNodeConstraint* BinConstraint = mm::Mem::Offset<ml::bin::DrMdoNodeConstraint>(BinNodeData, BinNodeData->ConstraintsOffset, BinNode->ConstraintIndex);

						if (BinNode->Flags & ml::bin::DrMdoNodeFlag_FixedOffsetConstraint)
						{
							mm::Mat44::SetTranslationInline(NodeMatricesArray[i], mm::Mat44::TransformPos(NodeMatricesArray[BinNode->ParentNodeIndex], BinConstraint->FixedOffset));
						}
						else if (BinNode->Flags & ml::bin::DrMdoNodeFlag_DistanceConstraint)
						{
							mm::Vec3 OffsetPos = mm::Mat44::TransformPos(NodeMatricesArray[BinNode->ParentNodeIndex], BinConstraint->FixedOffset);
							mm::Vec3 Difference = mm::Mat44::GetTranslation(NodeMatricesArray[i]) - OffsetPos;
							float Distance = mm::Vec3::Length(Difference);
							float MaxDistance = BinConstraint->MaxDistance * 0.998f;

							if (Distance > MaxDistance)
							{
								mm::Mat44::SetTranslationInline(NodeMatricesArray[i], OffsetPos + (Difference * (MaxDistance / Distance)));
							}
						}
					}
					else
					{
						bRepeat = true;
					}
				}
			}

			bFirstPass = false;
		}
		while (bRepeat);

		for (uint32 i = 0; i < RenderNodeCount; ++i)
		{
			mm::Mat44 NodeMatrix = mm::Mat44::Mul(BinMatrices[i], NodeMatricesArray[i]);

			Writer.Mat34Transpose(NodeMatrix);
		}

		Work->NodesUniformBlock->Flush();
	}
}

uint32 ml::DrMdoCtlNode::GetNodeCount() const
{
	return NodeCount;
}

const mm::Mat44& ml::DrMdoCtlNode::GetNodeMatrix(uint32 InNodeIndex)
{
	return NodeMatrices_Dbl[ml::DrDblNext][InNodeIndex];
}

mm::Mat44* ml::DrMdoCtlNode::GetNodeMatrixPtr(uint32 InNodeIndex)
{
	return &NodeMatrices_Dbl[ml::DrDblNext][InNodeIndex];
}

const char* ml::DrMdoCtlNode::GetNodeBoneName(uint32 InNodeIndex) const
{
	const ml::bin::DrMdoNodeData* BinNodeData = mm::Mem::Offset<ml::bin::DrMdoNodeData>(Work->BinModelData, Work->BinModelData->NodeDataOffset);
	const ml::bin::DrMdoNode* BinNodes = mm::Mem::Offset<ml::bin::DrMdoNode>(BinNodeData, BinNodeData->NodesOffset);

	return mm::Mem::Offset<char>(BinNodeData, BinNodes[InNodeIndex].NameOffset);
}

int32 ml::DrMdoCtlNode::GetNodeIndex(const char* InBoneName) const
{
	const ml::bin::DrMdoNodeData* BinNodeData = mm::Mem::Offset<ml::bin::DrMdoNodeData>(Work->BinModelData, Work->BinModelData->NodeDataOffset);

	for (uint32 i = 0; i < NodeCount; ++i)
	{
		const ml::bin::DrMdoNode* BinNode = mm::Mem::Offset<ml::bin::DrMdoNode>(BinNodeData, BinNodeData->NodesOffset, i);
		const char* NodeName = mm::Mem::Offset<char>(BinNodeData, BinNode->NameOffset);

		if (mm::String::Equals(NodeName, InBoneName))
		{
			return i;
		}
	}

	return -1;
}
