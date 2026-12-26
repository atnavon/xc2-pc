#include "GfMapEffect.h"

#include "GfAssetManager.h"
#include "GfAssetResource.h"

#include "fw/EffectManager.h"
#include "fw/EffectMapManager.h"
#include "fw/EffectPack.h"

GfMapEffect::GfMapEffect()
{
}

GfMapEffect::~GfMapEffect()
{
}

void GfMapEffect::Initialize(GfAssetHandle InAssetHandle, fw::ModelObj* InModelObj)
{
	if (not InAssetHandle)
	{
		return;
	}

	GfAssetResource* AssetResource = GfAssetManager::GetResource(InAssetHandle, GfAssetFileIndex_Map_Effect);

	if (AssetResource and not EffectPack)
	{
		void* Data = AssetResource->GetAssetData();
		uint32 Size = AssetResource->GetAssetSize();
		const char* Path = AssetResource->GetAssetPath();

		EffectPack <<= fw::EffectPack::Create(Data, Size, Path, false);
	}

	CreateEffect(InModelObj);
}

void GfMapEffect::Finalize()
{
	DestroyEffect();

	mm::SafeRelease(EffectPack);
}

void GfMapEffect::Update(const fw::UpdateInfo& InUpdateInfo)
{
	if (bReady)
	{
		fw::EffectMapManager::Get().Update(InUpdateInfo);
	}

	fw::EffectManager::Get().SetCategorySpeed(fw::EffectCategory_Field, mm::Math::Max(InUpdateInfo.GameUpdateSpeed, 0.00001f));
}

void GfMapEffect::CreateEffect(fw::ModelObj* InModelObj)
{
	if (not bReady)
	{
		fw::EffectMapManager::Get().Initialize(InModelObj, EffectPack);

		bReady = true;
	}
}

void GfMapEffect::DestroyEffect()
{
	if (bReady)
	{
		fw::EffectMapManager::Get().Finalize();

		bReady = false;
	}
}

fw::EffectPack* GfMapEffect::GetEffectPack() const
{
	return EffectPack;
}

bool GfMapEffect::IsReady() const
{
	return bReady;
}
