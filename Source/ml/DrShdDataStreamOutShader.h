#pragma once

#include "ml.h"

MM_NAMESPACE(ml)

enum DrShdDataStreamOutType : uint32
{
	DrShdDataStreamOutType_Weights4,
	DrShdDataStreamOutType_Weights3,
	DrShdDataStreamOutType_Weights2,
	DrShdDataStreamOutType_Weights1,
	DrShdDataStreamOutType_WeightsNum,
	DrShdDataStreamOutType_MorphSet,
	DrShdDataStreamOutType_MorphBlend,
	DrShdDataStreamOutType_ParticleMesh,
	DrShdDataStreamOutType_MorphSetOld,
	DrShdDataStreamOutType_COUNT,
};

class DrShdDataStreamOutShader : public mm::NoCopy
{
public:
	explicit DrShdDataStreamOutShader(ml::DrShdDataShader* InShader, ml::DrShdDataStreamOutType InType);
	void SetWeightCount(uint8 InCount);
	void SetMorphNormals(uint8 InValue);
	void SetParticleMeshCalcMode(uint32 InValue);
	uint32 GetNodesUniformBlockLocation();
	uint32 GetModelUniformBlockLocation();
	uint32 GetBlendValueUniformBlockLocation();
	uint32 GetParticleMeshDataUniformBlockLocation();
	uint32 GetParticleMeshParamUniformBlockLocation();
	void BindShader(uint32 InFetchIndex);

private:
	ml::DrShdDataShader* Shader = nullptr;
	ml::DrShdDataStreamOutType Type;
	uint32 WeightCountDeclarationIndex = NO_INDEX;
	uint32 ParticleMeshCalcModeDeclarationIndex = NO_INDEX;
	uint32 ModelUniformBlockLocation = NO_INDEX;
	uint32 NodesUniformBlockLocation = NO_INDEX;
	uint32 BlendValueUniformBlockLocation = NO_INDEX;
	uint32 ParticleMeshDataUniformBlockLocation = NO_INDEX;
	uint32 ParticleMeshParamUniformBlockLocation = NO_INDEX;
};

MM_NAMESPACE_END()
