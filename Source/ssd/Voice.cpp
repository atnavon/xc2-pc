#include "Voice.h"

#include "Actor.h"
#include "Actor3D.h"
#include "Entry.h"
#include "Listener.h"
#include "Sound.h"
#include "Source.h"
#include "StreamController.h"
#include "System.h"

#include "mm/PlatformWindows.h"

ssd::Voice::Voice()
	: ssd::Object(ssd::ObjectType_Voice)
{
}

ssd::Voice::~Voice()
{
}

void ssd::Voice::OnVoiceProcessingPassStart(uint32 BytesRequired)
{
}

void ssd::Voice::OnVoiceProcessingPassEnd()
{
}

void ssd::Voice::OnStreamEnd()
{
}

void ssd::Voice::OnBufferStart(void* pBufferContext)
{
}

void ssd::Voice::OnBufferEnd(void* pBufferContext)
{
	uint32 StreamingBufferIndex = mm::BitCast<uint32>(pBufferContext);

	XAudio2BufferEndBitmap.Or(1U << StreamingBufferIndex);
}

void ssd::Voice::OnLoopEnd(void* pBufferContext)
{
}

void ssd::Voice::OnVoiceError(void* pBufferContext, ::HRESULT Error)
{
}

void ssd::Voice::Initialize(uint32 InIndex)
{
	Index = InIndex;
	ChannelCount = 0;

	StreamBufferSize = 24000;
	StreamBufferWaitIndex = NO_INDEX;
	StreamBufferUseBitmap = 0;
	StreamController = nullptr;

	State = ssd::VoiceState_None;
	SeekMode = ssd::VoiceSeekMode_None;
	PlayStartSample = 0;
	PlaySampleOffset = 0;
	PlaySampleCount = 0;
	QueueSampleCount = 0;

	FadeFader.SetValue(0.0f);
}

void ssd::Voice::Alloc()
{
	State = ssd::VoiceState_Initialized;
	bActive = true;
	Handle.Index = Index;
	Handle.Counter = HandleCounter.Next();
	Source = nullptr;
}

void ssd::Voice::Free()
{
	State = ssd::VoiceState_None;
	Sound = nullptr;
	Handle = ssd::VoiceHandle();
}

void ssd::Voice::Finish()
{
	bFinished = true;

	if (Sound)
	{
		Sound->Finish();
		Sound = nullptr;
	}

	if (StreamController)
	{
		DeleteStream();
	}

	ssd::System::Get().FreeVoice(this);

	mm::SafeFree(ssd::Mem_Proc, StreamWorkBuffer);

	if (Source)
	{
		Source->RemoveRef();
		Source = nullptr;
		Entry = nullptr;
	}
}

void ssd::Voice::ClearSound()
{
	Sound = nullptr;
}

void ssd::Voice::DeleteStream()
{
	if (not StreamController)
	{
		return;
	}

	StreamController->Finalize();

	mm::SafeDelete(ssd::Mem_Proc, StreamController);

	State = ssd::VoiceState_Released;
}

void ssd::Voice::UpdateGameFrame(float InDeltaTime)
{
	if (not Sound)
	{
		return;
	}

	ssd::Actor* Actor = Sound->GetActor();

	if (not Actor)
	{
		return;
	}

	if (Actor->GetType() != ssd::ObjectType_Actor3D)
	{
		return;
	}

	ssd::Actor3D* Actor3D = mm::BaseCast<ssd::Actor3D>(Actor);
	ssd::Listener* Listener = Actor3D->GetListener();

	if (not Listener)
	{
		return;
	}

	const ssd::SoundParams& Params = Entry->GetParams();

	if (Params.bVolume3D)
	{
		float Distance = mm::Vec3::Distance(Listener->GetPosition(), Actor3D->GetPosition());
		float Alpha = mm::Math::Sat(mm::Math::Alpha(Distance, Params.VolumeRangeNear, Params.VolumeRangeFar));

		Volume3D = mm::Math::Lerp(VolumeNear, VolumeFar, Alpha);
	}

	if (Params.bPitch3D)
	{
		mm::Vec3 RelativePosition = Actor3D->GetPosition() - Listener->GetPosition();
		float Distance = mm::Vec3::Length(RelativePosition);

		if (Distance > 0.0f)
		{
			float SpeedOfSound = 343.3f;
			float ListenerVelocity = mm::Math::Min(mm::Vec3::Dot(Listener->GetVelocity(), RelativePosition) / Distance, SpeedOfSound) * Params.DopplerFactor;
			float ActorVelocity = mm::Math::Min(mm::Vec3::Dot(Actor3D->GetVelocity(), RelativePosition) / Distance, SpeedOfSound) * Params.DopplerFactor;

			Pitch3D = mm::Math::Clamp((SpeedOfSound + ListenerVelocity) / (SpeedOfSound + ActorVelocity), 0.0001f, 10000.0f);
		}
	}

	if (Params.bPan3D)
	{
		mm::Vec3 ActorViewPosition = mm::Mat44::TransformPos(Listener->GetViewMatrix(), Actor3D->GetPosition());

		if (mm::Vec3::IsNearlyZero(ActorViewPosition))
		{
			Pan3D = 0.0f;
		}
		else
		{
			float Distance = mm::Math::Max(mm::Vec3::LengthXZ(ActorViewPosition), MM_SMALL_FLOAT);
			float Angle = mm::Math::ACos(ActorViewPosition.X / Distance);

			if (ActorViewPosition.Z < 0.0f)
			{
				Angle = MM_PI2 - Angle;
			}

			Pan3D = mm::Math::Cos(Angle);
		}
	}
}

void ssd::Voice::UpdateAudioFrame(float InDeltaTime)
{
	if (StreamController)
	{
		UpdateAudioStream(InDeltaTime);
	}
	else
	{
		UpdateAudio(InDeltaTime);
	}
}

void ssd::Voice::UpdateAudio(float InDeltaTime)
{
	if (State == ssd::VoiceState_Preparing)
	{
		State = ssd::VoiceState_Ready;
	}

	if (State == ssd::VoiceState_Ready)
	{
		AcquireBuffer();
		EnableBuffer();
	}

	bAutoStop = true;

	UpdateAudioVoice(InDeltaTime);

	if (State == ssd::VoiceState_Stopped)
	{
		bActive = false;
		State = ssd::VoiceState_Closing;

		ReleaseBuffer();
	}
}

void ssd::Voice::UpdateAudioStream(float InDeltaTime)
{
	if (StreamController->IsPreloaded() and not Source->IsPreloaded())
	{
		Source->Preload(StreamController->GetSource()->GetAudioDataInfo());
	}

	if (StreamController->IsPreloaded() and Source->IsPreloaded())
	{
		if (SeekMode != ssd::VoiceSeekMode_None)
		{
			if (XAudio2Voice)
			{
				XAudio2Voice->Stop();
				XAudio2Voice->FlushSourceBuffers();
				XAudio2Voice->Discontinuity();
			}

			const ssd::AudioDataInfo& AudioDataInfo = StreamController->GetSource()->GetAudioDataInfo();
			uint32 Position = 0;

			switch (SeekMode)
			{
				case ssd::VoiceSeekMode_Position:
					Position = SeekPosition;
					break;
				case ssd::VoiceSeekMode_Sample:
					Position = SeekSample * AudioDataInfo.BytesPerBlock;
					break;
				case ssd::VoiceSeekMode_Time:
					Position = SeekTime * AudioDataInfo.SampleRate * AudioDataInfo.BytesPerBlock;
					break;
			}

			uint32 LoopStartPosition = AudioDataInfo.LoopStartSample * AudioDataInfo.BytesPerBlock;
			uint32 LoopEndPosition = AudioDataInfo.LoopEndSample * AudioDataInfo.BytesPerBlock;

			if (Position >= LoopEndPosition)
			{
				uint32 LoopPosition = (Position - LoopStartPosition) % (LoopEndPosition - LoopStartPosition);

				Position = LoopStartPosition + LoopPosition;
			}

			SeekMode = ssd::VoiceSeekMode_None;
			State = ssd::VoiceState_Preparing;
			PlayStartSample = Position / AudioDataInfo.BytesPerBlock;
			PlaySampleCount = 0;
			QueueSampleCount = 0;

			if (XAudio2Voice)
			{
				::XAUDIO2_VOICE_STATE VoiceState;

				XAudio2Voice->GetState(&VoiceState);

				PlaySampleOffset = VoiceState.SamplesPlayed;
			}
			else
			{
				PlaySampleOffset = 0;
			}

			StreamBufferWaitIndex = NO_INDEX;

			StreamController->Seek(Position);
		}
	}

	if (State == ssd::VoiceState_Preparing)
	{
		if (SeekMode == ssd::VoiceSeekMode_None)
		{
			if (StreamController->IsReady())
			{
				State = ssd::VoiceState_Ready;
			}

			if (StreamController->IsStopped())
			{
				State = ssd::VoiceState_Stopped;
			}
		}
	}

	if (State == ssd::VoiceState_Ready)
	{
		if (bStarting)
		{
			AcquireBuffer();
			EnableBuffer();

			if (bPaused)
			{
				State = ssd::VoiceState_Paused;
			}
		}
	}

	UpdateAudioVoice(InDeltaTime);

	if (bPlaying)
	{
		if (State == ssd::VoiceState_Stopped)
		{
			if (StreamController->IsReady())
			{
				if (StreamController->IsStopped())
				{
					if (not StreamBufferUseBitmap)
					{
						bStopping = true;
						bCutoff = true;
						bAutoStop = false;
						bPlaying = false;
					}
				}
				else
				{
					State = ssd::VoiceState_Ready;
				}
			}
		}
	}
	else
	{
		if (State == ssd::VoiceState_Stopped or StreamController->GetState() == ssd::StreamState_Invalid)
		{
			if (StreamController->CloseStream())
			{
				State = ssd::VoiceState_Closing;
			}
			else
			{
				State = ssd::VoiceState_Waiting;
			}
		}

		if (State == ssd::VoiceState_Closing and StreamController->IsFinished())
		{
			bActive = false;

			ReleaseBuffer();
		}
	}
}

void ssd::Voice::UpdateAudioVoice(float InDeltaTime)
{
	if (mm::OneOf(State, ssd::VoiceState_Stopping, ssd::VoiceState_Pausing, ssd::VoiceState_Playing))
	{
		if (not XAudio2Voice)
		{
			bPaused = false;
			bPausing = false;
			State = ssd::VoiceState_Stopped;

			return;
		}

		uint32 EndedBufferBitmap = XAudio2BufferEndBitmap.Exchange(0);

		for (uint32 i = 0; i < STREAM_BUFFER_COUNT; ++i)
		{
			if (mm::Bit::Test(EndedBufferBitmap, i))
			{
				mm::Bit::Clear(StreamBufferUseBitmap, i);
			}
		}

		if (StreamController)
		{
			if (mm::Bit::Popcnt(StreamBufferUseBitmap) != STREAM_BUFFER_COUNT)
			{
				AddStreamingBuffer();
			}
		}

		::XAUDIO2_VOICE_STATE VoiceState;

		XAudio2Voice->GetState(&VoiceState);

		PlaySampleCount = VoiceState.SamplesPlayed - PlaySampleOffset;

		if (bAutoStop and (not VoiceState.BuffersQueued or bStopped))
		{
			bPaused = false;
			bPausing = false;
			State = ssd::VoiceState_Stopped;
		}
		else if (Sound)
		{
			Sound->UpdateAudioFrame(InDeltaTime);

			UpdateOutputParams(InDeltaTime);
		}
	}

	if (bPausing)
	{
		if (FadeFader.GetValue() == 0.0f)
		{
			bPaused = true;
			bPausing = false;

			if (bPlaying)
			{
				XAudio2Voice->Stop();

				State = ssd::VoiceState_Paused;
			}
		}
	}

	if (bResuming)
	{
		bResuming = false;
		bPaused = false;

		XAudio2Voice->Start();
	}

	if (bStopping)
	{
		if (FadeFader.GetValue() == 0.0f or not XAudio2Voice)
		{
			bStopping = false;
			bStopped = true;
			State = ssd::VoiceState_Stopped;

			DisableBuffer();
		}
	}
}

void ssd::Voice::UpdateOutputParams(float InDeltaTime)
{
	if (not Sound)
	{
		return;
	}

	ssd::System& System = ssd::System::Get();

	Volume = BaseVolume * Sound->GetVolume() * Sound->GetCategory().Volume * FadeFader.GetValue();
	Pitch = BasePitch * Sound->GetPitch() * Sound->GetCategory().Pitch;
	Pan = BasePan + Sound->GetPan();

	ssd::Actor* Actor = Sound->GetActor();

	if (Actor)
	{
		Volume *= Actor->GetVolume();
		Pitch *= Actor->GetPitch();
		Pan += Actor->GetPan();
	}

	Volume = mm::Math::Sqr(Volume * Volume3D);
	Pitch = Pitch * Pitch3D;
	Pan = Pan + Pan3D;

	Sound->SetOutputParams(Volume, Pitch, Pan);

	if (XAudio2Voice)
	{
		float VoiceVolume = Volume * System.GetMasterVolume();
		float VoicePitch = mm::Math::Clamp(Pitch * System.GetMasterPitch(), 1.0f / PITCH_MAX, PITCH_MAX);
		float VoicePan = mm::Math::Clamp(Pan, -1.0f, 1.0f);
		float PanAngleFactor = mm::Math::Cos(mm::Math::DegToRad(45.0f));
		float PanVolumeLeft;
		float PanVolumeRight;

		if (VoicePan < 0.0f)
		{
			PanVolumeLeft = PanAngleFactor - (VoicePan * (1.0f - PanAngleFactor));
			PanVolumeRight = PanAngleFactor + (VoicePan * PanAngleFactor);
		}
		else
		{
			PanVolumeLeft = PanAngleFactor - (VoicePan * PanAngleFactor);
			PanVolumeRight = PanAngleFactor + (VoicePan * (1.0f - PanAngleFactor));
		}

		float VolumeLeft = mm::Math::Clamp(VoiceVolume * PanVolumeLeft, 0.0f, VOLUME_MAX);
		float VolumeRight = mm::Math::Clamp(VoiceVolume * PanVolumeRight, 0.0f, VOLUME_MAX);
		float OutputMatrix[4];

		if (ChannelCount == 1)
		{
			OutputMatrix[0] = VolumeLeft;
			OutputMatrix[1] = VolumeRight;
		}
		else
		{
			OutputMatrix[0] = VolumeLeft;
			OutputMatrix[1] = 0.0f;
			OutputMatrix[2] = 0.0f;
			OutputMatrix[3] = VolumeRight;
		}

		XAudio2Voice->SetOutputMatrix(nullptr, ChannelCount, 2, OutputMatrix);
		XAudio2Voice->SetFrequencyRatio(VoicePitch);
	}

	FadeFader.Update(InDeltaTime);
}

bool ssd::Voice::Prepare(ssd::Entry* InEntry, ssd::Sound* InSound)
{
	bStopping = false;
	bStopped = false;
	bFinished = false;
	bStarting = false;
	bPlaying = false;
	bPaused = false;
	bPausing = false;
	bAutoStop = true;

	FadeFader.SetValue(0.0f);

	const ssd::SoundParams& Params = InEntry->GetParams();

	if (not ssd::System::Get().HasCategory(Params.CategoryId))
	{
		return false;
	}

	Sound = InSound;
	Entry = InEntry;
	Source = InEntry->GetSource();
	Source->AddRef();

	if (not ssd::System::Get().IsNullAudio())
	{
		if (Source->IsFile())
		{
			StreamWorkBuffer = mm::Calloc(MM_TAG_ALLOC(ssd::Mem_Proc), StreamBufferSize * STREAM_BUFFER_COUNT);

			StreamController = mm::New<ssd::StreamController>(MM_TAG_ALLOC(ssd::Mem_Proc));
			StreamController->Initialize(Source, 0x40000);
		}
		else
		{
			StreamController = nullptr;
		}
	}

	Volume3D = 1.0f;
	Pitch3D = 1.0f;
	Pan3D = 0.0f;

	BaseVolume = Params.Volume + mm::ThreadRand::Float(-Params.VolumeRandomness, Params.VolumeRandomness);
	BasePitch = Params.Pitch * mm::Math::Exp2(mm::ThreadRand::Float(-Params.PitchRandomness, Params.PitchRandomness) / 12.0f);
	BasePan = Params.Pan;

	VolumeNear = Params.VolumeNear;
	VolumeFar = Params.VolumeFar;

	if (Params.bDecibel)
	{
		BaseVolume = mm::Math::Pow(10.0f, BaseVolume / 20.0f);
		VolumeNear = mm::Math::Pow(10.0f, VolumeNear / 20.0f);
		VolumeFar = mm::Math::Pow(10.0f, VolumeFar / 20.0f);
	}

	State = ssd::VoiceState_Preparing;
	ChannelCount = 0;
	PlayStartSample = 0;
	PlaySampleOffset = 0;
	PlaySampleCount = 0;
	QueueSampleCount = 0;

	StreamBufferUseBitmap = 0;
	StreamBufferWaitIndex = NO_INDEX;

	return true;
}

void ssd::Voice::Start(float InFadeTime, bool bInPregap)
{
	if (ssd::System::Get().IsNullAudio())
	{
		State = ssd::VoiceState_Stopped;
	}
	else
	{
		if (StreamController and State == ssd::VoiceState_Waiting)
		{
			SetPlayPosition(0);

			StreamController->ResetStream();

			State = ssd::VoiceState_Preparing;
		}

		FadeFader.SetValue(1.0f, InFadeTime);

		bResuming = false;
		bStopping = false;
		bStopped = false;
		bCutoff = false;
		bPregap = bInPregap;
		bStarting = true;
	}
}

void ssd::Voice::Pause(bool bInEnable, float InFadeTime)
{
	if (bInEnable)
	{
		FadeFader.SetValue(0.0f, InFadeTime);

		if (State == ssd::VoiceState_Playing)
		{
			State = ssd::VoiceState_Pausing;
		}

		bPausing = true;
		bResuming = false;
	}
	else if (bPausing or bPaused)
	{
		if (bPlaying)
		{
			FadeFader.SetValue(1.0f, InFadeTime);

			State = ssd::VoiceState_Playing;
			bPausing = false;
			bResuming = true;
		}
	}
}

void ssd::Voice::Stop(float InFadeTime)
{
	FadeFader.SetValue(0.0f, InFadeTime);

	if (StreamController)
	{
		StreamController->SetKeepStreamOpen(false);
	}

	State = ssd::VoiceState_Stopping;
	bStopping = true;
	bStopped = false;
	bAutoStop = true;
	bPlaying = false;
	bPaused = false;
	bPausing = false;
	bResuming = false;
}

void ssd::Voice::SetPlayPosition(uint32 InPosition)
{
	ssd::System::Get().LockAudio();

	SeekPosition = InPosition;
	SeekMode = ssd::VoiceSeekMode_Position;

	ssd::System::Get().UnlockAudio();
}

void ssd::Voice::SetPlaySample(uint32 InSample)
{
	ssd::System::Get().LockAudio();

	SeekSample = InSample;
	SeekMode = ssd::VoiceSeekMode_Sample;

	ssd::System::Get().UnlockAudio();
}

void ssd::Voice::SetPlayTime(float InTime)
{
	ssd::System::Get().LockAudio();

	SeekTime = InTime;
	SeekMode = ssd::VoiceSeekMode_Time;

	ssd::System::Get().UnlockAudio();
}

void ssd::Voice::AcquireBuffer()
{
	if (bPregap and not Sound->IsPregapElapsed())
	{
		return;
	}

	bPregap = false;

	ssd::Source* BufferSource = GetSource();
	const ssd::AudioDataInfo& AudioDataInfo = BufferSource->GetAudioDataInfo();

	ChannelCount = AudioDataInfo.ChannelCount;

	::WAVEFORMATEX Format = {};

	Format.wFormatTag = WAVE_FORMAT_PCM;
	Format.nChannels = AudioDataInfo.ChannelCount;
	Format.nSamplesPerSec = mm::Math::Ceil(AudioDataInfo.SampleRate);
	Format.nAvgBytesPerSec = mm::Math::Ceil(AudioDataInfo.SampleRate * AudioDataInfo.ChannelCount * AudioDataInfo.BytesPerSample);
	Format.nBlockAlign = AudioDataInfo.BytesPerBlock;
	Format.wBitsPerSample = AudioDataInfo.BytesPerSample * 8;

	bool bVoiceCreated = false;

	if (BufferSource->IsFile())
	{
		bAutoStop = false;

		DisableBuffer();

		for (uint32 i = 0; i < STREAM_BUFFER_COUNT; ++i)
		{
			StreamBuffers[i] = mm::Mem::Offset(StreamWorkBuffer, i * StreamBufferSize);
		}

		if (XAudio2Voice)
		{
			bVoiceCreated = true;
		}
		else
		{
			bVoiceCreated = ssd::System::Get().GetXAudio2()->CreateSourceVoice(&XAudio2Voice, &Format, 0, PITCH_MAX, this) >= 0;
		}

		for (uint32 i = 0; i < STREAM_BUFFER_COUNT; ++i)
		{
			AddStreamingBuffer();
		}
	}
	else
	{
		bAutoStop = true;

		bVoiceCreated = ssd::System::Get().GetXAudio2()->CreateSourceVoice(&XAudio2Voice, &Format, 0, PITCH_MAX, this) >= 0;

		if (bVoiceCreated)
		{
			::XAUDIO2_BUFFER Buffer = {};

			Buffer.Flags = XAUDIO2_END_OF_STREAM;
			Buffer.AudioBytes = BufferSource->GetAudioDataSize();
			Buffer.pAudioData = mm::Cast<::BYTE>(BufferSource->GetAudioData());
			Buffer.PlayBegin = 0;
			Buffer.PlayLength = AudioDataInfo.SampleCount;
			Buffer.pContext = mm::BitCast<void*>(0);

			if (AudioDataInfo.bLoop)
			{
				Buffer.LoopBegin = AudioDataInfo.LoopStartSample;
				Buffer.LoopLength = AudioDataInfo.LoopEndSample - AudioDataInfo.LoopStartSample;
				Buffer.LoopCount = XAUDIO2_LOOP_INFINITE;
			}

			mm::Bit::Set(StreamBufferUseBitmap, 0);

			XAudio2Voice->SubmitSourceBuffer(&Buffer);
		}
	}

	bPlaying = bVoiceCreated;
	Sound->SetPlaying(bVoiceCreated);

	if (bVoiceCreated)
	{
		State = ssd::VoiceState_Playing;
	}
	else
	{
		State = ssd::VoiceState_Stopped;
	}
}

void ssd::Voice::EnableBuffer()
{
	UpdateOutputParams(0.0f);

	if (not bPaused)
	{
		if (XAudio2Voice)
		{
			XAudio2Voice->Start();
		}
	}
}

void ssd::Voice::DisableBuffer()
{
	if (XAudio2Voice)
	{
		XAudio2Voice->Stop();
		XAudio2Voice->FlushSourceBuffers();
	}
}

void ssd::Voice::ReleaseBuffer()
{
	if (XAudio2Voice)
	{
		XAudio2Voice->DestroyVoice();
		XAudio2Voice = nullptr;
		XAudio2BufferEndBitmap = 0;
	}
}

void ssd::Voice::AddStreamingBuffer()
{
	if (StreamController->IsStopped())
	{
		return;
	}

	uint32 StreamBufferIndex = NO_INDEX;

	if (StreamBufferWaitIndex != NO_INDEX)
	{
		StreamBufferIndex = StreamBufferWaitIndex;
	}
	else
	{
		for (uint32 i = 0; i < STREAM_BUFFER_COUNT; ++i)
		{
			if (not mm::Bit::Test(StreamBufferUseBitmap, i))
			{
				StreamBufferIndex = i;

				break;
			}
		}
	}

	if (StreamBufferIndex == NO_INDEX)
	{
		return;
	}

	ssd::Source* BufferSource = GetSource();
	void* StreamBuffer = StreamBuffers[StreamBufferIndex];
	uint32 ReadSize;
	ssd::DecodeState DecodeState = StreamController->OutData(StreamBuffer, StreamBufferSize, ReadSize);

	switch (DecodeState)
	{
		case ssd::DecodeState_Wait:
			StreamBufferWaitIndex = StreamBufferIndex;
			break;
		case ssd::DecodeState_Decode:
			break;
		case ssd::DecodeState_Ready:
			StreamBufferWaitIndex = NO_INDEX;
			break;
	}

	if (DecodeState != ssd::DecodeState_Ready)
	{
		return;
	}

	const ssd::AudioDataInfo& AudioDataInfo = BufferSource->GetAudioDataInfo();

	uint32 UsedBufferSize = StreamBufferSize;

	if (ReadSize < StreamBufferSize)
	{
		if (ReadSize == 0)
		{
			if (StreamController->IsStreamEnd())
			{
				StreamController->Stop();
				bAutoStop = true;
			}
			else
			{
				bStreamBufferEmpty = true;
			}

			return;
		}

		UsedBufferSize = mm::Math::AlignUp(ReadSize, AudioDataInfo.BytesPerBlock);

		mm::Mem::Zero(mm::Mem::Offset(StreamBuffer, ReadSize), UsedBufferSize - ReadSize);
	}

	uint32 BufferSampleCount = mm::Math::Min(UsedBufferSize / AudioDataInfo.BytesPerBlock, AudioDataInfo.SampleCount);

	QueueSampleCount += BufferSampleCount;

	::XAUDIO2_BUFFER Buffer = {};

	if (not AudioDataInfo.bLoop and PlayStartSample + QueueSampleCount >= AudioDataInfo.SampleCount)
	{
		Buffer.Flags = XAUDIO2_END_OF_STREAM;
	}

	Buffer.AudioBytes = UsedBufferSize;
	Buffer.pAudioData = mm::Cast<::BYTE>(StreamBuffer);
	Buffer.PlayBegin = 0;
	Buffer.PlayLength = BufferSampleCount;
	Buffer.pContext = mm::BitCast<void*>(StreamBufferIndex);

	mm::Bit::Set(StreamBufferUseBitmap, StreamBufferIndex);

	XAudio2Voice->SubmitSourceBuffer(&Buffer);
}

ssd::VoiceHandle ssd::Voice::GetHandle() const
{
	return Handle;
}

ssd::VoiceState ssd::Voice::GetState() const
{
	return State;
}

ssd::Sound* ssd::Voice::GetSound() const
{
	return Sound;
}

ssd::Entry* ssd::Voice::GetEntry() const
{
	return Entry;
}

ssd::Source* ssd::Voice::GetSource() const
{
	if (StreamController)
	{
		return StreamController->GetSource();
	}
	else
	{
		return Source;
	}
}

float ssd::Voice::GetPlayTime() const
{
	ssd::Source* BufferSource = GetSource();

	if (not BufferSource->IsPreloaded())
	{
		return 0.0f;
	}

	const ssd::AudioDataInfo& AudioDataInfo = BufferSource->GetAudioDataInfo();

	uint32 PlaySample = PlayStartSample + PlaySampleCount;

	if (AudioDataInfo.bLoop)
	{
		if (PlaySample >= AudioDataInfo.LoopEndSample)
		{
			uint32 LoopSample = (PlaySample - AudioDataInfo.LoopStartSample) % (AudioDataInfo.LoopEndSample - AudioDataInfo.LoopStartSample);

			PlaySample = AudioDataInfo.LoopStartSample + LoopSample;
		}
	}
	else
	{
		PlaySample = mm::Math::Min(PlaySample, AudioDataInfo.SampleCount);
	}

	return PlaySample / AudioDataInfo.SampleRate;
}

float ssd::Voice::GetTotalTime() const
{
	ssd::Source* BufferSource = GetSource();

	if (not BufferSource->IsPreloaded())
	{
		return 0.0f;
	}

	const ssd::AudioDataInfo& AudioDataInfo = BufferSource->GetAudioDataInfo();

	return AudioDataInfo.SampleCount / AudioDataInfo.SampleRate;
}

float ssd::Voice::GetVolume3D() const
{
	return Volume3D;
}

float ssd::Voice::GetPitch3D() const
{
	return Pitch3D;
}

float ssd::Voice::GetPan3D() const
{
	return Pan3D;
}

bool ssd::Voice::IsActive() const
{
	return bActive;
}
