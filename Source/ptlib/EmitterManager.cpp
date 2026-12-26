#include "EmitterManager.h"

#include "Binary.h"
#include "Emitter.h"
#include "ForceManager.h"
#include "MaterialManager.h"
#include "ParticleManager.h"
#include "RenderManager.h"
#include "RenderStreamEmitter.h"
#include "RenderStreamKizuna.h"

#include "mm/InlineString.h"
#include "mm/PackedBufferBuilder.h"

ptlib::EmitterManager* ptlib::EmitterManager::Create()
{
	ptlib::EmitterManager* EmitterManager = mm::New<ptlib::EmitterManager>(MM_TAG_ALLOC(ptlib::Mem_System));

	EmitterManager->Initialize();

	return EmitterManager;
}

void ptlib::EmitterManager::Destroy()
{
	mm::Delete(ptlib::Mem_System, This);
}

ptlib::EmitterManager::EmitterManager()
{
}

ptlib::EmitterManager::~EmitterManager()
{
	while (not This->ActiveEmitters.IsEmpty())
	{
		This->ActiveEmitters.GetHead()->Finalize();
	}

	while (not ActiveEmitterData.IsEmpty())
	{
		ptlib::bin::FxHeader* BinHeader = ActiveEmitterData.GetHead()->BinHeader;

		if (BinHeader->PackHeader)
		{
			FreePack(BinHeader->PackHeader);
		}
		else
		{
			Free(BinHeader, true);
		}
	}

	mm::DestructN(This->EmitterStreams, ptlib::EMITTER_MAX);
	mm::DestructN(This->KizunaStreams, ptlib::KIZUNA_MAX);

	MM_ASSERT(This->FreeEmitters.GetSize() == ptlib::EMITTER_MAX);
	MM_ASSERT(This->FreeParticles.GetSize() == ptlib::PARTICLE_MAX);

	mm::Free(ptlib::Mem_System, This->WorkBuffer);
}

void ptlib::EmitterManager::Initialize()
{
	mm::PackedBufferBuilder BufferBuilder;

	BufferBuilder.Reserve<ptlib::EmitterData>(ptlib::EMITTER_MAX);
	BufferBuilder.Reserve<ptlib::EmitterCaster>(ptlib::EMITTER_MAX);
	BufferBuilder.Reserve<ptlib::ParticleExt>(ptlib::PARTICLE_MAX);
	BufferBuilder.Reserve<ptlib::Particle>(ptlib::PARTICLE_MAX);
	BufferBuilder.Reserve<ptlib::RenderStreamEmitter>(ptlib::EMITTER_MAX);
	BufferBuilder.Reserve<ptlib::Emitter>(ptlib::EMITTER_MAX);
	BufferBuilder.Reserve<ptlib::RenderStreamKizuna>(ptlib::KIZUNA_MAX);
	BufferBuilder.Reserve<ptlib::KizunaLink>(ptlib::KIZUNA_MAX);
	BufferBuilder.Reserve<ptlib::KizunaLinkParams>(ptlib::KIZUNA_MAX);

	WorkBuffer = BufferBuilder.Allocate(MM_TAG_ALLOC(ptlib::Mem_System));

	BufferBuilder.AddManyFunc<ptlib::EmitterData>(ptlib::EMITTER_MAX, [this](ptlib::EmitterData* InItem, uint16)
	{
		FreeEmitterData.Add(InItem);
	});

	ptlib::EmitterCaster* CasterBuffer = BufferBuilder.AddMany<ptlib::EmitterCaster>(ptlib::EMITTER_MAX);
	ptlib::ParticleExt* ParticleExtBuffer = BufferBuilder.AddMany<ptlib::ParticleExt>(ptlib::PARTICLE_MAX);

	BufferBuilder.AddManyFunc<ptlib::Particle>(ptlib::PARTICLE_MAX, [this, ParticleExtBuffer](ptlib::Particle* InParticle, uint16 InIndex)
	{
		InParticle->AllocIndex = InIndex;
		InParticle->Ext = &ParticleExtBuffer[InIndex];

		FreeParticles.Add(InParticle);
	});

	EmitterStreams = BufferBuilder.AddMany<ptlib::RenderStreamEmitter>(ptlib::EMITTER_MAX);

	BufferBuilder.AddManyFunc<ptlib::Emitter>(ptlib::EMITTER_MAX, [this, CasterBuffer](ptlib::Emitter* InEmitter, uint16 InIndex)
	{
		InEmitter->AllocIndex = InIndex;
		InEmitter->Caster = &CasterBuffer[InIndex];
		InEmitter->RenderStream = &EmitterStreams[InIndex];

		FreeEmitters.Add(InEmitter);
	});

	KizunaStreams = BufferBuilder.AddMany<ptlib::RenderStreamKizuna>(ptlib::KIZUNA_MAX);
	KizunaLinks = BufferBuilder.AddManyFunc<ptlib::KizunaLink>(ptlib::KIZUNA_MAX, [this](ptlib::KizunaLink* InEmitter, uint16 InIndex)
	{
		InEmitter->RenderStream = &KizunaStreams[InIndex];
	});
	PendingKizunaLinkParams = BufferBuilder.AddMany<ptlib::KizunaLinkParams>(ptlib::KIZUNA_MAX);
}

void ptlib::EmitterManager::Update(uint32 InKey, float InDeltaFrame, bool bInSkip)
{
	mm::InlineVector<ptlib::Emitter*, ptlib::EMITTER_MAX> EmittersToUpdate;
	mm::InlineVector<ptlib::Emitter*, ptlib::EMITTER_MAX> EmittersToFree;

	UpdateEmitterList(EmittersToUpdate, EmittersToFree, ptlib::ParticleManager::Get().GetCameraParams(), InKey, InDeltaFrame, bInSkip);

	for (ptlib::Emitter* Emitter : EmittersToFree)
	{
		Emitter->Finalize();
	}

	for (ptlib::Emitter* Emitter : EmittersToUpdate)
	{
		Emitter->Update(InDeltaFrame);
	}

	if (not InKey)
	{
		ptlib::ForceManager& ForceManager = ptlib::ForceManager::Get();

		ForceManager.Update(InDeltaFrame);

		if (ForceManager.IsActive())
		{
			for (ptlib::Emitter* Emitter : EmittersToUpdate)
			{
				if (Emitter->ViewIndex == 0 and Emitter->IsRenderCheck())
				{
					for (ptlib::Particle* Particle : Emitter->Particles)
					{
						ForceManager.MoveForce(Particle, InDeltaFrame);
					}
				}
			}
		}
	}
}

void ptlib::EmitterManager::UpdateEmitterList(mm::InlineVector<ptlib::Emitter*, ptlib::EMITTER_MAX>& OutEmittersToUpdate, mm::InlineVector<ptlib::Emitter*, ptlib::EMITTER_MAX>& OutEmittersToFree, const ptlib::CameraParams& InCameraParams, uint32 InKey, float InDeltaFrame, bool bInSkip)
{
	for (ptlib::Emitter* Emitter : ActiveEmitters)
	{
		if (not bInSkip and Emitter->ViewIndex != InCameraParams.ViewIndex)
		{
			continue;
		}

		if (Emitter->Flags.Test(ptlib::EmitterFlag_Free))
		{
			OutEmittersToFree.Add(Emitter);
		}
		else if (Emitter->Key and (not InKey or Emitter->Key == InKey))
		{
			if (Emitter->ParentParticle)
			{
				if (Emitter->IsValidParentParticle())
				{
					if (Emitter->ParentParticle->Params.Life <= 1)
					{
						Emitter->Dead(0);
					}
				}
				else
				{
					Emitter->Dead(0);
				}
			}

			if (Emitter->Flags.Test(ptlib::EmitterFlag_New) or (InDeltaFrame * Emitter->Params.Speed * CategorySpeeds[Emitter->Params.Category]) > 0.0f)
			{
				ptlib::Rand(Emitter->RandSeed);

				OutEmittersToUpdate.Add(Emitter);
			}
		}
	}
}

void ptlib::EmitterManager::UpdateRenderList()
{
	RenderListHead = nullptr;

	ptlib::Emitter* RenderListTail = nullptr;

	for (ptlib::Emitter* Emitter : ActiveEmitters)
	{
		if (Emitter->IsRenderCheck() and Emitter->IsDisp() and Emitter->DrawType != ptlib::EmitterDrawType_None)
		{
			if (RenderListTail)
			{
				RenderListTail->RenderListNext = Emitter;
			}
			else
			{
				RenderListHead = Emitter;
			}

			RenderListTail = Emitter;
		}
	}

	if (RenderListTail)
	{
		RenderListTail->RenderListNext = nullptr;
	}
}

void ptlib::EmitterManager::Tail()
{
	if (not ptlib::ParticleManager::Get().IsPause())
	{
		for (uint32 i = 0; i < ptlib::KIZUNA_MAX; ++i)
		{
			if (PendingKizunaLinkBitmap.Test(i))
			{
				KizunaLinks[i].Params = PendingKizunaLinkParams[i];

				PendingKizunaLinkBitmap.Clear(i);
			}
		}
	}
}

void ptlib::EmitterManager::SetCategorySpeed(uint8 InCategory, float InSpeed)
{
	CategorySpeeds[InCategory] = InSpeed;
}

float ptlib::EmitterManager::GetCategorySpeed(uint8 InCategory) const
{
	return CategorySpeeds[InCategory];
}

void ptlib::EmitterManager::FreeAll()
{
	while (not ActiveEmitters.IsEmpty())
	{
		ActiveEmitters.GetHead()->Finalize();
	}

	while (not ActiveEmitterData.IsEmpty())
	{
		ptlib::bin::FxHeader* BinHeader = ActiveEmitterData.GetHead()->BinHeader;

		if (BinHeader->PackHeader)
		{
			FreePack(BinHeader->PackHeader);
		}
		else
		{
			Free(BinHeader, true);
		}
	}

	ptlib::MaterialManager::Get().FreeAll();
}

void ptlib::EmitterManager::FreePack(ptlib::bin::FxHeader* InBinHeader)
{
	uint32 FreeCount = 0;

	for (ptlib::EmitterData* EmitterData : ActiveEmitterData)
	{
		if (EmitterData->BinHeader->PackHeader == InBinHeader)
		{
			FreeCount++;
		}
	}

	while (FreeCount > 0)
	{
		for (ptlib::EmitterData* EmitterData : ActiveEmitterData)
		{
			if (EmitterData->BinHeader->PackHeader == InBinHeader)
			{
				uint32 PrevCount = ActiveEmitterData.GetSize();

				Free(EmitterData->BinHeader, true);

				uint32 NewCount = ActiveEmitterData.GetSize();

				FreeCount -= (PrevCount - NewCount);

				break;
			}
		}
	}
}

void ptlib::EmitterManager::Free(ptlib::bin::FxHeader* InBinHeader, bool bInUnlink)
{
	mm::InlineVector<ptlib::Emitter*, ptlib::EMITTER_MAX> EmittersToFree;

	for (ptlib::Emitter* Emitter : ActiveEmitters)
	{
		if (Emitter->BinHeader == InBinHeader)
		{
			EmittersToFree.Add(Emitter);
		}
	}

	for (ptlib::Emitter* Emitter : EmittersToFree)
	{
		Emitter->Finalize();
	}

	if (bInUnlink or not InBinHeader->PackHeader)
	{
		FreeResources(InBinHeader);
		Unlink(InBinHeader);
	}
}

void ptlib::EmitterManager::Link(ptlib::bin::FxHeader* InBinHeader)
{
	MM_ASSERT(not FreeEmitterData.IsEmpty());

	ptlib::EmitterData* EmitterData = FreeEmitterData.GetHead();

	FreeEmitterData.Remove(EmitterData);

	EmitterData->BinHeader = InBinHeader;

	ActiveEmitterData.Add(EmitterData);
}

void ptlib::EmitterManager::Unlink(ptlib::bin::FxHeader* InBinHeader)
{
	for (ptlib::EmitterData* EmitterData : ActiveEmitterData)
	{
		if (EmitterData->BinHeader == InBinHeader)
		{
			ActiveEmitterData.Remove(EmitterData);

			EmitterData->BinHeader = nullptr;

			FreeEmitterData.Add(EmitterData);

			break;
		}
	}
}

void ptlib::EmitterManager::FreeResources(ptlib::bin::FxHeader* InBinHeader)
{
	ptlib::bin::EmitterGroup* BinEmitterGroup = InBinHeader->EmitterGroups;

	while (BinEmitterGroup->ArgOffset)
	{
		ptlib::bin::EmitterArg* BinEmitterArg = mm::Mem::Offset<ptlib::bin::EmitterArg>(BinEmitterGroup, BinEmitterGroup->ArgOffset);

		if (BinEmitterArg->LoadState == ptlib::bin::EmitterLoadState_Loaded)
		{
			BinEmitterArg->LoadState = ptlib::bin::EmitterLoadState_Freed;
		}

		if (BinEmitterArg->ResourceCount)
		{
			ptlib::bin::EmitterArgRes* BinResourceData = mm::PtrCast<ptlib::bin::EmitterArgRes>(&BinEmitterArg->DataStart[BinEmitterArg->ResourcesOffset]);

			for (uint32 i = 1; i < ptlib::bin::EMITTER_RESOURCE_MAX; ++i)
			{
				if (not mm::OneOf(BinEmitterArg->Type, ptlib::bin::EmitterType_Model, ptlib::bin::EmitterType_Light) and InBinHeader->Version >= 0x10000)
				{
					if (BinResourceData[i].Data != mm::BitCast<void*>(UINT64_MAX))
					{
						uint32 Key = BinResourceData[i].Key;

						if (Key <= ptlib::TEXTURE_KEY_MAX)
						{
							if (InBinHeader->DataOffset)
							{
								ptlib::bin::TextureData* BinTextureData = mm::Mem::Offset<ptlib::bin::TextureData>(InBinHeader, InBinHeader->DataOffset);

								if (Key < BinTextureData->Count)
								{
									Key = BinTextureData->Textures[Key].Key;
								}
							}
						}

						ptlib::RenderManager::Get().FreeTexture(Key, InBinHeader->PackHeader);
					}
				}
			}
		}

		BinEmitterGroup++;
	}
}

ptlib::bin::FxHeader* ptlib::EmitterManager::Search(const char* InName, ptlib::bin::FxHeader* InBinHeader, ptlib::bin::FxHeader* InBinPackHeader)
{
	if (InBinHeader)
	{
		for (ptlib::EmitterData* EmitterData : ActiveEmitterData)
		{
			if (EmitterData->BinHeader == InBinHeader)
			{
				return EmitterData->BinHeader;
			}
		}

		return nullptr;
	}

	mm::Str128 Name = InName;

	Name.Replace('\\', '/');

	if (InBinPackHeader)
	{
		for (ptlib::EmitterData* EmitterData : ActiveEmitterData)
		{
			if (EmitterData->BinHeader->PackHeader == InBinPackHeader
				and EmitterData->BinHeader->NameLength == Name.GetLength()
				and mm::String::Equals(EmitterData->BinHeader->Name, Name, Name.GetLength()))
			{
				return EmitterData->BinHeader;
			}
		}

		return nullptr;
	}

	for (ptlib::EmitterData* EmitterData : ActiveEmitterData)
	{
		if (EmitterData->BinHeader->NameLength == Name.GetLength() and mm::String::Equals(EmitterData->BinHeader->Name, Name, Name.GetLength()))
		{
			return EmitterData->BinHeader;
		}
	}

	return nullptr;
}

ptlib::Emitter* ptlib::EmitterManager::GetFreeEmitter()
{
	return FreeEmitters.PopFront();
}

void ptlib::EmitterManager::AddFreeEmitter(ptlib::Emitter* InEmitter)
{
	InEmitter->ReleaseStream();
	InEmitter->FreeParticles();

	FreeEmitters.Add(InEmitter);
}

ptlib::Particle* ptlib::EmitterManager::GetFreeParticle()
{
	ptlib::Particle* Particle = FreeParticles.PopFront();

	if (Particle)
	{
		Particle->Params = ptlib::ParticleParams();
	}

	return Particle;
}

void ptlib::EmitterManager::AddFreeParticle(ptlib::Particle* InParticle, bool bInFront)
{
	if (bInFront)
	{
		FreeParticles.AddFront(InParticle);
	}
	else
	{
		FreeParticles.Add(InParticle);
	}
}

void ptlib::EmitterManager::RemoveActiveEmitter(ptlib::Emitter* InEmitter)
{
	InEmitter->ReleaseStream();
	InEmitter->FreeParticles();

	ActiveEmitters.Remove(InEmitter);
}

ptlib::Emitter* ptlib::EmitterManager::CreateEmitter(ptlib::bin::FxHeader* InBinHeader, ptlib::bin::EmitterGroup* InBinGroup, uint32 InKey, ptlib::Particle* InParentParticle, uint32 InBatchIndex, const ptlib::EmitterParams* InParams, float InDeltaFrame, bool bInNewFrame)
{
	ptlib::bin::EmitterArg* BinEmitterArg = mm::Mem::Offset<ptlib::bin::EmitterArg>(InBinGroup, InBinGroup->ArgOffset);
	ptlib::Emitter* ParentEmitter = nullptr;

	if (InParentParticle)
	{
		ParentEmitter = InParentParticle->Ext->Emitter;
	}

	ptlib::Emitter* Emitter = GetFreeEmitter();

	MM_ASSERT(Emitter);

	if (not Emitter)
	{
		mm::Log::Fatal("EmitterManager", "not enough emitter[].\n");

		return nullptr;
	}

	ActiveEmitters.Add(Emitter);

	Emitter->ViewIndex = 0;
	Emitter->Params.Speed = 1.0f;
	Emitter->Params.TessLevel = 0;
	Emitter->Params.bCoverMap = false;
	Emitter->Params.Importance = 0;
	Emitter->Params.FadeInStart = -1.0f;
	Emitter->Params.FadeInEnd = -1.0f;
	Emitter->Params.FadeOutStart = -1.0f;
	Emitter->Params.FadeOutEnd = -1.0f;
	Emitter->Params.Category = 0;
	Emitter->Key = InKey;
	Emitter->BinHeader = InBinHeader;
	Emitter->ParentParticle = InParentParticle;

	if (InParentParticle)
	{
		Emitter->ParentParticleId = InParentParticle->Id;
	}
	else
	{
		Emitter->ParentParticleId = NO_INDEX;
	}

	Emitter->Delay = InBinGroup->Delay;
	Emitter->Priority = InBinGroup->Priority;
	Emitter->Order = InBinGroup->Order;
	Emitter->BinArg = BinEmitterArg;
	Emitter->Life = InBinGroup->Life;
	Emitter->WeaponTrailFrameStart = 0;
	Emitter->Params.Colors = nullptr;
	Emitter->Params.Color = mm::Col4::White;

	if (not InParentParticle and (BinEmitterArg->Flags & ptlib::bin::EmitterArgFlag_OcclusionQuery))
	{
		Emitter->SetOcclusionQuery(3.0f);
	}

	if (InParams)
	{
		Emitter->SetParams(*InParams);
	}
	else
	{
		Emitter->Params.Matrix = mm::Mat44::Identity;
		Emitter->Params.WeaponTrailTime = 0.0f;
		Emitter->Params.WeaponTrailScale = 0.0f;
		Emitter->Params.Scale = 1.0f;
		Emitter->Params.Priority = 0;

		if (InParentParticle)
		{
			Emitter->SetParams(ParentEmitter->Params);
		}
		else
		{
			Emitter->Params.Speed = 1.0f;
			Emitter->Params.BurstInterval = 0;
			Emitter->Params.bDisp = true;
			Emitter->Params.SoftMode = NO_INDEX;
		}
	}

	Emitter->Caster->Callback = nullptr;
	Emitter->Caster->PointName.Clear();
	Emitter->Caster->AxisMatrix = mm::Mat44::Identity;
	Emitter->Caster->LastEmitPosition = mm::Vec3::Zero;
	Emitter->Caster->Scale = 1.0f;
	Emitter->Caster->Rotation = mm::Quat::Identity;

	Emitter->DrawType = ptlib::EmitterDrawType(-1);
	Emitter->FieldType = ptlib::EmitterFieldType_None;
	Emitter->Flags.Clear();
	Emitter->Flags.Set(ptlib::EmitterFlag_New);
	Emitter->BatchIndex = InBatchIndex;

	if (BinEmitterArg->ColorIndex > 0 and BinEmitterArg->ColorIndex < ptlib::COLOR_INDEX_MAX)
	{
		Emitter->ColorIndex = BinEmitterArg->ColorIndex;
	}
	else
	{
		Emitter->ColorIndex = 0;
	}

	Emitter->FadeCounter = 0;
	Emitter->FadeDuration = 0;
	Emitter->bDead = false;
	Emitter->BurstDelay = 0.0f;
	Emitter->TrailHeadParticle = nullptr;
	Emitter->AnimationTime = 0.0f;
	Emitter->RandSeed = BinEmitterArg->RandSeed;

	if (Emitter->RandSeed == UINT32_MAX)
	{
		Emitter->RandSeed = ptlib::Rand(RandSeed) ^ mm::BitCast<uint32>(Emitter);
	}

	ptlib::bin::EmitterArgRes* BinResourceData = mm::PtrCast<ptlib::bin::EmitterArgRes>(&BinEmitterArg->DataStart[BinEmitterArg->ResourcesOffset]);

	for (uint32 i = 0; i < ptlib::bin::EMITTER_RESOURCE_MAX; ++i)
	{
		Emitter->Resources[i] = BinResourceData[i].Data;
	}

	if (not mm::OneOf(BinEmitterArg->Type, ptlib::bin::EmitterType_Model, ptlib::bin::EmitterType_Light) and InBinHeader->Version >= 0x10000)
	{
		Emitter->Resources[0] = nullptr;

		for (uint32 i = 1; i < ptlib::bin::EMITTER_RESOURCE_MAX; ++i)
		{
			if (BinResourceData[i].Data != mm::BitCast<void*>(UINT64_MAX))
			{
				uint32 Key = BinResourceData[i].Key;

				if (Key <= ptlib::TEXTURE_KEY_MAX)
				{
					if (InBinHeader->DataOffset)
					{
						ptlib::bin::TextureData* BinTextureData = mm::Mem::Offset<ptlib::bin::TextureData>(InBinHeader, InBinHeader->DataOffset);

						if (Key < BinTextureData->Count)
						{
							Key = BinTextureData->Textures[Key].Key;
						}
					}
				}

				Emitter->Resources[i] = ptlib::MaterialManager::Get().GetTextureByKey(Key, InBinHeader->PackHeader);
			}
			else
			{
				Emitter->Resources[i] = nullptr;
			}
		}
	}

	Emitter->FieldRange.Y = 0.0f;
	Emitter->FieldHeightOffset = 0.0f;

	if (BinEmitterArg->Params[EM_PARAM_P_FLD_HEIGHT] > 0.0f)
	{
		float DepthMin = Emitter->GetFadeInStart();
		float DepthMax = Emitter->GetFadeOutEnd();

		Emitter->FieldRange.X = BinEmitterArg->StartSize.x;
		Emitter->FieldRange.Y = BinEmitterArg->Params[EM_PARAM_P_FLD_HEIGHT];
		Emitter->FieldRange.Z = DepthMax - DepthMin;
		Emitter->FieldHeightOffset = BinEmitterArg->Params[EM_PARAM_P_FLD_OFFSET];

		if (BinEmitterArg->StartAxisType == ptlib::bin::AxisType_Ground)
		{
			Emitter->GroundAngle = mm::Vec2(10.0f, 0.0f);
		}
		else if (BinEmitterArg->StartAxisType != ptlib::bin::AxisType_GroundBillboard)
		{
			Emitter->FieldType = ptlib::EmitterFieldType_Camera;
			Emitter->FieldDepthOffset = (DepthMin + DepthMax) * -0.5f;
		}
	}

	if (BinEmitterArg->SpeedDataOffset)
	{
		Emitter->BinSpeedData = mm::PtrCast<ptlib::bin::EmitterSpeedData>(&BinEmitterArg->DataStart[BinEmitterArg->SpeedDataOffset]);
	}
	else
	{
		Emitter->BinSpeedData = nullptr;
	}

	if (BinEmitterArg->GravityDataOffset)
	{
		Emitter->BinGravityData = mm::PtrCast<ptlib::bin::EmitterGravityData>(&BinEmitterArg->DataStart[BinEmitterArg->GravityDataOffset]);
	}
	else
	{
		Emitter->BinGravityData = nullptr;
	}

	if (BinEmitterArg->NewtonDataOffset)
	{
		Emitter->BinNewtonData = mm::PtrCast<ptlib::bin::EmitterNewtonData>(&BinEmitterArg->DataStart[BinEmitterArg->NewtonDataOffset]);
	}
	else
	{
		Emitter->BinNewtonData = nullptr;
	}

	if (BinEmitterArg->WindDataOffset)
	{
		Emitter->BinWindData = mm::PtrCast<ptlib::bin::EmitterWindData>(&BinEmitterArg->DataStart[BinEmitterArg->WindDataOffset]);
	}
	else
	{
		Emitter->BinWindData = nullptr;
	}

	if (BinEmitterArg->NoiseDataOffset)
	{
		Emitter->BinNoiseData = mm::PtrCast<ptlib::bin::EmitterNoiseData>(&BinEmitterArg->DataStart[BinEmitterArg->NoiseDataOffset]);
	}
	else
	{
		Emitter->BinNoiseData = nullptr;
	}

	if (BinEmitterArg->VortexDataOffset)
	{
		Emitter->BinVortexData = mm::PtrCast<ptlib::bin::EmitterVortexData>(&BinEmitterArg->DataStart[BinEmitterArg->VortexDataOffset]);
	}
	else
	{
		Emitter->BinVortexData = nullptr;
	}

	Emitter->SpeedAnimRandStream = ptlib::AnimRandomStream();
	Emitter->ScaleAnimRandStream = ptlib::AnimRandomStream();
	Emitter->ColorAnimRandStream = ptlib::AnimRandomStream();
	Emitter->AlphaAnimRandStream = ptlib::AnimRandomStream();

	Emitter->StartAnimLoopTime = 0;
	Emitter->GoalAnimLoopTime = 0;
	Emitter->BurstAnimLoopTime = 0;
	Emitter->SpeedAnimLoopTime = 0;
	Emitter->ScaleAnimLoopTime = 0;
	Emitter->ColorAnimLoopTime = 0;
	Emitter->AlphaAnimLoopTime = 0;

	if (InParentParticle)
	{
		if (ParentEmitter->BinArg->FollowRotationType == ptlib::bin::FollowType_Parent and BinEmitterArg->FollowRotationType == ptlib::bin::FollowType_None)
		{
			mm::Mat44::SetRotationInline(Emitter->Params.Matrix, ParentEmitter->Params.Matrix);
			mm::Mat44::SetTranslationInline(Emitter->Params.Matrix, mm::Vec3::Zero);
		}

		Emitter->Params.Scale = ParentEmitter->Params.Scale;
		Emitter->Params.WeaponTrailTime = ParentEmitter->Params.WeaponTrailTime;
		Emitter->Params.WeaponTrailScale = ParentEmitter->Params.WeaponTrailScale;
		Emitter->FadeType = ParentEmitter->FadeType;
		Emitter->FadeCounter = ParentEmitter->FadeCounter;
		Emitter->FadeDuration = ParentEmitter->FadeDuration;
		Emitter->ViewIndex = ParentEmitter->ViewIndex;

		uint32 BurstParticleCount;

		if (Emitter->Delay < 1)
		{
			Emitter->UpdateBurst(BurstParticleCount, InDeltaFrame, bInNewFrame);
		}
		else
		{
			Emitter->Delay -= mm::Math::Max(mm::Math::Trunc(InDeltaFrame), 1);

			if (Emitter->Delay < 0)
			{
				Emitter->UpdateBurst(BurstParticleCount, InDeltaFrame + Emitter->Delay, bInNewFrame);

				Emitter->Delay = 0;
			}
		}
	}

	Emitter->SetupDrawType();

	uint32 VertexElementCount = 0;
	bool bSprite = false;

	switch (Emitter->DrawType)
	{
		case ptlib::EmitterDrawType_Sprite:
		{
			static uint32 ElementCountMap[] =
			{
				0, 36, 32, 32, 32, 32, 32, 32, 32, 36, 40, 36, 36, 32, 36, 40,
			};

			VertexElementCount = ElementCountMap[Emitter->VariationType];
			bSprite = true;

			break;
		}
		case ptlib::EmitterDrawType_Strip:
		case ptlib::EmitterDrawType_String:
		case ptlib::EmitterDrawType_WeaponTrail:
		{
			VertexElementCount = 24;
			bSprite = false;

			break;
		}
	}

	if (VertexElementCount > 0)
	{
		Emitter->RenderStream->Initialize(VertexElementCount, bSprite);
	}

	Emitter->StartAnimCursorPos = Emitter->GetAnimStartPosition(BinEmitterArg->StartAnimOffset);
	Emitter->StartAnimLoopPos = Emitter->GetAnimLoopPosition(BinEmitterArg->StartAnimOffset, 7);
	Emitter->GoalAnimCursorPos = Emitter->GetAnimStartPosition(BinEmitterArg->GoalAnimOffset);
	Emitter->GoalAnimLoopPos = Emitter->GetAnimLoopPosition(BinEmitterArg->GoalAnimOffset, 7);
	Emitter->BurstAnimCursorPos = Emitter->GetAnimStartPosition(BinEmitterArg->BurstAnimOffset);
	Emitter->BurstAnimLoopPos = Emitter->GetAnimLoopPosition(BinEmitterArg->BurstAnimOffset, 2);

	if (Emitter->BinSpeedData)
	{
		if (Emitter->BinSpeedData->BurstAnimOffset)
		{
			Emitter->SpeedAnimLoopPos = Emitter->GetAnimLoopPosition(Emitter->BinSpeedData->BurstAnimOffset, 2);
		}
		else if (Emitter->BinSpeedData->EmitterAnimOffset)
		{
			Emitter->SpeedAnimLoopPos = Emitter->GetAnimLoopPosition(Emitter->BinSpeedData->EmitterAnimOffset, 2);
		}
		else if (Emitter->BinSpeedData->ParticleAnimOffset)
		{
			Emitter->SpeedAnimLoopPos = Emitter->GetAnimLoopPosition(Emitter->BinSpeedData->ParticleAnimOffset, 2);
		}
	}
	else
	{
		Emitter->SpeedAnimLoopPos = nullptr;
	}

	if (BinEmitterArg->ScaleBurstAnimOffset)
	{
		Emitter->ScaleAnimLoopPos = Emitter->GetAnimLoopPosition(BinEmitterArg->ScaleBurstAnimOffset, 6);
	}
	else if (BinEmitterArg->ScaleEmitterAnimOffset)
	{
		Emitter->ScaleAnimLoopPos = Emitter->GetAnimLoopPosition(BinEmitterArg->ScaleEmitterAnimOffset, 6);
	}
	else if (BinEmitterArg->ScaleParticleAnimOffset)
	{
		Emitter->ScaleAnimLoopPos = Emitter->GetAnimLoopPosition(BinEmitterArg->ScaleParticleAnimOffset, 6);
	}
	else
	{
		Emitter->ScaleAnimLoopPos = nullptr;
	}

	Emitter->RotationAnimLoopPos = Emitter->GetAnimLoopPosition(BinEmitterArg->RotationAnimOffset, 6);
	Emitter->PivotAnimLoopPos = Emitter->GetAnimLoopPosition(BinEmitterArg->PivotAnimOffset, 6);
	Emitter->Texture1UvAnimLoopPos = Emitter->GetAnimLoopPosition(BinEmitterArg->Texture1UvAnimOffset, 14);
	Emitter->Texture2UvAnimLoopPos = Emitter->GetAnimLoopPosition(BinEmitterArg->Texture2UvAnimOffset, 10);
	Emitter->Texture3UvAnimLoopPos = Emitter->GetAnimLoopPosition(BinEmitterArg->Texture3UvAnimOffset, 10);
	Emitter->Texture2UserParamAnimLoopPos = Emitter->GetAnimLoopPosition(BinEmitterArg->Texture2UserParamAnimOffset, 4);
	Emitter->Texture3UserParamAnimLoopPos = Emitter->GetAnimLoopPosition(BinEmitterArg->Texture3UserParamAnimOffset, 4);

	if (BinEmitterArg->ColorBurstAnimOffset)
	{
		Emitter->ColorAnimLoopPos = Emitter->GetAnimLoopPosition(BinEmitterArg->ColorBurstAnimOffset, BinEmitterArg->ColorType == ptlib::bin::ColorType_Dual ? 12 : 6);
	}
	else if (BinEmitterArg->ColorEmitterAnimOffset)
	{
		Emitter->ColorAnimLoopPos = Emitter->GetAnimLoopPosition(BinEmitterArg->ColorEmitterAnimOffset, BinEmitterArg->ColorType == ptlib::bin::ColorType_Dual ? 12 : 6);
	}
	else if (BinEmitterArg->ColorParticleAnimOffset)
	{
		Emitter->ColorAnimLoopPos = Emitter->GetAnimLoopPosition(BinEmitterArg->ColorParticleAnimOffset, BinEmitterArg->ColorType == ptlib::bin::ColorType_Dual ? 12 : 6);
	}
	else
	{
		Emitter->ColorAnimLoopPos = nullptr;
	}

	if (BinEmitterArg->AlphaBurstAnimOffset)
	{
		Emitter->AlphaAnimLoopPos = Emitter->GetAnimLoopPosition(BinEmitterArg->AlphaBurstAnimOffset, 2);
	}
	else if (BinEmitterArg->AlphaEmitterAnimOffset)
	{
		Emitter->AlphaAnimLoopPos = Emitter->GetAnimLoopPosition(BinEmitterArg->AlphaEmitterAnimOffset, 2);
	}
	else if (BinEmitterArg->AlphaParticleAnimOffset)
	{
		Emitter->AlphaAnimLoopPos = Emitter->GetAnimLoopPosition(BinEmitterArg->AlphaParticleAnimOffset, 2);
	}
	else
	{
		Emitter->AlphaAnimLoopPos = nullptr;
	}

	return Emitter;
}

void ptlib::EmitterManager::DestroyEmitter(uint32 InKey, uint32 InDeadHint)
{
	for (ptlib::Emitter* Emitter : ActiveEmitters)
	{
		if (Emitter->Key == InKey)
		{
			if (InDeadHint == ptlib::DEAD_HINT_REMOVE)
			{
				Emitter->Free();
			}
			else
			{
				Emitter->Destroy(InDeadHint);
			}
		}
	}
}

void ptlib::EmitterManager::DestroyCaster(ptlib::ICasterCallback* InCallback, uint32 InDeadHint)
{
	for (ptlib::Emitter* Emitter : ActiveEmitters)
	{
		if (Emitter->Caster->Callback == InCallback)
		{
			if (InDeadHint == ptlib::DEAD_HINT_REMOVE)
			{
				Emitter->Free();
			}
			else
			{
				Emitter->Destroy(InDeadHint);
			}
		}
	}
}

void ptlib::EmitterManager::SetEmitterCaster(uint32 InKey, ptlib::ICasterCallback* InCallback, const char* InDefaultPointName, float InScale)
{
	for (ptlib::Emitter* Emitter : ActiveEmitters)
	{
		if (Emitter->Key == InKey and not Emitter->ParentParticle)
		{
			if (InCallback)
			{
				Emitter->Caster->Callback = InCallback;

				if (InDefaultPointName)
				{
					Emitter->Caster->PointName = InDefaultPointName;
				}

				Emitter->Params.Scale = InScale;
			}
			else
			{
				Emitter->Caster->Callback = nullptr;
				Emitter->Caster->PointName.Clear();
			}
		}
	}
}

void ptlib::EmitterManager::SetEmitterParams(uint32 InKey, const ptlib::EmitterParams& InParams)
{
	for (ptlib::Emitter* Emitter : ActiveEmitters)
	{
		if (Emitter->Key == InKey)
		{
			Emitter->SetParams(InParams);
		}
	}
}

void ptlib::EmitterManager::SetEmitterMatrix(uint32 InKey, const mm::Mat44& InMatrix)
{
	for (ptlib::Emitter* Emitter : ActiveEmitters)
	{
		if (Emitter->Key == InKey)
		{
			Emitter->SetMatrix(InMatrix);
		}
	}
}

void ptlib::EmitterManager::SetEmitterPosition(uint32 InKey, const mm::Vec3& InPosition)
{
	for (ptlib::Emitter* Emitter : ActiveEmitters)
	{
		if (Emitter->Key == InKey)
		{
			Emitter->SetPosition(InPosition);
		}
	}
}

void ptlib::EmitterManager::SetEmitterScale(uint32 InKey, float InScale)
{
	for (ptlib::Emitter* Emitter : ActiveEmitters)
	{
		if (Emitter->Key == InKey)
		{
			Emitter->SetScale(InScale);
		}
	}
}

void ptlib::EmitterManager::SetEmitterViewIndex(uint32 InKey, uint8 InViewIndex)
{
	for (ptlib::Emitter* Emitter : ActiveEmitters)
	{
		if (Emitter->Key == InKey)
		{
			Emitter->ViewIndex = InViewIndex;
		}
	}
}

void ptlib::EmitterManager::SetEmitterDisp(uint32 InKey, bool bInEnable)
{
	for (ptlib::Emitter* Emitter : ActiveEmitters)
	{
		if (Emitter->Key == InKey)
		{
			Emitter->Params.bDisp = bInEnable;
		}
	}
}

void ptlib::EmitterManager::SetEmitterColor(uint32 InKey, const mm::Col4& InColor)
{
	for (ptlib::Emitter* Emitter : ActiveEmitters)
	{
		if (Emitter->Key == InKey)
		{
			Emitter->Params.Color = InColor;
		}
	}
}

void ptlib::EmitterManager::SetEmitterAlpha(uint32 InKey, float InAlpha)
{
	for (ptlib::Emitter* Emitter : ActiveEmitters)
	{
		if (Emitter->Key == InKey)
		{
			Emitter->Params.Color.A = InAlpha;
		}
	}
}

void ptlib::EmitterManager::SetEmitterSpeed(uint32 InKey, float InSpeed)
{
	for (ptlib::Emitter* Emitter : ActiveEmitters)
	{
		if (not InKey or Emitter->Key == InKey)
		{
			Emitter->SetSpeed(InSpeed);
		}
	}
}

void ptlib::EmitterManager::SetEmitterCategory(uint32 InKey, uint8 InCategory)
{
	for (ptlib::Emitter* Emitter : ActiveEmitters)
	{
		if (not InKey or Emitter->Key == InKey)
		{
			Emitter->Params.Category = InCategory;
		}
	}
}

void ptlib::EmitterManager::SetEmitterSkip(uint32 InKey, uint32 InFrame)
{
	if (InFrame == 0)
	{
		return;
	}

	for (uint32 i = 0; i < InFrame; ++i)
	{
		Update(InKey, 1.0f, true);
	}
}

void ptlib::EmitterManager::SetKizunaLinkParams(uint32 InIndex, const ptlib::KizunaLinkParams& InParams)
{
	MM_ASSERT(InIndex < ptlib::KIZUNA_MAX);

	PendingKizunaLinkParams[InIndex] = InParams;
	PendingKizunaLinkBitmap.Set(InIndex);
}

const mm::IntrusiveList<ptlib::Emitter>& ptlib::EmitterManager::GetActiveEmitters() const
{
	return ActiveEmitters;
}

ptlib::Emitter* ptlib::EmitterManager::GetRenderListHead() const
{
	return RenderListHead;
}

ptlib::KizunaLink* ptlib::EmitterManager::GetKizunaLinks() const
{
	return KizunaLinks;
}
