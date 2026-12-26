#pragma once

#include "ui.h"

#include "Shape.h"

MM_NAMESPACE(ui)

class ShapeParticle : public ui::Shape
{
public:
	MM_RTTI_CHILD(ui::ShapeParticle, ui::Shape)

	explicit ShapeParticle(const void* InBinData, const mm::Vec2i16 InPixelSize);
	virtual ~ShapeParticle() override;
	virtual void Update(ui::ObjHandle InObjHandle) override;
	void SetActive(bool bInActive);
	bool IsActive() const;

private:
	ui::ParticleEmitter* Emitter = nullptr;
	mm::Vec2i16 PixelSize = mm::Vec2i16::Zero;
};

MM_NAMESPACE_END()
