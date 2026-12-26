#pragma once

#include "ml.h"

#include "DrMdoPosPart.h"

MM_NAMESPACE(ml)

class DrMdoPosPartAnim : public ml::DrMdoPosPart
{
public:
	explicit DrMdoPosPartAnim(const void* InBinBase, const ml::bin::DrMdoPosPart* InBinPart);
	virtual ~DrMdoPosPartAnim() override;
	virtual void SetInstanceAnimTime(float InTime) override;
	virtual void SetNodeAnimTime(float InTime) override;
	virtual void SetMatrix(const mm::Mat44& InMatrix) override;
	virtual void SetActiveSwitchId(uint8 InId) override;
	virtual void GetMatrix(mm::Mat44& OutMatrix) const override;
	virtual void GetPrevMatrix(mm::Mat44& OutMatrix) const override;
	virtual void GetAnimMatrix(mm::Mat44& OutMatrix) const override;
	virtual float GetInstanceAnimTime() const override;
	virtual float GetInstanceAnimStartTime() const override;
	virtual float GetInstanceAnimDuration() const override;
	virtual float GetNodeAnimTime() const override;
	virtual float GetNodeAnimStartTime() const override;
	virtual float GetNodeAnimDuration() const override;
	virtual uint32 GetSwitchCount() const override;
	virtual uint8 GetSwitchId(uint32 InIndex) const override;
	virtual uint8 GetActiveSwitchId() const override;
	void Update();
	void SetupNodeAnim(const ml::bin::DrMdoPosPartNodeAnim* InBinAnimation);
	void SetupInstanceAnim(ml::DrMdoPosInstanceAnim* InAnimation, ml::DrMdoPosInstance* InInstance);
	void SetupSwitch(const ml::bin::DrMdoPosSwitch* InBinSwitches, uint32 InSwitchCount);
	ml::DrMdoPosInstance* GetAnimatedInstance() const;
	ml::DrMdoPosInstanceAnim* GetInstanceAnim() const;
	float GetNodeAnimEvalTime() const;
	float GetPrevNodeAnimEvalTime() const;
	float EvalParamAnim(const ml::bin::DrMdoPosPartParamAnim* BinParamAnim, float InTime) const;
	void UpdateSwitch();

private:
	ml::DrMdoPosInstance* AnimatedInstance = nullptr;
	ml::DrMdoPosInstanceAnim* InstanceAnim = nullptr;
	const ml::bin::DrMdoPosPartParamAnim* BinCollisionOffParamAnim = nullptr;
	const ml::bin::DrMdoPosSwitch* BinSwitches = nullptr;
	uint32 SwitchCount = 0;
	float AnimationSpeed = 1.0f;
	float AnimationSpeedRcp = 1.0f;
	float InstanceAnimTime = 0.0f;
	uint16 NodeAnimStartTime = 0;
	uint16 NodeAnimDuration = 0;
	float NodeAnimTime = 0.0f;
	float PrevNodeAnimTime = 0.0f;
	float PendingNodeAnimTime_Dbl[2] = {};
	uint8 ActiveSwitchId = 1;
};

MM_NAMESPACE_END()
