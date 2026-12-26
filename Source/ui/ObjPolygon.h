#pragma once

#include "ui.h"

#include "Obj.h"

MM_NAMESPACE(ui)

enum PolygonShapeType : uint32
{
	PolygonShapeType_None,
	PolygonShapeType_Face,
	PolygonShapeType_Ring,
	PolygonShapeType_Particle,
};

struct PolygonShapeParams
{
	mm::Vec2i16 PixelSize = mm::Vec2i16::Zero;
	ui::PolygonShapeType Type = ui::PolygonShapeType_None;
	union
	{
		struct
		{
			uint32 VertexCount;
		} Face;
		struct
		{
			uint32 SegmentCount;
			float Width;
		} Ring;
		struct
		{
			const void* BinData;
		} Particle;
	};
};

class ObjPolygon : public ui::Obj
{
public:
	MM_RTTI_CHILD(ui::ObjPolygon, ui::Obj);

	static ui::ObjPolygon* Create(ui::ObjLayout* InLayoutObj, const ui::PolygonShapeParams& InShapeParams, const ui::Name& InName);
	static ui::ObjPolygon* Create(ui::ObjLayout* InLayoutObj, const ui::PolygonShapeParams& InShapeParams, const void* InBinImageData, const ui::Name& InName);
	static ui::ObjPolygon* Create(ui::ObjLayout* InLayoutObj, const ui::PolygonShapeParams& InShapeParams, const ui::CaptureInfo* InCaptureInfo, const ui::Name& InName);
	static ui::Shape* CreateShape(const ui::PolygonShapeParams& InShapeParams);

	explicit ObjPolygon(layer::Obj* InLayerObj, const ui::Name& InName);
	virtual ~ObjPolygon() override;
	virtual void Apply() override;
	virtual ui::ObjHandle CreateDuplicate(ui::ObjHandle InLayoutHandle) const override;
	ui::Shape* GetShape();
	ui::PolygonShapeType GetShapeType() const;

private:
	const ui::CaptureInfo* CaptureInfo = nullptr;
	ui::Shape* Shape = nullptr;
	ui::PolygonShapeParams ShapeParams;
};

MM_NAMESPACE_END()
