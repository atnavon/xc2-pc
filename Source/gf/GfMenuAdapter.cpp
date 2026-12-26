#include "GfMenuAdapter.h"

#include "GfMenuAdapterManager.h"
#include "GfMenuRewriteNumber.h"
#include "GfTime.h"

#include "ui/ObjAcc.h"
#include "ui/ObjPlugin.h"
#include "ui/ObjPluginColor.h"
#include "ui/ObjPluginNumber.h"
#include "ui/ObjPluginOffset.h"
#include "ui/ObjPluginPattern.h"
#include "ui/ObjPluginPosition.h"
#include "ui/ObjPluginText.h"
#include "ui/ObjPluginTime.h"
#include "ui/ObjPluginWorldPosition.h"

ui::ObjPlugin* GfMenuAdapter::CreatePlugin(ui::ObjHandle InObjHandle, const GfMenuAdapterPluginParams& InParams)
{
	switch (InParams.Type)
	{
		case GfMenuAdapterPluginType_Number:
		{
			ui::ObjPluginNumber* Plugin = ui::ObjPluginNumber::Create(InObjHandle);

			if (Plugin)
			{
				Plugin->SetMin(InParams.Number.Min);
				Plugin->SetMax(InParams.Number.Max);
			}

			return Plugin;
		}
		case GfMenuAdapterPluginType_Image:
		{
			ui::ObjAcc ObjAcc(InObjHandle);

			if (not ObjAcc.IsImage())
			{
				return nullptr;
			}

			ui::ObjPluginNumber* Plugin = ui::ObjPluginNumber::Create(InObjHandle);

			if (Plugin)
			{
				uint32 Min = ObjAcc.IsStreamImage() ? 1 : 0;
				uint32 Max = ObjAcc.GetImageCount() - 1;

				Plugin->SetMin(Min);
				Plugin->SetMax(Max);
			}

			return Plugin;
		}
		case GfMenuAdapterPluginType_Text:
		{
			return ui::ObjPluginText::Create(InObjHandle);
		}
		case GfMenuAdapterPluginType_Disp:
		{
			return ui::ObjPluginDisp::Create(InObjHandle);
		}
		case GfMenuAdapterPluginType_Position:
		{
			return ui::ObjPluginPosition::Create(InObjHandle, 0, 0);
		}
		case GfMenuAdapterPluginType_WorldPosition:
		{
			return ui::ObjPluginWorldPosition::Create(InObjHandle);
		}
		case GfMenuAdapterPluginType_Offset:
		{
			return ui::ObjPluginOffset::Create(InObjHandle);
		}
		case GfMenuAdapterPluginType_Time:
		{
			return ui::ObjPluginTime::Create(InObjHandle, InParams.Time.Mode);
		}
		case GfMenuAdapterPluginType_Color:
		{
			return ui::ObjPluginColor::Create(InObjHandle);
		}
		case GfMenuAdapterPluginType_Pattern:
		{
			return ui::ObjPluginPattern::Create(InObjHandle);
		}
		default:
		{
			MM_UNREACHABLE();
		}
	}

	return nullptr;
}

GfMenuAdapter::GfMenuAdapter(ui::ObjPlugin* InPlugin, bool bInAlwaysActive, bool bInAutoUpdate)
{
	Plugin = InPlugin;
	Flags.Set(GfMenuAdapterFlag_Dirty);

	if (bInAutoUpdate)
	{
		Flags.Set(GfMenuAdapterFlag_AutoUpdate);
	}

	GfMenuAdapterManager::Get().AddAdapter(this, bInAlwaysActive);
}

GfMenuAdapter::~GfMenuAdapter()
{
}

void GfMenuAdapter::Update(const fw::UpdateInfo& InUpdateInfo)
{
	Flags.Clear(GfMenuAdapterFlag_Dirty);
}

GfMenuAdapterCompare GfMenuAdapter::Compare(GfMenuAdapter* InAdapter)
{
	if (ui::ObjPluginNumber* NumberPlugin1 = mm::RTTI::Cast<ui::ObjPluginNumber>(Plugin.Get()))
	{
		if (ui::ObjPluginNumber* NumberPlugin2 = mm::RTTI::Cast<ui::ObjPluginNumber>(InAdapter->Plugin.Get()))
		{
			int32 Number1 = NumberPlugin1->GetNumber();
			int32 Number2 = NumberPlugin2->GetNumber();

			if (Number1 < Number2)
			{
				return GfMenuAdapterCompare_Less;
			}
			else if (Number1 > Number2)
			{
				return GfMenuAdapterCompare_Greater;
			}
			else
			{
				return GfMenuAdapterCompare_Equal;
			}
		}
	}

	if (ui::ObjPluginText* TextPlugin1 = mm::RTTI::Cast<ui::ObjPluginText>(Plugin.Get()))
	{
		if (ui::ObjPluginText* TextPlugin2 = mm::RTTI::Cast<ui::ObjPluginText>(InAdapter->Plugin.Get()))
		{
			const char* Text1 = TextPlugin1->GetText().GetStr();
			const char* Text2 = TextPlugin2->GetText().GetStr();
			int32 Cmp = mm::String::Compare(Text1, Text2);

			if (Cmp < 0)
			{
				return GfMenuAdapterCompare_Less;
			}
			else if (Cmp > 0)
			{
				return GfMenuAdapterCompare_Greater;
			}
			else
			{
				return GfMenuAdapterCompare_Equal;
			}
		}
	}

	return GfMenuAdapterCompare_Equal;
}

bool GfMenuAdapter::IsTerminate() const
{
	if (not Plugin)
	{
		return true;
	}

	return Plugin->GetRefCount() == 1;
}

bool GfMenuAdapter::IsUpdate() const
{
	return Flags.TestAny(GfMenuAdapterFlag_Dirty, GfMenuAdapterFlag_AutoUpdate);
}

void GfMenuAdapter::SetUpdate()
{
	Flags.Set(GfMenuAdapterFlag_Dirty);

	if (Plugin)
	{
		Plugin->SetNoInterpolate();
	}
}

void GfMenuAdapter::SetDisp(bool bInEnable)
{
	if (ui::ObjPluginDisp* DispPlugin = mm::RTTI::Cast<ui::ObjPluginDisp>(Plugin.Get()))
	{
		DispPlugin->SetDisp(bInEnable);

		if (LinkDispObjHandle)
		{
			ui::ObjAcc LinkDispObjAcc(LinkDispObjHandle);

			LinkDispObjAcc.SetDisp(bInEnable);
		}
	}
}

void GfMenuAdapter::SetDispFadeMode(float InDuration)
{
	if (ui::ObjPluginDisp* DispPlugin = mm::RTTI::Cast<ui::ObjPluginDisp>(Plugin.Get()))
	{
		DispPlugin->SetFadeMode(InDuration);
	}
}

void GfMenuAdapter::SetDispSuspendMode(bool bInEnable)
{
	if (ui::ObjPluginDisp* DispPlugin = mm::RTTI::Cast<ui::ObjPluginDisp>(Plugin.Get()))
	{
		DispPlugin->SetSuspendMode(bInEnable);
	}
}

void GfMenuAdapter::SetDispReverseMode(bool bInEnable)
{
	if (ui::ObjPluginDisp* DispPlugin = mm::RTTI::Cast<ui::ObjPluginDisp>(Plugin.Get()))
	{
		DispPlugin->SetReverseMode(bInEnable);
	}
}

void GfMenuAdapter::SetDispAlphaMode(bool bInEnable)
{
	if (ui::ObjPluginDisp* DispPlugin = mm::RTTI::Cast<ui::ObjPluginDisp>(Plugin.Get()))
	{
		DispPlugin->SetAlphaMode(bInEnable);
	}
}

void GfMenuAdapter::SetNumberMax(int32 InMax)
{
	if (ui::ObjPluginNumber* NumberPlugin = mm::RTTI::Cast<ui::ObjPluginNumber>(Plugin.Get()))
	{
		NumberPlugin->SetMax(InMax);
	}
}

void GfMenuAdapter::SetNumberMin(int32 InMin)
{
	if (ui::ObjPluginNumber* NumberPlugin = mm::RTTI::Cast<ui::ObjPluginNumber>(Plugin.Get()))
	{
		NumberPlugin->SetMin(InMin);
	}
}

void GfMenuAdapter::SetNumber(int32 InValue)
{
	if (ui::ObjPluginNumber* NumberPlugin = mm::RTTI::Cast<ui::ObjPluginNumber>(Plugin.Get()))
	{
		if (RewriteNumber and RewriteNumber->IsEnable())
		{
			InValue = RewriteNumber->GetValue();
		}

		NumberPlugin->SetNumber(InValue);
	}
}

void GfMenuAdapter::SetNumberInterpolateMode(float InDuration)
{
	if (ui::ObjPluginNumber* NumberPlugin = mm::RTTI::Cast<ui::ObjPluginNumber>(Plugin.Get()))
	{
		NumberPlugin->SetInterpolateMode(InDuration);
	}
}

void GfMenuAdapter::SetNumberReverseMode(bool bInReverse)
{
	if (ui::ObjPluginNumber* NumberPlugin = mm::RTTI::Cast<ui::ObjPluginNumber>(Plugin.Get()))
	{
		NumberPlugin->SetNumberReverseMode(bInReverse);
	}
}

void GfMenuAdapter::SetNumberRewrite(GfMenuRewriteNumber* InRewriteNumber)
{
	RewriteNumber = InRewriteNumber;
}

void GfMenuAdapter::SetText(const ui::Str& InText)
{
	if (ui::ObjPluginText* TextPlugin = mm::RTTI::Cast<ui::ObjPluginText>(Plugin.Get()))
	{
		TextPlugin->SetText(InText);
	}
}

void GfMenuAdapter::SetTextFacePattern(const char* InName)
{
	if (ui::ObjPluginPattern* PatternPlugin = mm::RTTI::Cast<ui::ObjPluginPattern>(Plugin.Get()))
	{
		PatternPlugin->SetFacePattern(InName);
	}
}

void GfMenuAdapter::SetTime(const mm::DateTime& InTime)
{
	if (ui::ObjPluginTime* TimePlugin = mm::RTTI::Cast<ui::ObjPluginTime>(Plugin.Get()))
	{
		TimePlugin->SetYear(InTime.Year);
		TimePlugin->SetMonth(InTime.Month);
		TimePlugin->SetDay(InTime.Day);
		TimePlugin->SetHour(InTime.Hour);
		TimePlugin->SetMinute(InTime.Minute);
		TimePlugin->SetSecond(InTime.Second);
		TimePlugin->SetMillisecond(InTime.Millisecond);
	}
}

void GfMenuAdapter::SetElapsedTime(const GfElapsedTime& InTime)
{
	if (ui::ObjPluginTime* TimePlugin = mm::RTTI::Cast<ui::ObjPluginTime>(Plugin.Get()))
	{
		TimePlugin->SetElapsedHour(InTime.Hour);
		TimePlugin->SetMinute(InTime.Minute);
		TimePlugin->SetSecond(InTime.Second);
	}
}

void GfMenuAdapter::SetLinkDispObjHandle(ui::ObjHandle InHandle)
{
	LinkDispObjHandle = InHandle;
}

void GfMenuAdapter::SetPosition(const mm::Vec2i16& InPosition)
{
	if (ui::ObjPluginPosition* PositionPlugin = mm::RTTI::Cast<ui::ObjPluginPosition>(Plugin.Get()))
	{
		PositionPlugin->SetPosition(InPosition);
	}
}

void GfMenuAdapter::SetPositionFrac(const mm::Vec2& InPosition)
{
	if (ui::ObjPluginPosition* PositionPlugin = mm::RTTI::Cast<ui::ObjPluginPosition>(Plugin.Get()))
	{
		PositionPlugin->SetPositionFrac(InPosition);
	}
}

void GfMenuAdapter::SetPositionOffsetMode(ui::ObjPositionOffsetMode InMode)
{
	if (ui::ObjPluginPosition* PositionPlugin = mm::RTTI::Cast<ui::ObjPluginPosition>(Plugin.Get()))
	{
		PositionPlugin->SetOffsetMode(InMode);
	}
}

void GfMenuAdapter::SetPositionScreenAdjust(bool bInEnable)
{
	if (ui::ObjPluginPosition* PositionPlugin = mm::RTTI::Cast<ui::ObjPluginPosition>(Plugin.Get()))
	{
		PositionPlugin->SetScreenAdjust(bInEnable);
	}
}

void GfMenuAdapter::SetPositionScreenAdjustSize(const mm::Vec2i16& InSize)
{
	if (ui::ObjPluginPosition* PositionPlugin = mm::RTTI::Cast<ui::ObjPluginPosition>(Plugin.Get()))
	{
		PositionPlugin->SetScreenAdjustSize(InSize);
	}
}

void GfMenuAdapter::SetPositionScreenAdjustSizeOffset(const mm::Vec2i16& InOffset)
{
	if (ui::ObjPluginPosition* PositionPlugin = mm::RTTI::Cast<ui::ObjPluginPosition>(Plugin.Get()))
	{
		PositionPlugin->SetScreenAdjustSizeOffset(InOffset);
	}
}

void GfMenuAdapter::SetPositionRenderWorld(bool bInEnable)
{
	if (ui::ObjPluginPosition* PositionPlugin = mm::RTTI::Cast<ui::ObjPluginPosition>(Plugin.Get()))
	{
		PositionPlugin->SetRenderWorld(bInEnable);
	}
}

bool GfMenuAdapter::IsPositionScreenAdjust() const
{
	if (ui::ObjPluginPosition* PositionPlugin = mm::RTTI::Cast<ui::ObjPluginPosition>(Plugin.Get()))
	{
		return PositionPlugin->IsScreenAdjust();
	}

	return false;
}

void GfMenuAdapter::SetWorldPosition(const mm::Vec3& InPosition)
{
	if (ui::ObjPluginWorldPosition* WorldPositionPlugin = mm::RTTI::Cast<ui::ObjPluginWorldPosition>(Plugin.Get()))
	{
		WorldPositionPlugin->SetWorldPosition(InPosition);
	}
}

void GfMenuAdapter::SetOffsetTargetPosition(const mm::Vec2i16& InPosition)
{
	if (ui::ObjPluginOffset* OffsetPlugin = mm::RTTI::Cast<ui::ObjPluginOffset>(Plugin.Get()))
	{
		OffsetPlugin->SetTargetPosition(InPosition);
	}
}

void GfMenuAdapter::SetOffsetTargetPositionFrac(const mm::Vec2& InPosition)
{
	if (ui::ObjPluginOffset* OffsetPlugin = mm::RTTI::Cast<ui::ObjPluginOffset>(Plugin.Get()))
	{
		OffsetPlugin->SetTargetPositionFrac(InPosition);
	}
}

void GfMenuAdapter::SetOffsetLimit(const mm::Vec2i16& InLimit)
{
	if (ui::ObjPluginOffset* OffsetPlugin = mm::RTTI::Cast<ui::ObjPluginOffset>(Plugin.Get()))
	{
		OffsetPlugin->SetLimit(InLimit);
	}
}

void GfMenuAdapter::SetColor(const char* InName)
{
	if (ui::ObjPluginColor* ColorPlugin = mm::RTTI::Cast<ui::ObjPluginColor>(Plugin.Get()))
	{
		if (InName)
		{
			ColorPlugin->SetColor(InName);
		}
	}
}

void GfMenuAdapter::SetColorMul(const char* InName)
{
	if (ui::ObjPluginColor* ColorPlugin = mm::RTTI::Cast<ui::ObjPluginColor>(Plugin.Get()))
	{
		if (InName)
		{
			ColorPlugin->SetColorMul(InName);
		}
		else
		{
			ColorPlugin->SetColorMul(mm::Col3::White);
		}
	}
}

void GfMenuAdapter::SetColorAdd(const char* InName)
{
	if (ui::ObjPluginColor* ColorPlugin = mm::RTTI::Cast<ui::ObjPluginColor>(Plugin.Get()))
	{
		if (InName)
		{
			ColorPlugin->SetColorAdd(InName);
		}
		else
		{
			ColorPlugin->SetColorAdd(mm::Col3::Black);
		}
	}
}

void GfMenuAdapter::SetColorMode(ui::ObjColorMode InMode)
{
	if (ui::ObjPluginColor* ColorPlugin = mm::RTTI::Cast<ui::ObjPluginColor>(Plugin.Get()))
	{
		ColorPlugin->SetColorMode(InMode);
	}
}

int32 GfMenuAdapter::GetNumber() const
{
	if (ui::ObjPluginNumber* NumberPlugin = mm::RTTI::Cast<ui::ObjPluginNumber>(Plugin.Get()))
	{
		return NumberPlugin->GetNumber();
	}

	return 0;
}

int32 GfMenuAdapter::GetNumberMin() const
{
	if (ui::ObjPluginNumber* NumberPlugin = mm::RTTI::Cast<ui::ObjPluginNumber>(Plugin.Get()))
	{
		return NumberPlugin->GetMin();
	}

	return 0;
}

int32 GfMenuAdapter::GetNumberMax() const
{
	if (ui::ObjPluginNumber* NumberPlugin = mm::RTTI::Cast<ui::ObjPluginNumber>(Plugin.Get()))
	{
		return NumberPlugin->GetMax();
	}

	return 0;
}
