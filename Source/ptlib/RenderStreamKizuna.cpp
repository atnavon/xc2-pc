#include "RenderStreamKizuna.h"

#include "RenderManager.h"

ptlib::RenderStreamKizuna::RenderStreamKizuna()
{
	VertexBuffer.Initialize(ptlib::KIZUNA_VERTEX_MAX * 2, ptlib::KIZUNA_VERTEX_STRIDE);
}

ptlib::RenderStreamKizuna::~RenderStreamKizuna()
{
	VertexBuffer.Finalize();
}

void* ptlib::RenderStreamKizuna::Lock()
{
	return mm::Mem::Offset(VertexBuffer.GetBuffer(), ptlib::KIZUNA_VERTEX_STRIDE * ptlib::KIZUNA_VERTEX_MAX * ptlib::DblNow);
}

void ptlib::RenderStreamKizuna::Unlock()
{
	VertexBuffer.FlushBase(ptlib::KIZUNA_VERTEX_STRIDE * ptlib::KIZUNA_VERTEX_MAX * ptlib::DblNow, ptlib::KIZUNA_VERTEX_STRIDE * ptlib::KIZUNA_VERTEX_MAX);
}

grlib::VertexBuffer* ptlib::RenderStreamKizuna::GetVertexBuffer()
{
	return &VertexBuffer;
}
