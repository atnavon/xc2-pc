#include "ObjImage.h"

#include "ObjLayout.h"
#include "ResourcePack.h"
#include "StreamManager.h"
#include "Util.h"

#include "layer/AccActObj.h"
#include "layer/AccDefObj.h"
#include "layer/AccLayoutObj.h"
#include "layer/AccManager.h"
#include "layer/AccObj.h"
#include "layer/ObjDef.h"

#include "ml/SceneAccSystem.h"

ui::ObjImage* ui::ObjImage::Create(ui::ObjLayout* InLayoutObj, const void* InBinData, uint32 InStreamListHandle, bool bInMask, const ui::Name& InName)
{
	layer::Obj* LayerObj;

	if (InLayoutObj)
	{
		layer::AccLayoutObj LayoutAcc(InLayoutObj->GetLayerObj());

		if (bInMask)
		{
			LayerObj = LayoutAcc.CreateMaskObj(InBinData);
		}
		else
		{
			LayerObj = LayoutAcc.CreateObj(InBinData);
		}
	}
	else
	{
		layer::AccManager ManagerAcc;

		if (bInMask)
		{
			LayerObj = ManagerAcc.CreateMaskObj(InBinData);
		}
		else
		{
			LayerObj = ManagerAcc.CreateObj(InBinData);
		}
	}

	if (not LayerObj)
	{
		return nullptr;
	}

	layer::AccObj ObjAcc(LayerObj);

	ObjAcc.SetDebugName(InName.Text);

	layer::AccDefObj DefAcc(LayerObj);

	DefAcc.SetIconIndex(0);

	ui::ObjImage* ImageObj = mm::New<ui::ObjImage>(MM_TAG_ALLOC(ui::Mem_Proc), LayerObj, InName);

	if (bInMask)
	{
		ImageObj->SetMask(true);
	}

	ImageObj->StreamListHandle = InStreamListHandle;
	ImageObj->BinData = InBinData;

	return ImageObj;
}

ui::ObjImage* ui::ObjImage::Create(ui::ObjLayout* InLayoutObj, const ui::CaptureInfo* InCaptureInfo, const ui::Name& InName)
{
	layer::Obj* LayerObj;

	if (InLayoutObj)
	{
		layer::AccLayoutObj LayoutAcc(InLayoutObj->GetLayerObj());

		LayerObj = LayoutAcc.CreateTexObj(InCaptureInfo->ColorTarget);
	}
	else
	{
		layer::AccManager ManagerAcc;

		LayerObj = ManagerAcc.CreateTexObj(InCaptureInfo->ColorTarget);
	}

	if (not LayerObj)
	{
		return nullptr;
	}

	layer::AccObj ObjAcc(LayerObj);

	ObjAcc.SetDebugName(InName.Text);

	ui::ObjImage* ImageObj = mm::New<ui::ObjImage>(MM_TAG_ALLOC(ui::Mem_Proc), LayerObj, InName);

	ImageObj->CaptureInfo = InCaptureInfo;

	return ImageObj;
}

ui::ObjImage::ObjImage(layer::Obj* InLayerObj, const ui::Name& InName)
	: ui::Obj(InLayerObj, InName, ui::ObjType_Image)
{
}

ui::ObjImage::~ObjImage()
{
}

ui::ObjHandle ui::ObjImage::CreateDuplicate(ui::ObjHandle InLayoutHandle) const
{
	ui::ObjLayout* LayoutObj = ui::Util::GetLayoutObj(InLayoutHandle);

	if (not LayoutObj)
	{
		return ui::ObjHandle();
	}

	ui::ObjImage* DuplicateObj;

	if (CaptureInfo)
	{
		DuplicateObj = ui::ObjImage::Create(LayoutObj, CaptureInfo, ui::Name(Name, NameHash));
	}
	else
	{
		DuplicateObj = ui::ObjImage::Create(LayoutObj, BinData, StreamListHandle, IsMask(), ui::Name(Name, NameHash));
	}

	if (not DuplicateObj)
	{
		return ui::ObjHandle();
	}

	DuplicateObj->SetImageIndex(GetImageIndex());

	ui::ObjHandle DuplicateHandle = LayoutObj->AddChild(DuplicateObj, InLayoutHandle);

	DuplicateObj->Release();

	return DuplicateHandle;
}

void ui::ObjImage::StartAnimation(const char* InName, bool bInTimeControlMode)
{
	if (CaptureInfo)
	{
		return;
	}

	if (not LayerObj)
	{
		return;
	}

	if (IsMask())
	{
		return;
	}

	layer::AccActObj ActAcc(LayerObj);

	if (not ActAcc.IsActionData())
	{
		return;
	}

	ActAcc.StartAction(InName);

	bAnimationTimeControl = bInTimeControlMode;
}

void ui::ObjImage::StartAnimationIndex(uint32 InIndex, bool bInTimeControlMode)
{
	if (CaptureInfo)
	{
		return;
	}

	if (not LayerObj)
	{
		return;
	}

	if (IsMask())
	{
		return;
	}

	layer::AccActObj ActAcc(LayerObj);

	if (not ActAcc.IsActionData())
	{
		return;
	}

	if (InIndex >= ActAcc.GetActionCount())
	{
		return;
	}

	ActAcc.StartAction(InIndex);

	bAnimationTimeControl = bInTimeControlMode;
}

void ui::ObjImage::StartAnimationID(uint32 InID, bool bInTimeControlMode)
{
	if (CaptureInfo)
	{
		return;
	}

	if (not LayerObj)
	{
		return;
	}

	if (IsMask())
	{
		return;
	}

	layer::AccActObj ActAcc(LayerObj);

	if (not ActAcc.IsActionData())
	{
		return;
	}

	ActAcc.StartActionID(InID);

	bAnimationTimeControl = bInTimeControlMode;
}

void ui::ObjImage::StopAnimation()
{
	if (CaptureInfo)
	{
		return;
	}

	if (not LayerObj)
	{
		return;
	}

	if (IsMask())
	{
		return;
	}

	layer::AccActObj ActAcc(LayerObj);

	if (not ActAcc.IsActionData())
	{
		return;
	}

	if (not ActAcc.IsRunning())
	{
		return;
	}

	ActAcc.StopAction();
}

void ui::ObjImage::SetAnimationTime(float InTime)
{
	if (CaptureInfo)
	{
		return;
	}

	if (not LayerObj)
	{
		return;
	}

	layer::AccActObj ActAcc(LayerObj);

	ActAcc.SetActionTime(InTime);
}

void ui::ObjImage::SetImageData(const void* InBinData)
{
	if (not LayerObj)
	{
		return;
	}

	if (not InBinData)
	{
		return;
	}

	layer::AccDefObj DefObjAcc(LayerObj);

	DefObjAcc.SetTextureData(InBinData);
}

void ui::ObjImage::SetImageIndex(uint32 InIndex)
{
	if (CaptureInfo)
	{
		return;
	}

	if (not LayerObj)
	{
		return;
	}

	uint32 ImageCount;

	if (StreamListHandle)
	{
		ImageCount = ui::StreamManager::Get().GetListImageCount(StreamListHandle);
	}
	else
	{
		layer::AccDefObj DefObjAcc(LayerObj);

		ImageCount = DefObjAcc.GetIconCount();
	}

	if (InIndex >= ImageCount)
	{
		return;
	}

	if (StreamListHandle)
	{
		ui::StreamManager::Get().Start(StreamListHandle, Handle, InIndex);

		StreamImageIndex = InIndex;
	}
	else
	{
		layer::AccDefObj DefObjAcc(LayerObj);

		DefObjAcc.SetIconIndex(InIndex);
	}
}

void ui::ObjImage::SetMaskObj(ui::ObjImage* InImageObj)
{
	if (not InImageObj)
	{
		return;
	}

	if (not LayerObj)
	{
		return;
	}

	if (not InImageObj->IsMask())
	{
		return;
	}

	layer::Obj* MaskLayerObj = InImageObj->LayerObj;

	if (not MaskLayerObj)
	{
		return;
	}

	layer::AccObj ObjAcc(LayerObj);

	ObjAcc.SetMask(MaskLayerObj);
}

void ui::ObjImage::SetFlipHor(bool bInEnable)
{
	if (not LayerObj)
	{
		return;
	}

	layer::AccObj ObjAcc(LayerObj);

	ObjAcc.SetFlipHor(bInEnable);
}

void ui::ObjImage::SetFlipVert(bool bInValue)
{
	if (not LayerObj)
	{
		return;
	}

	layer::AccObj ObjAcc(LayerObj);

	ObjAcc.SetFlipVert(bInValue);
}

void ui::ObjImage::SetGaugeMode(ui::ImageGaugeMode InMode)
{
	if (CaptureInfo)
	{
		return;
	}

	if (not LayerObj)
	{
		return;
	}

	layer::AccDefObj ObjAcc(LayerObj);
	layer::GaugeMode Mode;

	switch (InMode)
	{
		case ui::ImageGaugeMode_Right:
			Mode = layer::GaugeMode_Right;
			break;
		case ui::ImageGaugeMode_Left:
			Mode = layer::GaugeMode_Left;
			break;
		case ui::ImageGaugeMode_Down:
			Mode = layer::GaugeMode_Down;
			break;
		case ui::ImageGaugeMode_Up:
			Mode = layer::GaugeMode_Up;
			break;
		default:
			return;
	}

	ObjAcc.SetGaugeMode(Mode);
}

void ui::ObjImage::SetGaugeValue(float InValue)
{
	if (CaptureInfo)
	{
		return;
	}

	if (not LayerObj)
	{
		return;
	}

	layer::AccDefObj ObjAcc(LayerObj);

	if (ObjAcc.GetGaugeMode() != layer::GaugeMode_None)
	{
		ObjAcc.SetGaugeValue(InValue);
	}
}

void ui::ObjImage::ApplyCapture()
{
	if (not CaptureInfo)
	{
		return;
	}

	ml::DrCaptureParams CaptureParams;

	CaptureParams.ColorTarget = CaptureInfo->ColorTarget;
	CaptureParams.Width = CaptureInfo->Width;
	CaptureParams.Height = CaptureInfo->Height;
	CaptureParams.bFinal = false;

	ml::SceneAccSystem SystemAcc;

	SystemAcc.StartCapture(CaptureParams);
}

uint32 ui::ObjImage::GetImageIndex() const
{
	if (CaptureInfo)
	{
		return 0;
	}

	if (not LayerObj)
	{
		return 0;
	}

	if (StreamListHandle)
	{
		return StreamImageIndex;
	}
	else
	{
		layer::AccDefObj DefObjAcc(LayerObj);

		return DefObjAcc.GetIconIndex();
	}
}

uint32 ui::ObjImage::GetImageCount() const
{
	if (CaptureInfo)
	{
		return 1;
	}

	if (not LayerObj)
	{
		return 1;
	}

	if (StreamListHandle)
	{
		return ui::StreamManager::Get().GetListImageCount(StreamListHandle);
	}
	else
	{
		layer::AccDefObj DefObjAcc(LayerObj);

		return mm::Math::Max(DefObjAcc.GetIconCount(), 1);
	}
}

bool ui::ObjImage::HasAnimation() const
{
	if (CaptureInfo)
	{
		return false;
	}

	if (not LayerObj)
	{
		return false;
	}

	if (IsMask())
	{
		return false;
	}

	layer::AccActObj ActAcc(LayerObj);

	return ActAcc.IsActionData();
}

float ui::ObjImage::GetAnimationTime() const
{
	if (CaptureInfo)
	{
		return 0.0f;
	}

	if (not LayerObj)
	{
		return 0.0f;
	}

	layer::AccActObj ActAcc(LayerObj);

	return ActAcc.GetRunningActionTime();
}

float ui::ObjImage::GetAnimationDuration() const
{
	if (CaptureInfo)
	{
		return 0.0f;
	}

	if (not LayerObj)
	{
		return 0.0f;
	}

	layer::AccActObj ActAcc(LayerObj);

	return ActAcc.GetActionDuration(ActAcc.GetRunningActionIndex());
}

bool ui::ObjImage::IsPlayingAnimation() const
{
	if (CaptureInfo)
	{
		return false;
	}

	if (not LayerObj)
	{
		return false;
	}

	if (IsMask())
	{
		return false;
	}

	layer::AccActObj ActAcc(LayerObj);

	if (not ActAcc.IsActionData())
	{
		return false;
	}

	return ActAcc.IsRunning();
}

bool ui::ObjImage::IsAnimationTimeControlMode() const
{
	return bAnimationTimeControl;
}

bool ui::ObjImage::IsGauge() const
{
	if (CaptureInfo)
	{
		return false;
	}

	if (not LayerObj)
	{
		return false;
	}

	if (IsMask())
	{
		return false;
	}

	layer::AccDefObj ObjAcc(LayerObj);

	return ObjAcc.GetGaugeMode() != layer::GaugeMode_None;
}
