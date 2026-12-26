#pragma once

#include "gmk.h"

#include "Obj.h"

#include "fw/SoundCommon.h"

#include "mm/IntrusiveList.h"

MM_NAMESPACE(gmk)

class ObjSeLine : public gmk::Obj
{
public:
	GMK_CHILD(gmk::Type_SeLine, gmk::bin::ObjSeLine);
	MM_RTTI_CHILD(gmk::ObjSeLine, gmk::Obj);

	ObjSeLine();
	virtual ~ObjSeLine() override;
	virtual void Create(const gmk::ObjParams& InParams) override;
	virtual void Dispose() override;
	virtual void Update(float InDeltaTime) override;
	virtual void SetDisp(bool bInDisp) override;
	virtual void ApplyDisp() override;
	void UpdateInActiveList(float InDeltaTime);
	void CreateSe();
	void DisposeSe(bool bInFadeOut);
	bool CanPopSe() const;
	bool CanDepopSe() const;
	bool IsPopCondMatched() const;
	bool IsPlayerInsideBounds() const;
	gmk::IObjList* GetPointList() const;
	gmk::ObjSeLinePoint* GetPoint(uint32 InIndex) const;
	uint32 GetPointCount() const;
	bool GetPointPos(mm::Vec3& OutPos, uint32 InIndex) const;

private:
	MM_INTRUSIVE_LIST_OBJ(gmk::ObjSeLine);
	fw::SoundHandle SoundHandle;
	gmk::GameCond PopCondition;
	gmk::QuestCond PopQuest;
	gmk::ScenarioCond PopScenario;
	gmk::TimeCond PopTime;
	gmk::WeatherCond PopWeather;
	gmk::GimmickCond PopGimmick;
	gmk::GimmickCond DepopGimmick;
	uint16 SoundId = 0;
	float VolumeFar = 0.0f;
	float VolumeNear = 0.0f;
	float VolumeRoom = 0.0f;
	bool bPlayOnce = false;
	bool bMapSe = false;
	bool bDisp = true;
	bool bPop = false;
	bool bPlay = false;
	float Elapsed = 0.0f;
};

MM_NAMESPACE_END()
