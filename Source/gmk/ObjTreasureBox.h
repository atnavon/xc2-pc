#pragma once

#include "gmk.h"

#include "Obj.h"

MM_NAMESPACE(gmk)

enum TreasureBoxProgress : uint8
{
	TreasureBoxProgress_Closed,
	TreasureBoxProgress_Open,
	TreasureBoxProgress_DigOut,
};

class ObjTreasureBox : public gmk::Obj
{
public:
	GMK_CHILD(gmk::Type_TreasureBox, gmk::bin::ObjTreasureBox);
	MM_RTTI_CHILD(gmk::ObjTreasureBox, gmk::Obj);

	ObjTreasureBox();
	virtual ~ObjTreasureBox() override;
	virtual void Create(const gmk::ObjParams& InParams) override;
	virtual void Dispose() override;
	virtual void Update(float InDeltaTime) override;
	virtual void OnGameObjEvent(GfObjEventType InType, GfObjHandle InGameObjHandle) override;
	virtual void SetDisp(bool bInDisp) override;
	virtual void ApplyDisp() override;
	virtual bool IsValidView() const override;
	virtual uint32 GetGameObjCount() const override;
	virtual GfObjHandle GetGameObjHandle(uint32 InIndex) const override;
	void SuccessToAccess();
	void SetTargetable(bool bInEnable);
	void SetRemove(float InDuration);
	void CreateGameObj();
	void DisposeGameObj(bool bInFadeOut);
	bool CanPopGameObj() const;
	bool CanDepopGameObj() const;
	bool IsPopCondMatchedExceptDist() const;
	bool IsDig() const;
	bool IsNeedDig() const;
	bool IsRemoveAfterOpen() const;
	gmk::TreasureBoxProgress GetProgress() const;
	float GetNameRadius() const;
	float GetDigNameRadius() const;

private:
	GfObjHandle GameObjHandle;
	gmk::GameCond PopCondition;
	gmk::DistCond PopDistance;
	gmk::DistCond DepopDistance;
	uint8 NameRadius = 0;
	uint8 DigNameRadius = 0;
	bool bDig = false;
	bool bDisp = true;
	bool bRemoveAfterOpen = false;
	float RemoveDuration = 0.0f;
	float RemoveElapsed = 0.0f;
};

MM_NAMESPACE_END()
