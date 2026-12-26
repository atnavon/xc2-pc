#include "DrEnvManager.h"

#include "DrEnvLightPack.h"
#include "DrEnvVolumeManager.h"
#include "DrIniManager.h"
#include "DrLightManager.h"
#include "DrManager.h"
#include "File.h"

ml::DrEnvManager::DrEnvManager(ml::DrManager* InDrawManager, ml::DrLightManager* InLightManager, ml::DrFogManager* InFogManager, uint8 InViewIndex)
{
	DrawManager = InDrawManager;
	LightManager = InLightManager;
	FogManager = InFogManager;
	ViewIndex = InViewIndex;

	VolumeManager = mm::New<ml::DrEnvVolumeManager>(MM_TAG_ALLOC(InDrawManager->GetSysMem()), InDrawManager);
}

ml::DrEnvManager::~DrEnvManager()
{
	mm::Delete(DrawManager->GetSysMem(), VolumeManager);

	PendingAddPacks_Dbl[0].DeleteAll(DrawManager->GetClassMem());
	PendingAddPacks_Dbl[1].DeleteAll(DrawManager->GetClassMem());
	PendingDeletePacks.DeleteAll(DrawManager->GetClassMem());
	Packs.DeleteAll(DrawManager->GetClassMem());
}

void ml::DrEnvManager::UpdateView()
{
	if (ViewIndex == 0)
	{
		if (DrawManager->IsCameraLight())
		{
			if (not CameraLightPack)
			{
				ml::File* CameraLightFile = DrawManager->GetIniManager().GetCameraLightFile();

				CameraLightPack = CreateLightPack(CameraLightFile->GetData());
			}

			CameraLightPack->SetEnabled(true);
		}
		else
		{
			if (CameraLightPack)
			{
				CameraLightPack->SetEnabled(false);
			}
		}
	}

	PendingDeletePacks.DeleteAll(DrawManager->GetClassMem());

	for (auto Iter = PendingAddPacks_Dbl[ml::DrDblNow].Iter(); Iter; ++Iter)
	{
		ml::DrEnvLightPack* Pack = *Iter;

		Iter.RemoveCurrent();
		Pack->Initialize();

		if (Pack->IsZone())
		{
			SetZonePack(Pack, true);
		}

		Packs.Add(Pack);
	}

	VolumeManager->Update();

	for (auto Iter = Packs.Iter(); Iter; ++Iter)
	{
		ml::DrEnvLightPack* Pack = *Iter;

		if (Pack->IsPendingRelease())
		{
			Iter.RemoveCurrent();

			if (Pack->IsZone())
			{
				SetZonePack(Pack, false);
			}

			PendingDeletePacks.Add(Pack);
		}
		else
		{
			Pack->Update();
		}
	}
}

ml::DrEnvLightPack* ml::DrEnvManager::CreateLightPack(const void* InBinData)
{
	ml::DrEnvLightPack* Pack = mm::New<ml::DrEnvLightPack>(MM_TAG_ALLOC(DrawManager->GetClassMem()), InBinData, DrawManager, LightManager, FogManager, ViewIndex);

	PendingAddPacks_Dbl[ml::DrDblNext].Add(Pack);

	LightManager->ReleaseDefaultLights();

	return Pack;
}

void ml::DrEnvManager::SetZonePack(ml::DrEnvLightPack* InPack, bool bInEnable)
{
	if (bInEnable)
	{
		for (ml::DrEnvLightPack* Pack : Packs)
		{
			if (Pack != InPack and Pack->IsZone())
			{
				Pack->SetEnabled(false);
			}
		}
	}
	else
	{
		ml::DrEnvLightPack* IterPack = Packs.GetTail();

		while (IterPack)
		{
			if (IterPack != InPack and IterPack->IsZone())
			{
				IterPack->SetEnabled(true);

				break;
			}

			IterPack = Packs.GetPrev(IterPack);
		}
	}
}

ml::DrEnvVolumeManager& ml::DrEnvManager::GetVolumeManager()
{
	return *VolumeManager;
}
