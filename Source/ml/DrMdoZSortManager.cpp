#include "DrMdoZSortManager.h"

#include "DrCalcManager.h"
#include "DrCalcViewManager.h"
#include "DrManager.h"
#include "DrMdoZSortObj.h"

#include "mm/PackedBufferBuilder.h"

ml::DrMdoZSortManager::DrMdoZSortManager(ml::DrManager* InDrawManager)
{
	DrawManager = InDrawManager;

	mm::PackedBufferBuilder BufferBuilder;

	BufferBuilder.Reserve<ml::DrMdoZSortObj*>(ml::DrMdoZSortLayer_COUNT);
	BufferBuilder.Reserve<ml::DrMdoZSortObj*>(ml::DrMdoZSortLayer_COUNT);
	mm::Bitmap32::Reserve(BufferBuilder, ml::DrMdoZSortLayer_COUNT);

	WorkBuffer = BufferBuilder.Allocate(MM_TAG_ALLOC(InDrawManager->GetSysMem()));

	LayerHeads = BufferBuilder.AddManyUninitialized<ml::DrMdoZSortObj*>(ml::DrMdoZSortLayer_COUNT);
	LayerTails = BufferBuilder.AddManyUninitialized<ml::DrMdoZSortObj*>(ml::DrMdoZSortLayer_COUNT);
	LayersBitmap.Initialize(BufferBuilder, ml::DrMdoZSortLayer_COUNT);
}

ml::DrMdoZSortManager::~DrMdoZSortManager()
{
	mm::Free(DrawManager->GetSysMem(), WorkBuffer);
}

void ml::DrMdoZSortManager::BeginUpdateView()
{
	LayersBitmap.Clear();
	CameraPos = DrawManager->GetCalcManager().GetViewManager().GetCameraPos();
	RenderListHead = nullptr;
	RenderListTail = nullptr;
	SeamEnvSortObj = nullptr;
}

void ml::DrMdoZSortManager::EndUpdateView()
{
	for (uint32 i = 0; i < ml::DrMdoZSortLayer_COUNT; ++i)
	{
		if (LayersBitmap.Test(i))
		{
			if (RenderListHead)
			{
				RenderListTail->SetNext(LayerHeads[i]);
				LayerHeads[i]->SetPrev(RenderListTail);
			}
			else
			{
				RenderListHead = LayerHeads[i];
			}

			RenderListTail = LayerTails[i];
		}
	}
}

void ml::DrMdoZSortManager::SetupRender()
{
	if (SeamEnvSortObj)
	{
		SeamEnvSortObj->SetupRender();
	}

	for (ml::DrMdoZSortObj* IterObject = RenderListHead; IterObject; IterObject = IterObject->GetNext())
	{
		IterObject->SetupRender();
	}
}

void ml::DrMdoZSortManager::RenderDepthPrepass()
{
	if (SeamEnvSortObj)
	{
		SeamEnvSortObj->RenderDepthPrepass();
	}

	for (ml::DrMdoZSortObj* IterObject = RenderListHead; IterObject; IterObject = IterObject->GetNext())
	{
		IterObject->RenderDepthPrepass();
	}
}

void ml::DrMdoZSortManager::RenderThicknessFirst()
{
	if (SeamEnvSortObj)
	{
		SeamEnvSortObj->RenderThicknessFirst();
	}

	for (ml::DrMdoZSortObj* IterObject = RenderListHead; IterObject; IterObject = IterObject->GetNext())
	{
		IterObject->RenderThicknessFirst();
	}
}

void ml::DrMdoZSortManager::RenderThicknessSecond()
{
	if (SeamEnvSortObj)
	{
		SeamEnvSortObj->RenderThicknessSecond();
	}

	for (ml::DrMdoZSortObj* IterObject = RenderListHead; IterObject; IterObject = IterObject->GetNext())
	{
		IterObject->RenderThicknessSecond();
	}
}

void ml::DrMdoZSortManager::RenderOpacity()
{
	for (ml::DrMdoZSortObj* IterObject = RenderListHead; IterObject; IterObject = IterObject->GetNext())
	{
		IterObject->RenderOpacity();
	}

	if (SeamEnvSortObj)
	{
		SeamEnvSortObj->RenderOpacity();
	}
}

void ml::DrMdoZSortManager::RenderGBufferLast()
{
	for (ml::DrMdoZSortObj* IterObject = RenderListHead; IterObject; IterObject = IterObject->GetNext())
	{
		IterObject->RenderGBufferLast();
	}

	if (SeamEnvSortObj)
	{
		SeamEnvSortObj->RenderGBufferLast();
	}
}

void ml::DrMdoZSortManager::RenderRefraction()
{
	if (SeamEnvSortObj)
	{
		SeamEnvSortObj->RenderRefraction();
	}

	for (ml::DrMdoZSortObj* IterObject = RenderListTail; IterObject; IterObject = IterObject->GetPrev())
	{
		IterObject->RenderRefraction();
	}
}

void ml::DrMdoZSortManager::RenderAlpha()
{
	if (SeamEnvSortObj)
	{
		SeamEnvSortObj->RenderAlpha();
	}

	for (ml::DrMdoZSortObj* IterObject = RenderListTail; IterObject; IterObject = IterObject->GetPrev())
	{
		IterObject->RenderAlpha();
	}
}

void ml::DrMdoZSortManager::RenderSpAlpha()
{
	if (SeamEnvSortObj)
	{
		SeamEnvSortObj->RenderSpAlpha();
	}

	for (ml::DrMdoZSortObj* IterObject = RenderListTail; IterObject; IterObject = IterObject->GetPrev())
	{
		IterObject->RenderSpAlpha();
	}
}

void ml::DrMdoZSortManager::AddObj(ml::DrMdoZSortObj* InSortObj, uint32 InLayer)
{
	if (LayersBitmap.Test(InLayer))
	{
		ml::DrMdoZSortObj* TailObj = LayerTails[InLayer];

		InSortObj->SetPrev(TailObj);

		TailObj->SetNext(InSortObj);
	}
	else
	{
		LayersBitmap.Set(InLayer);

		InSortObj->SetPrev(nullptr);
		LayerHeads[InLayer] = InSortObj;
	}

	InSortObj->SetNext(nullptr);

	LayerTails[InLayer] = InSortObj;
}

void ml::DrMdoZSortManager::AddObjWorldFront(ml::DrMdoZSortObj* InSortObj)
{
	AddObj(InSortObj, ml::DrMdoZSortLayer_WorldFront);
}

void ml::DrMdoZSortManager::AddObjWorldBack(ml::DrMdoZSortObj* InSortObj)
{
	AddObj(InSortObj, ml::DrMdoZSortLayer_WorldBack);
}

void ml::DrMdoZSortManager::AddObjWorld(ml::DrMdoZSortObj* InSortObj, const mm::Vec3& InPosition)
{
	float Distance = mm::Vec3::Length(InPosition - CameraPos);
	float Depth = Distance / DepthRange;

	uint32 LayerMin = ml::DrMdoZSortLayer_WorldFront;
	uint32 LayerMax = ml::DrMdoZSortLayer_WorldBack;

	if (Depth >= 1.0f)
	{
		AddObj(InSortObj, LayerMax);
	}
	else if (Depth <= 0.001f)
	{
		AddObj(InSortObj, LayerMin);
	}
	else
	{
		uint32 LayerIndex = mm::Math::Clamp(LayerMin + mm::Math::Trunc(mm::Math::Pow(Depth, DepthExponent) * (LayerMax - LayerMin + 1)), LayerMin, LayerMax);

		AddObj(InSortObj, LayerIndex);
	}
}

void ml::DrMdoZSortManager::AddObjEarlyAlpha(ml::DrMdoZSortObj* InSortObj, const mm::Vec3& InPosition)
{
	float Distance = mm::Vec3::Length(InPosition - CameraPos);
	float Depth = Distance / DepthRange;

	uint32 LayerMin = ml::DrMdoZSortLayer_EarlyAlphaFront;
	uint32 LayerMax = ml::DrMdoZSortLayer_EarlyAlphaBack;

	if (Depth >= 1.0f)
	{
		AddObj(InSortObj, LayerMax);
	}
	else if (Depth <= 0.001f)
	{
		AddObj(InSortObj, LayerMin);
	}
	else
	{
		uint32 LayerIndex = mm::Math::Clamp(LayerMin + mm::Math::Trunc(mm::Math::Pow(Depth, DepthExponent) * (LayerMax - LayerMin + 1)), LayerMin, LayerMax);

		AddObj(InSortObj, LayerIndex);
	}
}

void ml::DrMdoZSortManager::AddObjLateAlpha(ml::DrMdoZSortObj* InSortObj, const mm::Vec3& InPosition)
{
	float Distance = mm::Vec3::Length(InPosition - CameraPos);
	float Depth = Distance / DepthRange;

	uint32 LayerMin = ml::DrMdoZSortLayer_LateAlphaFront;
	uint32 LayerMax = ml::DrMdoZSortLayer_LateAlphaBack;

	if (Depth >= 1.0f)
	{
		AddObj(InSortObj, LayerMax);
	}
	else if (Depth <= 0.001f)
	{
		AddObj(InSortObj, LayerMin);
	}
	else
	{
		uint32 LayerIndex = mm::Math::Clamp(LayerMin + mm::Math::Trunc(mm::Math::Pow(Depth, DepthExponent) * (LayerMax - LayerMin + 1)), LayerMin, LayerMax);

		AddObj(InSortObj, LayerIndex);
	}
}

void ml::DrMdoZSortManager::AddObjCloudBack(ml::DrMdoZSortObj* InSortObj)
{
	AddObj(InSortObj, ml::DrMdoZSortLayer_CloudBack);
}

void ml::DrMdoZSortManager::AddObjSeamEnv(ml::DrMdoZSortObj* InSortObj)
{
	if (SeamEnvSortObj)
	{
		AddObj(InSortObj, ml::DrMdoZSortLayer_CloudBack);
	}
	else
	{
		SeamEnvSortObj = InSortObj;
	}
}
