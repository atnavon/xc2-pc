#include "TitleApp.h"

#include "TitleApplet.h"

#include "fw/FrameworkLauncherApp.h"

#include "gf/GfDataSave.h"
#include "gf/GfMenuObjOptions.h"
#include "gf/GfSaveData.h"

#include "grlib/Device.h"

#include "layer/AccManager.h"
#include "layer/AccMemObj.h"
#include "layer/Manager.h"

#include "ml/App.h"
#include "ml/DeviceFile.h"
#include "ml/DeviceGraphics.h"
#include "ml/MicroThread.h"
#include "ml/Scene.h"
#include "ml/SceneAccSystem.h"
#include "ml/WorkCpu.h"
#include "ml/WorkUtil.h"

static fw::Applet* CreateApplet(mm::MemHandle InMemHandle, ml::Scene* InScene)
{
	return mm::New<tl::TitleApplet>(MM_TAG_ALLOC(InMemHandle), InScene);
}

static GfOptionsData LoadOptionsData()
{
	GfOptionsData OptionsData;
	ml::DeviceFileReadParams ReadParams;

	mm::Mem::Zero(&OptionsData, sizeof(OptionsData));

	ReadParams.Buffer = &OptionsData;
	ReadParams.BufferSize = sizeof(OptionsData);

	ml::DeviceFile::ReadSync(GfDataSave::GetOptionsPath(), ReadParams, nullptr);

	return OptionsData;
}

static void CreateApp(ml::WorkObj* InParent)
{
	ml::WorkUtil::CreateWork<tl::TitleApp>("Title", InParent);
}

static void SetupDevice(grlib::DeviceParams& OutParams)
{
	OutParams.FrameGenerationMethod = GfMenuObjOptions::GetFrameGenerationMethod(LoadOptionsData());
}

void tl::TitleApp::Setup()
{
	ml::App::SetCreateAppCallback(CreateApp);
	ml::DeviceGraphics::SetCreateDeviceCallback(SetupDevice);
}

tl::TitleApp::TitleApp(const char* InName, ml::WorkObj* InParent)
	: ml::WorkObj(InName, InParent)
{
	WorkFlags.Set(ml::WorkFlag_UpdateWhenShuttingDown);
}

bool tl::TitleApp::StandbyLogin()
{
	SetLoadingScreen(false);

	static const fw::LanguageType TextLanguage = GfMenuObjOptions::GetTextLanguage(LoadOptionsData());
	fw::FrameworkLauncherParams Params;

	Params.Framework.ProcMemSize = 0x1D00000;
	Params.Framework.ProcMemAlignment = 32;
	Params.Framework.AssetCapacity = 1024;
	Params.Framework.ResourceCapacity = 1536;
	Params.Framework.ScriptCapacity = 74;
	Params.Framework.Language = TextLanguage;
	Params.CreateAppletDelegate.Bind(CreateApplet);
	Params.Scene.MemSize = 0x300000;
	Params.Scene.bAdaptiveTextureQuality = true;

	if (not fw::FrameworkLauncherApp::Create(Params))
	{
		return false;
	}

	SetLoadingScreen(true);

	return WorkObj::StandbyLogin();
}

bool tl::TitleApp::StandbyLogout()
{
	if (not fw::FrameworkLauncherApp::Destroy())
	{
		return false;
	}

	if (not Children.IsEmpty())
	{
		return false;
	}

	return WorkObj::StandbyLogout();
}

void tl::TitleApp::SetLoadingScreen(bool bInDisable)
{
	if (bInDisable)
	{
		ml::SceneAccSystem SystemAcc(ml::Scene::GetPtr()->GetRenderer(), 0);

		SystemAcc.ClearMovieTexture(0);

		mm::SafeRelease(LoadingLayerObj);
		mm::SafeFree(fw::Mem_Proc, ImageBuffer);
	}
	else if (LoadingLayerObj)
	{
		float DeltaFrame = ml::TimeToFrame(ml::WorkCpu::GetFrameElapsedTime());

		SpinnerFade += 16.0f * DeltaFrame;

		int32 Fade = mm::Math::Trunc(SpinnerFade);

		SpinnerFade -= Fade;

		for (uint32 i = 0; i < (SPINNER_SIZE * SPINNER_SIZE); ++i)
		{
			ImageBuffer[i] = mm::Math::Max(ImageBuffer[i] - Fade, 0);
		}

		SpinnerProgress += 0.05f * DeltaFrame;

		static uint32 TrailCountTable[] =
		{
			5, 6, 7, 6,
		};
		uint32 TrailCount = TrailCountTable[mm::Math::Trunc(SpinnerProgress / MM_PI) % mm::CountOf(TrailCountTable)];

		for (uint32 i = 0; i < TrailCount; ++i)
		{
			float TrailOffset = (SpinnerProgress * 0.7f) + ((i * MM_PI2) / TrailCount);
			float TrailExpansion = mm::Math::Sin(SpinnerProgress) * ((SPINNER_SIZE / 2) - 1);
			int32 OffsetX = mm::Math::Trunc(TrailExpansion * mm::Math::Cos(TrailOffset));
			int32 OffsetY = mm::Math::Trunc(TrailExpansion * mm::Math::Sin(TrailOffset));

			ImageBuffer[mm::Math::Index2D((SPINNER_SIZE / 2) + OffsetY, (SPINNER_SIZE / 2) + OffsetX, SPINNER_SIZE)] = UINT8_MAX;
		}

		layer::AccMemObj MemObjAcc(LoadingLayerObj);
		mm::Col3b* MemBuffer = mm::Cast<mm::Col3b>(MemObjAcc.GetMemBuffer());
		uint32 MemWidth = MemObjAcc.GetMemWidth();
		uint32 MemHeight = MemObjAcc.GetMemHeight();

		mm::Mem::Zero(MemBuffer, MemWidth * MemHeight * sizeof(mm::Col3b));

		uint32 OffsetX = 1280 - SPINNER_SIZE - 32;
		uint32 OffsetY = 720 - SPINNER_SIZE - 32;

		for (uint32 y = 0; y < SPINNER_SIZE; ++y)
		{
			for (uint32 x = 0; x < SPINNER_SIZE; ++x)
			{
				uint8 Brightness = ImageBuffer[mm::Math::Index2D(y, x, SPINNER_SIZE)];
				mm::Col3b& Color = MemBuffer[mm::Math::Index2D(OffsetY + y, OffsetX + x, MemWidth)];

				Color.R = Brightness;
				Color.G = Brightness;

				if (Brightness > 64)
				{
					Color.B = UINT8_MAX;
				}
				else
				{
					Color.B = Brightness;
				}
			}
		}

		MemObjAcc.FlushMemBuffer();
	}
	else
	{
		ml::Scene* Scene = ml::Scene::GetPtr();
		layer::Manager* LayerManager = layer::Manager::GetPtr();

		if (not Scene or not LayerManager)
		{
			return;
		}

		layer::AccManager LayerAcc;

		LoadingLayerObj = LayerAcc.CreateMemObj(1280, 720);

		layer::AccMemObj MemObjAcc(LoadingLayerObj);
		ml::SceneAccSystem SystemAcc(Scene->GetRenderer(), 0);
		ml::DrMovieTextureParams MovieTextureParams;

		MovieTextureParams.Texture = MemObjAcc.GetTexture();
		MovieTextureParams.bLinear = true;

		SystemAcc.SetMovieTexture(0, MovieTextureParams);

		ImageBuffer = mm::CallocN<uint8>(MM_TAG_ALLOC(fw::Mem_Proc), SPINNER_SIZE * SPINNER_SIZE);
	}
}
