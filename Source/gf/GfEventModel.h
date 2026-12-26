#pragma once

#include "gf.h"

#include "IGfObjListener.h"

#include "mm/InlineList.h"
#include "mm/InlineString.h"
#include "mm/RefObj.h"

MM_NAMESPACE(gf)

enum GfEventModelType : uint32
{
	GfEventModelType_Driver,
	GfEventModelType_Blade,
	GfEventModelType_Weapon,
	GfEventModelType_EventObj,
	GfEventModelType_Npc,
	GfEventModelType_Enemy,
};

class GfEventModel : public mm::RefObj, public IGfObjListener
{
public:
	static GfObjLayer ChangeLayerUI(GfObjLayer InLayer);

	explicit GfEventModel(GfEventModelType InType, uint32 InObjId);
	virtual ~GfEventModel() override;
	virtual void IGfObjListener_OnEvent(GfObjEventType InType, GfObjHandle InObjHandle, GfObjType InObjType) override;
	virtual void Update(const fw::UpdateInfo& InUpdateInfo);
	virtual void SetDispWeapon(bool bInDisp);
	virtual void SetDispWeapon(uint8 InHand, bool bInDisp);
	virtual void PlayWeaponAnim(uint8 InHand, const char* InName);
	virtual GfObjHandle GetWeaponObjHandle(uint8 InHand);
	virtual void SetWeaponBattleCommand();
	virtual void SetWeaponFieldCommand();
	virtual void SetWeaponBattleState();
	virtual void SetWeaponFieldState();
	virtual void SetWeaponBattleMount();
	virtual void SetWeaponFieldMount();
	void Finalize();
	void SetMount(GfEventModel* InMountToModel, const char* InMountToBoneName, const mm::Vec3& InPosition, const mm::Vec3& InRotation);
	void ResetMount();
	void ExecMount(GfEventModel* InModel);
	void ExecMount(GfEventModel* InModel, const mm::Vec3& InPosition, const mm::Vec3& InRotation);
	void ExecUnmount(GfEventModel* InModel);
	void SetAnimState(const char* InState);
	void SetWeaponAnimState(const char* InState);
	void ExecAnimCommand(const char* InCommand);
	void ExecWeaponAnimCommand(const char* InCommand);
	void ExecAnimCommand(const char* InCommand, const char* InExpectedState);
	bool IsAnimEnd();
	bool IsChangeLayerUI();
	GfEventModelType GetType() const;
	GfObjHandle GetObjHandle() const;
	bool IsBusy() const;
	GfEventModelDriver* AsDriver();
	GfEventModelBlade* AsBlade();
	GfEventModelWeapon* AsWeapon();

protected:
	GfEventModelType Type = GfEventModelType(-1);
	uint32 ObjId = 0;
	GfObjHandle ObjHandle;
	GfEventModel* MountedToModel = nullptr;
	mm::Str32 MountedToBoneName;
	mm::InlineList<GfEventModel*, 32> MountedModels;
};

MM_NAMESPACE_END()
