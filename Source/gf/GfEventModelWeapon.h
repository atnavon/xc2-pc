#pragma once

#include "gf.h"

#include "GfAppendHandles.h"
#include "GfEventModel.h"

MM_NAMESPACE(gf)

class GfEventModelWeapon : public GfEventModel
{
public:
	static GfEventModelWeapon* Create(GfObjParamsWeapon& InParams);

	explicit GfEventModelWeapon(GfObjParamsWeapon& InParams);
	virtual ~GfEventModelWeapon() override;
	virtual void SetWeaponBattleCommand() override;
	virtual void SetWeaponFieldCommand() override;
	virtual void SetWeaponBattleState() override;
	virtual void SetWeaponFieldState() override;
	void SetScale(float InScale);
	void PlayAnim(const char* InPath);
	void PlayAnim(const void* InBinData);
	void SetAnimSpeed(float InSpeed);
	bool IsAnimPlayEnd() const;

private:
	GfAppendHandles AppendHandles;
	uint32 DriverId = 0;
};

MM_NAMESPACE_END()
