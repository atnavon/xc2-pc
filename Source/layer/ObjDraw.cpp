#include "ObjDraw.h"

#include "Manager.h"
#include "ObjBinary.h"
#include "RenderManager.h"

#include "grlib/InstanceBuffer1.h"

#include "mm/Function.h"

layer::ObjDraw::ObjDraw()
{
}

layer::ObjDraw::~ObjDraw()
{
}

void layer::ObjDraw::RenderMesh(grlib::Buffer2* InUniformBlock, const layer::bin::DefMesh* InBinMesh)
{
	static mm::MemberFunction<void (layer::ObjDraw::*)(grlib::Buffer2*, const layer::bin::DefDraw*)> FunctionTable[] =
	{
		&layer::ObjDraw::Render_Quad,
		&layer::ObjDraw::Render_QuadTex,
		&layer::ObjDraw::Render_Mesh,
		&layer::ObjDraw::Render_MeshTex,
		&layer::ObjDraw::Render_Win,
		&layer::ObjDraw::Render_Win,
		&layer::ObjDraw::Render_Icon,
		&layer::ObjDraw::Render_Number,
		&layer::ObjDraw::Render_HDR,
	};

	for (uint32 j = 0; j < InBinMesh->DrawCount; ++j)
	{
		const layer::bin::DefDraw* BinDraw = &DefWork->BinDraws[InBinMesh->FirstDrawIndex + j];

		FunctionTable[BinDraw->Type](this, InUniformBlock, BinDraw);
	}
}

void layer::ObjDraw::Render_Quad(grlib::Buffer2* InUniformBlock, const layer::bin::DefDraw* InBinDraw)
{
	layer::RenderManager& RenderManager = layer::Manager::Get().GetRenderManager();

	RenderManager.BindVertexBuffer(layer::VertexType_Pos_Color);
	RenderManager.SetShaderType(layer::ShaderType_Color);
	RenderManager.BindShader(InUniformBlock);
	RenderManager.DrawQuad();
}

void layer::ObjDraw::Render_QuadTex(grlib::Buffer2* InUniformBlock, const layer::bin::DefDraw* InBinDraw)
{
	layer::RenderManager& RenderManager = layer::Manager::Get().GetRenderManager();

	RenderManager.BindVertexBuffer(layer::VertexType_Pos_Color_TexCoord);
	RenderManager.SetShaderType(layer::ShaderType_Tex);
	RenderManager.BindShader(InUniformBlock);

	for (uint32 i = 0; i < InBinDraw->TextureCount; ++i)
	{
		RenderManager.BindTexture(i, Textures[DefWork->BinTextures[InBinDraw->FirstTextureIndex + i].TextureIndex], SamplerType);
	}

	RenderManager.DrawQuad();
}

void layer::ObjDraw::Render_Mesh(grlib::Buffer2* InUniformBlock, const layer::bin::DefDraw* InBinDraw)
{
	layer::RenderManager& RenderManager = layer::Manager::Get().GetRenderManager();

	RenderManager.BindVertexBuffer(GeometryData, InBinDraw->VertexBufferIndex);
	RenderManager.SetShaderType(layer::ShaderType_Color);
	RenderManager.BindShader(InUniformBlock);
	RenderManager.DrawIndexBuffer(GeometryData, InBinDraw->IndexBufferIndex);
}

void layer::ObjDraw::Render_MeshTex(grlib::Buffer2* InUniformBlock, const layer::bin::DefDraw* InBinDraw)
{
	layer::RenderManager& RenderManager = layer::Manager::Get().GetRenderManager();

	RenderManager.BindVertexBuffer(GeometryData, InBinDraw->VertexBufferIndex);
	RenderManager.SetShaderType(layer::ShaderType_Tex);
	RenderManager.BindShader(InUniformBlock);
	RenderManager.BindTexture(0, Textures[DefWork->BinTextures[InBinDraw->FirstTextureIndex].TextureIndex], SamplerType);
	RenderManager.DrawIndexBuffer(GeometryData, InBinDraw->IndexBufferIndex);
}

void layer::ObjDraw::Render_Win(grlib::Buffer2* InUniformBlock, const layer::bin::DefDraw* InBinDraw)
{
	layer::RenderManager& RenderManager = layer::Manager::Get().GetRenderManager();

	RenderManager.BindVertexBuffer(GeometryData, InBinDraw->VertexBufferIndex);
	RenderManager.SetShaderType(layer::ShaderType_Win);
	RenderManager.BindShader(InUniformBlock);

	layer::SamplerType WinSamplerType;

	if (InBinDraw->WindowSamplerType != layer::bin::DefDrawSamplerType_None)
	{
		layer::SamplerType WindowSamplerTable[] =
		{
			layer::SamplerType_LinearClamp,
			layer::SamplerType_LinearRepeatUClampV,
			layer::SamplerType_LinearClampURepeatV,
			layer::SamplerType_LinearRepeat,
		};

		WinSamplerType = WindowSamplerTable[InBinDraw->WindowSamplerType - 1];
	}
	else
	{
		WinSamplerType = SamplerType;
	}

	for (uint32 i = 0; i < InBinDraw->TextureCount; ++i)
	{
		RenderManager.BindTexture(i, Textures[DefWork->BinTextures[InBinDraw->FirstTextureIndex + i].TextureIndex], WinSamplerType);
	}

	RenderManager.DrawIndexBuffer(GeometryData, InBinDraw->IndexBufferIndex);
}

void layer::ObjDraw::Render_Icon(grlib::Buffer2* InUniformBlock, const layer::bin::DefDraw* InBinDraw)
{
	layer::RenderManager& RenderManager = layer::Manager::Get().GetRenderManager();

	RenderManager.BindVertexBuffer(layer::VertexType_Pos_TexCoord);
	RenderManager.SetShaderType(layer::ShaderType_Icon);
	RenderManager.BindShader(InUniformBlock);

	for (uint32 i = 0; i < InBinDraw->TextureCount; ++i)
	{
		RenderManager.BindTexture(i, Textures[DefWork->BinTextures[InBinDraw->FirstTextureIndex + i].TextureIndex], SamplerType);
	}

	RenderManager.DrawQuad();
}

void layer::ObjDraw::Render_Number(grlib::Buffer2* InUniformBlock, const layer::bin::DefDraw* InBinDraw)
{
	layer::RenderManager& RenderManager = layer::Manager::Get().GetRenderManager();

	RenderManager.BindVertexBuffer(layer::VertexType_Pos_TexCoord);
	RenderManager.SetShaderType(layer::ShaderType_Number);
	RenderManager.BindShader(InUniformBlock);
	RenderManager.BindInstanceBuffer(DefWork->NumberData->InstanceBuffer, 0, sizeof(layer::NumberInstance));

	for (uint32 i = 0; i < InBinDraw->TextureCount; ++i)
	{
		RenderManager.BindTexture(i, Textures[DefWork->BinTextures[InBinDraw->FirstTextureIndex + i].TextureIndex], SamplerType);
	}

	RenderManager.DrawQuadInstanced(DefWork->NumberData->InstanceCount);
}

void layer::ObjDraw::Render_HDR(grlib::Buffer2* InUniformBlock, const layer::bin::DefDraw* InBinDraw)
{
	layer::RenderManager& RenderManager = layer::Manager::Get().GetRenderManager();

	RenderManager.BindVertexBuffer(layer::VertexType_Pos_Color_TexCoord);
	RenderManager.SetShaderType(layer::ShaderType_Gamma);
	RenderManager.BindShader(InUniformBlock);
	RenderManager.BindTexture(0, Textures[DefWork->BinTextures[InBinDraw->FirstTextureIndex].TextureIndex], SamplerType);
	RenderManager.BindTexture(1, RenderManager.GetLutTexture(), SamplerType);
	RenderManager.DrawQuad();
}
