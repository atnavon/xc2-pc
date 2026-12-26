#pragma once

#include "event.h"

#include "IManager.h"

#include "mm/InlineVector.h"
#include "mm/Singleton.h"

MM_NAMESPACE(event)

enum OutsiderManagerFlag : uint8
{
	OutsiderManagerFlag_Active,
	OutsiderManagerFlag_COUNT,
};

MM_ENUM_BITMAP(OutsiderManagerFlag, OutsiderManagerFlags);

enum OutsiderTargetFlag : uint8
{
	OutsiderTargetFlag_Npc,
	OutsiderTargetFlag_RoutedNpc,
	OutsiderTargetFlag_Enemy,
	OutsiderTargetFlag_RoutedEnemy,
	OutsiderTargetFlag_RoutedMapObj,
	OutsiderTargetFlag_Mob,
	OutsiderTargetFlag_RoutedMob,
	OutsiderTargetFlag_COUNT,
};

MM_ENUM_BITMAP(OutsiderTargetFlag, OutsiderTargetFlags);

enum OutsiderFieldType : uint32
{
	OutsiderFieldType_None,
	OutsiderFieldType_Chara,
	OutsiderFieldType_CharaPos,
	OutsiderFieldType_Fixed,
	OutsiderFieldType_CameraPos,
};

class OutsiderManager : public event::IManager, public mm::Singleton<event::OutsiderManager>
{
public:
	OutsiderManager();
	virtual ~OutsiderManager() override;
	virtual void IManager_OnMessage(event::MessageType InType) override;
	void Clear();
	void Update();
	void UpdateCharacters();
	void UpdateField();
	void UpdateFade(bool bInFadeOut);
	void UpdateFade(bool bInFadeOut, gmk::Type InGmkType);
	void SetActive(bool bInActive);
	void SetTarget(event::OutsiderTargetFlag InFlag);
	void SetField(event::OutsiderFieldType InType, const mm::Vec3& InPosition, float InRadius);
	void AddCharacter(event::Chara* InCharacter);
	void RemoveCharacter(event::Chara* InCharacter);
	bool IsInside(const mm::Vec3& InPosition) const;

private:
	event::OutsiderManagerFlags Flags;
	event::OutsiderTargetFlags TargetFlags;
	event::OutsiderFieldType FieldType = event::OutsiderFieldType_None;
	mm::Vec3 Position = mm::Vec3::Zero;
	mm::Vec3 FieldPosition = mm::Vec3::Zero;
	mm::Vec3 CharaPosition = mm::Vec3::Zero;
	float Radius = 0.0f;
	float FieldRadius = 0.0f;
	float CharaRadius = 0.0f;
	mm::InlineVector<event::Chara*, 128> Characters;
};

MM_NAMESPACE_END()
