#include "SoundResNotifyPack.h"

#include "mm/BinaryImporter.h"

fw::SoundResNotifyPack* fw::SoundResNotifyPack::Import(const void* InBinData)
{
	return mm::BinaryImporter::Import<fw::SoundResNotifyPack>(InBinData, 'BTDS', 1);
}

fw::SoundResNotifyPack::SoundResNotifyPack(mm::BinarySerialize)
{
}

fw::SoundResNotifyPack::~SoundResNotifyPack()
{
}

const mm::BinaryArray<fw::SoundResNotify>& fw::SoundResNotifyPack::GetEnterNotifies() const
{
	return EnterNotifies;
}

const mm::BinaryArray<fw::SoundResNotify>& fw::SoundResNotifyPack::GetLeaveNotifies() const
{
	return LeaveNotifies;
}

const mm::BinaryArray<fw::SoundResFrameNotify>& fw::SoundResNotifyPack::GetFrameNotifies() const
{
	return FrameNotifies;
}
