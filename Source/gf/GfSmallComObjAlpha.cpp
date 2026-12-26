#include "GfSmallComObjAlpha.h"

#include "GfAppendHandles.h"
#include "GfMountManager.h"
#include "GfObjAcc.h"
#include "GfObjCommon.h"
#include "GfPauseManager.h"
#include "GfReqSmallComManager.h"

#include "mm/Path.h"

GfSmallComHandle GfSmallComObjAlpha::Create(GfObjHandle InObjHandle, float InDuration, float InAlpha)
{
	return GfReqSmallComManager::AddRequestParallel(mm::New<GfSmallComObjAlpha>(MM_TAG_ALLOC(GfMem_Program), InObjHandle, InDuration, InAlpha));
}

GfSmallComHandle GfSmallComObjAlpha::CreateEventPause(GfObjHandle InObjHandle, float InDuration, float InAlpha)
{
	GfSmallComObjAlpha* Command = mm::New<GfSmallComObjAlpha>(MM_TAG_ALLOC(GfMem_Program), InObjHandle, InDuration, InAlpha);

	Command->bEvent = true;

	return GfReqSmallComManager::AddRequestParallel(Command);
}

void GfSmallComObjAlpha::CreateWeapon(GfObjHandle InObjHandle, float InDuration, float InAlpha)
{
	if (not InObjHandle)
	{
		return;
	}

	GfAppendHandles* AppendHandles = GfMountManager::GetAppendHandles(InObjHandle, GfObjMountSlot_Weapon);

	if (not AppendHandles)
	{
		return;
	}

	for (uint32 i = 0; i < GF_APPEND_MAX; ++i)
	{
		if (GfObjHandle WeaponObjHandle = AppendHandles->GetObjHandle(i))
		{
			Create(WeaponObjHandle, InDuration, InAlpha);
		}
	}
}

GfSmallComObjAlpha::GfSmallComObjAlpha(GfObjHandle InObjHandle, float InDuration, float InAlpha)
	: GfSmallCom(GfSmallComType_ObjAlpha)
{
	ObjHandle = InObjHandle;
	Duration = InDuration;
	EndAlpha = InAlpha;
}

bool GfSmallComObjAlpha::Update(const fw::UpdateInfo& InUpdateInfo)
{
	if (bEvent and GfPauseManager::IsPause(GfPauseFlag_EventEffect))
	{
		return false;
	}

	GfObjAcc ObjAcc(ObjHandle);

	if (ObjAcc)
	{
		if (StartAlpha < 0.0f)
		{
			StartAlpha = ObjAcc.GetAlphaNormal();
		}

		if (Duration > MM_SMALL_FLOAT and mm::Math::Abs(EndAlpha - StartAlpha) >= MM_SMALL_FLOAT)
		{
			Elapsed = mm::Math::Min(Elapsed + InUpdateInfo.ElapsedGameTime, Duration);

			ObjAcc.SetAlphaNormal(mm::Math::LerpStable(StartAlpha, EndAlpha, Elapsed / Duration));

			if (Elapsed < Duration)
			{
				return false;
			}
		}
		else
		{
			ObjAcc.SetAlphaNormal(EndAlpha);
		}
	}

	return true;
}
