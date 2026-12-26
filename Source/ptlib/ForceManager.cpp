#include "ForceManager.h"

#include "Emitter.h"
#include "ParticleManager.h"

#include "idcoli/Query.h"

static constexpr float FORCE_DECAY_RATE = 0.05f;

void ptlib::ForceManager::Create()
{
	mm::New<ptlib::ForceManager>(MM_TAG_ALLOC(ptlib::Mem_System));
}

void ptlib::ForceManager::Destroy()
{
	mm::Delete(ptlib::Mem_System, This);
}

ptlib::ForceManager::~ForceManager()
{
	for (ptlib::Force* Force : Forces)
	{
		mm::Delete(ptlib::Mem_System, Force);
	}
}

void ptlib::ForceManager::Update(float InDeltaFrame)
{
	for (auto Iter = Forces.Iter(); Iter; ++Iter)
	{
		ptlib::Force* Force = *Iter;

		float PrevElapsedFrame = Force->ElapsedFrame;

		Force->ElapsedFrame += PrevElapsedFrame == 0.0f ? 1.0f : InDeltaFrame;
		Force->bNewFrame = mm::Math::Trunc(PrevElapsedFrame) != mm::Math::Trunc(Force->ElapsedFrame);

		if (Force->Params.Duration != -1 and Force->ElapsedFrame >= Force->Params.Duration)
		{
			Iter.RemoveCurrent();

			mm::Delete(ptlib::Mem_System, Force);
		}
	}
}

void ptlib::ForceManager::MoveForce(ptlib::Particle* InParticle, float InDeltaFrame)
{
	ptlib::ParticleExt* Ext = InParticle->Ext;
	ptlib::Emitter* Emitter = Ext->Emitter;

	if (not Emitter)
	{
		return;
	}

	ptlib::ParticleParams& ParticleParams = InParticle->Params;

	float DecayAlpha = mm::Math::RateAlpha(FORCE_DECAY_RATE, InDeltaFrame);

	ParticleParams.Force *= 1.0f - DecayAlpha;

	const ptlib::bin::EmitterArg* BinArg = Emitter->GetBinArg();

	for (const ptlib::Force* Force : Forces)
	{
		const ptlib::AddForceParam& Params = Force->Params;

		if (not Force->bNewFrame or Params.Delay > Force->ElapsedFrame or (BinArg and BinArg->FollowPositionType != ptlib::bin::FollowType_None))
		{
			continue;
		}

		if (Params.Type == ptlib::ForceType_Radial)
		{
			mm::Vec3 Direction = ParticleParams.Position - Params.Position;

			if (mm::Vec3::LengthSqr(Direction) < mm::Math::Sqr(Params.Range))
			{
				Ext->Wind = mm::Vec3::Zero;

				ParticleParams.Force += mm::Vec3::Normalize(Direction) * Params.Force;
			}
		}
		else if (Params.Type == ptlib::ForceType_Directional)
		{
			ParticleParams.Force += Params.Force;
		}
	}

	for (const ptlib::Force* Force : Forces)
	{
		const ptlib::AddForceParam& Params = Force->Params;

		if (not Force->bNewFrame or Params.Delay > Force->ElapsedFrame or (BinArg and BinArg->FollowPositionType != ptlib::bin::FollowType_None))
		{
			continue;
		}

		switch (Params.Type)
		{
			case ptlib::ForceType_Sphere:
			{
				mm::Vec3 Direction = ParticleParams.Position - Params.Position;

				if (mm::Vec3::LengthSqr(Direction) < mm::Math::Sqr(Params.Range))
				{
					mm::Vec3 Position = Params.Position;

					if (not mm::Vec3::IsNearlyZero(Direction))
					{
						Position += mm::Vec3::Normalize(Direction) * Params.Range;
					}

					ParticleParams.Force = Position - ParticleParams.Position;
				}

				break;
			}
			case ptlib::ForceType_Cylinder:
			{
				mm::Vec3 Direction = ParticleParams.Position - Params.Position;

				Direction.Y = 0.0f;

				if (mm::Vec3::LengthSqr(Direction) < mm::Math::Sqr(Params.Range))
				{
					mm::Vec3 Position = Params.Position;

					if (not mm::Vec3::IsNearlyZero(Direction))
					{
						Position += mm::Vec3::Normalize(Direction) * Params.Range;
					}

					ParticleParams.Force = (Position - ParticleParams.Position) * 0.5f;
					ParticleParams.Force.Y = -0.0f;
				}

				break;
			}
			case ptlib::ForceType_Ground:
			case ptlib::ForceType_Object:
			{
				if (ptlib::ParticleManager::Get().IsCollisionDisabled())
				{
					break;
				}

				mm::Vec3 Direction = mm::Vec3::Normalize(ParticleParams.Position - ParticleParams.PrevPosition);
				mm::Vec3 End = ParticleParams.Position + Direction * 0.2f;
				mm::Vec3 Position;
				mm::Vec3 Normal;
				bool bHit;

				if (Params.Type == ptlib::ForceType_Ground)
				{
					bHit = ptlib::ParticleManager::Get().TestLineGround(Position, Normal, ParticleParams.Position, End);
				}
				else
				{
					idcoli::Query Query;

					Query.SetTestResultOne();
					Query.SetTestGrand(false);
					Query.SetTestChar(true);

					bHit = Query.TestLine(ParticleParams.Position, End);

					if (bHit)
					{
						Position = Query.GetHit().Position;
						Normal = Query.GetHit().Normal;
					}
				}

				if (bHit)
				{
					Ext->Wind = mm::Vec3::Zero;
					ParticleParams.Position = Position;
					ParticleParams.Force += Normal * Params.Force;
				}

				break;
			}
		}
	}

	ParticleParams.Position += ParticleParams.Force * Emitter->GetEmitterScale() * (DecayAlpha / FORCE_DECAY_RATE);
}

void ptlib::ForceManager::AddForce(const ptlib::AddForceParam& InParams)
{
	ptlib::Force* Force = mm::New<ptlib::Force>(MM_TAG_ALLOC(ptlib::Mem_System));

	Force->Params = InParams;

	if (Force->Params.Duration != -1)
	{
		Force->Params.Duration++;
	}

	Forces.Add(Force);
}

bool ptlib::ForceManager::IsActive() const
{
	return not Forces.IsEmpty();
}
