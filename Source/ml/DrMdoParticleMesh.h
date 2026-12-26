#pragma once

#include "ml.h"

#include "grlib/Buffer1.h"
#include "grlib/Buffer2.h"
#include "grlib/VertexBuffer.h"

MM_NAMESPACE(ml)

enum DrMdoParticleMeshFlag : uint8
{
	DrMdoParticleMeshFlag_Render,
	DrMdoParticleMeshFlag_Initialized,
	DrMdoParticleMeshFlag_Stopped,
	DrMdoParticleMeshFlag_Stopping,
	DrMdoParticleMeshFlag_PendingEnableEven,
	DrMdoParticleMeshFlag_PendingEnableOdd,
	DrMdoParticleMeshFlag_PendingDisableEven,
	DrMdoParticleMeshFlag_PendingDisableOdd,
	DrMdoParticleMeshFlag_COUNT,
};

MM_ENUM_BITMAP(DrMdoParticleMeshFlag, DrMdoParticleMeshFlags);

struct DrMdoParticleMeshParams
{
	float EmitInterval = 1.0f;
	float ParticleLifeTime = 60.0f;
	float EmitSpeed = 1.2f;
	float MoveSpeed = -0.05f;
	uint32 EmitParticleMax = 30;
	mm::Col3 Color = mm::Col3(0.18f, 0.12f, 0.09f);
	float Damping = 0.998f;
	float EmitSpread = 0.3f;
	float EmitInheritVelocityFactor = 0.6f;
	float ParticleSize = 1.0f;
	float Alpha = 1.0f;
};

class DrMdoParticleMesh : public mm::NoCopy
{
public:
	static void Reserve(mm::PackedBufferBuilder& InBuilder);
	static ml::DrMdoParticleMesh* Create(mm::PackedBufferBuilder& InBuilder);

	DrMdoParticleMesh();
	~DrMdoParticleMesh();
	void Initialize(const ml::DrMdoGeometryData* InGeometryData);
	void Update(const mm::Mat44& InWorldMatrix, float InSize, float InDeltaTime, float InAlpha);
	void UpdateState(const mm::Mat44& InWorldMatrix, float InAlpha);
	void UpdateCount(float InDeltaTime);
	void UpdateUniformBlock(const mm::Mat44& InWorldMatrix, float InSize, float InDeltaTime, float InAlpha);
	void SetActive(bool bInActive, uint32 InActiveParticleMax);
	void SetParams(const ml::DrMdoParticleMeshParams& InParams);
	void RenderStreamOut(bool bInMotion);
	void RenderAlpha();
	bool IsRender() const;
	const ml::DrMdoParticleMeshParams& GetParams() const;

private:
	static constexpr uint32 PARTICLE_SIZE = 32;
	static constexpr uint32 PARAMS_UNIFORM_BLOCK_SIZE = 304;

	grlib::VertexBuffer* MeshVertexBuffer = nullptr;
	grlib::Buffer1* MeshUniformBlock = nullptr;
	grlib::Buffer1 ParticleBuffer;
	grlib::Buffer2 ParamUniformBlock;
	ml::DrMdoParticleMeshFlags Flags;
	float* ParticleLifeTimes = nullptr;
	bool bEnable = false;
	uint32 VertexCount = 0;
	uint32 ActiveParticleMax = 40000;
	uint32 FirstActiveParticleIndex = 0;
	uint32 ActiveParticleCount = 0;
	uint32 FirstEmitParticleIndex = 0;
	uint32 EmitParticleCount = 0;
	uint32 StreamOutParticleIndex = 0;
	mm::Mat44 PrevWorldMatrix;
	mm::Vec3 EmitVector = mm::Vec3::UnitY;
	mm::Vec3 MoveVector = mm::Vec3::UnitY;
	float EmitTime = 0.0f;
	float DeltaFrame = 1.0f;
	float PrevDeltaFrame = 1.0f;
	float FadeValue = 0.0f;
	ml::DrMdoParticleMeshParams Params;
};

MM_NAMESPACE_END()
