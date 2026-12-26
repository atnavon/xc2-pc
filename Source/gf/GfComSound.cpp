#include "GfComSound.h"

#include "GfComAsm.h"
#include "GfComEventAnim.h"
#include "GfComModel.h"
#include "GfComProperty.h"
#include "GfComTransform.h"
#include "GfGameUtil.h"
#include "GfMessage.h"
#include "GfObj.h"
#include "GfObjUtil.h"

#include "fw/ReferenceFrame.h"
#include "fw/SoundManager.h"
#include "fw/SoundResNotifyPack.h"
#include "fw/SoundResSourceManager.h"

GfComSound::GfComSound()
{
	SoundInfos.Initialize(GfMem_Program);
}

GfComSound::~GfComSound()
{
}

void GfComSound::ChangeLayer(uint8 InPrevLayerIndex, uint8 InNewLayerIndex)
{
	if (fw::SoundManager* SoundManager = fw::SoundManager::GetPtr())
	{
		if (Updater.IsBound())
		{
			SoundManager->RemoveUpdater(InPrevLayerIndex, &Updater);
			SoundManager->AddUpdater(InNewLayerIndex, &Updater);
		}
	}
}

bool GfComSound::ReceiveMessage(fw::MessageObj* InSender, fw::Message& InMsg)
{
	switch (InMsg.Id)
	{
		case GfMsgObjFlushSound::MessageId:
			ProcMsgFlushSound(InSender, InMsg.As<GfMsgObjFlushSound>());
			return true;
	}

	return false;
}

void GfComSound::Cleanup()
{
	for (GfComSoundInfo& SoundInfo : SoundInfos)
	{
		Stop(SoundInfo);
	}

	SoundInfos.Clear();
	Updater.Unbind(GetLayerIndex());

	bSetup = false;
}

void GfComSound::Setup()
{
	if (GfComAsm* AsmComponent = GetObj()->GetAsmComponent())
	{
		AsmComponent->SetCallback(GfAsmNotifyLayer_Sound, GF_ASM_NOTIFY_NAME_SOUND, GfAsmCallback(this, &GfComSound::AsmCallback));
	}
	else if (GfComEventAnim* EventAnimComponent = GetObj()->GetEventAnimComponent())
	{
		EventAnimComponent->SetCallback(GfAsmNotifyLayer_Sound, GF_ASM_NOTIFY_NAME_SOUND, GfEventAnimAsmCallback(this, &GfComSound::EventAnimCallback));
	}

	Updater.SetCallback(fw::SoundUpdateCallback(this, &GfComSound::Update));

	VariableTable.SetValue(GF_SOUND_VARIABLE_MATERIAL, 0);
	VariableTable.SetValue(GF_SOUND_VARIABLE_ATTRIBUTE, GfGameUtil::GetAttribute(GetObjHandle()));
	VariableTable.SetValue(GF_SOUND_VARIABLE_WALL, 0);
	VariableTable.SetValue(GF_SOUND_VARIABLE_WATER_DEPTH, 0);
	VariableTable.SetValue(GF_SOUND_VARIABLE_WATER_THRESHOLD, 10);
	VariableTable.SetValue(GF_SOUND_VARIABLE_MOVE_STATUS, 0);

	bSetup = true;
}

bool GfComSound::Update()
{
	UpdateVariables();

	fw::SoundManager& SoundManager = fw::SoundManager::Get();

	for (auto Iter = SoundInfos.Iter(); Iter; ++Iter)
	{
		GfComSoundInfo& SoundInfo = *Iter;

		if (not SoundManager.IsValid(SoundInfo.SoundHandle))
		{
			Iter.RemoveCurrent();
		}
	}

	const fw::Transform& ObjTransform = GetObj()->GetTransformComponent()->GetFrame()->GetSyncedWorldTransform();

	for (GfComSoundInfo& SoundInfo : SoundInfos)
	{
		if (SoundInfo.Frame and SoundInfo.bUpdatePosition)
		{
			mm::Vec3 Position = SoundInfo.Frame->GetSyncedWorldPosition() + fw::Transform::TransformDir(ObjTransform, SoundInfo.Position);

			SoundManager.SetPosition(SoundInfo.SoundHandle, Position);

			if (not SoundManager.IsLoop(SoundInfo.SoundHandle))
			{
				SoundInfo.bUpdatePosition = false;
			}
		}
	}

	return not SoundInfos.IsEmpty();
}

void GfComSound::UpdateVariables()
{
	if (GfComProperty* PropertyComponent = GetObj()->GetPropertyComponent())
	{
		if (GfEnvProperty* EnvProperty = PropertyComponent->GetEnvProperty())
		{
			uint32 MaterialValue = 0;

			if (EnvProperty->Flags.Test(GfEnvPropertyFlag_Water))
			{
				int32 WaterThreshold;

				VariableTable.GetValue(GF_SOUND_VARIABLE_WATER_THRESHOLD, WaterThreshold);
				VariableTable.SetValue(GF_SOUND_VARIABLE_WATER_DEPTH, EnvProperty->Water.PlayerDepth >= (WaterThreshold / 100.0f));

				if (EnvProperty->Water.MaterialId == GfEnvMaterialId_Cloud)
				{
					MaterialValue = 11;
				}
				else
				{
					MaterialValue = 10;
				}
			}
			else if (EnvProperty->Flags.Test(GfEnvPropertyFlag_Ground))
			{
				switch (EnvProperty->Ground[0].MaterialId)
				{
					case GfEnvMaterialId_Wood:
						MaterialValue = 1;
						break;
					case GfEnvMaterialId_Grass:
						MaterialValue = 2;
						break;
					case GfEnvMaterialId_Sand:
						MaterialValue = 3;
						break;
					case GfEnvMaterialId_Iron:
						MaterialValue = 4;
						break;
					case GfEnvMaterialId_Snow:
						MaterialValue = 5;
						break;
					case GfEnvMaterialId_Soil:
						MaterialValue = 6;
						break;
					case GfEnvMaterialId_WireMesh:
						MaterialValue = 7;
						break;
					case GfEnvMaterialId_Gel:
						MaterialValue = 8;
						break;
					case GfEnvMaterialId_Carpet:
						MaterialValue = 9;
						break;
					case GfEnvMaterialId_Ice:
						MaterialValue = 12;
						break;
				}
			}

			VariableTable.SetValue(GF_SOUND_VARIABLE_MATERIAL, MaterialValue);
		}
	}
}

void GfComSound::SetVariable(const char* InName, int32 InValue)
{
	VariableTable.SetValue(InName, InValue);
}

bool GfComSound::GetVariable(const char* InName, int32& OutValue)
{
	return VariableTable.GetValue(InName, OutValue);
}

bool GfComSound::Play(const char* InSoundName, float InVolume, const mm::Vec3& InPosition, bool bInNoSlow)
{
	if (not bSetup)
	{
		return false;
	}

	if (GfObjUtil::IsGhost(GetObjHandle()))
	{
		return false;
	}

	fw::SoundCategory Category;

	if (bInNoSlow)
	{
		Category = GfObjUtil::GetSoundCategoryNoSlow(GetObjHandle());
	}
	else
	{
		Category = GfObjUtil::GetSoundCategory(GetObjHandle());
	}

	fw::SoundResSourceManager* SoundSourceManager = fw::SoundResSourceManager::GetPtr();

	if (not SoundSourceManager)
	{
		return false;
	}

	fw::SoundHandle SoundHandle = SoundSourceManager->Play(InSoundName, InVolume, VariableTable, Category, VolumeCallback);

	if (not SoundHandle)
	{
		return false;
	}

	GfComSoundInfo& SoundInfo = SoundInfos.Add();

	SoundInfo.Type = GfComSoundType_3D;
	SoundInfo.SoundHandle = SoundHandle;
	SoundInfo.SoundName = InSoundName;
	SoundInfo.Frame = GetObj()->GetTransformComponent()->GetFrame();
	SoundInfo.Position = InPosition;

	Updater.Bind(GetLayerIndex());

	return true;
}

bool GfComSound::Play2D(const char* InSoundName, float InVolume, bool bInNoSlow, bool bInStoppable)
{
	if (not bSetup)
	{
		return false;
	}

	if (GfObjUtil::IsGhost(GetObjHandle()))
	{
		return false;
	}

	fw::SoundCategory Category;

	if (bInNoSlow)
	{
		Category = GfObjUtil::GetSoundCategoryNoSlow(GetObjHandle());
	}
	else
	{
		Category = GfObjUtil::GetSoundCategory(GetObjHandle());
	}

	fw::SoundResSourceManager* SoundSourceManager = fw::SoundResSourceManager::GetPtr();

	if (not SoundSourceManager)
	{
		return false;
	}

	fw::SoundHandle SoundHandle = SoundSourceManager->Play(InSoundName, InVolume, VariableTable, Category, VolumeCallback);

	if (not SoundHandle)
	{
		return false;
	}

	if (bInStoppable)
	{
		GfComSoundInfo& SoundInfo = SoundInfos.Add();

		SoundInfo.Type = GfComSoundType_2D;
		SoundInfo.SoundHandle = SoundHandle;
		SoundInfo.SoundName = InSoundName;
		SoundInfo.bUpdatePosition = false;
	}

	return true;
}

bool GfComSound::PlayBone(const char* InSoundName, const char* InBoneName, float InVolume, const mm::Vec3& InPosition, bool bInNoSlow)
{
	if (not bSetup)
	{
		return false;
	}

	if (GfObjUtil::IsGhost(GetObjHandle()))
	{
		return false;
	}

	fw::SoundCategory Category;

	if (bInNoSlow)
	{
		Category = GfObjUtil::GetSoundCategoryNoSlow(GetObjHandle());
	}
	else
	{
		Category = GfObjUtil::GetSoundCategory(GetObjHandle());
	}

	fw::SoundResSourceManager* SoundSourceManager = fw::SoundResSourceManager::GetPtr();

	if (not SoundSourceManager)
	{
		return false;
	}

	fw::SoundHandle SoundHandle = SoundSourceManager->Play(InSoundName, InVolume, VariableTable, Category, VolumeCallback);

	if (not SoundHandle)
	{
		return false;
	}

	GfComSoundInfo& SoundInfo = SoundInfos.Add();

	SoundInfo.Type = GfComSoundType_Bone;
	SoundInfo.SoundHandle = SoundHandle;
	SoundInfo.SoundName = InSoundName;
	SoundInfo.Frame = GetObj()->GetModelComponent()->CreateBoneFrame(InBoneName);
	SoundInfo.BoneName = InBoneName;
	SoundInfo.Position = InPosition;

	Updater.Bind(GetLayerIndex());

	return true;
}

bool GfComSound::Stop(const char* InSoundName)
{
	for (auto Iter = SoundInfos.Iter(); Iter; ++Iter)
	{
		GfComSoundInfo& SoundInfo = *Iter;

		if (mm::String::Equals(SoundInfo.SoundName, InSoundName))
		{
			Stop(SoundInfo);

			Iter.RemoveCurrent();

			return true;
		}
	}

	return false;
}

void GfComSound::Stop(GfComSoundInfo& InSoundInfo)
{
	if (fw::SoundResSourceManager* SoundSourceManager = fw::SoundResSourceManager::GetPtr())
	{
		SoundSourceManager->Stop(InSoundInfo.SoundHandle, 0.05f);
	}

	if (InSoundInfo.Type == GfComSoundType_Bone)
	{
		GetObj()->GetModelComponent()->DestroyBoneFrame(InSoundInfo.BoneName);
	}

	mm::SafeRelease(InSoundInfo.Frame);
}

void GfComSound::AnimCallback(const GfAsmCallbackData& InData)
{
	if (InData.Notify->DataType == anm::AsmNotifyDataType_Custom)
	{
		const fw::SoundResNotify* SoundNotify = mm::Cast<fw::SoundResNotify>(InData.Notify->Data.Custom);

		if (not NotifyCallback or NotifyCallback(this, SoundNotify))
		{
			switch (SoundNotify->Action)
			{
				case fw::SoundResNotifyAction_Play:
				{
					switch (SoundNotify->Type)
					{
						case fw::SoundResNotifyType_3D:
							Play(SoundNotify->SoundName, SoundNotify->Volume, SoundNotify->Position, false);
							break;
						case fw::SoundResNotifyType_Bone:
							PlayBone(SoundNotify->SoundName, SoundNotify->BoneName, SoundNotify->Volume, SoundNotify->Position, false);
							break;
						case fw::SoundResNotifyType_2D:
							Play2D(SoundNotify->SoundName, SoundNotify->Volume, false, false);
							break;
					}

					break;
				}
				case fw::SoundResNotifyAction_Stop:
				{
					Stop(SoundNotify->SoundName);

					break;
				}
			}
		}
	}
}

void GfComSound::AsmCallback(GfComAsm* InAsmComponent, const GfAsmCallbackData& InData)
{
	AnimCallback(InData);
}

void GfComSound::EventAnimCallback(GfComEventAnim* InEventAnimComponent, const GfAsmCallbackData& InData)
{
	AnimCallback(InData);
}

void GfComSound::ProcMsgFlushSound(fw::MessageObj* InSender, GfMsgObjFlushSound& InMsg)
{
	Updater.Bind(GetLayerIndex());
}

fw::SoundResSourceVolumeCallback& GfComSound::GetVolumeCallback()
{
	return VolumeCallback;
}

void GfComSound::SetNotifyCallback(const GfSoundNotifyCallback& InCallback)
{
	NotifyCallback = InCallback;
}
