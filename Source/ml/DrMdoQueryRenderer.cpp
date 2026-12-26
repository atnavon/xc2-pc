#include "DrMdoQueryRenderer.h"

#include "DrCalcManager.h"
#include "DrCalcViewManager.h"
#include "DrManager.h"
#include "DrMdoGeometryManager.h"
#include "DrMdoManager.h"
#include "DrPixelManager.h"
#include "DrShdDataManager.h"
#include "DrShdDataShader.h"
#include "DrShdManager.h"

#include "grlib/BufferWriter.h"
#include "grlib/InstanceBuffer2.h"
#include "grlib/ShaderProgram.h"

ml::DrMdoQueryRenderer::DrMdoQueryRenderer(ml::DrManager* InDrawManager)
{
	DrawManager = InDrawManager;

	UniformBlock.Initialize(128, grlib::BufferUsageFlag_Uniform, grlib::BufferAccessFlag_Write);
	UniformBlock.SetDebugName("Query");

	float DummyData[3] = {};

	DummyVertexBuffer.Initialize(DummyData, sizeof(DummyData), grlib::BufferUsageFlag_Vertex, grlib::BufferAccessFlag_None);
}

ml::DrMdoQueryRenderer::~DrMdoQueryRenderer()
{
}

void ml::DrMdoQueryRenderer::BeginRender(bool bInFullResDepth)
{
	DrawManager->GetPixelManager().BeginRenderQuery(bInFullResDepth);

	ml::DrCalcViewManager& ViewManager = DrawManager->GetCalcManager().GetViewManager();
	ml::DrShdDataManager& ShaderDataManager = DrawManager->GetShaderManager().GetDataManager();
	ml::DrShdDataShader& Shader = ShaderDataManager.GetSelectShader(ml::DrShdDataSelectType_depthcCehck);

	TypeDeclarationIndex = Shader.GetDeclarationIndex("EFFMODE");
	ActiveType = 1;

	Shader.SetDeclaration(TypeDeclarationIndex, ActiveType);
	Shader.BindShader(0);

	grlib::ShaderProgram* Program = Shader.GetActiveProgram();

	grlib::BufferWriter Writer(UniformBlock.GetBuffer());

	uint16 ViewWidth = DrawManager->GetView().OutputWidth;
	uint16 ViewHeight = DrawManager->GetView().OutputHeight;

	Writer.Mat34Transpose(ViewManager.GetViewMatrix());
	Writer.Mat44Transpose(ViewManager.GetProjMatrix());
	Writer.Vec4(((1.0f / ViewManager.GetProjMatrix().S.X) / ViewWidth) * 0.5f, ((1.0f / ViewManager.GetProjMatrix().U.Y) / ViewHeight) * 0.5f, 0.0f, 0.0f);

	UniformBlock.Flush();

	uint32 StaticUniBlkLocation = Program->GetUniformBlockLocation("U_Static");
	uint32 SubUniBlkLocation = Program->GetUniformBlockLocation("U_Sub");

	ViewManager.GetStaticUniformBlock()->BindUniformBlock(StaticUniBlkLocation);
	UniformBlock.BindUniformBlock(SubUniBlkLocation);
}

void ml::DrMdoQueryRenderer::EndRender()
{
	DrawManager->GetPixelManager().EndRenderQuery();
}

bool ml::DrMdoQueryRenderer::AddQueryData(uint32& OutInstanceBufferOffset, const mm::Vec3& InPos, float InScale)
{
	if (not DrawManager->GetCalcManager().GetViewManager().GetFrustumClipper().ClipTestSphere(InPos, InScale))
	{
		return false;
	}

	grlib::InstanceBuffer2* InstanceBuffer = DrawManager->GetModelManager().GetGeometryManager().GetInstanceBuffer();
	grlib::BufferWriter Writer(InstanceBuffer->BeginWrite(&OutInstanceBufferOffset));

	Writer.Vec3(InPos);
	Writer.Float(InScale);

	InstanceBuffer->EndWrite(sizeof(DirectX::XMFLOAT4));

	return true;
}

void ml::DrMdoQueryRenderer::Render(uint32 InInstanceBufferOffset, bool bInEffect)
{
	ml::DrShdDataManager& ShaderDataManager = DrawManager->GetShaderManager().GetDataManager();
	uint8 Type = bInEffect ? 2 : 1;

	if (ActiveType != Type)
	{
		ml::DrShdDataShader& Shader = ShaderDataManager.GetSelectShader(ml::DrShdDataSelectType_depthcCehck);

		Shader.SetDeclaration(TypeDeclarationIndex, Type);
		Shader.BindShader(0);

		ActiveType = Type;
	}

	grlib::InstanceBuffer2* InstanceBuffer = DrawManager->GetModelManager().GetGeometryManager().GetInstanceBuffer();

	InstanceBuffer->BindVertexBuffer(1, InInstanceBufferOffset, sizeof(DirectX::XMFLOAT4));

	if (bInEffect)
	{
		ShaderDataManager.BindBox();
		ShaderDataManager.DrawBox();
	}
	else
	{
		DummyVertexBuffer.BindVertexBuffer(0, 0, 12);

		ShaderDataManager.DrawPoints(1);
	}
}
