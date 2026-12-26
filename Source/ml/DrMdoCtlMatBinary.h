#pragma once

#include "ml.h"

#include "DrMdoCtlBinary.h"

MM_NAMESPACE(ml)
MM_NAMESPACE(bin)

struct DrMdoCtlMatData : DrMdoCtlData
{
	uint32 ModelDataOffset;
	uint32 MaterialDataOffset;
	uint32 MaterialAnimDataOffset;
	uint32 GeometryDataOffset;
	uint32 ShaderDataOffset;
	uint32 TextureDataOffset;
};

MM_NAMESPACE_END()
MM_NAMESPACE_END()
