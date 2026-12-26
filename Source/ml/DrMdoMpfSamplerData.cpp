#include "DrMdoMpfSamplerData.h"

#include "DrManager.h"
#include "DrMdoMpfBinary.h"

#include "grlib/Sampler.h"

ml::DrMdoMpfSamplerData::~DrMdoMpfSamplerData()
{
	Finalize();
}

void ml::DrMdoMpfSamplerData::Initialize(const ml::bin::DrMdoMpfMaterial* InBinMaterial)
{
	Finalize();

	for (uint32 i = 0; i < ml::DrMdoMpfSamplerType_COUNT; ++i)
	{
		ml::bin::DrMdoMpfSamplerFlags SamplerFlags = ml::bin::DrMdoMpfSamplerFlag_None;

		switch (i)
		{
			case ml::DrMdoMpfSamplerType_Color:
				SamplerFlags = InBinMaterial->ColorSamplerFlags;
				break;
			case ml::DrMdoMpfSamplerType_Mask:
				SamplerFlags = InBinMaterial->MaskSamplerFlags;
				break;
			case ml::DrMdoMpfSamplerType_Normal:
				SamplerFlags = InBinMaterial->NormalSamplerFlags;
				break;
		}

		grlib::TextureAddress AddressU;
		grlib::TextureAddress AddressV;
		grlib::TextureMinFilter MinFilter;
		grlib::TextureMagFilter MagFilter;

		if (SamplerFlags & ml::bin::DrMdoMpfSamplerFlag_RepeatU)
		{
			AddressU = grlib::TextureAddress_Repeat;
		}
		else if (SamplerFlags & ml::bin::DrMdoMpfSamplerFlag_MirrorU)
		{
			AddressU = grlib::TextureAddress_MirrorRepeat;
		}
		else
		{
			AddressU = grlib::TextureAddress_ClampToEdge;
		}

		if (SamplerFlags & ml::bin::DrMdoMpfSamplerFlag_RepeatV)
		{
			AddressV = grlib::TextureAddress_Repeat;
		}
		else if (SamplerFlags & ml::bin::DrMdoMpfSamplerFlag_MirrorV)
		{
			AddressV = grlib::TextureAddress_MirrorRepeat;
		}
		else
		{
			AddressV = grlib::TextureAddress_ClampToEdge;
		}

		if (SamplerFlags & ml::bin::DrMdoMpfSamplerFlag_Point)
		{
			MinFilter = grlib::TextureMinFilter_Point_MipPoint;
			MagFilter = grlib::TextureMagFilter_Point;
		}
		else
		{
			MinFilter = grlib::TextureMinFilter_Linear_MipLinear;
			MagFilter = grlib::TextureMagFilter_Linear;
		}

		Samplers[i] = mm::New<grlib::Sampler>(MM_TAG_ALLOC(ml::DrManager::Get().GetClassMem()));
		Samplers[i]->Initialize(AddressU, AddressV, grlib::TextureAddress_ClampToEdge, MinFilter, MagFilter, 1, 0.0f);
	}
}

void ml::DrMdoMpfSamplerData::Finalize()
{
	for (uint32 i = 0; i < ml::DrMdoMpfSamplerType_COUNT; ++i)
	{
		mm::SafeDelete(ml::DrManager::Get().GetClassMem(), Samplers[i]);
	}
}

grlib::Sampler* ml::DrMdoMpfSamplerData::GetSampler(ml::DrMdoMpfSamplerType InType)
{
	return Samplers[InType];
}
