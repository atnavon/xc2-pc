#include "GfMovieManager.h"

#include "GfMenuObjMovieLayer.h"

#include "fw/MovieManager.h"

void GfMovieManager::Open(bool bInOffscreen)
{
	This->bOffscreen = bInOffscreen;

	fw::MovieManager::Get().Open();
}

bool GfMovieManager::Load(const char* InPath)
{
	fw::MovieManager& MovieManager = fw::MovieManager::Get();

	if (not MovieManager.Load(InPath))
	{
		return false;
	}

	mm::Vec2i16 Size = MovieManager.GetSize();
	ui::ObjHandle ObjHandle = GfMenuObjMovieLayer::CreateMovieLayer(Size.X, Size.Y, This->bOffscreen ? 1 : 0);

	if (not ObjHandle)
	{
		return false;
	}

	MovieManager.SetObjHandle(ObjHandle);

	return true;
}

void GfMovieManager::Play()
{
	fw::MovieManager::Get().Play();
}

void GfMovieManager::Pause()
{
	fw::MovieManager::Get().Pause();
}

void GfMovieManager::Stop()
{
	fw::MovieManager::Get().Stop();
}

void GfMovieManager::Close()
{
	fw::MovieManager::Get().Close();
}

bool GfMovieManager::IsOpen()
{
	return fw::MovieManager::Get().IsOpen();
}

bool GfMovieManager::IsPlaying()
{
	return fw::MovieManager::Get().IsPlay();
}

bool GfMovieManager::IsPause()
{
	return fw::MovieManager::Get().IsPause();
}

bool GfMovieManager::IsStandby()
{
	return fw::MovieManager::Get().IsStandby();
}

GfMovieManager::GfMovieManager()
{
}

GfMovieManager::~GfMovieManager()
{
	Close();
}
