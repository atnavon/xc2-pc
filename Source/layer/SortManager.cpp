#include "SortManager.h"

#include "Manager.h"
#include "RenderManager.h"
#include "SortObj.h"

layer::SortManager::SortManager(uint32 InLayer2DCount, uint32 InLayer3DCount)
{
	Layer2DCount = InLayer2DCount;
	Layer3DCount = InLayer3DCount;

	mm::PackedBufferBuilder BufferBuilder;

	BufferBuilder.Reserve<layer::SortObj*>(Layer2DCount);
	BufferBuilder.Reserve<layer::SortObj*>(Layer2DCount);
	mm::Bitmap32::Reserve(BufferBuilder, Layer2DCount);

	BufferBuilder.Reserve<layer::SortObj*>(Layer3DCount);
	BufferBuilder.Reserve<layer::SortObj*>(Layer3DCount);
	mm::Bitmap32::Reserve(BufferBuilder, Layer3DCount);

	WorkBuffer = BufferBuilder.Allocate(MM_TAG_ALLOC(Mem_Work));

	LayerHeads2D = BufferBuilder.AddManyUninitialized<layer::SortObj*>(Layer2DCount);
	LayerTails2D = BufferBuilder.AddManyUninitialized<layer::SortObj*>(Layer2DCount);
	LayersBitmap2D.Initialize(BufferBuilder, Layer2DCount);

	LayerHeads3D = BufferBuilder.AddManyUninitialized<layer::SortObj*>(Layer3DCount);
	LayerTails3D = BufferBuilder.AddManyUninitialized<layer::SortObj*>(Layer3DCount);
	LayersBitmap3D.Initialize(BufferBuilder, Layer3DCount);
}

layer::SortManager::~SortManager()
{
	mm::Free(Mem_Work, WorkBuffer);
}

void layer::SortManager::BeginUpdate()
{
	LayersBitmap2D.Clear();
	LayersBitmap3D.Clear();
	RenderListHead = nullptr;
	RenderListTail = nullptr;
	RenderGroup = layer::RenderGroup_UI;
	RenderGroups.Clear();
}

void layer::SortManager::EndUpdate()
{
	for (uint32 i = 0; i < Layer3DCount; ++i)
	{
		if (LayersBitmap3D.Test(i))
		{
			if (RenderListHead)
			{
				RenderListTail->SetNext(LayerHeads3D[i]);
			}
			else
			{
				RenderListHead = LayerHeads3D[i];
			}

			RenderListTail = LayerTails3D[i];
		}
	}

	for (uint32 i = 0; i < Layer2DCount; ++i)
	{
		if (LayersBitmap2D.Test(i))
		{
			if (RenderListHead)
			{
				RenderListTail->SetNext(LayerHeads2D[i]);
			}
			else
			{
				RenderListHead = LayerHeads2D[i];
			}

			RenderListTail = LayerTails2D[i];
		}
	}
}

void layer::SortManager::Render()
{
	const layer::RenderGroups& ActiveRenderGroups = layer::Manager::Get().GetRenderManager().GetRenderGroups();

	for (layer::SortObj* IterObj = RenderListHead; IterObj; IterObj = IterObj->GetNext())
	{
		if (IterObj->GetRenderGroups().TestAny(ActiveRenderGroups))
		{
			IterObj->Render();
		}
	}
}

void layer::SortManager::AddObj2D(layer::SortObj* InSortObj, uint32 InLayerIndex)
{
	if (InLayerIndex < Layer2DCount)
	{
		AddObj(InSortObj, InLayerIndex, LayerHeads2D, LayerTails2D, LayersBitmap2D);
	}
	else
	{
		AddObj(InSortObj, Layer2DCount - 1, LayerHeads2D, LayerTails2D, LayersBitmap2D);
	}
}

void layer::SortManager::AddObj3D(layer::SortObj* InSortObj, float InDepth)
{
	float Depth = InDepth / DepthRange;

	if (Depth >= 1.0f)
	{
		AddObj(InSortObj, 0, LayerHeads3D, LayerTails3D, LayersBitmap3D);
	}
	else if (Depth <= 0.001f)
	{
		AddObj(InSortObj, Layer3DCount - 1, LayerHeads3D, LayerTails3D, LayersBitmap3D);
	}
	else
	{
		uint32 LayerIndex = mm::Math::ClampExc(mm::Math::Trunc(mm::Math::LerpStable(Layer3DCount - 1, 0, mm::Math::Pow(Depth, DepthExponent))), 0, Layer3DCount);

		AddObj(InSortObj, LayerIndex, LayerHeads3D, LayerTails3D, LayersBitmap3D);
	}
}

void layer::SortManager::AddObj(layer::SortObj* InSortObj, uint32 InLayerIndex, layer::SortObj** InLayerHeads, layer::SortObj** InLayerTails, mm::Bitmap32& InLayerBitmap)
{
	if (InLayerBitmap.Test(InLayerIndex))
	{
		InLayerTails[InLayerIndex]->SetNext(InSortObj);
	}
	else
	{
		InLayerBitmap.Set(InLayerIndex);
		InLayerHeads[InLayerIndex] = InSortObj;
	}

	InSortObj->UpdateRenderGroups(RenderGroup);
	RenderGroups.Set(InSortObj->GetRenderGroups());

	InSortObj->SetNext(nullptr);
	InLayerTails[InLayerIndex] = InSortObj;
}

void layer::SortManager::SetRenderGroup(layer::RenderGroup InGroup)
{
	RenderGroup = InGroup;
}

layer::RenderGroup layer::SortManager::GetRenderGroup() const
{
	return RenderGroup;
}

const layer::RenderGroups& layer::SortManager::GetRenderGroups() const
{
	return RenderGroups;
}
