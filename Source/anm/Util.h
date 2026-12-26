#pragma once

#include "anm.h"

MM_NAMESPACE(anm)

struct CubicFloatCurve
{
	float Frame;
	DirectX::XMFLOAT4 Value;
};

struct CubicVec3Curve
{
	float Frame;
	DirectX::XMFLOAT4 X;
	DirectX::XMFLOAT4 Y;
	DirectX::XMFLOAT4 Z;
};

struct CubicQuatCurve
{
	float Frame;
	DirectX::XMFLOAT4 X;
	DirectX::XMFLOAT4 Y;
	DirectX::XMFLOAT4 Z;
	DirectX::XMFLOAT4 W;
};

class Util : public mm::NoInstance
{
public:
	static mm::Quat CalcShortestRotation(const mm::Vec3& InFrom, const mm::Vec3& InTo);
	static mm::Quat CalcShortestRotationLimit(const mm::Vec3& InFrom, const mm::Vec3& InTo, float InLimit);
	static float SnapFrame(float InFrame);
	static float CalcLocalTime(float InTime, float InStartTime, float InDuration, anm::AnimationPlayMode InPlayMode);
	static float GetDuration(const anm::Binding* InBinding);
	static float GetFPS(const anm::Binding* InBinding);
	static float GetInvFPS(const anm::Binding* InBinding);
	static anm::AnimationPlayMode GetPlayMode(const anm::Binding* InBinding);
	static anm::AnimationBlendMode GetBlendMode(const anm::Binding* InBinding);
	static const anm::Binding* GetAsmBinding(const anm::AsmData* InAsmData, const char* InState, uint32 InClipIndex);
	static bool GetAsmDuration(const anm::AsmData* InAsmData, const char* InState, uint32 InClipIndex, float& OutDuration);
	static bool GetAsmLocomotionReference(const anm::AsmData* InAsmData, const char* InState, float InTime, uint32 InClipIndex, anm::Transform& OutTransform);
	static bool GetAsmLocomotionDeltaReference(const anm::AsmData* InAsmData, const char* InState, float InStartTime, float InEndTime, uint32 InClipIndex, anm::Transform& OutTransform);
	static bool GetAsmVariableMinMax(const anm::AsmData* InAsmData, const char* InState, const char* InVariable, float& OutValueMin, float& OutValueMax);
	static const char* GetAsmAppendix(const anm::AsmData* InAsmData, const char* InName);
	static float CalcBlendCurve(float InValue, anm::AsmBlendCurve InBlendCurve);
	static float CalcCubic(const mm::BinaryArray<anm::CubicFloatCurve>& InCurves, float InFrame);
	static mm::Vec3 CalcCubic(const mm::BinaryArray<anm::CubicVec3Curve>& InCurves, float InFrame);
	static mm::Quat CalcCubic(const mm::BinaryArray<anm::CubicQuatCurve>& InCurves, float InFrame);
	static void ClampLimitExtraTrack(const anm::ExtraTrackSlot* InExtraTrackSlot, uint32 InCount, float* InOutValues);
	static void SamplePose(anm::Control* InControl, anm::Pose* InPose, bool bInLocalSpace);
	static void SampleExtraTrack(anm::Control* InControl, anm::ExtraTrackBuffer* InExtraTrackBuffer, uint16 InSlotIndex);
	static bool CalcDeltaExtractMotion(const anm::Binding* InBinding, float InTime, float InDuration, float InAnimStartTime, float InAnimDuration, anm::Transform& OutTransform);
	static mm::Vec3 CartesianToSpherical(const mm::Vec3& InValue);
	static mm::Vec3 SphericalToCartesian(const mm::Vec3& InValue);
};

MM_NAMESPACE_END()
