#include "EffectManager.h"

#include "BdatManager.h"
#include "EffectCaster.h"
#include "EffectData.h"
#include "EffectKizunaManager.h"
#include "EffectMapManager.h"
#include "EffectPack.h"
#include "EffectPointPack.h"
#include "RenderResource.h"

#include "bdat/Sheet.h"

#include "ml/DrDrawWorkInfo.h"
#include "ml/DrMdoAfterImage.h"
#include "ml/DrMdoParticleMesh.h"
#include "ml/DrMdoVolumeFadeData.h"
#include "ml/Scene.h"
#include "ml/SceneRenderer.h"
#include "ml/WorkCpu.h"

#include "ptlib/ParticleManager.h"

static ptlib::EmitterParams ConvertParams(const fw::EffectParams& InParams)
{
	ptlib::EmitterParams Params;

	Params.Matrix = InParams.Matrix;
	Params.Scale = InParams.Scale;
	Params.Color = InParams.Color;
	Params.Speed = InParams.Speed;
	Params.FadeInStart = InParams.FadeInStart;
	Params.FadeInEnd = InParams.FadeInEnd;
	Params.FadeOutStart = InParams.FadeOutStart;
	Params.FadeOutEnd = InParams.FadeOutEnd;
	Params.OcclusionQueryRadius = InParams.OcclusionQueryRadius;
	Params.bDisp = InParams.bDisp;
	Params.Category = InParams.Category;
	Params.SoftMode = InParams.SoftMode;
	Params.Priority = InParams.Priority;
	Params.BurstInterval = InParams.BurstInterval;
	Params.TessLevel = InParams.TessLevel;
	Params.Importance = InParams.Importance;
	Params.WeaponTrailIndex = InParams.WeaponTrailIndex;
	Params.WeaponTrailTime = InParams.WeaponTrailTime;
	Params.WeaponTrailScale = InParams.WeaponTrailScale;
	Params.bCoverMap = InParams.bCoverMap;

	return Params;
}

mm::Str128 fw::EffectManager::GetAgnosticPath(const char* InPath)
{
	mm::Str128 Path = InPath;

	uint32 ColonIndex = Path.FindBack(':');

	if (ColonIndex != NO_INDEX)
	{
		Path.Remove(ColonIndex, 1);
	}

	Path.Replace('\\', '/');

	return Path;
}

fw::EffectManager::EffectManager(uint32 InCapacity, ml::Scene* InScene)
{
	Scene = InScene;

	MemHandle = mm::CreateMemSection(ml::Mem_System, 0x6002000, "EffTopMEM", mm::MemSectionFlag_None);
	SysMemHandle = mm::CreateMemSection(MemHandle, 0x1FFE000, "EffSysMEM", mm::MemSectionFlag_Multithread);
	ResMemHandle = mm::CreateMemSection(MemHandle, 0x4000000, "EffResMEM", mm::MemSectionFlag_Multithread | mm::MemSectionFlag_BlockAllocator);

	Packs.Initialize(SysMemHandle, InCapacity);
	Datas.Initialize(SysMemHandle, InCapacity);

	mm::Mem::Set(CategorySpeeds, 1.0f);
	mm::Mem::Set(GlobalSpeed_Dbl, 1.0f);
	mm::Mem::Set(CategorySpeeds_Dbl[0], 1.0f);
	mm::Mem::Set(CategorySpeeds_Dbl[1], 1.0f);

	MapManager = mm::New<fw::EffectMapManager>(MM_TAG_ALLOC(fw::Mem_Proc));
	KizunaManager = mm::New<fw::EffectKizunaManager>(MM_TAG_ALLOC(fw::Mem_Proc));
}

fw::EffectManager::~EffectManager()
{
	for (uint32 i = 0; i < fw::LAYER_MAX; ++i)
	{
		Casters[i].DeleteAll(fw::Mem_Proc);
	}

	Datas.Finalize();
	Packs.Finalize();

	mm::Delete(fw::Mem_Proc, KizunaManager);
	mm::Delete(fw::Mem_Proc, MapManager);

	mm::DeleteMemSection(ResMemHandle);
	mm::DeleteMemSection(SysMemHandle);
	mm::DeleteMemSection(MemHandle);
}

static uint32 InitializePtlib(void* Param1, void* Param2)
{
	ptlib::ParticleManager::Create(fw::EffectManager::Get().GetSysMem(), fw::EffectManager::Get().GetResMem());

	return 0;
}

bool fw::EffectManager::Initialize()
{
	ml::WorkCpu::RunSingle(ml::WorkCpu::GetRenderCpu(), InitializePtlib, this, nullptr);

	Scene->GetRenderer()->RegisterCallback(this, 0);

	return true;
}

static uint32 FinalizePtlib(void* Param1, void* Param2)
{
	ptlib::ParticleManager::Destroy();

	return 0;
}

bool fw::EffectManager::Finalize()
{
	if (ClearFrameCounter == 0)
	{
		ClearFrameCounter = 1;
	}

	if (ClearFrameCounter < 4)
	{
		return false;
	}

	Scene->GetRenderer()->UnregisterCallback(this);

	ml::WorkCpu::RunSingle(ml::WorkCpu::GetRenderCpu(), FinalizePtlib, this, nullptr);

	DestroyResources();

	return true;
}

void fw::EffectManager::IDrDrawCallback_Begin()
{
	ptlib::ParticleManager::Get().Begin();
}

void fw::EffectManager::IDrDrawCallback_End()
{
	ptlib::ParticleManager::Get().End();
}

void fw::EffectManager::IDrDrawCallback_Update(const ml::DrDrawWorkInfo* InDrawWorkInfo)
{
	KizunaManager->UpdateDraw();

	UpdateCamera(InDrawWorkInfo);

	if (InDrawWorkInfo->ViewIndex == 0 and ClearFrameCounter == 0)
	{
		UpdateCommands();
	}

	ptlib::ParticleManager::Get().Update();

	if (InDrawWorkInfo->ViewIndex == 0 and ClearFrameCounter >= 3)
	{
		CommandBuffer_Dbl[0].CommandCount = 0;
		CommandBuffer_Dbl[1].CommandCount = 0;

		ptlib::ParticleManager::Get().FreeAll();
	}
}

void fw::EffectManager::IDrDrawCallback_RenderAlpha(const ml::DrDrawWorkInfo* InDrawWorkInfo)
{
	if (ClearFrameCounter)
	{
		return;
	}

	UpdateCamera(InDrawWorkInfo);

	ptlib::ParticleManager::Get().Draw(InDrawWorkInfo, false);
}

void fw::EffectManager::IDrDrawCallback_RenderBlur(const ml::DrDrawWorkInfo* InDrawWorkInfo)
{
	if (ClearFrameCounter)
	{
		return;
	}

	if (InDrawWorkInfo->ViewIndex == 0)
	{
		UpdateCamera(InDrawWorkInfo);

		ptlib::ParticleManager::Get().Draw(InDrawWorkInfo, true);
	}
}

void fw::EffectManager::Update(const fw::UpdateInfo& InUpdateInfo)
{
	if (ClearFrameCounter)
	{
		return;
	}

	GlobalSpeed = InUpdateInfo.GameUpdateSpeed;
	GlobalSpeed_Dbl[1 - BufferIndex] = GlobalSpeed;

	for (uint32 i = 0; i < fw::EffectCategory_COUNT; ++i)
	{
		CategorySpeeds_Dbl[1 - BufferIndex][i] = CategorySpeeds[i];
	}

	KizunaManager->Update(InUpdateInfo);
}

void fw::EffectManager::UpdateLayer(const fw::UpdateInfo& InUpdateInfo, uint32 InLayerBitmap)
{
	for (uint32 i = 0; i < fw::LAYER_MAX; ++i)
	{
		if (mm::Bit::Test(InLayerBitmap, i))
		{
			for (fw::EffectCaster* Caster : Casters[i])
			{
				if (not Caster->IsRelease())
				{
					fw::EffectPointPack* PointPack = Caster->GetPointPack();

					if (PointPack)
					{
						PointPack->Update(InUpdateInfo);
					}

					Caster->Update(InUpdateInfo);

					if (PointPack)
					{
						PointPack->SetDirty(true);
					}
				}
			}
		}
	}
}

void fw::EffectManager::PostUpdateLayer(const fw::UpdateInfo& InUpdateInfo, uint32 InLayerBitmap)
{
	for (uint32 i = 0; i < fw::LAYER_MAX; ++i)
	{
		if (mm::Bit::Test(InLayerBitmap, i))
		{
			for (fw::EffectCaster* Caster : Casters[i])
			{
				if (not Caster->IsRelease())
				{
					Caster->PostUpdate(InUpdateInfo);
				}
			}
		}
	}
}

void fw::EffectManager::Tail(const fw::UpdateInfo& InUpdateInfo)
{
	if (IsFinalized())
	{
		return;
	}

	for (uint32 i = 0; i < fw::LAYER_MAX; ++i)
	{
		for (auto Iter = Casters[i].Iter(); Iter; ++Iter)
		{
			fw::EffectCaster* Caster = *Iter;

			if (Caster->IsRelease())
			{
				Iter.DeleteCurrent(fw::Mem_Proc);
			}
			else
			{
				Caster->Tail();
			}
		}
	}

	if (ClearFrameCounter)
	{
		ClearFrameCounter++;
	}

	for (const ptlib::AddForceParam& Params : AddForceParams)
	{
		ptlib::ForceManager::Get().AddForce(Params);
	}

	AddForceParams.Clear();

	CommandBuffer_Dbl[BufferIndex].CommandCount = 0;

	ptlib::ParticleManager::Get().Tail();

	for (uint32 i = 0; i < 2; ++i)
	{
		const fw::EffectCommandBuffer& CommandBuffer = CommandBuffer_Dbl[i];

		for (uint32 j = 0; j < CommandBuffer.CommandCount; ++j)
		{
			const fw::EffectCommand& Command = CommandBuffer.Commands[j];

			switch (Command.Type)
			{
				case fw::EffectCommandType_Create:
				case fw::EffectCommandType_CreateWithParams:
				{
					ptlib::ParticleManager::Get().AddEmitterAlive(Command.Key);
				}
			}
		}
	}

	BufferIndex = 1 - BufferIndex;
}

void fw::EffectManager::UpdateResourceLoad()
{
	struct ResourcePathInfo
	{
		const char* Path;
		bool bPack;
	};

	static constexpr ResourcePathInfo ResourcePathInfos[] =
	{
		{ "common_tex.wiefb", false },
		{ "common_mdo.wiefb", false },
		{ "common_pack_battle.wiefb", true },
		{ "common_pack_field.wiefb", true },
		{ "common_pack_ex.wiefb", true },
	};
	static constexpr const char* CommonPath = "effect/common/";
	static constexpr const char* RimBloomSheetName = "BTL_HitEffectRim";
	static constexpr const char* VolumeFadeSheetName = "BTL_VolumeFade";
	static constexpr const char* ParticleMeshSheetName = "BTL_VtxParticle";
	bool bContinue = true;

	switch (LoadState)
	{
		case fw::EffectResourceLoadState_None:
		{
			for (uint32 i = 0; i < mm::CountOf(ResourcePathInfos); ++i)
			{
				fw::EffectResourceInfo& ResourceInfo = CommonResourceInfos.Add();

				ResourceInfo.Resource = fw::RenderResource::Request(ResMemHandle, mm::Str256::Concat(CommonPath, ResourcePathInfos[i].Path));
			}

			break;
		}
		case fw::EffectResourceLoadState_WaitLoad:
		{
			for (const fw::EffectResourceInfo& ResourceInfo : CommonResourceInfos)
			{
				bContinue &= ResourceInfo.Resource->IsLoaded();
			}

			break;
		}
		case fw::EffectResourceLoadState_Setup:
		{
			for (uint32 i = 0; i < mm::CountOf(ResourcePathInfos); ++i)
			{
				fw::EffectResourceInfo& ResourceInfo = CommonResourceInfos[i];

				if (ResourceInfo.Resource and ResourceInfo.Resource->GetAssetSize())
				{
					void* Data = ResourceInfo.Resource->GetAssetData();
					uint32 Size = ResourceInfo.Resource->GetAssetSize();

					if (ResourcePathInfos[i].bPack)
					{
						const char* Path = ResourceInfo.Resource->GetAssetPath();

						ResourceInfo.Pack = fw::EffectPack::Create(Data, Size, Path, true);
					}
					else
					{
						fw::EffectCommand Command;

						Command.Type = fw::EffectCommandType_Register;
						Command.Register.Data = Data;
						Command.Register.Size = Size;

						AddCommand(Command, true);
					}
				}
			}

			break;
		}
		case fw::EffectResourceLoadState_Wait1:
		{
			break;
		}
		case fw::EffectResourceLoadState_Wait2:
		{
			break;
		}
		case fw::EffectResourceLoadState_ExtRequest:
		{
			const bdat::Sheet* RimBloomSheet = fw::BdatManager::GetSheet(RimBloomSheetName);
			const bdat::Sheet* VolumeFadeSheet = fw::BdatManager::GetSheet(VolumeFadeSheetName);
			const bdat::Sheet* ParticleMeshSheet = fw::BdatManager::GetSheet(ParticleMeshSheetName);

			if (not RimBloomSheet or not VolumeFadeSheet or not ParticleMeshSheet)
			{
				bContinue = false;

				break;
			}

			for (uint32 IterRimBloomId : RimBloomSheet)
			{
				const char* Name = RimBloomSheet->GetStringCheck("RimName", IterRimBloomId);

				fw::EffectResourceInfo& ResourceInfo = RimBloomResourceInfos.Add();

				ResourceInfo.Resource = fw::RenderResource::Request(ResMemHandle, mm::Str256::Format("%srimbloom/%s.rimb", CommonPath, Name));
			}

			for (uint32 IterVolumeFadeId : VolumeFadeSheet)
			{
				const char* Name = VolumeFadeSheet->GetStringCheck("VolumeName", IterVolumeFadeId);

				fw::EffectResourceInfo& ResourceInfo = VolumeFadeResourceInfos.Add();

				ResourceInfo.Resource = fw::RenderResource::Request(ResMemHandle, mm::Str256::Format("%svanish/%s.dprm", CommonPath, Name));
			}

			for (uint32 IterParticleMeshId : ParticleMeshSheet)
			{
				const char* Name = ParticleMeshSheet->GetStringCheck("Name", IterParticleMeshId);

				fw::EffectResourceInfo& ResourceInfo = ParticleMeshResourceInfos.Add();

				ResourceInfo.Resource = fw::RenderResource::Request(ResMemHandle, mm::Str256::Format("%svtxparticle/%s.vpr", CommonPath, Name));
			}

			break;
		}
		case fw::EffectResourceLoadState_ExtWaitLoad:
		{
			for (const fw::EffectResourceInfo& ResourceInfo : RimBloomResourceInfos)
			{
				bContinue &= ResourceInfo.Resource->IsLoaded();
			}

			for (const fw::EffectResourceInfo& ResourceInfo : VolumeFadeResourceInfos)
			{
				bContinue &= ResourceInfo.Resource->IsLoaded();
			}

			for (const fw::EffectResourceInfo& ResourceInfo : ParticleMeshResourceInfos)
			{
				bContinue &= ResourceInfo.Resource->IsLoaded();
			}

			break;
		}
		case fw::EffectResourceLoadState_ExtSetup:
		{
			const bdat::Sheet* RimBloomSheet = fw::BdatManager::GetSheet(RimBloomSheetName);

			for (uint32 i = 0; i < RimBloomResourceInfos.GetSize(); ++i)
			{
				const fw::EffectResourceInfo& ResourceInfo = RimBloomResourceInfos[i];

				if (ResourceInfo.Resource and ResourceInfo.Resource->GetAssetSize())
				{
					const fw::EffectResRimBloom* ResRimBloom = mm::Cast<const fw::EffectResRimBloom>(ResourceInfo.Resource->GetAssetData());

					RimBloomParams[RimBloomSheet->GetFirstRowId() + i] = ResRimBloom;

					const void* Cursor = mm::Mem::Offset<fw::EffectResRimBloomCurve>(ResRimBloom, sizeof(fw::EffectResRimBloom));
					float Duration = 0.0f;

					for (uint32 j = 0; j < 3; ++j)
					{
						const fw::EffectResRimBloomCurve* ResCurve = mm::Cast<fw::EffectResRimBloomCurve>(Cursor);

						RimBloomCurves[RimBloomSheet->GetFirstRowId() + i][j] = ResCurve;

						const fw::EffectResRimBloomKeyFrame* ResKeyFrames = mm::Mem::Offset<fw::EffectResRimBloomKeyFrame>(ResCurve, sizeof(fw::EffectResRimBloomCurve));

						Duration = mm::Math::Max(Duration, ResKeyFrames[ResCurve->KeyFrameCount - 1].Time);
						Cursor = mm::Mem::Offset(ResCurve, sizeof(fw::EffectResRimBloomCurve) + ResCurve->KeyFrameCount * sizeof(fw::EffectResRimBloomKeyFrame));
					}

					RimBloomDurations[RimBloomSheet->GetFirstRowId() + i] = Duration;
				}
			}

			const bdat::Sheet* VolumeFadeSheet = fw::BdatManager::GetSheet(VolumeFadeSheetName);

			for (uint32 i = 0; i < VolumeFadeResourceInfos.GetSize(); ++i)
			{
				const fw::EffectResourceInfo& ResourceInfo = VolumeFadeResourceInfos[i];

				if (ResourceInfo.Resource and ResourceInfo.Resource->GetAssetSize())
				{
					VolumeFadeParams[VolumeFadeSheet->GetFirstRowId() + i] = mm::Cast<fw::EffectResVolumeFade>(ResourceInfo.Resource->GetAssetData());
				}
			}

			const bdat::Sheet* ParticleMeshSheet = fw::BdatManager::GetSheet(ParticleMeshSheetName);

			for (uint32 i = 0; i < ParticleMeshResourceInfos.GetSize(); ++i)
			{
				const fw::EffectResourceInfo& ResourceInfo = ParticleMeshResourceInfos[i];

				if (ResourceInfo.Resource and ResourceInfo.Resource->GetAssetSize())
				{
					ParticleMeshParams[ParticleMeshSheet->GetFirstRowId() + i] = mm::Cast<fw::EffectResParticleMesh>(ResourceInfo.Resource->GetAssetData());
				}
			}

			break;
		}
		default:
		{
			bContinue = false;

			break;
		}
	}

	if (bContinue)
	{
		LoadState++;
	}

	KizunaManager->UpdateResourceLoad();
}

void fw::EffectManager::UpdateCamera(const ml::DrDrawWorkInfo* InDrawWorkInfo)
{
	ptlib::CameraParams& CameraParams = ptlib::ParticleManager::Get().GetCameraParams();

	CameraParams.ViewIndex = InDrawWorkInfo->ViewIndex;
	CameraParams.ViewMatrix = InDrawWorkInfo->ViewMatrix;
	CameraParams.InvViewMatrix = InDrawWorkInfo->InvViewMatrix;
	CameraParams.ProjMatrix = InDrawWorkInfo->ProjMatrixNoJitter;
	CameraParams.ViewProjMatrix = mm::Mat44::Mul(InDrawWorkInfo->ViewMatrix, InDrawWorkInfo->ProjMatrixNoJitter);

	CameraParams.BillboardMatrix = mm::Mat44::Identity;
	CameraParams.BillboardMatrix.S.X = InDrawWorkInfo->InvViewMatrix.S.X;
	CameraParams.BillboardMatrix.S.Y = InDrawWorkInfo->InvViewMatrix.U.X;
	CameraParams.BillboardMatrix.S.Z = 0.0f;
	CameraParams.BillboardMatrix.U.X = InDrawWorkInfo->InvViewMatrix.S.Y;
	CameraParams.BillboardMatrix.U.Y = InDrawWorkInfo->InvViewMatrix.U.Y;
	CameraParams.BillboardMatrix.U.Z = 0.0f;
	CameraParams.BillboardMatrix.F.X = InDrawWorkInfo->InvViewMatrix.S.Z;
	CameraParams.BillboardMatrix.F.Y = InDrawWorkInfo->InvViewMatrix.U.Z;
	CameraParams.BillboardMatrix.F.Z = 1.0f;
}

void fw::EffectManager::UpdateCommands()
{
	fw::EffectCommandBuffer& CommandBuffer = CommandBuffer_Dbl[BufferIndex];
	ptlib::ParticleManager& ParticleManager = ptlib::ParticleManager::Get();

	ParticleManager.UpdatePause();
	ParticleManager.SetEmitterSpeed(0, GlobalSpeed_Dbl[BufferIndex]);

	for (uint32 i = 0; i < fw::EffectCategory_COUNT; ++i)
	{
		ParticleManager.SetCategorySpeed(i, CategorySpeeds_Dbl[BufferIndex][i]);
	}

	for (uint32 i = 0; i < CommandBuffer.CommandCount; ++i)
	{
		const fw::EffectCommand& Command = CommandBuffer.Commands[i];

		if (Command.Type == fw::EffectCommandType_Free)
		{
			ParticleManager.FreeEfbEffect(Command.Free.Data);
		}
		else if (Command.Type == fw::EffectCommandType_FreePack)
		{
			ParticleManager.FreeEfbPack(Command.Free.Data);
		}
	}

	for (uint32 i = 0; i < CommandBuffer.CommandCount; ++i)
	{
		const fw::EffectCommand& Command = CommandBuffer.Commands[i];

		if (Command.Type == fw::EffectCommandType_Register)
		{
			if (not ParticleManager.SearchEfb(Command.Register.Data, Command.Register.Size))
			{
				ParticleManager.ParseEfb(Command.Register.Data, Command.Register.Size);
			}
		}
		else if (Command.Type == fw::EffectCommandType_RegisterPack)
		{
			ParticleManager.ParseEfb(Command.Register.Data, Command.Register.Size);
		}
	}

	for (uint32 i = 0; i < CommandBuffer.CommandCount; ++i)
	{
		const fw::EffectCommand& Command = CommandBuffer.Commands[i];

		switch (Command.Type)
		{
			case fw::EffectCommandType_Pause:
			{
				ParticleManager.SetPause(Command.Pause.bEnable);

				break;
			}
			case fw::EffectCommandType_Create:
			{
				ParticleManager.CreateEmitter(Command.Key, mm::Cast<ptlib::bin::FxHeader>(Command.Create.Data), nullptr);

				break;
			}
			case fw::EffectCommandType_CreateWithParams:
			{
				ptlib::EmitterParams Params = ConvertParams(Command.Create.Params);

				ParticleManager.CreateEmitter(Command.Key, mm::Cast<ptlib::bin::FxHeader>(Command.Create.Data), &Params);

				break;
			}
			case fw::EffectCommandType_SetCaster:
			{
				ParticleManager.SetEmitterCaster(Command.Key, Command.SetCaster.Callback, Command.SetCaster.DefaultPointName, Command.SetCaster.Scale);

				break;
			}
			case fw::EffectCommandType_SetParams:
			{
				ptlib::EmitterParams Params = ConvertParams(Command.SetParams.Params);

				ParticleManager.SetEmitterParams(Command.Key, Params);

				break;
			}
			case fw::EffectCommandType_SetColor:
			{
				ParticleManager.SetEmitterColor(Command.Key, Command.SetColor.Color);

				break;
			}
			case fw::EffectCommandType_SetAlpha:
			{
				ParticleManager.SetEmitterAlpha(Command.Key, Command.SetAlpha.Alpha);

				break;
			}
			case fw::EffectCommandType_SetViewIndex:
			{
				ParticleManager.SetEmitterViewIndex(Command.Key, Command.SetViewIndex.ViewIndex);

				break;
			}
			case fw::EffectCommandType_SetDisp:
			{
				ParticleManager.SetEmitterDisp(Command.Key, Command.SetDisp.bDisp);

				break;
			}
			case fw::EffectCommandType_SetSpeed:
			{
				ParticleManager.SetEmitterSpeed(Command.Key, Command.SetSpeed.Speed);

				break;
			}
			case fw::EffectCommandType_SetCategory:
			{
				ParticleManager.SetEmitterCategory(Command.Key, Command.SetCategory.Category);

				break;
			}
			case fw::EffectCommandType_Skip:
			{
				ParticleManager.SetEmitterSkip(Command.Key, Command.Skip.Frame);

				break;
			}
			case fw::EffectCommandType_Destroy:
			{
				if (Command.Key)
				{
					ParticleManager.DestroyEmitter(Command.Key, Command.Destroy.DeadHint);
				}
				else
				{
					ParticleManager.DestroyCaster(Command.Destroy.CasterCallback, Command.Destroy.DeadHint);
				}

				break;
			}
		}
	}

	for (uint32 i = 0; i < CommandBuffer.CommandCount; ++i)
	{
		const fw::EffectCommand& Command = CommandBuffer.Commands[i];

		switch (Command.Type)
		{
			case fw::EffectCommandType_SetMatrix:
			{
				ParticleManager.SetEmitterMatrix(Command.Key, Command.SetMatrix.Matrix);

				break;
			}
			case fw::EffectCommandType_SetPosition:
			{
				ParticleManager.SetEmitterPosition(Command.Key, Command.SetPosition.Position);

				break;
			}
			case fw::EffectCommandType_SetScale:
			{
				ParticleManager.SetEmitterScale(Command.Key, Command.SetScale.Scale);

				break;
			}
		}
	}
}

void fw::EffectManager::AddCommand(const fw::EffectCommand& InCommand, bool bInHighPriority)
{
	if (ClearFrameCounter)
	{
		return;
	}

	fw::EffectCommandBuffer& CommandBuffer = CommandBuffer_Dbl[1 - BufferIndex];

	if (bInHighPriority)
	{
		if (CommandBuffer.CommandCount >= COMMAND_HIGHPRIO_MAX)
		{
			return;
		}
	}
	else
	{
		if (CommandBuffer.CommandCount >= COMMAND_MAX)
		{
			mm::Log::Warning("EffectSystem", "command buffer over > 1024");

			return;
		}
	}

	CommandBuffer.Commands[CommandBuffer.CommandCount++] = InCommand;
}

void fw::EffectManager::SetMasterPause(bool bInEnable)
{
	if (bMasterPause == bInEnable)
	{
		return;
	}

	bMasterPause = bInEnable;

	fw::EffectCommand Command;

	Command.Type = fw::EffectCommandType_Pause;
	Command.Pause.bEnable = bInEnable;

	AddCommand(Command, false);
}

void fw::EffectManager::SetDisableCollision(bool bInDisable)
{
	ptlib::ParticleManager::Get().SetDisableCollision(bInDisable);
}

void fw::EffectManager::AddForce(const ptlib::AddForceParam* InParams)
{
	AddForceParams.Add(*InParams);
}

void fw::EffectManager::AddCaster(fw::EffectCaster* InCaster)
{
	Casters[InCaster->GetLayerIndex()].Add(InCaster);
}

void fw::EffectManager::RemoveCaster(fw::EffectCaster* InCaster)
{
	Casters[InCaster->GetLayerIndex()].Remove(InCaster);

	fw::EffectCommand Command;

	Command.Type = fw::EffectCommandType_Destroy;
	Command.Key = 0;
	Command.Destroy.DeadHint = ptlib::DEAD_HINT_REMOVE;
	Command.Destroy.CasterCallback = InCaster;

	AddCommand(Command, true);
}

void fw::EffectManager::ChangeLayerCaster(fw::EffectCaster* InCaster, uint8 InPrevLayerIndex, uint32 InNewLayerIndex)
{
	Casters[InPrevLayerIndex].Remove(InCaster);
	Casters[InNewLayerIndex].Add(InCaster);
}

void fw::EffectManager::AddPack(fw::EffectPack* InPack)
{
	Packs.FindOrAdd(InPack->GetName()) = InPack;

	fw::EffectCommand Command;

	Command.Type = fw::EffectCommandType_RegisterPack;
	Command.Register.Data = InPack->GetBinData();
	Command.Register.Size = InPack->GetBinSize();

	AddCommand(Command, true);
}

void fw::EffectManager::RemovePack(fw::EffectPack* InPack)
{
	Packs.Remove(InPack->GetName());

	fw::EffectCommand Command;

	Command.Type = fw::EffectCommandType_FreePack;
	Command.Free.Data = InPack->GetBinData();

	AddCommand(Command, true);
}

fw::EffectPack* fw::EffectManager::GetPack(const char* InName)
{
	return Packs.FindRef(InName);
}

void fw::EffectManager::AddData(fw::EffectData* InData)
{
	Datas.FindOrAdd(InData->GetName()) = InData;

	fw::EffectCommand Command;

	Command.Type = fw::EffectCommandType_Register;
	Command.Register.Data = InData->GetBinData();
	Command.Register.Size = InData->GetBinSize();

	AddCommand(Command, true);
}

void fw::EffectManager::RemoveData(fw::EffectData* InData)
{
	Datas.Remove(InData->GetName());

	fw::EffectCommand Command;

	Command.Type = fw::EffectCommandType_Free;
	Command.Free.Data = InData->GetBinData();

	AddCommand(Command, true);
}

fw::EffectData* fw::EffectManager::FindData(const char* InName)
{
	return Datas.FindRef(InName);
}

fw::EffectData* fw::EffectManager::SearchData(const char* InName)
{
	if (fw::EffectData* Data = Datas.FindRef(InName))
	{
		return Data;
	}

	for (const fw::EffectResourceInfo& ResourceInfo : CommonResourceInfos)
	{
		if (ResourceInfo.Pack)
		{
			if (fw::EffectData* Data = ResourceInfo.Pack->FindData(InName))
			{
				return Data;
			}
		}
	}

	return nullptr;
}

void* fw::EffectManager::SearchBinData(const char* InName, fw::EffectPack* InPack)
{
	void* BinData = nullptr;

	if (InPack)
	{
		BinData = InPack->FindBinData(InName);
	}

	if (not BinData)
	{
		for (const fw::EffectResourceInfo& ResourceInfo : CommonResourceInfos)
		{
			if (ResourceInfo.Pack)
			{
				BinData = ResourceInfo.Pack->FindBinData(InName);

				if (BinData)
				{
					break;
				}
			}
		}
	}

	return BinData;
}

fw::EffectHandle fw::EffectManager::CreateEfb(void* InBinData)
{
	if (not InBinData)
	{
		return fw::EffectHandle();
	}

	fw::EffectHandle Handle;

	Handle.Key = ptlib::ParticleManager::Get().GetCreateKey();

	fw::EffectCommand Command;

	Command.Type = fw::EffectCommandType_Create;
	Command.Key = Handle.Key;
	Command.Create.Data = InBinData;

	AddCommand(Command, true);

	return Handle;
}

fw::EffectHandle fw::EffectManager::CreateEfb(void* InBinData, const fw::EffectParams& InParams)
{
	if (not InBinData)
	{
		return fw::EffectHandle();
	}

	fw::EffectHandle Handle;

	Handle.Key = ptlib::ParticleManager::Get().GetCreateKey();

	fw::EffectCommand Command;

	Command.Type = fw::EffectCommandType_CreateWithParams;
	Command.Key = Handle.Key;
	Command.Create.Data = InBinData;
	Command.Create.Params = InParams;

	AddCommand(Command, true);

	return Handle;
}

fw::EffectHandle fw::EffectManager::Create(const char* InName, fw::EffectPack* InPack)
{
	void* BinData = SearchBinData(InName, InPack);

	if (not BinData)
	{
		mm::Log::Warning("EffectSystem", "Failed to find effect %s", InName);
	}

	return CreateEfb(BinData);
}

fw::EffectHandle fw::EffectManager::Create(const char* InName, const fw::EffectParams& InParams, fw::EffectPack* InPack)
{
	void* BinData = SearchBinData(InName, InPack);

	if (not BinData)
	{
		mm::Log::Warning("EffectSystem", "Failed to find effect %s", InName);
	}

	return CreateEfb(BinData, InParams);
}

void fw::EffectManager::Remove(fw::EffectHandle InHandle)
{
	if (not InHandle)
	{
		return;
	}

	fw::EffectCommand Command;

	Command.Type = fw::EffectCommandType_Destroy;
	Command.Key = InHandle.Key;
	Command.Destroy.DeadHint = ptlib::DEAD_HINT_REMOVE;
	Command.Destroy.CasterCallback = nullptr;

	AddCommand(Command, true);
}

void fw::EffectManager::Dead(fw::EffectHandle InHandle)
{
	if (not InHandle)
	{
		return;
	}

	fw::EffectCommand Command;

	Command.Type = fw::EffectCommandType_Destroy;
	Command.Key = InHandle.Key;
	Command.Destroy.DeadHint = ptlib::DEAD_HINT_STOP;
	Command.Destroy.CasterCallback = nullptr;

	AddCommand(Command, true);
}

void fw::EffectManager::Kill(fw::EffectHandle InHandle)
{
	if (not InHandle)
	{
		return;
	}

	fw::EffectCommand Command;

	Command.Type = fw::EffectCommandType_Destroy;
	Command.Key = InHandle.Key;
	Command.Destroy.DeadHint = ptlib::DEAD_HINT_KILL;
	Command.Destroy.CasterCallback = nullptr;

	AddCommand(Command, true);
}

void fw::EffectManager::FadeOut(fw::EffectHandle InHandle, uint32 InDuration)
{
	if (not InHandle)
	{
		return;
	}

	fw::EffectCommand Command;

	Command.Type = fw::EffectCommandType_Destroy;
	Command.Key = InHandle.Key;
	Command.Destroy.DeadHint = InDuration;
	Command.Destroy.CasterCallback = nullptr;

	AddCommand(Command, true);
}

void fw::EffectManager::Skip(fw::EffectHandle InHandle, uint32 InFrame)
{
	if (not InHandle)
	{
		return;
	}

	fw::EffectCommand Command;

	Command.Type = fw::EffectCommandType_Skip;
	Command.Key = InHandle.Key;
	Command.Skip.Frame = InFrame;

	AddCommand(Command, false);
}

void fw::EffectManager::SetCaster(fw::EffectHandle InHandle, fw::EffectCaster* InCaster, float InScale)
{
	if (not InHandle)
	{
		return;
	}

	fw::EffectCommand Command;

	Command.Type = fw::EffectCommandType_SetCaster;
	Command.Key = InHandle.Key;
	Command.SetCaster.Callback = InCaster;
	Command.SetCaster.DefaultPointName = "";
	Command.SetCaster.Scale = InScale;

	AddCommand(Command, false);
}

void fw::EffectManager::SetParams(fw::EffectHandle InHandle, const fw::EffectParams& InParams)
{
	if (not InHandle)
	{
		return;
	}

	fw::EffectCommand Command;

	Command.Type = fw::EffectCommandType_SetParams;
	Command.Key = InHandle.Key;
	Command.SetParams.Params = InParams;

	AddCommand(Command, false);
}

void fw::EffectManager::SetMatrix(fw::EffectHandle InHandle, const mm::Mat44& InMatrix)
{
	if (not InHandle)
	{
		return;
	}

	fw::EffectCommand Command;

	Command.Type = fw::EffectCommandType_SetMatrix;
	Command.Key = InHandle.Key;
	Command.SetMatrix.Matrix = InMatrix;

	AddCommand(Command, false);
}

void fw::EffectManager::SetPosition(fw::EffectHandle InHandle, const mm::Vec3& InPosition)
{
	if (not InHandle)
	{
		return;
	}

	fw::EffectCommand Command;

	Command.Type = fw::EffectCommandType_SetPosition;
	Command.Key = InHandle.Key;
	Command.SetPosition.Position = InPosition;

	AddCommand(Command, false);
}

void fw::EffectManager::SetScale(fw::EffectHandle InHandle, float InScale)
{
	if (not InHandle)
	{
		return;
	}

	fw::EffectCommand Command;

	Command.Type = fw::EffectCommandType_SetScale;
	Command.Key = InHandle.Key;
	Command.SetScale.Scale = InScale;

	AddCommand(Command, false);
}

void fw::EffectManager::SetCategory(fw::EffectHandle InHandle, fw::EffectCategory InCategory)
{
	if (not InHandle)
	{
		return;
	}

	fw::EffectCommand Command;

	Command.Type = fw::EffectCommandType_SetCategory;
	Command.Key = InHandle.Key;
	Command.SetCategory.Category = InCategory;

	AddCommand(Command, false);
}

void fw::EffectManager::SetViewIndex(fw::EffectHandle InHandle, uint8 InViewIndex)
{
	if (not InHandle)
	{
		return;
	}

	fw::EffectCommand Command;

	Command.Type = fw::EffectCommandType_SetViewIndex;
	Command.Key = InHandle.Key;
	Command.SetViewIndex.ViewIndex = InViewIndex;

	AddCommand(Command, false);
}

void fw::EffectManager::SetColor(fw::EffectHandle InHandle, const mm::Col4& InColor)
{
	if (not InHandle)
	{
		return;
	}

	fw::EffectCommand Command;

	Command.Type = fw::EffectCommandType_SetColor;
	Command.Key = InHandle.Key;
	Command.SetColor.Color = InColor;

	AddCommand(Command, false);
}

void fw::EffectManager::SetAlpha(fw::EffectHandle InHandle, float InAlpha)
{
	if (not InHandle)
	{
		return;
	}

	fw::EffectCommand Command;

	Command.Type = fw::EffectCommandType_SetAlpha;
	Command.Key = InHandle.Key;
	Command.SetAlpha.Alpha = InAlpha;

	AddCommand(Command, false);
}

void fw::EffectManager::SetDisp(fw::EffectHandle InHandle, bool bInEnable)
{
	if (not InHandle)
	{
		return;
	}

	fw::EffectCommand Command;

	Command.Type = fw::EffectCommandType_SetDisp;
	Command.Key = InHandle.Key;
	Command.SetDisp.bDisp = bInEnable;

	AddCommand(Command, false);
}

void fw::EffectManager::SetSpeed(fw::EffectHandle InHandle, float InSpeed)
{
	if (not InHandle)
	{
		return;
	}

	fw::EffectCommand Command;

	Command.Type = fw::EffectCommandType_SetSpeed;
	Command.Key = InHandle.Key;
	Command.SetSpeed.Speed = InSpeed;

	AddCommand(Command, false);
}

bool fw::EffectManager::IsAlive(fw::EffectHandle InHandle)
{
	const fw::EffectCommandBuffer& CommandBuffer = CommandBuffer_Dbl[1 - BufferIndex];

	for (uint32 i = 0; i < CommandBuffer.CommandCount; ++i)
	{
		const fw::EffectCommand& Command = CommandBuffer.Commands[i];

		switch (Command.Type)
		{
			case fw::EffectCommandType_Create:
			case fw::EffectCommandType_CreateWithParams:
			{
				if (Command.Key == InHandle.Key)
				{
					return true;
				}

				break;
			};
		}
	}

	if (ptlib::ParticleManager::Get().IsEmitterAlive(InHandle.Key))
	{
		return true;
	}

	return false;
}

uint32 fw::EffectManager::GetDeadType(fw::EffectHandle InHandle)
{
	return ptlib::ParticleManager::Get().GetDeadType(InHandle.Key);
}

void fw::EffectManager::SetCategorySpeed(fw::EffectCategory InCategory, float InSpeed)
{
	CategorySpeeds[InCategory] = InSpeed;
}

void fw::EffectManager::DestroyResources()
{
	KizunaManager->DestroyResources();

	for (fw::EffectResourceInfo& ResourceInfo : CommonResourceInfos)
	{
		mm::SafeRelease(ResourceInfo.Pack);
		mm::SafeRelease(ResourceInfo.Resource);
	}

	CommonResourceInfos.Clear();

	for (fw::EffectResourceInfo& ResourceInfo : RimBloomResourceInfos)
	{
		mm::SafeRelease(ResourceInfo.Resource);
	}

	RimBloomResourceInfos.Clear();

	for (fw::EffectResourceInfo& ResourceInfo : VolumeFadeResourceInfos)
	{
		mm::SafeRelease(ResourceInfo.Resource);
	}

	VolumeFadeResourceInfos.Clear();

	for (fw::EffectResourceInfo& ResourceInfo : ParticleMeshResourceInfos)
	{
		mm::SafeRelease(ResourceInfo.Resource);
	}

	ParticleMeshResourceInfos.Clear();
}

bool fw::EffectManager::IsResourceLoaded() const
{
	return LoadState == fw::EffectResourceLoadState_Done and KizunaManager->IsResourceLoaded();
}

bool fw::EffectManager::IsLoop(void* InBinData) const
{
	ptlib::bin::FxHeader* BinHeader = mm::Cast<ptlib::bin::FxHeader>(InBinData);

	return BinHeader->bLoop;
}

bool fw::EffectManager::IsCamAxis(void* InBinData) const
{
	ptlib::bin::FxHeader* BinHeader = mm::Cast<ptlib::bin::FxHeader>(InBinData);

	return BinHeader->bCamAxis;
}

mm::MemHandle fw::EffectManager::GetSysMem() const
{
	return SysMemHandle;
}

mm::MemHandle fw::EffectManager::GetResMem() const
{
	return ResMemHandle;
}

float fw::EffectManager::GetGlobalSpeed() const
{
	return GlobalSpeed;
}

const fw::EffectResVolumeFade* fw::EffectManager::GetVolumeFadeEffectInfo(uint32 InId) const
{
	if (InId < mm::CountOf(VolumeFadeParams))
	{
		return VolumeFadeParams[InId];
	}

	return nullptr;
}

bool fw::EffectManager::GetVolumeFadeParams(uint32 InId, ml::DrMdoVolumeFadeParams& OutParams) const
{
	if (const fw::EffectResVolumeFade* ResVolumeFade = GetVolumeFadeEffectInfo(InId))
	{
		for (uint32 i = 0; i < ml::VOLUME_FADE_COLOR_MAX; ++i)
		{
			OutParams.Colors[i] = ResVolumeFade->Colors[i];
			OutParams.Alphas[i] = ResVolumeFade->Alphas[i];
			OutParams.KeepRatios[i] = ResVolumeFade->KeepRatios[i];
			OutParams.BlendRatios[i] = ResVolumeFade->BlendRatios[i];
		}

		OutParams.Scale = ResVolumeFade->Scale;
		OutParams.Center = ResVolumeFade->Center;
		OutParams.Distance = ResVolumeFade->Distance;
		OutParams.Directivity = ResVolumeFade->Directivity;
		OutParams.TextureIndex = ResVolumeFade->TextureIndex;

		return true;
	}

	return false;
}

bool fw::EffectManager::GetParticleMeshParams(uint32 InId, ml::DrMdoParticleMeshParams& OutParams) const
{
	if (InId >= mm::CountOf(ParticleMeshParams))
	{
		return false;
	}

	const fw::EffectResParticleMesh* ResParticleMesh = ParticleMeshParams[InId];

	if (not ResParticleMesh)
	{
		return false;
	}

	OutParams.EmitInterval = ResParticleMesh->EmitInterval;
	OutParams.ParticleLifeTime = ResParticleMesh->ParticleLifeTime;
	OutParams.EmitSpeed = ResParticleMesh->EmitSpeed;
	OutParams.MoveSpeed = ResParticleMesh->MoveSpeed;
	OutParams.EmitParticleMax = ResParticleMesh->EmitParticleMax;
	OutParams.Color = ResParticleMesh->Color;
	OutParams.Damping = ResParticleMesh->Damping;
	OutParams.EmitSpread = ResParticleMesh->EmitSpread;
	OutParams.EmitInheritVelocityFactor = ResParticleMesh->EmitInheritVelocityFactor;
	OutParams.ParticleSize = ResParticleMesh->ParticleSize;

	return true;
}

bool fw::EffectManager::GetRimBloomParams(uint32 InId, float& OutDuration, float& OutLoopStart, float& OutLoopEnd, mm::Col3& OutColor)
{
	if (InId >= mm::CountOf(RimBloomParams))
	{
		return false;
	}

	const fw::EffectResRimBloom* ResRimBloom = RimBloomParams[InId];

	if (not ResRimBloom)
	{
		return false;
	}

	OutDuration = RimBloomDurations[InId];
	OutLoopStart = ResRimBloom->LoopStart;
	OutLoopEnd = ResRimBloom->LoopEnd;
	OutColor = ResRimBloom->Color;

	return true;
}

bool fw::EffectManager::GetRimBloomValue(uint32 InId, uint32 InIndex, float InTime, float& OutValue)
{
	if (InId >= mm::CountOf(RimBloomCurves))
	{
		return false;
	}

	const fw::EffectResRimBloomCurve* ResCurve = RimBloomCurves[InId][InIndex];
	const fw::EffectResRimBloomKeyFrame* ResKeyFrames = mm::Mem::Offset<fw::EffectResRimBloomKeyFrame>(ResCurve, sizeof(fw::EffectResRimBloomCurve));

	if (InTime <= ResKeyFrames[0].Time)
	{
		OutValue = ResKeyFrames[0].Value;
	}
	else if (InTime >= ResKeyFrames[ResCurve->KeyFrameCount - 1].Time)
	{
		OutValue = ResKeyFrames[ResCurve->KeyFrameCount - 1].Value;
	}
	else
	{
		for (uint32 i = 0; i < ResCurve->KeyFrameCount; ++i)
		{
			if (InTime < ResKeyFrames[i].Time)
			{
				const fw::EffectResRimBloomKeyFrame* K0 = &ResKeyFrames[i - 1];
				const fw::EffectResRimBloomKeyFrame* K1 = &ResKeyFrames[i];

				OutValue = mm::Math::HermiteSlope(K0->Value, K1->Value, K0->SlopeOut * (K1->Time - K0->Time), K1->SlopeIn * (K1->Time - K0->Time), K0->Time, K1->Time, InTime);

				break;
			}
		}
	}

	return true;
}

bool fw::EffectManager::GetAfterImageParams(uint32 InStartId, uint32 InEndId, ml::DrMdoAfterImageParams& OutParams) const
{
	if (InStartId >= mm::CountOf(RimBloomParams) or InEndId >= mm::CountOf(RimBloomParams))
	{
		return false;
	}

	const fw::EffectResRimBloom* StartParams = RimBloomParams[InStartId];
	const fw::EffectResRimBloom* EndParams = RimBloomParams[InEndId];

	if (not StartParams or not EndParams)
	{
		return false;
	}

	OutParams.RimBloomColorStart = StartParams->Color;
	OutParams.RimBloomPowerStart = StartParams->Power;
	OutParams.RimBloomBlackRatioStart = StartParams->BlackRatio;
	OutParams.RimBloomEmissiveStart = StartParams->Emissive;
	OutParams.RimBloomColorEnd = EndParams->Color;
	OutParams.RimBloomPowerEnd = EndParams->Power;
	OutParams.RimBloomBlackRatioEnd = EndParams->BlackRatio;
	OutParams.RimBloomEmissiveEnd = EndParams->Emissive;

	return true;
}
