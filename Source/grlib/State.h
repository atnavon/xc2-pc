#pragma once

#include "grlib.h"

MM_NAMESPACE(grlib)

class State : public mm::NoInstance
{
public:
	static uint32 GetUniformBlockAlignment();
	static uint32 GetStorageBufferAlignment();
	static void GetSparseTexturePageSize(grlib::Format InFormat, uint32& OutPageSizeX, uint32& OutPageSizeY);
	static grlib::ColorTarget* GetMainColorTarget();
	static void SetMainColorTarget();
	static void ClearTargets();
	static void SetColorTargetOnly(grlib::ColorTarget* InColorTarget, bool bInSetViewport);
	static void SetDepthStencilTargetOnly(grlib::DepthStencilTarget* InDepthStencilTarget, bool bInSetViewport);
	static void SetTargets(grlib::ColorTarget* InColorTarget, grlib::DepthStencilTarget* InDepthStencilTarget, bool bInSetViewport);
	static void SetTargets(grlib::ColorTarget** InColorTargets, uint32 InColorTargetCount, grlib::DepthStencilTarget* InDepthStencilTarget, bool bInSetViewport);
	static void CopyColorTarget(grlib::ColorTarget* InSrcColorTarget, grlib::ColorTarget* InDstColorTarget);
	static void BarrierColorRead(grlib::ColorTarget* InColorTarget);
	static void BarrierColorRead(grlib::ColorTarget** InColorTargets, uint32 InColorTargetCount);
	static void BarrierDepthStencilRead(grlib::DepthStencilTarget* InDepthStencilTarget);
	static void BarrierOrderPrimitives();
	static void BarrierOrderFragments();
	static void BarrierOrderFragmentsByRegion();
	static void SetViewport(const grlib::Viewport& InViewport);
	static void SetLineWidth(float InWidth);
	static void SetPolygonMode(grlib::PolygonMode InPolygonMode);
	static void SetCullModeOff();
	static void SetCullMode(grlib::CullMode InCullMode);
	static void SetBlendStateOff();
	static void SetBlendState(grlib::BlendFactor InSrcFactor, grlib::BlendFactor InDstFactor, grlib::BlendOp InOp);
	static void SetBlendState(grlib::BlendFactor InSrcColorFactor, grlib::BlendFactor InDstColorFactor, grlib::BlendOp InColorOp, grlib::BlendFactor InSrcAlphaFactor, grlib::BlendFactor InDstAlphaFactor, grlib::BlendOp InAlphaOp);
	static void SetBlendState(grlib::LogicOp InLogicOp);
	static void SetBlendState(uint32 InIndex, grlib::BlendFactor InSrcFactor, grlib::BlendFactor InDstFactor, grlib::BlendOp InOp);
	static void SetBlendState(uint32 InIndex, grlib::BlendFactor InSrcColorFactor, grlib::BlendFactor InDstColorFactor, grlib::BlendOp InColorOp, grlib::BlendFactor InSrcAlphaFactor, grlib::BlendFactor InDstAlphaFactor, grlib::BlendOp InAlphaOp);
	static void SetDepthState(bool bInDepthTest, bool bInDepthWrite, grlib::ComparisonFunc InDepthFunc);
	static void SetStencilState(bool bInStencilTest, grlib::ComparisonFunc InStencilFunc, uint8 InStencilValue, uint8 InStencilTestMask, uint8 InStencilWriteMask, grlib::StencilOp InDepthPassStencilOp, grlib::StencilOp InDepthFailStencilOp, grlib::StencilOp InFailStencilOp);
	static void SetDepthStateOff();
	static void SetStencilStateOff();
	static void SetDepthClamp(bool bInEnable);
	static void SetRasterizerDiscard(bool bInEnable);
	static void SetColorWriteBitmap(uint32 InBitmap);
	static void SetColorWrite(bool bInEnable);
	static void SetColorWrite(bool bInRed, bool bInGreen, bool bInBlue, bool bInAlpha);
	static void SetColorWrite(uint32 InBuffer, bool bInRed, bool bInGreen, bool bInBlue, bool bInAlpha);
#ifndef SWITCH2_EDITION
	static void BeginStreamOut(grlib::PrimitiveType InPrimitiveType);
	static void EndStreamOut();
#endif
	static void Draw(grlib::PrimitiveType InPrimitiveType, uint32 InCount);
	static void DrawIndexed(grlib::PrimitiveType InPrimitiveType, uint32 InStart, uint32 InCount);
	static void DrawInstanced(grlib::PrimitiveType InPrimitiveType, uint32 InCount, uint32 InInstanceCount);
	static void DrawIndexedInstanced(grlib::PrimitiveType InPrimitiveType, uint32 InStart, uint32 InCount, uint32 InInstanceCount);
};

MM_NAMESPACE_END()
