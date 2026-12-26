#pragma once

#include "ml.h"

#include "DrMdoPosBinary.h"

MM_NAMESPACE(ml)

enum DrMdoPosInstanceAnimFlag : uint8
{
	DrMdoPosInstanceAnimFlag_PendingMatrixEven,
	DrMdoPosInstanceAnimFlag_PendingMatrixOdd,
	DrMdoPosInstanceAnimFlag_Render,
	DrMdoPosInstanceAnimFlag_ShadowTable1,
	DrMdoPosInstanceAnimFlag_ShadowTable2,
	DrMdoPosInstanceAnimFlag_ShadowTable3,
	DrMdoPosInstanceAnimFlag_MatrixUpdate,
	DrMdoPosInstanceAnimFlag_COUNT,
};

MM_ENUM_BITMAP(DrMdoPosInstanceAnimFlag, DrMdoPosInstanceAnimFlags);

class DrMdoPosInstanceAnim : public mm::NoCopy
{
public:
	explicit DrMdoPosInstanceAnim(const void* InBinBase, const ml::bin::DrMdoPosInstanceAnim* InBinAnimation, const ml::bin::DrMdoPosInstance* InBinInstance);
	void Initialize(float InTime);
	void Update();
	void SetMatrix(const mm::Mat44& InMatrix);
	void SetRange(uint16 InStartTime, uint16 InDuration);
	mm::Mat44 GetMatrix() const;
	mm::Mat44 GetPrevMatrix() const;
	mm::Mat44 EvalMatrix(float InTime) const;
	mm::Quat EvalRotation(float InTime) const;
	float EvalHermite(const ml::bin::DrMdoPosInstanceAnimChannel* InBinChannel, float InTime) const;
	const ml::bin::DrMdoPosInstance* GetAnimatedInstance() const;
	uint16 GetDuration() const;
	bool IsRender() const;
	bool IsShadowRender() const;
	bool IsShadowRender(uint32 InTableIndex) const;

private:
	const void* BinBase;
	const ml::bin::DrMdoPosInstanceAnim* BinAnimation = nullptr;
	const ml::bin::DrMdoPosInstance* BinInstance = nullptr;
	ml::bin::DrMdoPosInstance AnimatedInstance;
	mm::Mat44 PendingMatrix_Dbl[2];
	mm::Mat44 PrevMatrix;
	ml::DrMdoPosInstanceAnimFlags Flags;
	uint16 StartTime = 0;
	uint16 Duration = 0;
};

MM_NAMESPACE_END()
