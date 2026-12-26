#pragma once

#include "btl.h"

#include "Character.h"

#include "gf/GfSingleton.h"

#include "mm/InlineVector.h"

MM_NAMESPACE(btl)

enum CharacterListMode : uint8
{
	CharacterListMode_Foe,
	CharacterListMode_Friend,
	CharacterListMode_All,
	CharacterListMode_Player,
	CharacterListMode_Enemy,
};

enum CharacterListSkipFlags : uint8
{
	CharacterListSkipFlag_None = 0x0,
	CharacterListSkipFlag_NotBattle = 0x1,
	CharacterListSkipFlag_Dead = 0x2,
	CharacterListSkipFlag_Alive = 0x4,
	CharacterListSkipFlag_Blade = 0x8,
	CharacterListSkipFlag_Forward = 0x10,
	CharacterListSkipFlag_Backward = 0x20,
	CharacterListSkipFlag_Self = 0x40,
};

class CharacterManager : public GfSingleton<btl::CharacterManager>
{
public:
	static void PreUpdate(const fw::UpdateInfo& InUpdateInfo);
	static void Update(const fw::UpdateInfo& InUpdateInfo);
	static void PostUpdate(const fw::UpdateInfo& InUpdateInfo);
	static void PlayEnemyWinVoice();
	static void UpdateAIId();
	static void AddPartyGaugeLimit(uint32 InValue);
	static void AddExpWpSp(uint32 InLevel, uint32 InExp, uint32 InWp, uint32 InSp, float InExpRate, float InWpRate, float InSpRate);
	static void SetupBgm(bool bInBattle, bool bInDeadFallback);
	static btl::CharacterHandle RegisterCharacter(GfObjHandle InObjHandle, bool bInEnemy);
	static void ReleaseCharacter(btl::CharacterHandle InHandle, GfObjHandle InObjHandle);
	static btl::Character* GetCharacter(btl::CharacterHandle InHandle);
	static btl::Character* GetCharacter(GfObjHandle InObjHandle);
	static btl::CharacterHandle GetCharacterHandle(GfObjHandle InObjHandle);
	static btl::CharacterHandle GetCharacterHandleByAIId(int32 InAIId);
	static btl::CharacterHandle GetControlCharacterHandle();
	static btl::Character* GetControlCharacter();
	static btl::Character* GetBattleEnemyCharacter(bool bInSkipDead, bool bInSkipBlade);
	static uint32 GetCharacterCount(GfObjHandle InObjHandle, btl::CharacterListMode InMode, btl::CharacterListSkipFlags InSkipFlags);
	static uint32 GetAliveBossCount();
	static btl::CharacterHandle GetCharacterHandle(GfObjHandle InObjHandle, btl::CharacterListMode InMode, btl::CharacterListSkipFlags InSkipFlags, uint32 InId);
	static btl::Character* GetCharacter(GfObjHandle InObjHandle, btl::CharacterListMode InMode, btl::CharacterListSkipFlags InSkipFlags, uint32 InId);
	static uint32 GetCharacterList(mm::InlineVector<btl::CharacterHandle, btl::CHARACTER_MAX>& OutCharacterHandles, GfObjHandle InObjHandle, btl::CharacterListMode InMode, btl::CharacterListSkipFlags InSkipFlags);
	static uint32 GetCharacterList(mm::InlineVector<btl::Character*, btl::CHARACTER_MAX>& OutCharacters, GfObjHandle InObjHandle, btl::CharacterListMode InMode, btl::CharacterListSkipFlags InSkipFlags);
	static bool GetCharacterIterRange(GfObjHandle InObjHandle, btl::CharacterListMode InMode, uint32& OutStartIndex, uint32& OutEndIndex);
	static bool FilterCharacter(btl::Character* InCharacter, GfObjHandle InObjHandle, btl::CharacterListSkipFlags InSkipFlags);
	static uint32 GetBattleEnemyMaxLevel();
	static void NotifyChallengeNextWave();
	static void BattleEndInitialize();
	static bool IsExistAlivePlayer();
	static bool IsExistBattlePlayer();
	static bool IsExistBattleEnemy(bool* bOutEnterBattleDamage = nullptr, GfObjHandle InIgnoreObjHandle = GfObjHandle(), bool bInSkipBlade = false);
	static bool IsExistBattleChallengeEnemy();
	static bool IsExistEnemyBattleArrange(uint32 InArrangeId);
	static bool IsExistAlwaysAwakening();
	static bool IsExistInvalidHikariSpAttack();
	static bool IsExistPneuma();
	static bool IsExistPartyDeadDriver(GfObjHandle InIgnoreObjHandle);
	static bool IsCharacterDead(GfObjHandle InObjHandle);

	template <C_Invocable<bool, btl::Character*> TFunction>
	static bool ForEachCharacter(GfObjHandle InObjHandle, btl::CharacterListMode InMode, btl::CharacterListSkipFlags InSkipFlags, const TFunction& InFunction)
	{
		uint32 StartIndex;
		uint32 EndIndex;

		if (not GetCharacterIterRange(InObjHandle, InMode, StartIndex, EndIndex))
		{
			return false;
		}

		for (uint32 i = StartIndex; i < EndIndex; ++i)
		{
			btl::Character* Character = &This->Characters[i];

			if (FilterCharacter(Character, InObjHandle, InSkipFlags))
			{
				if (InFunction(Character))
				{
					return true;
				}
			}
		}

		return false;
	}

	CharacterManager();
	virtual ~CharacterManager() override;

private:
	btl::Character Characters[btl::CHARACTER_MAX];
	uint8 ControlCharacterIndex = NO_INDEX;
	uint8 PartyGaugeLimit = 0;
	mm::InlineVector<uint8, btl::CHARACTER_MAX> ActiveCharacterIndices;
	btl::CharacterHandle AIHandles[btl::CHARACTER_MAX];
};

MM_NAMESPACE_END()
