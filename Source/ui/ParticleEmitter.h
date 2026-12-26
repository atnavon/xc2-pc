#pragma once

#include "ui.h"

#include "mm/IntrusiveList.h"
#include "mm/Vector.h"

MM_NAMESPACE(ui)

struct ParticleEmitterParams
{
	float StartScale[2];
	float EndScale[2];
	float StartRotation[2];
	float EndRotation[2];
	float StartRed[2];
	float EndRed[2];
	float StartGreen[2];
	float EndGreen[2];
	float StartBlue[2];
	float EndBlue[2];
	float StartAlpha[2];
	float EndAlpha[2];
	float Duration;
	float Life[2];
	float EmitCount;
	float EmitAngle[2];
	float EmitSpeed[2];
	float EmitSpreadX;
	float EmitSpreadY;
	float AccelerationX;
	float AccelerationY;
	float LinearImpulse[2];
	float AngularImpulse[2];
};

struct Particle
{
	float ElapsedTime;
	float Life;
	mm::Vec2 Position;
	mm::Vec2 Velocity;
	float LinearImpulse;
	float AngularImpulse;
	float StartRotation;
	float EndRotation;
	float StartScale;
	float EndScale;
	mm::Col4 StartColor;
	mm::Col4 EndColor;
};

class ParticleEmitter : public mm::NoCopy
{
public:
	explicit ParticleEmitter(const ui::ParticleEmitterParams& InParams);
	void Update(float InDeltaTime);
	void SetPosition(const mm::Vec2i16& InPosition);
	void SetRotation(float InRotation);
	void SetActive(bool bInActive);
	uint32 GetParticleMax() const;
	uint32 GetParticleCount() const;
	const ui::Particle& GetParticle(uint32 InIndex) const;
	bool IsActive() const;

private:
	MM_INTRUSIVE_LIST_OBJ(ui::ParticleEmitter);
	mm::Vec2 Position = mm::Vec2::Zero;
	float Rotation = 0.0f;
	mm::Vec2 Acceleration = mm::Vec2::Zero;
	float EmitFrequency = 0.0f;
	float EmitDuration = 0.0f;
	float EmitTime = 0.0f;
	uint32 EmitCount = 0;
	bool bActive = false;
	mm::Vector<ui::Particle> Particles;
	ui::ParticleEmitterParams Params;
};

MM_NAMESPACE_END()
