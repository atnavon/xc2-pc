#pragma once

#include "fw.h"

#include "anm/IResResolver.h"

#include "arc/Data.h"

#include "mm/Vector.h"

MM_NAMESPACE(fw)

class AnimResAsmResolver : public anm::IResResolver
{
public:
	explicit AnimResAsmResolver(mm::MemHandle InMemHandle);
	virtual ~AnimResAsmResolver() override;
	virtual anm::Binding* ImportBinding(const char* InFileName, uint32 InPackIndex) override;
	virtual anm::Skeleton* GetSkeleton() override;
	virtual anm::RetargetMapper* GetRetargetMapper() override;
	virtual anm::MirrorMapper* GetMirrorMapper() override;
	void ResolvePackFiles(anm::ResAsmStateArray* InResStateArray, uint32 InPackFileCount, arc::ArcData* InPackFiles);
	void BindSkeleton(anm::Skeleton* InSkeleton, anm::Skeleton* InRetargetSkeleton);

private:
	mm::MemHandle MemHandle;
	anm::Skeleton* Skeleton = nullptr;
	anm::RetargetMapper* RetargetMapper = nullptr;
	anm::MirrorMapper* MirrorMapper = nullptr;
	mm::Vector<arc::ArcData> PackFiles;
};

MM_NAMESPACE_END()
