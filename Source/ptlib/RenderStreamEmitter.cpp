#include "RenderStreamEmitter.h"

#include "RenderManager.h"

ptlib::RenderStreamEmitter::RenderStreamEmitter()
{
}

ptlib::RenderStreamEmitter::~RenderStreamEmitter()
{
}

void ptlib::RenderStreamEmitter::Initialize(uint32 InElementCount, bool bInSprite)
{
	VertexOffset = 0;
	VertexStride = InElementCount * sizeof(float);
	bSprite = bInSprite;

	if (not bInSprite)
	{
		VertexBuffer.Initialize(ptlib::STRIP_VERTEX_MAX * 2, VertexStride);
	}

	uint32 VertexFetchIndex = 0;

	if (bInSprite)
	{
		switch (InElementCount)
		{
			case 20:
				VertexFetchIndex = 1;
				break;
			case 24:
				VertexFetchIndex = 2;
				break;
			case 28:
				VertexFetchIndex = 3;
				break;
			case 32:
				VertexFetchIndex = 4;
				break;
			case 36:
				VertexFetchIndex = 5;
				break;
			case 40:
				VertexFetchIndex = 6;
				break;
			default:
				MM_UNREACHABLE();
		}

		VertexFetch = ptlib::RenderManager::Get().GetParticlesVertexFetch(VertexFetchIndex, true);
	}
	else
	{
		VertexFetch = ptlib::RenderManager::Get().GetParticlesVertexFetch(1, false);
	}
}

void ptlib::RenderStreamEmitter::Finalize()
{
	VertexBuffer.Finalize();
}

void* ptlib::RenderStreamEmitter::Lock()
{
	if (bSprite)
	{
		grlib::InstanceBuffer2* InstanceBuffer = ptlib::RenderManager::Get().GetParticlesInstanceBuffer();

		return InstanceBuffer->BeginWrite(&VertexOffset);
	}
	else
	{
		return mm::Mem::Offset(VertexBuffer.GetBuffer(), VertexStride * ptlib::STRIP_VERTEX_MAX * ptlib::DblNow);
	}
}

void ptlib::RenderStreamEmitter::Unlock(uint32 InCount)
{
	if (InCount == 0)
	{
		return;
	}

	if (bSprite)
	{
		grlib::InstanceBuffer2* InstanceBuffer = ptlib::RenderManager::Get().GetParticlesInstanceBuffer();

		InstanceBuffer->EndWrite(InCount * VertexStride);
		InstanceBuffer->Flush();
	}
	else
	{
		VertexBuffer.FlushBase(VertexStride * ptlib::STRIP_VERTEX_MAX * ptlib::DblNow, VertexStride * InCount * 2);
	}
}

grlib::VertexFetch* ptlib::RenderStreamEmitter::GetVertexFetch()
{
	return VertexFetch;
}

grlib::VertexBuffer* ptlib::RenderStreamEmitter::GetVertexBuffer()
{
	return &VertexBuffer;
}

uint32 ptlib::RenderStreamEmitter::GetVertexOffset() const
{
	return VertexOffset;
}

uint32 ptlib::RenderStreamEmitter::GetVertexStride() const
{
	return VertexStride;
}
