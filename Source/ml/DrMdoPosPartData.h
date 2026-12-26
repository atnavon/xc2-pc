#pragma once

#include "ml.h"

MM_NAMESPACE(ml)

class DrMdoPosPartData : public mm::NoCopy
{
public:
	static void Reserve(mm::PackedBufferBuilder& InBuilder, const ml::bin::DrMdoPosPartData* InBinData);

	void Initialize(mm::PackedBufferBuilder& InBuilder, const ml::bin::DrMdoPosPartData* InBinData);
	void Update();
	bool IsValid() const;
	uint32 GetPartCount() const;
	uint32 GetAnimatedPartCount() const;
	uint32 GetAnimatedInstanceCount() const;
	uint32 GetFirstDynamicPartIndex() const;
	uint32 GetFirstStaticPartIndex() const;
	ml::DrMdoPosPart& GetPart(uint32 InPartIndex);
	const ml::DrMdoPosPart& GetPart(uint32 InPartIndex) const;
	ml::DrMdoPosPartAnim& GetAnimatedPart(uint32 InPartIndex);
	const ml::DrMdoPosPartAnim& GetAnimatedPart(uint32 InPartIndex) const;

private:
	const ml::bin::DrMdoPosPartData* BinData = nullptr;
	ml::DrMdoPosPart** Parts = nullptr;
	ml::DrMdoPosPartAnim* AnimatedParts = nullptr;
	ml::DrMdoPosPart* StaticParts = nullptr;
	ml::DrMdoPosInstance* AnimatedInstances = nullptr;
	ml::DrMdoPosInstanceAnim* InstanceAnims = nullptr;
};

MM_NAMESPACE_END()
