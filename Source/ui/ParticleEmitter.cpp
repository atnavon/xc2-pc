#include "ParticleEmitter.h"

ui::ParticleEmitter::ParticleEmitter(const ui::ParticleEmitterParams& InParams)
{
	Params = InParams;
	EmitDuration = InParams.Duration;
	EmitFrequency = 1.0f / InParams.EmitCount;
	Acceleration = mm::Vec2(InParams.AccelerationX, -InParams.AccelerationY) / 900.0f;

	Particles.Initialize(ui::Mem_Proc, GetParticleMax());
}

static float ParticleRand(float InVariation)
{
	return mm::ThreadRand::Float(-InVariation, InVariation);
}

static float ParticleRand(float(&InVariation)[2])
{
	return InVariation[0] + ParticleRand(InVariation[1]);
}

void ui::ParticleEmitter::Update(float InDeltaTime)
{
	float DeltaFrame = ml::TimeToFrame(InDeltaTime);

	for (auto Iter = Particles.Iter(); Iter; ++Iter)
	{
		ui::Particle& Particle = *Iter;

		Particle.ElapsedTime += InDeltaTime;

		if (Particle.ElapsedTime >= Particle.Life)
		{
			Iter.RemoveCurrent();

			continue;
		}

		Particle.Velocity += Acceleration * DeltaFrame;

		if (not mm::Vec2::IsNearlyEqual(Particle.Position, Position))
		{
			mm::Vec2 EmitterToParticleDir = mm::Vec2::Normalize(Particle.Position - Position);

			Particle.Velocity += mm::Vec2(Particle.LinearImpulse) * EmitterToParticleDir * DeltaFrame;
			Particle.Velocity += mm::Vec2(Particle.AngularImpulse) * mm::Vec2(EmitterToParticleDir.Y, -EmitterToParticleDir.X) * DeltaFrame;
		}

		Particle.Position += Particle.Velocity * DeltaFrame;
	}

	if (not bActive)
	{
		return;
	}

	EmitTime += InDeltaTime;

	if (EmitDuration == -1.0f)
	{
		if (EmitCount > 10000 and EmitTime > (EmitFrequency * 10000.0f))
		{
			EmitTime -= EmitFrequency * 10000.0f;
			EmitCount = 0;
		}
	}
	else if (EmitTime > EmitDuration)
	{
		EmitTime = EmitDuration;
	}

	uint32 ParticleCount = mm::Math::Trunc((EmitTime - (EmitCount * EmitFrequency)) / EmitFrequency);

	EmitCount += ParticleCount;

	ParticleCount = mm::Math::Min(ParticleCount, Particles.GetCapacity() - Particles.GetSize());

	for (uint32 i = 0; i < ParticleCount; ++i)
	{
		ui::Particle& Particle = Particles.Add();

		Particle.ElapsedTime = 0.0f;
		Particle.Life = ParticleRand(Params.Life);

		mm::Vec2 Distance = mm::Vec2(ParticleRand(Params.EmitSpreadX), ParticleRand(Params.EmitSpreadY));

		if (Rotation != 0.0f)
		{
			Distance = mm::Vec2::RotateCCW(Distance, Rotation);
		}

		Particle.Position = Position + Distance;

		float EmitAngle = mm::Math::DegToRad(ParticleRand(Params.EmitAngle));
		float EmitSpeed = ParticleRand(Params.EmitSpeed) / 30.0f;

		Particle.Velocity = mm::Vec2::RotateCCW(mm::Vec2(EmitSpeed, 0.0f), EmitAngle);
		Particle.LinearImpulse = ParticleRand(Params.LinearImpulse);
		Particle.AngularImpulse = ParticleRand(Params.AngularImpulse);
		Particle.StartRotation = ParticleRand(Params.StartRotation);
		Particle.EndRotation = ParticleRand(Params.EndRotation);
		Particle.StartScale = ParticleRand(Params.StartScale);
		Particle.EndScale = ParticleRand(Params.EndScale);
		Particle.StartColor.R = mm::Math::Sat(ParticleRand(Params.StartRed));
		Particle.StartColor.G = mm::Math::Sat(ParticleRand(Params.StartGreen));
		Particle.StartColor.B = mm::Math::Sat(ParticleRand(Params.StartBlue));
		Particle.StartColor.A = mm::Math::Sat(ParticleRand(Params.StartAlpha));
		Particle.EndColor.R = mm::Math::Sat(ParticleRand(Params.EndRed));
		Particle.EndColor.G = mm::Math::Sat(ParticleRand(Params.EndGreen));
		Particle.EndColor.B = mm::Math::Sat(ParticleRand(Params.EndBlue));
		Particle.EndColor.A = mm::Math::Sat(ParticleRand(Params.EndAlpha));
	}
}

void ui::ParticleEmitter::SetPosition(const mm::Vec2i16& InPosition)
{
	Position.X = InPosition.X;
	Position.Y = InPosition.Y;
}

void ui::ParticleEmitter::SetRotation(float InRotation)
{
	Rotation = InRotation;
}

void ui::ParticleEmitter::SetActive(bool bInActive)
{
	bActive = bInActive;
}

uint32 ui::ParticleEmitter::GetParticleMax() const
{
	return mm::Math::Trunc((Params.Life[0] + Params.Life[1]) * Params.EmitCount);
}

uint32 ui::ParticleEmitter::GetParticleCount() const
{
	return Particles.GetSize();
}

const ui::Particle& ui::ParticleEmitter::GetParticle(uint32 InIndex) const
{
	return Particles[InIndex];
}

bool ui::ParticleEmitter::IsActive() const
{
	return bActive;
}
