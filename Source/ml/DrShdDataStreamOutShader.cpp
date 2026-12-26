#include "DrShdDataStreamOutShader.h"

#include "DrShdDataShader.h"

ml::DrShdDataStreamOutShader::DrShdDataStreamOutShader(ml::DrShdDataShader* InShader, ml::DrShdDataStreamOutType InType)
{
	Shader = InShader;
	Type = InType;

	switch (InType)
	{
		case ml::DrShdDataStreamOutType_WeightsNum:
			WeightCountDeclarationIndex = Shader->GetDeclarationIndex("WET_NUM");
			NodesUniformBlockLocation = 0;
			ModelUniformBlockLocation = 1;
			break;
		case ml::DrShdDataStreamOutType_Weights1:
		case ml::DrShdDataStreamOutType_Weights2:
		case ml::DrShdDataStreamOutType_Weights3:
		case ml::DrShdDataStreamOutType_Weights4:
			NodesUniformBlockLocation = 0;
			ModelUniformBlockLocation = 1;
			break;
		case ml::DrShdDataStreamOutType_MorphBlend:
			BlendValueUniformBlockLocation = 0;
			break;
		case ml::DrShdDataStreamOutType_ParticleMesh:
			ParticleMeshCalcModeDeclarationIndex = Shader->GetDeclarationIndex("CALC_MODE");
			ParticleMeshParamUniformBlockLocation = 0;
			ParticleMeshDataUniformBlockLocation = 1;
			break;
	}
}

void ml::DrShdDataStreamOutShader::SetWeightCount(uint8 InCount)
{
	Shader->SetDeclaration(WeightCountDeclarationIndex, InCount);
}

void ml::DrShdDataStreamOutShader::SetMorphNormals(uint8 InValue)
{
	Shader->SetDeclaration(0, InValue);
}

void ml::DrShdDataStreamOutShader::SetParticleMeshCalcMode(uint32 InValue)
{
	Shader->SetDeclaration(ParticleMeshCalcModeDeclarationIndex, InValue);
}

uint32 ml::DrShdDataStreamOutShader::GetNodesUniformBlockLocation()
{
	return NodesUniformBlockLocation;
}

uint32 ml::DrShdDataStreamOutShader::GetModelUniformBlockLocation()
{
	return ModelUniformBlockLocation;
}

uint32 ml::DrShdDataStreamOutShader::GetBlendValueUniformBlockLocation()
{
	return BlendValueUniformBlockLocation;
}

uint32 ml::DrShdDataStreamOutShader::GetParticleMeshDataUniformBlockLocation()
{
	return ParticleMeshDataUniformBlockLocation;
}

uint32 ml::DrShdDataStreamOutShader::GetParticleMeshParamUniformBlockLocation()
{
	return ParticleMeshParamUniformBlockLocation;
}

void ml::DrShdDataStreamOutShader::BindShader(uint32 InFetchIndex)
{
	Shader->BindShader(InFetchIndex);
}
