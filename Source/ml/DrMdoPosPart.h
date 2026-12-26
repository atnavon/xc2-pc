#pragma once

#include "ml.h"

MM_NAMESPACE(ml)

enum DrMdoPosPartFlag : uint8
{
	DrMdoPosPartFlag_PendingNodeAnimTimeEven,
	DrMdoPosPartFlag_PendingNodeAnimTimeOdd,
	DrMdoPosPartFlag_Loop,
	DrMdoPosPartFlag_CollisionOff,
	DrMdoPosPartFlag_CollisionOffParamAnim,
	DrMdoPosPartFlag_COUNT,
};

MM_ENUM_BITMAP(DrMdoPosPartFlag, DrMdoPosPartFlags);

class DrMdoPosPart : public mm::NoCopy
{
public:
	explicit DrMdoPosPart(const void* InBinBase, const ml::bin::DrMdoPosPart* InBinPart);
	virtual ~DrMdoPosPart();
	virtual void SetInstanceAnimTime(float InTime);
	virtual void SetNodeAnimTime(float InTime);
	virtual void SetMatrix(const mm::Mat44& InMatrix);
	virtual void SetActiveSwitchId(uint8 InId);
	virtual void GetMatrix(mm::Mat44& OutMatrix) const;
	virtual void GetPrevMatrix(mm::Mat44& OutMatrix) const;
	virtual void GetAnimMatrix(mm::Mat44& OutMatrix) const;
	virtual float GetInstanceAnimTime() const;
	virtual float GetInstanceAnimStartTime() const;
	virtual float GetInstanceAnimDuration() const;
	virtual float GetNodeAnimTime() const;
	virtual float GetNodeAnimStartTime() const;
	virtual float GetNodeAnimDuration() const;
	virtual uint32 GetSwitchCount() const;
	virtual uint8 GetSwitchId(uint32 InIndex) const;
	virtual uint8 GetActiveSwitchId() const;
	void SetupMatrix(const DirectX::XMFLOAT4X4* InBinMatrix);
	void SetAlpha(float InAlpha);
	bool IsMatrix() const;
	bool IsNodeAnim() const;
	bool IsInstanceAnim() const;
	bool IsLoop() const;
	bool IsRandomStart() const;
	bool IsSwitch() const;
	bool IsCollisionOff() const;
	bool IsCollisionAnim() const;
	const ml::bin::DrMdoPosPart* GetBinPart() const;
	const char* GetName() const;
	uint16 GetPartId() const;
	uint32 GetInstanceIndex() const;
	float GetAlpha() const;

protected:
	const void* BinBase = nullptr;
	const ml::bin::DrMdoPosPart* BinPart = nullptr;
	const DirectX::XMFLOAT4X4* BinMatrix = nullptr;
	ml::DrMdoPosPartFlags Flags;
	float Alpha = 1.0f;
};

MM_NAMESPACE_END()
