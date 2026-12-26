#include "ShapeParticle.h"

#include "ObjAcc.h"
#include "ParticleEmitter.h"
#include "ParticleManager.h"

ui::ShapeParticle::ShapeParticle(const void* InBinData, const mm::Vec2i16 InPixelSize)
{
	PixelSize = InPixelSize;
	Emitter = ui::ParticleManager::Get().CreateEmitter(InBinData);

	uint32 ParticleMax = Emitter->GetParticleMax();

	SetupBuffers(ParticleMax * 4, ParticleMax * 6);

	for (uint32 i = 0; i < ParticleMax; ++i)
	{
		uint32 BaseIndex = i * 6;
		uint32 BaseVertex = i * 4;

		Indices[BaseIndex + 0] = BaseVertex + 0;
		Indices[BaseIndex + 1] = BaseVertex + 1;
		Indices[BaseIndex + 2] = BaseVertex + 2;
		Indices[BaseIndex + 3] = BaseVertex + 1;
		Indices[BaseIndex + 4] = BaseVertex + 2;
		Indices[BaseIndex + 5] = BaseVertex + 3;
	}

	bIndicesDirty = true;
}

ui::ShapeParticle::~ShapeParticle()
{
	ui::ParticleManager::Get().RemoveEmitter(Emitter);
}

void ui::ShapeParticle::Update(ui::ObjHandle InObjHandle)
{
	ui::ObjAcc ObjAcc(InObjHandle);

	mm::Vec2i16 EmitterPosition = ObjAcc.GetPositionCenter() * 2;

	Emitter->SetPosition(EmitterPosition);
	Emitter->SetRotation(ObjAcc.GetRotation());

	uint32 ParticleCount = Emitter->GetParticleCount();

	mm::Vec2 BasePosition(EmitterPosition.X, EmitterPosition.Y);
	mm::Vec2 BaseScale(PixelSize.X, PixelSize.Y);

	for (uint32 i = 0; i < ParticleCount; ++i)
	{
		const ui::Particle& Particle = Emitter->GetParticle(i);
		ui::ShapeVertex& Vertex0 = Vertices[(i * 4) + 0];
		ui::ShapeVertex& Vertex1 = Vertices[(i * 4) + 1];
		ui::ShapeVertex& Vertex2 = Vertices[(i * 4) + 2];
		ui::ShapeVertex& Vertex3 = Vertices[(i * 4) + 3];

		float Progress = Particle.ElapsedTime / Particle.Life;
		float Scale;

		if (Particle.EndScale == -1.0f)
		{
			Scale = Particle.StartScale;
		}
		else
		{
			Scale = mm::Math::Lerp(Particle.StartScale, Particle.EndScale, Progress) * 0.5f;
		}

		float Rotation = mm::Math::DegToRad(mm::Math::Lerp(Particle.StartRotation, Particle.EndRotation, Progress));

		Vertex0.Pos = (mm::Vec2::RotateCCW(Particle.Position + mm::Vec2(-Scale, -Scale), Rotation) - BasePosition) / BaseScale;
		Vertex1.Pos = (mm::Vec2::RotateCCW(Particle.Position + mm::Vec2(Scale, -Scale), Rotation) - BasePosition) / BaseScale;
		Vertex2.Pos = (mm::Vec2::RotateCCW(Particle.Position + mm::Vec2(-Scale, Scale), Rotation) - BasePosition) / BaseScale;
		Vertex3.Pos = (mm::Vec2::RotateCCW(Particle.Position + mm::Vec2(Scale, Scale), Rotation) - BasePosition) / BaseScale;

		Vertex0.UV = mm::Vec2(0.0f, 0.0f);
		Vertex1.UV = mm::Vec2(1.0f, 0.0f);
		Vertex2.UV = mm::Vec2(0.0f, 1.0f);
		Vertex3.UV = mm::Vec2(1.0f, 1.0f);

		uint32 Color = mm::Col4::RGBA(mm::Col4::Lerp(Particle.StartColor, Particle.EndColor, Progress));

		Vertex0.Color = Color;
		Vertex1.Color = Color;
		Vertex2.Color = Color;
		Vertex3.Color = Color;
	}

	if (ParticleCount)
	{
		bVerticesDirty = true;
	}

	SetDrawIndexCount(ParticleCount * 6);
}

void ui::ShapeParticle::SetActive(bool bInActive)
{
	Emitter->SetActive(bInActive);
}

bool ui::ShapeParticle::IsActive() const
{
	return Emitter->IsActive();
}
