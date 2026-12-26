#pragma once

#include "btl.h"

MM_NAMESPACE(btl)

enum EffectMoveType : uint8
{
	EffectMoveType_None,
	EffectMoveType_Normal,
	EffectMoveType_Arc,
	EffectMoveType_Homing,
	EffectMoveType_Bounce,
	EffectMoveType_LinkObj,
	EffectMoveType_Up,
};

enum EffectMoveEndType : uint8
{
	EffectMoveEndType_CharacterHit,
	EffectMoveEndType_Distance,
	EffectMoveEndType_DistanceXZ,
	EffectMoveEndType_HomingDistance,
	EffectMoveEndType_Time,
	EffectMoveEndType_HomingTime,
	EffectMoveEndType_COUNT,
};

MM_ENUM_BITMAP(EffectMoveEndType, EffectMoveEndTypes);

struct EffectMoveParams
{
	btl::EffectMoveType Type = btl::EffectMoveType_None;
	btl::EffectMoveEndTypes EndTypes;
	mm::Vec3 Direction = mm::Vec3::Zero;
	float SpeedFirst = 0.0f;
	float SpeedLast = 0.0f;
	float AccelRate = 0.0f;
	float AccelStartFrame = 0.0f;
	btl::CharacterHandle EndCharacterHandle;
	uint16 EndCharacterDistance = 0;
	float EndDistance = 0.0f;
	float EndDistanceXZ = 0.0f;
	float EndHomingDistance = 0.0f;
	float EndTime = 0.0f;
	float EndHomingTime = 0.0f;
	union
	{
		struct
		{
			GfObjHandle TargetObjHandle;
			mm::Vec3 TargetPosition;
			mm::Vec3 TurnPosition;
			float DurationFrame;
			float TurnSpeed;
			float TurnSpeedLimit;
			float TurnAcceleration;
		} Homing;
		struct
		{
			GfObjHandle ObjHandle;
			const char* BoneName;
			mm::Vec3 StartPosition;
			float DurationFrame;
		} LinkObj;
		struct
		{
			mm::Vec3 StartPosition;
			mm::Vec3 EndPosition;
		} Multi;
		struct
		{
			float DurationFrame;
		} Up;
	};

	EffectMoveParams()
	{
	}
};

class EffectMoveComponent : mm::NoCopy
{
public:
	EffectMoveComponent();
	~EffectMoveComponent();
	void Initialize();
	void Initialize(const btl::EffectMoveParams& InParams);
	void Update(float InDeltaTime, const mm::Vec3& InPosition);
	void UpdateNormal(float InDeltaTime, float InDeltaFrame);
	void UpdateHoming(float InDeltaTime, float InDeltaFrame, const mm::Vec3& InPosition);
	void UpdateLinkObj(float InDeltaTime, float InDeltaFrame, const mm::Vec3& InPosition);
	void UpdateUp(float InDeltaFrame);
	bool IsEnd(float InDeltaTime, const mm::Vec3& InPrevPosition, mm::Vec3& InOutPosition);
	void SetGravity(float InGravity);
	float CalcFakeGravity(const mm::Vec3& InStartPosition, const mm::Vec3& InEndPosition, float InDurationFrame = -1.0f) const;
	btl::EffectMoveType GetType() const;
	const mm::Vec3& GetVelocity() const;
	const mm::Vec3& GetDirection() const;
	float GetSpeed() const;
	float GetUpRemainingFrame() const;

private:
	btl::EffectMoveType Type = btl::EffectMoveType_None;
	btl::EffectMoveEndTypes EndTypes;
	mm::Vec3 Velocity = mm::Vec3::Zero;
	mm::Vec3 Direction = mm::Vec3::Zero;
	float Speed = 0.0f;
	float SpeedLast = 0.0f;
	float SpeedMultiplier = 1.0f;
	float Gravity = 0.0f;
	float GravityElapsed = 0.0f;
	float AccelRate = 0.0f;
	float AccelStartFrame = 0.0f;
	float AccelElapsedFrame = 0.0f;
	float TotalDistance = 0.0f;
	float TotalDistanceXZ = 0.0f;
	float TotalTime = 0.0f;
	btl::CharacterHandle EndCharacterHandle;
	uint16 EndCharacterDistance = 0;
	float EndDistance = 0.0f;
	float EndDistanceXZ = 0.0f;
	float EndHomingDistance = 0.0f;
	float EndTime = 0.0f;
	float EndHomingTime = 0.0f;
	union
	{
		struct
		{
			GfObjHandle TargetObjHandle;
			mm::Vec3 TargetPosition;
			mm::Vec3 RandomizePosition;
			float ElapsedFrame;
			float DurationFrame;
			float DelayRemaining;
			float RandomizeRemaining;
			float TurnSpeed;
			float TurnSpeedLimit;
			float TurnAcceleration;
			bool bRandomize;
		} Homing;
		struct
		{
			GfObjHandle ObjHandle;
			const char* BoneName;
			float RemainingFrame;
		} LinkObj;
		struct
		{
			float ElapsedFrame;
			float RemainingFrame;
		} Up;
	};
};

MM_NAMESPACE_END()
