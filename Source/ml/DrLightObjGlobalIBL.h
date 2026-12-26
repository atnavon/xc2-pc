#pragma once

#include "ml.h"

#include "DrOccQuery.h"

#include "grlib/IndexBuffer.h"
#include "grlib/OcclusionQuery.h"
#include "grlib/Texture.h"
#include "grlib/VertexBuffer.h"

MM_NAMESPACE(ml)

enum DrGlobalIBLSHChannel : uint32
{
	DrGlobalIBLSHChannel_Sun,
	DrGlobalIBLSHChannel_SunShadow,
	DrGlobalIBLSHChannel_FogSky,
	DrGlobalIBLSHChannel_FogSun,
	DrGlobalIBLSHChannel_FogHorizon,
	DrGlobalIBLSHChannel_Ambient,
	DrGlobalIBLSHChannel_Static,
	DrGlobalIBLSHChannel_COUNT,
};

struct DrLightObjGlobalIBLMesh
{
	grlib::VertexBuffer VertexBuffer;
	grlib::IndexBuffer IndexBuffer;
	grlib::OcclusionQuery PrepassOcclusionQuery;
	mm::Mat44 WorldMatrix = mm::Mat44::Identity;
	mm::Mat44 InvWorldMatrix = mm::Mat44::Identity;
	float BoundsRadius = 0.0f;
	mm::Vec3 BoundsMin = mm::Vec3::Zero;
	mm::Vec3 BoundsMax = mm::Vec3::Zero;
	mm::Vec3 BoundsCenter = mm::Vec3::Zero;
	bool bDisp = false;
	bool bInside = false;
	uint8 FadeShape = 0;
	uint8 FadeDir = 0;
	uint8 FadePos = 0;
	bool bFadeInvert = false;
	mm::Vec4 FadeMul = mm::Vec4::Zero;
	mm::Vec4 FadeCenter = mm::Vec4::Zero;
	ml::DrOccQuery OcclusionQuery;
};

class DrLightObjGlobalIBL : public mm::NoCopy
{
public:
	DrLightObjGlobalIBL();
	~DrLightObjGlobalIBL();
	void Initialize(const void* InBinBase, const ml::bin::DrMdoGlobalIBLPackLight* InBinData, uint32 InIndex, ml::DrGlobalIBLPack* InPack);
	void Update();
	bool IsInRange(const mm::Vec3& InCameraPos) const;
	float CalcSimilarity(ml::DrLightObjGlobalIBL* InOtherLightObj) const;
	void SetMultiIBLRequestFrame(uint64 InFrame);
	bool IsDisp() const;
	const char* GetName() const;
	uint32 GetPriority() const;
	uint32 GetOcclusionQuerySamplesPassed() const;
	uint64 GetMultiIBLRequestFrame() const;
	uint32 GetMeshCount() const;
	uint32 GetTextureCount() const;
	ml::DrLightObjGlobalIBLMesh& GetMesh(uint32 InIndex);
	const grlib::Texture* GetTexture(uint32 InIndex) const;
	mm::Col3 GetAmbientColor() const;
	float GetSunIntensity() const;
	float GetSkyIntensity() const;
	const mm::Mat44& GetSHMatrix(ml::DrGlobalIBLSHChannel InChannel, uint32 InColorIndex) const;
	mm::Vec3 GetPosition() const;
	const mm::Mat44& GetInvWorldMatrix() const;

private:
	static constexpr uint32 SH_COEFFICIENT_COUNT = 9;

	ml::DrGlobalIBLPack* Pack = nullptr;
	uint32 Priority = 0;
	uint32 Index = NO_INDEX;
	uint32 TextureCount;
	uint32 MeshCount;
	ml::DrLightObjGlobalIBLMesh* Meshes = nullptr;
	float BoundsRadius = 0.0f;
	mm::Vec3 BoundsMin = mm::Vec3::Zero;
	mm::Vec3 BoundsMax = mm::Vec3::Zero;
	grlib::Texture Textures[ml::DrGlobalIBLSHChannel_COUNT];
	mm::Vec3 Position = mm::Vec3::Zero;
	mm::Col3 AmbientColor = mm::Col3::Black;
	float SkyIntensity = 0.0f;
	float SunIntensity = 0.0f;
	uint64 MultiIBLRequestFrame = 0;
	uint32 OcclusionQuerySamplesPassed = 0;
	bool bDisp = false;
	mm::Mat44 InvWorldMatrix = mm::Mat44::Identity;
	mm::Mat44 SHMatrices[ml::DrGlobalIBLSHChannel_COUNT][3];
	float IrradianceValues[16];
	const char* Name = nullptr;
};

MM_NAMESPACE_END()
