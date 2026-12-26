#include "GfComPackAnim.h"

#include "GfComModel.h"
#include "GfObj.h"

#include "mm/InlineString.h"

GfComPackAnim::GfComPackAnim()
{
}

GfComPackAnim::~GfComPackAnim()
{
}

void GfComPackAnim::ChangeLayer(uint8 InPrevLayerIndex, uint8 InNewLayerIndex)
{
	MotControl.ChangeLayer(InPrevLayerIndex, InNewLayerIndex);
}

void GfComPackAnim::Cleanup()
{
	MotControl.Cleanup(GetLayerIndex());

	for (uint32 i = 0; i < AnimArchives.GetSize(); ++i)
	{
		mm::SafeDelete(GfMem_Program, AnimArchives[i]);
	}

	AnimArchives.Clear();
}

void GfComPackAnim::Setup(const GfComPackAnimParams& InParams)
{
	Cleanup();

	for (uint32 i = 0; i < InParams.AnimDatas.GetSize(); ++i)
	{
		if (InParams.AnimDatas[i])
		{
			AnimArchives.Add(mm::New<arc::ArcData>(MM_TAG_ALLOC(GfMem_Program), InParams.AnimDatas[i]));
		}
	}

	bLocalSpace = InParams.bLocalSpace;

	Play(InParams.StartAnimName);
}

void GfComPackAnim::Play(const char* InAnimName)
{
	if (not InAnimName)
	{
		return;
	}

	if (GfComModel* ModelComponent = GetObj()->GetModelComponent())
	{
		MotControl.Setup(ModelComponent);
	}

	MotControl.Stop(GetLayerIndex());

	mm::Str64 StartFileName = mm::Str64::Format("%s.anm", InAnimName);

	for (uint32 i = 0; i < AnimArchives.GetSize(); ++i)
	{
		if (const void* BinData = AnimArchives[i]->GetFileAddress(StartFileName))
		{
			MotControl.Play(GetLayerIndex(), BinData, bLocalSpace);

			break;
		}
	}
}

void GfComPackAnim::Play(const void* InAnimData)
{
	if (not InAnimData)
	{
		return;
	}

	if (GfComModel* ModelComponent = GetObj()->GetModelComponent())
	{
		MotControl.Setup(ModelComponent);
	}

	MotControl.Stop(GetLayerIndex());
	MotControl.Play(GetLayerIndex(), InAnimData, bLocalSpace);
}

void GfComPackAnim::Stop()
{
	MotControl.Stop(GetLayerIndex());
}

void GfComPackAnim::SetSpeed(float InSpeed)
{
	MotControl.SetSpeed(InSpeed);
}

bool GfComPackAnim::IsPlayEnd() const
{
	return MotControl.IsPlayEnd();
}
