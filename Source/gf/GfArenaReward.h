#pragma once

#include "gf.h"

#include "mm/InlineVector.h"

MM_NAMESPACE(gf)

class GfArenaReward : mm::NoCopy
{
public:
	GfArenaReward();
	~GfArenaReward();
	void SetupTreasureBox();
	void CreateTreasureBox(const GfArenaBattle& InBattle);
	void CreateMoney(const GfArenaBattle& InBattle);
	void CreateCamera(const mm::Vec3& InPosition, float InRotation);
	void DestroyCamera();
	void PlayCamera();
	void PlayVoice(const GfArenaBattle& InBattle);
	void PlayReturnVoice(bool bInWin);
	void DropClearReward(const GfArenaBattle& InBattle);
	uint32 GetTreasureBoxCount(const GfArenaBattle& InBattle) const;
	bool GetCameraMatrix(mm::Mat44& OutMatrix) const;

private:
	mm::Ref<GfGimmickCamera> Camera;
	mm::InlineVector<gmk::ObjBattleChallengeReward*, 8> RewardObjs;
};

MM_NAMESPACE_END()
