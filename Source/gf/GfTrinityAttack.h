#pragma once

#include "gf.h"

#include "mm/Function.h"
#include "mm/PtrSingleton.h"

MM_NAMESPACE(gf)

enum GfTrinityAttackState : uint8
{
	GfTrinityAttackState_None,
	GfTrinityAttackState_Setup,
	GfTrinityAttackState_Play,
};

class GfTrinityAttack : public mm::PtrSingleton<GfTrinityAttack>
{
public:
	static GfTrinityAttack* Create(uint32 InBladeId);
	static void Destroy();

	explicit GfTrinityAttack(uint32 InBladeId);
	virtual ~GfTrinityAttack() override;
	void StartAttack();
	void EndAttack();
	void Finish();
	void Update(const fw::UpdateInfo& InUpdateInfo);
	void UpdateSetup(const fw::UpdateInfo& InUpdateInfo);
	void UpdatePlay(const fw::UpdateInfo& InUpdateInfo);
	void CreateBlade();
	uint32 GetBladeId() const;
	GfObjHandle GetBladeObjHandle() const;
	GfAppendHandles* GetWeaponAppendHandles() const;
	bool IsLoading() const;
	bool IsPlay() const;

private:
	GfTrinityAttackState State = GfTrinityAttackState_None;
	uint32 BladeId = 0;
	GfObjHandle BladeObjHandle;
	mm::MemberFunction<void(GfTrinityAttack::*)(const fw::UpdateInfo&)> UpdateCallback;
};

MM_NAMESPACE_END()
