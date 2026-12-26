#include "DrMdoParticleMesh.h"

#include "DrAPCache.h"
#include "DrCalcManager.h"
#include "DrCalcViewManager.h"
#include "DrManager.h"
#include "DrMdoGeometryData.h"
#include "DrPixelManager.h"
#include "DrShdDataManager.h"
#include "DrShdDataShader.h"
#include "DrShdDataStreamOutShader.h"
#include "DrShdManager.h"

#include "grlib/BufferWriter.h"
#include "grlib/ShaderProgram.h"
#include "grlib/State.h"
#include "grlib/VertexBuffer.h"

#include "mm/PackedBufferBuilder.h"

void ml::DrMdoParticleMesh::Reserve(mm::PackedBufferBuilder& InBuilder)
{
	InBuilder.Reserve<ml::DrMdoParticleMesh>();
}

ml::DrMdoParticleMesh* ml::DrMdoParticleMesh::Create(mm::PackedBufferBuilder& InBuilder)
{
	return InBuilder.Add<ml::DrMdoParticleMesh>();
}

ml::DrMdoParticleMesh::DrMdoParticleMesh()
{
}

ml::DrMdoParticleMesh::~DrMdoParticleMesh()
{
	mm::DeleteN(ml::DrManager::Get().GetWorkMem(), ParticleLifeTimes, ActiveParticleMax);
}

void ml::DrMdoParticleMesh::Initialize(const ml::DrMdoGeometryData* InGeometryData)
{
	MeshVertexBuffer = InGeometryData->GetParticleMeshVertexBuffer();
	MeshUniformBlock = InGeometryData->GetParticleMeshUniformBlock();
	VertexCount = MeshVertexBuffer->GetCount();
}

void ml::DrMdoParticleMesh::Update(const mm::Mat44& InWorldMatrix, float InSize, float InDeltaTime, float InAlpha)
{
	UpdateState(InWorldMatrix, InAlpha);

	if (Flags.Test(ml::DrMdoParticleMeshFlag_Render))
	{
		if (VertexCount)
		{
			UpdateCount(InDeltaTime);
			UpdateUniformBlock(InWorldMatrix, InSize, InDeltaTime, InAlpha);

			PrevWorldMatrix = InWorldMatrix;
		}
	}
}

void ml::DrMdoParticleMesh::UpdateState(const mm::Mat44& InWorldMatrix, float InAlpha)
{
	if (Flags.Test(ml::DrMdoParticleMeshFlag_PendingEnableEven + ml::DrDblNow))
	{
		Flags.Clear(ml::DrMdoParticleMeshFlag_PendingEnableEven + ml::DrDblNow);
		bEnable = true;
	}

	if (Flags.Test(ml::DrMdoParticleMeshFlag_PendingDisableEven + ml::DrDblNow))
	{
		Flags.Clear(ml::DrMdoParticleMeshFlag_PendingDisableEven + ml::DrDblNow);
		bEnable = false;
	}

	bool bStop = true;

	if (VertexCount)
	{
		if (bEnable and (Params.Alpha * InAlpha) > 0.01f)
		{
			Flags.Clear(ml::DrMdoParticleMeshFlag_Stopped);
			Flags.Clear(ml::DrMdoParticleMeshFlag_Stopping);
			Flags.Set(ml::DrMdoParticleMeshFlag_Render);
			bStop = false;
		}
	}
	else
	{
		bEnable = false;
	}

	if (bStop)
	{
		if (Flags.Test(ml::DrMdoParticleMeshFlag_Render))
		{
			Flags.Set(ml::DrMdoParticleMeshFlag_Stopping);

			if (Flags.Test(ml::DrMdoParticleMeshFlag_Stopped))
			{
				Flags.Clear(ml::DrMdoParticleMeshFlag_Render);
			}
		}
	}

	if (Flags.Test(ml::DrMdoParticleMeshFlag_Render))
	{
		if (not Flags.Test(ml::DrMdoParticleMeshFlag_Initialized))
		{
			ParticleBuffer.Initialize(ActiveParticleMax * PARTICLE_SIZE, grlib::BufferUsageFlag_Storage | grlib::BufferUsageFlag_Vertex, grlib::BufferAccessFlag_None);
			ParamUniformBlock.Initialize(PARAMS_UNIFORM_BLOCK_SIZE, grlib::BufferUsageFlag_Uniform, grlib::BufferAccessFlag_Write);
			ParticleLifeTimes = mm::NewN<float>(MM_TAG_ALLOC(ml::DrManager::Get().GetWorkMem()), ActiveParticleMax);
			PrevWorldMatrix = InWorldMatrix;

			Flags.Set(ml::DrMdoParticleMeshFlag_Initialized);
		}
	}
	else
	{
		if (Flags.Test(ml::DrMdoParticleMeshFlag_Initialized))
		{
			ParticleBuffer.Finalize();
			ParamUniformBlock.Finalize();

			mm::SafeDeleteN(ml::DrManager::Get().GetWorkMem(), ParticleLifeTimes, ActiveParticleMax);

			Flags.Clear(ml::DrMdoParticleMeshFlag_Initialized);
		}

		Flags.Clear(ml::DrMdoParticleMeshFlag_Render);
		Flags.Clear(ml::DrMdoParticleMeshFlag_Stopped);
		Flags.Clear(ml::DrMdoParticleMeshFlag_Stopping);
	}
}

void ml::DrMdoParticleMesh::UpdateCount(float InDeltaTime)
{
	if (not Flags.Test(ml::DrMdoParticleMeshFlag_Stopping))
	{
		EmitTime += InDeltaTime;
		FirstEmitParticleIndex = 0;
		EmitParticleCount = 0;

		if (EmitTime >= Params.EmitInterval)
		{
			EmitTime = mm::Math::Fmod(EmitTime, Params.EmitInterval);
			EmitParticleCount = mm::Math::Min(VertexCount, Params.EmitParticleMax);

			if (ActiveParticleCount + EmitParticleCount > ActiveParticleMax)
			{
				EmitParticleCount = ActiveParticleMax - ActiveParticleCount;
			}

			if (EmitParticleCount)
			{
				FirstEmitParticleIndex = (FirstActiveParticleIndex + ActiveParticleCount) % ActiveParticleMax;

				for (uint32 i = 0; i < EmitParticleCount; ++i)
				{
					uint32 ParticleIndex = (FirstEmitParticleIndex + i) % ActiveParticleMax;

					ParticleLifeTimes[ParticleIndex] = Params.ParticleLifeTime + InDeltaTime;
				}

				ActiveParticleCount = ActiveParticleCount + EmitParticleCount;
			}
		}
	}

	uint32 NewFirstActiveParticleIndex = 0;
	uint32 NewActiveParticleCount = 0;

	for (uint32 i = 0; i < ActiveParticleCount; ++i)
	{
		uint32 ParticleIndex = (FirstActiveParticleIndex + i) % ActiveParticleMax;

		ParticleLifeTimes[ParticleIndex] -= InDeltaTime;

		if (ParticleLifeTimes[ParticleIndex] > 0.0f)
		{
			NewActiveParticleCount++;

			if (NewActiveParticleCount == 1)
			{
				NewFirstActiveParticleIndex = ParticleIndex;
			}
		}
	}

	FirstActiveParticleIndex = NewFirstActiveParticleIndex;
	ActiveParticleCount = NewActiveParticleCount;

	if (Flags.Test(ml::DrMdoParticleMeshFlag_Stopping) and not ActiveParticleCount)
	{
		Flags.Set(ml::DrMdoParticleMeshFlag_Stopped);
	}
}

void ml::DrMdoParticleMesh::UpdateUniformBlock(const mm::Mat44& InWorldMatrix, float InSize, float InDeltaTime, float InAlpha)
{
	const ml::DrCalcViewManager& ViewManager = ml::DrManager::Get().GetCalcManager().GetViewManager();
	grlib::BufferWriter Writer(ParamUniformBlock.GetBuffer());

	DeltaFrame = ml::DrManager::Get().GetSpeed();

	Writer.Float(Params.ParticleSize * 0.002f);
	Writer.Float(0.5f);
	Writer.Float(Params.Alpha * InAlpha);
	Writer.Float(ViewManager.GetProjMatrix().F.Z);
	Writer.Mat34Transpose(InWorldMatrix);
	Writer.Mat34Transpose(ViewManager.GetInvViewMatrix());
	Writer.Mat34Transpose(PrevWorldMatrix);
	Writer.Mat34Transpose(ViewManager.GetPrevInvViewMatrix());

	if (EmitParticleCount)
	{
		Writer.UInt32(FirstEmitParticleIndex);
		Writer.UInt32(ActiveParticleMax);
	}
	else
	{
		Writer.UInt32(0);
		Writer.UInt32(0);
	}

	Writer.UInt32(0);
	Writer.UInt32(0);

	FadeValue += mm::Math::Ceil((255.0f / Params.ParticleLifeTime) * InDeltaTime * mm::Math::RcpSafe(DeltaFrame)) * DeltaFrame;

	int32 FadeStep = mm::Math::Trunc(FadeValue);

	FadeValue -= FadeStep;

	Writer.Vec4(0.0f, 0.0f, 0.0f, (FadeStep - 0.5f) / 255.0f);

	float MovementScale = InSize * 0.2f * 0.033333f;
	mm::Vec3 MoveVelocity = MoveVector * Params.MoveSpeed * MovementScale * InDeltaTime * 0.1f * DeltaFrame;
	mm::Vec3 EmitVelocity = EmitVector * Params.EmitSpeed * MovementScale * (1.0f - Params.EmitSpread) * PrevDeltaFrame;
	float EmitVelocityMax = (InSize / 100.0f) * PrevDeltaFrame;

	Writer.Vec4(MoveVelocity.X, MoveVelocity.Y, MoveVelocity.Z, mm::Math::Pow(Params.Damping, DeltaFrame) * DeltaFrame / PrevDeltaFrame);
	Writer.Vec4(Params.EmitInheritVelocityFactor * PrevDeltaFrame * mm::Math::RcpSafe(DeltaFrame), -EmitVelocityMax, EmitVelocityMax, 0.0f);
	Writer.Vec4(Params.Color.R, Params.Color.G, Params.Color.B, 1.0f);
	Writer.Vec4(EmitVelocity.X, EmitVelocity.Y, EmitVelocity.Z, Params.EmitSpeed * MovementScale * Params.EmitSpread * PrevDeltaFrame);

	ParamUniformBlock.Flush();
}

void ml::DrMdoParticleMesh::SetActive(bool bInActive, uint32 InActiveParticleMax)
{
	if (bInActive)
	{
		if (not bEnable)
		{
			ActiveParticleMax = InActiveParticleMax;
			Flags.Set(ml::DrMdoParticleMeshFlag_PendingEnableEven + ml::DrDblNext);
			Flags.Clear(ml::DrMdoParticleMeshFlag_PendingDisableEven + ml::DrDblNow);
		}
	}
	else
	{
		Flags.Set(ml::DrMdoParticleMeshFlag_PendingDisableEven + ml::DrDblNext);
		Flags.Clear(ml::DrMdoParticleMeshFlag_PendingEnableEven + ml::DrDblNow);
	}
}

void ml::DrMdoParticleMesh::SetParams(const ml::DrMdoParticleMeshParams& InParams)
{
	Params = InParams;
	Params.EmitSpread = mm::Math::Sat(Params.EmitSpread);
	Params.EmitInheritVelocityFactor = mm::Math::Sat(Params.EmitInheritVelocityFactor);
}

void ml::DrMdoParticleMesh::RenderStreamOut(bool bInMotion)
{
	if (not IsRender())
	{
		return;
	}

	GRL_DRAW_SCOPE("Particle mesh stream");

	ml::DrShdDataManager& ShaderDataManager = ml::DrManager::Get().GetShaderManager().GetDataManager();
	ml::DrShdDataStreamOutShader& StreamOutShader = ShaderDataManager.GetStreamOutShader(ml::DrShdDataStreamOutType_ParticleMesh);

	grlib::State::SetRasterizerDiscard(true);

	if (EmitParticleCount)
	{
		StreamOutShader.SetParticleMeshCalcMode(bInMotion ? 2 : 1);
		StreamOutShader.BindShader(0);

		if (bInMotion)
		{
			grlib::State::BarrierOrderPrimitives();

			ShaderDataManager.GetStreamOutBuffer(0)->BindStorageBuffer(1);
			ShaderDataManager.GetStreamOutBuffer(1)->BindStorageBuffer(2);
		}

		MeshUniformBlock->BindUniformBlock(StreamOutShader.GetParticleMeshDataUniformBlockLocation());
		ParamUniformBlock.BindUniformBlock(StreamOutShader.GetParticleMeshParamUniformBlockLocation());

		if (StreamOutParticleIndex + EmitParticleCount <= VertexCount)
		{
			ParticleBuffer.BindStorageBuffer(0);
			MeshVertexBuffer->BindVertexBuffer(0, StreamOutParticleIndex);

			ShaderDataManager.DrawPoints(EmitParticleCount);
		}
		else
		{
			ParticleBuffer.BindStorageBuffer(0);
			MeshVertexBuffer->BindVertexBuffer(0, StreamOutParticleIndex);

			ShaderDataManager.DrawPoints(VertexCount - StreamOutParticleIndex);

			ParticleBuffer.BindStorageBuffer(0);
			MeshVertexBuffer->BindVertexBuffer(0, 0);

			ShaderDataManager.DrawPoints(StreamOutParticleIndex + EmitParticleCount - VertexCount);
		}

		StreamOutParticleIndex = (StreamOutParticleIndex + EmitParticleCount) % VertexCount;
		FirstEmitParticleIndex = 0;
		EmitParticleCount = 0;

		grlib::State::BarrierOrderPrimitives();
	}

	if (ActiveParticleCount and DeltaFrame > 0.0f)
	{
		PrevDeltaFrame = DeltaFrame;

		StreamOutShader.SetParticleMeshCalcMode(3);
		StreamOutShader.BindShader(1);

		ParamUniformBlock.BindUniformBlock(StreamOutShader.GetParticleMeshParamUniformBlockLocation());

		if (FirstActiveParticleIndex + ActiveParticleCount <= ActiveParticleMax)
		{
			ParticleBuffer.BindStorageBuffer(0, FirstActiveParticleIndex * PARTICLE_SIZE, ActiveParticleCount * PARTICLE_SIZE);
			ParticleBuffer.BindVertexBuffer(0, FirstActiveParticleIndex * PARTICLE_SIZE, PARTICLE_SIZE);

			ShaderDataManager.DrawPoints(ActiveParticleCount);
		}
		else
		{
			ParticleBuffer.BindStorageBuffer(0, FirstActiveParticleIndex * PARTICLE_SIZE, (ActiveParticleMax - FirstActiveParticleIndex) * PARTICLE_SIZE);
			ParticleBuffer.BindVertexBuffer(0, FirstActiveParticleIndex * PARTICLE_SIZE, PARTICLE_SIZE);

			ShaderDataManager.DrawPoints(ActiveParticleMax - FirstActiveParticleIndex);

			ParticleBuffer.BindStorageBuffer(0);
			ParticleBuffer.BindVertexBuffer(0, 0, PARTICLE_SIZE);

			ShaderDataManager.DrawPoints(FirstActiveParticleIndex + ActiveParticleCount - ActiveParticleMax);
		}

		grlib::State::BarrierOrderPrimitives();
	}

	grlib::State::SetRasterizerDiscard(false);
}

void ml::DrMdoParticleMesh::RenderAlpha()
{
	if (not IsRender())
	{
		return;
	}

	GRL_DRAW_SCOPE("Particle mesh alpha");

	ml::DrAPCache& ApCache = ml::DrAPCache::Get();
	ml::DrShdDataManager& ShaderDataManager = ml::DrManager::Get().GetShaderManager().GetDataManager();
	ml::DrShdDataShader& PostShader = ShaderDataManager.GetPostShader(ml::DrShdDataPostType_mshVtxCol);

	ApCache.SetCull(ml::DrAPCull_None);
	ApCache.SetDepthStencil(ml::DrAPDepthTest_Less, ml::DrAPDepthWrite_Disabled, ml::DrAPStencilMode_Disabled, 0);
	ApCache.SetBlend(ml::DrAPBlend_AlphaAdd);

	ml::DrManager::Get().GetPixelManager().SetColorTargets(ml::DrPixelGBufferColorTargetFlag_HDR | ml::DrPixelGBufferColorTargetFlag_Bloom);

	ShaderDataManager.BindParticleMesh();

	PostShader.BindShader(0);

	uint32 StaticUniformBlockLocation = PostShader.GetActiveProgram()->GetUniformBlockLocation("U_Static");
	uint32 ParamUniformBlockLocation = PostShader.GetActiveProgram()->GetUniformBlockLocation("U_Pam");

	ml::DrManager::Get().GetCalcManager().GetViewManager().GetStaticUniformBlock()->BindUniformBlock(StaticUniformBlockLocation);

	ParamUniformBlock.BindUniformBlock(ParamUniformBlockLocation);

	if (FirstActiveParticleIndex + ActiveParticleCount <= ActiveParticleMax)
	{
		ParticleBuffer.BindVertexBufferInstanced(1, FirstActiveParticleIndex * PARTICLE_SIZE, PARTICLE_SIZE);

		ShaderDataManager.DrawParticleMesh(ActiveParticleCount);
	}
	else
	{
		ParticleBuffer.BindVertexBufferInstanced(1, FirstActiveParticleIndex * PARTICLE_SIZE, PARTICLE_SIZE);

		ShaderDataManager.DrawParticleMesh(ActiveParticleMax - FirstActiveParticleIndex);

		ParticleBuffer.BindVertexBufferInstanced(1, 0, PARTICLE_SIZE);

		ShaderDataManager.DrawParticleMesh(FirstActiveParticleIndex + ActiveParticleCount - ActiveParticleMax);
	}
}

bool ml::DrMdoParticleMesh::IsRender() const
{
	if (not Flags.Test(ml::DrMdoParticleMeshFlag_Render))
	{
		return false;
	}

	return ActiveParticleCount != 0;
}

const ml::DrMdoParticleMeshParams& ml::DrMdoParticleMesh::GetParams() const
{
	return Params;
}
