#pragma once

#include "fw.h"

#include "mm/InlineString.h"
#include "mm/IntrusiveList.h"
#include "mm/PtrSingleton.h"

MM_NAMESPACE(fw)

struct EffectMapInstance
{
	MM_INTRUSIVE_LIST_OBJ(fw::EffectMapInstance);

	mm::Mat44 Matrix;
	uint32 PartIndex = NO_INDEX;
	uint32 InstanceIndex = NO_INDEX;
	float Scale = 1.0f;
	float Range = 0.0f;
	float FadeInStart = 0.0f;
	float FadeInEnd = 0.0f;
	float FadeOutStart = 0.0f;
	float FadeOutEnd = 0.0f;
	float Alpha = 0.0f;
	bool bFadeIn = false;
	bool bFadeOut = false;
	bool bCreated = false;
	fw::EffectHandle EffectHandle;
	mm::Str32 Name;
	mm::Str32 EffectName;
};

class EffectMapManager : public mm::PtrSingleton<fw::EffectMapManager>
{
public:
	EffectMapManager();
	virtual ~EffectMapManager() override;
	void Initialize(fw::ModelObj* InModelObj, fw::EffectPack* InEffectPack);
	void Finalize();
	void Update(const fw::UpdateInfo& InUpdateInfo);

private:
	fw::EffectPack* EffectPack = nullptr;
	fw::ModelObj* ModelObj = nullptr;
	float Speed = 1.0f;
	mm::IntrusiveList<fw::EffectMapInstance> Instances;
};

MM_NAMESPACE_END()
