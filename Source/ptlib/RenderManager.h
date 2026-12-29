#pragma once

#include "ptlib.h"

#include "Emitter.h"

#include "grlib/Buffer1.h"
#include "grlib/Buffer2.h"
#include "grlib/ColorTarget.h"
#include "grlib/IndexBuffer.h"
#include "grlib/InstanceBuffer2.h"
#include "grlib/Sampler.h"
#include "grlib/ShaderList.h"
#include "grlib/Texture.h"
#include "grlib/VertexBuffer.h"
#include "grlib/VertexFetch.h"

#include "mm/PtrSingleton.h"

MM_NAMESPACE(ptlib)

inline constexpr uint32 TEXTURE_KEY_MAX = 0xFFFFFFF;

struct EmitterDrawInfo
{
	uint8 Priority = 0;
	bool bCapture = false;
	bool bSeparate = false;
	float Depth = 0.0f;
	ptlib::Emitter* Emitter;
};

enum TextureAddressType : uint8
{
	TextureAddressType_Repeat,
	TextureAddressType_Clamp,
	TextureAddressType_Mirror,
	TextureAddressType_COUNT,
};

struct RenderEmitterParams
{
	ptlib::EmitterDrawType DrawType = ptlib::EmitterDrawType_None;
	uint8 VariationMode = 2;
	uint8 SoftMode = 1;
	uint8 ShadowMode = 1;
	uint8 ClipMode = 1;
	uint8 TemporalAAMode = 1;
	uint8 TessLevel = 0;
	bool bScreenSpace = false;
	bool bCoverMap = false;
	uint32 ParticleCount = 0;
	uint32 EmitterBufferOffset = 0;
	ptlib::MaterialTexture* Texture0 = nullptr;
	ptlib::TextureAddressType Texture0AddressU = ptlib::TextureAddressType_Repeat;
	ptlib::TextureAddressType Texture0AddressV = ptlib::TextureAddressType_Repeat;
	ptlib::MaterialTexture* Texture1 = nullptr;
	ptlib::TextureAddressType Texture1AddressU = ptlib::TextureAddressType_Repeat;
	ptlib::TextureAddressType Texture1AddressV = ptlib::TextureAddressType_Repeat;
	ptlib::MaterialTexture* Texture2 = nullptr;
	ptlib::TextureAddressType Texture2AddressU = ptlib::TextureAddressType_Repeat;
	ptlib::TextureAddressType Texture2AddressV = ptlib::TextureAddressType_Repeat;
	ptlib::TextureAddressType Texture2AddressW = ptlib::TextureAddressType_Repeat;
	ptlib::MaterialTexture* Texture3D = nullptr;
	ptlib::MaterialTexture* MaskTexture = nullptr;
	ptlib::TextureAddressType MaskTextureAddress = ptlib::TextureAddressType_Clamp;
};

struct RenderKizunaParams
{
	uint8 VariationMode = 0;
	uint8 SoftMode = 1;
	uint8 ShadowMode = 1;
	uint8 ClipMode = 1;
	uint8 TemporalAAMode = 1;
	float Bloom = 0.0f;
	grlib::Texture* Texture = nullptr;
};

enum ShaderType : uint32
{
	ShaderType_blur_particle,
	ShaderType_normal_particle,
	ShaderType_strip_particle,
	ShaderType_string_particle,
	ShaderType_screen_particle,
	ShaderType_strip2_particle,
	ShaderType_cylinder_particle,
	ShaderType_sample2d,
	ShaderType_sample3d,
	ShaderType_buffercopy,
	ShaderType_buffercopy2,
	ShaderType_cm_light,
	ShaderType_cm_clip,
	ShaderType_cm_particle,
	ShaderType_fxaa_s,
	ShaderType_upscale,
	ShaderType_COUNT,
};

struct ShaderInfo
{
	int32 VariationModeDeclIndex = NO_INDEX;
	int32 SoftModeDeclIndex = NO_INDEX;
	int32 ShadowModeDeclIndex = NO_INDEX;
	int32 ClipModeDeclIndex = NO_INDEX;
	int32 TemporalAADeclIndex = NO_INDEX;
};

enum RenderTargetMode : uint8
{
	RenderTargetMode_None,
	RenderTargetMode_SeparateColor,
	RenderTargetMode_SeparateColorBloom,
	RenderTargetMode_Color,
	RenderTargetMode_ColorAA,
	RenderTargetMode_ColorAABloom,
	RenderTargetMode_ColorBloom,
	RenderTargetMode_Blur,
};

class RenderManager : public mm::PtrSingleton<ptlib::RenderManager>
{
public:
	static ptlib::RenderManager* Create();
	static void Destroy();

	RenderManager();
	virtual ~RenderManager() override;
	void Begin();
	void End();
	void Draw(const ml::DrDrawWorkInfo* InDrawWorkInfo, bool bInBlurPass);
	void CalculateParticles();
	void SetEmittersDirty();
	void DrawEmitters(bool bInBlurPass);
	void SortEmitters(mm::InlineVector<ptlib::EmitterDrawInfo, ptlib::EMITTER_MAX>& OutEmitterDrawInfos);
	void RenderEmitters(const mm::InlineVector<ptlib::EmitterDrawInfo, ptlib::EMITTER_MAX>& InEmitterDrawInfos, bool bInBlurPass);
	void RenderEmitter(ptlib::Emitter* InEmitter, bool bInSeparate);
	void RenderEmitter(ptlib::Emitter* InEmitter, uint32 InParticleCount, uint8 InVariationMode, bool bInSeparate);
	void RenderEmitter(ptlib::RenderStreamEmitter* InStream, ptlib::RenderEmitterParams& InParams);
	void DrawKizuna();
	void RenderKizuna(ptlib::RenderStreamKizuna* InStream, ptlib::RenderKizunaParams& InParams);
	void DrawCapture();
	void DrawSeparate();
	void DrawScreen(grlib::Texture* InTexture, const mm::Vec2& InPosition, const mm::Vec2& InSize, const mm::Col4& InColor, const mm::Vec2& InUvOffset, const mm::Vec2& InUvScale);
	void UpdateParticlesUniformBlock();
	void UpdateEmittersUniformBlock();
	void UpdateCommonUniformBlock(bool bInScreen);
	void UpdateShadowUniformBlock();
	void UpdateParticleDataNormal(void* InBufferPtr, ptlib::Particle* InParticle, uint8 InVariationMode);
	void UpdateParticleDataStrip(void* InBufferPtr, ptlib::Particle* InParticle, ptlib::Particle* InPropertyParticle, uint8 InVariationMode, uint8 InAxis, uint32 InTrailIndex, const mm::Vec3& InStartPos, const mm::Vec3& InEndPos);
	void UpdateParticleDataString(void* InBufferPtr, ptlib::Particle* InParticle, ptlib::Particle* InPropertyParticle, uint8 InVariationMode, uint8 InAxis, uint32 InTrailIndex);
	void UpdateParticleDataWeaponTrail(void* InBufferPtr, ptlib::Particle* InParticle, ptlib::Particle* InPropertyParticle, uint8 InVariationMode, uint8 InAxis, const mm::Vec3& InPos);
	void SetAlphaType(ptlib::bin::AlphaType InAlphaType);
	void SetRenderTargetMode(ptlib::RenderTargetMode InMode);
	ptlib::MaterialTexture* CreateTexture(uint32 InKey, const void* InData, uint32 InSize, ptlib::bin::TextureSwizzle InSwizzle, bool bInGlobal, ptlib::bin::FxHeader* InBinHeader, ptlib::bin::FxHeader* InBinPackHeader);
	void FreeTexture(uint32 InKey, ptlib::bin::FxHeader* InBinPackHeader);
	grlib::InstanceBuffer2* GetParticlesInstanceBuffer();
	grlib::VertexFetch* GetParticlesVertexFetch(uint32 InIndex, bool bInInstanced);
	bool GetWeaponTrailFramePos(ptlib::Emitter* InEmitter, mm::Vec3& OutPos0, mm::Vec3& OutPos1, int32 InFrameIndex);

private:
	const ml::DrDrawWorkInfo* DrawWorkInfo = nullptr;
	uint8 ViewIndex = 0;
	bool bEmittersDirty = false;
	ptlib::RenderTargetMode RenderTargetMode = ptlib::RenderTargetMode_None;
	grlib::ShaderList<grlib::Shader> ShaderList;
	ptlib::ShaderInfo ShaderInfos[ptlib::ShaderType_COUNT];
	grlib::VertexBuffer ScreenVertexBuffer;
	grlib::VertexBuffer SpriteVertexBuffer;
	grlib::VertexBuffer SpriteTessVertexBuffer;
	grlib::IndexBuffer ScreenIndexBuffer;
	grlib::IndexBuffer SpriteIndexBuffer;
	grlib::IndexBuffer SpriteTessIndexBuffer;
	grlib::IndexBuffer StripIndexBuffer;
	grlib::IndexBuffer KizunaIndexBuffer;
	grlib::InstanceBuffer2 ParticlesInstanceBuffer;
	grlib::VertexFetch ScreenVertexFetch;
	grlib::VertexFetch ParticleVertexFetch[7];
	grlib::VertexFetch InstancedParticleVertexFetch[7];
	grlib::VertexFetch CalcParticleVertexFetch;
	grlib::VertexFetch KizunaVertexFetch;
	grlib::Sampler LinearSamplers[ptlib::TextureAddressType_COUNT][ptlib::TextureAddressType_COUNT][ptlib::TextureAddressType_COUNT];
	grlib::Sampler PointSampler;
	grlib::Sampler ComparisonSampler;
	grlib::Sampler ShadowSampler;
	grlib::Buffer2 ParticlesBuffer;
	grlib::Buffer2 EmittersBuffer;
	grlib::Buffer2 CommonUniformBlock[2];
	grlib::Buffer2 CommonScreenUniformBlock[2];
	grlib::Buffer2 ShadowUniformBlock[2];
	grlib::Buffer1 KizunaUniformBlock;
	grlib::Texture WhiteTexture;
	grlib::Texture BlackTexture;
	grlib::ColorTarget BlurTarget;
	uint16 SpriteTessVertexOffsets[ptlib::SPRITE_TESS_MAX][ptlib::SPRITE_TESS_MAX] = {};
	uint16 SpriteTessIndexOffsets[ptlib::SPRITE_TESS_MAX][ptlib::SPRITE_TESS_MAX] = {};
	uint16 SpriteTessIndexCounts[ptlib::SPRITE_TESS_MAX][ptlib::SPRITE_TESS_MAX] = {};
	void* BinShaderData = nullptr;
};

MM_NAMESPACE_END()
