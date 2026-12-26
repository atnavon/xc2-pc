#include "Transform.h"

void ui::Transform::Copy(const ui::Transform& InOther)
{
	Position = InOther.Position;
	Scale = InOther.Scale;
	Rotation = InOther.Rotation;
	bFractional = InOther.bFractional;
	bSizeDirty = true;
}

void ui::Transform::SetPosition(const mm::Vec2i16& InPosition)
{
	if (not bFractional and Position == InPosition)
	{
		return;
	}

	Position = InPosition;
	bFractional = false;
	bSizeDirty = true;
}

void ui::Transform::SetPositionFrac(const mm::Vec2& InPosition)
{
	if (bFractional and Position == InPosition)
	{
		return;
	}

	Position = InPosition;
	bFractional = true;
	bSizeDirty = true;
}

void ui::Transform::SetScale(const mm::Vec2& InScale)
{
	if (Scale == InScale)
	{
		return;
	}

	Scale = InScale;
	bSizeDirty = true;
}

void ui::Transform::SetRotation(float InRotation)
{
	if (Rotation == InRotation)
	{
		return;
	}

	Rotation = InRotation;
	bSizeDirty = true;
}

mm::Vec2i16 ui::Transform::GetPosition() const
{
	return mm::Vec2i16(Position);
}

mm::Vec2 ui::Transform::GetPositionFrac() const
{
	return Position;
}

mm::Vec2 ui::Transform::GetScale() const
{
	return Scale;
}

float ui::Transform::GetRotation() const
{
	return Rotation;
}

void ui::Transform::SetSizeDirty(bool bInDirty)
{
	bSizeDirty = bInDirty;
}

bool ui::Transform::IsSizeDirty() const
{
	return bSizeDirty;
}
