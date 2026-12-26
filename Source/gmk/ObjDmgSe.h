#pragma once

#include "gmk.h"

#include "Obj.h"
#include "Phantom.h"

MM_NAMESPACE(gmk)

class ObjDmgSe : public gmk::Obj
{
public:
	GMK_CHILD(gmk::Type_DmgSe, gmk::bin::Obj);
	MM_RTTI_CHILD(gmk::ObjDmgSe, gmk::Obj);

	ObjDmgSe();
	virtual ~ObjDmgSe() override;
	virtual void Dispose() override;
	virtual void SetDisp(bool bInDisp) override;
	virtual void ApplyDisp() override;
	void CreatePhantom();
	void DisposePhantom();
	void CreateSe(fw::SoundPack* InSoundPack, uint32 InSoundId);
	void DisposeSe(bool bInFadeOut);
	void SetVolume(float InVolume, float InFadeTime);
	bool IsPopCondMatched() const;
	bool IsCreated() const;

private:
	fw::SoundHandle SoundHandle;
	bool bDisp = true;
	float Volume = 1.0f;
	gmk::Phantom Phantom;
};

MM_NAMESPACE_END()
