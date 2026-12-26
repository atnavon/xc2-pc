#pragma once

#include "fw.h"

#include "mm/BinaryArray.h"

MM_NAMESPACE(fw)

enum SoundResNotifyAction : uint32
{
	SoundResNotifyAction_Play = 0,
	SoundResNotifyAction_Stop = 1,
};

enum SoundResNotifyType : uint32
{
	SoundResNotifyType_3D = 0,
	SoundResNotifyType_Bone = 1,
	SoundResNotifyType_2D = 2,
};

struct SoundResNotify
{
	const char* StateName;
	fw::SoundResNotifyAction Action;
	const char* SoundName;
	float Volume;
	fw::SoundResNotifyType Type;
	const char* BoneName;
	mm::Vec3 Position;
};

struct SoundResFrameNotify
{
	fw::SoundResNotify Notify;
	uint32 Frame;
};

class SoundResNotifyPack : public mm::NoCopy
{
public:
	static fw::SoundResNotifyPack* Import(const void* InBinData);

	explicit SoundResNotifyPack(mm::BinarySerialize);
	~SoundResNotifyPack();
	const mm::BinaryArray<fw::SoundResNotify>& GetEnterNotifies() const;
	const mm::BinaryArray<fw::SoundResNotify>& GetLeaveNotifies() const;
	const mm::BinaryArray<fw::SoundResFrameNotify>& GetFrameNotifies() const;

private:
	mm::BinaryArray<fw::SoundResNotify> EnterNotifies;
	mm::BinaryArray<fw::SoundResNotify> LeaveNotifies;
	mm::BinaryArray<fw::SoundResFrameNotify> FrameNotifies;
};

MM_NAMESPACE_END()
