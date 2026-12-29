#include "State.h"

#include "ColorTarget.h"
#include "DepthStencilTarget.h"
#include "Display.h"
#include "Helpers.h"
#include "PipelineVk.h"
#include "SystemContext.h"

#include <Volk/volk.h>

uint32 grlib::State::GetUniformBlockAlignment()
{
	return grlib::PipelineVk::UniformBlockAlignment;
}

uint32 grlib::State::GetStorageBufferAlignment()
{
	return grlib::PipelineVk::StorageBufferAlignment;
}

void grlib::State::GetSparseTexturePageSize(grlib::Format InFormat, uint32& OutPageSizeX, uint32& OutPageSizeY)
{
	OutPageSizeX = grlib::PipelineVk::SparseTexturePageSizesX[InFormat];
	OutPageSizeY = grlib::PipelineVk::SparseTexturePageSizesY[InFormat];
}

grlib::ColorTarget* grlib::State::GetMainColorTarget()
{
	return grlib::Display::Get().GetMainRenderTarget();
}

void grlib::State::SetMainColorTarget()
{
	SetColorTargetOnly(grlib::Display::Get().GetMainRenderTarget(), true);
}

void grlib::State::ClearTargets()
{
	grlib::PipelineVk::ClearTargets();
}

void grlib::State::SetColorTargetOnly(grlib::ColorTarget* InColorTarget, bool bInSetViewport)
{
	MM_ASSERT(InColorTarget);

	ClearTargets();

	InColorTarget->BindColorTarget();

	if (bInSetViewport)
	{
		SetViewport(InColorTarget->GetViewport());
	}
}

void grlib::State::SetDepthStencilTargetOnly(grlib::DepthStencilTarget* InDepthStencilTarget, bool bInSetViewport)
{
	MM_ASSERT(InDepthStencilTarget);

	ClearTargets();

	InDepthStencilTarget->BindDepthStencilTarget();

	if (bInSetViewport)
	{
		SetViewport(InDepthStencilTarget->GetViewport());
	}
}

void grlib::State::SetTargets(grlib::ColorTarget* InColorTarget, grlib::DepthStencilTarget* InDepthStencilTarget, bool bInSetViewport)
{
	ClearTargets();

	if (InColorTarget)
	{
		InColorTarget->BindColorTarget();
	}

	if (InDepthStencilTarget)
	{
		InDepthStencilTarget->BindDepthStencilTarget();
	}

	if (bInSetViewport)
	{
		if (InColorTarget)
		{
			SetViewport(InColorTarget->GetViewport());
		}
		else if (InDepthStencilTarget)
		{
			SetViewport(InDepthStencilTarget->GetViewport());
		}
	}
}

void grlib::State::SetTargets(grlib::ColorTarget** InColorTargets, uint32 InColorTargetCount, grlib::DepthStencilTarget* InDepthStencilTarget, bool bInSetViewport)
{
	ClearTargets();

	for (uint32 i = 0; i < InColorTargetCount; ++i)
	{
		InColorTargets[i]->BindColorTarget();
	}

	if (InDepthStencilTarget)
	{
		InDepthStencilTarget->BindDepthStencilTarget();
	}

	if (bInSetViewport)
	{
		if (InColorTargetCount > 0)
		{
			SetViewport(InColorTargets[0]->GetViewport());
		}
		else if (InDepthStencilTarget)
		{
			SetViewport(InDepthStencilTarget->GetViewport());
		}
	}
}

void grlib::State::CopyColorTarget(grlib::ColorTarget* InSrcColorTarget, grlib::ColorTarget* InDstColorTarget)
{
	uint16 Width = InSrcColorTarget->GetWidth();
	uint16 Height = InSrcColorTarget->GetHeight();

	MM_ASSERT(InDstColorTarget->GetWidth() == Width and InDstColorTarget->GetHeight() == Height);
	MM_ASSERT(InDstColorTarget->GetFormat() == InSrcColorTarget->GetFormat());

	grlib::PipelineVk::Blit(grlib::PipelineVk::GetRenderCommandBuffer(), InSrcColorTarget->GetImageVk(), Width, Height, InDstColorTarget->GetImageVk(), Width, Height);
	grlib::PipelineVk::Barrier(VK_PIPELINE_STAGE_2_BLIT_BIT, VK_PIPELINE_STAGE_2_ALL_GRAPHICS_BIT);
}

void grlib::State::BarrierColorRead(grlib::ColorTarget* InColorTarget)
{
	if (InColorTarget)
	{
		InColorTarget->BarrierRead();
	}
}

void grlib::State::BarrierColorRead(grlib::ColorTarget** InColorTargets, uint32 InColorTargetCount)
{
	for (uint32 i = 0; i < InColorTargetCount; ++i)
	{
		InColorTargets[i]->BarrierRead();
	}
}

void grlib::State::BarrierDepthStencilRead(grlib::DepthStencilTarget* InDepthStencilTarget)
{
	if (InDepthStencilTarget)
	{
		InDepthStencilTarget->BarrierRead();
	}
}

void grlib::State::BarrierOrderPrimitives()
{
	grlib::PipelineVk::Barrier(VK_PIPELINE_STAGE_2_ALL_GRAPHICS_BIT, VK_PIPELINE_STAGE_2_VERTEX_INPUT_BIT | VK_PIPELINE_STAGE_2_VERTEX_SHADER_BIT);
}

void grlib::State::BarrierOrderFragments()
{
	grlib::PipelineVk::Barrier(VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT | VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT | VK_PIPELINE_STAGE_2_EARLY_FRAGMENT_TESTS_BIT | VK_PIPELINE_STAGE_2_LATE_FRAGMENT_TESTS_BIT, VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT | VK_PIPELINE_STAGE_2_EARLY_FRAGMENT_TESTS_BIT);
}

void grlib::State::BarrierOrderFragmentsByRegion()
{
	grlib::PipelineVk::BarrierByRegion(VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT | VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT | VK_PIPELINE_STAGE_2_EARLY_FRAGMENT_TESTS_BIT | VK_PIPELINE_STAGE_2_LATE_FRAGMENT_TESTS_BIT, VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT | VK_PIPELINE_STAGE_2_EARLY_FRAGMENT_TESTS_BIT);
}

void grlib::State::SetViewport(const grlib::Viewport& InViewport)
{
	grlib::PipelineVk::SetViewport(InViewport.X, InViewport.Y, InViewport.Width, InViewport.Height);
	grlib::PipelineVk::SetScissor(InViewport.X, InViewport.Y, InViewport.Width, InViewport.Height);
}

void grlib::State::SetLineWidth(float InWidth)
{
	grlib::PipelineVk::SetLineWidth(InWidth);
}

void grlib::State::SetPolygonMode(grlib::PolygonMode InPolygonMode)
{
	grlib::PipelineVk::SetPolygonMode(grlib::GetPolygonModeVk(InPolygonMode));
}

void grlib::State::SetCullModeOff()
{
	grlib::PipelineVk::SetCullMode(VK_CULL_MODE_NONE);
}

void grlib::State::SetCullMode(grlib::CullMode InCullMode)
{
	grlib::PipelineVk::SetCullMode(grlib::GetCullModeVk(InCullMode));
}

void grlib::State::SetBlendStateOff()
{
	grlib::PipelineVk::SetBlend(false);
	grlib::PipelineVk::SetLogicOp(false, VK_LOGIC_OP_COPY);
}

void grlib::State::SetBlendState(grlib::BlendFactor InSrcFactor, grlib::BlendFactor InDstFactor, grlib::BlendOp InOp)
{
	grlib::PipelineVk::SetBlend(true);
	grlib::PipelineVk::SetBlendEquation(grlib::GetBlendFactorVk(InSrcFactor), grlib::GetBlendFactorVk(InDstFactor), grlib::GetBlendOpVk(InOp), grlib::GetBlendFactorVk(InSrcFactor), grlib::GetBlendFactorVk(InDstFactor), grlib::GetBlendOpVk(InOp));
	grlib::PipelineVk::SetLogicOp(false, VK_LOGIC_OP_COPY);
}

void grlib::State::SetBlendState(grlib::BlendFactor InSrcColorFactor, grlib::BlendFactor InDstColorFactor, grlib::BlendOp InColorOp, grlib::BlendFactor InSrcAlphaFactor, grlib::BlendFactor InDstAlphaFactor, grlib::BlendOp InAlphaOp)
{
	grlib::PipelineVk::SetBlend(true);
	grlib::PipelineVk::SetBlendEquation(grlib::GetBlendFactorVk(InSrcColorFactor), grlib::GetBlendFactorVk(InDstColorFactor), grlib::GetBlendOpVk(InColorOp), grlib::GetBlendFactorVk(InSrcAlphaFactor), grlib::GetBlendFactorVk(InDstAlphaFactor), grlib::GetBlendOpVk(InAlphaOp));
	grlib::PipelineVk::SetLogicOp(false, VK_LOGIC_OP_COPY);
}

void grlib::State::SetBlendState(grlib::LogicOp InLogicOp)
{
	grlib::PipelineVk::SetBlend(false);
	grlib::PipelineVk::SetLogicOp(true, grlib::GetLogicOpVk(InLogicOp));
}

void grlib::State::SetBlendState(uint32 InIndex, grlib::BlendFactor InSrcFactor, grlib::BlendFactor InDstFactor, grlib::BlendOp InOp)
{
	grlib::PipelineVk::SetBlend(InIndex, true);
	grlib::PipelineVk::SetBlendEquation(InIndex, grlib::GetBlendFactorVk(InSrcFactor), grlib::GetBlendFactorVk(InDstFactor), grlib::GetBlendOpVk(InOp), grlib::GetBlendFactorVk(InSrcFactor), grlib::GetBlendFactorVk(InDstFactor), grlib::GetBlendOpVk(InOp));
}

void grlib::State::SetBlendState(uint32 InIndex, grlib::BlendFactor InSrcColorFactor, grlib::BlendFactor InDstColorFactor, grlib::BlendOp InColorOp, grlib::BlendFactor InSrcAlphaFactor, grlib::BlendFactor InDstAlphaFactor, grlib::BlendOp InAlphaOp)
{
	grlib::PipelineVk::SetBlend(InIndex, true);
	grlib::PipelineVk::SetBlendEquation(InIndex, grlib::GetBlendFactorVk(InSrcColorFactor), grlib::GetBlendFactorVk(InDstColorFactor), grlib::GetBlendOpVk(InColorOp), grlib::GetBlendFactorVk(InSrcAlphaFactor), grlib::GetBlendFactorVk(InDstAlphaFactor), grlib::GetBlendOpVk(InAlphaOp));
}

void grlib::State::SetDepthState(bool bInDepthTest, bool bInDepthWrite, grlib::ComparisonFunc InDepthFunc)
{
	if (bInDepthTest)
	{
		grlib::PipelineVk::SetDepthTest(true);
		grlib::PipelineVk::SetDepthWrite(bInDepthWrite);
		grlib::PipelineVk::SetDepthCompareOp(grlib::GetCompareOpVk(InDepthFunc));
	}
	else if (bInDepthWrite)
	{
		grlib::PipelineVk::SetDepthTest(true);
		grlib::PipelineVk::SetDepthWrite(true);
		grlib::PipelineVk::SetDepthCompareOp(grlib::GetCompareOpVk(grlib::ComparisonFunc_Always));
	}
	else
	{
		grlib::PipelineVk::SetDepthTest(false);
		grlib::PipelineVk::SetDepthWrite(false);
		grlib::PipelineVk::SetDepthCompareOp(grlib::GetCompareOpVk(grlib::ComparisonFunc_Always));
	}
}

void grlib::State::SetStencilState(bool bInStencilTest, grlib::ComparisonFunc InStencilFunc, uint8 InStencilValue, uint8 InStencilTestMask, uint8 InStencilWriteMask, grlib::StencilOp InDepthPassStencilOp, grlib::StencilOp InDepthFailStencilOp, grlib::StencilOp InFailStencilOp)
{
	if (bInStencilTest)
	{
		grlib::PipelineVk::SetStencilTest(true);
		grlib::PipelineVk::SetStencilReference(InStencilValue);
		grlib::PipelineVk::SetStencilCompareMask(InStencilTestMask);
		grlib::PipelineVk::SetStencilWriteMask(InStencilWriteMask);
		grlib::PipelineVk::SetStencilOp(grlib::GetStencilOpVk(InDepthPassStencilOp), grlib::GetStencilOpVk(InDepthFailStencilOp), grlib::GetStencilOpVk(InFailStencilOp), grlib::GetCompareOpVk(InStencilFunc));
	}
	else
	{
		grlib::PipelineVk::SetStencilTest(false);
	}
}

void grlib::State::SetDepthStateOff()
{
	grlib::PipelineVk::SetDepthTest(false);
	grlib::PipelineVk::SetDepthWrite(false);
}

void grlib::State::SetStencilStateOff()
{
	grlib::PipelineVk::SetStencilTest(false);
}

void grlib::State::SetDepthClamp(bool bInEnable)
{
	grlib::PipelineVk::SetDepthClamp(bInEnable);
}

void grlib::State::SetRasterizerDiscard(bool bInEnable)
{
	grlib::PipelineVk::SetRasterizerDiscard(bInEnable);
}

void grlib::State::SetColorWriteBitmap(uint32 InBitmap)
{
	grlib::PipelineVk::SetColorWrite(InBitmap);
}

void grlib::State::SetColorWrite(bool bInEnable)
{
	grlib::PipelineVk::SetColorWrite(bInEnable, bInEnable, bInEnable, bInEnable);
}

void grlib::State::SetColorWrite(bool bInRed, bool bInGreen, bool bInBlue, bool bInAlpha)
{
	grlib::PipelineVk::SetColorWrite(bInRed, bInGreen, bInBlue, bInAlpha);
}

void grlib::State::SetColorWrite(uint32 InBuffer, bool bInRed, bool bInGreen, bool bInBlue, bool bInAlpha)
{
	grlib::PipelineVk::SetColorWrite(InBuffer, bInRed, bInGreen, bInBlue, bInAlpha);
}

#ifndef SWITCH2_EDITION
void grlib::State::BeginStreamOut(grlib::PrimitiveType InPrimitiveType)
{
	grlib::PipelineVk::BeginStreamOut();
}

void grlib::State::EndStreamOut()
{
	grlib::PipelineVk::EndStreamOut();
}
#endif

void grlib::State::Draw(grlib::PrimitiveType InPrimitiveType, uint32 InCount)
{
	grlib::PipelineVk::SetPrimitiveTopology(grlib::GetPrimitiveTopologyVk(InPrimitiveType));
	grlib::PipelineVk::Draw(InCount);
}

void grlib::State::DrawIndexed(grlib::PrimitiveType InPrimitiveType, uint32 InStart, uint32 InCount)
{
	grlib::PipelineVk::SetPrimitiveTopology(grlib::GetPrimitiveTopologyVk(InPrimitiveType));
	grlib::PipelineVk::DrawIndexed(InStart, InCount);
}

void grlib::State::DrawInstanced(grlib::PrimitiveType InPrimitiveType, uint32 InCount, uint32 InInstanceCount)
{
	grlib::PipelineVk::SetPrimitiveTopology(grlib::GetPrimitiveTopologyVk(InPrimitiveType));
	grlib::PipelineVk::DrawInstanced(InCount, InInstanceCount);
}

void grlib::State::DrawIndexedInstanced(grlib::PrimitiveType InPrimitiveType, uint32 InStart, uint32 InCount, uint32 InInstanceCount)
{
	grlib::PipelineVk::SetPrimitiveTopology(grlib::GetPrimitiveTopologyVk(InPrimitiveType));
	grlib::PipelineVk::DrawIndexedInstanced(InStart, InCount, InInstanceCount);
}
