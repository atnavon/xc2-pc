#include "Chara.h"

#include "AlphaManager.h"
#include "AlphaObj.h"
#include "AttachActor.h"
#include "AttachActorCutscene.h"
#include "AttachActorGame.h"
#include "CharaCmdPlayTalk.h"
#include "CharaFacialUtil.h"
#include "CharaManager.h"
#include "CharaUtil.h"
#include "DebugManager.h"
#include "LightManager.h"
#include "Model.h"
#include "ModelManager.h"
#include "ModelStreamManager.h"
#include "OffscreenManager.h"
#include "OutsiderManager.h"
#include "SeqManager.h"
#include "SkipManager.h"
#include "TarAxis.h"

#include "fw/Transform.h"

#include "gf/GfBdat_RSC_NpcList.h"
#include "gf/GfComTransform.h"
#include "gf/GfEventModel.h"
#include "gf/GfEventModelDriver.h"
#include "gf/GfEventModelWeapon.h"
#include "gf/GfGameParty.h"
#include "gf/GfObj.h"
#include "gf/GfObjAcc.h"
#include "gf/GfObjUtil.h"

event::Chara::Chara(const char* InName)
{
	Name = InName;
	ReuseIndex = event::CharaManager::Get().GetReuseIndex();
}

event::Chara::~Chara()
{
	mm::SafeDelete(event::Mem_System, AttachActor);

	PartUpdater.Cleanup();
	EffectPlayer.Cleanup();
	WinkPlayer.Cleanup();
	WeightPlayer.Cleanup();
	LensPlayer.Cleanup();
	TargetMotionPlayer.Cleanup();
	TargetPlayer.Cleanup();
	IkUpdater.Cleanup();
	DynamicsUpdater.Cleanup();

	switch (Type)
	{
		case event::CharaType_GameObj:
		case event::CharaType_Model:
		case event::CharaType_Ghost:
		{
			event::ModelManager::Get().DestroyModel(Model, ReuseIndex);

			break;
		}
		case event::CharaType_ModelStream:
		case event::CharaType_GameObjStream:
		{
			event::ModelStreamManager::Get().Dispose(Model);

			break;
		}
	}
}

void event::Chara::Update(const event::FrameInfo& InFrameInfo)
{
	if (not Flags.Test(event::CharaFlag_ModelInit))
	{
		InitModel();
	}

	if (Type == event::CharaType_GameObjRef)
	{
		if (GfObj* GameObj = GfObjUtil::GetObj(GameObjHandle))
		{
			GfComTransform* TransformComponent = GameObj->GetTransformComponent();

			Position = TransformComponent->GetPosition();
			Rotation = mm::Quat::ToRollPitchYaw(TransformComponent->GetRotation());
			PositionTo = Position;
			RotationTo = Rotation;
		}
	}

	WorldMatrix = mm::Mat44::YawPitchRollTranslation(Rotation, Position);

	if (AttachActor and (Flags.Test(event::CharaFlag_AttachGame) or Flags.Test(event::CharaFlag_AttachCutscene)))
	{
		AttachActor->SetWorldMatrix(WorldMatrix);
	}

	if (not Flags.Test(event::CharaFlag_ModelInit))
	{
		return;
	}

	if (GfObj* GameObj = GfObjUtil::GetObj(GameObjHandle))
	{
		GfObjAcc ObjAcc(GameObjHandle);

		if (Flags.Test(event::CharaFlag_Mount))
		{
			GfComTransform* TransformComponent = GameObj->GetTransformComponent();

			Position = TransformComponent->GetPosition();
			Rotation = mm::Quat::ToRollPitchYaw(TransformComponent->GetRotation());
		}

		if (mm::OneOf(Type, event::CharaType_ModelStream, event::CharaType_GameObjStream))
		{
			fw::Transform RootTransform;

			if (ObjAcc.GetBoneTransformByIndex(RootTransform, 0))
			{
				Position = RootTransform.Position;
				Rotation = mm::Quat::ToRollPitchYaw(RootTransform.Rotation);
			}
		}

		fw::Transform HeadTransform;

		if (ObjAcc.GetBoneTransformByName(HeadTransform, "JU_head"))
		{
			EyeOffset = mm::Mat44::TransformPos(mm::Mat44::Invert(WorldMatrix), HeadTransform.Position).Y;
		}
	}

	CmdSetTarget.SetEyePosition(GetEyePosition());
	CmdPlayWink.SetEyePosition(GetEyePosition());
	FrameInfo = InFrameInfo;

	if (InFrameInfo.RenderDeltaFrame > 0.0f or InFrameInfo.DeltaFrame > 0.0f)
	{
		SequentialCmdQueue.Update();
		ParallelCmdQueue.Update();

		if (Flags.Test(event::CharaFlag_ModelStream))
		{
			StreamLife -= FrameInfo.DeltaFrame;

			if (StreamLife < 0.0f)
			{
				ExitModelStream();

				Flags.Clear(event::CharaFlag_ModelStream);
			}
		}
	}
}

void event::Chara::Tail(const event::FrameInfo& InFrameInfo)
{
	if (not Flags.Test(event::CharaFlag_ModelInit))
	{
		return;
	}

	TailCmdQueue.Update();
	PartUpdater.Update();
	EffectPlayer.Update(InFrameInfo.RenderDeltaFrame);
	TargetPlayer.Update(InFrameInfo.RenderDeltaFrame);
	TargetMotionPlayer.Update(InFrameInfo.RenderDeltaFrame);
	LensPlayer.Update();
	IkUpdater.Update();
	WinkPlayer.Update(InFrameInfo.RenderDeltaFrame);
	WeightPlayer.Update(InFrameInfo.RenderDeltaFrame);
	DynamicsUpdater.Update();
}

void event::Chara::Clear()
{
	SequentialCmdQueue.Clear();
	ParallelCmdQueue.Clear();
	TailCmdQueue.Clear();
}

void event::Chara::Start()
{
	if (Type != event::CharaType_GameObjRef)
	{
		event::OutsiderManager::Get().AddCharacter(this);

		if (GameObjHandle)
		{
			event::AlphaManager::Get().SetAlpha(GameObjHandle, event::AlphaType_Model, 1.0f, 1.0f);
		}

		DynamicsUpdater.ResetDynamics(0);

		if (mm::OneOf(Type, event::CharaType_GameObj, event::CharaType_GameObjStream))
		{
			PlayWink(event::CharaWinkType_Idle, -1.0f, false, 0.0f, 0.0f, -1, true, true);
		}
	}
}

void event::Chara::End()
{
	Clear();

	if (Type != event::CharaType_GameObjRef)
	{
		if (GameObjHandle)
		{
			event::AlphaManager::Get().SetAlpha(GameObjHandle, event::AlphaType_Model, 0.0f, 1.0f);
		}

		event::OutsiderManager::Get().RemoveCharacter(this);
	}
}

void event::Chara::CreateGhost()
{
	if (not event::CharaManager::Get().IsStreamMode())
	{
		Model = event::ModelManager::Get().CreateModel(ReuseIndex);
	}

	Type = event::CharaType_Ghost;
}

void event::Chara::CreateGameObj(GfObjHandle InGameObjHandle)
{
	ViewIndex = 0;
	EyeOffset = 1.5f;
	GameObjHandle = InGameObjHandle;

	GfComTransform* TransformComponent = GfObjUtil::GetObj(InGameObjHandle)->GetTransformComponent();

	Position = TransformComponent->GetPosition();
	Rotation = mm::Quat::ToRollPitchYaw(TransformComponent->GetRotation());
	Type = event::CharaType_GameObjRef;
	Model = nullptr;
}

void event::Chara::CreateGameObj(event::CharaGameObjType InGameObjType, uint32 InGameObjId, uint32 InViewIndex, uint32 InBladeId)
{
	if (InViewIndex != 0)
	{
		event::OffscreenManager::Get().CreateView(InViewIndex);
		event::LightManager::Get().LoadOffscreen(InViewIndex);
	}

	if (event::CharaManager::Get().IsOffscreenMode())
	{
		ViewIndex = event::CharaManager::Get().GetOffscreenViewIndex();
	}
	else
	{
		ViewIndex = InViewIndex;
	}

	GameObjType = InGameObjType;
	GameObjId = InGameObjId;
	EyeOffset = 1.5f;

	if (event::CharaManager::Get().IsStreamMode())
	{
		Type = event::CharaType_GameObjStream;
	}
	else
	{
		Type = event::CharaType_GameObj;

		event::ModelGameObjParams GameObjParams;

		GameObjParams.bUseHood = event::CharaManager::Get().IsUseHood();

		switch (InGameObjType)
		{
			case event::CharaGameObjType_Driver:
			{
				GameObjParams.BladeId = InBladeId;

				Model = event::ModelManager::Get().CreateModel(event::ModelGameObjType_Driver, InGameObjId, GameObjParams, false, ViewIndex, ReuseIndex);

				break;
			}
			case event::CharaGameObjType_Blade:
			{
				Model = event::ModelManager::Get().CreateModel(event::ModelGameObjType_Blade, InGameObjId, GameObjParams, false, ViewIndex, ReuseIndex);

				break;
			}
			case event::CharaGameObjType_Npc:
			{
				Model = event::ModelManager::Get().CreateModel(event::ModelGameObjType_Npc, InGameObjId, GameObjParams, false, ViewIndex, ReuseIndex);

				break;
			}
			case event::CharaGameObjType_Enemy:
			{
				Model = event::ModelManager::Get().CreateModel(event::ModelGameObjType_Enemy, InGameObjId, GameObjParams, false, ViewIndex, ReuseIndex);

				break;
			}
		}
	}
}

void event::Chara::CreateModel(const char* InPath, uint32 InExtraPartsId, uint32 InViewIndex)
{
	if (InViewIndex != 0)
	{
		event::OffscreenManager::Get().CreateView(InViewIndex);
		event::LightManager::Get().LoadOffscreen(InViewIndex);
	}

	if (event::CharaManager::Get().IsOffscreenMode())
	{
		ViewIndex = event::CharaManager::Get().GetOffscreenViewIndex();
	}
	else
	{
		ViewIndex = InViewIndex;
	}

	ModelPath = InPath;
	ExtraPartsId = InExtraPartsId;

	if (event::CharaManager::Get().IsStreamMode())
	{
		Type = event::CharaType_ModelStream;
	}
	else
	{
		Model = event::ModelManager::Get().CreateModel(InPath, false, ViewIndex, ReuseIndex);
		Type = event::CharaType_Model;
	}
}

void event::Chara::InitModel()
{
	switch (Type)
	{
		case event::CharaType_GameObjRef:
		{
			if (not GameObjHandle)
			{
				event::DebugManager::Get().FailureSkip();

				break;
			}

			GfObj* GameObj = GfObjUtil::GetObj(GameObjHandle);

			AttachActor = mm::New<event::AttachActorGame>(MM_TAG_ALLOC(event::Mem_System), Name, GameObjHandle);
			Flags.Set(event::CharaFlag_AttachGame);
			IkUpdater.Setup(GameObjHandle);
			TargetPlayer.Setup(GameObjHandle, &IkUpdater);
			LensPlayer.Setup(&IkUpdater);
			WeightPlayer.Setup(GameObjHandle, this);
			TargetMotionPlayer.Setup(GameObjHandle, &WeightPlayer);
			EffectPlayer.Setup(GameObjHandle);
			DynamicsUpdater.Setup(GameObjHandle);
			CmdSetPosition.Setup(GameObjHandle);
			CmdSetRotation.Setup(GameObjHandle);

			if (GameObj->GetType() == GfObjType_Npc or GameObjHandle == GfGameParty::GetLeader())
			{
				CmdSetTarget.Setup(GameObjHandle, &DynamicsUpdater, &TargetPlayer, &TargetMotionPlayer, &LensPlayer, AttachActor);
			}

			CmdLinearPos.Setup(ViewIndex, &IkUpdater, &DynamicsUpdater);
			CmdLinearRot.Setup(&DynamicsUpdater);
			CmdPlayAction.Setup(GameObjHandle, GameModel, &DynamicsUpdater, &CmdSetIdle, true);
			CmdPlayFade.Setup(GameObjHandle);

			if (event::CharaManager::Get().IsAutoTalkMode() and (GameObj->GetType() == GfObjType_Npc or GameObjHandle == GfGameParty::GetLeader()))
			{
				CmdPlayActionAuto.Setup(GameObjHandle, &DynamicsUpdater, true);
				CmdPlayTalkAuto.Setup(GameObjHandle, &CmdPlayAction, true);
			}

			break;
		};
		case event::CharaType_GameObj:
		{
			if (Model->IsBusy())
			{
				GfObjAcc GameObjAcc(Model->GetGameObjHandle());

				GameObjAcc.SetAlphaEvent(0.0f);

				return;
			}

			GameObjHandle = Model->GetGameObjHandle();

			if (not GameObjHandle)
			{
				event::DebugManager::Get().FailureSkip();

				break;
			}

			GfObj* GameObj = GfObjUtil::GetObj(GameObjHandle);

			GameModel = Model->GetGameModel();
			AttachActor = mm::New<event::AttachActorGame>(MM_TAG_ALLOC(event::Mem_System), Name, GameObjHandle);
			Flags.Set(event::CharaFlag_AttachGame);
			IkUpdater.Setup(GameObjHandle);
			TargetPlayer.Setup(GameObjHandle, &IkUpdater);
			LensPlayer.Setup(&IkUpdater);
			WeightPlayer.Setup(GameObjHandle, this);
			TargetMotionPlayer.Setup(GameObjHandle, &WeightPlayer);
			WinkPlayer.Setup(&WeightPlayer);
			EffectPlayer.Setup(GameObjHandle);
			PartUpdater.Setup(GameObjHandle, GameModel);
			DynamicsUpdater.Setup(GameObjHandle);
			CmdSetPosition.Setup(GameObjHandle);
			CmdSetRotation.Setup(GameObjHandle);
			CmdLinearPos.Setup(ViewIndex, &IkUpdater, &DynamicsUpdater);
			CmdLinearRot.Setup(&DynamicsUpdater);
			CmdWalkPos.Setup(GameObjHandle, ViewIndex, &IkUpdater, &DynamicsUpdater);
			CmdTurnRot.Setup(GameObjHandle, &DynamicsUpdater);
			CmdSetTarget.Setup(GameObjHandle, &DynamicsUpdater, &TargetPlayer, &TargetMotionPlayer, &LensPlayer, AttachActor);
			CmdPlayMotion.Setup(GameObjHandle, &IkUpdater, &DynamicsUpdater, true);
			CmdPlayMotionABC.Setup(GameObjHandle, &IkUpdater, &DynamicsUpdater);
			CmdPlayEva.Setup(GameModel, &DynamicsUpdater, false, false);
			CmdPlayEffEva.Setup(GameModel, &EffectPlayer);
			CmdPlayAction.Setup(GameObjHandle, GameModel, &DynamicsUpdater, &CmdSetIdle, false);

			if (event::CharaManager::Get().IsAutoTalkMode() and (GameObj->GetType() == GfObjType_Npc or GameObjHandle == GfGameParty::GetLeader()))
			{
				CmdPlayActionAuto.Setup(GameObjHandle, &DynamicsUpdater, false);
			}

			CmdPlayHead.Setup(GameObjHandle, &WeightPlayer);
			CmdPlayFacial.Setup(GameObjHandle, &WeightPlayer);
			CmdPlayTalk.Setup(GameObjHandle, &CmdPlayFacial, &WeightPlayer);
			CmdPlayWink.Setup(GameObjHandle, &CmdPlayFacial, &WinkPlayer, &LensPlayer, AttachActor);
			CmdPlayFade.Setup(GameObjHandle);
			CmdSetIdle.Setup(GameObjHandle, &DynamicsUpdater);
			CmdMount.Setup(GameModel, &DynamicsUpdater);

			if (ViewIndex != 0)
			{
				event::CharaUtil::SetGravity(GameObjHandle, false);
			}

			event::AlphaManager::Get().SetAlpha(GameObjHandle, event::AlphaType_Model, 0.0f, 1.0f);

			break;
		};
		case event::CharaType_Model:
		{
			if (Model->IsBusy())
			{
				GfObjAcc GameObjAcc(Model->GetGameObjHandle());

				GameObjAcc.SetAlphaEvent(0.0f);

				return;
			}

			GameObjHandle = Model->GetGameObjHandle();

			if (not GameObjHandle)
			{
				event::DebugManager::Get().FailureSkip();

				break;
			}

			GameModel = Model->GetGameModel();
			AttachActor = mm::New<event::AttachActorGame>(MM_TAG_ALLOC(event::Mem_System), Name, GameObjHandle);
			Flags.Set(event::CharaFlag_AttachGame);
			EffectPlayer.Setup(GameObjHandle);
			PartUpdater.Setup(GameObjHandle, GameModel);
			DynamicsUpdater.Setup(GameObjHandle);
			CmdSetPosition.Setup(GameObjHandle);
			CmdSetRotation.Setup(GameObjHandle);
			CmdLinearPos.Setup(ViewIndex, &IkUpdater, &DynamicsUpdater);
			CmdLinearRot.Setup(&DynamicsUpdater);
			CmdPlayMotion.Setup(GameObjHandle, &IkUpdater, &DynamicsUpdater, true);
			CmdPlayMotionABC.Setup(GameObjHandle, &IkUpdater, &DynamicsUpdater);
			CmdPlayEva.Setup(GameModel, &DynamicsUpdater, false, false);
			CmdPlayEffEva.Setup(GameModel, &EffectPlayer);
			CmdPlayFade.Setup(GameObjHandle);
			CmdSetIdle.Setup(GameObjHandle, &DynamicsUpdater);
			CmdMount.Setup(GameModel, &DynamicsUpdater);

			if (ViewIndex != 0)
			{
				event::CharaUtil::SetGravity(GameObjHandle, false);
			}

			event::AlphaManager::Get().SetAlpha(GameObjHandle, event::AlphaType_Model, 0.0f, 1.0f);

			break;
		}
		case event::CharaType_ModelStream:
		case event::CharaType_GameObjStream:
		{
			AttachActor = mm::New<event::AttachActorCutscene>(MM_TAG_ALLOC(event::Mem_System), Name);
			Flags.Set(event::CharaFlag_AttachCutscene);

			break;
		};
		case event::CharaType_Ghost:
		{
			break;
		};
	}

	Flags.Set(event::CharaFlag_ModelInit);
}

void event::Chara::InitModelStream()
{
	if (Model)
	{
		if (mm::OneOf(Type, event::CharaType_ModelStream, event::CharaType_GameObjStream))
		{
			event::AlphaManager::Get().SetAlpha(GameObjHandle, event::AlphaType_Model, 1.0f, 1.0f);
		}

		return;
	}

	ExitModelStream();

	bool bObjControl = false;
	bool bWeaponControl = false;
	uint8 WeaponHand = GF_HAND_RIGHT;

	Model = nullptr;

	if (Type == event::CharaType_GameObjStream)
	{
		switch (GameObjType)
		{
			case event::CharaGameObjType_Driver:
				Model = event::ModelStreamManager::Get().Build(event::ModelGameObjType_Driver, GameObjId, ViewIndex);
				break;
			case event::CharaGameObjType_Blade:
				Model = event::ModelStreamManager::Get().Build(event::ModelGameObjType_Blade, GameObjId, ViewIndex);
				break;
			case event::CharaGameObjType_Npc:
				Model = event::ModelStreamManager::Get().Build(event::ModelGameObjType_Npc, GameObjId, ViewIndex);
				break;
			case event::CharaGameObjType_Enemy:
				Model = event::ModelStreamManager::Get().Build(event::ModelGameObjType_Enemy, GameObjId, ViewIndex);
				break;
		}

		bObjControl = true;
	}
	else if (Type == event::CharaType_ModelStream)
	{
		Model = event::ModelStreamManager::Get().Build(ModelPath, ViewIndex);

		if (Model->GetGameObjType() == event::ModelGameObjType_Weapon)
		{
			bWeaponControl = true;
			WeaponHand = Model->GetWeaponHand();
		}

		bObjControl = false;
	}

	GameObjHandle = Model->GetGameObjHandle();
	GameModel = Model->GetGameModel();

	IkUpdater.Setup(GameObjHandle);
	TargetPlayer.Setup(GameObjHandle, &IkUpdater);
	LensPlayer.Setup(&IkUpdater);
	WeightPlayer.Setup(GameObjHandle, this);
	TargetMotionPlayer.Setup(GameObjHandle, &WeightPlayer);
	WinkPlayer.Setup(&WeightPlayer);
	EffectPlayer.Setup(GameObjHandle);
	PartUpdater.Setup(GameObjHandle, GameModel);
	DynamicsUpdater.Setup(GameObjHandle);
	CmdSetPosition.Setup(GameObjHandle);
	CmdSetRotation.Setup(GameObjHandle);
	CmdLinearPos.Setup(ViewIndex, &IkUpdater, &DynamicsUpdater);
	CmdLinearRot.Setup(&DynamicsUpdater);
	CmdSetTarget.Setup(GameObjHandle, &DynamicsUpdater, &TargetPlayer, &TargetMotionPlayer, &LensPlayer, AttachActor);
	CmdPlayMotion.Setup(GameObjHandle, &IkUpdater, &DynamicsUpdater, not bObjControl and not bWeaponControl);
	CmdPlayEva.Setup(GameModel, &DynamicsUpdater, bObjControl, bWeaponControl);
	CmdPlayEffEva.Setup(GameModel, &EffectPlayer);
	CmdPlayFade.Setup(GameObjHandle);
	CmdSetIdle.Setup(GameObjHandle, &DynamicsUpdater);
	CmdMount.Setup(GameModel, &DynamicsUpdater);
	CmdHideWeapon.Setup(Model->GetGameObjId(), WeaponHand, bWeaponControl);

	event::CharaUtil::SetGravity(GameObjHandle, false);

	IkUpdater.SetFootEnable(false, event::CharaIkUpdaterFootType_Main);

	if (ExtraPartsId)
	{
		for (uint32 i = 0; i < RSC_NpcList_ExtraParts_COUNT; ++i)
		{
			bool bDisp = RSC_NpcList_ExtraParts(ExtraPartsId, i) != 0;

			PartUpdater.SetDispPart(mm::Str32::Format("ExtraParts%d", i + 1), bDisp);
		}
	}

	if (GameModel)
	{
		if (mm::OneOf(GameModel->GetType(), GfEventModelType_Driver, GfEventModelType_Blade))
		{
			for (uint32 i = 0; i < GF_HAND_COUNT; ++i)
			{
				if (GfObjHandle WeaponObjHandle = GameModel->GetWeaponObjHandle(i))
				{
					const char* ModelName = GfObjUtil::GetModelBaseName(GameObjHandle);
					const char* WeaponMotionName = GfObjUtil::GetModelBaseName(WeaponObjHandle);

					if (mm::String::NullIfEmpty(ModelName) and mm::String::NullIfEmpty(WeaponMotionName))
					{
						GameModel->PlayWeaponAnim(i, mm::Str64::Format("%s_%s_idle", WeaponMotionName, ModelName));
					}
				}
			}

			GameModel->SetWeaponFieldMount();
		}

		UpdateScaleWeapon();

		for (uint32 i = 0; i < GF_HAND_COUNT; ++i)
		{
			UpdateHideWeapon(i);
		}

		UpdateDispJiji();
	}
}

void event::Chara::ExitModelStream()
{
	if (Model)
	{
		if (Type == event::CharaType_ModelStream)
		{
			event::AlphaManager::Get().SetAlpha(GameObjHandle, event::AlphaType_Model, 0.0f, 1.0f);
		}
	}
	else
	{
		if (Flags.Test(event::CharaFlag_AttachCutscene))
		{
			AttachActor->SetGameObjHandle(GfObjHandle());
		}

		CmdSetPosition.Cleanup();
		CmdSetRotation.Cleanup();
		CmdSetTarget.Cleanup();
		CmdLinearPos.Cleanup();
		CmdLinearRot.Cleanup();
		CmdPlayMotion.Cleanup();
		CmdPlayEva.Cleanup();
		CmdPlayEffEva.Cleanup();
		CmdHideWeapon.Cleanup();
		CmdPlayFade.Cleanup();
		CmdSetIdle.Cleanup();
		CmdMount.Cleanup();

		if (Model)
		{
			event::ModelStreamManager::Get().Dispose(Model);

			Model = nullptr;
			GameModel = nullptr;
			GameObjHandle = GfObjHandle();
		}
	}
}

void event::Chara::ResetDynamics(uint32 InFrameCount)
{
	DynamicsUpdater.ResetDynamics(InFrameCount);
}

void event::Chara::SetPosition(const mm::Vec3& InPosition)
{
	if (event::SkipManager::Get().IsSkipFast())
	{
		return;
	}

	Position = InPosition;

	TailCmdQueue.Remove(&CmdSetPosition);

	event::CmdParams CmdParams;

	CmdParams.Args[0].SetFloat(InPosition.X);
	CmdParams.Args[1].SetFloat(InPosition.Y);
	CmdParams.Args[2].SetFloat(InPosition.Z);

	TailCmdQueue.Add(&CmdSetPosition, CmdParams);
}

void event::Chara::SetRotation(const mm::Vec3& InRotation)
{
	if (event::SkipManager::Get().IsSkipFast())
	{
		return;
	}

	Rotation = InRotation;

	TailCmdQueue.Remove(&CmdSetRotation);

	event::CmdParams CmdParams;

	CmdParams.Args[0].SetFloat(InRotation.X);
	CmdParams.Args[1].SetFloat(InRotation.Y);
	CmdParams.Args[2].SetFloat(InRotation.Z);

	TailCmdQueue.Add(&CmdSetRotation, CmdParams);
}

void event::Chara::LinearPosition(const mm::Vec3& InPosition, bool bInAlignToGround, float InDuration, event::Curve InCurve)
{
	if (event::SkipManager::Get().IsSkipFast())
	{
		return;
	}

	mm::Vec3 TargetPosition = InPosition;

	if (bInAlignToGround)
	{
		event::CharaUtil::SnapHeightToGround(TargetPosition, nullptr);
	}

	if (InDuration == 0.0f)
	{
		Position = TargetPosition;
		PositionTo = TargetPosition;

		ParallelCmdQueue.Remove(&CmdLinearPos);
	}
	else
	{
		PositionTo = TargetPosition;
	}

	event::CmdParams CmdParams;

	CmdParams.Args[0].SetPtr(this);
	CmdParams.Args[1].SetFloat(TargetPosition.X);
	CmdParams.Args[2].SetFloat(TargetPosition.Y);
	CmdParams.Args[3].SetFloat(TargetPosition.Z);
	CmdParams.Args[4].SetFloat(InDuration);
	CmdParams.Args[5].SetFloat(InCurve);

	ParallelCmdQueue.Add(&CmdLinearPos, CmdParams);

	CmdPlayEva.SetPosition(InPosition);
}

void event::Chara::LinearRotation(const mm::Vec3& InRotation, float InDuration, event::Curve InCurve)
{
	if (event::SkipManager::Get().IsSkipFast())
	{
		return;
	}

	if (InDuration == 0.0f)
	{
		Rotation = InRotation;
		RotationTo = InRotation;

		ParallelCmdQueue.Remove(&CmdLinearRot);
	}
	else
	{
		RotationTo = InRotation;
	}

	event::CmdParams CmdParams;

	CmdParams.Args[0].SetPtr(this);
	CmdParams.Args[1].SetFloat(InRotation.X);
	CmdParams.Args[2].SetFloat(InRotation.Y);
	CmdParams.Args[3].SetFloat(InRotation.Z);
	CmdParams.Args[4].SetFloat(InDuration);
	CmdParams.Args[5].SetFloat(InCurve);

	ParallelCmdQueue.Add(&CmdLinearRot, CmdParams);
}

void event::Chara::WalkPosition(const mm::Vec3& InPosition, event::CharaWalkType InType, bool bInAlignToGround)
{
	if (event::SkipManager::Get().IsSkipFast())
	{
		return;
	}

	if (InType == event::CharaWalkType_Warp)
	{
		Position = InPosition;

		SequentialCmdQueue.Remove(&CmdWalkPos);
	}
	else
	{
		mm::Vec3 Displacement = InPosition - Position;

		if (mm::Vec3::Length(Displacement) <= 0.1f)
		{
			return;
		}

		Rotation = mm::Vec3(0.0f, mm::Math::ATan2(Displacement.X, Displacement.Z), 0.0f);
	}

	PositionTo = InPosition;

	event::CmdParams CmdParams;

	CmdParams.Args[0].SetPtr(this);
	CmdParams.Args[1].SetFloat(InPosition.X);
	CmdParams.Args[2].SetFloat(InPosition.Y);
	CmdParams.Args[3].SetFloat(InPosition.Z);
	CmdParams.Args[4].SetInt(InType);
	CmdParams.Args[5].SetBool(bInAlignToGround);

	if (InType == event::CharaWalkType_Warp)
	{
		ParallelCmdQueue.Add(&CmdWalkPos, CmdParams);
	}
	else
	{
		SequentialCmdQueue.Add(&CmdWalkPos, CmdParams);
	}

	CmdPlayEva.SetPosition(InPosition);
}

void event::Chara::TurnRotation(const mm::Vec3& InRotation, event::CharaTurnType InType, float InSpeed)
{
	if (event::SkipManager::Get().IsSkipFast())
	{
		return;
	}

	if (InType == event::CharaTurnType_Warp)
	{
		SequentialCmdQueue.Remove(&CmdTurnRot);
	}

	Rotation = InRotation;
	RotationTo = InRotation;

	event::CmdParams CmdParams;

	CmdParams.Args[0].SetPtr(this);
	CmdParams.Args[1].SetFloat(InRotation.X);
	CmdParams.Args[2].SetFloat(InRotation.Y);
	CmdParams.Args[3].SetFloat(InRotation.Z);
	CmdParams.Args[4].SetInt(InType);
	CmdParams.Args[5].SetFloat(InSpeed);

	if (InType == event::CharaTurnType_Warp)
	{
		ParallelCmdQueue.Add(&CmdTurnRot, CmdParams);
	}
	else
	{
		SequentialCmdQueue.Add(&CmdTurnRot, CmdParams);
	}
}

void event::Chara::SetTarget(const event::TarAxis& InTarAxis, float InDuration, event::CharaTargetType InType, event::CharaAimType InAimType, float InBlendInDuration, float InBlendOutDuration)
{
	if (event::SkipManager::Get().IsSkipFast())
	{
		return;
	}

	if (event::SeqManager::Get().GetSeqInfo().IsField())
	{
		if (event::CharaFacialUtil::CheckDriverId(GameObjHandle, GfDriverId_Nia))
		{
			event::CharaActionType ActionType = GetActionType();

			if (mm::OneOf(ActionType, event::CharaActionType_Action_04, event::CharaActionType_Action_09))
			{
				return;
			}
		}
	}

	TailCmdQueue.Remove(&CmdSetTarget);

	event::CmdParams CmdParams;

	CmdParams.Args[0].SetPtr(this);
	CmdParams.Args[1].SetInt(InTarAxis.GetType());
	CmdParams.Args[2].SetFloat(InTarAxis.GetValue().X);
	CmdParams.Args[3].SetFloat(InTarAxis.GetValue().Y);
	CmdParams.Args[4].SetFloat(InTarAxis.GetValue().Z);
	CmdParams.Args[5].SetFloat(InDuration);
	CmdParams.Args[6].SetInt(InType);
	CmdParams.Args[7].SetInt(InAimType);
	CmdParams.Args[8].SetFloat(InBlendInDuration);
	CmdParams.Args[9].SetFloat(InBlendOutDuration);

	TailCmdQueue.Add(&CmdSetTarget, CmdParams);
}

void event::Chara::ResetTarget()
{
	TailCmdQueue.Remove(&CmdSetTarget);
}

void event::Chara::SetIdle(event::CharaIdleType InType)
{
	if (event::SkipManager::Get().IsSkipFast())
	{
		return;
	}

	SequentialCmdQueue.Remove(&CmdSetIdle);
	SequentialCmdQueue.Remove(&CmdPlayActionAuto);
	SequentialCmdQueue.Remove(&CmdPlayAction);

	event::CmdParams CmdParams;

	CmdParams.Args[0].SetPtr(this);
	CmdParams.Args[1].SetInt(InType);

	SequentialCmdQueue.Add(&CmdSetIdle, CmdParams);
}

void event::Chara::PlayFade(bool bInFadeOut, float InDuration)
{
	if (event::SkipManager::Get().IsSkipFast())
	{
		return;
	}

	ParallelCmdQueue.Remove(&CmdPlayFade);

	event::CmdParams CmdParams;

	CmdParams.Args[0].SetPtr(this);
	CmdParams.Args[1].SetBool(bInFadeOut);
	CmdParams.Args[2].SetFloat(InDuration);

	ParallelCmdQueue.Add(&CmdPlayFade, CmdParams);

	if (bInFadeOut)
	{
		Flags.Set(event::CharaFlag_FadeOut);
	}
	else
	{
		Flags.Clear(event::CharaFlag_FadeOut);
	}
}

void event::Chara::PlayMotion(const char* InPath, float InDuration, float InSpeed, float InStartFrame)
{
	if (event::SkipManager::Get().IsSkipFast())
	{
		return;
	}

	if (event::DebugManager::Get().IsFailureSkip())
	{
		return;
	}

	if (mm::OneOf(Type, event::CharaType_ModelStream, event::CharaType_GameObjStream))
	{
		InitModelStream();

		Flags.Set(event::CharaFlag_ModelStream);
		StreamLife = InDuration;
	}

	ParallelCmdQueue.Remove(&CmdPlayMotion);
	ParallelCmdQueue.Remove(&CmdPlayMotionABC);

	event::CmdParams CmdParams;

	CmdParams.Args[0].SetPtr(this);
	CmdParams.Args[1].SetString(InPath);
	CmdParams.Args[2].SetFloat(InDuration);
	CmdParams.Args[3].SetFloat(InSpeed);
	CmdParams.Args[4].SetFloat(InStartFrame);

	ParallelCmdQueue.Add(&CmdPlayMotion, CmdParams);

	if (event::CharaManager::Get().IsStreamMode())
	{
		ParallelCmdQueue.Remove(&CmdPlayEva);
		ParallelCmdQueue.Remove(&CmdPlayEffEva);
		ParallelCmdQueue.Remove(&CmdHideWeapon);

		CmdParams.Args[0].SetPtr(this);
		CmdParams.Args[1].SetString(InPath);
		CmdParams.Args[2].SetFloat(InDuration);
		CmdParams.Args[3].SetFloat(InSpeed);

		ParallelCmdQueue.Add(&CmdPlayEva, CmdParams);

		CmdParams.Args[0].SetPtr(this);
		CmdParams.Args[1].SetString(InPath);
		CmdParams.Args[2].SetFloat(InDuration);
		CmdParams.Args[3].SetFloat(InSpeed);

		ParallelCmdQueue.Add(&CmdPlayEffEva, CmdParams);

		CmdParams.Args[0].SetPtr(this);
		CmdParams.Args[1].SetFloat(InDuration);

		ParallelCmdQueue.Add(&CmdHideWeapon, CmdParams);
	}
}

void event::Chara::PlayMotionABC(const char* InPathIn, const char* InPathLoop, const char* InPathOut, float InDurationIn, float InDurationOut, float InSpeed, float InBlendInDuration, float InBlendOutDuration, float InStartFrame)
{
	if (event::SkipManager::Get().IsSkipFast())
	{
		return;
	}

	ParallelCmdQueue.Remove(&CmdPlayMotion);
	ParallelCmdQueue.Remove(&CmdPlayMotionABC);

	event::CmdParams CmdParams;

	CmdParams.Args[0].SetPtr(this);
	CmdParams.Args[1].SetString(InPathIn);
	CmdParams.Args[2].SetString(InPathLoop);
	CmdParams.Args[3].SetString(InPathOut);
	CmdParams.Args[4].SetFloat(InDurationIn);
	CmdParams.Args[5].SetFloat(InDurationOut);
	CmdParams.Args[6].SetFloat(InSpeed);
	CmdParams.Args[7].SetFloat(InBlendInDuration);
	CmdParams.Args[8].SetFloat(InBlendOutDuration);
	CmdParams.Args[9].SetFloat(InStartFrame);

	ParallelCmdQueue.Add(&CmdPlayMotionABC, CmdParams);
}

void event::Chara::PlayAction(event::CharaActionType InType, float InDuration, bool bInBlendIn, bool bInBlendOut)
{
	if (event::SkipManager::Get().IsSkipFast())
	{
		return;
	}

	if (event::CharaManager::Get().IsSeamlessAction())
	{
		if (SequentialCmdQueue.HasCommand(&CmdPlayAction))
		{
			if (CmdPlayAction.GetType() == InType)
			{
				CmdPlayAction.SetSeamless();
			}
		}
	}

	if (event::SeqManager::Get().GetSeqInfo().IsField())
	{
		if (event::CharaFacialUtil::CheckDriverId(GameObjHandle, GfDriverId_Nia))
		{
			if (mm::OneOf(InType, event::CharaActionType_Action_04, event::CharaActionType_Action_09))
			{
				TailCmdQueue.Remove(&CmdSetTarget);
			}
		}
	}

	SequentialCmdQueue.Remove(&CmdSetIdle);
	SequentialCmdQueue.Remove(&CmdPlayActionAuto);
	SequentialCmdQueue.Remove(&CmdPlayAction);

	event::CmdParams CmdParams;

	CmdParams.Args[0].SetPtr(this);
	CmdParams.Args[1].SetInt(InType);
	CmdParams.Args[2].SetFloat(InDuration);
	CmdParams.Args[3].SetBool(bInBlendIn);
	CmdParams.Args[4].SetBool(bInBlendOut);

	SequentialCmdQueue.Add(&CmdPlayAction, CmdParams);
}

void event::Chara::PlayAutoAction(float InDuration)
{
	if (event::SkipManager::Get().IsSkipFast())
	{
		return;
	}

	if (event::CharaManager::Get().IsAutoTalkMode())
	{
		SequentialCmdQueue.Remove(&CmdSetIdle);
		SequentialCmdQueue.Remove(&CmdPlayAction);
		SequentialCmdQueue.Remove(&CmdPlayActionAuto);

		event::CmdParams CmdParams;

		CmdParams.Args[0].SetPtr(this);
		CmdParams.Args[1].SetFloat(InDuration);

		SequentialCmdQueue.Add(&CmdPlayActionAuto, CmdParams);
	}
}

void event::Chara::PlayHead(event::CharaHeadType InType, float InDuration, bool bInBlendIn, bool bInBlendOut)
{
	if (event::SkipManager::Get().IsSkipFast())
	{
		return;
	}

	ParallelCmdQueue.Remove(&CmdPlayHead);

	event::CmdParams CmdParams;

	CmdParams.Args[0].SetPtr(this);
	CmdParams.Args[1].SetInt(InType);
	CmdParams.Args[2].SetFloat(InDuration);
	CmdParams.Args[3].SetBool(bInBlendIn);
	CmdParams.Args[4].SetBool(bInBlendOut);

	ParallelCmdQueue.Add(&CmdPlayHead, CmdParams);
}

void event::Chara::PlayFacial(event::CharaFacialType InType, float InDuration, int32 InBrowId, float InBrowWeight, int32 InEyeId, float InEyeWeight, int32 InLipId, float InLipWeight, float InBlendInDuration, float InBlendOutDuration)
{
	if (event::SkipManager::Get().IsSkipFast())
	{
		return;
	}

	ParallelCmdQueue.Remove(&CmdPlayFacial);

	event::CmdParams CmdParams;

	CmdParams.Args[0].SetPtr(this);
	CmdParams.Args[1].SetInt(InType);
	CmdParams.Args[2].SetFloat(InDuration);
	CmdParams.Args[3].SetInt(InBrowId);
	CmdParams.Args[4].SetFloat(InBrowWeight);
	CmdParams.Args[5].SetInt(InEyeId);
	CmdParams.Args[6].SetFloat(InEyeWeight);
	CmdParams.Args[7].SetInt(InLipId);
	CmdParams.Args[8].SetFloat(InLipWeight);
	CmdParams.Args[9].SetFloat(InBlendInDuration);
	CmdParams.Args[10].SetFloat(InBlendOutDuration);

	ParallelCmdQueue.Add(&CmdPlayFacial, CmdParams);
}

void event::Chara::PlayTalk(bool bInManual, float InDuration, bool bInLipWeightCombine, bool bInLipsync, float InLipWeight, float InLipSpeed, float InHeadWeight, float InHeadSpeed)
{
	if (event::SkipManager::Get().IsSkipFast())
	{
		return;
	}

	if (not bInManual)
	{
		if (ParallelCmdQueue.HasCommand(&CmdPlayTalk))
		{
			if (not CmdPlayTalk.IsManual())
			{
				return;
			}
		}
	}

	ParallelCmdQueue.Remove(&CmdPlayTalk);

	event::CmdParams CmdParams;

	CmdParams.Args[0].SetPtr(this);
	CmdParams.Args[1].SetBool(bInManual);
	CmdParams.Args[2].SetFloat(InDuration);
	CmdParams.Args[3].SetBool(bInLipWeightCombine);
	CmdParams.Args[4].SetBool(bInLipsync);
	CmdParams.Args[5].SetFloat(InLipWeight);
	CmdParams.Args[6].SetFloat(InLipSpeed);
	CmdParams.Args[7].SetFloat(InHeadWeight);
	CmdParams.Args[8].SetFloat(InHeadSpeed);

	ParallelCmdQueue.Add(&CmdPlayTalk, CmdParams);
}

void event::Chara::PlayAutoTalk(float InDuration)
{
	if (event::SkipManager::Get().IsSkipFast())
	{
		return;
	}

	if (event::CharaManager::Get().IsAutoTalkMode())
	{
		ParallelCmdQueue.Remove(&CmdPlayTalkAuto);

		event::CmdParams CmdParams;

		CmdParams.Args[0].SetPtr(this);
		CmdParams.Args[1].SetFloat(InDuration);

		ParallelCmdQueue.Add(&CmdPlayTalkAuto, CmdParams);
	}
}

void event::Chara::PlayWink(event::CharaWinkType InType, float InDuration, bool bInManual, float InLensTargeyX, float InLensTargetY, uint32 InTargetCharacterIndex, bool bInBlendIn, bool bInBlendOut)
{
	if (event::SkipManager::Get().IsSkipFast())
	{
		return;
	}

	ParallelCmdQueue.Remove(&CmdPlayWink);

	event::CmdParams CmdParams;

	CmdParams.Args[0].SetPtr(this);
	CmdParams.Args[1].SetInt(InType);
	CmdParams.Args[2].SetFloat(InDuration);
	CmdParams.Args[3].SetBool(bInManual);
	CmdParams.Args[4].SetFloat(InLensTargeyX);
	CmdParams.Args[5].SetFloat(InLensTargetY);
	CmdParams.Args[6].SetInt(InTargetCharacterIndex);
	CmdParams.Args[7].SetBool(bInBlendIn);
	CmdParams.Args[8].SetBool(bInBlendOut);

	ParallelCmdQueue.Add(&CmdPlayWink, CmdParams);
}

void event::Chara::PlayVolumeFade(uint32 InLayerIndex, uint32 InId, const mm::Vec3& InScale, const mm::Vec3& InCenter, uint32 InMeshIndex, float InDistance, float InDirectivity, float InRatio)
{
	EffectPlayer.PlayVolumeFade(InLayerIndex, InId, InScale, InCenter, InMeshIndex, InDistance, InDirectivity, InRatio);
}

void event::Chara::StopVolumeFade(uint32 InLayerIndex)
{
	EffectPlayer.StopVolumeFade(InLayerIndex);
}

void event::Chara::PlayVolumeFadeAnim(uint32 InLayerIndex, float InRatio, float InDuration)
{
	EffectPlayer.PlayVolumeFadeAnim(InLayerIndex, InRatio, InDuration);
}

void event::Chara::PlayRimBloom(uint32 InId)
{
	EffectPlayer.PlayRimBloom(InId);
}

void event::Chara::StopRimBloom()
{
	EffectPlayer.StopRimBloom();
}

void event::Chara::Mount(event::Chara* InMountToCharacter, const char* InMountToBoneName, const mm::Vec3& InPosition, const mm::Vec3& InRotation)
{
	if (event::SkipManager::Get().IsSkipFast())
	{
		return;
	}

	ParallelCmdQueue.Remove(&CmdMount);

	if (InMountToCharacter)
	{
		event::CmdParams CmdParams;

		CmdParams.Args[0].SetPtr(InMountToCharacter->GetGameModel());
		CmdParams.Args[1].SetString(InMountToBoneName);
		CmdParams.Args[2].SetFloat(InPosition.X);
		CmdParams.Args[3].SetFloat(InPosition.Y);
		CmdParams.Args[4].SetFloat(InPosition.Z);
		CmdParams.Args[5].SetFloat(InRotation.X);
		CmdParams.Args[6].SetFloat(InRotation.Y);
		CmdParams.Args[7].SetFloat(InRotation.Z);

		ParallelCmdQueue.Add(&CmdMount, CmdParams);

		Flags.Set(event::CharaFlag_Mount);
	}
	else
	{
		event::CmdParams CmdParams;

		CmdParams.Args[0].SetPtr(nullptr);
		CmdParams.Args[1].SetString("");
		CmdParams.Args[2].SetFloat(0.0f);
		CmdParams.Args[3].SetFloat(0.0f);
		CmdParams.Args[4].SetFloat(0.0f);
		CmdParams.Args[5].SetFloat(0.0f);
		CmdParams.Args[6].SetFloat(0.0f);
		CmdParams.Args[7].SetFloat(0.0f);

		ParallelCmdQueue.Add(&CmdMount, CmdParams);

		Flags.Clear(event::CharaFlag_Mount);
	}
}

void event::Chara::Unmount()
{
	Mount(nullptr, "", mm::Vec3::Zero, mm::Vec3::Zero);
}

void event::Chara::SetDispPart(const char* InName, bool bInEnable)
{
	if (event::SkipManager::Get().IsSkipFast())
	{
		return;
	}

	PartUpdater.SetDispPart(InName, bInEnable);
}

void event::Chara::SetDispWeaponPart(const char* InName, bool bInEnable)
{
	if (event::SkipManager::Get().IsSkipFast())
	{
		return;
	}

	PartUpdater.SetDispWeaponPart(InName, bInEnable);
}

void event::Chara::SetHideWeapon(event::CharaWeaponHideType InType, bool bInHide, uint8 InHand)
{
	if (event::SkipManager::Get().IsSkipFast())
	{
		return;
	}

	mm::Bit::Set(HideWeaponBitmap[InHand], InType, bInHide);

	if (GameModel)
	{
		GameModel->SetDispWeapon(InHand, not HideWeaponBitmap[InHand]);
	}
}

void event::Chara::SetWeaponScale(float InScale)
{
	if (event::SkipManager::Get().IsSkipFast())
	{
		return;
	}

	WeaponScale = InScale;

	if (not GameModel)
	{
		return;
	}

	if (GfEventModelWeapon* WeaponGameModel = GameModel->AsWeapon())
	{
		WeaponGameModel->SetScale(InScale);
	}
}

void event::Chara::SetEtcParam(const char* InName, float InValue)
{
	if (event::SkipManager::Get().IsSkipFast())
	{
		return;
	}

	PartUpdater.SetEtcParam(InName, InValue);
}

void event::Chara::SetDispJiji(bool bInEnable)
{
	if (event::SkipManager::Get().IsSkipFast())
	{
		return;
	}

	if (bInEnable)
	{
		Flags.Set(event::CharaFlag_DispJiji);
	}
	else
	{
		Flags.Clear(event::CharaFlag_DispJiji);
	}

	UpdateDispJiji();
}

void event::Chara::UpdateDispJiji()
{
	if (not GameModel)
	{
		return;
	}

	if (GfEventModelDriver* DriverGameModel = GameModel->AsDriver())
	{
		GfObjAcc GameObjAcc(GameModel->GetObjHandle());

		if (GameObjAcc.GetId() == GfDriverId_Rex)
		{
			DriverGameModel->SetDispJiji(Flags.Test(event::CharaFlag_DispJiji));
		}
	}
}

void event::Chara::UpdateHideWeapon(uint8 InHand)
{
	if (not GameModel)
	{
		return;
	}

	if (mm::OneOf(GameModel->GetType(), GfEventModelType_Driver, GfEventModelType_Blade, GfEventModelType_Enemy))
	{
		GameModel->SetDispWeapon(InHand, not HideWeaponBitmap[InHand]);
	}
}

void event::Chara::UpdateScaleWeapon()
{
	if (not GameModel)
	{
		return;
	}

	if (GfEventModelWeapon* WeaponGameModel = GameModel->AsWeapon())
	{
		WeaponGameModel->SetScale(WeaponScale);
	}
}

GfObjHandle event::Chara::GetGameObjHandle() const
{
	return GameObjHandle;
}

GfEventModel* event::Chara::GetGameModel() const
{
	return GameModel;
}

event::AttachActor* event::Chara::GetAttachActor() const
{
	return AttachActor;
}

const char* event::Chara::GetName() const
{
	return Name;
}

mm::Vec3 event::Chara::GetPosition() const
{
	return Position;
}

mm::Vec3 event::Chara::GetPositionTo() const
{
	if (SequentialCmdQueue.HasCommand(&CmdWalkPos))
	{
		return PositionTo;
	}

	if (ParallelCmdQueue.HasCommand(&CmdWalkPos))
	{
		return PositionTo;
	}

	if (ParallelCmdQueue.HasCommand(&CmdLinearPos))
	{
		return PositionTo;
	}

	return Position;
}

mm::Vec3 event::Chara::GetRotation() const
{
	return Rotation;
}

mm::Vec3 event::Chara::GetRotationTo() const
{
	if (SequentialCmdQueue.HasCommand(&CmdTurnRot))
	{
		return RotationTo;
	}

	if (ParallelCmdQueue.HasCommand(&CmdTurnRot))
	{
		return RotationTo;
	}

	if (ParallelCmdQueue.HasCommand(&CmdLinearRot))
	{
		return RotationTo;
	}

	return Rotation;
}

mm::Vec3 event::Chara::GetTarget() const
{
	return CmdSetTarget.GetPosition();
}

mm::Vec3 event::Chara::GetEyePosition() const
{
	return Position + mm::Vec3(0.0f, EyeOffset, 0.0f);
}

float event::Chara::GetEyeOffset() const
{
	return EyeOffset;
}

event::CharaIdleType event::Chara::GetIdleType() const
{
	if (not SequentialCmdQueue.HasCommand(&CmdSetIdle))
	{
		return event::CharaIdleType_A;
	}

	return CmdSetIdle.GetType();
}

event::CharaHeadType event::Chara::GetHeadType() const
{
	if (not ParallelCmdQueue.HasCommand(&CmdPlayHead))
	{
		return event::CharaHeadType_None;
	}

	return CmdPlayHead.GetType();
}

event::CharaFacialType event::Chara::GetFacialType() const
{
	if (not ParallelCmdQueue.HasCommand(&CmdPlayFacial))
	{
		return event::CharaFacialType_Idle;
	}

	return CmdPlayFacial.GetType();
}

event::CharaActionType event::Chara::GetActionType() const
{
	if (not SequentialCmdQueue.HasCommand(&CmdPlayAction))
	{
		return event::CharaActionType_None;
	}

	return CmdPlayAction.GetType();
}

float event::Chara::GetActionLife() const
{
	if (SequentialCmdQueue.HasCommand(&CmdPlayAction))
	{
		return CmdPlayAction.GetLife();
	}

	return 0.0f;
}

const event::FrameInfo& event::Chara::GetFrameInfo() const
{
	return FrameInfo;
}

bool event::Chara::IsLoading() const
{
	return not Flags.Test(event::CharaFlag_ModelInit);
}

bool event::Chara::IsFadeOut() const
{
	return Flags.Test(event::CharaFlag_FadeOut);
}

bool event::Chara::IsTurnable() const
{
	if (TailCmdQueue.HasCommand(&CmdSetRotation))
	{
		return false;
	}

	return true;
}

bool event::Chara::IsTarget() const
{
	return TailCmdQueue.HasCommand(&CmdSetTarget);
}
