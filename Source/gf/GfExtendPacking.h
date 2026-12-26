#pragma once

#include "gf.h"

#include "mm/InlineQueue.h"
#include "mm/RefObj.h"

MM_NAMESPACE(gf)

class GfExtendPacking : public mm::RefObj
{
public:
	GfExtendPacking();
	virtual ~GfExtendPacking() override;
	void SetupEffectNotifies(GfObjHandle InObjHandle);
	void SetupSoundNotifies(GfAssetHandle InAssetHandle, uint32 InFileIndex);
	void RegisterEffectNotifies();
	void RegisterSoundNotifies();
	void RegisterPcNotifies();
	void SetAsmData(anm::AsmData* InAsmData);
	anm::AsmData* GetAsmData() const;
	fw::EffectNotifyPack* GetEffectNotifyPack() const;

private:
	anm::AsmData* AsmData = nullptr;
	fw::EffectNotifyPack* EffectNotifyPack = nullptr;
	mm::InlineQueue<const fw::SoundResNotifyPack*, 8> SoundNotifyPacks;
};

MM_NAMESPACE_END()
