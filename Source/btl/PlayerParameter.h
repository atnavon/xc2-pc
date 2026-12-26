#pragma once

#include "btl.h"

#include "CharacterParameter.h"

MM_NAMESPACE(btl)

class PlayerParameter : public CharacterParameter
{
public:
	PlayerParameter();
	virtual ~PlayerParameter() override;
	virtual void Initialize(GfObjHandle InObjHandle, btl::CharacterParameterHandle InHandle) override;
	virtual void InitializeArtsPalettes() override;
	virtual void InitializeAttack() override;
	virtual bool InitializeEnhance() override;
	virtual void ResetRecast() override;
	virtual void BattleStart() override;
	virtual void BattleEndInitialize() override;
	virtual void PreUpdate(const fw::UpdateInfo& InUpdateInfo) override;
	virtual void Update(const fw::UpdateInfo& InUpdateInfo, bool bInHateDecay) override;
	virtual void UpdateBuddy() override;
	virtual uint32 GetActiveBladeSlot() const override;
	virtual uint32 GetWeaponId(uint32 InBladeSlot) const override;
	virtual uint32 GetAccessoryItemId(uint32 InIndex) const override;
	virtual uint32 GetIdeaLevel(GfIdea InIdea) const override;
	virtual btl::ArtsPaletteData& GetArtsPalette(uint32 InIndex) override;
	virtual uint32 GetArtsPaletteCount() override;
	virtual void StartMindEye() override;
	virtual void EndMindEye(bool bInBlow) override;
	virtual float GetMindEyeArtsSpeedRate() const override;
	virtual float GetMindEyeMoveSpeedRate() const override;
	virtual float GetMindEyeAttackRate() const override;
	virtual float GetMindEyeHateRate() const override;
	virtual float GetMindEyeRestRate() const override;
	virtual bool IsMindEye() const override;
	virtual void SetHanaBusterRebootTimer() override;
	virtual void ResetHanaBusterRebootTimer() override;
	virtual bool IsHanaBusterRebootEnd() const override;
	virtual bool IsPlayerParameter() const override;
	virtual bool IsApplyMapRev() const override;
	virtual uint32 GetBladeChangePersonality() const override;
	virtual uint32 CalcDamageArmor(uint32 InDamage) override;
	void CheckChangeArtsPalette();
	void SetupPouchDamageArmor();

private:
	btl::ArtsPaletteData* ArtsPalettes = nullptr;
	uint32 ArtsPaletteCount = 0;
	uint32 PouchDamageArmor = UINT32_MAX;
	uint8 BladeChangePersonality = 0;
	bool bApplyMapRev = true;
	bool bMindEye = false;
	float MindEyeRestRemaining = 0.0f;
	float HanaBusterRebootRemaining = 0.0f;
};

MM_NAMESPACE_END()
