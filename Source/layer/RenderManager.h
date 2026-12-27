#pragma once

#include "layer.h"

#include "Obj.h"

#include "grlib/IndexBuffer.h"
#include "grlib/Sampler.h"
#include "grlib/ShaderList.h"
#include "grlib/Texture.h"
#include "grlib/VertexBuffer.h"
#include "grlib/VertexFetch.h"

#include "ml/IDeviceFileEvent.h"

MM_NAMESPACE(layer)

enum ShaderType : uint8
{
	ShaderType_Color,
	ShaderType_Tex,
	ShaderType_Font,
	ShaderType_Win,
	ShaderType_Icon,
	ShaderType_Number,
	ShaderType_Poly,
	ShaderType_GsBlur,
	ShaderType_FlowMap,
	ShaderType_MemWrite,
	ShaderType_Gamma,
	ShaderType_Debug,
	ShaderType_Test,
	ShaderType_TexHDR,
	ShaderType_COUNT,
};

enum VertexFetchType : uint8
{
	VertexFetchType_Pos2_Color,
	VertexFetchType_Pos2_Color_TexCoord,
	VertexFetchType_Font,
	VertexFetchType_Pos3_Color_TexCoord,
	VertexFetchType_Pos2_TexCoord,
	VertexFetchType_COUNT,
};

enum VertexType : uint8
{
	VertexType_Pos_Color,
	VertexType_Pos_Color_TexCoord,
	VertexType_Pos_TexCoord,
	VertexType_PosNDC_TexCoord,
	VertexType_COUNT,
};

enum IndexType : uint8
{
	IndexType_Quad,
	IndexType_LineQuad,
	IndexType_COUNT,
};

enum SamplerType : uint8
{
	SamplerType_PointRepeat,
	SamplerType_LinearRepeat,
	SamplerType_PointClamp,
	SamplerType_LinearClamp,
	SamplerType_PointClampMipmap,
	SamplerType_LinearClampMipmap,
	SamplerType_LinearBorder,
	SamplerType_LinearRepeatUClampV,
	SamplerType_LinearClampURepeatV,
	SamplerType_COUNT,
};

enum BlendType : uint8
{
	BlendType_Def,
	BlendType_DefSwf,
	BlendType_None,
	BlendType_Add,
	BlendType_AddSwf,
	BlendType_Sub,
	BlendType_SubSwf,
	BlendType_Mul,
};

struct ShaderDeclarations
{
	int8 GaugeDeclarationIndex;
	int8 WorldDeclarationIndex;
	int8 IconDeclarationIndex;
	int8 ParamDeclarationIndex;
	int8 MaskDeclarationIndex;
	int8 SecondTextureDeclarationIndex;
};

class RenderManager : public ml::IDeviceFileEvent
{
public:
	explicit RenderManager(layer::Manager* InManager);
	virtual ~RenderManager() override;
	virtual void IDeviceFileEvent_OnFileEvent(const ml::DeviceFileEventInfo& InInfo) override;
	void InitializeBegin();
	bool InitializeEnd();
	void RenderBegin(const ml::DrDrawWorkInfo* InDrawWorkInfo);
	void RenderEnd(const ml::DrDrawWorkInfo* InDrawWorkInfo);
	void SetRenderGroups(const layer::RenderGroups& InGroups);
	void SetShaderType(layer::ShaderType InType);
	void SetBlendType(layer::BlendType InType);
	void SetGaugeEnabled(bool bInEnable);
	void SetSpaceScreen2D();
	void SetSpaceScreen3D();
	void SetSpaceWorld3D(grlib::Buffer2* InUniformBlock);
	void SetIconType(uint8 InType);
	void SetParamType(uint8 InType);
	void SetMaskObj(layer::ObjTopMask* InObj);
	void SetMaskView(layer::View* InView);
	void SetMaskOff();
	void SetSecondTexture(layer::SecondTextureParams* InParams);
	void SetViewport(const mm::Recti16& InRect);
	void SetGamma(float InGamma);
	void ClearViewport();
	grlib::Shader* BindShader();
	void BindShader(grlib::Buffer2* InParamsUniformBlock);
	void BindVertexBuffer(layer::VertexType InVertexType);
	void BindVertexBuffer(layer::GeometryData* InGeometryData, uint32 InIndex);
	void BindInstanceBuffer(grlib::InstanceBuffer1* InBuffer, uint32 InOffset, uint32 InSize);
	void BindTexture(uint32 InLocation, grlib::Texture* InTexture, layer::SamplerType InSamplerType);
	void DrawQuad();
	void DrawQuadInstanced(uint32 InInstanceCount);
	void DrawLineQuad();
	void DrawPoint();
	void DrawIndexBuffer(layer::GeometryData* InGeometryData, uint32 InIndex);
	void SetupShader_Color(uint32 InShaderIndex);
	void SetupShader_Tex(uint32 InShaderIndex);
	void SetupShader_Font(uint32 InShaderIndex);
	void SetupShader_Win(uint32 InShaderIndex);
	void SetupShader_Icon(uint32 InShaderIndex);
	void SetupShader_Number(uint32 InShaderIndex);
	void SetupShader_Poly(uint32 InShaderIndex);
	void SetupShader_GaussianBlur(uint32 InShaderIndex);
	void SetupShader_FlowMap(uint32 InShaderIndex);
	void SetupShader_MemWrite(uint32 InShaderIndex);
	void SetupShader_Gamma(uint32 InShaderIndex);
	void SetupShader_Debug(uint32 InShaderIndex);
	void SetupShader_Test(uint32 InShaderIndex);
	void BindShader_Color(uint32 InShaderIndex);
	void BindShader_Tex(uint32 InShaderIndex);
	void BindShader_Font(uint32 InShaderIndex);
	void BindShader_Win(uint32 InShaderIndex);
	void BindShader_Icon(uint32 InShaderIndex);
	void BindShader_Number(uint32 InShaderIndex);
	void BindShader_Poly(uint32 InShaderIndex);
	void BindShader_GaussianBlur(uint32 InShaderIndex);
	void BindShader_FlowMap(uint32 InShaderIndex);
	void BindShader_MemWrite(uint32 InShaderIndex);
	void BindShader_Gamma(uint32 InShaderIndex);
	void BindShader_Debug(uint32 InShaderIndex);
	void BindShader_Test(uint32 InShaderIndex);
	layer::GeometryManager& GetGeometryManager();
	layer::TextureManager& GetTextureManager();
	const layer::RenderGroups& GetRenderGroups() const;
	const mm::Mat44& GetViewMatrix();
	const mm::Mat44& GetProjMatrix();
	const mm::Mat44& GetViewProjMatrix();
	float GetPixelSize() const;
	mm::Vec2 GetRenderScreenSize() const;
	mm::Vec2 GetInternalScreenSize() const;
	float GetRenderScale() const;
	mm::Vec2 GetScreenSpaceScale() const;
	layer::Matrix GetScreenSpaceMatrix() const;
	float GetGamma() const;
	grlib::Texture* GetLutTexture();

private:
	layer::Manager* Manager = nullptr;
	layer::GeometryManager* GeometryManager = nullptr;
	layer::TextureManager* TextureManager = nullptr;
	uint32 LutTextureSize = 0;
	layer::ShaderType PendingShaderType = layer::ShaderType_Color;
	uint8 PendingGaugeType = 1;
	uint8 PendingWorldType = 1;
	uint8 PendingIconType = 1;
	uint8 PendingParamType = 1;
	uint8 PendingMaskType = 1;
	uint8 PendingSecondTextureType = 1;
	layer::ShaderType ShaderType = layer::ShaderType_COUNT;
	layer::BlendType BlendType = layer::BlendType_Def;
	uint8 GaugeType = 0;
	uint8 WorldType = 0;
	uint8 IconType = 0;
	uint8 ParamType = 0;
	uint8 MaskType = 0;
	uint8 SecondTextureType = 0;
	bool bDepthTest = false;
	bool bCustomViewport = false;
	bool bRenderToTexture = false;
	mm::Recti16 ViewportRect = mm::Recti16::Zero;
	layer::ObjTopMask* MaskObj = nullptr;
	layer::RenderGroups RenderGroups = layer::RenderGroups::All();
	grlib::ColorTarget* ViewRenderTarget = nullptr;
	grlib::Texture* SecondTexture = nullptr;
	grlib::Buffer2* SecondTextureUniformBlock = nullptr;
	grlib::Buffer2* MaskUniformBlock = nullptr;
	grlib::Buffer2* WorldSpaceUniformBlock = nullptr;
	float Gamma = 2.2f;
	mm::Vec2 InternalScreenSize = mm::Vec2(1280.0f, 720.0f);
	mm::Vec2 RenderScreenSize = mm::Vec2::One;
	float RenderScale = 1.0f;
	float PixelSize = 1.0f;
	mm::Vec2 ScreenSpaceScale = mm::Vec2::One;
	mm::Mat44 ViewMatrix = mm::Mat44::Identity;
	mm::Mat44 ProjMatrix = mm::Mat44::Identity;
	mm::Mat44 ViewProjMatrix = mm::Mat44::Identity;
	layer::ShaderDeclarations* Declarations = nullptr;
	grlib::ShaderList<grlib::Shader> ShaderList;
	grlib::Texture LutTexture;
	grlib::Sampler Samplers[layer::SamplerType_COUNT];
	grlib::VertexFetch VertexFetches[layer::VertexFetchType_COUNT];
	grlib::VertexBuffer VertexBuffers[layer::VertexType_COUNT];
	grlib::IndexBuffer IndexBuffers[layer::IndexType_COUNT];
	ml::DeviceFileHandle* ShaderFileHandle = nullptr;
	ml::DeviceFileHandle* LutTextureFileHandle = nullptr;
	void* BinShaderData = nullptr;
	void* BinLutTextureData = nullptr;
};

MM_NAMESPACE_END()
