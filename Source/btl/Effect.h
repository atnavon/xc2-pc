#pragma once

#include "btl.h"

#include "ArtsSlotData.h"
#include "EffectMoveComponent.h"

#include "mm/InlineString.h"
#include "mm/InlineVector.h"

MM_NAMESPACE(btl)

enum EffectObjectType : uint8
{
	EffectObjectType_None,
	EffectObjectType_Ball,
	EffectObjectType_Effect,
};

enum EffectHitType : uint8
{
	EffectHitType_None,
	EffectHitType_OneShot,
	EffectHitType_Interval,
};

enum EffectSubEffectType : uint8
{
	EffectSubEffectType_None,
	EffectSubEffectType_CircleDamageBonus,
};

enum EffectFlag : uint8
{
	EffectFlag_End,
	EffectFlag_Rotate,
	EffectFlag_PlayHitEffect,
	EffectFlag_COUNT,
};

MM_ENUM_BITMAP(EffectFlag, EffectFlags);

class Effect : mm::NoCopy
{
public:
	Effect();
	~Effect();
	void Initialize(btl::EffectHandle InHandle, uint32 InUniqueId);
	void Update(const fw::UpdateInfo& InUpdateInfo);
	void UpdateHit(const fw::UpdateInfo& InUpdateInfo);
	void UpdateSubEffect();
	bool CheckEnd();
	void EndProc();
	void HitOneShotProc();
	void ReboundUp();
	void ReturnLinkObj();
	void StartNextAttack();
	void StartAdditionalAttack();
	void SetObjectBallData(GfObjHandle InObjHandle, const mm::InlineVector<fw::EffectPack*, 8>& InEffectPacks);
	void SetObjectEffectData(const mm::InlineVector<fw::EffectPack*, 8>& InEffectPacks, const char* InEffectName, const mm::Vec3& InPosition, const mm::Vec3* InDirection, const float* InScale);
	void SetCharacterData(GfObjHandle InObjHandle, GfObjHandle InBuddyObjHandle);
	void SetTargetData(GfObjHandle InObjHandle);
	void SetArtsData(const btl::ArtsSlotData& InArtsSlot, uint32 InTimingIndex, btl::AttackHandle InAttackHandle);
	void SetBulletData(uint32 InBulletId, uint32 InBulletEffectId);
	void SetMoveParams(const btl::EffectMoveParams& InMoveParams);
	void SetOneShotHitData(float InFrame, bool bInEndHit);
	void SetIntervalHitData(uint32 InRadius, float InDamage, bool bInHpRate, float InInterval, float InLifespan, bool bInHeal, bool bInFriend, bool bInFoe);
	void ResetHitData();
	void SetSubEffect(btl::EffectSubEffectType InType, uint32 Radius, uint32 InValue);
	void SetEndEffect(const char* InName);
	void SetPlayHitEffect(bool bInEnable);
	btl::EffectHandle GetHandle() const;
	uint32 GetUniqueId() const;
	GfObjHandle GetObjHandle() const;
	btl::EffectHitType GetHitType() const;
	bool IsEnd() const;

private:
	btl::EffectHandle Handle;
	uint32 UniqueId = 0;
	uint32 BulletId = 0;
	uint32 BulletEffectId = 0;
	uint8 BulletAddAttackCount = 0;
	uint8 FadeOutDuration = 0;
	btl::EffectHitType HitType = btl::EffectHitType_None;
	btl::EffectObjectType ObjectType = btl::EffectObjectType_None;
	btl::EffectFlags Flags;
	union
	{
		GfObjHandle BallObjHandle;
		fw::EffectHandle EffectHandle;
	};
	union
	{
		struct
		{
			float HitFrame;
			bool bEndHit;
			bool bAttack;
			bool bLastAttack;
			bool bMainBullet;
		} OneShot;
		struct
		{
			float Damage;
			int16 Lifespan;
			uint8 Interval;
			uint8 Radius;
			bool bHpRate;
			bool bHeal;
			bool bFriend;
			bool bFoe;
			uint16 CharacterIntervals[btl::CHARACTER_MAX];
		} Interval;
	} Hit;
	btl::EffectSubEffectType SubEffectType = btl::EffectSubEffectType_None;
	uint8 SubEffectRadius = 0;
	uint16 SubEffectValue = 0;
	GfObjHandle ObjHandle;
	GfObjHandle BuddyObjHandle;
	GfObjHandle TargetObjHandle;
	mm::Vec3 Position = mm::Vec3::Zero;
	mm::Vec3 Direction = mm::Vec3::UnitZ;
	mm::Quat Rotation = mm::Quat::Identity;
	float Scale = 1.0f;
	float ElapsedFrame = 0.0f;
	float EndTimeout = 0.0f;
	btl::EffectMoveComponent MoveComponent;
	mm::InlineVector<fw::EffectPack*, 8> EffectPacks;
	mm::Str32 EndEffectName;
	btl::AttackHandle ArtsAttackHandle;
	btl::ArtsSlotData ArtsSlot;
	uint32 ArtsTimingIndex = 0;
};

MM_NAMESPACE_END()
