#include "ShakerResource.h"

#include "RchaCamera.h"

#include "fw/CommonResource.h"

event::ShakerResource::ShakerResource()
{
}

event::ShakerResource::~ShakerResource()
{
	Cleanup();
}

void event::ShakerResource::Setup(const char* InPath)
{
	Cleanup();

	Path = InPath;
	CommonResource <<= fw::CommonResource::Request(event::Mem_Static, InPath);
}

void event::ShakerResource::Cleanup()
{
	mm::SafeDelete(event::Mem_Static, Animation);
	mm::SafeRelease(CommonResource);

	Path.Clear();
}

void event::ShakerResource::Update()
{
	if (CommonResource and CommonResource->IsLoaded() and not Animation)
	{
		Animation = mm::New<event::RchaCamera>(MM_TAG_ALLOC(event::Mem_Static));
		Animation->Initialize(CommonResource->GetAssetData());
	}
}

const char* event::ShakerResource::GetPath() const
{
	return Path;
}

event::RchaCamera* event::ShakerResource::GetAnimation() const
{
	return Animation;
}
