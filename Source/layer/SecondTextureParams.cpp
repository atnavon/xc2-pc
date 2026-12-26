#include "SecondTextureParams.h"

#include "Manager.h"
#include "ObjBinary.h"
#include "ObjUtil.h"
#include "RenderManager.h"
#include "TextureData.h"
#include "TextureManager.h"

#include "grlib/BufferWriter.h"

layer::SecondTextureParams::SecondTextureParams(const void* InBinData)
{
	BinData = mm::Cast<layer::bin::Def>(InBinData);

	if (BinData->TextureDataOffset)
	{
		TextureData = layer::Manager::Get().GetRenderManager().GetTextureManager().CreateTextureData(mm::Mem::Offset<layer::bin::TextureData>(BinData, BinData->TextureDataOffset));
	}

	if (BinData->Flags & layer::bin::DefFlag_Icon)
	{
		const layer::bin::DefIconData* BinIconData = mm::Mem::Offset<layer::bin::DefIconData>(BinData, BinData->IconDataOffset);

		IconCount = BinIconData->IconCount;
	}
}

layer::SecondTextureParams::~SecondTextureParams()
{
	mm::Release(TextureData);
}

void layer::SecondTextureParams::InitResources()
{
	if (TextureData)
	{
		TextureData->InitResources();
	}

	UniformBlock.Initialize(layer::ObjUtil::GetUniformBlockSize(10), grlib::BufferUsageFlag_Uniform, grlib::BufferAccessFlag_Write);
}

void layer::SecondTextureParams::Update()
{
	grlib::BufferWriter Writer(UniformBlock.GetBuffer());

	if (IconCount != 0)
	{
		const layer::bin::DefIconData* BinIconData = mm::Mem::Offset<layer::bin::DefIconData>(BinData, BinData->IconDataOffset);
		const layer::bin::DefIcon* BinIcon = mm::Mem::Offset<layer::bin::DefIcon>(BinIconData, BinIconData->IconsOffset, IconIndex);

		Writer.Vec4(BinIcon->UVSize.x, BinIcon->UVSize.y, BinIcon->UVPos.x, BinIcon->UVPos.y);
	}
	else
	{
		Writer.Vec4(1.0f, 1.0f, 0.0f, 0.0f);
	}

	Writer.Vec4(BlendFactor, 0.0f, 0.0f, 0.0f);

	UniformBlock.Flush();
}

grlib::Texture* layer::SecondTextureParams::GetTexture()
{
	return TextureData->GetTexture(0);
}
