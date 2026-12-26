#pragma once

#include "fw.h"

#include "mm/IntrusiveList.h"
#include "mm/Vector.h"

MM_NAMESPACE(fw)

class TransformUpdater : public mm::NoCopy
{
public:
	TransformUpdater();
	~TransformUpdater();
	void Initialize(mm::MemHandle InMemHandle, uint32 InCapacity);
	void Finalize();
	void AddFrame(fw::ReferenceFrame* InFrame);
	void RemoveFrame(fw::ReferenceFrame* InFrame);
	void AddAfterFrame(fw::ReferenceFrame* InFrame);
	void RemoveAfterFrame(fw::ReferenceFrame* InFrame);
	void ResolveWorldTransform();

private:
	MM_INTRUSIVE_LIST_OBJ(fw::TransformUpdater);
	mm::Vector<mm::Ref<fw::ReferenceFrame>> Frames;
	mm::Vector<mm::Ref<fw::ReferenceFrame>> AfterFrames;
};

MM_NAMESPACE_END()
