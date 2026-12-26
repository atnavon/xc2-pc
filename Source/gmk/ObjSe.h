#pragma once

#include "gmk.h"

#include "Obj.h"
#include "Phantom.h"

MM_NAMESPACE(gmk)

class ObjSe : public gmk::Obj
{
public:
	GMK_CHILD(gmk::Type_Se, gmk::bin::ObjSe);
	MM_RTTI_CHILD(gmk::ObjSe, gmk::Obj);

	ObjSe();
	virtual ~ObjSe() override;
	virtual void Create(const gmk::ObjParams& InParams) override;
	virtual void Dispose() override;
	virtual void Update(float InDeltaTime) override;
	virtual void SetDisp(bool bInDisp) override;
	virtual void ApplyDisp() override;
	void UpdateInActiveList(float InDeltaTime);
	void CreatePhantom();
	void DisposePhantom();
	void CreateSe();
	void DisposeSe(bool bInFadeOut);
	bool CanPopSe() const;
	bool CanDepopSe() const;
	bool IsPopCondMatched() const;

private:
	MM_INTRUSIVE_LIST_OBJ(gmk::ObjSe);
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
	gmk::Phantom Phantom;
};

MM_NAMESPACE_END()
