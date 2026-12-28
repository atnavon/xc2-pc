#pragma once

#include "ptlib.h"

#include "Anim.h"
#include "Binary.h"

#include "mm/InlineString.h"
#include "mm/IntrusiveList.h"

MM_NAMESPACE(ptlib)

enum EmitterFlag : uint8
{
	EmitterFlag_New,
	EmitterFlag_Free,
	EmitterFlag_COUNT,
};

MM_ENUM_BITMAP(EmitterFlag, EmitterFlags);

enum EmitterFadeType : uint8
{
	EmitterFadeType_FadeIn,
	EmitterFadeType_FadeOut,
};

enum EmitterDrawType : uint8
{
	EmitterDrawType_None = UINT8_MAX,
	EmitterDrawType_Sprite = 0,
	EmitterDrawType_Strip = 1,
	EmitterDrawType_String = 2,
	EmitterDrawType_Cylinder = 4,
	EmitterDrawType_WeaponTrail = 9,
};

enum EmitterFieldType : uint8
{
	EmitterFieldType_None,
	EmitterFieldType_Horizontal,
	EmitterFieldType_Camera,
	EmitterFieldType_Ground,
};

struct EmitterParams
{
	mm::Mat44 Matrix = mm::Mat44::Identity;
	mm::Col4 Color = mm::Col4::White;
	mm::Col3* Colors = nullptr;
	float Scale = 1.0f;
	float Speed = 1.0f;
	float OcclusionQueryRadius = 0.0f;
	float FadeInStart = -1.0f;
	float FadeInEnd = -1.0f;
	float FadeOutStart = -1.0f;
	float FadeOutEnd = -1.0f;
	float WeaponTrailTime = 0.0f;
	float WeaponTrailScale = 0.0f;
	uint8 BurstInterval = 0;
	uint8 Category = NO_INDEX;
	uint8 Priority = 0;
	uint8 TessLevel = 0;
	uint8 Importance = 0;
	uint8 WeaponTrailIndex = 0;
	uint8 SoftMode = NO_INDEX;
	bool bDisp = true;
	bool bCoverMap = false;
};

class ICasterCallback
{
public:
	virtual ~ICasterCallback() = default;
	virtual bool ICasterCallback_GetMatrix(mm::Mat44& OutMatrix) = 0;
	virtual bool ICasterCallback_GetPointMatrix(const char* InPointName, mm::Mat44& OutMatrix) = 0;
	virtual float ICasterCallback_GetScale() = 0;
	virtual float ICasterCallback_GetMotionTime() = 0;
	virtual const char* ICasterCallback_GetMotionState() = 0;
	virtual const void* ICasterCallback_GetSwtData() = 0;
};

struct EmitterCaster
{
	mm::Mat44 AxisMatrix = mm::Mat44::Identity;
	mm::Quat Rotation = mm::Quat::Identity;
	mm::Vec3 LastEmitPosition = mm::Vec3::Zero;
	float Scale = 1.0f;
	ptlib::ICasterCallback* Callback = nullptr;
	mm::Str16 PointName;
};

enum ParticleFlag : uint8
{
	ParticleFlag_InvertRotationX,
	ParticleFlag_InvertRotationY,
	ParticleFlag_InvertRotationZ,
	ParticleFlag_FlipX,
	ParticleFlag_FlipY,
	ParticleFlag_FlipZ,
	ParticleFlag_COUNT,
};

MM_ENUM_BITMAP(ParticleFlag, ParticleFlags);

struct ParticleParams
{
	mm::Vec3 Position = mm::Vec3::Zero;
	mm::Vec3 PrevPosition = mm::Vec3::Zero;
	mm::Vec3 Velocity = mm::Vec3::Zero;
	mm::Vec3 Force = mm::Vec3::Zero;
	mm::Quat Quat = mm::Quat::Identity;
	mm::Vec3 Direction = mm::Vec3::Zero;
	mm::Vec3 Rotation = mm::Vec3::Zero;
	mm::Vec3 Pivot = mm::Vec3::Zero;
	ptlib::ParticleFlags Flags;
	int16 Life = 0;
	int8 Wait = 0;
	float AnimationTime = 0.0f;
	float AnimationSpeed = 0.0f;
	float Speed = 0.0f;
	float StartSpeed = 0.0f;
	float BurstSpeed = 0.0f;
	float RotationType = 0.0f;
	float BaseSize = 0.0f;
	mm::Vec3 Size = mm::Vec3::Zero;
	mm::Vec3 StartScale = mm::Vec3::Zero;
	mm::Vec3 BurstScale = mm::Vec3::Zero;
	mm::Vec3 ScaleVariance = mm::Vec3::Zero;
	const float* SpeedAnimCursorPos = nullptr;
	const float* ScaleAnimCursorPos = nullptr;
	const float* RotationAnimCursorPos = nullptr;
	const float* PivotAnimCursorPos = nullptr;
	const float* Texture1UvAnimCursorPos = nullptr;
	const float* Texture2UvAnimCursorPos = nullptr;
	const float* Texture3UvAnimCursorPos = nullptr;
	const float* Texture2UserParamAnimCursorPos = nullptr;
	const float* Texture3UserParamAnimCursorPos = nullptr;
	const float* ColorAnimCursorPos = nullptr;
	const float* AlphaAnimCursorPos = nullptr;
};

struct ParticleExt
{
	ptlib::Emitter* Emitter = nullptr;
	mm::Vec3 Gravity = mm::Vec3::Zero;
	float GravityStrength = 0.0f;
	mm::Vec3 Noise = mm::Vec3::Zero;
	mm::Vec3 Wind = mm::Vec3::Zero;
	mm::Vec3 Vortex = mm::Vec3::Zero;
	mm::Vec3 Newton = mm::Vec3::Zero;
	struct
	{
		mm::Vec2 UvOffset = mm::Vec2::Zero;
		mm::Vec2 UvScale = mm::Vec2::Zero;
		float UvRotation = 0.0f;
		mm::Vec2 UserParams = mm::Vec2::Zero;
	} Texture2;
	struct
	{
		mm::Vec2 UvOffset = mm::Vec2::Zero;
		mm::Vec2 UvScale = mm::Vec2::Zero;
		float UvRotation = 0.0f;
		mm::Vec2 UserParams = mm::Vec2::Zero;
	} Texture3;
	union
	{
		struct
		{
			ml::DrMdoCtlObj* Obj;
		} Model;
		struct
		{
			ml::DrLightObj* Obj;
			bool bSpot;
		} Light;
		struct
		{
			mm::Vec3 UvOffset;
			mm::Vec3 UvScale;
			float UvRotation;
		} Texture1;
		struct
		{
			ptlib::Particle* PrevPointParticle;
			ptlib::Particle* NextPointParticle;
			ptlib::Particle* AfterNextPointParticle;
			float Alpha;
		} Interp;
	};
	mm::Col3 Color1 = mm::Col3(0.0f);
	mm::Col3 Color2 = mm::Col3(0.0f);
	mm::Col3 BurstColor1 = mm::Col3(0.0f);
	mm::Col3 BurstColor2 = mm::Col3(0.0f);
	float Brightness = 0.0f;
	float Alpha = 0.0f;
	float BurstAlpha = 0.0f;
	float FlowMapValue = 0.0f;
	uint32 Color1RGBA = 0;
	uint32 Color2RGBA = 0;
	ptlib::AnimRandomStream SpeedAnimRandStream;
	ptlib::AnimRandomStream ScaleAnimRandStream;
	ptlib::AnimRandomStream RotationAnimRandStream;
	ptlib::AnimRandomStream PivotAnimRandStream;
	ptlib::AnimRandomStream Texture1UvAnimRandStream;
	ptlib::AnimRandomStream Texture2UvAnimRandStream;
	ptlib::AnimRandomStream Texture3UvAnimRandStream;
	ptlib::AnimRandomStream Texture2UserParamAnimRandStream;
	ptlib::AnimRandomStream Texture3UserParamAnimRandStream;
	ptlib::AnimRandomStream ColorAnimRandStream;
	ptlib::AnimRandomStream AlphaAnimRandStream;
	int16 SpeedAnimLoopTime = 0;
	int16 ScaleAnimLoopTime = 0;
	int16 RotationAnimLoopTime = 0;
	int16 PivotAnimLoopTime = 0;
	int16 Texture1UvAnimLoopTime = 0;
	int16 Texture2UvAnimLoopTime = 0;
	int16 Texture3UvAnimLoopTime = 0;
	int16 Texture2UserParamAnimLoopTime = 0;
	int16 Texture3UserParamAnimLoopTime = 0;
	int16 ColorAnimLoopTime = 0;
	int16 AlphaAnimLoopTime = 0;

	ParticleExt()
	{
	}
};

struct Particle
{
	MM_INTRUSIVE_LIST_OBJ(ptlib::Particle);
	uint32 Id = 0;
	uint16 AllocIndex = 0;
	ptlib::ParticleParams Params;
	ptlib::ParticleExt* Ext = nullptr;
	bool bModel = false;
	bool bLight = false;
	uint8 NewFrameCount = 0;
	uint16 BufferIndex = 0;
	float RollOffset = 0.0f;
};

class Emitter : public mm::NoCopy
{
public:
	Emitter();
	~Emitter();
	void Finalize();
	void Destroy(uint32 InDeadHint);
	void Dead(uint32 InLife);
	void Free();
	void ReleaseStream();
	void FreeParticles();
	void Update(float InDeltaFrame);
	uint32 UpdateParticles(float InDeltaFrame, bool bInNewFrame);
	uint32 UpdateParticlesNormal(float InDeltaFrame, bool bInNewFrame);
	uint32 UpdateParticlesTrail(float InDeltaFrame, bool bInNewFrame);
	uint32 UpdateParticlesModel(float InDeltaFrame, bool bInNewFrame);
	uint32 UpdateParticlesLight(float InDeltaFrame, bool bInNewFrame);
	uint32 UpdateParticlesWeaponTrail(float InDeltaFrame, bool bInNewFrame);
	uint32 UpdateParticlesBlur(float InDeltaFrame, bool bInNewFrame);
	void UpdateParticlesBurst(float InDeltaFrame, bool bInNewFrame);
	void UpdateCaster();
	void UpdateMove();
	void UpdateField(mm::Vec3& OutCenter, mm::Vec3& OutSize);
	void UpdateBurst(uint32& InOutParticleCount, float InDeltaFrame, bool bInNewFrame);
	void UpdateModelSpeed();
	void Burst(uint32 InParticleCount, float InDeltaFrame, bool bInNewFrame);
	void SetupDrawType();
	void SetParams(const ptlib::EmitterParams& InParams);
	void SetMatrix(const mm::Mat44& InMatrix);
	void SetPosition(const mm::Vec3& InPosition);
	void SetScale(float InScale);
	void SetSpeed(float InSpeed);
	void SetViewIndex(uint8 InViewIndex);
	void SetOcclusionQuery(float InRadius);
	ptlib::Particle* AllocParticle(bool bInFront);
	void FreeParticle(ptlib::Particle* InParticle);
	ptlib::Particle* CreateParticle(float InDeltaFrame, bool bInNewFrame);
	void ClearParticle(ptlib::Particle* InParticle);
	void SetupParticleAnim(ptlib::Particle* InParticle);
	void SetupParticleLife(ptlib::Particle* InParticle);
	void SetupParticleSpeed(ptlib::Particle* InParticle);
	void SetupParticleSize(ptlib::Particle* InParticle);
	void SetupParticleColor(ptlib::Particle* InParticle);
	void SetupParticleRotationPivotTextureField(ptlib::Particle* InParticle);
	void SetupParticleGravityWindNoise(ptlib::Particle* InParticle);
	void SetupParticleVortex(ptlib::Particle* InParticle);
	void SetupParticleChildren(ptlib::Particle* InParticle, float InDeltaFrame, bool bInNewFrame);
	void SetupParticleUpdateAnim(ptlib::Particle* InParticle);
	bool UpdateParticleDelay(ptlib::Particle* InParticle, float InDeltaFrame, bool bInNewFrame);
	bool UpdateParticleLife(ptlib::Particle* InParticle, float InDeltaFrame, bool bInNewFrame);
	void UpdateParticleMove(ptlib::Particle* InParticle, float InDeltaFrame, bool bInFit);
	void UpdateParticleFit(ptlib::Particle* InParticle, const mm::Vec3& InVector);
	void UpdateParticleTrailHead(ptlib::Particle* InPropertyParticle);
	void UpdateParticleTrailFit(ptlib::Particle* InParticle, ptlib::Particle* InPropertyParticle);
	void UpdateParticleTrailInterp(ptlib::Particle* InParticle);
	void UpdateParticleAnimation(ptlib::Particle* InParticle, float InDeltaFrame, bool bInSkipSize);
	void UpdateParticleSpeed(ptlib::Particle* InParticle, float InAnimationTime);
	void UpdateParticleSize(ptlib::Particle* InParticle, float InAnimationTime);
	void UpdateParticleRotation(ptlib::Particle* InParticle, float InAnimationTime, float InDeltaFrame);
	void UpdateParticlePivot(ptlib::Particle* InParticle, float InAnimationTime);
	void UpdateParticleUv1(ptlib::Particle* InParticle, float InAnimationTime, float InDeltaFrame);
	void UpdateParticleUv23(ptlib::Particle* InParticle, float InDeltaFrame, bool bInEmitterTime);
	void UpdateParticleColor(ptlib::Particle* InParticle, float InAnimationTime);
	void UpdateParticleGravity(ptlib::Particle* InParticle, float InDeltaFrame, mm::Vec3& InOutVelocity);
	void UpdateParticleNewton(ptlib::Particle* InParticle, float InUnscaledDeltaFrame, mm::Vec3& InOutVelocity);
	void UpdateParticleWind(ptlib::Particle* InParticle, mm::Vec3& InOutVelocity);
	void UpdateParticleNoise(ptlib::Particle* InParticle, float InUnscaledDeltaFrame, mm::Vec3& InOutVelocity);
	void UpdateParticleVortex(ptlib::Particle* InParticle, mm::Vec3& InOutVelocity);
	void UpdateParticleFlowMap(ptlib::Particle* InParticle, float InDeltaFrame, bool bInNewFrame);
	void UpdateParticleField(ptlib::Particle* InParticle, const mm::Vec3& InCenter, const mm::Vec3& InSize);
	void UpdateParticleModel(ptlib::Particle* InParticle);
	void UpdateParticleLight(ptlib::Particle* InParticle);
	void CalcStartToGoal(mm::Vec3& OutPosition, mm::Vec3& OutDirection);
	void CalcStartCenter(mm::Mat44& OutAxisMatrix);
	void CalcStartToGoalAxis(mm::Mat44& OutMatrix, float& OutScale, ptlib::bin::AxisType InType, bool bInGoal);
	mm::Vec3 CalcFollowPosition(ptlib::Particle* InParentParticle, ptlib::bin::AxisType InAxisType);
	mm::Mat44 CalcFollowMatrix();
	void CalcRange(mm::Vec3& OutOffset, const mm::Vec3 InSize, ptlib::bin::RangeType InType, float InSpread);
	bool CheckBeginEnd(ptlib::Particle* InParticle, uint16 InBegin, uint16 InEnd, ptlib::bin::TimeType InTimeType);
	float CheckBeginEndFade(ptlib::Particle* InParticle, uint16 InBegin, uint16 InEnd, uint16 InFadeIn, uint16 InFadeOut, ptlib::bin::TimeType InTimeType);
	float CheckGround(const mm::Vec3& InPosition, float InRange, mm::Vec2* OutRotation);
	void CheckGroundColor(const mm::Vec3& InPosition);
	bool CheckOcclusionQuery();
	ptlib::Particle* GetTrailPropertyParticle() const;
	void* LockStream();
	void UnlockStream(uint32 InCount);
	const ptlib::bin::EmitterArg* GetBinArg() const;
	const char* GetName() const;
	float GetEmitterFade() const;
	float GetEmitterScale() const;
	float GetEmitterSpeed() const;
	float GetFadeInStart() const;
	float GetFadeInEnd() const;
	float GetFadeOutStart() const;
	float GetFadeOutEnd() const;
	bool IsValidParentParticle() const;
	bool IsRenderCheck() const;
	bool IsDisp() const;
	float* GetAnimStartPosition(uint16 InOffset) const;
	float* GetAnimLoopPosition(uint16 InOffset, uint32 InValueCount) const;
	ptlib::AnimKeyFrame GetAnimKeyFrame(uint16 InOffset, uint32 InValueCount, float InTime, int16& InOutLoopTime, ptlib::AnimRandomStream* InRandomStream, const float*& InOutCursorPos, const float* InLoopPos);

private:
	MM_INTRUSIVE_LIST_OBJ(ptlib::Emitter);
	uint32 Key = 0;
	uint32 RandSeed = 0;
	ptlib::EmitterFlags Flags;
	uint8 BatchIndex = 0;
	uint8 ColorIndex = 0;
	uint8 ViewIndex = 0;
	uint8 Priority = 0;
	ptlib::bin::EmitterParticleOrder Order = ptlib::bin::EmitterParticleOrder_Normal;
	ptlib::EmitterDrawType DrawType = ptlib::EmitterDrawType_None;
	uint8 VariationType = 0;
	float Delay = 0.0f;
	uint16 AllocIndex = 0;
	uint32 ParentParticleId = NO_INDEX;
	ptlib::EmitterFieldType FieldType = ptlib::EmitterFieldType_None;
	float FieldHeightOffset = 0.0f;
	float FieldDepthOffset = 0.0f;
	float FieldDepthScale = 0.0f;
	float FieldGroundHeights[4] = {};
	mm::Vec3 FieldRange = mm::Vec3::Zero;
	mm::Vec2 GroundAngle = mm::Vec2(0.0);
	mm::Vec3 LastValidParentPosition = mm::Vec3::Zero;
	mm::Vec3 StartCenter = mm::Vec3::Zero;
	ptlib::Particle* TrailHeadParticle = nullptr;
	float AnimationTime = 0.0f;
	uint32 WeaponTrailFrameStart = 0;
	bool bDead = false;
	float BurstDelay = 0.0f;
	int32 Life = 0;
	ptlib::EmitterFadeType FadeType = ptlib::EmitterFadeType_FadeIn;
	uint8 FadeCounter = 0;
	uint8 FadeDuration = 0;
	mm::IntrusiveList<ptlib::Particle> Particles;
	ptlib::bin::FxHeader* BinHeader = nullptr;
	ptlib::bin::EmitterArg* BinArg = nullptr;
	void* Resources[ptlib::bin::EMITTER_RESOURCE_MAX] = {};
	ptlib::EmitterCaster* Caster = nullptr;
	ptlib::Emitter* RenderListNext = nullptr;
	ptlib::Particle* ParentParticle = nullptr;
	ptlib::RenderStreamEmitter* RenderStream = nullptr;
	uint32 ParticleBufferIndex = 0;
	uint32 ParticleBufferCount = 0;
	uint32 EmitterBufferIndex = 0;
	ml::DrMdoQuery* OcclusionQuery = nullptr;
	float OcclusionQueryRadius = 0.0f;
	float OcclusionQueryRadiusAuto = 0.0f;
	ptlib::EmitterParams Params;
	ptlib::bin::EmitterSpeedData* BinSpeedData = nullptr;
	ptlib::bin::EmitterGravityData* BinGravityData = nullptr;
	ptlib::bin::EmitterNewtonData* BinNewtonData = nullptr;
	mm::Vec3 NewtonPosition = mm::Vec3::Zero;
	ptlib::bin::EmitterWindData* BinWindData = nullptr;
	ptlib::bin::EmitterNoiseData* BinNoiseData = nullptr;
	ptlib::bin::EmitterVortexData* BinVortexData = nullptr;
	mm::Vec3 VortexPosition = mm::Vec3::Zero;
	ptlib::AnimRandomStream SpeedAnimRandStream;
	ptlib::AnimRandomStream ScaleAnimRandStream;
	ptlib::AnimRandomStream ColorAnimRandStream;
	ptlib::AnimRandomStream AlphaAnimRandStream;
	int16 StartAnimLoopTime = 0;
	int16 GoalAnimLoopTime = 0;
	int16 BurstAnimLoopTime = 0;
	int16 SpeedAnimLoopTime = 0;
	int16 ScaleAnimLoopTime = 0;
	int16 ColorAnimLoopTime = 0;
	int16 AlphaAnimLoopTime = 0;
	const float* StartAnimCursorPos = nullptr;
	const float* StartAnimLoopPos = nullptr;
	const float* GoalAnimCursorPos = nullptr;
	const float* GoalAnimLoopPos = nullptr;
	const float* BurstAnimCursorPos = nullptr;
	const float* BurstAnimLoopPos = nullptr;
	const float* SpeedAnimLoopPos = nullptr;
	const float* ScaleAnimLoopPos = nullptr;
	const float* RotationAnimLoopPos = nullptr;
	const float* PivotAnimLoopPos = nullptr;
	const float* Texture1UvAnimLoopPos = nullptr;
	const float* Texture2UvAnimLoopPos = nullptr;
	const float* Texture3UvAnimLoopPos = nullptr;
	const float* Texture2UserParamAnimLoopPos = nullptr;
	const float* Texture3UserParamAnimLoopPos = nullptr;
	const float* ColorAnimLoopPos = nullptr;
	const float* AlphaAnimLoopPos = nullptr;

	friend class ptlib::ParticleManager;
	friend class ptlib::EmitterManager;
	friend class ptlib::RenderManager;
};

MM_NAMESPACE_END()
