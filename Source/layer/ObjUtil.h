#pragma once

#include "layer.h"

#include "Obj.h"

MM_NAMESPACE(layer)

class ObjUtil : public mm::NoInstance
{
public:
	static void ResetClip(layer::ClipRect& OutClipRect);
	static void CalcClip(layer::ClipRect& OutClipRect, const layer::Matrix& InMatrix, const layer::RenderParams& InRenderParams);
	static void CalcSwfClip(layer::ClipRect& OutClipRect, const layer::Matrix& InMatrix, const layer::RenderParams& InRenderParams);
	static void CalcLayoutClip(layer::ClipRect& OutClipRect, const layer::Matrix& InMatrix, const layer::RenderParams& InRenderParams);
	static uint32 GetUniformBlockSize(uint32 InType);
	static layer::BlendType GetBlendType(layer::BlendMode InBlendMode, bool bInSwf);
	static layer::Color CombineColor(const layer::Color& InColor1, const layer::Color& InColor2);
	static layer::Matrix CombineMatrix(const layer::Matrix& InMatrix, const layer::Matrix& InParentMatrix);
	static layer::Matrix InvertMatrix(const layer::Matrix& InMatrix);
	static layer::Matrix CalcSpace3DTransRotScaleMatrix(const layer::Transform& InTransform, const layer::RenderParams& InRenderParams);
	static layer::Matrix CalcLayoutSpace3DTransRotScaleMatrix(const layer::Transform& InTransform);
	static layer::Matrix CalcTransRotScaleMatrix(const layer::Transform& InTransform, const layer::RenderParams& InRenderParams);
	static layer::Matrix CalcSwfTransRotScaleMatrix(const layer::Transform& InTransform, const layer::RenderParams& InRenderParams);
	static layer::Matrix CalcLayoutTransRotScaleMatrix(const layer::Transform& InTransform, const layer::RenderParams& InRenderParams);
	static void CalcLayoutView(layer::View& OutView, grlib::Buffer2*& InOutUniformBlock, const mm::Recti16& InViewport, const layer::Matrix* InMatrix);
	static void CalcSpace3DDepth(float& OutViewDistance, float& OutDepth, const mm::Mat44& InWorldMatrix);
	static void CalcScale(mm::Vec2& OutScale, const layer::Transform& InTransform, const layer::RenderParams& InRenderParams);
	static void CalcSwfScale(mm::Vec2& OutScale, const layer::Transform& InTransform, const layer::RenderParams& InRenderParams);
	static void ApplyScreenScale(layer::Matrix& InOutMatrix, const layer::Transform& InTransform);
	static void CalcPos(mm::Vec2& OutPos, const layer::Transform& InTransform);
	static void CalcPivot(mm::Vec2& InOutPos, mm::Vec2& OutPivot, const mm::Vec2& InScale, const mm::Vec2& InAnchor, const layer::RenderParams& InRenderParams);
	static void CalcPivot_Up(mm::Vec2& InOutPos, mm::Vec2& OutPivot, const mm::Vec2& InScale, const mm::Vec2& InAnchor);
	static void CalcPivot_Down(mm::Vec2& InOutPos, mm::Vec2& OutPivot, const mm::Vec2& InScale, const mm::Vec2& InAnchor);
	static void CalcPivot_Center(mm::Vec2& InOutPos, mm::Vec2& OutPivot, const mm::Vec2& InScale, const mm::Vec2& InAnchor);
	static void UpdateWorldSpaceUniformBlock(grlib::Buffer2*& InOutUniformBlock, const mm::Mat44& InWorldMatrix, float InPriorityOffset);
	static void UpdateUniformBlockMatrix(grlib::BufferWriter& Writer, const layer::Matrix& InMatrix, float InDepth, bool bInWorldSpace);
	static void UpdateUniformBlockColor(grlib::BufferWriter& Writer, const layer::Color& InColor);
	static void UpdateUniformBlockUvParams(grlib::BufferWriter& Writer, const layer::UvParams& InUvParams, bool bInFlipHor, bool bInFlipVert);
};

MM_NAMESPACE_END()
