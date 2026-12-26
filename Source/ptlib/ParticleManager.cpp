#include "ParticleManager.h"

#include "Binary.h"
#include "EmitterManager.h"
#include "ForceManager.h"
#include "MaterialManager.h"
#include "RenderManager.h"

#include "idcoli/Obj.h"
#include "idcoli/Query.h"

#include "ml/DrLightManager.h"
#include "ml/DrLightObjPoint.h"
#include "ml/DrLightObjSpot.h"
#include "ml/DrManager.h"
#include "ml/DrMdoCtlGrp.h"
#include "ml/DrMdoCtlObj.h"
#include "ml/DrMdoManager.h"

ptlib::ParticleManager* ptlib::ParticleManager::Create(const mm::MemHandle& InSysMemHandle, const mm::MemHandle& InResMemHandle)
{
	ptlib::ParticleManager* ParticleManager = mm::New<ptlib::ParticleManager>(MM_TAG_ALLOC(InSysMemHandle));

	ptlib::Mem_System = InSysMemHandle;
	ptlib::Mem_Resource = InResMemHandle;

	ptlib::ForceManager::Create();
	ptlib::EmitterManager::Create();
	ptlib::MaterialManager::Create();
	ptlib::RenderManager::Create();

	for (uint32 i = 0; i < ml::RENDER_VIEW_MAX; ++i)
	{
		This->GroupModels[i] = ml::DrManager::Get().GetModelManager().CreateInstantGroup(11, i);
		This->GroupModels[i]->SetName("Effect group");
	}

	return ParticleManager;
}

void ptlib::ParticleManager::Destroy()
{
	ptlib::EmitterManager::Destroy();
	ptlib::ForceManager::Destroy();
	ptlib::MaterialManager::Destroy();
	ptlib::RenderManager::Destroy();

	for (uint32 i = 0; i < ml::RENDER_VIEW_MAX; ++i)
	{
		mm::SafeRelease(This->GroupModels[i]);
	}

	mm::Delete(ptlib::Mem_System, This);
}

ptlib::ParticleManager::ParticleManager()
{
}

ptlib::ParticleManager::~ParticleManager()
{
}

void ptlib::ParticleManager::Tail()
{
	ptlib::EmitterManager::Get().Tail();

	EmitterAlive.Clear();

	uint32 LastKey = 0;

	for (ptlib::Emitter* Emitter : ptlib::EmitterManager::Get().GetActiveEmitters())
	{
		if (not LastKey or LastKey != Emitter->Key)
		{
			if (not Emitter->Flags.Test(ptlib::EmitterFlag_Free))
			{
				AddEmitterAlive(Emitter->Key, Emitter->GetName(), Emitter->BinArg->DeadType);

				LastKey = Emitter->Key;
			}
		}
	}

	if (not bPause)
	{
		ptlib::DblNext = ptlib::DblNow;
		ptlib::DblNow = 1 - ptlib::DblNow;
	}
}

void ptlib::ParticleManager::Begin()
{
	ptlib::RenderManager::Get().Begin();
}

void ptlib::ParticleManager::End()
{
	ptlib::RenderManager::Get().End();
}

void ptlib::ParticleManager::Update()
{
	if (not bPause)
	{
		float& PendingFrame = PendingFrames[CameraParams.ViewIndex];

		PendingFrame += ml::DrManager::Get().GetSpeed();

		do
		{
			float DeltaFrame = mm::Math::Min(PendingFrame, 1.0f);

			ptlib::EmitterManager::Get().Update(0, DeltaFrame, false);

			PendingFrame -= DeltaFrame;
		}
		while (PendingFrame > 0.1f);
	}

	ptlib::EmitterManager::Get().UpdateRenderList();
	ptlib::RenderManager::Get().SetEmittersDirty();
}

void ptlib::ParticleManager::Draw(const ml::DrDrawWorkInfo* InDrawWorkInfo, bool bInBlurPass)
{
	ptlib::RenderManager::Get().Draw(InDrawWorkInfo, bInBlurPass);
}

void ptlib::ParticleManager::UpdatePause()
{
	bPause = bPendingPause;

	for (ptlib::Emitter* Emitter : ptlib::EmitterManager::Get().GetActiveEmitters())
	{
		Emitter->UpdateModelSpeed();
	}
}

void ptlib::ParticleManager::SetPause(bool bInEnable)
{
	bPendingPause = bInEnable;
}

void ptlib::ParticleManager::SetDisableCollision(bool bInDisable)
{
	bCollisionDisable = bInDisable;
}

void ptlib::ParticleManager::SetCategorySpeed(uint8 InCategory, float InSpeed)
{
	ptlib::EmitterManager::Get().SetCategorySpeed(InCategory, InSpeed);
}

ptlib::bin::FxHeader* ptlib::ParticleManager::SearchEfb(void* InBinData, uint32 InSize)
{
	ptlib::bin::FxHeader* BinHeader = mm::Cast<ptlib::bin::FxHeader>(InBinData);

	return ptlib::EmitterManager::Get().Search(BinHeader->Name, BinHeader, nullptr);
}

void ptlib::ParticleManager::ParseEfb(void* InBinData, uint32 InSize)
{
	ptlib::bin::FxHeader* BinHeader = mm::Cast<ptlib::bin::FxHeader>(InBinData);

	if (not BinHeader)
	{
		return;
	}

	if (BinHeader->Magic != ptlib::bin::EFB_MAGIC)
	{
		return;
	}

	if (BinHeader->FileType == ptlib::bin::FxFileType_EffectPack)
	{
		ptlib::bin::FxHeader* ChildBinHeader = BinHeader;

		while (ChildBinHeader->NextOffset)
		{
			ChildBinHeader = mm::Mem::Offset<ptlib::bin::FxHeader>(ChildBinHeader, ChildBinHeader->NextOffset);

			ParseEfb(ChildBinHeader, BinHeader);
		}
	}
	else
	{
		ParseEfb(BinHeader, nullptr);
	}
}

void ptlib::ParticleManager::ParseEfb(ptlib::bin::FxHeader* InBinHeader, ptlib::bin::FxHeader* InBinPackHeader)
{
	if (InBinHeader->Magic != ptlib::bin::EFB_MAGIC)
	{
		mm::Log::Debug("ParticleManager", "corrupted data %10x-", InBinHeader);

		return;
	}

	switch (InBinHeader->FileType)
	{
		case ptlib::bin::FxFileType_Effect:
		{
			InBinHeader->PackHeader = InBinPackHeader;

			ptlib::EmitterManager::Get().Link(InBinHeader);

			ParseEfbEffect(InBinHeader);

			break;
		}
		case ptlib::bin::FxFileType_TexturePack:
		{
			ParseEfbTexturePack(InBinHeader);

			break;
		}
		case ptlib::bin::FxFileType_ModelPack:
		{
			ParseEfbModelPack(InBinHeader);

			break;
		}
		default:
		{
			mm::Log::Fatal("ParticleManager", "illegal EFB format:%04x", InBinHeader->FileType);

			break;
		}
	}
}

void ptlib::ParticleManager::ParseEfbEffect(ptlib::bin::FxHeader* InBinHeader)
{
	ptlib::bin::EmitterGroup* BinEmitterGroup = InBinHeader->EmitterGroups;

	while (BinEmitterGroup->ArgOffset)
	{
		ptlib::bin::EmitterArg* BinEmitterArg = mm::Mem::Offset<ptlib::bin::EmitterArg>(BinEmitterGroup, BinEmitterGroup->ArgOffset);

		if (BinEmitterArg->LoadState != ptlib::bin::EmitterLoadState_Loaded)
		{
			if (BinEmitterArg->Type != ptlib::bin::EmitterType_Light and (BinEmitterArg->Flags & ptlib::bin::EmitterArgFlag_SoftTypeMask) == 0)
			{
				BinEmitterArg->Params[EM_PARAM_P_SOFT_DEPTH_SCALE] = 0.0f;
			}

			if (BinEmitterArg->ResourceCount)
			{
				ptlib::bin::EmitterArgRes* BinResourceData = mm::PtrCast<ptlib::bin::EmitterArgRes>(&BinEmitterArg->DataStart[BinEmitterArg->ResourcesOffset]);

				for (uint32 i = 0; i < ptlib::bin::EMITTER_RESOURCE_MAX; ++i)
				{
					if (BinEmitterArg->Type == ptlib::bin::EmitterType_Model)
					{
						if (BinEmitterArg->LoadState != ptlib::bin::EmitterLoadState_Freed)
						{
							if (BinResourceData[i].Data != mm::BitCast<void*>(UINT64_MAX))
							{
								BinResourceData[0].Data = ParseEfbModel(BinResourceData[i].Key, InBinHeader);

								if (i > 0)
								{
									BinResourceData[i].Data = nullptr;
								}
							}
							else
							{
								BinResourceData[i].Data = nullptr;
							}
						}
					}
					else if (BinEmitterArg->Type != ptlib::bin::EmitterType_Light and InBinHeader->Version >= 0x10000)
					{
						if (BinResourceData[i].Data != mm::BitCast<void*>(UINT64_MAX))
						{
							ParseEfbTexture(BinResourceData[i].Key, InBinHeader, InBinHeader->PackHeader, false);
						}
					}
				}
			}

			BinEmitterArg->LoadState = ptlib::bin::EmitterLoadState_Loaded;
		}

		BinEmitterGroup++;
	}
}

void ptlib::ParticleManager::ParseEfbTexturePack(ptlib::bin::FxHeader* InBinHeader)
{
	ptlib::RenderManager& RenderManager = ptlib::RenderManager::Get();
	ptlib::bin::TextureData* BinTextureData = mm::Mem::Offset<ptlib::bin::TextureData>(InBinHeader, InBinHeader->DataOffset);

	for (uint32 i = 0; i < BinTextureData->Count; ++i)
	{
		ptlib::bin::Texture* BinTexture = &BinTextureData->Textures[i];
		const void* Data = mm::Mem::Offset(BinTextureData, BinTexture->DataOffset);

		RenderManager.CreateTexture(BinTexture->Key, Data, BinTexture->DataSize, BinTexture->Swizzle, true, InBinHeader, nullptr);
	}
}

void ptlib::ParticleManager::ParseEfbModelPack(ptlib::bin::FxHeader* InBinHeader)
{
	BinModelData = mm::Mem::Offset<ptlib::bin::ModelData>(InBinHeader, InBinHeader->DataOffset);
}

void ptlib::ParticleManager::FreeEfbEffect(void* InBinData)
{
	ptlib::bin::FxHeader* BinHeader = mm::Cast<ptlib::bin::FxHeader>(InBinData);

	if (not BinHeader)
	{
		return;
	}

	ptlib::EmitterManager::Get().Free(BinHeader, false);
}

void ptlib::ParticleManager::FreeEfbPack(void* InBinData)
{
	ptlib::bin::FxHeader* BinHeader = mm::Cast<ptlib::bin::FxHeader>(InBinData);

	if (not BinHeader)
	{
		return;
	}

	ptlib::EmitterManager::Get().FreePack(BinHeader);
}

void ptlib::ParticleManager::FreeAll()
{
	ptlib::EmitterManager::Get().FreeAll();
}

ml::DrMdoCtlObj* ptlib::ParticleManager::CreateModel(const void* InBinData, uint8 InViewIndex, uint8 InPriority)
{
	ml::DrMdoCtlObj* Model = GetGroupModel(InViewIndex)->CreateInstantModel(InBinData, nullptr, InPriority);

	Model->SetWorldMatrix(mm::Mat44::Identity);
	Model->SetDisp(true);
	Model->SetOcclusionQuery(false);

	return Model;
}

void ptlib::ParticleManager::DestroyModel(ml::DrMdoCtlObj* InModel)
{
	InModel->SetDisp(false);
	InModel->Release();
}

ml::DrLightObj* ptlib::ParticleManager::CreateLight(uint8 InViewIndex, bool bInSpot)
{
	if (bInSpot)
	{
		return ml::DrManager::Get().GetLightManager(InViewIndex).CreateInstantSpotLight();
	}
	else
	{
		return ml::DrManager::Get().GetLightManager(InViewIndex).CreateInstantPointLight();
	}
}

void ptlib::ParticleManager::DestroyLight(ml::DrLightObj* InLight, uint8 InViewIndex, bool bInSpot)
{
	if (bInSpot)
	{
		ml::DrManager::Get().GetLightManager(InViewIndex).ReleaseInstantSpotLight(mm::BaseCast<ml::DrLightObjSpot>(InLight));
	}
	else
	{
		ml::DrManager::Get().GetLightManager(InViewIndex).ReleaseInstantPointLight(mm::BaseCast<ml::DrLightObjPoint>(InLight));
	}
}

ptlib::MaterialTexture* ptlib::ParticleManager::ParseEfbTexture(uint32 InKey, ptlib::bin::FxHeader* InBinHeader, ptlib::bin::FxHeader* InBinPackHeader, bool bInGlobal)
{
	if (InKey <= ptlib::TEXTURE_KEY_MAX)
	{
		if (not InBinHeader->DataOffset)
		{
			return nullptr;
		}

		ptlib::bin::TextureData* BinTextureData = mm::Mem::Offset<ptlib::bin::TextureData>(InBinHeader, InBinHeader->DataOffset);

		if (InKey >= BinTextureData->Count)
		{
			return nullptr;
		}

		ptlib::bin::Texture* BinTexture = &BinTextureData->Textures[InKey];
		const void* Data = mm::Mem::Offset(BinTextureData, BinTexture->DataOffset);

		return ptlib::RenderManager::Get().CreateTexture(BinTexture->Key, Data, BinTexture->DataSize, BinTexture->Swizzle, bInGlobal, InBinHeader, InBinPackHeader);
	}
	else
	{
		return ptlib::MaterialManager::Get().GetTextureByKey(InKey, nullptr);
	}
}

void* ptlib::ParticleManager::ParseEfbModel(uint32 InKey, ptlib::bin::FxHeader* InBinHeader)
{
	if (InKey <= ptlib::TEXTURE_KEY_MAX)
	{
		ptlib::bin::ModelData* BinModelData = mm::Mem::Offset<ptlib::bin::ModelData>(InBinHeader, InBinHeader->DataOffset);

		if (InKey >= BinModelData->Count)
		{
			return nullptr;
		}

		ptlib::bin::Model* BinModel = &BinModelData->Models[InKey];
		void* Data = mm::Mem::Offset(BinModelData, BinModel->DataOffset);

		return Data;
	}
	else
	{
		if (not BinModelData)
		{
			return nullptr;
		}

		for (uint32 i = 0; i < BinModelData->Count; ++i)
		{
			ptlib::bin::Model* BinModel = &BinModelData->Models[i];

			if (BinModel->Key == InKey)
			{
				void* Data = mm::Mem::Offset(BinModelData, BinModel->DataOffset);

				return Data;
			}
		}
	}

	return nullptr;
}

void ptlib::ParticleManager::CreateEmitter(uint32 InKey, ptlib::bin::FxHeader* InBinHeader, const ptlib::EmitterParams* InParams)
{
	MM_ASSERT(InKey);

	ptlib::EmitterManager& EmitterManager = ptlib::EmitterManager::Get();

	if (not EmitterManager.Search(nullptr, InBinHeader, nullptr))
	{
		mm::Log::Error("ParticleManager", "create miss");

		return;
	}

	ptlib::bin::EmitterGroup* BinEmitterGroup = InBinHeader->EmitterGroups;

	while (BinEmitterGroup->ArgOffset)
	{
		if (BinEmitterGroup->ParentGroupOffset == -1)
		{
			ptlib::bin::EmitterArg* BinEmitterArg = mm::Mem::Offset<ptlib::bin::EmitterArg>(BinEmitterGroup, BinEmitterGroup->ArgOffset);

			EmitterManager.CreateEmitter(InBinHeader, BinEmitterGroup, InKey, nullptr, 0, InParams, 1.0f, true);

			if (mm::OneOf(BinEmitterArg->Type, ptlib::bin::EmitterType_Trail, ptlib::bin::EmitterType_WeaponTrail))
			{
				for (uint32 i = 1; i < BinEmitterArg->EmitBatchCount; ++i)
				{
					EmitterManager.CreateEmitter(InBinHeader, BinEmitterGroup, InKey, nullptr, i, InParams, 1.0f, true);
				}
			}
		}

		BinEmitterGroup++;
	}
}

void ptlib::ParticleManager::DestroyEmitter(uint32 InKey, uint32 InDeadHint)
{
	ptlib::EmitterManager::Get().DestroyEmitter(InKey, InDeadHint);
}

void ptlib::ParticleManager::DestroyCaster(ptlib::ICasterCallback* InCallback, uint32 InDeadHint)
{
	ptlib::EmitterManager::Get().DestroyCaster(InCallback, InDeadHint);
}

void ptlib::ParticleManager::SetEmitterCaster(uint32 InKey, ptlib::ICasterCallback* InCallback, const char* InDefaultPointName, float InScale)
{
	ptlib::EmitterManager::Get().SetEmitterCaster(InKey, InCallback, InDefaultPointName, InScale);
}

void ptlib::ParticleManager::SetEmitterParams(uint32 InKey, const ptlib::EmitterParams& InParams)
{
	ptlib::EmitterManager::Get().SetEmitterParams(InKey, InParams);
}

void ptlib::ParticleManager::SetEmitterMatrix(uint32 InKey, const mm::Mat44& InMatrix)
{
	ptlib::EmitterManager::Get().SetEmitterMatrix(InKey, InMatrix);
}

void ptlib::ParticleManager::SetEmitterPosition(uint32 InKey, const mm::Vec3& InPosition)
{
	ptlib::EmitterManager::Get().SetEmitterPosition(InKey, InPosition);
}

void ptlib::ParticleManager::SetEmitterScale(uint32 InKey, float InScale)
{
	ptlib::EmitterManager::Get().SetEmitterScale(InKey, InScale);
}

void ptlib::ParticleManager::SetEmitterViewIndex(uint32 InKey, uint8 InViewIndex)
{
	ptlib::EmitterManager::Get().SetEmitterViewIndex(InKey, InViewIndex);
}

void ptlib::ParticleManager::SetEmitterDisp(uint32 InKey, bool bInEnable)
{
	ptlib::EmitterManager::Get().SetEmitterDisp(InKey, bInEnable);
}

void ptlib::ParticleManager::SetEmitterColor(uint32 InKey, const mm::Col4& InColor)
{
	ptlib::EmitterManager::Get().SetEmitterColor(InKey, InColor);
}

void ptlib::ParticleManager::SetEmitterAlpha(uint32 InKey, float InAlpha)
{
	ptlib::EmitterManager::Get().SetEmitterAlpha(InKey, InAlpha);
}

void ptlib::ParticleManager::SetEmitterSpeed(uint32 InKey, float InSpeed)
{
	ptlib::EmitterManager::Get().SetEmitterSpeed(InKey, InSpeed);
}

void ptlib::ParticleManager::SetEmitterCategory(uint32 InKey, uint8 InCategory)
{
	ptlib::EmitterManager::Get().SetEmitterCategory(InKey, InCategory);
}

void ptlib::ParticleManager::SetEmitterSkip(uint32 InKey, uint32 InFrame)
{
	ptlib::EmitterManager::Get().SetEmitterSkip(InKey, InFrame);
}

bool ptlib::ParticleManager::TestLineGround(mm::Vec3& OutPosition, mm::Vec3& OutNormal, const mm::Vec3& InLineStart, const mm::Vec3& InLineEnd)
{
	if (bCollisionDisable)
	{
		return false;
	}

	idcoli::Query Query;

	Query.SetTestResultOne();
	Query.SetTestChar(false);
	Query.SetTestGrand(true);
	Query.SetTestGrandChar(true);

	if (not Query.TestLine(InLineStart, InLineEnd))
	{
		return false;
	}

	OutPosition = Query.GetHit().Position;
	OutNormal = Query.GetHit().Normal;

	return true;
}

bool ptlib::ParticleManager::TestLineGroundColor(mm::Col4& OutColor, const mm::Vec3& InLineStart, const mm::Vec3& InLineEnd)
{
	if (bCollisionDisable)
	{
		return false;
	}

	idcoli::Query Query;

	Query.SetTestResultOne();
	Query.SetTestChar(false);
	Query.SetTestGrand(true);
	Query.SetTestGrandChar(true);

	if (not Query.TestLine(InLineStart, InLineEnd))
	{
		return false;
	}

	if (const idcoli::Material* Material = Query.GetHit().Material)
	{
		OutColor = mm::Col4(mm::Col4b(Material->Color));
	}
	else
	{
		OutColor = mm::Col4::White;
	}

	return true;
}

void ptlib::ParticleManager::AddEmitterAlive(uint32 InKey, const char* InName, uint32 InDeadType)
{
	ptlib::EmitterAliveInfo& AliveInfo = EmitterAlive.Add();

	AliveInfo.Key = InKey;
	AliveInfo.Name = InName;
	AliveInfo.DeadType = InDeadType;
}

bool ptlib::ParticleManager::IsEmitterAlive(uint32 InKey) const
{
	return EmitterAlive.ContainsWhere([InKey](const ptlib::EmitterAliveInfo& IterAliveInfo)
	{
		return IterAliveInfo.Key == InKey;
	});
}

uint32 ptlib::ParticleManager::GetDeadType(uint32 InKey) const
{
	for (const ptlib::EmitterAliveInfo& AliveInfo : EmitterAlive)
	{
		if (AliveInfo.Key == InKey)
		{
			return AliveInfo.DeadType;
		}
	}

	return NO_INDEX;
}

uint32 ptlib::ParticleManager::GetCreateKey()
{
	uint32 Key = KeyCounter.Next();

	ptlib::EmitterAliveInfo& AliveInfo = EmitterAlive.Add();

	AliveInfo.Key = Key;

	return Key;
}

ml::DrMdoCtlGrp* ptlib::ParticleManager::GetGroupModel(uint8 InViewIndex) const
{
	return GroupModels[InViewIndex];
}

ptlib::CameraParams& ptlib::ParticleManager::GetCameraParams()
{
	return CameraParams;
}

bool ptlib::ParticleManager::IsPause() const
{
	return bPause;
}

bool ptlib::ParticleManager::IsCollisionDisabled() const
{
	return bCollisionDisable;
}
