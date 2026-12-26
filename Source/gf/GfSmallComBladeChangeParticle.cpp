#include "GfSmallComBladeChangeParticle.h"

#include "GfComAsm.h"
#include "GfDataObjAcc.h"
#include "GfGameUtil.h"
#include "GfObj.h"
#include "GfObjAcc.h"
#include "GfObjUtil.h"
#include "GfReqSmallComManager.h"

static uint32 GetParticleMeshId(GfObjHandle InObjHandle, GfAttribute InAttribute)
{
	if (GfGameUtil::IsKagutsuchiEffect(InObjHandle))
	{
		return GfParticleMeshId_Kagutsuchi;
	}
	else if (InAttribute != GfAttribute_None)
	{
		return GfParticleMeshId_Attribute_Start + (InAttribute - GfAttribute_Fire);
	}

	return 0;
}

GfSmallComHandle GfSmallComBladeChangeParticle::Create(GfObjHandle InObjHandle, float InDuration)
{
	return GfReqSmallComManager::AddRequestParallel(mm::New<GfSmallComBladeChangeParticle>(MM_TAG_ALLOC(GfMem_Program), InObjHandle, InDuration));
}

GfSmallComHandle GfSmallComBladeChangeParticle::CreatePortal(GfObjHandle InObjHandle, float InDuration)
{
	if (not InObjHandle or InDuration < MM_SMALL_FLOAT)
	{
		return GfSmallComHandle();
	}

	GfSmallComBladeChangeParticle* Command = mm::New<GfSmallComBladeChangeParticle>(MM_TAG_ALLOC(GfMem_Program), InObjHandle, InDuration);

	Command->ParticleMeshId = GfParticleMeshId_Portal;

	return GfReqSmallComManager::AddRequestParallel(Command);
}

GfSmallComHandle GfSmallComBladeChangeParticle::CreatePortalEvent(GfObjHandle InObjHandle, float InDuration)
{
	if (not InObjHandle or InDuration < MM_SMALL_FLOAT)
	{
		return GfSmallComHandle();
	}

	GfSmallComBladeChangeParticle* Command = mm::New<GfSmallComBladeChangeParticle>(MM_TAG_ALLOC(GfMem_Program), InObjHandle, InDuration);

	Command->ParticleMeshId = GfParticleMeshId_Portal;
	Command->bHold = true;

	return GfReqSmallComManager::AddRequestParallel(Command);
}

GfSmallComBladeChangeParticle::GfSmallComBladeChangeParticle(GfObjHandle InObjHandle, float InDuration)
	: GfSmallCom(GfSmallComType_BladeChangeParticle)
{
	ObjHandle = InObjHandle;
	Duration = InDuration;
	Remaining = InDuration;
	ParticleMeshId = GetParticleMeshId(InObjHandle, GfDataObjAcc(InObjHandle).GetAttribute());
}

bool GfSmallComBladeChangeParticle::Update(const fw::UpdateInfo& InUpdateInfo)
{
	GfObjAcc ObjAcc(ObjHandle);
	GfObj* Obj = ObjAcc.GetObj();

	if (not Obj)
	{
		return true;
	}

	if (State == 0)
	{
		GfObjUtil::SetDeadParticle(ObjHandle, true, ParticleMeshId, ObjAcc.GetAlpha());

		State = 1;

		return false;
	}
	else if (State == 1)
	{
		if (Remaining > 0.0f)
		{
			if (not bHold)
			{
				Remaining = mm::Math::Max(Remaining - InUpdateInfo.ElapsedGameTime, 0.0f);
			}

			GfObjUtil::SetDeadParticle(ObjHandle, Remaining > 0.0f, ParticleMeshId, Remaining / Duration);

			return Remaining <= 0.0f;
		}
	}

	return false;
}
