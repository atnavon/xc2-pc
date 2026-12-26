#pragma once

#include "fw.h"

#include "mm/IntrusiveList.h"
#include "mm/Vector.h"

#include "ptlib/Emitter.h"

MM_NAMESPACE(fw)

struct EffectCasterPoint
{
	mm::Mat44 Matrix;
	mm::Str32 Name;
	uint32 NameHash;
};

class EffectCaster : public mm::NoCopy, public ptlib::ICasterCallback
{
public:
	explicit EffectCaster(fw::EffectPointPack* InPointPack, uint8 InLayerIndex);
	virtual ~EffectCaster() override;
	virtual bool ICasterCallback_GetMatrix(mm::Mat44& OutMatrix) override;
	virtual bool ICasterCallback_GetPointMatrix(const char* InPointName, mm::Mat44& OutMatrix) override;
	virtual float ICasterCallback_GetScale() override;
	virtual float ICasterCallback_GetMotionTime() override;
	virtual const char* ICasterCallback_GetMotionState() override;
	virtual const void* ICasterCallback_GetSwtData() override;
	virtual void Update(const fw::UpdateInfo& InUpdateInfo) = 0;
	virtual void PostUpdate(const fw::UpdateInfo& InUpdateInfo) = 0;
	void Tail();
	void Release();
	void ChangeLayer(uint8 InPrevLayerIndex, uint8 InNewLayerIndex);
	void SetFrame(fw::ReferenceFrame* InFrame);
	void SetScale(float InScale);
	void SetPointMatrix(const mm::Mat44& InMatrix, const char* InName, uint32 InIndex);
	void SetMotionTime(float InTime);
	void SetMotionState(const char* InName);
	void SetSwtData(const void* InBinData, uint32 InSize);
	uint32 GetLayerIndex() const;
	fw::EffectPointPack* GetPointPack() const;
	bool IsRelease() const;

protected:
	MM_INTRUSIVE_LIST_OBJ(fw::EffectCaster);
	uint8 LayerIndex = 0;
	bool bRelease = false;
	mm::Ref<fw::ReferenceFrame> Frame;
	fw::EffectPointPack* PointPack = nullptr;
	uint32 PointCount = 0;
	const void* BinSwtData = nullptr;
	uint32 SwtDataSize = 0;
	mm::Vector<fw::EffectCasterPoint> Points_Dbl[2];
	float Scale_Dbl[2];
	float MotionTime_Dbl[2];
	mm::Str32 MotionState_Dbl[2];
};

MM_NAMESPACE_END()
