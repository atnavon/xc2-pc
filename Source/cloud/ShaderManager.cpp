#include "ShaderManager.h"

#include "DataManager.h"
#include "Manager.h"

static constexpr grlib::VertexFetchInput Pos2FetchInputs[] =
{
	{ 0, 0, 0, grlib::Format_RG32F },
};

static constexpr grlib::VertexFetchInput Pos3FetchInputs[] =
{
	{ 0, 0, 0, grlib::Format_RGB32F },
};

static constexpr grlib::VertexFetchInput Pos4FetchInputs[] =
{
	{ 0, 0, 0, grlib::Format_RGBA32F },
};

static constexpr grlib::VertexFetchInput Pos3TexCoordFetchInputs[] =
{
	{ 0, 0, 0, grlib::Format_RGB32F },
	{ 0, 1, 12, grlib::Format_RG32F },
};

cloud::ShaderManager::ShaderManager()
{
}

cloud::ShaderManager::~ShaderManager()
{
}

void cloud::ShaderManager::Initialize()
{
	cloud::Manager& CloudManager = cloud::Manager::Get();

	ShaderList.Initialize(CloudManager.GetDataManager().GetBinShaderData(), 1002, true);

	VertexFetches[cloud::VertexFetchType_Pos2].Initialize(Pos2FetchInputs, mm::CountOf(Pos2FetchInputs));
	VertexFetches[cloud::VertexFetchType_Pos3].Initialize(Pos3FetchInputs, mm::CountOf(Pos3FetchInputs));
	VertexFetches[cloud::VertexFetchType_Pos4].Initialize(Pos4FetchInputs, mm::CountOf(Pos4FetchInputs));
	VertexFetches[cloud::VertexFetchType_Pos3TexCoord].Initialize(Pos3TexCoordFetchInputs, 2);

	Samplers[cloud::SamplerType_LinearRepeat].Initialize(grlib::TextureAddress_Repeat, grlib::TextureMinFilter_Linear, grlib::TextureMagFilter_Linear);
	Samplers[cloud::SamplerType_PointRepeat].Initialize(grlib::TextureAddress_Repeat, grlib::TextureMinFilter_Point, grlib::TextureMagFilter_Point);
	Samplers[cloud::SamplerType_LinearClamp].Initialize(grlib::TextureAddress_ClampToEdge, grlib::TextureMinFilter_Linear, grlib::TextureMagFilter_Linear);
	Samplers[cloud::SamplerType_PointClamp].Initialize(grlib::TextureAddress_ClampToEdge, grlib::TextureMinFilter_Point, grlib::TextureMagFilter_Point);
	Samplers[cloud::SamplerType_LinearRepeatMipmap].Initialize(grlib::TextureAddress_Repeat, grlib::TextureMinFilter_Linear_MipLinear, grlib::TextureMagFilter_Linear);
	Samplers[cloud::SamplerType_DepthCompare].InitializeComparison(grlib::BorderColor_White, grlib::TextureMinFilter_Linear, grlib::TextureMagFilter_Linear, grlib::ComparisonFunc_LessEqual);
	Samplers[cloud::SamplerType_LinearBorderOne].InitializeBorder(grlib::BorderColor_White, grlib::TextureMinFilter_Linear, grlib::TextureMagFilter_Linear);
	Samplers[cloud::SamplerType_PointBorderZero].InitializeBorder(grlib::BorderColor_Transparent, grlib::TextureMinFilter_Point, grlib::TextureMagFilter_Point);
}

grlib::Shader* cloud::ShaderManager::GetShader(cloud::ShaderType InType)
{
	return ShaderList.GetShader(InType);
}

grlib::VertexFetch* cloud::ShaderManager::GetVertexFetch(cloud::VertexFetchType InType)
{
	return &VertexFetches[InType];
}

grlib::Sampler* cloud::ShaderManager::GetSampler(cloud::SamplerType InType)
{
	return &Samplers[InType];
}
