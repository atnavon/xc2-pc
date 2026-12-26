#pragma once

#include "event.h"

#include "IManager.h"
#include "SeObj.h"

#include "mm/InlineVector.h"
#include "mm/Singleton.h"

MM_NAMESPACE(event)

class SeManager : public event::IManager, public mm::Singleton<event::SeManager>
{
public:
	SeManager();
	virtual ~SeManager() override;
	virtual void IManager_OnMessage(event::MessageType InType) override;
	void Clear();
	void Update();
	void Load(const char* InFileName);
	void Play(uint32 InIndex, const char* InSoundName, float InDuration, float InFadeIn, float InFadeOut, float InVolume);
	void ChangeVolume(uint32 InIndex, float InVolume, float InDuration);
	void ChangePan(uint32 InIndex, float InPan, float InDuration, event::Curve InCurve);
	bool IsLoading() const;

private:
	uint32 LoadCount = 0;
	event::SeObj Objects[32];
	mm::InlineVector<event::SeObj*, 32> ActiveObjects;
};

MM_NAMESPACE_END()
