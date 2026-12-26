#pragma once

#include "ssd.h"

#include "Object.h"

#include "mm/IntrusiveList.h"

MM_NAMESPACE(ssd)

class Actor : public ssd::Object
{
public:
	Actor();
	explicit Actor(ssd::ObjectType InType);
	virtual ~Actor() override;
	virtual bool Initialize();
	virtual bool Finalize();
	virtual void UpdateGameFrame(float InDeltaTime);
	virtual bool Play(ssd::Sound* InSound, ssd::Entry* InEntry, float InVolume, float InFadeTime);
	virtual void Stop(float InFadeTime);
	void SetCategory(int32 InId);
	void SetConnected(bool bInConnected);
	bool IsConnected() const;
	float GetVolume() const;
	float GetPitch() const;
	float GetPan() const;

protected:
	MM_INTRUSIVE_LIST_OBJ(ssd::Actor);
	bool bInitialized = false;
	bool bConnected = false;
	float Volume = 1.0f;
	float Pitch = 1.0f;
	float Pan = 0.0f;
};

MM_NAMESPACE_END()
