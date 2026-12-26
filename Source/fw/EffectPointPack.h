#pragma once

#include "fw.h"

#include "ReferenceFrame.h"

#include "mm/Function.h"
#include "mm/InlineString.h"
#include "mm/RefObj.h"
#include "mm/Vector.h"

MM_NAMESPACE(fw)

struct EffectPointPackParams
{
	uint8 LayerIndex = 0;
	float Scale = 1.0f;
	void* BinData = nullptr;
	uint32 BinSize = 0;
	mm::MemHandle MemHandle;
	fw::ModelObj* ModelObj = nullptr;
	mm::Delegate<fw::ReferenceFrame* (const char *)> CreateBoneFrameDelegate;
	mm::Delegate<void(const char*)> DestroyBoneFrameDelegate;
};

struct EffectPoint
{
	mm::Mat44 Offset;
	mm::Vec3 Scale;
	mm::Ref<fw::ReferenceFrame> BoneFrame;
	mm::Str32 Name;
	uint32 NameHash;
	mm::Str32 BoneName;
	uint32 BoneIndex = NO_INDEX;
	bool bDirty;
};

class EffectPointPack : public mm::RefObj
{
public:
	explicit EffectPointPack(const fw::EffectPointPackParams& InParams);
	virtual ~EffectPointPack() override;
	void Finalize();
	void Update(const fw::UpdateInfo& InUpdateInfo);
	void UpdatePoint(fw::EffectPoint& InOutPoint, mm::Mat44& OutMatrix);
	void SetDirty(bool bInDirty);
	void SetDirty(uint32 InIndex, bool bInDirty);
	bool IsDirty(uint32 InIndex) const;
	fw::ReferenceFrame* CreateBoneFrame(const char* InBoneName);
	void DestroyBoneFrame(const char* InBoneName);
	uint32 GetCount() const;
	uint32 GetIndex(const char* InName) const;
	const char* GetName(uint32 InIndex) const;
	const char* GetBoneName(uint32 InIndex) const;
	const mm::Mat44& GetOffset(uint32 InIndex) const;
	const mm::Mat44& GetMatrix(uint32 InIndex) const;
	const mm::Vec3& GetScale(uint32 InIndex) const;

private:
	fw::ModelObj* ModelObj = nullptr;
	mm::Delegate<fw::ReferenceFrame* (const char*)> CreateBoneFrameDelegate;
	mm::Delegate<void(const char*)> DestroyBoneFrameDelegate;
	mm::Vector<fw::EffectPoint> Points;
	mm::Vector<mm::Mat44> Matrices;
};

MM_NAMESPACE_END()
