#pragma once

#include "cloud.h"

#include "grlib/Sampler.h"
#include "grlib/ShaderList.h"
#include "grlib/VertexFetch.h"

MM_NAMESPACE(cloud)

enum ShaderType : uint32
{
	ShaderType_Plane,
	ShaderType_Debug,
	ShaderType_Height,
	ShaderType_Particles,
	ShaderType_Flow,
	ShaderType_Shadow,
	ShaderType_Sky,
	ShaderType_Sphere,
	ShaderType_SkyDetail,
	ShaderType_GlobalFog,
	ShaderType_Output,
	ShaderType_DownDepth,
	ShaderType_Blur,
	ShaderType_DepthCheck,
	ShaderType_PlaneDepth,
	ShaderType_Upscale,
	ShaderType_COUNT,
};

enum VertexFetchType : uint32
{
	VertexFetchType_Pos2,
	VertexFetchType_Pos3,
	VertexFetchType_Pos4,
	VertexFetchType_Pos3TexCoord,
	VertexFetchType_COUNT,
};

enum SamplerType : uint32
{
	SamplerType_LinearRepeat,
	SamplerType_PointRepeat,
	SamplerType_LinearClamp,
	SamplerType_PointClamp,
	SamplerType_LinearRepeatMipmap,
	SamplerType_DepthCompare,
	SamplerType_LinearBorderOne,
	SamplerType_PointBorderZero,
	SamplerType_COUNT,
};

class ShaderManager : public mm::NoCopy
{
public:
	ShaderManager();
	~ShaderManager();
	void Initialize();
	grlib::Shader* GetShader(cloud::ShaderType InType);
	grlib::VertexFetch* GetVertexFetch(cloud::VertexFetchType InType);
	grlib::Sampler* GetSampler(cloud::SamplerType InType);

private:
	grlib::ShaderList<grlib::Shader> ShaderList;
	grlib::VertexFetch VertexFetches[cloud::VertexFetchType_COUNT];
	grlib::Sampler Samplers[cloud::SamplerType_COUNT];
};

MM_NAMESPACE_END()
