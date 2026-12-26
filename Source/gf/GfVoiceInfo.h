#pragma once

#include "gf.h"

#include "GfDataObjAcc.h"
#include "GfVoiceName.h"

#include "mm/InlineQueue.h"

MM_NAMESPACE(gf)

class GfVoiceInfo : public mm::NoCopy
{
public:
	GfVoiceInfo();
	~GfVoiceInfo();
	void Clear();
	void Update(const fw::UpdateInfo& InUpdateInfo);
	void CheckInvalid();
	void AddPlay(GfVoiceHandle InVoiceHandle, GfSoundHandle InSoundHandle, const GfObjIdent& InObjIdent, const GfVoiceName& InName, uint32 InPriority);
	void AddPlay(GfVoiceHandle InVoiceHandle, const GfObjIdent& InObjIdent, const GfVoiceName& InName, uint32 InPriority);
	void AddStop(uint32 InPriority);
	void AddWaitStop();
	void SetPlayInfoStart(GfVoiceHandle InVoiceHandle, GfSoundHandle InSoundHandle, const GfObjIdent& InObjIdent, uint32 InPriority);
	void SetPlayInfoStop(uint32 InPriority);
	void SetPlayInfoFailed(GfVoiceHandle InVoiceHandle, const GfObjIdent& InObjIdent);
	void SetParty();
	const GfObjIdent& GetPlayObjIdent() const;
	GfVoiceHandle GetPlayVoiceHandle() const;
	uint32 GetPlayPriority() const;
	bool IsEnableVoiceHandle(GfVoiceHandle InVoiceHandle) const;
	bool IsSoundValid() const;
	bool IsJobPending() const;
	bool IsEmpty() const;
	bool IsClear() const;
	const GfVoiceName& GetName();

private:
	class Job
	{
	public:
		virtual ~Job() = default;
		virtual bool Update() = 0;
		virtual const GfVoiceName* GetName() const = 0;
		virtual GfVoiceHandle GetVoiceHandle() const = 0;
	};

	GfObjIdent PlayObjIdent;
	GfSoundHandle PlaySoundHandle;
	GfVoiceHandle PlayVoiceHandle;
	uint32 PlayPriority = 0;
	float PlayElapsed = 0.0f;
	bool bClear = true;
	bool bParty = false;
	mm::InlineQueue<Job*, 16> JobQueue;

	class JobPlay : public Job
	{
	public:
		explicit JobPlay(GfVoiceInfo* InVoiceInfo, GfVoiceHandle InVoiceHandle, const GfObjIdent& InObjIdent, const GfVoiceName& InName, uint32 InPriority);
		virtual bool Update() override;
		virtual const GfVoiceName* GetName() const override;
		virtual GfVoiceHandle GetVoiceHandle() const override;

		GfVoiceInfo* VoiceInfo = nullptr;
		GfVoiceHandle VoiceHandle;
		GfObjIdent ObjIdent;
		GfVoiceName Name;
		uint32 Priority = 0;
	};

	class JobStop : public Job
	{
	public:
		explicit JobStop(GfVoiceInfo* InVoiceInfo, uint32 InPriority);
		virtual bool Update() override;
		virtual const GfVoiceName* GetName() const override;
		virtual GfVoiceHandle GetVoiceHandle() const override;

		GfVoiceInfo* VoiceInfo = nullptr;
		uint32 Priority = 0;
	};

	class JobWaitStop : public Job
	{
	public:
		explicit JobWaitStop(GfVoiceInfo* InVoiceInfo);
		virtual bool Update() override;
		virtual const GfVoiceName* GetName() const override;
		virtual GfVoiceHandle GetVoiceHandle() const override;

		GfVoiceInfo* VoiceInfo = nullptr;
	};
};

MM_NAMESPACE_END()
