#pragma once

#include "ml.h"

MM_NAMESPACE(ml)

class SceneAccSeamPart : public mm::NoCopy
{
public:
	explicit SceneAccSeamPart(ml::DrMdoPosPart* InPart);
	void SetAlpha(float InAlpha);
	void SetMatrix(const mm::Mat44& InMatrix);
	void SetNodeAnimTime(float InTime);
	void SetInstanceAnimTime(float InTime);
	void SetActiveSwitchId(uint8 InId);
	bool IsMatrix() const;
	bool IsNodeAnim() const;
	bool IsInstanceAnim() const;
	bool IsLoop() const;
	bool IsRandomStart() const;
	bool IsSwitch() const;
	bool IsCollisionOff() const;
	bool IsCollisionAnim() const;
	uint16 GetId() const;
	const char* GetName() const;
	void GetMatrix(mm::Mat44& OutMatrix);
	void GetInstanceAnimMatrix(mm::Mat44& OutMatrix);
	float GetNodeAnimStartTime() const;
	float GetNodeAnimDuration() const;
	float GetNodeAnimTime() const;
	float GetInstanceAnimStartTime() const;
	float GetInstanceAnimDuration() const;
	float GetInstanceAnimTime() const;
	uint32 GetSwitchCount() const;
	uint8 GetSwitchId(uint32 InIndex) const;
	uint8 GetActiveSwitchId() const;

private:
	ml::DrMdoPosPart* InstPart = nullptr;
};

MM_NAMESPACE_END()
