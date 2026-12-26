#pragma once

#include "fw.h"

#include "Manager.h"

#include "ml/IWorkBackground.h"

#include "mm/PtrSingleton.h"
#include "mm/Vec2.h"

#include "ui/ui.h"

MM_NAMESPACE(fw)

class MovieManager : public fw::Manager, public mm::PtrSingleton<fw::MovieManager>, public ml::IWorkBackground
{
public:
	MovieManager();
	virtual ~MovieManager() override;
	virtual void IWorkBackground_SetBackground(bool bInBackground) override;
	void Update(const fw::UpdateInfo& InUpdateInfo);
	void Open();
	bool Load(const char* InPath);
	void Play();
	void Pause();
	void Stop();
	void Close();
	void SetObjHandle(ui::ObjHandle InObjHandle);
	bool IsOpen() const;
	bool IsPlay() const;
	bool IsPause() const;
	bool IsStandby() const;
	mm::Vec2i16 GetSize() const;

private:
	ui::ObjHandle ObjHandle;
	uint32 FrameCount = 0;
	bool bDisp = false;
	mov::Movie* Movie = nullptr;
};

MM_NAMESPACE_END()
