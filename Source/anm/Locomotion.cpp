#include "Locomotion.h"

#include "Transform.h"

anm::Locomotion::Locomotion(mm::BinarySerialize)
{
}

bool anm::Locomotion::GetReference(float InTime, anm::Transform& OutTransform) const
{
	mm::Vec4 Frame;

	if (InTime >= InvFPS * (Frames.GetSize() - 1))
	{
		Frame = Frames[Frames.GetSize() - 1];
	}
	else if (InTime <= 0.0f)
	{
		Frame = Frames[0];
	}
	else
	{
		int32 FrameIndex;
		float FrameAlpha;

		mm::Math::Modf(InTime / InvFPS, FrameIndex, FrameAlpha);

		mm::Vec4 StartFrame = Frames[FrameIndex];
		mm::Vec4 EndFrame = Frames[mm::Math::Min(FrameIndex + 1, Frames.GetSize() - 1)];

		EndFrame.W = mm::Math::NormalizeRotation(EndFrame.W, StartFrame.W);

		Frame = mm::Vec4::Lerp(StartFrame, EndFrame, FrameAlpha);
	}

	OutTransform.Position = mm::Vec3(Frame.X, Frame.Y, Frame.Z);
	OutTransform.Rotation = mm::Quat::AxisAngle(Axis, Frame.W);
	OutTransform.Scale = mm::Vec3::One;

	return true;
}

bool anm::Locomotion::GetDeltaReference(float InTime, float InDuration, float InAnimStartTime, float InAnimEndTime, bool bInLoop, anm::Transform& OutTransform) const
{
	float StartTime = mm::Math::Clamp(InTime, InAnimStartTime, InAnimEndTime);
	float EndTime = StartTime + InDuration;
	uint32 LoopCount = 0;

	if (bInLoop)
	{
		LoopCount = mm::Math::Trunc(EndTime / (InAnimEndTime - InAnimStartTime));
		EndTime = EndTime - ((InAnimEndTime - InAnimStartTime) * LoopCount);
	}
	else
	{
		EndTime = mm::Math::Min(EndTime, InAnimEndTime);
	}

	anm::Transform StartTransform;
	anm::Transform EndTransform;

	GetReference(StartTime, StartTransform);
	GetReference(EndTime, EndTransform);

	if (LoopCount)
	{
		anm::Transform AnimStartTransform;
		anm::Transform AnimEndTransform;

		GetReference(InAnimStartTime, AnimStartTransform);
		GetReference(InAnimEndTime, AnimEndTransform);

		anm::Transform LoopTransform = anm::Transform::Mul(anm::Transform::Invert(StartTransform), AnimEndTransform);

		for (uint32 i = 1; i < LoopCount; ++i)
		{
			LoopTransform = anm::Transform::Mul(LoopTransform, AnimEndTransform);
		}

		OutTransform = anm::Transform::Mul(LoopTransform, anm::Transform::Mul(anm::Transform::Invert(AnimStartTransform), EndTransform));
	}
	else
	{
		OutTransform = anm::Transform::Mul(anm::Transform::Invert(StartTransform), EndTransform);
	}

	OutTransform.Scale = mm::Vec3::One;

	return true;
}
