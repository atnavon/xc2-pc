#include "GfComEffectCaster.h"

#include "GfAssetManager.h"
#include "GfAssetResource.h"
#include "GfBdat_BTL_HitEffect.h"
#include "GfBdat_Fx_Act_Surface_Table.h"
#include "GfBdat_Fx_FileName.h"
#include "GfBdat_Fx_Surface_Chara_Table.h"
#include "GfComAsm.h"
#include "GfComEventAnim.h"
#include "GfComModel.h"
#include "GfComPropertyPc.h"
#include "GfComTransform.h"
#include "GfDataObjAcc.h"
#include "GfDataWeapon.h"
#include "GfEffectCaster.h"
#include "GfExtendPacking.h"
#include "GfGameManager.h"
#include "GfGameUtil.h"
#include "GfMessage.h"
#include "GfMountManager.h"
#include "GfObj.h"
#include "GfObjAcc.h"
#include "GfObjPropertyPc.h"
#include "GfObjUtil.h"

#include "bdat/Sheet.h"

#include "fw/ColiQuery.h"
#include "fw/EffectManager.h"
#include "fw/EffectPack.h"
#include "fw/EffectPointPack.h"
#include "fw/ModelObj.h"
#include "fw/ReferenceFrame.h"

#include "idcoli/Obj.h"

#include "ml/SceneAccRimBloom.h"

static constexpr uint32 SP_ATTACH_TYPE_COMBO = 256;

GfComEffectCaster::GfComEffectCaster()
{
}

GfComEffectCaster::~GfComEffectCaster()
{
}

void GfComEffectCaster::ChangeLayer(uint8 InPrevLayerIndex, uint8 InNewLayerIndex)
{
	if (InPrevLayerIndex == InNewLayerIndex)
	{
		return;
	}

	LayerIndex = InNewLayerIndex;

	if (Caster)
	{
		Caster->ChangeLayer(InPrevLayerIndex, InNewLayerIndex);
	}
}

bool GfComEffectCaster::ReceiveMessage(fw::MessageObj* InSender, fw::Message& InMsg)
{
	switch (InMsg.Id)
	{
		case GfMsgObjNotifyAsmCallback::MessageId:
			ProcMsgObjNotifyAsmCallback(InSender, InMsg.As<GfMsgObjNotifyAsmCallback>());
			return true;
		case GfMsgFxCancel::MessageId:
			ProcMsgFxCancel(InSender, InMsg.As<GfMsgFxCancel>());
			return true;
		case GfMsgFxFootprint::MessageId:
			ProcMsgFxFootPrint(InSender, InMsg.As<GfMsgFxFootprint>());
			return true;
		case GfMsgFxHit::MessageId:
			ProcMsgFxHit(InSender, InMsg.As<GfMsgFxHit>());
			return true;
		case GfMsgFxCombo::MessageId:
			ProcMsgFxCombo(InSender, InMsg.As<GfMsgFxCombo>());
			return true;
		case GfMsgFxComboBuff::MessageId:
			ProcMsgFxComboBuff(InSender, InMsg.As<GfMsgFxComboBuff>());
			return true;
		case GfMsgFxWeapon::MessageId:
			ProcMsgFxWeapon(InSender, InMsg.As<GfMsgFxWeapon>());
			return true;
		case GfMsgFxRimBloom::MessageId:
			ProcMsgFxRimBloom(InSender, InMsg.As<GfMsgFxRimBloom>());
			return true;
		case GfMsgFxRimBloomEnd::MessageId:
			ProcMsgFxRimBloomEnd(InSender, InMsg.As<GfMsgFxRimBloomEnd>());
			return true;
		case GfMsgFxRimBloomTarget::MessageId:
			ProcMsgFxRimBloomTarget(InSender, InMsg.As<GfMsgFxRimBloomTarget>());
			return true;
		case GfMsgFxWaterSplash::MessageId:
			ProcMsgFxWaterSplash(InSender, InMsg.As<GfMsgFxWaterSplash>());
			return true;
		case GfMsgFxFootprintEvent::MessageId:
			ProcMsgFxFootPrintEvent(InSender, InMsg.As<GfMsgFxFootprintEvent>());
			return true;
	}

	return false;
}

void GfComEffectCaster::Cleanup()
{
	EventMounts.Clear();

	fw::EffectManager& EffectManager = fw::EffectManager::Get();

	for (GfComEffectCasterEffect& Effect : Effects)
	{
		if (Effect.Handle)
		{
			EffectManager.Remove(Effect.Handle);
		}

		if (Effect.BoneFrame)
		{
			Effect.BonePointPack->DestroyBoneFrame(Effect.BoneName);
		}
	}

	Effects.Clear();

	if (PointPack)
	{
		PointPack->Finalize();
	}

	mm::SafeRelease(EffectPack);

	for (GfComEffectCasterWeaponEffectPackInfo& WeaponEffectPackInfo : WeaponEffectPackInfos)
	{
		mm::SafeRelease(WeaponEffectPackInfo.EffectPack);
	}

	mm::SafeRelease(Caster);
	mm::SafeRelease(PointPack);
}

void GfComEffectCaster::ProcMsgObjNotifyAsmCallback(fw::MessageObj* InSender, GfMsgObjNotifyAsmCallback& InMsg)
{
	if (mm::String::Equals(InMsg.Notify->Name, GF_ASM_NOTIFY_NAME_WEAPON_CHANGE))
	{
		if (NotifyPack and bWeaponChangeAnim)
		{
			const char* Data = InMsg.Notify->Data.String;
			float Duration = 1.0f;

			if (mm::String::StartsWith(Data, "fadein_"))
			{
				Duration = mm::String::ToFloat(Data + 7);
			}
			else if (mm::String::StartsWith(Data, "fadeout_"))
			{
				Duration = mm::String::ToFloat(Data + 8);
			}

			for (const fw::EffectNotify& EffectNotify : NotifyPack->GetNotifies())
			{
				if (EffectNotify.Type == fw::EffectNotifyType_WeaponChange)
				{
					GfComEffectCasterEffectParams Params;

					Params.Name = EffectNotify.EffectName;
					Params.AttachType = EffectNotify.AttachType;
					Params.Position = EffectNotify.Position;
					Params.Rotation = EffectNotify.Rotation;
					Params.Scale = EffectNotify.Scale;
					Params.Duration = Duration;
					Params.bGlobalPosition = EffectNotify.bGlobalPosition;
					Params.bGlobalRotation = EffectNotify.bGlobalRotation;
					Params.bGlobalScale = EffectNotify.bGlobalScale;
					Params.bGlobalSpeed = EffectNotify.bGlobalSpeed;
					Params.bWeaponAlpha = EffectNotify.bWeaponAlpha;

					if (not EffectNotify.bGlobalScale)
					{
						Params.Scale *= CasterScale;
					}

					StartEffect(Params, EffectNotify.BoneName);
				}
			}
		}
	}
}

void GfComEffectCaster::ProcMsgFxCancel(fw::MessageObj* InSender, GfMsgFxCancel& InMsg)
{
	if (not NotifyPack)
	{
		return;
	}

	for (const fw::EffectNotify& EffectNotify : NotifyPack->GetNotifies())
	{
		if (EffectNotify.bCancelable)
		{
			EndEffect(EffectNotify.Handle);
		}
	}
}

void GfComEffectCaster::ProcMsgFxFootPrint(fw::MessageObj* InSender, GfMsgFxFootprint& InMsg)
{
	if (not GfObjUtil::IsGhost(GetObjHandle()))
	{
		EmitFootstepEffect(InMsg.GroundIndex, InMsg.bRapidMove);
	}
}

void GfComEffectCaster::ProcMsgFxHit(fw::MessageObj* InSender, GfMsgFxHit& InMsg)
{
	GfObjAcc ObjAcc(GetObjHandle());
	static constexpr uint32 AttributeIndexTable[] = { 8, 0, 1, 2, 3, 4, 5, 6, 7 };
	uint32 AttributeIndex = AttributeIndexTable[InMsg.Attribute];
	const char* EffectName = nullptr;
	mm::Vec3 RotationAngles = mm::Vec3::Zero;

	if (InMsg.EffectId)
	{
		if (uint32 EffectType = BTL_HitEffect_type(InMsg.EffectId, InMsg.DamageIndex))
		{
			InMsg.EffectType = EffectType;
		}

		EffectName = mm::String::NullIfEmpty(BTL_HitEffect_name(InMsg.EffectId, InMsg.DamageIndex));
		RotationAngles.X = mm::Math::DegToRad(BTL_HitEffect_x(InMsg.EffectId, InMsg.DamageIndex));
		RotationAngles.Y = mm::Math::DegToRad(BTL_HitEffect_y(InMsg.EffectId, InMsg.DamageIndex));
		RotationAngles.Z = mm::Math::DegToRad(BTL_HitEffect_z(InMsg.EffectId, InMsg.DamageIndex));
	}

	if (InMsg.bAbsorb)
	{
		EffectName = "cmn_001_030";
	}
	else if (InMsg.bReflect)
	{
		EffectName = "cmn_001_031";
	}
	else if (ObjAcc.GetType() == GfObjType_Enemy)
	{
		if (not EffectName)
		{
			EffectName = "cmn_001_022";
		}
	}
	else
	{
		if (not EffectName)
		{
			switch (InMsg.EffectType)
			{
				case 1:
				{
					if (InMsg.bArt)
					{
						static constexpr const char* EffectNameTable[] =
						{
							"cmn_001_000",
							"cmn_001_001",
							"cmn_001_002",
							"cmn_001_003",
							"cmn_001_004",
							"cmn_001_005",
							"cmn_001_006",
							"cmn_001_007",
							"cmn_001_008",
						};

						EffectName = EffectNameTable[AttributeIndex];
					}
					else
					{
						EffectName = "cmn_001_021";
					}

					break;
				}
				case 2:
				{
					if (InMsg.bArt)
					{
						static constexpr const char* EffectNameTable[] =
						{
							"cmn_002_000",
							"cmn_002_001",
							"cmn_002_002",
							"cmn_002_003",
							"cmn_002_004",
							"cmn_002_005",
							"cmn_002_006",
							"cmn_002_007",
							"cmn_002_008",
						};

						EffectName = EffectNameTable[AttributeIndex];
					}
					else
					{
						EffectName = "cmn_001_020";
					}

					break;
				}
				case 3:
				{
					static constexpr const char* EffectNameTable[] =
					{
						"cmn_003_000",
						"cmn_003_001",
						"cmn_003_002",
						"cmn_003_003",
						"cmn_003_004",
						"cmn_003_005",
						"cmn_003_006",
						"cmn_003_007",
						"cmn_003_008",
					};

					EffectName = EffectNameTable[AttributeIndex];

					break;
				}
			}
		}
	}

	if (not EffectName)
	{
		return;
	}

	const fw::Transform& ObjTransform = ObjAcc.GetWorldTransform();
	fw::EffectParams EffectParams;
	mm::Quat Rotation = mm::Quat::Identity;

	if (InMsg.bAbsorb or InMsg.bReflect)
	{
		Rotation = mm::Quat::Identity;
	}
	else if (mm::Vec3::IsNearlyZero(RotationAngles))
	{
		if (InMsg.EffectType == 1)
		{
			GfObjHandle WeaponObjHandle = GfMountManager::GetWeaponObjHandle(GetObjHandle(), GF_HAND_RIGHT);

			if (GfObj* WeaponObj = GfObjUtil::GetObj(WeaponObjHandle))
			{
				if (GfComEffectCaster* WeaponEffectCasterComponent = WeaponObj->GetEffectCasterComponent())
				{
					mm::Vec3 WeaponPos = mm::Mat44::GetTranslation(WeaponEffectCasterComponent->WeaponMatrix);
					mm::Vec3 PrevWeaponPos = mm::Mat44::GetTranslation(WeaponEffectCasterComponent->PrevWeaponMatrix);
					mm::Vec3 WeaponVec = WeaponPos - ObjTransform.Position;
					mm::Vec3 SwingVec = PrevWeaponPos - WeaponPos;
					float Yaw = 0.0f;
					float Roll = 0.0f;

					if (not mm::Vec3::IsNearlyZero(mm::Vec3::VecXZ(WeaponVec)) and not mm::Vec3::IsNearlyZero(mm::Vec3::VecXZ(SwingVec)))
					{
						mm::Vec3 WeaponDirXZ = mm::Vec3::NormalizeXZ(WeaponVec);
						mm::Vec3 SwingDirXZ = mm::Vec3::NormalizeXZ(SwingVec);
						mm::Vec3 SwingDir = mm::Vec3::Normalize(SwingVec);

						Yaw = mm::Vec3::Angle(WeaponDirXZ, SwingDirXZ);

						if (mm::Vec3::Dot(WeaponDirXZ, SwingDirXZ) < 0.0f)
						{
							Yaw = -Yaw;
						}

						Roll = mm::Vec3::Angle(SwingDirXZ, SwingDir);
					}

					Rotation = mm::Quat::RollPitchYaw(mm::Vec3(0.0f, -(Yaw + MM_HALF_PI), Roll));
				}
			}
		}
		else
		{
			Rotation = mm::Quat::Yaw(MM_PI);
		}
	}
	else
	{
		Rotation = mm::Quat::YawPitchRoll(RotationAngles);
	}

	mm::Mat44::SetRotationInline(EffectParams.Matrix, mm::Mat44::Rotation(mm::Quat::Mul(Rotation, ObjTransform.Rotation)));
	mm::Mat44::SetTranslationInline(EffectParams.Matrix, InMsg.Position);

	if (GetObjHandle() == GfGameManager::GetPartyLeader())
	{
		EffectParams.Importance = 1;
	}

	fw::EffectPack* EffectPack = GetEffectPack(EffectName);
	fw::EffectHandle EffectHandle = fw::EffectManager::Get().Create(EffectName, EffectParams, EffectPack);

	if (not EffectHandle)
	{
		return;
	}

	fw::EffectManager::Get().SetViewIndex(EffectHandle, ViewIndex);
}

void GfComEffectCaster::ProcMsgFxCombo(fw::MessageObj* InSender, GfMsgFxCombo& InMsg)
{
	GfComEffectCasterEffectParams Params;

	Params.Name = InMsg.EffectName;
	Params.AttachType = (fw::EffectAnimAttachType)SP_ATTACH_TYPE_COMBO;
	Params.bAnimationSpeed = false;

	InMsg.EffectHandle = StartEffect(Params, nullptr);
}

void GfComEffectCaster::ProcMsgFxComboBuff(fw::MessageObj* InSender, GfMsgFxComboBuff& InMsg)
{
	GfComEffectCasterEffectParams Params;

	Params.Name = InMsg.EffectName;
	Params.AttachType = fw::EffectAnimAttachType_Follow;
	Params.Scale = CasterScale;

	InMsg.EffectHandle = StartEffect(Params, nullptr);
}

void GfComEffectCaster::ProcMsgFxWeapon(fw::MessageObj* InSender, GfMsgFxWeapon& InMsg)
{
	if (not NotifyPack)
	{
		return;
	}

	for (const fw::EffectNotify& EffectNotify : NotifyPack->GetNotifies())
	{
		if (EffectNotify.Type == fw::EffectNotifyType_Combat)
		{
			if (InMsg.bDetach)
			{
				EndEffect(EffectNotify.Handle);
			}
			else
			{
				GfComEffectCasterEffectParams Params;

				if (EffectNotify.AttachType == fw::EffectAnimAttachType_Follow)
				{
					Params.Caster = Caster;
				}

				Params.Name = EffectNotify.EffectName;
				Params.AttachType = EffectNotify.AttachType;
				Params.Position = EffectNotify.Position;
				Params.Rotation = EffectNotify.Rotation;
				Params.Scale = EffectNotify.Scale;
				Params.bGlobalPosition = EffectNotify.bGlobalPosition;
				Params.bGlobalRotation = EffectNotify.bGlobalRotation;
				Params.bGlobalScale = EffectNotify.bGlobalScale;
				Params.bGlobalSpeed = EffectNotify.bGlobalSpeed;
				Params.bWeaponAlpha = EffectNotify.bWeaponAlpha;
				Params.bWeaponEffect = true;
				Params.bAnimationSpeed = true;

				if (not EffectNotify.bGlobalScale)
				{
					Params.Scale *= CasterScale;
				}

				StartEffect(Params, EffectNotify.BoneName);
			}
		}
	}
}

void GfComEffectCaster::ProcMsgFxRimBloom(fw::MessageObj* InSender, GfMsgFxRimBloom& InMsg)
{
	if (RimBloomElapsed < 0.0f or InMsg.bOverride)
	{
		bRimBloomLoop = true;
		RimBloomId = InMsg.RimBloomId;
		RimBloomElapsed = 0.0f;
		RimBloomFadeTime = -1.0f;

		InMsg.bStarted = true;
	}
}

void GfComEffectCaster::ProcMsgFxRimBloomEnd(fw::MessageObj* InSender, GfMsgFxRimBloomEnd& InMsg)
{
	bRimBloomLoop = false;

	if (RimBloomFadeTime == -1.0f)
	{
		RimBloomFadeTime = RimBloomElapsed;
	}
}

void GfComEffectCaster::ProcMsgFxRimBloomTarget(fw::MessageObj* InSender, GfMsgFxRimBloomTarget& InMsg)
{
	RimBloomId = GfRimBloomId_Target;
	bRimBloomLoop = false;
	RimBloomElapsed = 0.0f;
	RimBloomFadeTime = -1.0f;
}

void GfComEffectCaster::ProcMsgFxWaterSplash(fw::MessageObj* InSender, GfMsgFxWaterSplash& InMsg)
{
	if (not GfObjUtil::IsGhost(GetObjHandle()))
	{
		EmitWaterSplashEffect(InMsg.bBig);
	}
}

void GfComEffectCaster::ProcMsgFxFootPrintEvent(fw::MessageObj* InSender, GfMsgFxFootprintEvent& InMsg)
{
	fw::EffectParams EffectParams;

	if (not GetPointMatrix(InMsg.bRight ? "EFP_WLK_001" : "EFP_WLK_101", EffectParams.Matrix))
	{
		return;
	}

	mm::Vec3 Position = mm::Mat44::GetTranslation(EffectParams.Matrix);
	fw::ColiQueryResult QueryResult;
	fw::ColiQueryParams QueryParams;

	QueryParams.Type = fw::ColiQueryType_ResultOne;
	QueryParams.Flags = fw::ColiQueryFlag_Grand | fw::ColiQueryFlag_GrandChar;

	if (fw::ColiQuery::TestLineChar(QueryResult, Position + mm::Vec3(0.0f, 10.0f, 0.0f), Position - mm::Vec3(0.0f, 10.0f, 0.0f), QueryParams))
	{
		EffectParams.Color = mm::Col4::FromRGBA(QueryResult.Hits[0].Material->Color);
	}

	fw::EffectHandle EffectHandle = fw::EffectManager::Get().Create("cmn_100_000", EffectParams);

	if (ViewIndex != 0)
	{
		fw::EffectManager::Get().SetViewIndex(EffectHandle, ViewIndex);
	}
}

void GfComEffectCaster::Setup(const GfComEffectCasterParams& InParams)
{
	Type = InParams.Type;
	LayerIndex = InParams.LayerIndex;
	ViewIndex = InParams.ViewIndex;
	CasterScale = InParams.Scale;
	EffectPack = CreateEffectPack(GfObjUtil::GetEffectResource(GetObjHandle()));

	mm::InlineVector<const char*, 128> ResourcePaths;

	GfAssetManager::GetResourcePathsByExtension(InParams.AssetHandle, ResourcePaths, ".wiefb");

	for (const char* ResourcePath : ResourcePaths)
	{
		if (GfAssetResource* Resource = GfAssetManager::GetResource(InParams.AssetHandle, ResourcePath))
		{
			const char* AssetPath = Resource->GetAssetPath();
			uint32 WeaponTypeIndex = mm::String::FindFront(AssetPath, '_');
			uint32 WeaponTypeId = 0;

			if (WeaponTypeIndex != NO_INDEX)
			{
				const char WeaponTypeName[] =
				{
					AssetPath[WeaponTypeIndex + 1],
					AssetPath[WeaponTypeIndex + 2],
					'\0',
				};

				WeaponTypeId = mm::String::ToInt(WeaponTypeName);
			}

			GfComEffectCasterWeaponEffectPackInfo& WeaponEffectPackInfo = WeaponEffectPackInfos.Add();

			WeaponEffectPackInfo.EffectPack = CreateEffectPack(Resource);
			WeaponEffectPackInfo.WeaponTypeId = WeaponTypeId;
		}
	}

	SetupPoint(InParams);

	if (not Caster)
	{
		SetupCaster(InParams);
	}

	SetupWeaponTrail(GfWeaponTypeId_GrailSword);

	if (GfComAsm* AsmComponent = GetObj()->GetAsmComponent())
	{
		AsmComponent->SetCallback(GfAsmNotifyLayer_Effect, GF_ASM_NOTIFY_NAME_EFFECT, GfAsmCallback(this, &GfComEffectCaster::AsmCallback));
	}
	else if (GfComEventAnim* EventAnimComponent = GetObj()->GetEventAnimComponent())
	{
		EventAnimComponent->SetCallback(GfAsmNotifyLayer_Effect, GF_ASM_NOTIFY_NAME_EFFECT, GfEventAnimAsmCallback(this, &GfComEffectCaster::EventAnimCallback));
	}

	if (GfExtendPacking* ExtendPacking = GfAssetManager::GetExtendPacking(InParams.AssetHandle))
	{
		NotifyPack = ExtendPacking->GetEffectNotifyPack();

		if (NotifyPack)
		{
			for (const fw::EffectNotify& EffectNotify : NotifyPack->GetNotifies())
			{
				if (EffectNotify.Type == fw::EffectNotifyType_Setup)
				{
					GfComEffectCasterEffectParams Params;

					if (EffectNotify.AttachType == fw::EffectAnimAttachType_Follow)
					{
						Params.Caster = Caster;
					}

					Params.Name = EffectNotify.EffectName;
					Params.Position = EffectNotify.Position;
					Params.Rotation = EffectNotify.Rotation;
					Params.Scale = EffectNotify.Scale;
					Params.bGlobalPosition = EffectNotify.bGlobalPosition;
					Params.bGlobalRotation = EffectNotify.bGlobalRotation;
					Params.bGlobalScale = EffectNotify.bGlobalScale;
					Params.bGlobalSpeed = EffectNotify.bGlobalSpeed;
					Params.bWeaponAlpha = EffectNotify.bWeaponAlpha;

					if (not EffectNotify.bGlobalScale)
					{
						Params.Scale *= CasterScale;
					}

					StartEffect(Params, EffectNotify.BoneName);
				}
				else if (EffectNotify.Type == fw::EffectNotifyType_WeaponChange)
				{
					bWeaponChangeAnim = true;
				}
			}
		}
	}
}

void GfComEffectCaster::Update(const fw::UpdateInfo& InUpdateInfo)
{
	GfObjHandle PartyLeaderObjHandle = GfGameManager::GetPartyLeader();
	float AnimationSpeed = 1.0f;

	if (GfComAsm* AsmComponent = GetObj()->GetAsmComponent())
	{
		if (const char* AsmState = AsmComponent->GetState())
		{
			AnimationState = AsmState;
		}

		AnimationTime = AsmComponent->GetLocalTime();

		float Speed = AsmComponent->GetSpeed();

		AnimationSpeed = mm::Math::Max(Speed * InUpdateInfo.GameUpdateSpeed, MM_SMALL_FLOAT);
	}

	fw::EffectManager& EffectManager = fw::EffectManager::Get();
	GfObjAcc ObjAcc(GetObj());
	uint32 DriverWeaponTypeId = 0;

	if (Type == GfComEffectCasterType_Driver)
	{
		DriverWeaponTypeId = GfDataWeapon::GetAsmWeaponTypeId(GfDataObjAcc(ObjAcc.GetHandle()).GetWeaponTypeId());
	}

	for (auto Iter = Effects.Iter(); Iter; ++Iter)
	{
		GfComEffectCasterEffect& Effect = *Iter;
		GfComEffectCaster* UseCasterComponent = this;

		if (Effect.WeaponObjHandle)
		{
			if (GfObj* WeaponObj = GfObjUtil::GetObj(Effect.WeaponObjHandle))
			{
				UseCasterComponent = WeaponObj->GetEffectCasterComponent();
			}
		}

		if (Effect.bUpdate)
		{
			if (Effect.TargetObjHandle)
			{
				GfObjAcc TargetObjAcc(Effect.TargetObjHandle);

				if (GfObj* TargetObj = TargetObjAcc.GetObj())
				{
					if (GfComEffectCaster* TargetCasterComponent = TargetObj->GetEffectCasterComponent())
					{
						UpdateEffect(TargetCasterComponent, Effect, Effect.TargetObjHandle == PartyLeaderObjHandle);
					}
				}
			}
			else
			{
				if (Caster)
				{
					UpdateEffect(UseCasterComponent, Effect, GetObjHandle() == PartyLeaderObjHandle);
				}
			}
		}

		if (UseCasterComponent)
		{
			float Alpha;

			if (ObjAcc.IsDispAny())
			{
				Alpha = ObjAcc.GetAlpha();
			}
			else
			{
				Alpha = 0.0f;
			}

			if (Effect.bWeaponAlpha)
			{
				switch (Effect.AttachType)
				{
					case fw::EffectAnimAttachType_WeaponRightFollow:
					case fw::EffectAnimAttachType_WeaponRightFree:
					case fw::EffectAnimAttachType_WeaponLeftFollow:
					case fw::EffectAnimAttachType_WeaponLeftFree:
					{
						GfObjAcc UseObjAcc(UseCasterComponent->GetObj());

						if (UseObjAcc.IsDispAny())
						{
							Alpha = UseObjAcc.GetAlpha();
						}
						else
						{
							Alpha = 0.0f;
						}

						break;
					}
				}
			}

			if (Effect.bWeaponEffect and DriverWeaponTypeId == GfWeaponTypeId_GrailSword)
			{
				Alpha = 0.0f;
			}

			EffectManager.SetAlpha(Effect.Handle, Alpha);
		}

		float Speed = Effect.Speed;

		if (Effect.bGlobalSpeed)
		{
			Speed *= EffectManager.GetGlobalSpeed();
		}
		else if (Effect.bAnimationSpeed)
		{
			Speed *= AnimationSpeed;
		}
		else
		{
			Speed *= InUpdateInfo.GameUpdateSpeed;
		}

		EffectManager.SetSpeed(Effect.Handle, Speed);

		if (Effect.TimerElapsed >= 0.0f)
		{
			Effect.TimerElapsed += Speed * InUpdateInfo.ElapsedRealTime;
		}

		if (Effect.Elapsed >= 0.0f and Effect.Duration >= 0.0f)
		{
			Effect.Elapsed += InUpdateInfo.ElapsedGameTime * ml::FRAME_RATE * (Effect.bAnimationSpeed ? AnimationSpeed : InUpdateInfo.GameUpdateSpeed);

			if (Effect.Elapsed >= Effect.Duration)
			{
				EndEffect(Effect.Handle);

				Effect.Elapsed = -1.0f;
			}
		}

		if (not EffectManager.IsAlive(Effect.Handle))
		{
			if (Effect.BoneFrame)
			{
				Effect.BonePointPack->DestroyBoneFrame(Effect.BoneName);
			}

			Iter.RemoveCurrent();
		}
	}

	if (mm::OneOf(Type, GfComEffectCasterType_DriverWeapon, GfComEffectCasterType_EnemyWeapon))
	{
		PrevWeaponMatrix = WeaponMatrix;

		if (not GetPointMatrix("EFP_WPN_001", WeaponMatrix))
		{
			WeaponMatrix = mm::Mat44::Identity;
		}
	}

	if (IsRimBloom())
	{
		if (GfComModel* ModelComponent = GetObj()->GetModelComponent())
		{
			if (fw::ModelObj* ModelObj = ModelComponent->GetModelObj())
			{
				RimBloomElapsed += AnimationSpeed * InUpdateInfo.ElapsedRealTime;

				ml::SceneAccRimBloom RimBloomAcc(ModelObj->GetSceneObj());

				float Time = RimBloomElapsed;
				float FadeAlpha = 1.0f;
				float Duration;
				float LoopStart;
				float LoopEnd;
				mm::Col3 Color;

				EffectManager.GetRimBloomParams(RimBloomId, Duration, LoopStart, LoopEnd, Color);

				if (LoopStart > 0.0f and LoopEnd > 0.0f)
				{
					if (bRimBloomLoop)
					{
						if (RimBloomElapsed >= LoopEnd)
						{
							RimBloomElapsed = LoopStart + mm::Math::Fmod(RimBloomElapsed - LoopEnd, LoopEnd - LoopStart);
						}

						Time = RimBloomElapsed;
					}
					else
					{
						FadeAlpha = 1.0f - ((RimBloomElapsed - RimBloomFadeTime) / (Duration - LoopEnd));
						Duration = Duration - LoopEnd + RimBloomFadeTime;
						Time = RimBloomFadeTime;
					}
				}

				float BlackRatio;
				float Emissive;
				float Power;

				if (RimBloomElapsed >= Duration)
				{
					BlackRatio = 0.0f;
					Emissive = 0.0f;
					Power = 0.0f;

					RimBloomElapsed = -1.0f;
				}
				else
				{
					EffectManager.GetRimBloomValue(RimBloomId, 2, Time, BlackRatio);
					EffectManager.GetRimBloomValue(RimBloomId, 0, Time, Emissive);
					EffectManager.GetRimBloomValue(RimBloomId, 1, Time, Power);

					BlackRatio = BlackRatio * FadeAlpha;
					Emissive = Emissive * FadeAlpha;
					Power = Power + ((1.0f - FadeAlpha) * (1.0f - Power));
				}

				RimBloomAcc.SetColor(Color);
				RimBloomAcc.SetBlackRatio(BlackRatio);
				RimBloomAcc.SetEmissive(Emissive);
				RimBloomAcc.SetPower(Power);
			}
		}
	}

	if (Type == GfComEffectCasterType_Driver)
	{
		SetupWeaponTrail(DriverWeaponTypeId);
	}
}

void GfComEffectCaster::SetupPoint(const GfComEffectCasterParams& InParams)
{
	uint32 FileIndex = NO_INDEX;

	switch (Type)
	{
		case GfComEffectCasterType_Driver:
		case GfComEffectCasterType_Blade:
			FileIndex = GfAssetFileIndex_Pc_EffectPoint;
			break;
		case GfComEffectCasterType_Enemy:
		case GfComEffectCasterType_Npc:
		case GfComEffectCasterType_Mob:
			FileIndex = GfAssetFileIndex_Npc_EffectPoint;
			break;
		case GfComEffectCasterType_DriverWeapon:
			FileIndex = GfAssetFileIndex_Weapon_EffectPoint;
			break;
		case GfComEffectCasterType_Gimmick:
			FileIndex = GfAssetFileIndex_Gmk_EffectPoint;
			break;
		case GfComEffectCasterType_EnemyWeapon:
		case GfComEffectCasterType_EventObj:
			FileIndex = GfAssetFileIndex_Obj_EffectPoint;
			break;
	}

	if (FileIndex == NO_INDEX)
	{
		return;
	}

	GfAssetResource* Resource = GfAssetManager::GetResource(InParams.AssetHandle, FileIndex);

	if (not Resource)
	{
		return;
	}

	fw::EffectPointPackParams Params;

	Params.LayerIndex = InParams.LayerIndex;
	Params.Scale = 1.0f;

	if (GfComModel* ModelComponent = GetObj()->GetModelComponent())
	{
		Params.CreateBoneFrameDelegate.Bind(ModelComponent, &GfComModel::CreateBoneFrame);
		Params.DestroyBoneFrameDelegate.Bind(ModelComponent, &GfComModel::DestroyBoneFrame);
		Params.ModelObj = ModelComponent->GetModelObj();
	}

	Params.MemHandle = fw::Mem_Proc;
	Params.BinData = Resource->GetAssetData();
	Params.BinSize = Resource->GetAssetSize();

	PointPack = mm::New<fw::EffectPointPack>(MM_TAG_ALLOC(fw::Mem_Proc), Params);
}

void GfComEffectCaster::SetupCaster(const GfComEffectCasterParams& InParams)
{
	GfComTransform* TransformComponent = GetObj()->GetTransformComponent();

	Caster = mm::New<GfEffectCaster>(MM_TAG_ALLOC(fw::Mem_Proc), PointPack, LayerIndex);

	if (Caster)
	{
		Caster->SetFrame(TransformComponent->GetFrame());
		Caster->SetComponent(this);
	}
}

void GfComEffectCaster::SetupWeaponTrail(uint32 InWeaponTypeId)
{
	if (TrailWeaponTypeId == InWeaponTypeId)
	{
		return;
	}

	if (Type == GfComEffectCasterType_Driver)
	{
		if (Caster)
		{
			GfAssetHandle AssetHandle = GfObjUtil::GetAssetHandle(GetObjHandle());
			mm::InlineVector<const char*, 128> ResourcePaths;

			GfAssetManager::GetResourcePathsByExtension(AssetHandle, ResourcePaths, ".wiswt");

			for (const char* ResourcePath : ResourcePaths)
			{
				if (GfAssetResource* Resource = GfAssetManager::GetResource(AssetHandle, ResourcePath))
				{
					const char* AssetPath = Resource->GetAssetPath();
					uint32 WeaponTypeIndex = mm::String::FindFront(AssetPath, '_');

					if (WeaponTypeIndex != NO_INDEX)
					{
						const char WeaponTypeName[] =
						{
							AssetPath[WeaponTypeIndex + 1],
							AssetPath[WeaponTypeIndex + 2],
							'\0',
						};

						if (InWeaponTypeId == mm::String::ToInt(WeaponTypeName))
						{
							Caster->SetSwtData(Resource->GetAssetData(), Resource->GetAssetSize());

							TrailWeaponTypeId = InWeaponTypeId;

							break;
						}
					}
				}
			}
		}
	}
	else
	{
		GfAssetHandle AssetHandle = GfObjUtil::GetAssetHandle(GetObjHandle());
		mm::InlineVector<const char*, 128> ResourcePaths;

		if (GfAssetManager::GetResourcePathsByExtension(AssetHandle, ResourcePaths, ".wiswt"))
		{
			if (GfAssetResource* Resource = GfAssetManager::GetResource(AssetHandle, ResourcePaths[0]))
			{
				Caster->SetSwtData(Resource->GetAssetData(), Resource->GetAssetSize());

				TrailWeaponTypeId = InWeaponTypeId;
			}
		}
	}
}

fw::EffectPack* GfComEffectCaster::CreateEffectPack(GfAssetResource* InResource)
{
	if (not InResource)
	{
		return nullptr;
	}

	return fw::EffectPack::Create(InResource->GetAssetData(), InResource->GetAssetSize(), InResource->GetAssetPath(), false);
}

fw::EffectPack* GfComEffectCaster::GetEffectPack(const char* InEffectName)
{
	if (mm::String::StartsWith(InEffectName, "cmn"))
	{
		return nullptr;
	}

	uint32 WeaponTypeId = GfDataWeapon::GetEffectWeaponTypeId(GfDataObjAcc(GetObjHandle()).GetWeaponTypeId());

	for (const GfComEffectCasterWeaponEffectPackInfo& WeaponEffectPackInfo : WeaponEffectPackInfos)
	{
		if (WeaponEffectPackInfo.WeaponTypeId == WeaponTypeId)
		{
			if (WeaponEffectPackInfo.EffectPack and WeaponEffectPackInfo.EffectPack->FindBinData(InEffectName))
			{
				return WeaponEffectPackInfo.EffectPack;
			}
		}
	}

	return EffectPack;
}

fw::EffectPack* GfComEffectCaster::GetEffectPack()
{
	return EffectPack;
}

bool GfComEffectCaster::GetEffectPacks(mm::InlineVector<fw::EffectPack*, 8>& OutEffectPacks)
{
	if (EffectPack)
	{
		OutEffectPacks.Add(EffectPack);
	}

	return not OutEffectPacks.IsEmpty();
}

bool GfComEffectCaster::GetWeaponEffectPacks(mm::InlineVector<fw::EffectPack*, 8>& OutEffectPacks, uint32 InWeaponTypeId)
{
	for (const GfComEffectCasterWeaponEffectPackInfo& WeaponEffectPackInfo : WeaponEffectPackInfos)
	{
		if (WeaponEffectPackInfo.WeaponTypeId == InWeaponTypeId)
		{
			OutEffectPacks.Add(WeaponEffectPackInfo.EffectPack);
		}
	}

	return not OutEffectPacks.IsEmpty();
}

bool GfComEffectCaster::IsValidEffectName(const char* InEffectName)
{
	if (mm::String::Contains(InEffectName, "monado"))
	{
		GfDataObjAcc DataAcc(GetObjHandle());

		if (DataAcc.GetWeaponTypeId() != GfWeaponTypeId_Monado)
		{
			return false;
		}
	}

	return true;
}

bool GfComEffectCaster::IsDynamicNotifyEffect(GfEffectActId InActionId)
{
	if (mm::OneOf(InActionId, GfEffectActId_None, GfEffectActId_Fall))
	{
		return false;
	}

	return true;
}

void GfComEffectCaster::AddEventMount(const GfComEffectCasterEventMountParams& InParams)
{
	if (not InParams.EffectHandle)
	{
		return;
	}

	GfComEffectCasterEventMount& EventMount = EventMounts.Add();

	if (InParams.bBone)
	{
		if (PointPack)
		{
			EventMount.Frame = PointPack->CreateBoneFrame(InParams.Name);
		}
		else
		{
			if (GfComModel* ModelComponent = GetObj()->GetModelComponent())
			{
				EventMount.Frame = ModelComponent->CreateBoneFrame(InParams.Name);
			}
		}
	}

	EventMount.EffectHandle = InParams.EffectHandle;
	EventMount.Name = InParams.Name;
	EventMount.Offset = InParams.Offset;
	EventMount.bLocal = InParams.bLocal;
	EventMount.bBone = InParams.bBone;
	EventMount.bIgnoreRotation = InParams.bIgnoreRotation;
}

void GfComEffectCaster::RemoveEventMount(fw::EffectHandle InEffectHandle)
{
	int32 Index = EventMounts.IndexOfWhere([InEffectHandle](const GfComEffectCasterEventMount& IterEventMount)
	{
		return IterEventMount.EffectHandle == InEffectHandle;
	});

	if (Index == NO_INDEX)
	{
		return;
	}

	GfComEffectCasterEventMount& EventMount = EventMounts[Index];

	if (EventMount.bBone)
	{
		if (PointPack)
		{
			PointPack->DestroyBoneFrame(EventMount.Name);
		}
		else
		{
			if (GfComModel* ModelComponent = GetObj()->GetModelComponent())
			{
				ModelComponent->DestroyBoneFrame(EventMount.Name);
			}
		}
	}

	EventMounts.RemoveAt(Index);
}

void GfComEffectCaster::UpdateEventMounts()
{
	fw::EffectManager& EffectManager = fw::EffectManager::Get();

	for (auto Iter = EventMounts.Iter(); Iter; ++Iter)
	{
		const GfComEffectCasterEventMount& EventMount = *Iter;

		if (Caster)
		{
			mm::Mat44 WorldMatrix = Caster->GetWorldMatrix();

			if (not EventMount.Name.IsEmpty())
			{
				if (EventMount.bBone and EventMount.Frame)
				{
					WorldMatrix = EventMount.Frame->GetSyncedWorldMatrix();
				}
				else if (PointPack)
				{
					uint32 PointIndex = PointPack->GetIndex(EventMount.Name);
					mm::Mat44 PointMatrix = PointPack->GetMatrix(PointIndex);

					WorldMatrix = mm::Mat44::Mul(PointMatrix, WorldMatrix);
				}
			}

			mm::Vec3 Offset = EventMount.Offset;

			if (not EventMount.bLocal)
			{
				Offset = mm::Mat44::TransformDir(WorldMatrix, Offset);
			}

			mm::Mat44::TranslateInline(WorldMatrix, Offset);

			if (EventMount.bIgnoreRotation)
			{
				EffectManager.SetPosition(EventMount.EffectHandle, mm::Mat44::GetTranslation(WorldMatrix));
			}
			else
			{
				EffectManager.SetMatrix(EventMount.EffectHandle, WorldMatrix);
			}
		}

		if (not EffectManager.IsAlive(EventMount.EffectHandle))
		{
			if (EventMount.bBone)
			{
				if (PointPack)
				{
					PointPack->DestroyBoneFrame(EventMount.Name);
				}
				else
				{
					if (GfComModel* ModelComponent = GetObj()->GetModelComponent())
					{
						ModelComponent->DestroyBoneFrame(EventMount.Name);
					}
				}
			}

			Iter.RemoveCurrent();
		}
	}
}

fw::EffectHandle GfComEffectCaster::StartEffect(const GfComEffectCasterEffectParams& InParams, const char* InBoneName)
{
	if (GfObjUtil::IsGhost(GetObjHandle()))
	{
		return fw::EffectHandle();
	}

	if (Effects.IsFull())
	{
		return fw::EffectHandle();
	}

	if (InParams.ActionId == GfEffectActId_Fast and not bRapidMove)
	{
		return fw::EffectHandle();
	}

	GfComEffectCasterEffect Effect;

	if (InParams.Duration < 0.0f)
	{
		Effect.Elapsed = -1.0f;
		Effect.Duration = -1.0f;
	}
	else
	{
		Effect.Elapsed = 0.0f;
		Effect.Duration = InParams.Duration;
	}

	if (InBoneName)
	{
		Effect.BoneName = InBoneName;
	}

	Effect.WeaponTrailIndex = InParams.WeaponTrailIndex;
	Effect.AttachType = InParams.AttachType;
	Effect.bAnimationSpeed = InParams.bAnimationSpeed;
	Effect.bGlobalSpeed = InParams.bGlobalSpeed;
	Effect.bWeaponAlpha = InParams.bWeaponAlpha;
	Effect.bWeaponEffect = InParams.bWeaponEffect;
	Effect.Position = InParams.Position;
	Effect.Rotation = InParams.Rotation;
	Effect.Scale = InParams.Scale;
	Effect.bGlobalPosition = InParams.bGlobalPosition;
	Effect.bGlobalRotation = InParams.bGlobalRotation;
	Effect.bGlobalScale = InParams.bGlobalScale;
	Effect.Name = InParams.Name;
	Effect.ActionId = InParams.ActionId;
	Effect.Speed = InParams.Speed;

	uint32 WeaponTagIndex = Effect.Name.FindFront("<wp>");

	if (WeaponTagIndex != NO_INDEX)
	{
		GfDataObjAcc DataAcc(GetObjHandle());
		GfAttribute Attribute = DataAcc.GetAttribute();

		Effect.Name.Remove(WeaponTagIndex, 4);
		Effect.Name.Append(GfGameUtil::GetAttributeName(Attribute));
	}

	if (IsValidEffectName(Effect.Name))
	{
		fw::EffectPack* EffectPack = GetEffectPack(Effect.Name);
		const char* EffectName = nullptr;

		if (IsDynamicNotifyEffect(Effect.ActionId))
		{
			if (not GetGroundEffectName(Effect.ActionId, EffectName))
			{
				return fw::EffectHandle();
			}
		}
		else
		{
			EffectName = Effect.Name;
		}

		Effect.Handle = fw::EffectManager::Get().Create(EffectName, EffectPack);
	}

	if (not Effect.Handle)
	{
		return fw::EffectHandle();
	}

	fw::EffectPointPack* UsePointPack = PointPack;
	GfComEffectCaster* UseCasterComponent = this;
	GfEffectCaster* UseCaster = nullptr;

	fw::EffectManager::Get().SetViewIndex(Effect.Handle, ViewIndex);

	switch (InParams.AttachType)
	{
		case fw::EffectAnimAttachType_Follow:
		case fw::EffectAnimAttachType_FollowNoUpdate:
		{
			Effect.bUpdate = InParams.AttachType != fw::EffectAnimAttachType_FollowNoUpdate;

			UseCaster = InParams.Caster;

			break;
		}
		case fw::EffectAnimAttachType_Free:
		{
			break;
		}
		case fw::EffectAnimAttachType_WeaponRightFollow:
		case fw::EffectAnimAttachType_WeaponRightFree:
		{
			Effect.WeaponObjHandle = GfGameUtil::GetDriverWeaponRight(GetObjHandle());

			if (GfObj* WeaponObj = GfObjUtil::GetObj(Effect.WeaponObjHandle))
			{
				UseCasterComponent = WeaponObj->GetEffectCasterComponent();

				if (UseCasterComponent)
				{
					UsePointPack = UseCasterComponent->PointPack;

					if (InParams.AttachType == fw::EffectAnimAttachType_WeaponRightFollow)
					{
						UseCaster = UseCasterComponent->Caster;
					}
				}
			}

			break;
		}
		case fw::EffectAnimAttachType_WeaponLeftFollow:
		case fw::EffectAnimAttachType_WeaponLeftFree:
		{
			Effect.WeaponObjHandle = GfGameUtil::GetDriverWeaponLeft(GetObjHandle());

			if (GfObj* WeaponObj = GfObjUtil::GetObj(Effect.WeaponObjHandle))
			{
				UseCasterComponent = WeaponObj->GetEffectCasterComponent();

				if (UseCasterComponent)
				{
					UsePointPack = UseCasterComponent->PointPack;

					if (InParams.AttachType == fw::EffectAnimAttachType_WeaponLeftFollow)
					{
						UseCaster = UseCasterComponent->Caster;
					}
				}
			}

			break;
		}
		case fw::EffectAnimAttachType_TargetFollow1:
		case fw::EffectAnimAttachType_TargetFollow2:
		case fw::EffectAnimAttachType_TargetFollow3:
		case fw::EffectAnimAttachType_TargetNoUpdate:
		{
			Effect.bUpdate = InParams.AttachType != fw::EffectAnimAttachType_TargetNoUpdate;

			GfObj* TargetObj = InParams.TargetObj;

			if (not TargetObj)
			{
				Effect.TargetObjHandle = GfObjAcc(GetObj()).GetTarget();

				TargetObj = GfObjUtil::GetObj(Effect.TargetObjHandle);
			}

			if (not TargetObj)
			{
				TargetObj = GetObj();
			}

			UseCasterComponent = TargetObj->GetEffectCasterComponent();

			if (UseCasterComponent)
			{
				UseCaster = UseCasterComponent->Caster;
			}

			break;
		}
		case SP_ATTACH_TYPE_COMBO:
		{
			Effect.bUpdate = false;

			break;
		}
	}

	if (UsePointPack and not Effect.BoneName.IsEmpty() and not Effect.BoneName.StartsWith("EFP"))
	{
		Effect.BonePointPack = UsePointPack;
		Effect.BoneFrame = UsePointPack->CreateBoneFrame(Effect.BoneName);
	}

	if (UseCaster)
	{
		fw::EffectManager::Get().SetCaster(Effect.Handle, UseCaster, 1.0f);
	}

	bool bPartyLeader;

	if (Effect.TargetObjHandle)
	{
		bPartyLeader = Effect.TargetObjHandle == GfGameManager::GetPartyLeader();
	}
	else
	{
		bPartyLeader = GetObjHandle() == GfGameManager::GetPartyLeader();
	}

	UpdateEffect(UseCasterComponent, Effect, bPartyLeader);

	Effects.Add(Effect);

	return Effect.Handle;
}

void GfComEffectCaster::EndEffect(fw::EffectHandle InHandle)
{
	if (not InHandle)
	{
		return;
	}

	for (GfComEffectCasterEffect& Effect : Effects)
	{
		if (Effect.Handle == InHandle)
		{
			fw::EffectManager::Get().Dead(Effect.Handle);

			Effect.bEnd = true;

			break;
		}
	}
}

bool GfComEffectCaster::SetEffectSpeed(fw::EffectHandle InHandle, float InSpeed)
{
	for (GfComEffectCasterEffect& Effect : Effects)
	{
		if (Effect.Handle == InHandle)
		{
			Effect.Speed = InSpeed;

			return true;
		}
	}

	return false;
}

bool GfComEffectCaster::StartEffectTimer(fw::EffectHandle InHandle)
{
	for (GfComEffectCasterEffect& Effect : Effects)
	{
		if (Effect.Handle == InHandle)
		{
			Effect.TimerElapsed = 0.0f;

			return true;
		}
	}

	return false;
}

bool GfComEffectCaster::StopEffectTimer(fw::EffectHandle InHandle)
{
	for (GfComEffectCasterEffect& Effect : Effects)
	{
		if (Effect.Handle == InHandle)
		{
			Effect.TimerElapsed = -1.0f;

			return true;
		}
	}

	return false;
}

float GfComEffectCaster::GetEffectTimer(fw::EffectHandle InHandle) const
{
	for (const GfComEffectCasterEffect& Effect : Effects)
	{
		if (Effect.Handle == InHandle)
		{
			return Effect.TimerElapsed;
		}
	}

	return -1.0f;
}

float GfComEffectCaster::GetEffectSpeed(fw::EffectHandle InHandle) const
{
	for (const GfComEffectCasterEffect& Effect : Effects)
	{
		if (Effect.Handle == InHandle)
		{
			return Effect.Speed;
		}
	}

	return 0.0f;
}

void GfComEffectCaster::UpdateEffect(GfComEffectCaster* InCasterComponent, GfComEffectCasterEffect& InEffect, bool bInPartyLeader)
{
	fw::EffectParams Params;

	Params.Importance = bInPartyLeader ? 1 : 0;

	UpdateEffectMatrixAndScale(InCasterComponent, InEffect, Params);

	GfComEffectCasterEffectResult Result = UpdateDynamicEffect(InEffect, Params);

	switch (Result)
	{
		case GfComEffectCasterEffectResult_Disp:
		{
			fw::EffectManager::Get().SetParams(InEffect.Handle, Params);

			break;
		}
		case GfComEffectCasterEffectResult_Hide:
		{
			Params.bDisp = false;

			fw::EffectManager::Get().SetParams(InEffect.Handle, Params);

			break;
		}
		case GfComEffectCasterEffectResult_End:
		{
			if (not InEffect.bEnd)
			{
				EndEffect(InEffect.Handle);
			}

			break;
		}
	}
}

void GfComEffectCaster::UpdateEffectMatrixAndScale(GfComEffectCaster* InCasterComponent, GfComEffectCasterEffect& InEffect, fw::EffectParams& InParams)
{
	mm::Mat44 WorldMatrix = mm::Mat44::Identity;
	float Scale = InEffect.Scale;

	if (InCasterComponent)
	{
		WorldMatrix = InCasterComponent->Caster->GetWorldMatrix();

		if (not InEffect.TargetObjHandle and not InEffect.BoneName.IsEmpty())
		{
			if (InEffect.BoneFrame)
			{
				WorldMatrix = InEffect.BoneFrame->GetSyncedWorldMatrix();
			}
			else if (InCasterComponent->PointPack)
			{
				uint32 PointIndex = InCasterComponent->PointPack->GetIndex(InEffect.BoneName);
				mm::Mat44 PointMatrix = InCasterComponent->PointPack->GetMatrix(PointIndex);

				WorldMatrix = mm::Mat44::Mul(PointMatrix, WorldMatrix);

				if (not InEffect.bGlobalScale)
				{
					Scale *= InCasterComponent->PointPack->GetScale(PointIndex).X;
				}
			}
		}

		if (InEffect.TargetObjHandle or InEffect.AttachType == SP_ATTACH_TYPE_COMBO)
		{
			if (GfEnvProperty* EnvProperty = InCasterComponent->GetObj()->GetPropertyComponent()->GetEnvProperty())
			{
				if (EnvProperty->Flags.Test(GfEnvPropertyFlag_Water))
				{
					InEffect.GroundHeight = EnvProperty->Water.Height;
					InEffect.bGroundHeight = true;
				}
				else if (EnvProperty->Flags.Test(GfEnvPropertyFlag_Ground))
				{
					InEffect.GroundHeight = EnvProperty->Ground[0].Position.Y;
					InEffect.bGroundHeight = true;
				}

				if (InEffect.bGroundHeight)
				{
					WorldMatrix.O.Y = InEffect.GroundHeight;
				}
			}
		}
	}

	mm::Vec3 Translation = InEffect.Position;

	if (not InEffect.bGlobalScale)
	{
		Translation *= CasterScale;
	}

	if (not InEffect.bGlobalPosition)
	{
		Translation = mm::Mat44::TransformDir(WorldMatrix, Translation);
	}

	mm::Mat44 Rotation = mm::Mat44::YawPitchRoll(InEffect.Rotation);

	if (not InEffect.bGlobalRotation)
	{
		WorldMatrix = mm::Mat44::Mul(Rotation, WorldMatrix);
	}
	else
	{
		mm::Mat44::SetRotationInline(WorldMatrix, Rotation);
	}

	mm::Mat44::TranslateInline(WorldMatrix, Translation);

	InParams.Matrix = WorldMatrix;
	InParams.Scale = Scale;
	InParams.WeaponTrailTime = InEffect.Position.X;
	InParams.WeaponTrailScale = InEffect.Position.Y;
	InParams.WeaponTrailIndex = InEffect.WeaponTrailIndex;
}

GfComEffectCasterEffectResult GfComEffectCaster::UpdateDynamicEffect(const GfComEffectCasterEffect& InEffect, fw::EffectParams& InParams)
{
	switch (InEffect.ActionId)
	{
		case GfEffectActId_None:
		{
			return GfComEffectCasterEffectResult_Disp;
		}
		case GfEffectActId_Slide:
		{
			UpdateDynamicEffectWaterHeight(false, false, InParams);

			return GfComEffectCasterEffectResult_Disp;
		}
		case GfEffectActId_Swim:
		case GfEffectActId_WaterTurn:
		case GfEffectActId_WaterIdle:
		case GfEffectActId_Move:
		{
			return UpdateDynamicEffectWaterHeight(false, false, InParams);
		}
		case GfEffectActId_WaterHoleDive:
		case GfEffectActId_WaterHoleSurface:
		{
			return UpdateDynamicEffectWaterHeight(false, true, InParams);
		}
		case GfEffectActId_Idle:
		{
			return UpdateDynamicEffectWaterHeight(true, false, InParams);
		}
		case GfEffectActId_Fall:
		{
			if (GetHeightAboveGround() <= 3.0f)
			{
				return GfComEffectCasterEffectResult_End;
			}
			else
			{
				return GfComEffectCasterEffectResult_Disp;
			}
		}
		default:
		{
			if (IsOnWaterSurface())
			{
				return GfComEffectCasterEffectResult_End;
			}
			else
			{
				return GfComEffectCasterEffectResult_Disp;
			}
		}
	}
}

GfComEffectCasterEffectResult GfComEffectCaster::UpdateDynamicEffectWaterHeight(bool bInAnkleHeight, bool bInWaterHole, fw::EffectParams& InParams)
{
	if (const GfEnvProperty* EnvProperty = GetObj()->GetPropertyComponent()->GetEnvProperty())
	{
		if (EnvProperty->Flags.Test(GfEnvPropertyFlag_Water))
		{
			if (GfObjPropertyPc* ObjPropertyPc = GfObjUtil::GetPropertyPc(GetObjHandle()))
			{
				if (not bInWaterHole)
				{
					if ((EnvProperty->Water.Height - ObjPropertyPc->AttachTransform.Position.Y) > 1.7f)
					{
						return GfComEffectCasterEffectResult_Hide;
					}
				}

				if (bInAnkleHeight)
				{
					if (GetWaterState() < GfPcWaterState_Wade)
					{
						return GfComEffectCasterEffectResult_End;
					}
				}

				InParams.Matrix.O.Y = EnvProperty->Water.Height;

				return GfComEffectCasterEffectResult_Disp;
			}
		}
	}

	return GfComEffectCasterEffectResult_End;
}

void GfComEffectCaster::AnimCallback(const GfAsmCallbackData& InData)
{
	fw::EffectNotify* EffectNotify = (fw::EffectNotify*)InData.Notify->Data.Custom;

	switch (InData.Type)
	{
		case anm::AsmListenerCallbackType_Enter:
		{
			if (EffectNotify->Handle)
			{
				EndEffect(EffectNotify->Handle);
			}

			GfComEffectCasterEffectParams Params;

			Params.Name = EffectNotify->EffectName;
			Params.Scale = EffectNotify->Scale * CasterScale;
			Params.AttachType = EffectNotify->AttachType;
			Params.WeaponTrailIndex = EffectNotify->WeaponTrailIndex;

			if (EffectNotify->Duration > 0.0f)
			{
				Params.Duration = EffectNotify->Duration;
			}

			Params.Caster = Caster;
			Params.bGlobalSpeed = EffectNotify->bGlobalSpeed;
			Params.bWeaponAlpha = EffectNotify->bWeaponAlpha;
			Params.Position = EffectNotify->Position;
			Params.Rotation = EffectNotify->Rotation;
			Params.bGlobalPosition = EffectNotify->bGlobalPosition;
			Params.bGlobalRotation = EffectNotify->bGlobalRotation;
			Params.bGlobalScale = EffectNotify->bGlobalScale;
			Params.ActionId = (GfEffectActId)EffectNotify->Tag;

			if (Params.bGlobalScale)
			{
				Params.Scale = EffectNotify->Scale;
			}

			EffectNotify->Handle = StartEffect(Params, EffectNotify->BoneName);

			LastEffectNotify = EffectNotify;
			LastNotify = InData.Notify;

			break;
		}
		case anm::AsmListenerCallbackType_Leave:
		{
			EndEffect(EffectNotify->Handle);

			EffectNotify->Handle = fw::EffectHandle();

			LastEffectNotify = EffectNotify;
			LastNotify = InData.Notify;

			break;
		}
		case anm::AsmListenerCallbackType_Frame:
		{
			if (EffectNotify->Handle and (EffectNotify->Type != fw::EffectNotifyType_Frame or (EffectNotify == LastEffectNotify and InData.Notify != LastNotify)))
			{
				EndEffect(EffectNotify->Handle);

				EffectNotify->Handle = fw::EffectHandle();

				LastEffectNotify = nullptr;
				LastNotify = nullptr;
			}
			else
			{
				GfComEffectCasterEffectParams Params;

				Params.Name = EffectNotify->EffectName;
				Params.Scale = EffectNotify->Scale * CasterScale;
				Params.AttachType = EffectNotify->AttachType;
				Params.WeaponTrailIndex = EffectNotify->WeaponTrailIndex;

				if (EffectNotify->Duration > 0.0f)
				{
					Params.Duration = EffectNotify->Duration;
				}

				if (Params.AttachType == fw::EffectAnimAttachType_Follow)
				{
					Params.Caster = Caster;
				}

				Params.bGlobalSpeed = EffectNotify->bGlobalSpeed;
				Params.bWeaponAlpha = EffectNotify->bWeaponAlpha;
				Params.Position = EffectNotify->Position;
				Params.Rotation = EffectNotify->Rotation;
				Params.bGlobalPosition = EffectNotify->bGlobalPosition;
				Params.bGlobalRotation = EffectNotify->bGlobalRotation;
				Params.bGlobalScale = EffectNotify->bGlobalScale;
				Params.ActionId = (GfEffectActId)EffectNotify->Tag;

				if (Params.bGlobalScale)
				{
					Params.Scale = EffectNotify->Scale;
				}

				EffectNotify->Handle = StartEffect(Params, EffectNotify->BoneName);

				LastEffectNotify = EffectNotify;
				LastNotify = InData.Notify;
			}

			break;
		}
	}
}

void GfComEffectCaster::AsmCallback(GfComAsm* InAsmComponent, const GfAsmCallbackData& InData)
{
	AnimCallback(InData);
}

void GfComEffectCaster::EventAnimCallback(GfComEventAnim* InEventAnimComponent, const GfAsmCallbackData& InData)
{
	AnimCallback(InData);
}

void GfComEffectCaster::SetAnkleHeight(float InHeight)
{
	AnkleHeight = InHeight;
}

void GfComEffectCaster::SetChestHeight(float InHeight)
{
	ChestHeight = InHeight;
}

void GfComEffectCaster::SetRapidMove(bool bInEnable)
{
	bRapidMove = bInEnable;
}

void GfComEffectCaster::EmitEffect(const char* InName, const mm::Mat44& InMatrix)
{
	fw::EffectParams Params;

	Params.Matrix = InMatrix;

	fw::EffectManager& EffectManager = fw::EffectManager::Get();
	fw::EffectHandle EffectHandle = EffectManager.Create(InName, Params);

	if (EffectHandle)
	{
		EffectManager.SetViewIndex(EffectHandle, ViewIndex);
	}
}

void GfComEffectCaster::EmitFootstepEffect(uint32 InGroundIndex, bool bInRapid)
{
	mm::Mat44 Matrix;
	uint32 EffectId;
	uint32 MaterialId;

	if (GetGroundEffectParams(InGroundIndex, Matrix, EffectId, MaterialId))
	{
		if (GetWaterState() < GfPcWaterState_Wade)
		{
			const char* EffectName;

			if (GetGroundEffectName(GfEffectActId_Footprint, EffectId, MaterialId, EffectName))
			{
				EmitEffect(EffectName, Matrix);
			}

			if (GetGroundEffectName(bInRapid ? GfEffectActId_Run : GfEffectActId_Walk, EffectId, MaterialId, EffectName))
			{
				EmitEffect(EffectName, Matrix);
			}
		}
	}
}

void GfComEffectCaster::EmitWaterSplashEffect(bool bInBig)
{
	mm::Mat44 Matrix;
	uint32 EffectId;
	uint32 MaterialId;

	if (GetGroundEffectParams(0, Matrix, EffectId, MaterialId))
	{
		const char* EffectName;

		if (GetGroundEffectName(bInBig ? GfEffectActId_LandBig : GfEffectActId_Land, EffectId, MaterialId, EffectName))
		{
			EmitEffect(EffectName, Matrix);
		}
	}
}

bool GfComEffectCaster::GetPointMatrix(const char* InPointName, mm::Mat44& OutMatrix) const
{
	if (not Caster)
	{
		return false;
	}

	if (not PointPack)
	{
		return false;
	}

	uint32 PointIndex = PointPack->GetIndex(InPointName);

	if (PointIndex == NO_INDEX)
	{
		return false;
	}

	const mm::Mat44& PointMatrix = PointPack->GetMatrix(PointIndex);

	OutMatrix = mm::Mat44::Mul(PointMatrix, Caster->GetWorldMatrix());

	return true;
}

const char* GfComEffectCaster::GetPointData(const char* InPointName, mm::Mat44& OutOffset) const
{
	if (not Caster)
	{
		return nullptr;
	}

	if (not PointPack)
	{
		return nullptr;
	}

	uint32 PointIndex = PointPack->GetIndex(InPointName);

	if (PointIndex == NO_INDEX)
	{
		return nullptr;
	}

	OutOffset = PointPack->GetOffset(PointIndex);

	return PointPack->GetBoneName(PointIndex);
}

bool GfComEffectCaster::GetGroundEffectName(GfEffectActId InActionId, const char*& OutName) const
{
	OutName = nullptr;

	GfObjSetup* ObjSetup = GfObjUtil::GetSetup(GetObjHandle());

	if (not ObjSetup)
	{
		return false;
	}

	const GfEnvProperty* EnvProperty = GetObj()->GetPropertyComponent()->GetEnvProperty();

	if (not EnvProperty)
	{
		return false;
	}

	GfDataObjAcc DataAcc(GetObjHandle());

	return GetGroundEffectName(InActionId, DataAcc.GetFootstepEffectId(), GetGroundMaterialId(EnvProperty), OutName);
}

bool GfComEffectCaster::GetGroundEffectName(GfEffectActId InActionId, uint32 InEffectId, uint32 InMaterialId, const char*& OutName) const
{
	OutName = nullptr;

	if (InEffectId > 0)
	{
		if (uint8 CharacterId = Fx_Act_Surface_Table->GetUInt8(InMaterialId, InActionId))
		{
			if (uint8 FileId = Fx_Surface_Chara_Table->GetUInt8(InEffectId - 1, CharacterId))
			{
				OutName = Fx_FileName_file_name(FileId);
			}
		}
	}

	return OutName != nullptr;
}

bool GfComEffectCaster::GetGroundEffectParams(uint32 InGroundIndex, mm::Mat44& OutMatrix, uint32& OutEffectId, uint32& OutMaterialId) const
{
	GfDataObjAcc DataAcc(GetObjHandle());

	OutEffectId = DataAcc.GetFootstepEffectId();

	const GfEnvProperty* EnvProperty = GetObj()->GetPropertyComponent()->GetEnvProperty();

	if (not EnvProperty)
	{
		return false;
	}

	const GfEnvPropertyGround* GroundInfo = nullptr;
	const GfEnvPropertyWater* WaterInfo = nullptr;

	if (EnvProperty->Flags.Test(GfEnvPropertyFlag_Water))
	{
		WaterInfo = &EnvProperty->Water;
	}

	if (EnvProperty->Flags.Test(GfEnvPropertyFlag_Ground + InGroundIndex))
	{
		GroundInfo = &EnvProperty->Ground[InGroundIndex];
	}

	if (not WaterInfo and not GroundInfo)
	{
		return false;
	}

	const fw::Transform& WorldTransform = GetObj()->GetTransformComponent()->GetFrame()->GetWorldTransform();
	mm::Vec3 Pos;
	mm::Vec3 SideDir = mm::Vec3::Normalize(mm::Quat::Rotate(WorldTransform.Rotation, mm::Vec3::UnitX));
	mm::Vec3 UpDir;

	if (GroundInfo)
	{
		Pos = GroundInfo->Position;

		if (WaterInfo)
		{
			UpDir = mm::Plane::GetNormal(WaterInfo->Plane);

			float CosAngle = mm::Vec3::Dot(UpDir, -mm::Vec3::UnitY);

			if (mm::Math::IsNearlyZero(CosAngle))
			{
				return false;
			}

			Pos.Y = WorldTransform.Position.Y + mm::Plane::Distance(WaterInfo->Plane, WorldTransform.Position) / CosAngle;
		}
		else
		{
			UpDir = mm::Plane::GetNormal(GroundInfo->Plane);
		}
	}
	else
	{
		Pos = WorldTransform.Position;
		UpDir = mm::Plane::GetNormal(WaterInfo->Plane);

		float CosAngle = mm::Vec3::Dot(UpDir, -mm::Vec3::UnitY);

		if (mm::Math::IsNearlyZero(CosAngle))
		{
			return false;
		}

		Pos.Y += mm::Plane::Distance(WaterInfo->Plane, WorldTransform.Position) / CosAngle;
	}

	mm::Vec3 ForwardDir = mm::Vec3::Normalize(mm::Vec3::Cross(SideDir, UpDir));

	SideDir = mm::Vec3::Cross(UpDir, ForwardDir);

	OutMatrix = mm::Mat44(SideDir, UpDir, ForwardDir, Pos);
	OutMaterialId = GetGroundMaterialId(EnvProperty);

	return true;
}

uint32 GfComEffectCaster::GetGroundMaterialId(const GfEnvProperty* InEnvProperty) const
{
	uint32 MaterialId = GfEnvMaterialId_None;

	if (InEnvProperty->Flags.Test(GfEnvPropertyFlag_Water))
	{
		MaterialId = InEnvProperty->Water.MaterialId;

		if (uint32 EffectId = InEnvProperty->Water.EffectId)
		{
			if (EffectId != GfEnvEffectId_Luminescence or GfGameManager::IsNight())
			{
				MaterialId = GfEnvMaterialId_FxLuminescence + EffectId - 1;
			}
		}

		if (GetWaterState() >= GfPcWaterState_Wade)
		{
			switch (MaterialId)
			{
				case GfEnvMaterialId_Water:
					MaterialId = GfEnvMaterialId_FxLiquidWater;
					break;
				case GfEnvMaterialId_Cloud:
					MaterialId = GfEnvMaterialId_FxLiquidCloud;
					break;
				case GfEnvMaterialId_FxLuminescence:
					MaterialId = GfEnvMaterialId_FxLiquidLuminescence;
					break;
			}
		}
	}
	else if (InEnvProperty->Flags.Test(GfEnvPropertyFlag_Ground))
	{
		MaterialId = InEnvProperty->Ground[GfEnvGroundType_Root].MaterialId;

		if (uint32 EffectId = InEnvProperty->Ground[GfEnvGroundType_Root].EffectId)
		{
			if (EffectId != GfEnvEffectId_Luminescence or GfGameManager::IsNight())
			{
				MaterialId = GfEnvMaterialId_FxLuminescence + EffectId - 1;
			}
		}
	}

	return MaterialId;
}

GfPcWaterState GfComEffectCaster::GetWaterState() const
{
	const GfEnvProperty* EnvProperty = GetObj()->GetPropertyComponent()->GetEnvProperty();

	if (not EnvProperty)
	{
		return GfPcWaterState_None;
	}

	if (not EnvProperty->Flags.Test(GfEnvPropertyFlag_Water))
	{
		return GfPcWaterState_None;
	}

	if (EnvProperty->Water.Depth < AnkleHeight)
	{
		return GfPcWaterState_Walk;
	}
	else if (EnvProperty->Water.Depth < ChestHeight)
	{
		return GfPcWaterState_Wade;
	}
	else
	{
		return GfPcWaterState_Swim;
	}
}

float GfComEffectCaster::GetHeightAboveGround() const
{
	if (const GfEnvProperty* EnvProperty = GetObj()->GetPropertyComponent()->GetEnvProperty())
	{
		if (EnvProperty->Flags.Test(GfEnvPropertyFlag_Ground))
		{
			GfObjAcc ObjAcc(GetObj());

			return ObjAcc.GetWorldTransform().Position.Y - EnvProperty->Ground[GfEnvGroundType_Root].Position.Y;
		}
	}

	return FLT_MAX;
}

bool GfComEffectCaster::IsOnWaterSurface() const
{
	if (const GfEnvProperty* EnvProperty = GetObj()->GetPropertyComponent()->GetEnvProperty())
	{
		if (EnvProperty->Flags.Test(GfEnvPropertyFlag_Water))
		{
			return true;
		}
	}

	return false;
}

bool GfComEffectCaster::IsRimBloom() const
{
	return RimBloomElapsed > -1.0f;
}

float GfComEffectCaster::GetAnimationTime()
{
	return AnimationTime;
}

const char* GfComEffectCaster::GetAnimationState()
{
	return AnimationState;
}

fw::EffectCaster* GfComEffectCaster::GetCaster() const
{
	return Caster;
}

fw::EffectPointPack* GfComEffectCaster::GetPointPack() const
{
	return PointPack;
}
