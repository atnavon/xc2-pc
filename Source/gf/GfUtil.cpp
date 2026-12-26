#include "GfUtil.h"

#include "GfComAsm.h"
#include "GfInfo.h"
#include "GfManager.h"
#include "GfObj.h"

#include "fw/ParamList.h"

bool GfUtil::ExecEndSchedule(GfObj* InObj)
{
	if (GfComAsm* AsmComponent = InObj->GetAsmComponent())
	{
		if (const char* AsmState = AsmComponent->GetState())
		{
			if (mm::String::Contains(AsmState, "S_schedule_"))
			{
				mm::Str32 Command = AsmState;

				Command[0] = 'C';
				Command[Command.GetLength() - 1] = '2';

				return AsmComponent->ExecCommand(Command);
			}
		}
	}

	return false;
}

bool GfUtil::GetScreenPosition(mm::Vec2& OutScreenPosition, const mm::Vec3& InWorldPosition, bool bInClosestEdge)
{
	mm::Vec2 ScreenSize = GfInfo::GetCameraSize();
	mm::Vec2 ScreenCenter = ScreenSize * 0.5f;
	mm::Vec4 ClipPosition = mm::Mat44::Transform(GfInfo::GetViewProjMatrix(), mm::Vec4(InWorldPosition, 1.0f));

	if (bInClosestEdge)
	{
		float CosAngle = mm::Vec3::Dot(InWorldPosition - GfInfo::GetCameraPosition(), -mm::Mat44::GetForward(mm::Mat44::Invert(GfInfo::GetViewMatrix())));
		bool bBehindCamera = CosAngle <= 0.0f;

		if (mm::Math::Abs(ClipPosition.W) < MM_SMALL_FLOAT)
		{
			ClipPosition.W = MM_SMALL_FLOAT;
		}

		OutScreenPosition.X = ((ClipPosition.X / ClipPosition.W) + 1.0f) * 0.5f * ScreenSize.X;
		OutScreenPosition.Y = (1.0f - (ClipPosition.Y / ClipPosition.W)) * 0.5f * ScreenSize.Y;

		if (not bBehindCamera and ClipPosition.W > MM_SMALL_FLOAT and mm::Vec2::IsWithin(OutScreenPosition, mm::Vec2::Zero, ScreenSize))
		{
			return true;
		}

		mm::Vec2 ScreenDir;

		if (bBehindCamera)
		{
			ScreenDir = mm::Vec2::Normalize(ScreenCenter - OutScreenPosition);
		}
		else
		{
			ScreenDir = mm::Vec2::Normalize(OutScreenPosition - ScreenCenter);
		}

		mm::Vec2 ScreenDist;

		ScreenDist.X = (ScreenDir.X > 0.0f) ? ScreenSize.X : 0.0f;
		ScreenDist.Y = (ScreenDir.Y > 0.0f) ? ScreenSize.Y : 0.0f;

		ScreenDist -= ScreenCenter;
		ScreenDist /= ScreenDir;

		OutScreenPosition = ScreenCenter + ScreenDir * mm::Math::Min(ScreenDist.X, ScreenDist.Y);
	}
	else
	{
		if (ClipPosition.W < MM_SMALL_FLOAT)
		{
			return false;
		}

		OutScreenPosition.X = ((ClipPosition.X / ClipPosition.W) + 1.0f) * 0.5f * ScreenSize.X;
		OutScreenPosition.Y = (1.0f - (ClipPosition.Y / ClipPosition.W)) * 0.5f * ScreenSize.Y;
	}

	return true;
}

const GfFormationParams* GfUtil::GetFormationParams(uint32 InIndex)
{
	return GfManager::GetParamList(GfParamList_Formation)->GetParam<GfFormationParams>(InIndex);
}

const GfRandomTalkWarpParams* GfUtil::GetRandomTalkWarpParams()
{
	return GfManager::GetParamList(GfParamList_Formation)->GetParam<GfRandomTalkWarpParams>(GfParamFormation_RandomTalkWarp);
}
