#pragma once

#include "gf.h"

#include "mm/Function.h"
#include "mm/PtrSingleton.h"

MM_NAMESPACE(gf)

enum GfChainAttackState : uint8
{
	GfChainAttackState_None,
	GfChainAttackState_Setup,
	GfChainAttackState_Play,
};

class GfChainAttack : public mm::PtrSingleton<GfChainAttack>
{
public:
	static GfChainAttack* Create();
	static void Destroy();

	GfChainAttack();
	virtual ~GfChainAttack() override;
	void Start();
	void Finish();
	void Update(const fw::UpdateInfo& InUpdateInfo);
	void UpdateSetup(const fw::UpdateInfo& InUpdateInfo);
	void UpdatePlay(const fw::UpdateInfo& InUpdateInfo);
	void CreatePartyDriver();
	bool IsPlay() const;
	GfObjHandle GetDriver(uint32 InPartyIndex) const;
	GfAppendHandles* GetWeapon(uint32 InPartyIndex) const;

private:
	GfChainAttackState State = GfChainAttackState_None;
	GfObjHandle DriverObjHandles[GF_PARTY_ACTIVE_MAX];
	mm::MemberFunction<void(GfChainAttack::*)(const fw::UpdateInfo&)> UpdateCallback;
};

MM_NAMESPACE_END()
