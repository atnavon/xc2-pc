#include "DrMdoMorphParamsData.h"

#include "DrManager.h"
#include "DrMdoEtcParamData.h"
#include "DrMdoGeometryBinary.h"
#include "DrMdoGeometryData.h"
#include "DrMdoModelBinary.h"
#include "DrShdDataManager.h"
#include "DrShdDataStreamOutShader.h"
#include "DrShdManager.h"

#include "grlib/BufferWriter.h"
#include "grlib/ImmediateUniformBlock.h"
#include "grlib/State.h"

#include "mm/PackedBufferBuilder.h"

void ml::DrMdoMorphParamsData::Reserve(mm::PackedBufferBuilder& InBuilder, const ml::bin::DrMdoModelData* InBinModelData)
{
	const ml::bin::DrMdoMorphParamsData* BinMorphParamsData = mm::Mem::Offset<ml::bin::DrMdoMorphParamsData>(InBinModelData, InBinModelData->MorphParamsDataOffset);

	InBuilder.Reserve<ml::DrMdoMorphParamsData>();
	InBuilder.Reserve<ml::DrMdoMorphParam>(BinMorphParamsData->ParamCount);
}

ml::DrMdoMorphParamsData* ml::DrMdoMorphParamsData::Create(mm::PackedBufferBuilder& InBuilder, const ml::bin::DrMdoModelData* InBinModelData)
{
	const ml::bin::DrMdoMorphParamsData* BinMorphParamsData = mm::Mem::Offset<ml::bin::DrMdoMorphParamsData>(InBinModelData, InBinModelData->MorphParamsDataOffset);
	const ml::bin::DrMdoMorphParam* BinMorphParams = mm::Mem::Offset<ml::bin::DrMdoMorphParam>(BinMorphParamsData, BinMorphParamsData->ParamsOffset);

	ml::DrMdoMorphParamsData* MorphParamsData = InBuilder.Add<ml::DrMdoMorphParamsData>();

	MorphParamsData->Params = InBuilder.AddMany<ml::DrMdoMorphParam>(BinMorphParamsData->ParamCount);
	MorphParamsData->ParamCount = BinMorphParamsData->ParamCount;
	MorphParamsData->bBlendOld = BinMorphParamsData->Flags & ml::bin::DrMdoMorphParamsDataFlag_BlendOld;

	for (uint32 i = 0; i < BinMorphParamsData->ParamCount; ++i)
	{
		const ml::bin::DrMdoMorphParam* BinParam = &BinMorphParams[i];
		ml::DrMdoMorphParam& Param = MorphParamsData->Params[i];

		Param.BinParam = BinParam;
		Param.Name = mm::Mem::Offset<char>(BinMorphParamsData, BinParam->NameOffset);
		Param.EtcParamName = mm::Mem::Offset<char>(BinMorphParamsData, BinParam->EtcParamNameOffset);
	}

	return MorphParamsData;
}

void ml::DrMdoMorphParamsData::Update(ml::DrMdoGeometryData* InGeometryData, grlib::BufferArray1* InMorphBufferArray, ml::DrMdoEtcParamData* InEtcParamData)
{
	UpdateParams(InEtcParamData);

	ml::DrMdoMorphState NewState = CheckState();

	if (NewState != ml::DrMdoMorphState_Unchanged)
	{
		BlendDefault(InGeometryData, InMorphBufferArray);

		if (NewState == ml::DrMdoMorphState_Blend)
		{
			Blend(InGeometryData, InMorphBufferArray);
		}

		bBlended = true;

		CommitParams();
	}
	else if (bBlended)
	{
		if (bBlendOld)
		{
			BlendOld(InGeometryData, InMorphBufferArray);
		}

		bBlended = false;
	}
}

void ml::DrMdoMorphParamsData::UpdateParams(ml::DrMdoEtcParamData* InEtcParamData)
{
	for (uint32 i = 0; i < ParamCount; ++i)
	{
		ml::DrMdoMorphParam& Param = Params[i];

		if (Param.BinParam->Type == ml::bin::DrMdoMorphParamType_EtcParam)
		{
			Param.PendingValue = InEtcParamData->GetParamValue(Param.BinParam->EtcParamIndex);
		}
	}
}

void ml::DrMdoMorphParamsData::CommitParams()
{
	for (uint32 i = 0; i < ParamCount; ++i)
	{
		ml::DrMdoMorphParam& Param = Params[i];

		Param.CommittedValue = Param.PendingValue;
	}
}

ml::DrMdoMorphState ml::DrMdoMorphParamsData::CheckState()
{
	bool bAnyChanged = false;
	bool bAnyBlend = false;

	for (uint32 i = 0; i < ParamCount; ++i)
	{
		const ml::DrMdoMorphParam& Param = Params[i];

		if (Param.CommittedValue == Param.PendingValue)
		{
			if (Param.PendingValue != 0)
			{
				bAnyBlend = true;

				if (bAnyChanged)
				{
					return ml::DrMdoMorphState_Blend;
				}
			}
		}
		else
		{
			bAnyChanged = true;

			if (bAnyBlend or Param.PendingValue != 0)
			{
				return ml::DrMdoMorphState_Blend;
			}
		}
	}

	if (bAnyChanged)
	{
		return ml::DrMdoMorphState_Reset;
	}
	else
	{
		return ml::DrMdoMorphState_Unchanged;
	}
}

void ml::DrMdoMorphParamsData::BlendDefault(ml::DrMdoGeometryData* InGeometryData, grlib::BufferArray1* InMorphBufferArray)
{
	GRL_DRAW_SCOPE("Blend default");

	const ml::bin::DrMdoGeometryData* BinGeometryData = InGeometryData->GetBinGeometryData();
	const ml::bin::DrMdoMorphData* BinMorphData = mm::Mem::Offset<ml::bin::DrMdoMorphData>(BinGeometryData, BinGeometryData->MorphDataOffset);

	grlib::State::SetRasterizerDiscard(true);

	ml::DrShdDataStreamOutShader& StreamOutShader = ml::DrManager::Get().GetShaderManager().GetDataManager().GetStreamOutShader(ml::DrShdDataStreamOutType_MorphSet);

	uint32 NormalsDeclarationValue = NO_INDEX;

	for (uint32 i = 0; i < BinMorphData->GroupCount; ++i)
	{
		const ml::bin::DrMdoMorphGroup* BinMorphGroup = mm::Mem::Offset<ml::bin::DrMdoMorphGroup>(BinGeometryData, BinMorphData->GroupsOffset, i);
		const ml::bin::DrMdoMorphBuffer* BinSourceMorphBuffer = mm::Mem::Offset<ml::bin::DrMdoMorphBuffer>(BinGeometryData, BinMorphData->BuffersOffset, BinMorphGroup->FirstBufferIndex + 1);

		if (NormalsDeclarationValue != BinMorphGroup->NormalsDeclarationValue)
		{
			NormalsDeclarationValue = BinMorphGroup->NormalsDeclarationValue;

			StreamOutShader.SetMorphNormals(BinMorphGroup->NormalsDeclarationValue);
			StreamOutShader.BindShader(0);
		}

		grlib::Buffer1* TargetBuffer = InMorphBufferArray->Get(BinMorphGroup->FirstBufferIndex);
		grlib::Buffer1* SourceBuffer = InMorphBufferArray->Get(BinMorphGroup->FirstBufferIndex + 1);

		TargetBuffer->BindStorageBuffer(0);
		SourceBuffer->BindVertexBuffer(0, 0, BinSourceMorphBuffer->DataStride);

		grlib::State::Draw(grlib::PrimitiveType_PointList, BinSourceMorphBuffer->DataCount);
	}

	grlib::State::SetRasterizerDiscard(false);
	grlib::State::BarrierOrderPrimitives();
}

void ml::DrMdoMorphParamsData::BlendOld(ml::DrMdoGeometryData* InGeometryData, grlib::BufferArray1* InMorphBufferArray)
{
	GRL_DRAW_SCOPE("Blend old");

	const ml::bin::DrMdoGeometryData* BinGeometryData = InGeometryData->GetBinGeometryData();
	const ml::bin::DrMdoMorphData* BinMorphData = mm::Mem::Offset<ml::bin::DrMdoMorphData>(BinGeometryData, BinGeometryData->MorphDataOffset);

	grlib::State::SetRasterizerDiscard(true);

	ml::DrShdDataStreamOutShader& StreamOutShader = ml::DrManager::Get().GetShaderManager().GetDataManager().GetStreamOutShader(ml::DrShdDataStreamOutType_MorphSetOld);

	StreamOutShader.BindShader(0);

	for (uint32 i = 0; i < BinMorphData->GroupCount; ++i)
	{
		const ml::bin::DrMdoMorphGroup* BinMorphGroup = mm::Mem::Offset<ml::bin::DrMdoMorphGroup>(BinGeometryData, BinMorphData->GroupsOffset, i);
		const ml::bin::DrMdoMorphBuffer* BinSourceMorphBuffer = mm::Mem::Offset<ml::bin::DrMdoMorphBuffer>(BinGeometryData, BinMorphData->BuffersOffset, BinMorphGroup->FirstBufferIndex + 1);
		grlib::Buffer1* TargetBuffer = InMorphBufferArray->Get(BinMorphGroup->FirstBufferIndex);
		grlib::Buffer1* SourceBuffer = InMorphBufferArray->Get(BinMorphGroup->FirstBufferIndex + 1);

		TargetBuffer->BindStorageBuffer(0);
		SourceBuffer->BindVertexBuffer(0, 0, BinSourceMorphBuffer->DataStride);

		grlib::State::Draw(grlib::PrimitiveType_PointList, BinSourceMorphBuffer->DataCount);
	}

	grlib::State::SetRasterizerDiscard(false);
	grlib::State::BarrierOrderPrimitives();
}

void ml::DrMdoMorphParamsData::Blend(ml::DrMdoGeometryData* InGeometryData, grlib::BufferArray1* InMorphBufferArray)
{
	GRL_DRAW_SCOPE("Blend");

	const ml::bin::DrMdoGeometryData* BinGeometryData = InGeometryData->GetBinGeometryData();
	const ml::bin::DrMdoMorphData* BinMorphData = mm::Mem::Offset<ml::bin::DrMdoMorphData>(BinGeometryData, BinGeometryData->MorphDataOffset);

	grlib::State::SetRasterizerDiscard(true);

	ml::DrShdDataStreamOutShader& StreamOutShader = ml::DrManager::Get().GetShaderManager().GetDataManager().GetStreamOutShader(ml::DrShdDataStreamOutType_MorphBlend);
	grlib::ImmediateUniformBlock ValueUniformBlock;
	uint32 NormalsDeclarationValue = NO_INDEX;

	for (uint32 i = 0; i < BinMorphData->GroupCount; ++i)
	{
		const ml::bin::DrMdoMorphGroup* BinMorphGroup = mm::Mem::Offset<ml::bin::DrMdoMorphGroup>(BinGeometryData, BinMorphData->GroupsOffset, i);

		if (NormalsDeclarationValue != BinMorphGroup->NormalsDeclarationValue)
		{
			NormalsDeclarationValue = BinMorphGroup->NormalsDeclarationValue;

			StreamOutShader.SetMorphNormals(BinMorphGroup->NormalsDeclarationValue);
			StreamOutShader.BindShader(0);
		}

		grlib::Buffer1* TargetBuffer = InMorphBufferArray->Get(BinMorphGroup->FirstBufferIndex);

		TargetBuffer->BindStorageBuffer(0);

		for (uint32 j = 0; j < BinMorphGroup->ParamCount; ++j)
		{
			const ml::bin::DrMdoMorphBuffer* BinSourceMorphBuffer = mm::Mem::Offset<ml::bin::DrMdoMorphBuffer>(BinGeometryData, BinMorphData->BuffersOffset, BinMorphGroup->FirstBufferIndex + 2 + j);

			if (BinSourceMorphBuffer->DataCount > 0)
			{
				const uint16* BinParamIndex = mm::Mem::Offset<uint16>(BinGeometryData, BinMorphGroup->ParamIndicesOffset, j);
				const ml::DrMdoMorphParam& Param = Params[*BinParamIndex];

				if (Param.PendingValue != 0)
				{
					GRL_DRAW_MARKER(Param.Name);

					grlib::BufferWriter Writer(ValueUniformBlock.Begin(sizeof(mm::Vec4)));

					Writer.Vec4(Param.PendingValue, 0, 0, 0);

					ValueUniformBlock.End(StreamOutShader.GetBlendValueUniformBlockLocation());

					grlib::Buffer1* SourceBuffer = InMorphBufferArray->Get(BinMorphGroup->FirstBufferIndex + 2 + j);

					SourceBuffer->BindVertexBuffer(0, 0, BinSourceMorphBuffer->DataStride);

					grlib::State::Draw(grlib::PrimitiveType_PointList, BinSourceMorphBuffer->DataCount);
					grlib::State::BarrierOrderPrimitives();
				}
			}
		}
	}

	grlib::State::SetRasterizerDiscard(false);
}

void ml::DrMdoMorphParamsData::SetParamValue(uint32 InIndex, float InValue)
{
	MM_ASSERT(InIndex < ParamCount);

	Params[InIndex].PendingValue = InValue;
}

uint32 ml::DrMdoMorphParamsData::GetParamCount() const
{
	return ParamCount;
}

float ml::DrMdoMorphParamsData::GetParamValue(uint32 InIndex) const
{
	MM_ASSERT(InIndex < ParamCount);

	return Params[InIndex].PendingValue;
}
