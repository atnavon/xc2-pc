#pragma once

#include "ui.h"

MM_NAMESPACE(ui)

class Transform : public mm::NoCopy
{
public:
	void Copy(const ui::Transform& InOther);
	void SetPosition(const mm::Vec2i16& InPosition);
	void SetPositionFrac(const mm::Vec2& InPosition);
	void SetScale(const mm::Vec2& InScale);
	void SetRotation(float InRotation);
	mm::Vec2i16 GetPosition() const;
	mm::Vec2 GetPositionFrac() const;
	mm::Vec2 GetScale() const;
	float GetRotation() const;
	void SetSizeDirty(bool bInDirty);
	bool IsSizeDirty() const;

private:
	mm::Vec2 Position = mm::Vec2::Zero;
	mm::Vec2 Scale = mm::Vec2::One;
	float Rotation = 0.0f;
	bool bFractional = false;
	bool bSizeDirty = false;
};

MM_NAMESPACE_END()
