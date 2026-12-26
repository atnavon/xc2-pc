#pragma once

#include "ml.h"

MM_NAMESPACE(ml)
MM_NAMESPACE(bin)

enum DrMdoCtlMagic : uint32
{
	DrMdoCtlMagic_Nom = 'MXMD',
	DrMdoCtlMagic_Pos = 'SIMD',
	DrMdoCtlMagic_Mpf = 'MEMD',
	DrMdoCtlMagic_Seam = 'MSMD',
	DrMdoCtlMagic_Cld = 'DLMC',
};

struct DrMdoCtlData
{
	DrMdoCtlMagic Magic;
	uint32 Version;
};

MM_NAMESPACE_END()
MM_NAMESPACE_END()
