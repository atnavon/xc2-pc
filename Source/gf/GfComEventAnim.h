#pragma once

#include "gf.h"

#include "GfAnimCommon.h"
#include "GfComAnimation.h"
#include "GfEventAnimAsm.h"
#include "GfEventAnimMot.h"

#include "mm/InlineString.h"

MM_NAMESPACE(gf)

enum GfComEventAnimFlag : uint8
{
	GfComEventAnimFlag_Setup,
	GfComEventAnimFlag_COUNT,
};

MM_ENUM_BITMAP(GfComEventAnimFlag, GfComEventAnimFlags);

struct GfComEventAnimParams
{
	anm::AsmData* AsmData = nullptr;
	const char* StartState = nullptr;
	bool bLocalSpace = false;
};

class GfComEventAnim : public GfComAnimation
{
public:
	MM_RTTI_CHILD(GfComEventAnim, GfComAnimation);

	GfComEventAnim();
	virtual ~GfComEventAnim() override;
	virtual void ChangeLayer(uint8 InPrevLayerIndex, uint8 InNewLayerIndex) override;
	virtual void Cleanup() override;
	void Setup(const GfComEventAnimParams& InParams);
	void UpdateSetup();
	void ExecCallbacks();
	void SetCallback(uint32 InLayerIndex, const char* InName, const GfEventAnimAsmCallback& InDelegate);
	bool SetState(const char* InState);
	const char* GetState();
	bool ExecCommand(const char* InCommand);
	bool SetVariableFloat(const char* InVariable, float InValue);
	bool SetVariableInt(const char* InVariable, int32 InValue);
	bool GetVariableFloat(const char* InVariable, float& OutValue);
	bool GetVariableInt(const char* InVariable, int32& OutValue);
	bool EaseIn(const char* InState, GfAnimLayer InLayer);
	bool EaseOut(const char* InState, GfAnimLayer InLayer);
	bool SetEaseWeight(const char* InState, float InWeight, GfAnimLayer InLayer);
	bool SetEaseSpeed(const char* InState, float InSpeed, GfAnimLayer InLayer);
	void Play(const void* InBinData, float InStartTime);
	void Stop();
	void SetLocalTime(float InTime, GfAnimLayer InLayer = GfAnimLayer_Main);
	void SetSpeed(float InSpeed, GfAnimLayer InLayer = GfAnimLayer_Main);
	void InitMulti(const void** InBinDatas, uint32 InAnimCount);
	void PlayMulti(uint32 InAnimIndex, float InStartTime);
	void StopMulti();
	void SetWeightsMulti(const float* InWeights);
	bool GetDuration(const char* InState, float& OutDuration);
	bool GetLocomotionReference(const char* InState, float InTime, anm::Transform& OutTransform);
	fw::Transform GetLocomotionTransform() const;
	bool IsEnd(GfAnimLayer InLayer) const;
	bool IsEndMulti() const;
	bool IsAsm() const;

private:
	GfComEventAnimFlags Flags;
	anm::AsmData* AsmData = nullptr;
	mm::Str32 StartState;
	bool bLocalSpace = true;
	GfEventAnimAsm AsmControl;
	GfEventAnimMot MotControl;
};

MM_NAMESPACE_END()
