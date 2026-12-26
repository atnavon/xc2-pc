#include "CharaPartUpdater.h"

#include "fw/ModelObj.h"

#include "gf/GfComModel.h"
#include "gf/GfEventModel.h"
#include "gf/GfObj.h"
#include "gf/GfObjAcc.h"
#include "gf/GfObjUtil.h"

#include "ml/SceneAccEtcParams.h"

event::CharaPartUpdater::CharaPartUpdater()
{
}

event::CharaPartUpdater::~CharaPartUpdater()
{
}

void event::CharaPartUpdater::Update()
{
	GfObj* GameObj = GfObjUtil::GetObj(GameObjHandle);

	if (not GameObj)
	{
		return;
	}

	for (const event::CharaPartRequest& Request : Requests)
	{
		switch (Request.Type)
		{
			case event::CharaPartRequestType_PartAlpha:
			{
				GfObjAcc ObjAcc(GameObjHandle);

				if (ObjAcc.GetPartCount() < 1)
				{
					break;
				}

				uint32 PartIndex = ObjAcc.GetPartIndex(Request.Name);

				if (PartIndex != NO_INDEX)
				{
					ObjAcc.SetPartAlpha(PartIndex, Request.Param);
				}

				break;
			}
			case event::CharaPartRequestType_WeaponPartAlpha:
			{
				if (not mm::OneOf(GameModel->GetType(), GfEventModelType_Driver, GfEventModelType_Blade))
				{
					break;
				}

				for (uint8 i = 0; i < GF_HAND_COUNT; ++i)
				{
					if (GfObjHandle WeaponObjHandle = GameModel->GetWeaponObjHandle(i))
					{
						GfObjAcc ObjAcc(WeaponObjHandle);

						if (ObjAcc.GetPartCount() < 1)
						{
							continue;
						}

						uint32 PartIndex = ObjAcc.GetPartIndex(Request.Name);

						if (PartIndex != NO_INDEX)
						{
							ObjAcc.SetPartAlpha(PartIndex, Request.Param);
						}
					}
				}

				break;
			}
			case event::CharaPartRequestType_EtcParam:
			{
				if (ml::SceneObjModel* SceneObj = GameObj->GetModelComponent()->GetModelObj()->GetSceneObj())
				{
					ml::SceneAccEtcParams EtcParamsAcc(SceneObj);
					int32 ParamIndex = EtcParamsAcc.GetIndex(Request.Name);

					if (ParamIndex != NO_INDEX)
					{
						EtcParamsAcc.SetValueOverride(ParamIndex, Request.Param);
					}
				}

				break;
			}
		}
	}

	for (auto Iter = Requests.Iter(); Iter; ++Iter)
	{
		const event::CharaPartRequest& Request = *Iter;

		if (Request.Type == event::CharaPartRequestType_EtcParam and Request.Param != 0.0f)
		{
			continue;
		}

		Iter.RemoveCurrent();
	}
}

void event::CharaPartUpdater::Setup(GfObjHandle InGameObjHandle, GfEventModel* InGameModel)
{
	GameObjHandle = InGameObjHandle;
	GameModel = InGameModel;
}

void event::CharaPartUpdater::Cleanup()
{
	GameObjHandle = GfObjHandle();
	GameModel = nullptr;
	Requests.Clear();
}

void event::CharaPartUpdater::SetDispPart(const char* InName, bool bInEnable)
{
	if (Requests.IsFull())
	{
		Requests.RemoveAt(0);
	}

	EraseRequest(event::CharaPartRequestType_PartAlpha, InName);

	event::CharaPartRequest& Request = Requests.Add();

	Request.Name = InName;
	Request.Type = event::CharaPartRequestType_PartAlpha;
	Request.Param = bInEnable ? 1.0f : 0.0f;

	Update();
}

void event::CharaPartUpdater::SetDispWeaponPart(const char* InName, bool bInEnable)
{
	if (Requests.IsFull())
	{
		Requests.RemoveAt(0);
	}

	EraseRequest(event::CharaPartRequestType_WeaponPartAlpha, InName);

	event::CharaPartRequest& Request = Requests.Add();

	Request.Name = InName;
	Request.Type = event::CharaPartRequestType_WeaponPartAlpha;
	Request.Param = bInEnable ? 1.0f : 0.0f;

	Update();
}

void event::CharaPartUpdater::SetEtcParam(const char* InName, float InParam)
{
	if (Requests.IsFull())
	{
		Requests.RemoveAt(0);
	}

	EraseRequest(event::CharaPartRequestType_EtcParam, InName);

	event::CharaPartRequest& Request = Requests.Add();

	Request.Name = InName;
	Request.Type = event::CharaPartRequestType_EtcParam;
	Request.Param = InParam;

	Update();
}

void event::CharaPartUpdater::EraseRequest(event::CharaPartRequestType InType, const char* InName)
{
	for (uint32 i = 0; i < Requests.GetSize(); ++i)
	{
		if (Requests[i].Type == InType and mm::String::Equals(Requests[i].Name, InName))
		{
			Requests.RemoveAt(i);

			break;
		}
	}
}
