#include "MovieManager.h"

#include "ml/WorkCpu.h"

#include "mov/Movie.h"

#include "ui/ObjAcc.h"

fw::MovieManager::MovieManager()
{
	ml::WorkCpu::AddBackgroundListener(this);
}

fw::MovieManager::~MovieManager()
{
	Close();

	ml::WorkCpu::RemoveBackgroundListener(this);
}

void fw::MovieManager::IWorkBackground_SetBackground(bool bInBackground)
{
	if (Movie)
	{
		Movie->SetBackground(true);

		if (not bInBackground)
		{
			Movie->SetBackground(false);
		}
	}
}

void fw::MovieManager::Update(const fw::UpdateInfo& InUpdateInfo)
{
	FrameCount++;

	if (not Movie)
	{
		return;
	}

	if (ObjHandle)
	{
		if (ui::ObjAcc ObjAcc = ui::ObjAcc(ObjHandle))
		{
			ObjAcc.SetDisp(bDisp);

			mm::Vec2i16 Size = ObjAcc.GetSize(false);

			Movie->Update(ObjAcc.GetMemoryBuffer(), Size.X, Size.Y);

			ObjAcc.SwapMemoryBuffer();
		}
	}
}

void fw::MovieManager::Open()
{
	if (Movie)
	{
		Close();
	}

	Movie = mm::New<mov::Movie>(MM_TAG_ALLOC(fw::Mem_Proc));
	Movie->Initialize(fw::Mem_Movie);
}

bool fw::MovieManager::Load(const char* InPath)
{
	if (Movie)
	{
		return Movie->Load(InPath);
	}

	return false;
}

void fw::MovieManager::Play()
{
	if (Movie)
	{
		Movie->Play();

		if (Movie->IsPlay())
		{
			bDisp = true;
		}
	}
}

void fw::MovieManager::Pause()
{
	if (Movie)
	{
		Movie->Pause();
	}
}

void fw::MovieManager::Stop()
{
	if (Movie)
	{
		Movie->Stop();
	}

	bDisp = false;
}

void fw::MovieManager::Close()
{
	Stop();

	if (Movie)
	{
		Movie->Finalize();

		mm::SafeDelete(fw::Mem_Proc, Movie);
	}

	if (ObjHandle)
	{
		if (ui::ObjAcc ObjAcc = ui::ObjAcc(ObjHandle))
		{
			ObjAcc.SetTerm();
		}

		ObjHandle = ui::ObjHandle();
	}
}

void fw::MovieManager::SetObjHandle(ui::ObjHandle InObjHandle)
{
	ObjHandle = InObjHandle;

	if (ui::ObjAcc ObjAcc = ui::ObjAcc(ObjHandle))
	{
		ObjAcc.SetDisp(bDisp);
	}
}

bool fw::MovieManager::IsOpen() const
{
	return Movie != nullptr;
}

bool fw::MovieManager::IsPlay() const
{
	if (Movie)
	{
		return Movie->IsPlay();
	}

	return false;
}

bool fw::MovieManager::IsPause() const
{
	if (Movie)
	{
		return Movie->IsPause();
	}

	return false;
}

bool fw::MovieManager::IsStandby() const
{
	if (Movie)
	{
		return Movie->IsStandby();
	}

	return false;
}

mm::Vec2i16 fw::MovieManager::GetSize() const
{
	if (Movie)
	{
		return Movie->GetSize();
	}

	return mm::Vec2i16::Zero;
}
