#include "GfSmallComMaximumHeal.h"

#include "GfDataObjAcc.h"
#include "GfMessage.h"
#include "GfObj.h"
#include "GfObjUtil.h"
#include "GfReqSmallComManager.h"

GfSmallComHandle GfSmallComMaximumHeal::Create(GfObjHandle InObjHandle)
{
	return GfReqSmallComManager::AddRequestParallel(mm::New<GfSmallComMaximumHeal>(MM_TAG_ALLOC(GfMem_Program), InObjHandle));
}

GfSmallComMaximumHeal::GfSmallComMaximumHeal(GfObjHandle InObjHandle)
	: GfSmallCom(GfSmallComType_MaximumHeal)
{
	ObjHandle = InObjHandle;
}

bool GfSmallComMaximumHeal::Update(const fw::UpdateInfo& InUpdateInfo)
{
	if (GfObj* Obj = GfObjUtil::GetObj(ObjHandle))
	{
		GfDataObjAcc DataAcc(ObjHandle);
		GfMsgObjMaxHp MaxHpMsg;

		MaxHpMsg.HpMax = DataAcc.GetHpMax();

		Obj->ReceiveMessage(MaxHpMsg);

		GfMsgObjHealHp HealHpMsg;

		HealHpMsg.Type = GfHealType_Auto;
		HealHpMsg.HpHeal = 1;

		Obj->ReceiveMessage(HealHpMsg);
	}

	return true;
}
