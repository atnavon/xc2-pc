#include "DrMdoSamplerData.h"

#include "DrManager.h"
#include "DrMdoMaterialBinary.h"

#include "grlib/Sampler.h"

#include "mm/PackedBufferBuilder.h"

ml::DrMdoSamplerData::DrMdoSamplerData(const void* InBinSamplerData, float InLodBias)
{
	BinSamplerData = mm::Cast<ml::bin::DrMdoMaterialSamplerData>(InBinSamplerData);
	LodBias = InLodBias;

	Initialize();
}

ml::DrMdoSamplerData::~DrMdoSamplerData()
{
	Finalize();
}

uint32 ml::DrMdoSamplerData::AddRef()
{
	RefCount++;

	return RefCount;
}

uint32 ml::DrMdoSamplerData::DecRef()
{
	if (RefCount > 0)
	{
		--RefCount;
	}

	return RefCount;
}

void ml::DrMdoSamplerData::Initialize()
{
	Finalize();

	SamplerCount = BinSamplerData->SamplerCount;

	mm::PackedBufferBuilder Builder;

	Builder.Reserve<grlib::Sampler>(SamplerCount);

	WorkBuffer = Builder.Allocate(MM_TAG_ALLOC(ml::DrManager::Get().GetClassMem()));

	Samplers = Builder.AddMany<grlib::Sampler>(SamplerCount);

	InitializeSamplers();
}

void ml::DrMdoSamplerData::Finalize()
{
	if (not WorkBuffer)
	{
		return;
	}

	FinalizeSamplers();

	mm::SafeFree(ml::DrManager::Get().GetClassMem(), WorkBuffer);
}

void ml::DrMdoSamplerData::InitializeSamplers()
{
	uint32 AnisotropyMax = ml::DrManager::Get().GetAnisotropyMax();

	for (uint32 i = 0; i < SamplerCount; ++i)
	{
		const ml::bin::DrMdoMaterialSampler* BinSampler = mm::Mem::Offset<ml::bin::DrMdoMaterialSampler>(BinSamplerData, BinSamplerData->SamplersOffset, i);

		grlib::TextureAddress AddressU;
		grlib::TextureAddress AddressV;
		grlib::TextureAddress AddressW;
		grlib::TextureMinFilter MinFilter;
		grlib::TextureMagFilter MagFilter;
		uint32 Anisotropy = 1;

		if (BinSampler->Flags & ml::bin::DrMdoMaterialSamplerFlag_Clamp3D)
		{
			AddressU = grlib::TextureAddress_ClampToEdge;
			AddressV = grlib::TextureAddress_ClampToEdge;
			AddressW = grlib::TextureAddress_ClampToEdge;
			MinFilter = grlib::TextureMinFilter_Linear;
			MagFilter = grlib::TextureMagFilter_Linear;
		}
		else if (BinSampler->Flags & ml::bin::DrMdoMaterialSamplerFlag_Repeat3D)
		{
			AddressU = grlib::TextureAddress_Repeat;
			AddressV = grlib::TextureAddress_Repeat;
			AddressW = grlib::TextureAddress_Repeat;
			MinFilter = grlib::TextureMinFilter_Linear;
			MagFilter = grlib::TextureMagFilter_Linear;
		}
		else
		{
			if (BinSampler->Flags & ml::bin::DrMdoMaterialSamplerFlag_RepeatU)
			{
				AddressU = grlib::TextureAddress_Repeat;
			}
			else if (BinSampler->Flags & ml::bin::DrMdoMaterialSamplerFlag_MirrorU)
			{
				AddressU = grlib::TextureAddress_MirrorRepeat;
			}
			else
			{
				AddressU = grlib::TextureAddress_ClampToEdge;
			}

			if (BinSampler->Flags & ml::bin::DrMdoMaterialSamplerFlag_RepeatV)
			{
				AddressV = grlib::TextureAddress_Repeat;
			}
			else if (BinSampler->Flags & ml::bin::DrMdoMaterialSamplerFlag_MirrorV)
			{
				AddressV = grlib::TextureAddress_MirrorRepeat;
			}
			else
			{
				AddressV = grlib::TextureAddress_ClampToEdge;
			}

			AddressW = grlib::TextureAddress_ClampToEdge;

			if (BinSampler->Flags & ml::bin::DrMdoMaterialSamplerFlag_NoMipmap)
			{
				if (BinSampler->Flags & ml::bin::DrMdoMaterialSamplerFlag_Point)
				{
					MinFilter = grlib::TextureMinFilter_Point;
					MagFilter = grlib::TextureMagFilter_Point;
				}
				else
				{
					MinFilter = grlib::TextureMinFilter_Linear;
					MagFilter = grlib::TextureMagFilter_Linear;
				}
			}
			else
			{
				if (BinSampler->Flags & ml::bin::DrMdoMaterialSamplerFlag_Point)
				{
					MinFilter = grlib::TextureMinFilter_Point_MipPoint;
					MagFilter = grlib::TextureMagFilter_Point;
				}
				else
				{
					MinFilter = grlib::TextureMinFilter_Linear_MipLinear;
					MagFilter = grlib::TextureMagFilter_Linear;
					Anisotropy = AnisotropyMax;
				}
			}
		}

		Samplers[i].Initialize(AddressU, AddressV, AddressW, MinFilter, MagFilter, Anisotropy, BinSampler->LodBias + LodBias);
	}
}

void ml::DrMdoSamplerData::FinalizeSamplers()
{
	for (uint32 i = 0; i < SamplerCount; ++i)
	{
		Samplers[i].Finalize();
	}
}

void ml::DrMdoSamplerData::SetLodBias(float InLodBias)
{
	if (LodBias == InLodBias)
	{
		return;
	}

	LodBias = InLodBias;

	FinalizeSamplers();
	InitializeSamplers();
}

const ml::bin::DrMdoMaterialSamplerData* ml::DrMdoSamplerData::GetBinSamplerData()
{
	return BinSamplerData;
}

grlib::Sampler* ml::DrMdoSamplerData::GetSampler(uint32 InIndex)
{
	MM_ASSERT(InIndex < SamplerCount);

	return &Samplers[InIndex];
}
