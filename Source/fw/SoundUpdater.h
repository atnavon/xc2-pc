#pragma once

#include "fw.h"

#include "mm/Function.h"
#include "mm/IntrusiveList.h"

MM_NAMESPACE(fw)

using SoundUpdateCallback = mm::Delegate<bool()>;

class SoundUpdater : public mm::NoCopy
{
public:
	SoundUpdater();
	~SoundUpdater();
	void Bind(uint32 InLayerIndex);
	void Unbind(uint32 InLayerIndex);
	void SetCallback(const fw::SoundUpdateCallback& InCallback);
	void Update();
	void SetBound(bool bInValue);
	bool IsActive() const;
	bool IsBound() const;

private:
	MM_INTRUSIVE_LIST_OBJ(fw::SoundUpdater);
	fw::SoundUpdateCallback Callback;
	bool bActive = false;
	bool bBound = false;
};

MM_NAMESPACE_END()
