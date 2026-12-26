#include "OutsiderManager.h"

#include "AlphaManager.h"
#include "AlphaObj.h"
#include "Camera.h"
#include "Chara.h"
#include "ObjectCamera.h"
#include "ObjectManager.h"

#include "gf/GfComTransform.h"
#include "gf/GfInfo.h"
#include "gf/GfObj.h"
#include "gf/GfObjAcc.h"
#include "gf/GfObjSetup.h"

#include "gmk/Common.h"
#include "gmk/Manager.h"

event::OutsiderManager::OutsiderManager()
{
}

event::OutsiderManager::~OutsiderManager()
{
}

void event::OutsiderManager::IManager_OnMessage(event::MessageType InType)
{
	switch (InType)
	{
		case event::MessageType_InitLast:
		case event::MessageType_EndScene:
		case event::MessageType_ClearFirst:
		{
			Clear();

			break;
		}
		case event::MessageType_Update:
		{
			Update();

			break;
		}
	}
}

void event::OutsiderManager::Clear()
{
	if (Flags.Test(event::OutsiderManagerFlag_Active))
	{
		UpdateFade(false);
	}

	FieldType = event::OutsiderFieldType_Chara;
	FieldPosition = mm::Vec3::Zero;
	FieldRadius = 0.0f;
	Position = mm::Vec3::Zero;
	Radius = 0.0f;
	TargetFlags.Clear();
	Flags.Clear();
}

void event::OutsiderManager::Update()
{
	UpdateCharacters();

	if (Flags.Test(event::OutsiderManagerFlag_Active))
	{
		UpdateField();

		if (Radius > 0.0f)
		{
			UpdateFade(true);
		}
	}
}

void event::OutsiderManager::UpdateCharacters()
{
	if (Characters.IsEmpty())
	{
		return;
	}

	CharaPosition = Characters[0]->GetPosition();
	CharaRadius = 0.0f;

	for (uint32 i = 1; i < Characters.GetSize(); ++i)
	{
		event::Chara* Character = Characters[i];
		mm::Vec3 CharaPos = Character->GetPosition();
		mm::Vec3 CharaVec = CharaPos - CharaPosition;
		float DistSqr = mm::Vec3::LengthSqr(CharaVec);

		if (DistSqr >= mm::Math::Sqr(CharaRadius) and not mm::Vec3::IsNearlyZero(CharaVec))
		{
			mm::Vec3 CharaDir = mm::Vec3::Normalize(CharaVec);

			CharaPosition = (CharaPos + (CharaPosition - (CharaDir * CharaRadius))) * 0.5f;
			CharaRadius = mm::Vec3::Distance(CharaPosition, CharaPos);
		}
	}
}

void event::OutsiderManager::UpdateField()
{
	switch (FieldType)
	{
		case event::OutsiderFieldType_None:
		{
			Position = mm::Vec3::Zero;
			Radius = 0.0f;

			break;
		}
		case event::OutsiderFieldType_Chara:
		{
			Position = CharaPosition;

			if (CharaRadius > 0.0f)
			{
				Radius = CharaRadius + 2.5f;
			}
			else
			{
				Radius = 0.0f;
			}

			break;
		}
		case event::OutsiderFieldType_CharaPos:
		{
			Position = CharaPosition;
			Radius = FieldRadius;

			break;
		}
		case event::OutsiderFieldType_Fixed:
		{
			Position = FieldPosition;
			Radius = FieldRadius;

			break;
		}
		case event::OutsiderFieldType_CameraPos:
		{
			if (event::ObjectManager::Get().GetCameraCount())
			{
				event::Camera* Camera = event::ObjectManager::Get().GetCamera(0)->GetCamera();

				if (Camera->GetMotionCamera()->IsPlay())
				{
					Position = Camera->GetMotionCamera()->GetPosition();
				}
				else
				{
					Position = Camera->GetHandsCamera()->GetPosition();
				}

				Radius = FieldRadius;
			}

			break;
		}
	}
}

void event::OutsiderManager::UpdateFade(bool bInFadeOut)
{
	if (FieldType == event::OutsiderFieldType_None)
	{
		return;
	}

	if (TargetFlags.Test(event::OutsiderTargetFlag_Npc))
	{
		UpdateFade(bInFadeOut, gmk::Type_Npc);
	}

	if (TargetFlags.Test(event::OutsiderTargetFlag_RoutedNpc))
	{
		UpdateFade(bInFadeOut, gmk::Type_RoutedNpc);
	}

	if (TargetFlags.Test(event::OutsiderTargetFlag_Enemy))
	{
		UpdateFade(bInFadeOut, gmk::Type_Enemy);
	}

	if (TargetFlags.Test(event::OutsiderTargetFlag_RoutedEnemy))
	{
		UpdateFade(bInFadeOut, gmk::Type_RoutedEnemy);
	}

	if (TargetFlags.Test(event::OutsiderTargetFlag_RoutedMapObj))
	{
		UpdateFade(bInFadeOut, gmk::Type_RoutedMapObj);
	}

	if (TargetFlags.Test(event::OutsiderTargetFlag_Mob))
	{
		UpdateFade(bInFadeOut, gmk::Type_Mob);
	}

	if (TargetFlags.Test(event::OutsiderTargetFlag_RoutedMob))
	{
		UpdateFade(bInFadeOut, gmk::Type_RoutedMob);
	}
}

void event::OutsiderManager::UpdateFade(bool bInFadeOut, gmk::Type InGmkType)
{
	gmk::Manager::Get().TraverseGameObjHandle(InGmkType, [this, bInFadeOut](GfObjHandle InObjHandle)
	{
		GfObjAcc ObjAcc(InObjHandle);

		if (ObjAcc.IsValidTransform())
		{
			if (GfObjSetup* ObjSetup = ObjAcc.GetObjSetup())
			{
				if (not GfObjUseIsEvent(ObjSetup->Use))
				{
					if (bInFadeOut)
					{
						float Alpha = ObjAcc.GetAlphaEvent();
						float DeltaAlpha = 0.1f * ml::TimeToFrame(GfInfo::GetFrameTime());

						if (IsInside(ObjAcc.GetObj()->GetTransformComponent()->GetPosition()))
						{
							Alpha = mm::Math::Max(Alpha - DeltaAlpha, 0.0f);
						}
						else
						{
							Alpha = mm::Math::Min(Alpha + DeltaAlpha, 1.0f);
						}

						event::AlphaManager::Get().SetAlpha(InObjHandle, event::AlphaType_Outsider, Alpha, 1.0f);
					}
					else
					{
						event::AlphaManager::Get().SetAlpha(InObjHandle, event::AlphaType_Outsider, 1.0f, 1.0f);
					}
				}
			}
		}
	});
}

void event::OutsiderManager::SetActive(bool bInActive)
{
	if (bInActive)
	{
		Flags.Set(event::OutsiderManagerFlag_Active);
	}
	else
	{
		Clear();
	}
}

void event::OutsiderManager::SetTarget(event::OutsiderTargetFlag InFlag)
{
	TargetFlags.Set(InFlag);
}

void event::OutsiderManager::SetField(event::OutsiderFieldType InType, const mm::Vec3& InPosition, float InRadius)
{
	FieldType = InType;
	FieldPosition = InPosition;
	FieldRadius = InRadius;
}

void event::OutsiderManager::AddCharacter(event::Chara* InCharacter)
{
	Characters.Add(InCharacter);
}

void event::OutsiderManager::RemoveCharacter(event::Chara* InCharacter)
{
	Characters.Remove(InCharacter);
}

bool event::OutsiderManager::IsInside(const mm::Vec3& InPosition) const
{
	if (FieldType == event::OutsiderFieldType_None)
	{
		return false;
	}

	if (Radius <= 0.0f)
	{
		return false;
	}

	return mm::Vec3::DistanceSqr(Position, InPosition) < mm::Math::Sqr(Radius);
}
