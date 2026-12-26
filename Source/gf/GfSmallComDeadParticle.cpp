#include "GfSmallComDeadParticle.h"

#include "GfComAsm.h"
#include "GfDataObjAcc.h"
#include "GfMountManager.h"
#include "GfObj.h"
#include "GfObjAcc.h"
#include "GfObjUtil.h"
#include "GfReqSmallComManager.h"

GfSmallComHandle GfSmallComDeadParticle::Create(GfObjHandle InObjHandle, GfAttribute InAttribute, float InDuration)
{
	return GfReqSmallComManager::AddRequestParallel(mm::New<GfSmallComDeadParticle>(MM_TAG_ALLOC(GfMem_Program), InObjHandle, InAttribute, InDuration));
}

GfSmallComDeadParticle::GfSmallComDeadParticle(GfObjHandle InObjHandle, GfAttribute InAttribute, float InDuration)
	: GfSmallCom(GfSmallComType_DeadParticle)
{
	ObjHandle = InObjHandle;
	Attribute = InAttribute;
	Duration = InDuration;
	Remaining = InDuration;
}

bool GfSmallComDeadParticle::Update(const fw::UpdateInfo& InUpdateInfo)
{
	GfObjAcc ObjAcc(ObjHandle);
	GfObj* Obj = ObjAcc.GetObj();

	if (not Obj)
	{
		return true;
	}

	GfObjHandle WeaponObjHandle = GfMountManager::GetObjHandle(ObjHandle, GfObjMountSlot_Weapon, GfObjMountType_Blade);

	if (State == 0)
	{
		if (GfComAsm* AsmComponent = Obj->GetAsmComponent())
		{
			if (not AsmComponent->IsEnd() and not AsmComponent->IsLoop())
			{
				return false;
			}
		}

		GfObjUtil::SetDeadParticle(ObjHandle, true, Attribute, ObjAcc.GetAlpha());
		GfObjUtil::SetDeadParticle(WeaponObjHandle, true, Attribute, 1.0f);

		State = 1;
	}
	else if (State == 1)
	{
		if (Remaining > 0.0f)
		{
			Remaining = mm::Math::Max(Remaining - InUpdateInfo.ElapsedGameTime, 0.0f);

			GfObjUtil::SetDeadParticle(ObjHandle, Remaining > 0.0f, Attribute, Remaining / Duration);
			GfObjUtil::SetDeadParticle(WeaponObjHandle, Remaining > 0.0f, Attribute, Remaining / Duration);
		}

		GfDataObjAcc DataAcc(ObjHandle);

		if (DataAcc.GetHp() != 0)
		{
			GfObjUtil::SetDeadParticle(ObjHandle, false, Attribute, ObjAcc.GetAlpha());
			GfObjUtil::SetDeadParticle(WeaponObjHandle, false, Attribute, ObjAcc.GetAlpha());

			return true;
		}
	}

	return false;
}
