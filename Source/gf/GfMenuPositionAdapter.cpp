#include "GfMenuPositionAdapter.h"

#include "GfMenuCommon.h"
#include "GfObjAcc.h"
#include "GfUtil.h"

#include "fw/Transform.h"

#include "ui/Util.h"

GfMenuPositionAdapter* GfMenuPositionAdapter::Create(ui::ObjHandle InObjHandle, GfObjHandle InGameObjHandle, const GfMenuOffset* InOffset)
{
	GfMenuAdapterPluginParams PluginParams;

	PluginParams.Type = GfMenuAdapterPluginType_Position;

	ui::ObjPlugin* Plugin = GfMenuAdapter::CreatePlugin(InObjHandle, PluginParams);

	if (not Plugin)
	{
		return nullptr;
	}

	GfMenuPositionAdapter* Adapter = mm::New<GfMenuPositionAdapter>(MM_TAG_ALLOC(GfMem_Program), Plugin);

	Adapter->ChangeReference(InGameObjHandle, InOffset);

	return Adapter;
}

GfMenuPositionAdapter* GfMenuPositionAdapter::CreateOffset(ui::ObjHandle InObjHandle, GfObjHandle InGameObjHandle, const GfMenuOffset* InOffset, const mm::Vec2i16& InOffsetLimit)
{
	GfMenuAdapterPluginParams PluginParams;

	PluginParams.Type = GfMenuAdapterPluginType_Offset;

	ui::ObjPlugin* Plugin = GfMenuAdapter::CreatePlugin(InObjHandle, PluginParams);

	if (not Plugin)
	{
		return nullptr;
	}

	GfMenuPositionAdapter* Adapter = mm::New<GfMenuPositionAdapter>(MM_TAG_ALLOC(GfMem_Program), Plugin);

	Adapter->ChangeReference(InGameObjHandle, InOffset);

	Adapter->bOffsetMode = true;
	Adapter->SetOffsetLimit(InOffsetLimit);

	return Adapter;
}

GfMenuPositionAdapter* GfMenuPositionAdapter::CreateFixed(ui::ObjHandle InObjHandle, const mm::Vec3& InPosition, bool bInWorldMode)
{
	GfMenuAdapterPluginParams PluginParams;

	PluginParams.Type = bInWorldMode ? GfMenuAdapterPluginType_WorldPosition : GfMenuAdapterPluginType_Position;

	ui::ObjPlugin* Plugin = GfMenuAdapter::CreatePlugin(InObjHandle, PluginParams);

	if (not Plugin)
	{
		return nullptr;
	}

	GfMenuPositionAdapter* Adapter = mm::New<GfMenuPositionAdapter>(MM_TAG_ALLOC(GfMem_Program), Plugin);

	Adapter->Position = InPosition;
	Adapter->bFixedPosition = true;
	Adapter->bWorldPositionMode = bInWorldMode;

	return Adapter;
}

GfMenuPositionAdapter::GfMenuPositionAdapter(ui::ObjPlugin* InPlugin)
	: GfMenuAdapter(InPlugin, false, true)
{
}

GfMenuPositionAdapter::~GfMenuPositionAdapter()
{
}

void GfMenuPositionAdapter::Update(const fw::UpdateInfo& InUpdateInfo)
{
	GfObjAcc ObjAcc(ObjHandle);
	bool bDisp = false;

	if (ObjAcc and ObjAcc.IsDispAny() and ObjAcc.IsValidTransform())
	{
		mm::Vec3 RotatedOffset = mm::Quat::Rotate(ObjAcc.GetWorldTransform().Rotation, Offset);
		fw::Transform Transform;

		if (BoneName.IsEmpty() or not ObjAcc.GetBoneTransformByName(Transform, BoneName))
		{
			Transform = ObjAcc.GetWorldTransform();
		}

		Position = Transform.Position + (RotatedOffset * ObjAcc.GetModelScale());

		bDisp = true;
	}
	else
	{
		bDisp = bFixedPosition;
	}

	mm::Vec2 ScreenPosition;
	bool bInScreen = GfUtil::GetScreenPosition(ScreenPosition, Position, bCameraBehindDisp);

	if (bInScreen)
	{
		ScreenPosition /= ui::Util::GetRenderScale();
		ScreenPosition.X += ScreenOffset.X;
		ScreenPosition.Y += ScreenOffset.Y;

		if (bOffsetMode)
		{
			if (bFractional)
			{
				SetOffsetTargetPositionFrac(ScreenPosition);
			}
			else
			{
				SetOffsetTargetPosition(mm::Vec2i16(ScreenPosition));
			}
		}
		else
		{
			if (bFractional)
			{
				SetPositionFrac(ScreenPosition);
			}
			else
			{
				SetPosition(mm::Vec2i16(ScreenPosition));
			}
		}
	}

	if (bWorldPositionMode)
	{
		SetWorldPosition(Position);
	}

	SetDisp(bInScreen and (bDisp or (not bOffsetMode and IsPositionScreenAdjust())));
}

void GfMenuPositionAdapter::ChangeReference(GfObjHandle InGameObjHandle, const GfMenuOffset* InOffset)
{
	ObjHandle = InGameObjHandle;
	BoneName.Clear();

	if (InOffset)
	{
		Offset = InOffset->Offset;
		Position = Offset;

		if (InOffset->BoneName)
		{
			BoneName = InOffset->BoneName;
		}
	}
	else
	{
		Offset = mm::Vec3::Zero;
	}
}

void GfMenuPositionAdapter::SetScreenOffset(mm::Vec2i16 InOffset)
{
	ScreenOffset = InOffset;
}

void GfMenuPositionAdapter::SetFractional(bool bInEnable)
{
	bFractional = bInEnable;
}

void GfMenuPositionAdapter::SetCameraBehindDisp(bool bInEnable)
{
	bCameraBehindDisp = bInEnable;
}
