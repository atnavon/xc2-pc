#include "GfExtendPacking.h"

#include "GfAssetManager.h"
#include "GfAssetResource.h"
#include "GfComAsm.h"
#include "GfObjUtil.h"

#include "anm/AsmCommon.h"
#include "anm/AsmData.h"

#include "fw/AnimResAsmResolver.h"
#include "fw/EffectNotifyPack.h"
#include "fw/SoundResNotifyPack.h"

#include "mm/InlineQueue.h"

GfExtendPacking::GfExtendPacking()
	: mm::RefObj(GfMem_Program)
{
}

GfExtendPacking::~GfExtendPacking()
{
	mm::SafeRelease(AsmData);
	mm::SafeRelease(EffectNotifyPack);
}

void GfExtendPacking::SetupEffectNotifies(GfObjHandle InObjHandle)
{
	fw::EffectNotifyPackParams Params;

	Params.MemHandle = GfMem_Program;

	GfAssetResource* MainAssetResource = GfObjUtil::GetEffectAnimResource(InObjHandle);

	if (MainAssetResource)
	{
		if (MainAssetResource->GetAssetData() and MainAssetResource->GetAssetSize())
		{
			fw::EffectNotifyTable& Item = Params.Tables.Add();

			Item.Data = MainAssetResource->GetAssetData();
			Item.Size = MainAssetResource->GetAssetSize();
		}
	}

	GfAssetHandle AssetHandle = GfObjUtil::GetAssetHandle(InObjHandle);
	mm::InlineVector<const char*, 128> ResourcePaths;
	mm::InlineVector<uint32, 128> ResourceHashes;

	GfAssetManager::GetResourcePathsByExtension(AssetHandle, ResourcePaths, ".wieab");

	for (const char* ResourcePath : ResourcePaths)
	{
		if (GfAssetResource* AssetResource = GfAssetManager::GetResource(AssetHandle, ResourcePath))
		{
			if (AssetResource == MainAssetResource)
			{
				continue;
			}

			uint32 ResourceHash = mm::String::Hash(AssetResource->GetAssetPath());

			if (ResourceHashes.Contains(ResourceHash))
			{
				continue;
			}

			ResourceHashes.Add(ResourceHash);

			if (MainAssetResource)
			{
				char ObjType1 = AssetResource->GetAssetPath()[11];
				char ObjType2 = AssetResource->GetAssetPath()[12];
				char MainObjType1 = MainAssetResource->GetAssetPath()[11];
				char MainObjType2 = MainAssetResource->GetAssetPath()[12];

				if (ObjType1 != MainObjType1 or ObjType2 != MainObjType2)
				{
					continue;
				}
			}

			if (AssetResource->GetAssetData() and AssetResource->GetAssetSize())
			{
				fw::EffectNotifyTable& Item = Params.Tables.Add();

				Item.Data = AssetResource->GetAssetData();
				Item.Size = AssetResource->GetAssetSize();
			}
		}
	}

	if (not Params.Tables.IsEmpty())
	{
		EffectNotifyPack = fw::EffectNotifyPack::Create(Params);
	}
}

void GfExtendPacking::SetupSoundNotifies(GfAssetHandle InAssetHandle, uint32 InFileIndex)
{
	if (GfAssetResource* AssetResource = GfAssetManager::GetResource(InAssetHandle, InFileIndex))
	{
		arc::ArcData ArcData(AssetResource->GetAssetData());

		for (uint32 i = 0; i < ArcData.GetFileCount(); ++i)
		{
			if (fw::SoundResNotifyPack* NotifyPack = fw::SoundResNotifyPack::Import(ArcData.GetFileAddress(i)))
			{
				SoundNotifyPacks.PushBack(NotifyPack);
			}
		}
	}
}

void GfExtendPacking::SetAsmData(anm::AsmData* InAsmData)
{
	AsmData = InAsmData;
}

anm::AsmData* GfExtendPacking::GetAsmData() const
{
	return AsmData;
}

fw::EffectNotifyPack* GfExtendPacking::GetEffectNotifyPack() const
{
	return EffectNotifyPack;
}

void GfExtendPacking::RegisterEffectNotifies()
{
	if (not AsmData)
	{
		return;
	}

	if (not EffectNotifyPack)
	{
		return;
	}

	EffectNotifyPack->RegisterNotifies(AsmData, GfAsmNotifyLayer_Effect, GF_ASM_NOTIFY_NAME_EFFECT);
}

void GfExtendPacking::RegisterSoundNotifies()
{
	if (not AsmData)
	{
		return;
	}

	for (const fw::SoundResNotifyPack* NotifyPack : SoundNotifyPacks)
	{
		for (const fw::SoundResNotify& EnterNotify : NotifyPack->GetEnterNotifies())
		{
			anm::AsmNotify Notify;

			Notify.Name = GF_ASM_NOTIFY_NAME_SOUND;
			Notify.DataType = anm::AsmNotifyDataType_Custom;
			Notify.Data.Custom = &EnterNotify;

			AsmData->SetEnterNotify(GfAsmNotifyLayer_Sound, EnterNotify.StateName, Notify);
		}

		for (const fw::SoundResNotify& LeaveNotify : NotifyPack->GetLeaveNotifies())
		{
			anm::AsmNotify Notify;

			Notify.Name = GF_ASM_NOTIFY_NAME_SOUND;
			Notify.DataType = anm::AsmNotifyDataType_Custom;
			Notify.Data.Custom = &LeaveNotify;

			AsmData->SetLeaveNotify(GfAsmNotifyLayer_Sound, LeaveNotify.StateName, Notify);
		}

		for (const fw::SoundResFrameNotify& FrameNotify : NotifyPack->GetFrameNotifies())
		{
			anm::AsmNotify Notify;

			Notify.Name = GF_ASM_NOTIFY_NAME_SOUND;
			Notify.DataType = anm::AsmNotifyDataType_Custom;
			Notify.Data.Custom = &FrameNotify.Notify;

			AsmData->SetFrameNotify(GfAsmNotifyLayer_Sound, FrameNotify.Notify.StateName, FrameNotify.Frame, Notify);
		}
	}

	AsmData->SortNotifies(GfAsmNotifyLayer_Sound);
}

void GfExtendPacking::RegisterPcNotifies()
{
	if (not AsmData)
	{
		return;
	}

	anm::AsmNotify EnterNotify;

	EnterNotify.Name = GF_ASM_NOTIFY_NAME_LOOK;
	EnterNotify.DataType = anm::AsmNotifyDataType_Int;
	EnterNotify.Data.Int = 0;

	AsmData->SetEnterNotify(GfAsmNotifyLayer_Field, "S_uniqueA", EnterNotify);

	anm::AsmNotify LeaveNotify;

	LeaveNotify.Name = GF_ASM_NOTIFY_NAME_LOOK;
	LeaveNotify.DataType = anm::AsmNotifyDataType_Int;
	LeaveNotify.Data.Int = 1;

	AsmData->SetLeaveNotify(GfAsmNotifyLayer_Field, "S_uniqueA", LeaveNotify);
	AsmData->SortNotifies(GfAsmNotifyLayer_Field);
}
