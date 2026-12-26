#pragma once

#include "ui.h"

#include "Obj.h"

MM_NAMESPACE(ui)

enum PixelFormat : uint32
{
	PixelFormat_None,
	PixelFormat_RGB,
	PixelFormat_YUV422p,
	PixelFormat_NV12,
};

class ObjScreen : public ui::Obj
{
public:
	MM_RTTI_CHILD(ui::ObjScreen, ui::Obj);

	static ui::ObjScreen* Create(ui::ObjLayout* InLayoutObj, grlib::Texture* InTexture, const mm::Vec2i16& InPixelSize, fw::ModelObj* InModelObj, const ui::Name& InName);
	static ui::ObjScreen* Create(ui::ObjLayout* InLayoutObj, uint32 InMemWidth, uint32 InMemHeight, uint32 InRenderIndex, const ui::Name& InName);

	explicit ObjScreen(layer::Obj* InLayerObj, const ui::Name& InName);
	virtual ~ObjScreen() override;
	virtual ui::ObjHandle CreateDuplicate(ui::ObjHandle InLayoutHandle) const override;
	void SwapMemoryBuffer();
	void* GetMemoryBuffer();
	uint32 GetRenderIndex() const;

private:
	bool bOnMemory = false;
	uint32 RenderIndex = 0;
	fw::ModelObj* ModelObj = nullptr;
};

MM_NAMESPACE_END()
