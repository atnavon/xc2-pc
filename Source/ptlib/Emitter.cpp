#include "Emitter.h"

#include "Anim.h"
#include "EmitterManager.h"
#include "NoiseUtil.h"
#include "ParticleManager.h"
#include "RenderStreamEmitter.h"

#include "ml/DrLightObjPoint.h"
#include "ml/DrLightObjSpot.h"
#include "ml/DrManager.h"
#include "ml/DrMdoCtlObj.h"
#include "ml/DrMdoManager.h"
#include "ml/DrMdoQuery.h"

#include "mm/Counter.h"

ptlib::Emitter::Emitter()
{
}

ptlib::Emitter::~Emitter()
{
}

void ptlib::Emitter::Finalize()
{
	for (ptlib::Particle* Particle : Particles)
	{
		ClearParticle(Particle);
	}

	mm::SafeRelease(OcclusionQuery);

	BinArg = nullptr;

	ptlib::EmitterManager::Get().RemoveActiveEmitter(this);
	ptlib::EmitterManager::Get().AddFreeEmitter(this);
}

void ptlib::Emitter::Destroy(uint32 InDeadHint)
{
	uint8 DeadType = BinArg->DeadType;

	if (DeadType == ptlib::bin::DeadType_Hint)
	{
		switch (InDeadHint)
		{
			case ptlib::DEAD_HINT_STOP:
				DeadType = ptlib::bin::DeadType_Stop;
				break;
			case ptlib::DEAD_HINT_KILL:
				DeadType = ptlib::bin::DeadType_Free;
				break;
			default:
				DeadType = InDeadHint + 1;
				break;
		}
	}

	switch (DeadType)
	{
		case ptlib::bin::DeadType_Free:
		{
			Free();

			break;
		}
		case ptlib::bin::DeadType_Stop:
		{
			bDead = true;

			Dead(BinArg->DeadLife);

			break;
		}
		default:
		{
			FadeType = ptlib::EmitterFadeType_FadeOut;

			if (not FadeDuration)
			{
				FadeCounter = DeadType - 1;
				FadeDuration = DeadType - 1;
			}

			break;
		}
	}
}

void ptlib::Emitter::Dead(uint32 InLife)
{
	Life = InLife;

	for (ptlib::Particle* Particle : Particles)
	{
		if (Particle->Params.Life == ptlib::LIFE_ENDLESS)
		{
			Particle->Params.Life = 0;
		}
	}
}

void ptlib::Emitter::Free()
{
	Flags.Set(ptlib::EmitterFlag_Free);
	Caster->Callback = nullptr;
}

void ptlib::Emitter::ReleaseStream()
{
	RenderStream->Finalize();
}

void ptlib::Emitter::FreeParticles()
{
	TrailHeadParticle = nullptr;

	for (auto Iter = Particles.Iter(); Iter; ++Iter)
	{
		ptlib::Particle* Particle = *Iter;

		Iter.RemoveCurrent();

		ptlib::EmitterManager::Get().AddFreeParticle(Particle, true);
	}
}

void ptlib::Emitter::Update(float InDeltaFrame)
{
	MM_ASSERT(mm::Math::IsFinite(Params.Speed));

	if (Flags.Test(ptlib::EmitterFlag_New) and not ParentParticle)
	{
		InDeltaFrame = 1.0f;
	}

	Flags.Clear(ptlib::EmitterFlag_New);

	float DeltaFrame = InDeltaFrame * GetEmitterSpeed();
	float PrevAnimationTime = AnimationTime;

	AnimationTime += DeltaFrame;

	if (AnimationTime > ptlib::ANIM_TIME_MAX)
	{
		AnimationTime -= ptlib::ANIM_TIME_MAX_HALF;
	}

	bool bNewFrame = mm::Math::Trunc(PrevAnimationTime) != mm::Math::Trunc(AnimationTime);

	if (FadeDuration and bNewFrame)
	{
		if (FadeType == ptlib::EmitterFadeType_FadeIn)
		{
			if (FadeCounter < FadeDuration)
			{
				FadeCounter++;
			}
		}
		else
		{
			if (FadeCounter > 0)
			{
				FadeCounter--;
			}
		}
	}

	if (Delay > 0.0f)
	{
		Delay -= mm::Math::Max(DeltaFrame, InDeltaFrame);

		if (Delay > -1.0f)
		{
			return;
		}

		DeltaFrame = -Delay;

		Delay = 0.0f;
	}

	uint32 ParticleCount = UpdateParticles(DeltaFrame, bNewFrame);

	if (ParticleCount != NO_INDEX)
	{
		if (bNewFrame)
		{
			if (DeltaFrame <= 1.0f)
			{
				DeltaFrame = 0.0f;
				bNewFrame = false;
			}

			UpdateBurst(ParticleCount, DeltaFrame, bNewFrame);
		}

		if (not ParticleCount and Life <= 0)
		{
			Free();
		}
	}
}

uint32 ptlib::Emitter::UpdateParticles(float InDeltaFrame, bool bInNewFrame)
{
	switch (BinArg->Type)
	{
		case ptlib::bin::EmitterType_Particle:
			return UpdateParticlesNormal(InDeltaFrame, bInNewFrame);
		case ptlib::bin::EmitterType_Trail:
			return UpdateParticlesTrail(InDeltaFrame, bInNewFrame);
		case ptlib::bin::EmitterType_Model:
			return UpdateParticlesModel(InDeltaFrame, bInNewFrame);
		case ptlib::bin::EmitterType_Light:
			return UpdateParticlesLight(InDeltaFrame, bInNewFrame);
		case ptlib::bin::EmitterType_WeaponTrail:
			return UpdateParticlesWeaponTrail(InDeltaFrame, bInNewFrame);
		case ptlib::bin::EmitterType_Blur:
		case ptlib::bin::EmitterType_ScreenBlur:
			return UpdateParticlesBlur(InDeltaFrame, bInNewFrame);
	}

	return 0;
}

uint32 ptlib::Emitter::UpdateParticlesNormal(float InDeltaFrame, bool bInNewFrame)
{
	UpdateCaster();

	if (not CheckOcclusionQuery())
	{
		return NO_INDEX;
	}

	if (Params.Importance < BinArg->Importance)
	{
		return 0;
	}

	UpdateMove();

	mm::Vec3 FieldCenter;
	mm::Vec3 FieldSize;

	UpdateField(FieldCenter, FieldSize);

	uint32 ActiveParticleCount = 0;

	for (auto Iter = Particles.Iter(); Iter; ++Iter)
	{
		ptlib::Particle* Particle = *Iter;

		if (InDeltaFrame > 0.0001f)
		{
			Particle->Params.PrevPosition = Particle->Params.Position;
		}

		if (not UpdateParticleDelay(Particle, InDeltaFrame, bInNewFrame))
		{
			continue;
		}

		if (not UpdateParticleLife(Particle, InDeltaFrame, bInNewFrame))
		{
			Iter.RemoveCurrent();

			FreeParticle(Particle);

			continue;
		}

		ActiveParticleCount++;

		UpdateParticleAnimation(Particle, InDeltaFrame, false);
		UpdateParticleUv23(Particle, InDeltaFrame, false);
		UpdateParticleMove(Particle, InDeltaFrame, true);
		UpdateParticleField(Particle, FieldCenter, FieldSize);
		UpdateParticleFlowMap(Particle, InDeltaFrame, bInNewFrame);
	}

	return ActiveParticleCount;
}

uint32 ptlib::Emitter::UpdateParticlesTrail(float InDeltaFrame, bool bInNewFrame)
{
	ptlib::Particle* PropertyParticle = GetTrailPropertyParticle();

	if (PropertyParticle)
	{
		UpdateParticleUv23(PropertyParticle, InDeltaFrame, true);
	}

	UpdateMove();

	uint32 ActiveParticleCount = 0;
	ptlib::Particle* PrevParticle = nullptr;
	ptlib::Particle* PrevPrevParticle = nullptr;
	bool bInterp = false;

	for (auto Iter = Particles.Iter(); Iter; ++Iter)
	{
		ptlib::Particle* Particle = *Iter;

		if (not UpdateParticleDelay(Particle, InDeltaFrame, bInNewFrame))
		{
			continue;
		}

		if (Particle == PropertyParticle)
		{
			continue;
		}

		if (not UpdateParticleLife(Particle, InDeltaFrame, bInNewFrame))
		{
			Iter.RemoveCurrent();

			FreeParticle(Particle);

			continue;
		}

		Particle->Ext->Interp.PrevPointParticle = PrevParticle;

		ActiveParticleCount++;

		if (Particle->Ext->Interp.Alpha != 0.0f)
		{
			bInterp = true;

			continue;
		}

		if (PrevPrevParticle)
		{
			PrevPrevParticle->Ext->Interp.AfterNextPointParticle = Particle;
		}

		if (PrevParticle)
		{
			PrevParticle->Ext->Interp.NextPointParticle = Particle;
		}

		UpdateParticleAnimation(Particle, InDeltaFrame, false);
		UpdateParticleMove(Particle, InDeltaFrame, false);
		UpdateParticleTrailFit(Particle, PropertyParticle);

		PrevPrevParticle = PrevParticle;
		PrevParticle = Particle;
	}

	if (TrailHeadParticle and not bInNewFrame)
	{
		UpdateParticleTrailHead(PropertyParticle);
	}

	if (PropertyParticle and ActiveParticleCount > 1)
	{
		PropertyParticle->Params.BaseSize = 1.0f / (ActiveParticleCount - 1);
	}

	if (bInterp)
	{
		for (ptlib::Particle* Particle : Particles)
		{
			if (Particle != PropertyParticle)
			{
				if (Particle->Ext->Interp.Alpha != 0.0f)
				{
					UpdateParticleTrailInterp(Particle);
				}
			}
		}
	}

	return ActiveParticleCount;
}

uint32 ptlib::Emitter::UpdateParticlesModel(float InDeltaFrame, bool bInNewFrame)
{
	UpdateCaster();
	UpdateMove();

	mm::Vec3 FieldCenter;
	mm::Vec3 FieldSize;

	UpdateField(FieldCenter, FieldSize);

	uint32 ActiveParticleCount = 0;

	for (auto Iter = Particles.Iter(); Iter; ++Iter)
	{
		ptlib::Particle* Particle = *Iter;

		if (not UpdateParticleDelay(Particle, InDeltaFrame, bInNewFrame))
		{
			continue;
		}

		if (not UpdateParticleLife(Particle, InDeltaFrame, bInNewFrame))
		{
			Iter.RemoveCurrent();

			FreeParticle(Particle);

			continue;
		}

		ActiveParticleCount++;

		UpdateParticleAnimation(Particle, InDeltaFrame, false);
		UpdateParticleMove(Particle, InDeltaFrame, true);
		UpdateParticleField(Particle, FieldCenter, FieldSize);
		UpdateParticleModel(Particle);
	}

	return ActiveParticleCount;
}

uint32 ptlib::Emitter::UpdateParticlesLight(float InDeltaFrame, bool bInNewFrame)
{
	UpdateCaster();
	UpdateMove();

	uint32 ActiveParticleCount = 0;

	for (auto Iter = Particles.Iter(); Iter; ++Iter)
	{
		ptlib::Particle* Particle = *Iter;

		if (not UpdateParticleDelay(Particle, InDeltaFrame, bInNewFrame))
		{
			continue;
		}

		if (not UpdateParticleLife(Particle, InDeltaFrame, bInNewFrame))
		{
			Iter.RemoveCurrent();

			FreeParticle(Particle);

			continue;
		}

		ActiveParticleCount++;

		UpdateParticleAnimation(Particle, InDeltaFrame, false);
		UpdateParticleMove(Particle, InDeltaFrame, false);
		UpdateParticleLight(Particle);
	}

	return ActiveParticleCount;
}

uint32 ptlib::Emitter::UpdateParticlesWeaponTrail(float InDeltaFrame, bool bInNewFrame)
{
	ptlib::Particle* PropertyParticle = GetTrailPropertyParticle();

	if (PropertyParticle)
	{
		UpdateParticleUv23(PropertyParticle, InDeltaFrame, true);
	}

	UpdateMove();

	uint32 ActiveParticleCount = 0;
	ptlib::Particle* PrevParticle = nullptr;
	ptlib::Particle* PrevPrevParticle = nullptr;

	for (auto Iter = Particles.Iter(); Iter; ++Iter)
	{
		ptlib::Particle* Particle = *Iter;

		if (not UpdateParticleDelay(Particle, InDeltaFrame, bInNewFrame))
		{
			continue;
		}

		if (Particle == PropertyParticle)
		{
			continue;
		}

		if (not UpdateParticleLife(Particle, InDeltaFrame, bInNewFrame))
		{
			Iter.RemoveCurrent();

			FreeParticle(Particle);

			continue;
		}

		Particle->Ext->Interp.PrevPointParticle = PrevParticle;

		ActiveParticleCount++;

		if (Particle->Ext->Interp.Alpha != 0.0f)
		{
			continue;
		}

		if (PrevPrevParticle)
		{
			PrevPrevParticle->Ext->Interp.AfterNextPointParticle = Particle;
		}

		if (PrevParticle)
		{
			PrevParticle->Ext->Interp.NextPointParticle = Particle;
		}

		UpdateParticleAnimation(Particle, InDeltaFrame, false);
		UpdateParticleMove(Particle, InDeltaFrame, false);
		UpdateParticleUv23(Particle, InDeltaFrame, false);
		UpdateParticleFlowMap(Particle, InDeltaFrame, bInNewFrame);

		PrevPrevParticle = PrevParticle;
		PrevParticle = Particle;
	}

	return ActiveParticleCount;
}

uint32 ptlib::Emitter::UpdateParticlesBlur(float InDeltaFrame, bool bInNewFrame)
{
	uint32 ActiveParticleCount = 0;

	for (auto Iter = Particles.Iter(); Iter; ++Iter)
	{
		ptlib::Particle* Particle = *Iter;

		if (not UpdateParticleDelay(Particle, InDeltaFrame, bInNewFrame))
		{
			continue;
		}

		if (not UpdateParticleLife(Particle, InDeltaFrame, bInNewFrame))
		{
			Iter.RemoveCurrent();

			FreeParticle(Particle);

			continue;
		}

		ActiveParticleCount++;

		UpdateParticleAnimation(Particle, InDeltaFrame, false);
		UpdateParticleUv23(Particle, InDeltaFrame, false);
	}

	return ActiveParticleCount;
}

void ptlib::Emitter::UpdateParticlesBurst(float InDeltaFrame, bool bInNewFrame)
{
	for (auto Iter = Particles.Iter(); Iter; ++Iter)
	{
		ptlib::Particle* Particle = *Iter;

		if (InDeltaFrame > 0.0001f)
		{
			Particle->Params.PrevPosition = Particle->Params.Position;
		}

		if (not UpdateParticleDelay(Particle, InDeltaFrame, bInNewFrame))
		{
			continue;
		}

		if (not UpdateParticleLife(Particle, InDeltaFrame, bInNewFrame))
		{
			Iter.RemoveCurrent();

			FreeParticle(Particle);

			continue;
		}

		UpdateParticleAnimation(Particle, InDeltaFrame, false);
		UpdateParticleUv23(Particle, InDeltaFrame, false);
	}
}

void ptlib::Emitter::UpdateCaster()
{
	CalcStartToGoalAxis(Caster->AxisMatrix, Caster->Scale, BinArg->StartAxisType, false);

	Caster->Rotation = mm::Quat::RotationMatrix(Caster->AxisMatrix);
}

void ptlib::Emitter::UpdateMove()
{
	if (BinNewtonData)
	{
		NewtonPosition = BinNewtonData->Position;

		if (BinArg->FollowPositionType == ptlib::bin::FollowType_None)
		{
			mm::Mat44 AxisMatrix;
			float Scale;

			CalcStartToGoalAxis(AxisMatrix, Scale, BinNewtonData->AxisType, false);

			NewtonPosition += mm::Mat44::GetTranslation(AxisMatrix);
		}
	}

	if (BinVortexData)
	{
		mm::Mat44 AxisMatrix;
		float Scale;

		CalcStartToGoalAxis(AxisMatrix, Scale, BinArg->StartAxisType, false);

		if (BinArg->FollowPositionType == ptlib::bin::FollowType_Parent)
		{
			mm::Mat44::SetTranslationInline(AxisMatrix, mm::Vec3::Zero);
		}

		if (BinArg->FollowRotationType == ptlib::bin::FollowType_Parent)
		{
			mm::Mat44::SetRotationInline(AxisMatrix, mm::Mat44::Identity);
		}

		if (BinArg->FollowScaleType == ptlib::bin::FollowType_None)
		{
			mm::Mat44::ScaleInline(AxisMatrix, Scale);
		}

		VortexPosition = mm::Mat44::TransformPos(AxisMatrix, BinArg->StartPosition);

		if (IsValidParentParticle())
		{
			if (BinArg->FollowPositionType == ptlib::bin::FollowType_None)
			{
				VortexPosition += CalcFollowPosition(ParentParticle, BinArg->StartAxisType);
			}
		}
	}
}

void ptlib::Emitter::UpdateField(mm::Vec3& OutCenter, mm::Vec3& OutSize)
{
	if (FieldType == ptlib::EmitterFieldType_None)
	{
		return;
	}

	const ptlib::CameraParams& CameraParams = ptlib::ParticleManager::Get().GetCameraParams();

	OutCenter.X = Caster->AxisMatrix.O.X;
	OutCenter.Y = BinArg->StartPosition.y - (FieldRange.Y * 0.5f);
	OutCenter.Z = Caster->AxisMatrix.O.Z;

	if (FieldType == ptlib::EmitterFieldType_Camera)
	{
		OutCenter.Y += CameraParams.InvViewMatrix.O.Y + CameraParams.InvViewMatrix.F.Y * FieldDepthOffset;
	}

	OutSize.X = FieldRange.X * 0.5f;
	OutSize.Y = OutCenter.Y + FieldRange.Y;
	OutSize.Z = FieldRange.Z * 0.5f;

	if (FieldType == ptlib::EmitterFieldType_Ground)
	{
		float MinX = OutCenter.X - OutSize.X;
		float MaxX = OutCenter.X + OutSize.X;
		float MinZ = OutCenter.Z - OutSize.Z;
		float MaxZ = OutCenter.Z + OutSize.Z;
		float Height = CameraParams.InvViewMatrix.O.Y + FieldHeightOffset;

		FieldGroundHeights[0] = CheckGround(mm::Vec3(MinX, Height, MinZ), 0.0f, nullptr);
		FieldGroundHeights[1] = CheckGround(mm::Vec3(MaxX, Height, MinZ), 0.0f, nullptr);
		FieldGroundHeights[2] = CheckGround(mm::Vec3(MinX, Height, MaxZ), 0.0f, nullptr);
		FieldGroundHeights[3] = CheckGround(mm::Vec3(MaxX, Height, MaxZ), 0.0f, nullptr);
	}
}

void ptlib::Emitter::UpdateBurst(uint32& InOutParticleCount, float InDeltaFrame, bool bInNewFrame)
{
	TrailHeadParticle = nullptr;

	if (FadeDuration)
	{
		if (FadeType == ptlib::EmitterFadeType_FadeIn and FadeCounter >= FadeDuration)
		{
			FadeDuration = 0;
		}
		else if (FadeType == ptlib::EmitterFadeType_FadeOut and FadeCounter == 0)
		{
			Life = 0;

			for (ptlib::Particle* Particle : Particles)
			{
				if (Particle->Params.Life == ptlib::LIFE_ENDLESS)
				{
					Particle->Params.Life = 0;
				}
			}

			InOutParticleCount = 0;

			return;
		}
	}

	if (Life <= 0)
	{
		return;
	}

	if (Life < ptlib::LIFE_ENDLESS)
	{
		Life -= mm::Math::Max(mm::Math::Trunc(InDeltaFrame), 1);

		if (Life < 0)
		{
			Life = 0;
		}
	}

	float BurstStrength = 1.0f;

	if (bDead and BinArg->DeadLife)
	{
		BurstStrength = mm::Math::FDiv(Life, BinArg->DeadLife);
	}

	BurstDelay -= BurstStrength;

	if (BurstDelay > 0.0f)
	{
		return;
	}

	float BurstParticleCountBase;
	float BurstParticleCountVariance;
	float BurstIntervalBase;
	float BurstIntervalVariance;

	if (AnimationTime == 0.0f or not BinArg->BurstAnimOffset)
	{
		BurstParticleCountBase = BinArg->BurstParticleCount;
		BurstParticleCountVariance = BinArg->BurstParticleCountVariance;
		BurstIntervalBase = BinArg->BurstInterval;
		BurstIntervalVariance = BinArg->BurstIntervalVariance;
	}
	else
	{
		ptlib::AnimKeyFrame BurstKeyFrame = GetAnimKeyFrame(BinArg->BurstAnimOffset, 2, AnimationTime, BurstAnimLoopTime, nullptr, BurstAnimCursorPos, BurstAnimLoopPos);

		BurstParticleCountBase = ptlib::Anim::GetValue<int16>(BurstKeyFrame, 0);
		BurstParticleCountVariance = ptlib::Anim::GetValue<int16>(BurstKeyFrame, 2);
		BurstIntervalBase = ptlib::Anim::GetValue<int16>(BurstKeyFrame, 4);
		BurstIntervalVariance = ptlib::Anim::GetValue<int16>(BurstKeyFrame, 6);
	}

	if (Params.BurstInterval)
	{
		BurstDelay = Params.BurstInterval;
	}
	else
	{
		BurstDelay = BurstIntervalBase + BurstIntervalVariance * ptlib::RandUnitBall(RandSeed);
	}

	float BurstCount = BurstParticleCountBase + BurstParticleCountVariance * ptlib::RandUnit(RandSeed);

	if (BinArg->BurstDistanceMax > 0.0f)
	{
		mm::Vec3 Position = mm::Mat44::GetTranslation(Caster->AxisMatrix);

		if (IsValidParentParticle())
		{
			Position += ParentParticle->Params.Position;
		}

		mm::Vec3 Distance = Position - mm::Mat44::GetTranslation(ptlib::ParticleManager::Get().GetCameraParams().InvViewMatrix);

		if (mm::Math::Abs(Distance.X) > BinArg->BurstDistanceMax
			or mm::Math::Abs(Distance.Y) > BinArg->BurstDistanceMax
			or mm::Math::Abs(Distance.Z) > BinArg->BurstDistanceMax)
		{
			return;
		}
	}

	uint32 ParticleCount = mm::Math::Trunc(BurstStrength * BurstCount);

	if (ParticleCount > 0)
	{
		Burst(ParticleCount, InDeltaFrame, bInNewFrame);
	}

	InOutParticleCount += ParticleCount;
}

void ptlib::Emitter::UpdateModelSpeed()
{
	float Speed = Params.Speed;

	if (ptlib::ParticleManager::Get().IsPause())
	{
		Speed = 0.0f;
	}

	for (ptlib::Particle* Particle : Particles)
	{
		if (Particle->bModel)
		{
			if (Particle->Ext->Model.Obj)
			{
				Particle->Ext->Model.Obj->SetSpeed(Speed);
			}
		}
	}
}

void ptlib::Emitter::Burst(uint32 InParticleCount, float InDeltaFrame, bool bInNewFrame)
{
	if (mm::OneOf(BinArg->Type, ptlib::bin::EmitterType_Trail, ptlib::bin::EmitterType_WeaponTrail))
	{
		ptlib::Particle* PropertyParticle = Particles.GetHead();
		ptlib::Particle* FirstBurstParticle = nullptr;
		ptlib::Particle* LastBurstParticle = nullptr;

		for (uint32 i = 0; i < InParticleCount; ++i)
		{
			ptlib::Particle* Particle = CreateParticle(InDeltaFrame, bInNewFrame);

			if (not Particle)
			{
				break;
			}

			if (i == 0)
			{
				FirstBurstParticle = Particle;
			}

			LastBurstParticle = Particle;

			Particle->Ext->Interp.Alpha = mm::Math::FDiv(i, InParticleCount);
			Particle->Ext->Interp.PrevPointParticle = nullptr;
			Particle->Ext->Interp.NextPointParticle = nullptr;
			Particle->Ext->Interp.AfterNextPointParticle = nullptr;

			if (BinArg->EmitBatchCount > 1)
			{
				Particle->Params.Rotation.Z = mm::Math::NormalizeRotation(Particle->Params.Rotation.Z + MM_PI * mm::Math::FDiv(BatchIndex, BinArg->EmitBatchCount));
			}
		}

		if (not FirstBurstParticle)
		{
			return;
		}

		if (BinArg->Type == ptlib::bin::EmitterType_Trail and Life > 0 and BurstDelay <= 1.0f)
		{
			TrailHeadParticle = FirstBurstParticle;
		}

		if (PropertyParticle)
		{
			if (InParticleCount > 1)
			{
				ptlib::Particle* PrevPointLastParticle = Particles.GetPrev(FirstBurstParticle);

				if (PrevPointLastParticle and PrevPointLastParticle != PropertyParticle)
				{
					ptlib::Particle* StartParticle = PrevPointLastParticle->Ext->Interp.PrevPointParticle;
					ptlib::Particle* EndParticle = FirstBurstParticle;
					ptlib::Particle* InterpParticle = Particles.GetNext(StartParticle);

					mm::Vec3 StartPos = StartParticle->Params.Position;
					mm::Vec3 EndPos = EndParticle->Params.Position;
					mm::Quat StartQuat = mm::Quat::Normalize(StartParticle->Params.Quat);
					mm::Quat EndQuat = mm::Quat::Normalize(EndParticle->Params.Quat);
					mm::Vec3 StartSize = StartParticle->Params.Size;
					mm::Vec3 EndSize = EndParticle->Params.Size;

					while (InterpParticle and InterpParticle != EndParticle)
					{
						float Alpha = InterpParticle->Ext->Interp.Alpha;

						InterpParticle->Params.Position = mm::Vec3::Lerp(StartPos, EndPos, Alpha);
						InterpParticle->Params.Quat = mm::Quat::SlerpShortest(StartQuat, EndQuat, Alpha);

						if (BinArg->Type != ptlib::bin::EmitterType_WeaponTrail)
						{
							InterpParticle->Params.Size = mm::Vec3::Lerp(StartSize, EndSize, Alpha);
						}

						InterpParticle = Particles.GetNext(InterpParticle);
					}
				}
			}
		}
		else
		{
			if (ptlib::Particle* Particle = AllocParticle(true))
			{
				SetupParticleAnim(Particle);

				float Size = 1.0f / (InParticleCount * mm::Math::Max(LastBurstParticle->Params.Life - 1, 1));

				Particle->Params.Life = ptlib::LIFE_ENDLESS - 1;
				Particle->Params.BaseSize = Size;
				Particle->Params.Size = mm::Vec3(Size, 0.0f, 1.0f);
				Particle->Params.Rotation.X = 0.0f;
				Particle->Params.Rotation.Y = 0.0f;
				Particle->Ext->Texture2 = LastBurstParticle->Ext->Texture2;
				Particle->Ext->Texture3 = LastBurstParticle->Ext->Texture3;

				SetupParticleUpdateAnim(Particle);
			}
		}
	}
	else
	{
		for (uint32 i = 0; i < InParticleCount; ++i)
		{
			ptlib::Particle* Particle = CreateParticle(InDeltaFrame, bInNewFrame);

			if (not Particle)
			{
				break;
			}

			for (uint32 j = 1; j < BinArg->EmitBatchCount; ++j)
			{
				ptlib::Particle* BatchParticle = AllocParticle(true);

				if (not BatchParticle)
				{
					break;
				}

				BatchParticle->Params = Particle->Params;
				*BatchParticle->Ext = *Particle->Ext;
				BatchParticle->bModel = Particle->bModel;
				BatchParticle->bLight = Particle->bLight;

				SetupParticleAnim(BatchParticle);

				switch (BinArg->RotationType)
				{
					case ptlib::bin::RotationType_XYZ:
					case ptlib::bin::RotationType_ZYX:
					{
						BatchParticle->Params.Rotation.Y = mm::Math::NormalizeRotation(BatchParticle->Params.Rotation.Y + MM_PI * mm::Math::FDiv(j, BinArg->EmitBatchCount));

						break;
					}
					case ptlib::bin::RotationType_XZY:
					{
						BatchParticle->Params.Rotation.Z = mm::Math::NormalizeRotation(BatchParticle->Params.Rotation.Z + MM_PI * mm::Math::FDiv(j, BinArg->EmitBatchCount));

						break;
					}
					case ptlib::bin::RotationType_FitXZY:
					{
						BatchParticle->RollOffset = MM_PI * mm::Math::FDiv(j, BinArg->EmitBatchCount);

						break;
					}
				}
			}
		}

		UpdateParticlesBurst(InDeltaFrame, bInNewFrame);
	}
}

void ptlib::Emitter::SetupDrawType()
{
	switch (BinArg->Type)
	{
		case ptlib::bin::EmitterType_Particle:
		case ptlib::bin::EmitterType_Blur:
		{
			DrawType = ptlib::EmitterDrawType_Sprite;

			switch (BinArg->ShaderType)
			{
				case 5:
				case 29:
				case 30:
				case 40:
				case 41:
				case 42:
				case 43:
				case 44:
				case 45:
				case 46:
				case 47:
					DrawType = ptlib::EmitterDrawType_None;
					VariationType = 0;
					break;
				case 15:
					VariationType = 1;
					break;
				case 1:
					VariationType = 3;
					break;
				case 22:
					VariationType = 4;
					break;
				case 25:
					VariationType = 5;
					break;
				case 2:
				case 3:
					VariationType = 6;
					break;
				case 21:
					VariationType = 7;
					break;
				case 9:
					VariationType = 8;
					break;
				case 8:
					VariationType = 9;
					break;
				case 4:
					VariationType = 10;
					break;
				case 12:
					VariationType = 11;
					break;
				case 6:
					VariationType = 12;
					break;
				case 24:
					VariationType = 13;
					break;
				case 10:
					VariationType = 14;
					break;
				case 28:
					VariationType = 15;
					break;
				default:
					VariationType = 2;
					break;
			}

			break;
		}
		case ptlib::bin::EmitterType_Trail:
		case ptlib::bin::EmitterType_WeaponTrail:
		{
			if (BinArg->Type == ptlib::bin::EmitterType_WeaponTrail)
			{
				DrawType = ptlib::EmitterDrawType_WeaponTrail;
			}
			else
			{
				DrawType = ptlib::EmitterDrawType_Strip;
			}

			switch (BinArg->ShaderType)
			{
				case 1:
				case 10:
				case 22:
					VariationType = 1;
					break;
				case 2:
				case 3:
				case 25:
					VariationType = 2;
					break;
				case 6:
					VariationType = 3;
					break;
				case 8:
				case 20:
				case 33:
				case 35:
				case 36:
				case 38:
					VariationType = 4;
					break;
				case 9:
				case 21:
					VariationType = 5;
					break;
				default:
					VariationType = 6;
					break;
			}

			break;
		}
		case ptlib::bin::EmitterType_ScreenBlur:
		case ptlib::bin::EmitterType_Model:
		case ptlib::bin::EmitterType_Light:
		{
			DrawType = ptlib::EmitterDrawType_None;
			VariationType = 0;

			break;
		}
		default:
		{
			MM_UNREACHABLE();

			break;
		};
	}
}

void ptlib::Emitter::SetParams(const ptlib::EmitterParams& InParams)
{
	if (not ParentParticle)
	{
		Params.Matrix = InParams.Matrix;

		if (BinArg->ColorIndex > 0 and BinArg->ColorIndex < ptlib::COLOR_INDEX_MAX)
		{
			Params.Colors = InParams.Colors;
		}

		Params.Scale = InParams.Scale;
		Params.WeaponTrailTime = InParams.WeaponTrailTime;
		Params.WeaponTrailScale = InParams.WeaponTrailScale;
		Params.Priority = InParams.Priority;

		if (InParams.OcclusionQueryRadius > 0.0f)
		{
			SetOcclusionQuery(InParams.OcclusionQueryRadius);
		}
	}

	if (BinArg->ColorIndex == NO_INDEX)
	{
		Params.Color = InParams.Color;
	}

	Params.bDisp = InParams.bDisp;
	Params.BurstInterval = InParams.BurstInterval;

	if (InParams.Speed >= 0.0f)
	{
		Params.Speed = InParams.Speed;

		UpdateModelSpeed();
	}

	if (InParams.Category != NO_INDEX)
	{
		Params.Category = InParams.Category;
	}

	Params.SoftMode = InParams.SoftMode;
	Params.WeaponTrailIndex = InParams.WeaponTrailIndex;
	Params.TessLevel = InParams.TessLevel;
	Params.bCoverMap = InParams.bCoverMap;
	Params.FadeInStart = InParams.FadeInStart;
	Params.FadeInEnd = InParams.FadeInEnd;
	Params.FadeOutStart = InParams.FadeOutStart;
	Params.FadeOutEnd = InParams.FadeOutEnd;
	Params.Importance = InParams.Importance;
}

void ptlib::Emitter::SetMatrix(const mm::Mat44& InMatrix)
{
	if (not ParentParticle)
	{
		Params.Matrix = InMatrix;
	}
}

void ptlib::Emitter::SetPosition(const mm::Vec3& InPosition)
{
	if (not ParentParticle)
	{
		mm::Mat44::SetTranslationInline(Params.Matrix, InPosition);
	}
}

void ptlib::Emitter::SetScale(float InScale)
{
	if (not ParentParticle)
	{
		Params.Scale = InScale;
	}
}

void ptlib::Emitter::SetSpeed(float InSpeed)
{
	Params.Speed = InSpeed;

	UpdateModelSpeed();
}

void ptlib::Emitter::SetViewIndex(uint8 InViewIndex)
{
	if (ViewIndex != InViewIndex)
	{
		if (mm::OneOf(BinArg->Type, ptlib::bin::EmitterType_Model, ptlib::bin::EmitterType_Light))
		{
			for (ptlib::Particle* Particle : Particles)
			{
				ClearParticle(Particle);
			}
		}

		ViewIndex = InViewIndex;
	}
}

void ptlib::Emitter::SetOcclusionQuery(float InRadius)
{
	if (OcclusionQuery)
	{
		return;
	}

	OcclusionQueryRadiusAuto = (mm::Vec3::Distance(BinArg->StartPosition, BinArg->GoalPosition) + BinArg->Size + BinArg->SizeVariance) * 1.5f;
	OcclusionQueryRadius = mm::Math::Max(OcclusionQueryRadiusAuto, InRadius);
	OcclusionQuery = ml::DrManager::Get().GetModelManager().CreateEffectQuery(ViewIndex);
	OcclusionQuery->SetName(mm::Str128::Format("%s/%s", BinHeader->Name, GetName()));
}

ptlib::Particle* ptlib::Emitter::AllocParticle(bool bInFront)
{
	ptlib::Particle* Particle = ptlib::EmitterManager::Get().GetFreeParticle();

	if (not Particle)
	{
		return nullptr;
	}

	if (bInFront)
	{
		Particles.AddFront(Particle);
	}
	else
	{
		Particles.Add(Particle);
	}

	Particle->bModel = BinArg->Type == ptlib::bin::EmitterType_Model;
	Particle->bLight = BinArg->Type == ptlib::bin::EmitterType_Light;
	Particle->RollOffset = 0.0f;
	Particle->Params.Velocity = mm::Vec3::Zero;
	Particle->Params.Force = mm::Vec3::Zero;
	Particle->Params.PrevPosition = Particle->Params.Position;
	Particle->Ext->Emitter = this;
	Particle->NewFrameCount = 2;

	static mm::FixedCounter<uint32, 1, UINT32_MAX> IdCounter;

	Particle->Id = IdCounter.Next();

	return Particle;
}

void ptlib::Emitter::FreeParticle(ptlib::Particle* InParticle)
{
	ClearParticle(InParticle);

	ptlib::EmitterManager::Get().AddFreeParticle(InParticle, true);
}

ptlib::Particle* ptlib::Emitter::CreateParticle(float InDeltaFrame, bool bInNewFrame)
{
	ptlib::Particle* Particle = AllocParticle(Order == ptlib::bin::EmitterParticleOrder_Normal);

	if (not Particle)
	{
		return nullptr;
	}

	Particle->Ext->Emitter = this;

	CalcStartToGoal(Particle->Params.Position, Particle->Params.Direction);

	Particle->Params.PrevPosition = Particle->Params.Position;
	Particle->Params.Flags.Clear();

	SetupParticleAnim(Particle);
	SetupParticleLife(Particle);
	SetupParticleSpeed(Particle);
	SetupParticleGravityWindNoise(Particle);
	SetupParticleVortex(Particle);
	SetupParticleSize(Particle);
	SetupParticleRotationPivotTextureField(Particle);
	SetupParticleColor(Particle);
	SetupParticleChildren(Particle, InDeltaFrame, bInNewFrame);

	if (BinArg->Type == ptlib::bin::EmitterType_Model)
	{
		UpdateParticleModel(Particle);
	}
	else if (BinArg->Type == ptlib::bin::EmitterType_Light)
	{
		UpdateParticleLight(Particle);
	}

	SetupParticleUpdateAnim(Particle);

	return Particle;
}

void ptlib::Emitter::ClearParticle(ptlib::Particle* InParticle)
{
	if (InParticle->bModel)
	{
		if (InParticle->Ext->Model.Obj)
		{
			ptlib::ParticleManager::Get().DestroyModel(InParticle->Ext->Model.Obj);

			InParticle->Ext->Model.Obj = nullptr;
		}

		InParticle->bModel = false;
	}

	if (InParticle->bLight)
	{
		if (InParticle->Ext->Light.Obj)
		{
			ptlib::ParticleManager::Get().DestroyLight(InParticle->Ext->Light.Obj, ViewIndex, InParticle->Ext->Light.bSpot);

			InParticle->Ext->Light.Obj = nullptr;
		}

		InParticle->bLight = false;
	}

	InParticle->Ext->Emitter = nullptr;
}

void ptlib::Emitter::SetupParticleAnim(ptlib::Particle* InParticle)
{
	if (BinSpeedData)
	{
		if (BinSpeedData->BurstAnimOffset)
		{
			InParticle->Params.SpeedAnimCursorPos = GetAnimStartPosition(BinSpeedData->BurstAnimOffset);
		}
		else if (BinSpeedData->EmitterAnimOffset)
		{
			InParticle->Params.SpeedAnimCursorPos = GetAnimStartPosition(BinSpeedData->EmitterAnimOffset);
		}
		else if (BinSpeedData->ParticleAnimOffset)
		{
			InParticle->Params.SpeedAnimCursorPos = GetAnimStartPosition(BinSpeedData->ParticleAnimOffset);
		}
		else
		{
			InParticle->Params.SpeedAnimCursorPos = nullptr;
		}
	}
	else
	{
		InParticle->Params.SpeedAnimCursorPos = nullptr;
	}

	if (BinArg->ScaleBurstAnimOffset)
	{
		InParticle->Params.ScaleAnimCursorPos = GetAnimStartPosition(BinArg->ScaleBurstAnimOffset);
	}
	else if (BinArg->ScaleEmitterAnimOffset)
	{
		InParticle->Params.ScaleAnimCursorPos = GetAnimStartPosition(BinArg->ScaleEmitterAnimOffset);
	}
	else if (BinArg->ScaleParticleAnimOffset)
	{
		InParticle->Params.ScaleAnimCursorPos = GetAnimStartPosition(BinArg->ScaleParticleAnimOffset);
	}
	else
	{
		InParticle->Params.ScaleAnimCursorPos = nullptr;
	}

	InParticle->Params.RotationAnimCursorPos = GetAnimStartPosition(BinArg->RotationAnimOffset);
	InParticle->Params.PivotAnimCursorPos = GetAnimStartPosition(BinArg->PivotAnimOffset);
	InParticle->Params.Texture1UvAnimCursorPos = GetAnimStartPosition(BinArg->Texture1UvAnimOffset);
	InParticle->Params.Texture2UvAnimCursorPos = GetAnimStartPosition(BinArg->Texture2UvAnimOffset);
	InParticle->Params.Texture3UvAnimCursorPos = GetAnimStartPosition(BinArg->Texture3UvAnimOffset);
	InParticle->Params.Texture2UserParamAnimCursorPos = GetAnimStartPosition(BinArg->Texture2UserParamAnimOffset);
	InParticle->Params.Texture3UserParamAnimCursorPos = GetAnimStartPosition(BinArg->Texture3UserParamAnimOffset);

	if (BinArg->ColorBurstAnimOffset)
	{
		InParticle->Params.ColorAnimCursorPos = GetAnimStartPosition(BinArg->ColorBurstAnimOffset);
	}
	else if (BinArg->ColorEmitterAnimOffset)
	{
		InParticle->Params.ColorAnimCursorPos = GetAnimStartPosition(BinArg->ColorEmitterAnimOffset);
	}
	else if (BinArg->ColorParticleAnimOffset)
	{
		InParticle->Params.ColorAnimCursorPos = GetAnimStartPosition(BinArg->ColorParticleAnimOffset);
	}
	else
	{
		InParticle->Params.ColorAnimCursorPos = nullptr;
	}

	if (BinArg->AlphaBurstAnimOffset)
	{
		InParticle->Params.AlphaAnimCursorPos = GetAnimStartPosition(BinArg->AlphaBurstAnimOffset);
	}
	else if (BinArg->AlphaEmitterAnimOffset)
	{
		InParticle->Params.AlphaAnimCursorPos = GetAnimStartPosition(BinArg->AlphaEmitterAnimOffset);
	}
	else if (BinArg->AlphaParticleAnimOffset)
	{
		InParticle->Params.AlphaAnimCursorPos = GetAnimStartPosition(BinArg->AlphaParticleAnimOffset);
	}
	else
	{
		InParticle->Params.AlphaAnimCursorPos = nullptr;
	}
}

void ptlib::Emitter::SetupParticleLife(ptlib::Particle* InParticle)
{
	if (BinArg->Life)
	{
		InParticle->Params.Life = BinArg->Life + BinArg->LifeVariance * ptlib::RandUnitBall(RandSeed);
		InParticle->Params.AnimationSpeed = mm::Math::FDiv(BinArg->AnimationLife, InParticle->Params.Life);
	}
	else
	{
		InParticle->Params.Life = ptlib::LIFE_ENDLESS;
		InParticle->Params.AnimationSpeed = 1.0f;
	}

	InParticle->Params.AnimationTime = 1.0f;
	InParticle->Params.Wait = 0;
}

void ptlib::Emitter::SetupParticleSpeed(ptlib::Particle* InParticle)
{
	if (BinSpeedData)
	{
		float Speed = BinSpeedData->Speed + BinSpeedData->SpeedVariance * ptlib::RandUnitBall(RandSeed);

		if (BinSpeedData->BurstAnimOffset)
		{
			ptlib::AnimKeyFrame KeyFrame = GetAnimKeyFrame(BinSpeedData->BurstAnimOffset, 2, AnimationTime, SpeedAnimLoopTime, &SpeedAnimRandStream, InParticle->Params.SpeedAnimCursorPos, SpeedAnimLoopPos);

			ptlib::Anim::SetupKeyFrameRand(KeyFrame, 1, SpeedAnimRandStream, RandSeed);

			InParticle->Params.BurstSpeed = ptlib::Anim::GetRandFloat(KeyFrame, 0);

			Speed *= InParticle->Params.BurstSpeed;
		}
		else if (BinSpeedData->EmitterAnimOffset)
		{
			ptlib::AnimKeyFrame KeyFrame = GetAnimKeyFrame(BinSpeedData->EmitterAnimOffset, 2, AnimationTime, SpeedAnimLoopTime, &SpeedAnimRandStream, InParticle->Params.SpeedAnimCursorPos, SpeedAnimLoopPos);

			ptlib::Anim::SetupKeyFrameRand(KeyFrame, 1, SpeedAnimRandStream, RandSeed);

			Speed *= ptlib::Anim::GetRandFloat(KeyFrame, 0);
		}

		InParticle->Params.StartSpeed = Speed;
		InParticle->Params.Speed = Speed * GetEmitterScale();
	}
	else
	{
		InParticle->Params.StartSpeed = 0.0f;
		InParticle->Params.Speed = 0.0f;
	}
}

void ptlib::Emitter::SetupParticleSize(ptlib::Particle* InParticle)
{
	InParticle->Params.BaseSize = BinArg->Size;

	if (BinArg->SizeVariance != 0.0f)
	{
		InParticle->Params.BaseSize += BinArg->SizeVariance * ptlib::RandUnitBall(RandSeed);
	}

	mm::Vec3 ScaleVariance = BinArg->ScaleVariance;

	ScaleVariance.X = 1.0f + ((ScaleVariance.X - 1.0f) * ptlib::RandUnit(RandSeed));
	ScaleVariance.Y = 1.0f + ((ScaleVariance.Y - 1.0f) * ptlib::RandUnit(RandSeed));
	ScaleVariance.Z = 1.0f + ((ScaleVariance.Z - 1.0f) * ptlib::RandUnit(RandSeed));

	switch (BinArg->ScaleType)
	{
		case ptlib::bin::ScaleType_XYZ:
			break;
		case ptlib::bin::ScaleType_XXZ:
			ScaleVariance.Y = ScaleVariance.X;
			break;
		case ptlib::bin::ScaleType_XYY:
			ScaleVariance.Z = ScaleVariance.Y;
			break;
		case ptlib::bin::ScaleType_XYX:
			ScaleVariance.Z = ScaleVariance.X;
			break;
		default:
			ScaleVariance.X = 1.0f;
			ScaleVariance.Y = 1.0f;
			ScaleVariance.Z = 1.0f;
			break;
	}

	InParticle->Params.ScaleVariance = ScaleVariance;
	InParticle->Params.StartScale = BinArg->Scale;

	mm::Vec3 Size = BinArg->Scale;

	if (BinArg->ScaleBurstAnimOffset)
	{
		ptlib::AnimKeyFrame KeyFrame = GetAnimKeyFrame(BinArg->ScaleBurstAnimOffset, 6, AnimationTime, ScaleAnimLoopTime, &ScaleAnimRandStream, InParticle->Params.ScaleAnimCursorPos, ScaleAnimLoopPos);

		ptlib::Anim::SetupKeyFrameRand(KeyFrame, 3, ScaleAnimRandStream, RandSeed);

		InParticle->Params.BurstScale = ptlib::Anim::GetRandVec3(KeyFrame, 0);

		Size *= InParticle->Params.BurstScale;
	}
	else if (BinArg->ScaleEmitterAnimOffset)
	{
		ptlib::AnimKeyFrame KeyFrame = GetAnimKeyFrame(BinArg->ScaleEmitterAnimOffset, 6, AnimationTime, ScaleAnimLoopTime, &ScaleAnimRandStream, InParticle->Params.ScaleAnimCursorPos, ScaleAnimLoopPos);

		ptlib::Anim::SetupKeyFrameRand(KeyFrame, 3, ScaleAnimRandStream, RandSeed);

		Size *= ptlib::Anim::GetRandVec3(KeyFrame, 0);
	}

	Size *= InParticle->Params.BaseSize;

	InParticle->Params.Size = Size * GetEmitterScale() * InParticle->Params.ScaleVariance;
}

void ptlib::Emitter::SetupParticleColor(ptlib::Particle* InParticle)
{
	InParticle->Ext->Brightness = BinArg->Brightness;

	if (BinArg->BrightnessVariance != 0.0f)
	{
		InParticle->Ext->Brightness += BinArg->BrightnessVariance * ptlib::RandUnitBall(RandSeed);
	}

	mm::Col3 Color1 = mm::Col3(1.0f);
	mm::Col3 Color2 = mm::Col3(1.0f);

	Color1 = ptlib::Anim::ColorFromHSVRange(BinArg->Color1HSVMin, BinArg->Color1HSVMax, RandSeed);

	float Alpha = BinArg->Alpha + BinArg->AlphaVariance * ptlib::RandUnitBall(RandSeed);

	if (BinArg->ColorType == ptlib::bin::ColorType_Dual)
	{
		Color2 = ptlib::Anim::ColorFromHSVRange(BinArg->Color2HSVMin, BinArg->Color2HSVMax, RandSeed);
	}

	if (BinArg->ColorBurstAnimOffset)
	{
		ptlib::AnimKeyFrame KeyFrame = GetAnimKeyFrame(BinArg->ColorBurstAnimOffset, BinArg->ColorType == ptlib::bin::ColorType_Dual ? 12 : 6, AnimationTime, ColorAnimLoopTime, &ColorAnimRandStream, InParticle->Params.ColorAnimCursorPos, ColorAnimLoopPos);

		ptlib::Anim::SetupKeyFrameRand(KeyFrame, BinArg->ColorType == ptlib::bin::ColorType_Dual ? 6 : 3, ColorAnimRandStream, RandSeed);

		InParticle->Ext->BurstColor1 = ptlib::Anim::GetRandCol3(KeyFrame, 0);

		Color1 *= InParticle->Ext->BurstColor1;

		if (BinArg->ColorType == ptlib::bin::ColorType_Dual)
		{
			InParticle->Ext->BurstColor2 = ptlib::Anim::GetRandCol3(KeyFrame, 24);

			Color2 *= InParticle->Ext->BurstColor2;
		}
	}
	else if (BinArg->ColorEmitterAnimOffset)
	{
		ptlib::AnimKeyFrame KeyFrame = GetAnimKeyFrame(BinArg->ColorEmitterAnimOffset, BinArg->ColorType == ptlib::bin::ColorType_Dual ? 12 : 6, AnimationTime, ColorAnimLoopTime, &ColorAnimRandStream, InParticle->Params.ColorAnimCursorPos, ColorAnimLoopPos);

		ptlib::Anim::SetupKeyFrameRand(KeyFrame, BinArg->ColorType == ptlib::bin::ColorType_Dual ? 6 : 3, ColorAnimRandStream, RandSeed);

		Color1 *= ptlib::Anim::GetRandCol3(KeyFrame, 0);

		if (BinArg->ColorType == ptlib::bin::ColorType_Dual)
		{
			Color2 *= ptlib::Anim::GetRandCol3(KeyFrame, 24);
		}
	}

	if (BinArg->AlphaBurstAnimOffset)
	{
		ptlib::AnimKeyFrame KeyFrame = GetAnimKeyFrame(BinArg->AlphaBurstAnimOffset, 2, AnimationTime, AlphaAnimLoopTime, &AlphaAnimRandStream, InParticle->Params.AlphaAnimCursorPos, AlphaAnimLoopPos);

		ptlib::Anim::SetupKeyFrameRand(KeyFrame, 1, AlphaAnimRandStream, RandSeed);

		InParticle->Ext->BurstAlpha = ptlib::Anim::GetRandFloat(KeyFrame, 0);

		Alpha *= InParticle->Ext->BurstAlpha;
	}
	else if (BinArg->AlphaEmitterAnimOffset)
	{
		ptlib::AnimKeyFrame KeyFrame = GetAnimKeyFrame(BinArg->AlphaEmitterAnimOffset, 2, AnimationTime, AlphaAnimLoopTime, &AlphaAnimRandStream, InParticle->Params.AlphaAnimCursorPos, AlphaAnimLoopPos);

		ptlib::Anim::SetupKeyFrameRand(KeyFrame, 1, AlphaAnimRandStream, RandSeed);

		Alpha *= ptlib::Anim::GetRandFloat(KeyFrame, 0);
	}

	InParticle->Ext->Color1 = Color1;
	InParticle->Ext->Alpha = Alpha;

	if (BinArg->ColorIndex != 0)
	{
		Color1 = Color1 * Params.Color.RGB;
		Alpha = Alpha * Params.Color.A;
	}

	InParticle->Ext->Color1RGBA = mm::Col4::RGBA(mm::Col4::Sat(mm::Col4(Color1, Alpha)));

	if (BinArg->ColorType == ptlib::bin::ColorType_Dual)
	{
		InParticle->Ext->Color2 = Color2;
		InParticle->Ext->Color2RGBA = mm::Col4::RGBA(mm::Col4::Sat(mm::Col4(Color2, Alpha)));
	}
}

void ptlib::Emitter::SetupParticleRotationPivotTextureField(ptlib::Particle* InParticle)
{
	if (BinArg->FollowRotationType == ptlib::bin::FollowType_Parent)
	{
		InParticle->Params.Quat = mm::Quat::Identity;
	}
	else
	{
		InParticle->Params.Quat = Caster->Rotation;
	}

	switch (BinArg->RotationType)
	{
		case ptlib::bin::RotationType_Billboard:
			InParticle->Params.RotationType = 0.0f;
			break;
		case ptlib::bin::RotationType_BillboardUp:
			InParticle->Params.RotationType = -1.0f;
			break;
		case ptlib::bin::RotationType_Point:
			InParticle->Params.RotationType = -2.0f;
			break;
		case ptlib::bin::RotationType_XYZ:
			InParticle->Params.RotationType = 3.0f;
			break;
		case ptlib::bin::RotationType_XZY:
		case ptlib::bin::RotationType_FitXZY:
		case ptlib::bin::RotationType_Ground:
			InParticle->Params.RotationType = 2.0f;
			break;
		case ptlib::bin::RotationType_ZYX:
			InParticle->Params.RotationType = 1.0f;
			break;
		case ptlib::bin::RotationType_YXZ:
			InParticle->Params.RotationType = 4.0f;
			break;
		case ptlib::bin::RotationType_FitDir:
		case ptlib::bin::RotationType_Dir:
			InParticle->Params.RotationType = -3.0f;
			break;
		default:
			MM_UNREACHABLE();
	}

	InParticle->Params.Rotation.X = BinArg->Rotation.x + BinArg->RotationVariance.x * ptlib::RandUnitBall(RandSeed);
	InParticle->Params.Rotation.Y = BinArg->Rotation.y + BinArg->RotationVariance.y * ptlib::RandUnitBall(RandSeed);
	InParticle->Params.Rotation.Z = BinArg->Rotation.z + BinArg->RotationVariance.z * ptlib::RandUnitBall(RandSeed);

	switch (BinArg->RotationType)
	{
		case ptlib::bin::RotationType_FitXZY:
		case ptlib::bin::RotationType_FitDir:
		case ptlib::bin::RotationType_Dir:
		{
			if (BinArg->Type == ptlib::bin::EmitterType_Trail)
			{
				if (ptlib::Particle* PropertyParticle = GetTrailPropertyParticle())
				{
					InParticle->Params.Rotation.X = PropertyParticle->Params.Rotation.X;
					InParticle->Params.Rotation.Y = PropertyParticle->Params.Rotation.Y;
				}

				InParticle->Params.Quat = mm::Quat::Identity;
			}
			else if (BinArg->Type == ptlib::bin::EmitterType_Model)
			{
			}
			else if (BinArg->Type == ptlib::bin::EmitterType_WeaponTrail)
			{
				InParticle->Params.Quat = mm::Quat::Identity;
			}
			else
			{
				if (BinArg->FollowRotationType == ptlib::bin::FollowType_Parent and IsValidParentParticle())
				{
					InParticle->Params.Rotation = ParentParticle->Params.Rotation;
				}
				else
				{
					mm::Vec3 Vector = InParticle->Params.Direction;

					if (InParticle->Params.Speed < 0.0f)
					{
						Vector = -Vector;
					}

					InParticle->Params.Rotation.X = -mm::Math::ATan2(Vector.Y, mm::Vec3::LengthXZ(Vector));
					InParticle->Params.Rotation.Y = mm::Math::ATan2(Vector.X, Vector.Z);
				}

				InParticle->Params.Quat = mm::Quat::Identity;
			}

			break;
		};
		case ptlib::bin::RotationType_Ground:
		{
			if (not mm::OneOf(BinArg->Type, ptlib::bin::EmitterType_Model, ptlib::bin::EmitterType_Light))
			{
				InParticle->Params.Rotation.X += GroundAngle.X;
				InParticle->Params.Rotation.Y += GroundAngle.Y;
			}

			break;
		}
	}

	InParticle->Params.Flags.Clear();

	uint32 RotationRandom = ptlib::Rand(RandSeed);

	InParticle->Params.Flags.Set(ptlib::ParticleFlag_InvertRotationX, RotationRandom & 0x1);
	InParticle->Params.Flags.Set(ptlib::ParticleFlag_InvertRotationY, RotationRandom & 0x2);
	InParticle->Params.Flags.Set(ptlib::ParticleFlag_InvertRotationZ, RotationRandom & 0x4);

	if (BinArg->FlipXType == ptlib::bin::FlipType_Always)
	{
		InParticle->Params.Flags.Set(ptlib::ParticleFlag_FlipX);
	}
	else if (BinArg->FlipXType == ptlib::bin::FlipType_Random)
	{
		if (mm::Math::Odd(ptlib::Rand(RandSeed)))
		{
			InParticle->Params.Flags.Set(ptlib::ParticleFlag_FlipX);
		}
	}

	if (BinArg->FlipYType == ptlib::bin::FlipType_Always)
	{
		InParticle->Params.Flags.Set(ptlib::ParticleFlag_FlipY);
	}
	else if (BinArg->FlipYType == ptlib::bin::FlipType_Random)
	{
		if (mm::Math::Odd(ptlib::Rand(RandSeed)))
		{
			InParticle->Params.Flags.Set(ptlib::ParticleFlag_FlipY);
		}
	}

	if (BinArg->FlipZType == ptlib::bin::FlipType_Always)
	{
		InParticle->Params.Flags.Set(ptlib::ParticleFlag_FlipZ);
	}
	else if (BinArg->FlipZType == ptlib::bin::FlipType_Random)
	{
		if (mm::Math::Odd(ptlib::Rand(RandSeed)))
		{
			InParticle->Params.Flags.Set(ptlib::ParticleFlag_FlipZ);
		}
	}

	InParticle->Params.Pivot.X = BinArg->Pivot.x + BinArg->PivotVariance.x * ptlib::RandUnitBall(RandSeed);
	InParticle->Params.Pivot.Y = BinArg->Pivot.y + BinArg->PivotVariance.y * ptlib::RandUnitBall(RandSeed);
	InParticle->Params.Pivot.Z = BinArg->Pivot.z + BinArg->PivotVariance.z * ptlib::RandUnitBall(RandSeed);

	if (BinArg->Type == ptlib::bin::EmitterType_Model)
	{
		InParticle->Ext->Model.Obj = ptlib::ParticleManager::Get().CreateModel(Resources[0], ViewIndex, Priority + Params.Priority);
		InParticle->Ext->Model.Obj->SetName(mm::Str128::Format("%s/%s", BinHeader->Name, GetName()));
	}
	else if (BinArg->Type == ptlib::bin::EmitterType_Light)
	{
		if (BinArg->Params[EM_PARAM_L_TYPE] >= 1.5f)
		{
			InParticle->Ext->Light.bSpot = true;
		}
		else
		{
			InParticle->Ext->Light.bSpot = false;
		}

		InParticle->Ext->Light.Obj = ptlib::ParticleManager::Get().CreateLight(ViewIndex, InParticle->Ext->Light.bSpot);
	}
	else
	{
		if (mm::OneOf(BinArg->ShaderType, 4, 28))
		{
			InParticle->Ext->Texture1.UvOffset.X = BinArg->Texture1UvOffset.x + BinArg->Texture1UvOffsetVariance.x * ptlib::RandUnitBall(RandSeed);
			InParticle->Ext->Texture1.UvOffset.Y = BinArg->Texture1UvOffset.y + BinArg->Texture1UvOffsetVariance.y * ptlib::RandUnitBall(RandSeed);
			InParticle->Ext->Texture1.UvOffset.Z = BinArg->Texture1UvOffset.z + BinArg->Texture1UvOffsetVariance.z * ptlib::RandUnitBall(RandSeed);
			InParticle->Ext->Texture1.UvScale.X = BinArg->Texture1UvScale.x + BinArg->Texture1UvScaleVariance.x * ptlib::RandUnitBall(RandSeed);
			InParticle->Ext->Texture1.UvScale.Y = BinArg->Texture1UvScale.y + BinArg->Texture1UvScaleVariance.y * ptlib::RandUnitBall(RandSeed);
			InParticle->Ext->Texture1.UvScale.Z = BinArg->Texture1UvScale.z + BinArg->Texture1UvScaleVariance.z * ptlib::RandUnitBall(RandSeed);
			InParticle->Ext->Texture1.UvRotation = BinArg->Texture1UvRotation + BinArg->Texture1UvRotationVariance * ptlib::RandUnitBall(RandSeed);
		}

		InParticle->Ext->FlowMapValue = 0.0f;

		InParticle->Ext->Texture2.UvOffset.X = BinArg->Texture2UvOffset.x + BinArg->Texture2UvOffsetVariance.x * ptlib::RandUnitBall(RandSeed);
		InParticle->Ext->Texture2.UvOffset.Y = BinArg->Texture2UvOffset.y + BinArg->Texture2UvOffsetVariance.y * ptlib::RandUnitBall(RandSeed);
		InParticle->Ext->Texture2.UvScale.X = BinArg->Texture2UvScale.x + BinArg->Texture2UvScaleVariance.x * ptlib::RandUnitBall(RandSeed);
		InParticle->Ext->Texture2.UvScale.Y = BinArg->Texture2UvScale.y + BinArg->Texture2UvScaleVariance.y * ptlib::RandUnitBall(RandSeed);
		InParticle->Ext->Texture2.UvRotation = BinArg->Texture2UvRotation + BinArg->Texture2UvRotationVariance * ptlib::RandUnitBall(RandSeed);
		InParticle->Ext->Texture2.UserParams = BinArg->Texture2UserParams;

		InParticle->Ext->Texture3.UvOffset.X = BinArg->Texture3UvOffset.x + BinArg->Texture3UvOffsetVariance.x * ptlib::RandUnitBall(RandSeed);
		InParticle->Ext->Texture3.UvOffset.Y = BinArg->Texture3UvOffset.y + BinArg->Texture3UvOffsetVariance.y * ptlib::RandUnitBall(RandSeed);
		InParticle->Ext->Texture3.UvScale.X = BinArg->Texture3UvScale.x + BinArg->Texture3UvScaleVariance.x * ptlib::RandUnitBall(RandSeed);
		InParticle->Ext->Texture3.UvScale.Y = BinArg->Texture3UvScale.y + BinArg->Texture3UvScaleVariance.y * ptlib::RandUnitBall(RandSeed);
		InParticle->Ext->Texture3.UvRotation = BinArg->Texture3UvRotation + BinArg->Texture3UvRotationVariance * ptlib::RandUnitBall(RandSeed);
		InParticle->Ext->Texture3.UserParams = BinArg->Texture3UserParams;
	}

	if (FieldType != ptlib::EmitterFieldType_None)
	{
		mm::Vec3 FieldCenter = mm::Mat44::GetTranslation(Caster->AxisMatrix);
		mm::Vec3 FieldSize = FieldRange * 0.5f;

		FieldCenter.Y -= FieldRange.Y * 0.5f;
		FieldSize.Y += Caster->AxisMatrix.O.Y;

		UpdateParticleField(InParticle, FieldCenter, FieldSize);
	}
	else if (ColorIndex != 0)
	{
		if (Params.Colors)
		{
			Params.Color.RGB = Params.Colors[ColorIndex - 1];

			ColorIndex = 0;
		}
		else
		{
			CheckGroundColor(InParticle->Params.Position + mm::Vec3::UnitY);

			ColorIndex = 0;
		}
	}
}

void ptlib::Emitter::SetupParticleGravityWindNoise(ptlib::Particle* InParticle)
{
	if (BinGravityData)
	{
		InParticle->Ext->GravityStrength = BinGravityData->Strength + BinGravityData->StrengthVariance * ptlib::RandUnitBall(RandSeed);
		InParticle->Ext->Gravity = mm::Vec3::Zero;
	}

	if (BinWindData)
	{
		mm::Vec3 Direction = BinWindData->Direction;
		bool bCasterAxis = true;

		switch (BinWindData->AxisType)
		{
			case ptlib::bin::AxisType_World:
			case ptlib::bin::AxisType_Billboard:
			case ptlib::bin::AxisType_Camera:
			case ptlib::bin::AxisType_GroundBillboard:
			case ptlib::bin::AxisType_Ground:
				bCasterAxis = false;
				break;
		}

		if (bCasterAxis)
		{
			Direction = mm::Mat44::TransformDir(Caster->AxisMatrix, Direction);
		}

		InParticle->Ext->Wind = Direction * BinWindData->Strength;
	}

	if (BinNoiseData)
	{
		InParticle->Ext->Noise = mm::Vec3::Zero;
	}
}

void ptlib::Emitter::SetupParticleVortex(ptlib::Particle* InParticle)
{
	if (BinVortexData)
	{
		InParticle->Ext->Vortex = mm::Vec3::Zero;
	}
}

void ptlib::Emitter::SetupParticleChildren(ptlib::Particle* InParticle, float InDeltaFrame, bool bInNewFrame)
{
	ptlib::bin::EmitterGroup* BinChildGroup = BinHeader->EmitterGroups;

	while (BinChildGroup->ArgOffset)
	{
		if (BinChildGroup->ParentGroupOffset != -1)
		{
			ptlib::bin::EmitterGroup* BinParentGroup = mm::Mem::Offset<ptlib::bin::EmitterGroup>(BinChildGroup, BinChildGroup->ParentGroupOffset);
			ptlib::bin::EmitterArg* BinParentArg = mm::Mem::Offset<ptlib::bin::EmitterArg>(BinParentGroup, BinParentGroup->ArgOffset);
			ptlib::bin::EmitterArg* BinChildArg = mm::Mem::Offset<ptlib::bin::EmitterArg>(BinChildGroup, BinChildGroup->ArgOffset);

			if (BinParentArg == BinArg)
			{
				ptlib::EmitterManager::Get().CreateEmitter(BinHeader, BinChildGroup, Key, InParticle, 0, nullptr, InDeltaFrame, bInNewFrame);

				if (mm::OneOf(BinChildArg->Type, ptlib::bin::EmitterType_Trail, ptlib::bin::EmitterType_WeaponTrail))
				{
					for (uint32 i = 1; i < BinChildArg->EmitBatchCount; ++i)
					{
						ptlib::EmitterManager::Get().CreateEmitter(BinHeader, BinChildGroup, Key, InParticle, i, nullptr, InDeltaFrame, bInNewFrame);
					}
				}
			}
		}

		BinChildGroup++;
	}
}

void ptlib::Emitter::SetupParticleUpdateAnim(ptlib::Particle* InParticle)
{
	if (BinArg->Type == ptlib::bin::EmitterType_Model)
	{
		UpdateParticleModel(InParticle);
	}
	else if (BinArg->Type == ptlib::bin::EmitterType_Light)
	{
		UpdateParticleLight(InParticle);
	}

	InParticle->Ext->SpeedAnimRandStream = ptlib::AnimRandomStream();
	InParticle->Ext->ScaleAnimRandStream = ptlib::AnimRandomStream();
	InParticle->Ext->RotationAnimRandStream = ptlib::AnimRandomStream();
	InParticle->Ext->PivotAnimRandStream = ptlib::AnimRandomStream();
	InParticle->Ext->Texture1UvAnimRandStream = ptlib::AnimRandomStream();
	InParticle->Ext->Texture2UvAnimRandStream = ptlib::AnimRandomStream();
	InParticle->Ext->Texture3UvAnimRandStream = ptlib::AnimRandomStream();
	InParticle->Ext->Texture2UserParamAnimRandStream = ptlib::AnimRandomStream();
	InParticle->Ext->Texture3UserParamAnimRandStream = ptlib::AnimRandomStream();
	InParticle->Ext->ColorAnimRandStream = ptlib::AnimRandomStream();
	InParticle->Ext->AlphaAnimRandStream = ptlib::AnimRandomStream();
	InParticle->Ext->SpeedAnimLoopTime = 0;
	InParticle->Ext->ScaleAnimLoopTime = 0;
	InParticle->Ext->RotationAnimLoopTime = 0;
	InParticle->Ext->PivotAnimLoopTime = 0;
	InParticle->Ext->Texture1UvAnimLoopTime = 0;
	InParticle->Ext->Texture2UvAnimLoopTime = 0;
	InParticle->Ext->Texture3UvAnimLoopTime = 0;
	InParticle->Ext->Texture2UserParamAnimLoopTime = 0;
	InParticle->Ext->Texture3UserParamAnimLoopTime = 0;
	InParticle->Ext->ColorAnimLoopTime = 0;
	InParticle->Ext->AlphaAnimLoopTime = 0;
}

bool ptlib::Emitter::UpdateParticleDelay(ptlib::Particle* InParticle, float InDeltaFrame, bool bInNewFrame)
{
	if (bInNewFrame)
	{
		if (InParticle->Params.Wait)
		{
			InParticle->Params.Wait -= mm::Math::Max(mm::Math::Trunc(InDeltaFrame), 1);

			return false;
		}
	}

	return true;
}

bool ptlib::Emitter::UpdateParticleLife(ptlib::Particle* InParticle, float InDeltaFrame, bool bInNewFrame)
{
	if (bInNewFrame)
	{
		if (InParticle->Params.Life != ptlib::LIFE_ENDLESS)
		{
			InParticle->Params.Life = mm::Math::Max(InParticle->Params.Life - mm::Math::Max(mm::Math::Trunc(InDeltaFrame), 1), 0);

			if (InParticle->Params.Life <= 0)
			{
				return false;
			}
		}
	}

	InParticle->Params.AnimationTime += InDeltaFrame;

	return true;
}

void ptlib::Emitter::UpdateParticleMove(ptlib::Particle* InParticle, float InDeltaFrame, bool bInFit)
{
	float UnscaledDeltaFrame = InDeltaFrame * mm::Math::RcpSafe(GetEmitterSpeed());

	mm::Vec3 Velocity = InParticle->Params.Direction * InParticle->Params.Speed;

	UpdateParticleGravity(InParticle, InDeltaFrame, Velocity);
	UpdateParticleWind(InParticle, Velocity);
	UpdateParticleNoise(InParticle, UnscaledDeltaFrame, Velocity);
	UpdateParticleVortex(InParticle, Velocity);
	UpdateParticleNewton(InParticle, UnscaledDeltaFrame, Velocity);

	InParticle->Params.Position += Velocity * InDeltaFrame;
	InParticle->Params.Velocity = Velocity;

	if (bInFit)
	{
		UpdateParticleFit(InParticle, Velocity);
	}
}

void ptlib::Emitter::UpdateParticleFit(ptlib::Particle* InParticle, const mm::Vec3& InVector)
{
	if (BinArg->Type == ptlib::bin::EmitterType_Model)
	{
		return;
	}

	if (mm::OneOf(BinArg->RotationType, ptlib::bin::RotationType_FitXZY, ptlib::bin::RotationType_FitDir))
	{
		bool bUseParent = false;

		if (BinArg->FollowRotationType == ptlib::bin::FollowType_Parent and IsValidParentParticle())
		{
			switch (ParentParticle->Ext->Emitter->BinArg->RotationType)
			{
				case ptlib::bin::RotationType_FitXZY:
				case ptlib::bin::RotationType_FitDir:
				case ptlib::bin::RotationType_Dir:
				case ptlib::bin::RotationType_Ground:
					bUseParent = true;
					break;
			}
		}

		if (bUseParent)
		{
			InParticle->Params.Rotation = ParentParticle->Params.Rotation;
		}
		else
		{
			InParticle->Params.Rotation.X = -mm::Math::ATan2(InVector.Y, mm::Vec3::LengthXZ(InVector));
			InParticle->Params.Rotation.Y = mm::Math::ATan2(InVector.X, InVector.Z);
		}
	}
}

void ptlib::Emitter::UpdateParticleTrailHead(ptlib::Particle* InPropertyParticle)
{
	mm::Mat44 AxisMatrix;
	mm::Vec3 PrevStartCenter = StartCenter;

	CalcStartCenter(AxisMatrix);

	mm::Vec3 Offset = StartCenter - PrevStartCenter;

	if (mm::OneOf(BinArg->StartAxisType, ptlib::bin::AxisType_GroundBillboard, ptlib::bin::AxisType_Ground))
	{
		Offset.Y = 0.0f;
	}

	TrailHeadParticle->Params.Position += Offset;

	if (mm::OneOf(BinArg->RotationType, ptlib::bin::RotationType_FitXZY, ptlib::bin::RotationType_FitDir))
	{
		UpdateParticleTrailFit(TrailHeadParticle, InPropertyParticle);
	}
	else if (BinArg->FollowRotationType != ptlib::bin::FollowType_Parent and BinArg->RotationType != ptlib::bin::RotationType_Dir)
	{
		TrailHeadParticle->Params.Quat = Caster->Rotation;
	}
}

void ptlib::Emitter::UpdateParticleTrailFit(ptlib::Particle* InParticle, ptlib::Particle* InPropertyParticle)
{
	if (BinArg->Type == ptlib::bin::EmitterType_Model)
	{
		return;
	}

	if (mm::OneOf(BinArg->RotationType, ptlib::bin::RotationType_FitXZY, ptlib::bin::RotationType_FitDir))
	{
		ptlib::Particle* PrevParticle = Particles.GetPrev(InParticle, true);
		ptlib::Particle* NextParticle = Particles.GetNext(InParticle, true);
		mm::Vec3 Vector;

		if (not mm::OneOf(PrevParticle, InParticle, InPropertyParticle))
		{
			Vector = InParticle->Params.Position - PrevParticle->Params.Position;
		}
		else if (NextParticle != InParticle)
		{
			Vector = NextParticle->Params.Position - InParticle->Params.Position;
		}
		else
		{
			Vector = mm::Vec3::Zero;
		}

		if (Vector != mm::Vec3::Zero)
		{
			InParticle->Params.Rotation.X = -mm::Math::ATan2(Vector.Y, mm::Vec3::LengthXZ(Vector));
			InParticle->Params.Rotation.Y = mm::Math::ATan2(Vector.X, Vector.Z);
			InPropertyParticle->Params.Rotation = InParticle->Params.Rotation;
		}
	}
}

void ptlib::Emitter::UpdateParticleTrailInterp(ptlib::Particle* InParticle)
{
	ptlib::Particle* GroupParticle = InParticle->Ext->Interp.PrevPointParticle;

	mm::Vec3 BeforeStartPos;
	mm::Vec3 StartPos;
	mm::Vec3 EndPos;
	mm::Vec3 AfterEndPos;
	mm::Quat StartQuat;
	mm::Quat EndQuat;
	mm::Vec3 StartSize;
	mm::Vec3 EndSize;
	bool bBeforeStart = false;
	bool bAfterEnd = false;

	if (GroupParticle)
	{
		StartPos = GroupParticle->Params.Position;
		StartQuat = GroupParticle->Params.Quat;
		StartSize = GroupParticle->Params.Size;

		InParticle->Params.Pivot = GroupParticle->Params.Pivot;
		InParticle->Params.BaseSize = GroupParticle->Params.BaseSize;
		InParticle->Ext->Color1RGBA = GroupParticle->Ext->Color1RGBA;
		InParticle->Ext->Color2RGBA = GroupParticle->Ext->Color2RGBA;

		if (ptlib::Particle* PrevGroupParticle = GroupParticle->Ext->Interp.PrevPointParticle)
		{
			BeforeStartPos = PrevGroupParticle->Params.Position;
			bBeforeStart = true;
		}

		if (ptlib::Particle* NextGroupParticle = GroupParticle->Ext->Interp.NextPointParticle)
		{
			EndPos = NextGroupParticle->Params.Position;
			EndQuat = NextGroupParticle->Params.Quat;
			EndSize = NextGroupParticle->Params.Size;

			if (ptlib::Particle* AfterNextGroupParticle = GroupParticle->Ext->Interp.AfterNextPointParticle)
			{
				AfterEndPos = AfterNextGroupParticle->Params.Position;
				bAfterEnd = true;
			}
		}
		else
		{
			EndPos = StartPos;
			EndQuat = StartQuat;
			EndSize = StartSize;
		}
	}
	else
	{
		StartPos = mm::Vec3::Zero;
		EndPos = mm::Vec3::Zero;
		StartQuat = mm::Quat::Identity;
		EndQuat = mm::Quat::Identity;
		StartSize = mm::Vec3::Zero;
		EndSize = mm::Vec3::Zero;
	}

	float Alpha = InParticle->Ext->Interp.Alpha;

	if (not bBeforeStart and not bAfterEnd)
	{
		InParticle->Params.Position = mm::Vec3::Lerp(StartPos, EndPos, Alpha);
	}
	else
	{
		if (not bBeforeStart)
		{
			BeforeStartPos = StartPos + (StartPos - EndPos);
		}
		else if (not bAfterEnd)
		{
			AfterEndPos = EndPos + (EndPos - StartPos);
		}

		InParticle->Params.Position.X = mm::Math::HermitePoints(StartPos.X, EndPos.X, BeforeStartPos.X, AfterEndPos.X, Alpha);
		InParticle->Params.Position.Y = mm::Math::HermitePoints(StartPos.Y, EndPos.Y, BeforeStartPos.Y, AfterEndPos.Y, Alpha);
		InParticle->Params.Position.Z = mm::Math::HermitePoints(StartPos.Z, EndPos.Z, BeforeStartPos.Z, AfterEndPos.Z, Alpha);
	}

	InParticle->Params.Quat = mm::Quat::SlerpShortest(mm::Quat::Normalize(StartQuat), mm::Quat::Normalize(EndQuat), Alpha);
	InParticle->Params.Size = mm::Vec3::Lerp(StartSize, EndSize, Alpha);
}

void ptlib::Emitter::UpdateParticleAnimation(ptlib::Particle* InParticle, float InDeltaFrame, bool bInSkipSize)
{
	float AnimationTime = InParticle->Params.AnimationTime * InParticle->Params.AnimationSpeed;

	if (InParticle->Params.Life == ptlib::LIFE_ENDLESS)
	{
		if (FadeDuration and FadeType != ptlib::EmitterFadeType_FadeIn)
		{
			AnimationTime = (FadeDuration + UINT16_MAX + 1) - FadeCounter;
		}

		if (InParticle->Params.AnimationTime > ptlib::ANIM_TIME_MAX)
		{
			InParticle->Params.AnimationTime -= ptlib::ANIM_TIME_MAX_HALF;
		}
	}

	UpdateParticleSpeed(InParticle, AnimationTime);

	if (not bInSkipSize)
	{
		UpdateParticleSize(InParticle, AnimationTime);
	}

	UpdateParticleRotation(InParticle, AnimationTime, InDeltaFrame);
	UpdateParticlePivot(InParticle, AnimationTime);
	UpdateParticleUv1(InParticle, AnimationTime, InDeltaFrame);
	UpdateParticleColor(InParticle, AnimationTime);
}

void ptlib::Emitter::UpdateParticleSpeed(ptlib::Particle* InParticle, float InAnimationTime)
{
	if (not BinSpeedData)
	{
		return;
	}

	float Speed = 1.0f;

	if (BinSpeedData->ParticleAnimOffset)
	{
		ptlib::AnimKeyFrame KeyFrame = GetAnimKeyFrame(BinSpeedData->ParticleAnimOffset, 2, InAnimationTime, InParticle->Ext->SpeedAnimLoopTime, &InParticle->Ext->SpeedAnimRandStream, InParticle->Params.SpeedAnimCursorPos, SpeedAnimLoopPos);

		ptlib::Anim::SetupKeyFrameRand(KeyFrame, 1, InParticle->Ext->SpeedAnimRandStream, RandSeed);

		Speed = ptlib::Anim::GetRandFloat(KeyFrame, 0);
	}

	if (BinSpeedData->BurstAnimOffset)
	{
		Speed *= InParticle->Params.BurstSpeed;
	}
	else if (BinSpeedData->EmitterAnimOffset)
	{
		ptlib::AnimKeyFrame KeyFrame = GetAnimKeyFrame(BinSpeedData->EmitterAnimOffset, 2, AnimationTime, SpeedAnimLoopTime, &SpeedAnimRandStream, InParticle->Params.SpeedAnimCursorPos, SpeedAnimLoopPos);

		ptlib::Anim::SetupKeyFrameRand(KeyFrame, 1, SpeedAnimRandStream, RandSeed);

		Speed *= ptlib::Anim::GetRandFloat(KeyFrame, 0);
	}
	else if (not BinSpeedData->ParticleAnimOffset)
	{
		Speed = InParticle->Params.StartSpeed;
	}

	InParticle->Params.Speed = Speed * GetEmitterScale();
}

void ptlib::Emitter::UpdateParticleSize(ptlib::Particle* InParticle, float InAnimationTime)
{
	mm::Vec3 Size = mm::Vec3(InParticle->Params.BaseSize * GetEmitterScale());

	if (BinArg->ScaleParticleAnimOffset)
	{
		ptlib::AnimKeyFrame KeyFrame = GetAnimKeyFrame(BinArg->ScaleParticleAnimOffset, 6, InAnimationTime, InParticle->Ext->ScaleAnimLoopTime, &InParticle->Ext->ScaleAnimRandStream, InParticle->Params.ScaleAnimCursorPos, ScaleAnimLoopPos);

		ptlib::Anim::SetupKeyFrameRand(KeyFrame, 3, InParticle->Ext->ScaleAnimRandStream, RandSeed);

		Size *= ptlib::Anim::GetRandVec3(KeyFrame, 0);
	}
	else
	{
		Size *= InParticle->Params.StartScale;
	}

	if (BinArg->ScaleBurstAnimOffset)
	{
		Size *= InParticle->Params.BurstScale;
	}
	else if (BinArg->ScaleEmitterAnimOffset)
	{
		ptlib::AnimKeyFrame KeyFrame = GetAnimKeyFrame(BinArg->ScaleEmitterAnimOffset, 6, AnimationTime, ScaleAnimLoopTime, &ScaleAnimRandStream, InParticle->Params.ScaleAnimCursorPos, ScaleAnimLoopPos);

		ptlib::Anim::SetupKeyFrameRand(KeyFrame, 3, ScaleAnimRandStream, RandSeed);

		Size *= ptlib::Anim::GetRandVec3(KeyFrame, 0);
	}

	InParticle->Params.Size = Size * InParticle->Params.ScaleVariance;
}

void ptlib::Emitter::UpdateParticleRotation(ptlib::Particle* InParticle, float InAnimationTime, float InDeltaFrame)
{
	if (BinArg->RotationAnimOffset)
	{
		ptlib::AnimKeyFrame KeyFrame = GetAnimKeyFrame(BinArg->RotationAnimOffset, 6, InAnimationTime, InParticle->Ext->RotationAnimLoopTime, &InParticle->Ext->RotationAnimRandStream, InParticle->Params.RotationAnimCursorPos, RotationAnimLoopPos);

		ptlib::Anim::SetupKeyFrameRand(KeyFrame, 3, InParticle->Ext->RotationAnimRandStream, RandSeed);

		mm::Vec3 Rotation = ptlib::Anim::GetRandVec3(KeyFrame, 0);

		if (BinArg->RotationAnimType == ptlib::bin::RotationAnimType_Set)
		{
			InParticle->Params.Rotation = Rotation;
		}
		else if (BinArg->RotationAnimType == ptlib::bin::RotationAnimType_Add)
		{
			InParticle->Params.Rotation = mm::Vec3::NormalizeRotation(InParticle->Params.Rotation + Rotation * InDeltaFrame);
		}
		else if (BinArg->RotationAnimType == ptlib::bin::RotationAnimType_AddWithRandomInvert)
		{
			if (InParticle->Params.Flags.Test(ptlib::ParticleFlag_InvertRotationX))
			{
				Rotation.X = -Rotation.X;
			}

			if (InParticle->Params.Flags.Test(ptlib::ParticleFlag_InvertRotationY))
			{
				Rotation.Y = -Rotation.Y;
			}

			if (InParticle->Params.Flags.Test(ptlib::ParticleFlag_InvertRotationZ))
			{
				Rotation.Z = -Rotation.Z;
			}

			InParticle->Params.Rotation = mm::Vec3::NormalizeRotation(InParticle->Params.Rotation + Rotation * InDeltaFrame);
		}
	}
}

void ptlib::Emitter::UpdateParticlePivot(ptlib::Particle* InParticle, float InAnimationTime)
{
	if (BinArg->PivotAnimOffset)
	{
		ptlib::AnimKeyFrame KeyFrame = GetAnimKeyFrame(BinArg->PivotAnimOffset, 6, InAnimationTime, InParticle->Ext->PivotAnimLoopTime, &InParticle->Ext->PivotAnimRandStream, InParticle->Params.PivotAnimCursorPos, PivotAnimLoopPos);

		ptlib::Anim::SetupKeyFrameRand(KeyFrame, 3, InParticle->Ext->PivotAnimRandStream, RandSeed);

		InParticle->Params.Pivot = ptlib::Anim::GetRandVec3(KeyFrame, 0);
	}
}

void ptlib::Emitter::UpdateParticleUv1(ptlib::Particle* InParticle, float InAnimationTime, float InDeltaFrame)
{
	if (not mm::OneOf(BinArg->ShaderType, 4, 28))
	{
		return;
	}

	if (BinArg->Texture1UvAnimOffset)
	{
		ptlib::AnimKeyFrame KeyFrame = GetAnimKeyFrame(BinArg->Texture1UvAnimOffset, 14, InAnimationTime, InParticle->Ext->Texture1UvAnimLoopTime, &InParticle->Ext->Texture1UvAnimRandStream, InParticle->Params.Texture1UvAnimCursorPos, Texture1UvAnimLoopPos);

		ptlib::Anim::SetupKeyFrameRand(KeyFrame, 7, InParticle->Ext->Texture1UvAnimRandStream, RandSeed);

		mm::Vec3 Offset = ptlib::Anim::GetRandVec3(KeyFrame, 0);
		mm::Vec3 Scale = ptlib::Anim::GetRandVec3(KeyFrame, 24);
		float Rotation = ptlib::Anim::GetRandFloat(KeyFrame, 48);

		if (BinArg->Texture1UvAnimType == ptlib::bin::TextureAnimType_Set)
		{
			InParticle->Ext->Texture1.UvOffset = Offset;
			InParticle->Ext->Texture1.UvScale = Scale;
			InParticle->Ext->Texture1.UvRotation = Rotation;
		}
		else
		{
			InParticle->Ext->Texture1.UvOffset = mm::Vec3::Wrap(InParticle->Ext->Texture1.UvOffset + Offset * InDeltaFrame, mm::Vec3(-100.0f), mm::Vec3(100.0f));
			InParticle->Ext->Texture1.UvScale = InParticle->Ext->Texture1.UvScale + Scale * InDeltaFrame;
			InParticle->Ext->Texture1.UvRotation = mm::Math::NormalizeRotation(InParticle->Ext->Texture1.UvRotation + Rotation * InDeltaFrame);
		}
	}
}

void ptlib::Emitter::UpdateParticleUv23(ptlib::Particle* InParticle, float InDeltaFrame, bool bInEmitterTime)
{
	float ParticleAnimationTime;

	if (bInEmitterTime)
	{
		ParticleAnimationTime = AnimationTime;
	}
	else
	{
		ParticleAnimationTime = InParticle->Params.AnimationTime * InParticle->Params.AnimationSpeed;
	}

	if (BinArg->Texture2UvAnimOffset)
	{
		ptlib::AnimKeyFrame KeyFrame = GetAnimKeyFrame(BinArg->Texture2UvAnimOffset, 10, ParticleAnimationTime, InParticle->Ext->Texture2UvAnimLoopTime, &InParticle->Ext->Texture2UvAnimRandStream, InParticle->Params.Texture2UvAnimCursorPos, Texture2UvAnimLoopPos);

		ptlib::Anim::SetupKeyFrameRand(KeyFrame, 5, InParticle->Ext->Texture2UvAnimRandStream, RandSeed);

		mm::Vec2 Offset = ptlib::Anim::GetRandVec2(KeyFrame, 0);
		mm::Vec2 Scale = ptlib::Anim::GetRandVec2(KeyFrame, 16);
		float Rotation = ptlib::Anim::GetRandFloat(KeyFrame, 32);

		if (BinArg->Texture2UvAnimType == ptlib::bin::TextureAnimType_Set)
		{
			InParticle->Ext->Texture2.UvOffset = Offset;
			InParticle->Ext->Texture2.UvScale = Scale;
			InParticle->Ext->Texture2.UvRotation = Rotation;
		}
		else
		{
			InParticle->Ext->Texture2.UvOffset = mm::Vec2::Wrap(InParticle->Ext->Texture2.UvOffset + Offset * InDeltaFrame, mm::Vec2(-100.0f), mm::Vec2(100.0f));
			InParticle->Ext->Texture2.UvScale = InParticle->Ext->Texture2.UvScale + Scale * InDeltaFrame;
			InParticle->Ext->Texture2.UvRotation = mm::Math::NormalizeRotation(InParticle->Ext->Texture2.UvRotation + Rotation * InDeltaFrame);
		}
	}

	if (BinArg->Texture2UserParamAnimOffset)
	{
		ptlib::AnimKeyFrame KeyFrame = GetAnimKeyFrame(BinArg->Texture2UserParamAnimOffset, 4, ParticleAnimationTime, InParticle->Ext->Texture2UserParamAnimLoopTime, &InParticle->Ext->Texture2UserParamAnimRandStream, InParticle->Params.Texture2UserParamAnimCursorPos, Texture2UserParamAnimLoopPos);

		ptlib::Anim::SetupKeyFrameRand(KeyFrame, 2, InParticle->Ext->Texture2UserParamAnimRandStream, RandSeed);

		InParticle->Ext->Texture2.UserParams = ptlib::Anim::GetRandVec2(KeyFrame, 0);
	}

	if (BinArg->Texture3UvAnimOffset)
	{
		ptlib::AnimKeyFrame KeyFrame = GetAnimKeyFrame(BinArg->Texture3UvAnimOffset, 10, ParticleAnimationTime, InParticle->Ext->Texture3UvAnimLoopTime, &InParticle->Ext->Texture3UvAnimRandStream, InParticle->Params.Texture3UvAnimCursorPos, Texture3UvAnimLoopPos);

		ptlib::Anim::SetupKeyFrameRand(KeyFrame, 5, InParticle->Ext->Texture3UvAnimRandStream, RandSeed);

		mm::Vec2 Offset = ptlib::Anim::GetRandVec2(KeyFrame, 0);
		mm::Vec2 Scale = ptlib::Anim::GetRandVec2(KeyFrame, 16);
		float Rotation = ptlib::Anim::GetRandFloat(KeyFrame, 32);

		if (BinArg->Texture3UvAnimType == ptlib::bin::TextureAnimType_Set)
		{
			InParticle->Ext->Texture3.UvOffset = Offset;
			InParticle->Ext->Texture3.UvScale = Scale;
			InParticle->Ext->Texture3.UvRotation = Rotation;
		}
		else
		{
			InParticle->Ext->Texture3.UvOffset = mm::Vec2::Wrap(InParticle->Ext->Texture3.UvOffset + Offset * InDeltaFrame, mm::Vec2(-100.0f), mm::Vec2(100.0f));
			InParticle->Ext->Texture3.UvScale = InParticle->Ext->Texture3.UvScale + Scale * InDeltaFrame;
			InParticle->Ext->Texture3.UvRotation = mm::Math::NormalizeRotation(InParticle->Ext->Texture3.UvRotation + Rotation * InDeltaFrame);
		}
	}

	if (BinArg->Texture3UserParamAnimOffset)
	{
		ptlib::AnimKeyFrame KeyFrame = GetAnimKeyFrame(BinArg->Texture3UserParamAnimOffset, 4, ParticleAnimationTime, InParticle->Ext->Texture3UserParamAnimLoopTime, &InParticle->Ext->Texture3UserParamAnimRandStream, InParticle->Params.Texture3UserParamAnimCursorPos, Texture3UserParamAnimLoopPos);

		ptlib::Anim::SetupKeyFrameRand(KeyFrame, 2, InParticle->Ext->Texture3UserParamAnimRandStream, RandSeed);

		InParticle->Ext->Texture3.UserParams = ptlib::Anim::GetRandVec2(KeyFrame, 0);
	}
}

void ptlib::Emitter::UpdateParticleColor(ptlib::Particle* InParticle, float InAnimationTime)
{
	mm::Col3 Color1(InParticle->Ext->Brightness);
	mm::Col3 Color2(InParticle->Ext->Brightness);
	bool bUpdateColor = true;

	if (BinArg->ColorParticleAnimOffset)
	{
		ptlib::AnimKeyFrame KeyFrame = GetAnimKeyFrame(BinArg->ColorParticleAnimOffset, BinArg->ColorType == ptlib::bin::ColorType_Dual ? 12 : 6, InAnimationTime, InParticle->Ext->ColorAnimLoopTime, &InParticle->Ext->ColorAnimRandStream, InParticle->Params.ColorAnimCursorPos, ColorAnimLoopPos);

		ptlib::Anim::SetupKeyFrameRand(KeyFrame, BinArg->ColorType == ptlib::bin::ColorType_Dual ? 6 : 3, InParticle->Ext->ColorAnimRandStream, RandSeed);

		Color1 *= ptlib::Anim::GetRandCol3(KeyFrame, 0);

		if (BinArg->ColorType == ptlib::bin::ColorType_Dual)
		{
			Color2 *= ptlib::Anim::GetRandCol3(KeyFrame, 24);
		}
	}

	if (BinArg->ColorBurstAnimOffset)
	{
		Color1 *= InParticle->Ext->BurstColor1;

		if (BinArg->ColorType == ptlib::bin::ColorType_Dual)
		{
			Color2 *= InParticle->Ext->BurstColor2;
		}
	}
	else if (BinArg->ColorEmitterAnimOffset)
	{
		ptlib::AnimKeyFrame KeyFrame = GetAnimKeyFrame(BinArg->ColorEmitterAnimOffset, BinArg->ColorType == ptlib::bin::ColorType_Dual ? 12 : 6, AnimationTime, ColorAnimLoopTime, &ColorAnimRandStream, InParticle->Params.ColorAnimCursorPos, ColorAnimLoopPos);

		ptlib::Anim::SetupKeyFrameRand(KeyFrame, BinArg->ColorType == ptlib::bin::ColorType_Dual ? 6 : 3, ColorAnimRandStream, RandSeed);

		Color1 *= ptlib::Anim::GetRandCol3(KeyFrame, 0);

		if (BinArg->ColorType == ptlib::bin::ColorType_Dual)
		{
			Color2 *= ptlib::Anim::GetRandCol3(KeyFrame, 24);
		}
	}
	else if (not BinArg->ColorParticleAnimOffset)
	{
		bUpdateColor = false;
	}

	if (bUpdateColor)
	{
		InParticle->Ext->Color1 = Color1;

		if (BinArg->ColorType == ptlib::bin::ColorType_Dual)
		{
			InParticle->Ext->Color2 = Color2;
		}
	}

	float Alpha = 1.0f;
	bool bUpdateAlpha = true;

	if (BinArg->AlphaParticleAnimOffset)
	{
		ptlib::AnimKeyFrame KeyFrame = GetAnimKeyFrame(BinArg->AlphaParticleAnimOffset, 2, InAnimationTime, InParticle->Ext->AlphaAnimLoopTime, &InParticle->Ext->AlphaAnimRandStream, InParticle->Params.AlphaAnimCursorPos, AlphaAnimLoopPos);

		ptlib::Anim::SetupKeyFrameRand(KeyFrame, 1, InParticle->Ext->AlphaAnimRandStream, RandSeed);

		Alpha *= ptlib::Anim::GetRandFloat(KeyFrame, 0);
	}

	if (BinArg->AlphaBurstAnimOffset)
	{
		Alpha *= InParticle->Ext->BurstAlpha;
	}
	else if (BinArg->AlphaEmitterAnimOffset)
	{
		ptlib::AnimKeyFrame KeyFrame = GetAnimKeyFrame(BinArg->AlphaEmitterAnimOffset, 2, AnimationTime, AlphaAnimLoopTime, &AlphaAnimRandStream, InParticle->Params.AlphaAnimCursorPos, AlphaAnimLoopPos);

		ptlib::Anim::SetupKeyFrameRand(KeyFrame, 1, AlphaAnimRandStream, RandSeed);

		Alpha *= ptlib::Anim::GetRandFloat(KeyFrame, 0);
	}
	else if (not BinArg->AlphaParticleAnimOffset)
	{
		bUpdateAlpha = false;
	}

	if (bUpdateAlpha)
	{
		InParticle->Ext->Alpha = Alpha;
	}

	if (BinArg->ColorIndex != 0)
	{
		InParticle->Ext->Color1RGBA = mm::Col4::RGBA(mm::Col4::Sat(mm::Col4(InParticle->Ext->Color1, InParticle->Ext->Alpha) * Params.Color));
	}
	else if (bUpdateColor or bUpdateAlpha)
	{
		InParticle->Ext->Color1RGBA = mm::Col4::RGBA(mm::Col4::Sat(mm::Col4(InParticle->Ext->Color1, InParticle->Ext->Alpha)));
	}

	if (BinArg->ColorType == ptlib::bin::ColorType_Dual and (bUpdateColor or bUpdateAlpha))
	{
		InParticle->Ext->Color2RGBA = mm::Col4::RGBA(mm::Col4::Sat(mm::Col4(InParticle->Ext->Color2, InParticle->Ext->Alpha) * Params.Color));
	}
}

void ptlib::Emitter::UpdateParticleGravity(ptlib::Particle* InParticle, float InDeltaFrame, mm::Vec3& InOutVelocity)
{
	if (not BinGravityData)
	{
		return;
	}

	if (not CheckBeginEnd(InParticle, BinGravityData->Begin, BinGravityData->End, BinGravityData->TimeType))
	{
		return;
	}

	float Strength = InParticle->Ext->GravityStrength * InDeltaFrame * GetEmitterScale();

	InParticle->Ext->Gravity += mm::Vec3(BinGravityData->Direction) * Strength;

	InOutVelocity += InParticle->Ext->Gravity;
}

void ptlib::Emitter::UpdateParticleNewton(ptlib::Particle* InParticle, float InUnscaledDeltaFrame, mm::Vec3& InOutVelocity)
{
	if (not BinNewtonData)
	{
		return;
	}

	if (not CheckBeginEnd(InParticle, BinNewtonData->Begin, BinNewtonData->End, BinNewtonData->TimeType))
	{
		return;
	}

	mm::Vec3 Vector = InParticle->Params.Position - NewtonPosition;
	float Distance = mm::Vec3::Length(Vector);

	if (Distance > BinNewtonData->DistanceMin)
	{
		float Strength = BinNewtonData->Strength * mm::Math::Pow(Distance, BinNewtonData->StrengthExp);

		InParticle->Ext->Newton -= mm::Vec3::Normalize(Vector) * Strength * InUnscaledDeltaFrame;
	}

	InOutVelocity += InParticle->Ext->Newton;
}

void ptlib::Emitter::UpdateParticleWind(ptlib::Particle* InParticle, mm::Vec3& InOutVelocity)
{
	if (not BinWindData)
	{
		return;
	}

	float Fade = CheckBeginEndFade(InParticle, BinWindData->Begin, BinWindData->End, BinWindData->FadeIn, BinWindData->FadeOut, BinWindData->TimeType);
	float Strength = Fade * GetEmitterScale();

	if (Strength > 0.0f)
	{
		InOutVelocity += InParticle->Ext->Wind * Strength;
	}
}

void ptlib::Emitter::UpdateParticleNoise(ptlib::Particle* InParticle, float InUnscaledDeltaFrame, mm::Vec3& InOutVelocity)
{
	if (not BinNoiseData)
	{
		return;
	}

	float Fade = CheckBeginEndFade(InParticle, BinNoiseData->Begin, BinNoiseData->End, BinNoiseData->FadeIn, BinNoiseData->FadeOut, BinNoiseData->TimeType);
	float Strength = Fade * GetEmitterScale();

	if (Strength > 0.0f)
	{
		InParticle->Ext->Noise += ptlib::NoiseUtil::Noise3D(InParticle->Params.Position, BinNoiseData->Frequency, BinNoiseData->Amplitude, BinNoiseData->OctaveCount) * InUnscaledDeltaFrame;

		InOutVelocity += InParticle->Ext->Noise * Strength;
	}
}

void ptlib::Emitter::UpdateParticleVortex(ptlib::Particle* InParticle, mm::Vec3& InOutVelocity)
{
	if (not BinVortexData)
	{
		return;
	}

	float Fade = CheckBeginEndFade(InParticle, BinVortexData->Begin, BinVortexData->End, BinVortexData->FadeIn, BinVortexData->FadeOut, BinVortexData->TimeType);

	if (Fade > 0.0f)
	{
		mm::Vec3 Vector = InParticle->Params.Position - VortexPosition;
		mm::Mat44 Matrix = mm::Mat44::Mul(CalcFollowMatrix(), Caster->AxisMatrix);
		mm::Vec3 LocalVector = mm::Mat44::TransformDir(mm::Mat44::Transpose(Matrix), Vector);
		float Falloff = mm::Vec3::LengthXZ(LocalVector) * GetEmitterScale();

		if (Falloff > 1.0f)
		{
			Falloff = powf(Falloff, BinVortexData->Falloff);
		}
		else if (Falloff < MM_SMALL_FLOAT)
		{
			Falloff = MM_SMALL_FLOAT;
		}

		float Strength = (Fade * BinVortexData->Strength) / Falloff;

		InParticle->Ext->Vortex = (mm::Mat44::GetForward(Matrix) * LocalVector.X * Strength) - (mm::Mat44::GetSide(Matrix) * LocalVector.Z * Strength);
	}

	InOutVelocity += InParticle->Ext->Vortex;
}

void ptlib::Emitter::UpdateParticleFlowMap(ptlib::Particle* InParticle, float InDeltaFrame, bool bInNewFrame)
{
	float Step = InParticle->Ext->Texture3.UserParams.Y;

	if (Step < 0.5f)
	{
		Step *= InDeltaFrame;
	}
	else if (not bInNewFrame)
	{
		return;
	}

	InParticle->Ext->FlowMapValue = mm::Math::Fwrap(InParticle->Ext->FlowMapValue + Step, 0.0f, 1.0f);
}

void ptlib::Emitter::UpdateParticleField(ptlib::Particle* InParticle, const mm::Vec3& InCenter, const mm::Vec3& InSize)
{
	if (FieldType == ptlib::EmitterFieldType_None)
	{
		return;
	}

	mm::Vec3 PrevPosition = InParticle->Params.Position;
	mm::Vec3 Distance = InParticle->Params.Position - InCenter;

	if (FieldRange.X > 0.0f)
	{
		while (Distance.X < -InSize.X)
		{
			Distance.X += FieldRange.X;
		}

		while (Distance.X > InSize.X)
		{
			Distance.X -= FieldRange.X;
		}
	}

	InParticle->Params.Position.X = InCenter.X + Distance.X;
	InParticle->Params.PrevPosition.X += (PrevPosition.X - InParticle->Params.Position.X);

	if (FieldRange.Z > 0.0f)
	{
		while (Distance.Z < -InSize.Z)
		{
			Distance.Z += FieldRange.Z;
		}

		while (Distance.Z > InSize.Z)
		{
			Distance.Z -= FieldRange.Z;
		}
	}

	InParticle->Params.Position.Z = InCenter.Z + Distance.Z;
	InParticle->Params.PrevPosition.Z += (PrevPosition.Z - InParticle->Params.Position.Z);

	if (mm::OneOf(FieldType, ptlib::EmitterFieldType_Camera, ptlib::EmitterFieldType_Ground))
	{
		float MinHeight = InCenter.Y;
		float MaxHeight = InSize.Y;

		if (FieldType == ptlib::EmitterFieldType_Ground)
		{
			float AlphaX = (InParticle->Params.Position.X - InCenter.X) * FieldDepthOffset;
			float AlphaZ = (InParticle->Params.Position.Z - InCenter.Z) * FieldDepthScale;
			float Height = mm::Math::Lerp(mm::Math::Lerp(FieldGroundHeights[0], FieldGroundHeights[1], AlphaX), mm::Math::Lerp(FieldGroundHeights[2], FieldGroundHeights[3], AlphaX), AlphaZ);

			MinHeight += Height;
			MaxHeight += Height;
		}

		if (FieldRange.Y > 0.0f)
		{
			while (InParticle->Params.Position.Y < MinHeight)
			{
				InParticle->Params.Position.Y += FieldRange.Y;
				InParticle->Params.PrevPosition.Y += FieldRange.Y;
			}

			while (InParticle->Params.Position.Y > MaxHeight)
			{
				InParticle->Params.Position.Y -= FieldRange.Y;
				InParticle->Params.PrevPosition.Y -= FieldRange.Y;
			}
		}
	}
}

void ptlib::Emitter::UpdateParticleModel(ptlib::Particle* InParticle)
{
	ml::DrMdoCtlObj* Model = InParticle->Ext->Model.Obj;

	if (not Model)
	{
		return;
	}

	const ptlib::CameraParams& CameraParams = ptlib::ParticleManager::Get().GetCameraParams();

	if (Params.bDisp and Params.Color.A > 0.0f)
	{
		Model->SetAlpha(1.0f);
	}
	else
	{
		Model->SetAlpha(0.0f);
	}

	mm::Mat44 WorldMatrix = mm::Mat44::Identity;

	if (BinArg->StartAxisType == ptlib::bin::AxisType_ScreenSpace)
	{
		float FieldOfView = 2.0f * mm::Math::ATan(1.0f / CameraParams.ProjMatrix.U.Y);

		WorldMatrix = mm::Mat44::TranslationScaling(mm::Vec3(0.0f, 0.0f, -620.0f / mm::Math::RadToDeg(FieldOfView)), InParticle->Params.Size / 64.0f);
		WorldMatrix = mm::Mat44::Mul(WorldMatrix, mm::Mat44::YawPitchRoll(InParticle->Params.Rotation));
		WorldMatrix = mm::Mat44::Mul(WorldMatrix, CameraParams.InvViewMatrix);
	}
	else
	{
		WorldMatrix = mm::Mat44::Mul(mm::Mat44::Scaling(InParticle->Params.Size), mm::Mat44::YawPitchRoll(InParticle->Params.Rotation));

		if (BinArg->FollowRotationType == ptlib::bin::FollowType_None)
		{
			if (InParticle->Params.Quat.W != 1.0f)
			{
				WorldMatrix = mm::Mat44::Mul(WorldMatrix, mm::Mat44::Rotation(InParticle->Params.Quat));
			}
		}

		mm::Mat44::TranslateInline(WorldMatrix, InParticle->Params.Position);

		WorldMatrix = mm::Mat44::Mul(WorldMatrix, CalcFollowMatrix());

		switch (BinArg->RotationType)
		{
			case ptlib::bin::RotationType_Billboard:
			{
				mm::Vec3 Position = mm::Mat44::GetTranslation(WorldMatrix);
				mm::Vec3 ViewDir = mm::Vec3::Normalize(Position - mm::Mat44::GetTranslation(CameraParams.InvViewMatrix));
				float ViewPitch = mm::Math::ATan2(ViewDir.Y, mm::Vec3::LengthXZ(ViewDir));
				float ViewYaw = -mm::Math::ATan2(ViewDir.X, -ViewDir.Z);
				mm::Mat44 ParticleRotation = mm::Mat44::Mul(mm::Mat44::Scaling(InParticle->Params.Size), mm::Mat44::Roll(InParticle->Params.Rotation.Z));

				WorldMatrix = mm::Mat44::Mul(ParticleRotation, mm::Mat44::YawPitchRollTranslation(mm::Vec3(ViewPitch, ViewYaw, 0.0f), Position));

				break;
			}
			case ptlib::bin::RotationType_BillboardUp:
			{
				mm::Vec3 Position = mm::Mat44::GetTranslation(WorldMatrix);
				mm::Vec3 ViewDir = mm::Vec3::Normalize(Position - mm::Mat44::GetTranslation(CameraParams.InvViewMatrix));
				float ViewYaw = -mm::Math::ATan2(ViewDir.X, -ViewDir.Z);
				mm::Mat44 ParticleRotation = mm::Mat44::Mul(mm::Mat44::Scaling(InParticle->Params.Size), mm::Mat44::Roll(InParticle->Params.Rotation.Z));

				WorldMatrix = mm::Mat44::Mul(ParticleRotation, mm::Mat44::YawPitchRollTranslation(mm::Vec3(0.0f, ViewYaw, 0.0f), Position));

				break;
			}
			case ptlib::bin::RotationType_FitXZY:
			{
				mm::Vec3 Position = mm::Mat44::GetTranslation(WorldMatrix);
				mm::Vec3 MoveDir = mm::Vec3::Normalize(Position - InParticle->Params.PrevPosition);
				float MovePitch = -mm::Math::ATan2(mm::Vec3::LengthXZ(MoveDir), MoveDir.Y);
				float MoveYaw = -mm::Math::ATan2(MoveDir.X, -MoveDir.Z);
				mm::Mat44 ParticleRotation = mm::Mat44::Mul(mm::Mat44::Scaling(InParticle->Params.Size), mm::Mat44::Yaw(InParticle->Params.Rotation.Z));

				WorldMatrix = mm::Mat44::Mul(ParticleRotation, mm::Mat44::YawPitchRollTranslation(mm::Vec3(MovePitch, MoveYaw, 0.0f), Position));

				break;
			}
		}
	}

	Model->SetWorldMatrix(WorldMatrix);

	mm::Col3 Color = InParticle->Ext->Color1;
	float Alpha = InParticle->Ext->Alpha;

	if (BinArg->ColorIndex != 0)
	{
		Color = Color * Params.Color.RGB;
		Alpha = Alpha * Params.Color.A;
	}

	float FadeAlpha = Alpha * GetEmitterFade();
	float FadeInStart = GetFadeInStart();
	float FadeInEnd = GetFadeInEnd();
	float FadeOutStart = GetFadeOutStart();
	float FadeOutEnd = GetFadeOutEnd();

	if (FadeInEnd > 0.0 or FadeOutEnd > 0.0)
	{
		float Depth = mm::Math::Abs(CameraParams.ViewMatrix.O.Z + mm::Vec3::Dot(mm::Mat44::GetTranslation(WorldMatrix), mm::Mat44::GetForward(CameraParams.InvViewMatrix)));

		if (Depth < FadeInEnd)
		{
			FadeAlpha *= mm::Math::AlphaSafe(Depth, FadeInStart, FadeInEnd);
		}

		if (FadeOutEnd > 0.0 and Depth > FadeOutStart)
		{
			FadeAlpha *= mm::Math::InvAlphaSafe(Depth, FadeOutStart, FadeOutEnd);
		}
	}

	Model->SetUserParamColor(0, Color);
	Model->SetUserParamValue(0, mm::Math::Max(FadeAlpha, 0.0f) * BinArg->Params[EM_PARAM_P_OPACITY]);
	Model->SetUserParamValue(1, BinArg->Params[EM_PARAM_P_BLOOM]);
	Model->SetUserParamValue(2, BinArg->Params[EM_PARAM_P_BRIGHTNESS]);
	Model->SetSpeed(GetEmitterSpeed());
}

void ptlib::Emitter::UpdateParticleLight(ptlib::Particle* InParticle)
{
	ml::DrLightObj* Light = InParticle->Ext->Light.Obj;

	if (not Light)
	{
		return;
	}

	const ptlib::CameraParams& CameraParams = ptlib::ParticleManager::Get().GetCameraParams();

	if (Params.bDisp and Params.Color.A > 0.0f)
	{
		mm::Mat44 WorldMatrix = mm::Mat44::YawPitchRoll(InParticle->Params.Rotation);

		if (BinArg->FollowRotationType == ptlib::bin::FollowType_None)
		{
			if (InParticle->Params.Quat.W != 1.0f)
			{
				WorldMatrix = mm::Mat44::Mul(WorldMatrix, mm::Mat44::Rotation(InParticle->Params.Quat));
			}
		}

		mm::Mat44::TranslateInline(WorldMatrix, InParticle->Params.Position);

		WorldMatrix = mm::Mat44::Mul(WorldMatrix, CalcFollowMatrix());

		mm::Col3 Color = InParticle->Ext->Color1;

		if (BinArg->ColorIndex != 0)
		{
			Color *= Params.Color.RGB;
		}

		float FadeAlpha = GetEmitterFade();

		if (FadeAlpha > 0.0f)
		{
			float FadeInStart = GetFadeInStart();
			float FadeInEnd = GetFadeInEnd();
			float FadeOutStart = GetFadeOutStart();
			float FadeOutEnd = GetFadeOutEnd();

			if (FadeInEnd > 0.0 or FadeOutEnd > 0.0)
			{
				float Depth = mm::Math::Abs(CameraParams.ViewMatrix.O.Z + mm::Vec3::Dot(mm::Mat44::GetTranslation(WorldMatrix), mm::Mat44::GetForward(CameraParams.InvViewMatrix)));

				if (Depth < FadeInEnd)
				{
					FadeAlpha *= (Depth - FadeInStart) / (FadeInEnd - FadeInStart);
				}

				if (FadeOutEnd > 0.0 and Depth > FadeOutStart)
				{
					FadeAlpha *= (FadeOutEnd - Depth) / (FadeOutEnd - FadeOutStart);
				}
			}
		}

		FadeAlpha = mm::Math::Max(FadeAlpha, 0.0f);

		if (BinArg->Params[EM_PARAM_L_SUBTRACT] > 1.0f)
		{
			Color = ((Color - mm::Col3(1.0f)) * mm::Col3(FadeAlpha)) + mm::Col3(1.0f);
		}
		else
		{
			Color *= mm::Col3(FadeAlpha);
		}

		Color *= mm::Col3(InParticle->Params.Pivot.X);

		float Size = InParticle->Params.Size.X;
		float FalloffStart = BinArg->Params[EM_PARAM_L_FALLOFF_START];
		float Falloff = BinArg->Params[EM_PARAM_L_FALLOFF];

		if (InParticle->Ext->Light.bSpot)
		{
			ml::DrLightObjSpot* SpotLight = mm::BaseCast<ml::DrLightObjSpot>(Light);

			SpotLight->SetMatrix(WorldMatrix);
			SpotLight->SetColor(Color);

			if (Size > -1.0f)
			{
				SpotLight->SetSize(Size);
			}

			SpotLight->SetFalloffStart(FalloffStart);

			if (Falloff > -1.0f)
			{
				SpotLight->SetFalloff(Falloff);
			}

			SpotLight->SetInnerAngleRatio(BinArg->Params[EM_PARAM_L_ANGLE_INNER]);
			SpotLight->SetAngle(mm::Math::DegToRad(BinArg->Params[EM_PARAM_L_ANGLE]));
		}
		else
		{
			ml::DrLightObjPoint* PointLight = mm::BaseCast<ml::DrLightObjPoint>(Light);

			PointLight->SetMatrix(WorldMatrix);
			PointLight->SetColor(Color);

			if (Size > -1.0f)
			{
				PointLight->SetSize(Size);
			}

			PointLight->SetFalloffStart(FalloffStart);

			if (Falloff > -1.0f)
			{
				PointLight->SetFalloff(Falloff);
			}
		}

		Light->SetSubtract(BinArg->Params[EM_PARAM_L_SUBTRACT] > 1.0f);
	}
	else
	{
		if (InParticle->Ext->Light.bSpot)
		{
			ml::DrLightObjSpot* SpotLight = mm::BaseCast<ml::DrLightObjSpot>(Light);

			SpotLight->SetColor(mm::Col3::Black);
			SpotLight->SetSize(0.0f);
			SpotLight->SetFalloffStart(0.0f);
			SpotLight->SetInnerAngleRatio(2.0f);
		}
		else
		{
			ml::DrLightObjPoint* PointLight = mm::BaseCast<ml::DrLightObjPoint>(Light);

			PointLight->SetColor(mm::Col3::Black);
			PointLight->SetSize(0.0f);
			PointLight->SetFalloffStart(0.0f);
		}

		Light->SetSubtract(false);
	}
}

void ptlib::Emitter::CalcStartToGoal(mm::Vec3& OutPosition, mm::Vec3& OutDirection)
{
	bool bValidParent = IsValidParentParticle();

	LastValidParentPosition = mm::Vec3::Zero;

	ptlib::bin::FollowType OrigFollowPositionType = BinArg->FollowPositionType;
	ptlib::bin::FollowType OrigFollowRotationType = BinArg->FollowRotationType;

	if (bValidParent and BinArg->FollowRotationType == ptlib::bin::FollowType_None)
	{
		BinArg->FollowRotationType = ptlib::bin::FollowType_Parent;
	}

	mm::Vec3 StartSize;
	mm::Vec3 StartRotation;
	float StartSpread;

	if (AnimationTime == 0.0f or not BinArg->StartAnimOffset)
	{
		StartSize = BinArg->StartSize;
		StartRotation = BinArg->StartRotation;
		StartSpread = BinArg->StartSpread;
	}
	else
	{
		ptlib::AnimKeyFrame StartKeyFrame = GetAnimKeyFrame(BinArg->StartAnimOffset, 7, AnimationTime, StartAnimLoopTime, nullptr, StartAnimCursorPos, StartAnimLoopPos);

		StartSize.X = ptlib::Anim::GetValue<float>(StartKeyFrame, 0);
		StartSize.Y = ptlib::Anim::GetValue<float>(StartKeyFrame, 4);
		StartSize.Z = ptlib::Anim::GetValue<float>(StartKeyFrame, 8);
		StartRotation.X = ptlib::Anim::GetValue<float>(StartKeyFrame, 12);
		StartRotation.Y = ptlib::Anim::GetValue<float>(StartKeyFrame, 16);
		StartRotation.Z = ptlib::Anim::GetValue<float>(StartKeyFrame, 20);
		StartSpread = ptlib::Anim::GetValue<float>(StartKeyFrame, 24);
	}

	mm::Vec3 GoalSize;
	mm::Vec3 GoalRotation;
	float GoalSpread;

	if (AnimationTime == 0.0f or not BinArg->GoalAnimOffset)
	{
		GoalSize = BinArg->GoalSize;
		GoalRotation = BinArg->GoalRotation;
		GoalSpread = BinArg->GoalSpread;
	}
	else
	{
		ptlib::AnimKeyFrame GoalKeyFrame = GetAnimKeyFrame(BinArg->GoalAnimOffset, 7, AnimationTime, GoalAnimLoopTime, nullptr, GoalAnimCursorPos, GoalAnimLoopPos);

		GoalSize.X = ptlib::Anim::GetValue<float>(GoalKeyFrame, 0);
		GoalSize.Y = ptlib::Anim::GetValue<float>(GoalKeyFrame, 4);
		GoalSize.Z = ptlib::Anim::GetValue<float>(GoalKeyFrame, 8);
		GoalRotation.X = ptlib::Anim::GetValue<float>(GoalKeyFrame, 12);
		GoalRotation.Y = ptlib::Anim::GetValue<float>(GoalKeyFrame, 16);
		GoalRotation.Z = ptlib::Anim::GetValue<float>(GoalKeyFrame, 20);
		GoalSpread = ptlib::Anim::GetValue<float>(GoalKeyFrame, 24);
	}

	mm::Mat44 AxisMatrix;
	float AxisScale;

	CalcStartCenter(AxisMatrix);

	mm::Vec3 StartOffset;

	if (BinArg->StartRangeType == ptlib::bin::RangeType_Point)
	{
		StartOffset = mm::Vec3::Zero;
	}
	else
	{
		CalcRange(StartOffset, StartSize, BinArg->StartRangeType, StartSpread);

		StartOffset = mm::Mat44::TransformDir(mm::Mat44::Mul(mm::Mat44::YawPitchRoll(StartRotation), AxisMatrix), StartOffset);

		if (bValidParent and (OrigFollowPositionType == ptlib::bin::FollowType_None or OrigFollowRotationType == ptlib::bin::FollowType_None))
		{
			StartOffset = mm::Mat44::TransformDir(CalcFollowMatrix(), StartOffset);
		}
	}

	mm::Vec3 StartPosition = StartCenter + StartOffset;

	if (BinArg->StartAxisType == ptlib::bin::AxisType_GroundBillboard)
	{
		float GroundHeight = CheckGround(StartPosition + mm::Vec3(0.0f, FieldHeightOffset, 0.0f), FieldRange.Y, nullptr);

		StartPosition.Y = GroundHeight + BinArg->StartPosition.y + StartOffset.Y;
	}
	else if (BinArg->StartAxisType == ptlib::bin::AxisType_Ground)
	{
		float GroundHeight = CheckGround(StartPosition, FieldRange.Y, &GroundAngle);

		StartPosition.Y = GroundHeight + FieldHeightOffset + StartOffset.Y;
	}

	OutPosition = StartPosition;

	CalcStartToGoalAxis(AxisMatrix, AxisScale, BinArg->GoalAxisType, true);

	if (BinArg->FollowPositionType == ptlib::bin::FollowType_Parent)
	{
		mm::Vec3 GoalVector = mm::Mat44::GetTranslation(AxisMatrix) - mm::Mat44::GetTranslation(Caster->AxisMatrix);

		if (BinArg->FollowRotationType == ptlib::bin::FollowType_Parent)
		{
			mm::Vec3 Side = mm::Vec3::Cross(mm::Mat44::GetUp(Caster->AxisMatrix), mm::Mat44::GetForward(Caster->AxisMatrix));

			if (mm::Vec3::Dot(Side, mm::Mat44::GetSide(Caster->AxisMatrix)))
			{
				mm::Vec3 Up = mm::Vec3::Cross(mm::Mat44::GetSide(Caster->AxisMatrix), mm::Mat44::GetForward(Caster->AxisMatrix));
				mm::Vec3 Forward = mm::Vec3::Cross(mm::Mat44::GetSide(Caster->AxisMatrix), mm::Mat44::GetUp(Caster->AxisMatrix));
				mm::Mat44 RotationMatrix = mm::Mat44(mm::Vec3(Side.X, -Side.Y, Side.Z), -Up, Forward);

				GoalVector = mm::Mat44::TransformDir(mm::Mat44::Transpose(RotationMatrix), GoalVector);
			}
		}

		mm::Mat44::SetTranslationInline(AxisMatrix, GoalVector);
	}

	if (BinArg->FollowRotationType == ptlib::bin::FollowType_Parent)
	{
		mm::Mat44::SetRotationInline(AxisMatrix, mm::Mat44::Identity);
	}

	mm::Mat44::ScaleInline(AxisMatrix, AxisScale);

	mm::Vec3 StartToGoalVector;
	mm::Vec3 GoalCenter = mm::Mat44::TransformPos(AxisMatrix, BinArg->GoalPosition);

	if (BinArg->GoalType == ptlib::bin::GoalType_Complex)
	{
		if (bValidParent and (BinArg->FollowPositionType == ptlib::bin::FollowType_None))
		{
			GoalCenter += CalcFollowPosition(ParentParticle, BinArg->GoalAxisType);
		}

		mm::Vec3 GoalOffset;

		if (BinArg->GoalRangeType == ptlib::bin::RangeType_Point)
		{
			GoalOffset = mm::Vec3::Zero;
		}
		else
		{
			CalcRange(GoalOffset, GoalSize, BinArg->GoalRangeType, GoalSpread);

			GoalOffset = mm::Mat44::TransformDir(mm::Mat44::Mul(mm::Mat44::YawPitchRoll(GoalRotation), AxisMatrix), GoalOffset);

			if (bValidParent and (OrigFollowPositionType == ptlib::bin::FollowType_None or OrigFollowRotationType == ptlib::bin::FollowType_None))
			{
				GoalOffset = mm::Mat44::TransformDir(CalcFollowMatrix(), GoalOffset);
			}
		}

		mm::Vec3 GoalPosition = GoalCenter + GoalOffset;

		if (BinArg->GoalAxisType == ptlib::bin::AxisType_GroundBillboard)
		{
			float GroundHeight = CheckGround(GoalPosition + mm::Vec3(0.0f, FieldHeightOffset, 0.0f), FieldRange.Y, nullptr);

			GoalPosition.Y = GroundHeight + BinArg->GoalPosition.y + GoalOffset.Y;
		}
		else if (BinArg->GoalAxisType == ptlib::bin::AxisType_Ground)
		{
			float GroundHeight = CheckGround(GoalPosition, FieldRange.Y, &GroundAngle);

			GoalPosition.Y = GroundHeight + FieldHeightOffset + GoalOffset.Y;
		}

		StartToGoalVector = GoalPosition - StartPosition;
	}
	else
	{
		if (bValidParent and (BinArg->FollowPositionType == ptlib::bin::FollowType_None))
		{
			StartToGoalVector = mm::Vec3(BinArg->GoalPosition) - mm::Vec3(BinArg->StartPosition);
		}
		else
		{
			StartToGoalVector = GoalCenter - StartCenter;
		}
	}

	OutDirection = mm::Vec3::Normalize(StartToGoalVector);

	BinArg->FollowPositionType = OrigFollowPositionType;
	BinArg->FollowRotationType = OrigFollowRotationType;
}

void ptlib::Emitter::CalcStartCenter(mm::Mat44& OutAxisMatrix)
{
	bool bValidParent = IsValidParentParticle();
	float AxisScale;

	CalcStartToGoalAxis(OutAxisMatrix, AxisScale, BinArg->StartAxisType, false);

	Caster->AxisMatrix = OutAxisMatrix;
	Caster->LastEmitPosition = mm::Mat44::GetTranslation(OutAxisMatrix);

	if (bValidParent and BinArg->FollowPositionType == ptlib::bin::FollowType_None)
	{
		StartCenter = mm::Mat44::TransformPos(mm::Mat44::Rotation(ParentParticle->Ext->Emitter->Caster->Rotation), BinArg->StartPosition);
	}
	else
	{
		Caster->Rotation = mm::Quat::RotationMatrix(OutAxisMatrix);
	}

	if (BinArg->FollowPositionType == ptlib::bin::FollowType_Parent)
	{
		mm::Mat44::SetTranslationInline(OutAxisMatrix, mm::Vec3::Zero);
	}

	if (bValidParent or BinArg->FollowRotationType == ptlib::bin::FollowType_Parent)
	{
		mm::Mat44::SetRotationInline(OutAxisMatrix, mm::Mat44::Identity);
	}

	if (BinArg->FollowScaleType == ptlib::bin::FollowType_None)
	{
		mm::Mat44::ScaleInline(OutAxisMatrix, AxisScale);
	}

	if (bValidParent and BinArg->FollowPositionType == ptlib::bin::FollowType_None)
	{
		StartCenter += CalcFollowPosition(ParentParticle, BinArg->StartAxisType);
	}
	else
	{
		StartCenter = mm::Mat44::TransformPos(OutAxisMatrix, BinArg->StartPosition);
	}
}

void ptlib::Emitter::CalcStartToGoalAxis(mm::Mat44& OutMatrix, float& OutScale, ptlib::bin::AxisType InType, bool bInGoal)
{
	const ptlib::CameraParams& CameraParams = ptlib::ParticleManager::Get().GetCameraParams();

	OutMatrix = mm::Mat44::Identity;
	OutScale = 1.0f;

	switch (InType)
	{
		case ptlib::bin::AxisType_ScreenSpace:
		{
			break;
		}
		case ptlib::bin::AxisType_Billboard:
		{
			float Depth = (BinArg->FadeInStart + BinArg->FadeOutEnd) * -0.5f;

			if (FieldType == ptlib::EmitterFieldType_None)
			{
				OutMatrix.S.X = CameraParams.BillboardMatrix.S.X;
				OutMatrix.S.Z = CameraParams.BillboardMatrix.F.X;
				OutMatrix.F.X = -CameraParams.BillboardMatrix.F.X;
				OutMatrix.F.Z = CameraParams.BillboardMatrix.S.X;
			}

			OutMatrix.O.X = CameraParams.InvViewMatrix.O.X + (Depth * CameraParams.InvViewMatrix.F.X);
			OutMatrix.O.Z = CameraParams.InvViewMatrix.O.Z + (Depth * CameraParams.InvViewMatrix.F.Z);
			OutMatrix.O.Y = CheckGround(mm::Vec3(OutMatrix.O.X, CameraParams.InvViewMatrix.O.Y, OutMatrix.O.Z), 0.0f, nullptr);

			break;
		}
		case ptlib::bin::AxisType_Camera:
		{
			OutMatrix = CameraParams.InvViewMatrix;

			break;
		}
		case ptlib::bin::AxisType_GroundBillboard:
		{
			OutMatrix = CameraParams.InvViewMatrix;

			if (FieldType == ptlib::EmitterFieldType_None)
			{
				OutMatrix.F.X = -CameraParams.BillboardMatrix.F.X;
				OutMatrix.F.Y = 0.0f;
				OutMatrix.F.Z = CameraParams.BillboardMatrix.S.X;
			}

			break;
		}
		default:
		{
			const char* PointName;

			if (InType == ptlib::bin::AxisType_CasterPoint)
			{
				uint16 PointNameOffset = bInGoal ? BinArg->GoalPointNameOffset : BinArg->StartPointNameOffset;

				if (PointNameOffset)
				{
					PointName = mm::Mem::Offset<char>(BinArg->DataStart, PointNameOffset);
				}
				else
				{
					PointName = nullptr;
				}
			}
			else
			{
				PointName = Caster->PointName;
			}

			if (Caster->Callback)
			{
				if (PointName and mm::String::Length(PointName) > 1)
				{
					Caster->Callback->ICasterCallback_GetPointMatrix(PointName, OutMatrix);
				}
				else
				{
					OutMatrix = Params.Matrix;
				}

				if (BinArg->FollowScaleType == ptlib::bin::FollowType_Parent)
				{
					OutScale = Caster->Callback->ICasterCallback_GetScale() * Params.Scale;
				}
				else
				{
					OutScale = 1.0f;
				}
			}
			else
			{
				if (PointName)
				{
					OutMatrix = Params.Matrix;
					OutScale = Params.Scale;
				}
			}

			break;
		}
	}

	MM_ASSERT(mm::Mat44::IsFinite(OutMatrix));
}

mm::Vec3 ptlib::Emitter::CalcFollowPosition(ptlib::Particle* InParentParticle, ptlib::bin::AxisType InAxisType)
{
	mm::Vec3 FollowPosition = InParentParticle->Params.Position;

	if (ptlib::Emitter* ParentEmitter = InParentParticle->Ext->Emitter)
	{
		if (InAxisType == ptlib::bin::AxisType_Parent)
		{
			mm::Vec3 Pivot = InParentParticle->Params.Pivot;

			if (ParentEmitter->BinArg->PivotType == ptlib::bin::PivotType_Scale)
			{
				Pivot *= InParentParticle->Params.Size;
			}

			const ptlib::CameraParams& CameraParams = ptlib::ParticleManager::Get().GetCameraParams();

			switch (ParentEmitter->BinArg->RotationType)
			{
				case ptlib::bin::RotationType_Billboard:
				{
					if (FieldType == ptlib::EmitterFieldType_None)
					{
						FollowPosition += mm::Mat44::TransformDir(mm::Mat44::Transpose(CameraParams.BillboardMatrix), mm::Mat44::TransformDir(mm::Mat44::Roll(InParentParticle->Params.Rotation.Z), Pivot));
					}
					else
					{
						FollowPosition += mm::Mat44::TransformDir(mm::Mat44::Roll(InParentParticle->Params.Rotation.Z), Pivot);
					}

					break;
				}
				case ptlib::bin::RotationType_XZY:
				{
					FollowPosition += mm::Mat44::TransformDir(mm::Mat44::RollPitchYaw(InParentParticle->Params.Rotation), mm::Vec3(Pivot.X, Pivot.Z, Pivot.Y));

					break;
				}
				case ptlib::bin::RotationType_ZYX:
				{
					FollowPosition += mm::Mat44::TransformDir(mm::Mat44::RollPitchYaw(InParentParticle->Params.Rotation), mm::Vec3(Pivot.Z, Pivot.Y, Pivot.X));

					break;
				}
				case ptlib::bin::RotationType_YXZ:
				{
					FollowPosition += mm::Mat44::TransformDir(mm::Mat44::RollPitchYaw(InParentParticle->Params.Rotation), mm::Vec3(Pivot.Y, Pivot.X, Pivot.Z));

					break;
				}
			}
		}

		if (ParentEmitter->BinArg->FollowPositionType == ptlib::bin::FollowType_Parent)
		{
			if (ParentEmitter->BinArg->FollowRotationType == ptlib::bin::FollowType_Parent)
			{
				FollowPosition = mm::Mat44::TransformDir(ParentEmitter->Caster->AxisMatrix, FollowPosition);
			}
			else
			{
				if (ParentParticle->Params.Quat.W != 1.0f)
				{
					FollowPosition = mm::Quat::Rotate(ParentParticle->Params.Quat, FollowPosition);
				}
			}

			FollowPosition += mm::Mat44::GetTranslation(ParentEmitter->Caster->AxisMatrix);
		}
	}

	return FollowPosition;
}

mm::Mat44 ptlib::Emitter::CalcFollowMatrix()
{
	mm::Mat44 FollowMatrix;
	const ptlib::CameraParams& CameraParams = ptlib::ParticleManager::Get().GetCameraParams();

	if (BinArg->FollowPositionType == ptlib::bin::FollowType_Parent)
	{
		FollowMatrix = Caster->AxisMatrix;

		if (ParentParticle)
		{
			if (IsValidParentParticle())
			{
				LastValidParentPosition = CalcFollowPosition(ParentParticle, BinArg->StartAxisType);
			}

			mm::Mat44::TranslateInline(FollowMatrix, LastValidParentPosition);
		}
		else if (BinArg->StartAxisType == ptlib::bin::AxisType_Camera)
		{
			mm::Mat44::SetTranslationInline(FollowMatrix, mm::Mat44::GetTranslation(CameraParams.InvViewMatrix));
		}
	}
	else
	{
		FollowMatrix = mm::Mat44::Identity;
	}

	if (BinArg->FollowRotationType == ptlib::bin::FollowType_Parent)
	{
		if (IsValidParentParticle())
		{
			mm::Mat44 RotationMatrix = mm::Mat44::GetRotation(FollowMatrix);

			if (ParentParticle->Params.Quat.W != 1.0f)
			{
				RotationMatrix = mm::Mat44::Mul(mm::Mat44::Rotation(ParentParticle->Params.Quat), RotationMatrix);
			}

			RotationMatrix = mm::Mat44::Mul(mm::Mat44::RollPitchYaw(ParentParticle->Params.Rotation), RotationMatrix);

			if (ParentParticle->Ext->Emitter->BinArg->FollowRotationType == ptlib::bin::FollowType_Parent)
			{
				RotationMatrix = mm::Mat44::Mul(RotationMatrix, ParentParticle->Ext->Emitter->Caster->AxisMatrix);
			}

			mm::Mat44::SetRotationInline(FollowMatrix, RotationMatrix);
		}
		else if (BinArg->StartAxisType == ptlib::bin::AxisType_Camera)
		{
			mm::Mat44::SetRotationInline(FollowMatrix, CameraParams.InvViewMatrix);
		}
	}
	else
	{
		mm::Mat44::SetRotationInline(FollowMatrix, mm::Mat44::Identity);
	}

	if (BinArg->FollowScaleType == ptlib::bin::FollowType_Parent)
	{
		mm::Mat44::ScaleInline(FollowMatrix, Caster->Scale);
	}

	return FollowMatrix;
}

void ptlib::Emitter::CalcRange(mm::Vec3& OutOffset, const mm::Vec3 InSize, ptlib::bin::RangeType InType, float InSpread)
{
	mm::Vec3 Size = mm::Vec3::Max(InSize, mm::Vec3::Zero);

	switch (InType)
	{
		case ptlib::bin::RangeType_Box:
		{
			if (InSpread > 0.0f)
			{
				uint16 Random = (6 * (ptlib::Rand(RandSeed) & UINT16_MAX)) >> 16;
				bool bInvert = Random & 0x1;
				uint8 Axis = (Random >> 1) & 0x3;
				float Distance = 1.0f - ((1.0f - InSpread) * ptlib::RandUnit(RandSeed));

				switch (Axis)
				{
					case 0:
					{
						OutOffset.X = Size.X * Distance * 0.5f;
						OutOffset.Y = Size.Y * ptlib::RandUnitBallHalf(RandSeed);
						OutOffset.Z = Size.Z * ptlib::RandUnitBallHalf(RandSeed);

						break;
					}
					case 1:
					{
						OutOffset.X = Size.X * ptlib::RandUnitBallHalf(RandSeed);
						OutOffset.Y = Size.Y * Distance * 0.5f;
						OutOffset.Z = Size.Z * ptlib::RandUnitBallHalf(RandSeed);

						break;
					}
					case 2:
					{
						OutOffset.X = Size.X * ptlib::RandUnitBallHalf(RandSeed);
						OutOffset.Y = Size.Y * ptlib::RandUnitBallHalf(RandSeed);
						OutOffset.Z = Size.Z * Distance * 0.5f;

						break;
					}
				}

				if (bInvert)
				{
					OutOffset = -OutOffset;
				}
			}
			else
			{
				OutOffset.X = Size.X * ptlib::RandUnitBallHalf(RandSeed);
				OutOffset.Y = Size.Y * ptlib::RandUnitBallHalf(RandSeed);
				OutOffset.Z = Size.Z * ptlib::RandUnitBallHalf(RandSeed);
			}

			break;
		};
		case ptlib::bin::RangeType_Torus:
		{
			float Pitch = ptlib::RandUnit(RandSeed) * MM_PI2;
			float SinPitch;
			float CosPitch;

			mm::Math::SinCos(Pitch, SinPitch, CosPitch);

			float Distance = mm::Math::Sqrt(1.0f - ((1.0f - (InSpread * InSpread)) * ptlib::RandUnit(RandSeed)));
			float Yaw = ptlib::RandUnit(RandSeed) * MM_PI2;
			float SinYaw;
			float CosYaw;

			mm::Math::SinCos(Yaw, SinYaw, CosYaw);

			OutOffset.X = (Size.X + Distance * (Size.Y * CosPitch)) * CosYaw;
			OutOffset.Y = Distance * (Size.Y * SinPitch);
			OutOffset.Z = (Size.Z + Distance * (Size.Y * CosPitch)) * SinYaw;

			break;
		};
		case ptlib::bin::RangeType_Cylinder:
		{
			float Yaw = ptlib::RandUnit(RandSeed) * MM_PI2;
			float Distance = mm::Math::Sqrt(1.0f - ((1.0f - (InSpread * InSpread)) * ptlib::RandUnit(RandSeed)));

			OutOffset.X = Size.X * Distance * cosf(Yaw);
			OutOffset.Y = Size.Y * ptlib::RandUnitBallHalf(RandSeed);
			OutOffset.Z = Size.Z * Distance * sinf(Yaw);

			break;
		};
		case ptlib::bin::RangeType_Circle:
		{
			if (InSpread > 0.0f)
			{
				float Yaw = ptlib::RandUnit(RandSeed) * MM_PI2;
				float SinYaw;
				float CosYaw;

				mm::Math::SinCos(Yaw, SinYaw, CosYaw);

				OutOffset.X = Size.X * CosYaw;
				OutOffset.Y = 0.0f;
				OutOffset.Z = Size.Z * SinYaw;
			}
			else
			{
				mm::Vec3 Ref = Size * Size;

				Ref.X = mm::Math::RcpSafe(Ref.X);
				Ref.Y = 0.0f;
				Ref.Z = mm::Math::RcpSafe(Ref.Z);

				do
				{
					OutOffset.X = Size.X * ptlib::RandUnitBall(RandSeed);
					OutOffset.Y = 0.0f;
					OutOffset.Z = Size.Z * ptlib::RandUnitBall(RandSeed);
				}
				while (mm::Vec3::Dot(Ref, OutOffset * OutOffset) >= 1.0f);
			}

			break;
		};
		case ptlib::bin::RangeType_Sphere:
		case ptlib::bin::RangeType_HalfSphere:
		{
			if (InSpread > 0.0f)
			{
				float Pitch = ptlib::RandUnit(RandSeed) * MM_PI2;
				float SinPitch;
				float CosPitch;

				mm::Math::SinCos(Pitch, SinPitch, CosPitch);

				float Yaw = ptlib::RandUnit(RandSeed) * MM_PI2;
				float SinYaw;
				float CosYaw;

				mm::Math::SinCos(Yaw, SinYaw, CosYaw);

				float Distance = mm::Math::Pow(1.0f - ((1.0f - (InSpread * InSpread * InSpread)) * ptlib::RandUnit(RandSeed)), 1.0f / 3.0f);

				OutOffset.X = Size.X * Distance * CosPitch * CosYaw;
				OutOffset.Y = Size.Y * Distance * SinPitch;
				OutOffset.Z = Size.Z * Distance * CosPitch * SinYaw;
			}
			else
			{
				mm::Vec3 Ref = Size * Size;

				Ref.X = mm::Math::RcpSafe(Ref.X);
				Ref.Y = mm::Math::RcpSafe(Ref.Y);
				Ref.Z = mm::Math::RcpSafe(Ref.Z);

				do
				{
					OutOffset.X = Size.X * ptlib::RandUnitBall(RandSeed);
					OutOffset.Y = Size.Y * ptlib::RandUnitBall(RandSeed);
					OutOffset.Z = Size.Z * ptlib::RandUnitBall(RandSeed);
				}
				while (mm::Vec3::Dot(Ref, OutOffset * OutOffset) >= 1.0f);
			}

			if (InType == ptlib::bin::RangeType_HalfSphere)
			{
				OutOffset.Y = mm::Math::Abs(OutOffset.Y);
			}

			break;
		};
	}
}

bool ptlib::Emitter::CheckBeginEnd(ptlib::Particle* InParticle, uint16 InBegin, uint16 InEnd, ptlib::bin::TimeType InTimeType)
{
	uint32 Time;

	if (InTimeType == ptlib::bin::TimeType_Particle)
	{
		Time = InParticle->Params.AnimationTime * InParticle->Params.AnimationSpeed;
	}
	else
	{
		Time = AnimationTime;
	}

	if (InBegin and Time < InBegin)
	{
		return false;
	}

	if (InEnd and Time > InEnd)
	{
		return false;
	}

	return true;
}

float ptlib::Emitter::CheckBeginEndFade(ptlib::Particle* InParticle, uint16 InBegin, uint16 InEnd, uint16 InFadeIn, uint16 InFadeOut, ptlib::bin::TimeType InTimeType)
{
	uint32 Time;

	if (InTimeType == ptlib::bin::TimeType_Particle)
	{
		Time = InParticle->Params.AnimationTime * InParticle->Params.AnimationSpeed;
	}
	else
	{
		Time = AnimationTime;
	}

	if (InBegin and Time < InBegin)
	{
		return 0.0f;
	}

	if (InEnd and Time > InEnd)
	{
		return 0.0f;
	}

	if (InFadeIn and (Time - InBegin) < InFadeIn)
	{
		return mm::Math::FDiv(Time - InBegin, InFadeIn);
	}

	if (InFadeOut and (InEnd - Time) < InFadeOut)
	{
		return mm::Math::FDiv(InEnd - Time, InFadeOut);
	}

	return 1.0f;
}

float ptlib::Emitter::CheckGround(const mm::Vec3& InPosition, float InRange, mm::Vec2* OutRotation)
{
	mm::Vec3 GroundPosition;
	mm::Vec3 GroundNormal;

	if (ptlib::ParticleManager::Get().TestLineGround(GroundPosition, GroundNormal, InPosition, InPosition - mm::Vec3(0.0f, InRange, 0.0f)))
	{
		if (OutRotation)
		{
			OutRotation->X = mm::Math::ATan2(mm::Vec3::LengthXZ(GroundNormal), GroundNormal.Y);
			OutRotation->Y = mm::Math::ATan2(GroundNormal.X, GroundNormal.Z);
		}

		return GroundPosition.Y;
	}
	else
	{
		return -80.0f;
	}
}

void ptlib::Emitter::CheckGroundColor(const mm::Vec3& InPosition)
{
	mm::Col4 GroundColor;

	if (ptlib::ParticleManager::Get().TestLineGroundColor(GroundColor, InPosition, InPosition - mm::Vec3(0.0f, 10.0f, 0.0f)))
	{
		Params.Color = GroundColor;
	}
}

bool ptlib::Emitter::CheckOcclusionQuery()
{
	ml::DrMdoQuery* Query = nullptr;

	if (IsValidParentParticle())
	{
		Query = ParentParticle->Ext->Emitter->OcclusionQuery;

		if (not Query)
		{
			return true;
		}
	}
	else
	{
		if (not OcclusionQuery)
		{
			return true;
		}

		mm::Vec3 QueryPosition = mm::Mat44::GetTranslation(Caster->AxisMatrix);

		QueryPosition += BinArg->StartPosition;

		OcclusionQuery->SetParams(QueryPosition, OcclusionQueryRadius);

		Query = OcclusionQuery;
	}

	if (Query->IsRender())
	{
		return true;
	}

	return AnimationTime < 60.0f;
}

ptlib::Particle* ptlib::Emitter::GetTrailPropertyParticle() const
{
	for (ptlib::Particle* Particle : Particles)
	{
		if (Particle->Params.Life > 100)
		{
			return Particle;
		}
	}

	return nullptr;
}

void* ptlib::Emitter::LockStream()
{
	return RenderStream->Lock();
}

void ptlib::Emitter::UnlockStream(uint32 InCount)
{
	RenderStream->Unlock(InCount);
}

const ptlib::bin::EmitterArg* ptlib::Emitter::GetBinArg() const
{
	return BinArg;
}

const char* ptlib::Emitter::GetName() const
{
	return mm::PtrCast<char>(BinArg->DataStart);
}

float ptlib::Emitter::GetEmitterFade() const
{
	if (not FadeDuration)
	{
		return 1.0f;
	}

	return mm::Math::FDiv(FadeCounter, FadeDuration);
}

float ptlib::Emitter::GetEmitterScale() const
{
	float Scale = Params.Scale;

	if (Caster and Caster->Callback)
	{
		Scale *= Caster->Scale;
	}

	return Scale;
}

float ptlib::Emitter::GetEmitterSpeed() const
{
	return Params.Speed * ptlib::EmitterManager::Get().GetCategorySpeed(Params.Category);
}

float ptlib::Emitter::GetFadeInStart() const
{
	if (Params.FadeInStart >= 0.0f)
	{
		return Params.FadeInStart;
	}
	else
	{
		return BinArg->FadeInStart;
	}
}

float ptlib::Emitter::GetFadeInEnd() const
{
	if (Params.FadeInEnd >= 0.0f)
	{
		return Params.FadeInEnd;
	}
	else
	{
		return BinArg->FadeInEnd;
	}
}

float ptlib::Emitter::GetFadeOutStart() const
{
	if (Params.FadeOutStart >= 0.0f)
	{
		return Params.FadeOutStart;
	}
	else
	{
		return BinArg->FadeOutStart;
	}
}

float ptlib::Emitter::GetFadeOutEnd() const
{
	if (Params.FadeOutEnd >= 0.0f)
	{
		return Params.FadeOutEnd;
	}
	else
	{
		return BinArg->FadeOutEnd;
	}
}

bool ptlib::Emitter::IsValidParentParticle() const
{
	if (ParentParticle and ParentParticle->Ext->Emitter and ParentParticle->Id == ParentParticleId)
	{
		return true;
	}

	return false;
}

bool ptlib::Emitter::IsRenderCheck() const
{
	if (not OcclusionQuery)
	{
		return true;
	}

	if (OcclusionQuery->IsRender())
	{
		return true;
	}

	return AnimationTime < 60.0f;
}

bool ptlib::Emitter::IsDisp() const
{
	return Params.bDisp and Params.Color.A > 0.0f;
}

float* ptlib::Emitter::GetAnimStartPosition(uint16 InOffset) const
{
	if (not InOffset)
	{
		return nullptr;
	}

	return mm::PtrCast<float>(&BinArg->DataStart[InOffset]);
}

float* ptlib::Emitter::GetAnimLoopPosition(uint16 InOffset, uint32 InValueCount) const
{
	if (not InOffset)
	{
		return nullptr;
	}

	float* CursorPos = mm::PtrCast<float>(&BinArg->DataStart[InOffset]);
	float LoopTime = -1.0f;
	float Time = CursorPos[0];

	while (Time >= 0.0f)
	{
		float NextTime = CursorPos[InValueCount + 1];

		if (NextTime < 0.0f)
		{
			LoopTime = Time + NextTime;

			break;
		}

		CursorPos += InValueCount + 1;
		Time = CursorPos[0];
	}

	if (LoopTime < 0.0f)
	{
		return nullptr;
	}

	CursorPos = mm::PtrCast<float>(&BinArg->DataStart[InOffset]);
	Time = CursorPos[0];

	while (Time >= 0.0f)
	{
		float NextTime = CursorPos[InValueCount + 1];

		if (LoopTime >= Time and LoopTime < NextTime)
		{
			return CursorPos;
		}

		CursorPos += InValueCount + 1;
		Time = CursorPos[0];
	}

	return nullptr;
}

ptlib::AnimKeyFrame ptlib::Emitter::GetAnimKeyFrame(uint16 InOffset, uint32 InValueCount, float InTime, int16& InOutLoopTime, ptlib::AnimRandomStream* InRandomStream, const float*& InOutCursorPos, const float* InLoopPos)
{
	ptlib::AnimKeyFrame KeyFrame;

	if (not InOutCursorPos)
	{
		KeyFrame.Alpha = 0.0f;
		KeyFrame.StartPtr = nullptr;
		KeyFrame.EndPtr = nullptr;

		return KeyFrame;
	}

	int16 PrevLoopTime = InOutLoopTime;
	float AnimTime = InOutLoopTime + InTime;

	if (AnimTime < 0.0f)
	{
		AnimTime += ptlib::ANIM_TIME_MAX_HALF;
		PrevLoopTime += ptlib::ANIM_TIME_MAX_HALF;
		InOutLoopTime = PrevLoopTime;
	}

	if (AnimTime >= 0.0f and AnimTime < 1.0f)
	{
		AnimTime = 1.0f;
	}

	const float* StartPos = mm::PtrCast<float>(&BinArg->DataStart[InOffset]);
	const float* CursorPos = InOutCursorPos;
	bool bLoop = false;
	const float* KeyFrameStartPos = nullptr;
	const float* KeyFrameEndPos = nullptr;

L_LOOP:
	float Time = CursorPos[0];

	while (Time >= 0.0f)
	{
		KeyFrameStartPos = CursorPos;
		KeyFrameEndPos = CursorPos + InValueCount + 1;

		float NextTime = CursorPos[InValueCount + 1];

		if (AnimTime >= Time and AnimTime < NextTime)
		{
			break;
		}

		if (NextTime < 0.0f)
		{
			if (Time + NextTime > 0.0f)
			{
				InOutLoopTime += mm::Math::Trunc(NextTime);
				CursorPos = InLoopPos ? InLoopPos : StartPos;
				KeyFrameEndPos = CursorPos;
				AnimTime += NextTime;
				bLoop = true;

				goto L_LOOP;
			}
			else
			{
				break;
			}
		}

		CursorPos += InValueCount + 1;
		Time = CursorPos[0];
	}

	InOutCursorPos = KeyFrameStartPos;

	if (InRandomStream and bLoop)
	{
		InRandomStream->StartTime = mm::Math::Trunc(*KeyFrameStartPos);
		InRandomStream->StartRandSeed = InRandomStream->EndRandSeed;
	}

	KeyFrame.StartPtr = KeyFrameStartPos + 1;

	if (*KeyFrameEndPos >= 0.0f)
	{
		KeyFrame.EndPtr = KeyFrameEndPos + 1;
		KeyFrame.Alpha = mm::Math::Alpha(AnimTime, *KeyFrameStartPos, *KeyFrameEndPos);
	}
	else
	{
		KeyFrame.EndPtr = KeyFrame.StartPtr;
		KeyFrame.Alpha = 0.0f;
	}

	return KeyFrame;
}
