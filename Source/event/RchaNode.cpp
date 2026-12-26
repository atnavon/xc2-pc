#include "RchaNode.h"

#include "RchaBinary.h"

event::RchaNode::RchaNode()
{
}

event::RchaNode::~RchaNode()
{
}

bool event::RchaNode::Initialize(const void* InBinData)
{
	Finalize();

	event::bin::RchaHeader* BinHeader = mm::Cast<event::bin::RchaHeader>(const_cast<void*>(InBinData));

	MM_ASSERT(BinHeader->Magic == event::bin::RCHA_MAGIC);

	uint32 TrackCount = mm::Bit::SwapEndian(BinHeader->TrackCount);

	FrameMin = mm::Bit::SwapEndian(BinHeader->FrameMin);
	FrameMax = mm::Bit::SwapEndian(BinHeader->FrameMax);
	FrameCount = mm::Bit::SwapEndian(BinHeader->FrameCount);

	const uint32* BinFlags = mm::Mem::Offset<uint32>(BinHeader, sizeof(event::bin::RchaHeader));
	const uint32* BinOffsets = mm::Mem::Offset<uint32>(BinFlags, TrackCount * sizeof(uint32));
	const uint32* BinNameHashes = mm::Mem::Offset<uint32>(BinOffsets, TrackCount * sizeof(uint32));

	for (uint32 i = 0; i < TrackCount; ++i)
	{
		uint32 Flags = mm::Bit::SwapEndian(BinFlags[i]);
		uint32 Offset = mm::Bit::SwapEndian(BinOffsets[i]);
		event::RchaTrack& Track = Tracks.Add();

		Track.NameHash = mm::Bit::SwapEndian(BinNameHashes[i]);

		if (Track.NameHash == HashString("hold"))
		{
			HoldTrackIndex = i;
		}

		float* BinTrackData = mm::Mem::Offset<float>(BinHeader, Offset);

		if (Flags & event::bin::RchaTrackFlag_Constant)
		{
			Track.ConstantValue = mm::Bit::SwapEndian(*BinTrackData);
		}
		else
		{
			if (not BinHeader->Endian and not (Flags & event::bin::RchaTrackFlag_VariableFrameRate))
			{
				for (uint32 j = 0; j < FrameCount; ++j)
				{
					BinTrackData[j] = mm::Bit::SwapEndian(BinTrackData[j]);
				}
			}

			Track.FrameCount = FrameCount;
			Track.FrameData = BinTrackData;
			Track.bVariableFrameRate = Flags & event::bin::RchaTrackFlag_VariableFrameRate;
		}
	}

	if (not BinHeader->Endian)
	{
		BinHeader->Endian = 1;
	}

	return true;
}

void event::RchaNode::Finalize()
{
	FrameMin = 0;
	FrameMax = 0;
	FrameCount = 0;
	HoldTrackIndex = NO_INDEX;
	Tracks.Clear();
}

uint32 event::RchaNode::HashString(const char* InStr) const
{
	if (mm::String::IsNullOrEmpty(InStr))
	{
		return 0;
	}

	uint32 Hash = 0x811C9DC5;

	for (uint32 i = 0; i < 128; ++i)
	{
		char Char = InStr[i];

		if (not Char)
		{
			break;
		}

		Hash = Char ^ (Hash * 0x1000193);
	}

	return Hash;
}

float event::RchaNode::GetTrackValue(uint32 InTrackIndex, float InFrame, event::RchaNodeSampleFlags InFlags) const
{
	const event::RchaTrack& Track = Tracks[InTrackIndex];

	if (not Track.FrameData)
	{
		if (InFlags & event::RchaNodeSampleFlag_RotationAxis)
		{
			return mm::Math::NormalizeRotation(mm::Math::DegToRad(Track.ConstantValue));
		}
		else
		{
			return Track.ConstantValue;
		}
	}

	InFrame = mm::Math::Clamp(InFrame, 0.0f, Track.FrameCount - 1);

	uint32 FrameLow = mm::Math::Floor(InFrame);
	uint32 FrameHigh = mm::Math::Ceil(InFrame);
	const void* DataCursor = Track.FrameData;

	if (Track.bVariableFrameRate)
	{
		uint32 GroupFrameStart = 0;
		float AnimValueLow = 0.0f;
		float AnimValueHigh = 0.0f;

		while (true)
		{
			uint32 GroupHeader = mm::Bit::SwapEndian(*mm::Cast<uint32>(DataCursor));
			uint32 GroupFrameCount = GroupHeader & 0xFFFFFFF;
			uint32 GroupType = (GroupHeader & 0xF0000000) >> 28;
			uint32 GroupFrameEnd = GroupFrameStart + GroupFrameCount;

			DataCursor = mm::Mem::Offset(DataCursor, sizeof(uint32));

			if (GroupType == 2)
			{
				const int32* BasePtr = mm::Cast<int32>(DataCursor);

				DataCursor = mm::Mem::Offset(DataCursor, sizeof(float));

				const int16* DiffPtr = mm::Cast<int16>(DataCursor);

				DataCursor = mm::Mem::Offset(DataCursor, mm::Math::AlignUp((GroupFrameCount - 1) * sizeof(int16), sizeof(uint32)));

				if (FrameLow >= GroupFrameStart and FrameLow < GroupFrameEnd)
				{
					int32 BaseValue = mm::Bit::SwapEndian(*BasePtr);

					if (FrameLow > GroupFrameStart)
					{
						BaseValue -= mm::Bit::SwapEndian(DiffPtr[FrameLow - 1 - GroupFrameStart]);
					}

					AnimValueLow = mm::BitCast<float>(BaseValue);
				}

				if (FrameHigh >= GroupFrameStart and FrameHigh < GroupFrameEnd)
				{
					int32 BaseValue = mm::Bit::SwapEndian(*BasePtr);

					if (FrameHigh > GroupFrameStart)
					{
						BaseValue -= mm::Bit::SwapEndian(DiffPtr[FrameHigh - 1 - GroupFrameStart]);
					}

					AnimValueHigh = mm::BitCast<float>(BaseValue);
				}
				else
				{
					GroupFrameStart += GroupFrameCount;

					continue;
				}
			}
			else if (GroupType == 1)
			{
				const float* ValuePtr = mm::Cast<float>(DataCursor);

				DataCursor = mm::Mem::Offset(DataCursor, sizeof(float));

				if (FrameLow >= GroupFrameStart and FrameLow < GroupFrameEnd)
				{
					AnimValueLow = mm::Bit::SwapEndian(*ValuePtr);
				}

				if (FrameHigh >= GroupFrameStart and FrameHigh < GroupFrameEnd)
				{
					AnimValueHigh = mm::Bit::SwapEndian(*ValuePtr);
				}
				else
				{
					GroupFrameStart += GroupFrameCount;

					continue;
				}
			}
			else
			{
				const float* ValuesPtr = mm::Cast<float>(DataCursor);

				DataCursor = mm::Mem::Offset(DataCursor, GroupFrameCount * sizeof(float));

				if (FrameLow >= GroupFrameStart and FrameLow < GroupFrameEnd)
				{
					AnimValueLow = mm::Bit::SwapEndian(ValuesPtr[FrameLow - GroupFrameStart]);
				}

				if (FrameHigh >= GroupFrameStart and FrameHigh < GroupFrameEnd)
				{
					AnimValueHigh = mm::Bit::SwapEndian(ValuesPtr[FrameHigh - GroupFrameStart]);
				}
				else
				{
					GroupFrameStart += GroupFrameCount;

					continue;
				}
			}

			float Value;

			if (FrameLow != FrameHigh)
			{
				Value = mm::Math::Lerp(AnimValueLow, AnimValueHigh, InFrame - FrameLow);
			}
			else
			{
				Value = AnimValueLow;
			}

			if (InFlags & event::RchaNodeSampleFlag_RotationAxis)
			{
				Value = mm::Math::NormalizeRotation(mm::Math::DegToRad(Value));
			}

			MM_ASSERT(mm::Math::IsFinite(Value));

			return Value;
		}
	}
	else
	{
		const float* ValuePtr = mm::Cast<float>(DataCursor);
		float Value;

		if (FrameLow != FrameHigh)
		{
			Value = mm::Math::Lerp(ValuePtr[FrameLow], ValuePtr[FrameHigh], InFrame - FrameLow);
		}
		else
		{
			Value = ValuePtr[FrameLow];
		}

		if (InFlags & event::RchaNodeSampleFlag_RotationAxis)
		{
			Value = mm::Math::NormalizeRotation(mm::Math::DegToRad(Value));
		}

		MM_ASSERT(mm::Math::IsFinite(Value));

		return Value;
	}
}

int32 event::RchaNode::GetTrackValueInt(uint32 InTrackIndex, float InFrame, event::RchaNodeSampleFlags InFlags) const
{
	float Value = GetTrackValue(InTrackIndex, mm::Math::Floor(InFrame), InFlags);

	return mm::Math::Round(Value);
}

mm::Vec3 event::RchaNode::GetTrackVector(const uint32* InTrackIndices, float InFrame, event::RchaNodeSampleFlags InFlags) const
{
	mm::Vec3 Vector = mm::Vec3::Zero;

	for (uint32 i = 0; i < 3; ++i)
	{
		if (InTrackIndices[i] != NO_INDEX)
		{
			Vector[i] = GetTrackValue(InTrackIndices[i], InFrame, InFlags);
		}
	}

	return Vector;
}

mm::Quat event::RchaNode::GetTrackRotation(const uint32* InTrackIndices, float InFrame) const
{
	float FrameLow = mm::Math::Floor(InFrame);
	mm::Quat Rotation = mm::Quat::YawPitchRoll(GetTrackVector(InTrackIndices, FrameLow, event::RchaNodeSampleFlag_RotationAxis));

	if (InFrame == FrameLow)
	{
		return Rotation;
	}

	mm::Quat NextRotation = mm::Quat::YawPitchRoll(GetTrackVector(InTrackIndices, FrameLow + 1.0f, event::RchaNodeSampleFlag_RotationAxis));

	return mm::Quat::SlerpShortest(Rotation, NextRotation, InFrame - FrameLow);
}

float event::RchaNode::HoldFrame(float InFrame, event::RchaHoldFlags InFlags) const
{
	if (HoldTrackIndex == NO_INDEX)
	{
		return InFrame;
	}

	if (GetTrackValueInt(HoldTrackIndex, InFrame, event::RchaNodeSampleFlag_None) & InFlags)
	{
		return mm::Math::Floor(InFrame);
	}

	return InFrame;
}

uint32 event::RchaNode::GetFrameCount() const
{
	return FrameCount;
}
