#include "DrManager.h"

#include "DeviceFile.h"
#include "DeviceGraphics.h"
#include "DrAPCache.h"
#include "DrCalcManager.h"
#include "DrEnvManager.h"
#include "DrFilterLutManager.h"
#include "DrFogManager.h"
#include "DrGlobalIBLManager.h"
#include "DrIniManager.h"
#include "DrLightManager.h"
#include "DrMdoCtlSeam.h"
#include "DrMdoManager.h"
#include "DrPixelManager.h"
#include "DrPixelPostManager.h"
#include "DrPixelPostObjPersist.h"
#include "DrPixelPostObjSuperResolution.h"
#include "DrPixelShadowCacheManager.h"
#include "DrPostParams.h"
#include "DrShdLightGlobalIBL.h"
#include "DrShdLightManager.h"
#include "DrShdManager.h"
#include "DrStreamingManager.h"

#include "cloud/ObjManager.h"

#include "grlib/ColorTarget.h"
#include "grlib/Debug.h"
#include "grlib/Device.h"
#include "grlib/Display.h"
#include "grlib/State.h"

ml::DrManager::DrManager(ml::Scene* InScene)
{
	Scene = InScene;
	SeamReadLevel = ml::DrMdoSeamReadLevel_MidResTextures;

	ml::DrRenderView& MainView = Views[0];

	grlib::ColorTarget* MainRenderTarget = grlib::State::GetMainColorTarget();

	MainView.OutputWidth = MainRenderTarget->GetWidth();
	MainView.OutputHeight = MainRenderTarget->GetHeight();
	MainView.RenderWidth = MainView.OutputWidth;
	MainView.RenderHeight = MainView.OutputHeight;
	MainView.PixelCount = MainView.RenderWidth * MainView.RenderHeight;
	MainView.ViewIndex = 0;
	MainView.Flags.Set(ml::DrRenderViewFlag_Active);

	mm::MemHandle ProductMemHandle = ml::Mem_System;

	MemHandle = mm::CreateMemSection(ProductMemHandle, 0x1FB4000, "DrTop", mm::MemSectionFlag_None);
	SysMemHandle = mm::CreateMemSection(ProductMemHandle, 0xC0000, "DrSys", mm::MemSectionFlag_Multithread);
	ClassMemHandle = mm::CreateMemSection(ProductMemHandle, 0x400000, "DrClass", mm::MemSectionFlag_Multithread);
	WorkMemHandle = mm::CreateMemSection(ProductMemHandle, 0x2C00000, "DrWork", mm::MemSectionFlag_Multithread);
	StreamMemHandle = mm::CreateMemSection(ProductMemHandle, 0x180000, "DrTstm", mm::MemSectionFlag_Multithread);
	DataMemHandle = mm::CreateMemSection(ProductMemHandle, 0xC40000, "DrData", mm::MemSectionFlag_Multithread);
	GxWorkMemHandle = mm::CreateMemSection(ProductMemHandle, 0x32000, "DrGxWork", mm::MemSectionFlag_Multithread);

	PartIdHideBitmap.Initialize(DataMemHandle, 8192);

	for (uint8 i = 0; i < RENDER_VIEW_MAX; ++i)
	{
		PostParams[i] = mm::New<ml::DrPostParams>(MM_TAG_ALLOC(SysMemHandle));

		mm::Mem::Zero(PostParams[i]->Override_Dbl);
	}

	APCache = mm::New<ml::DrAPCache>(MM_TAG_ALLOC(SysMemHandle));
	ShaderManager = mm::New<ml::DrShdManager>(MM_TAG_ALLOC(SysMemHandle), this);
	FilterLutManager = mm::New<ml::DrFilterLutManager>(MM_TAG_ALLOC(SysMemHandle), this);
	ModelManager = mm::New<ml::DrMdoManager>(MM_TAG_ALLOC(SysMemHandle), this);
	PixelManager = mm::New<ml::DrPixelManager>(MM_TAG_ALLOC(SysMemHandle), this);

	IniManager = mm::New<ml::DrIniManager>(MM_TAG_ALLOC(SysMemHandle), this);
	IniManager->Initialize();

	AddView(0);
	SetActiveView(0);

	CloudManager = mm::New<cloud::Manager>(MM_TAG_ALLOC(SysMemHandle), Scene, ml::Mem_System, 0x420000);

	StreamingManager = mm::New<ml::DrStreamingManager>(MM_TAG_ALLOC(SysMemHandle));
	StreamingManager->Initialize(7168, 0x17C00000);
}

ml::DrManager::~DrManager()
{
	grlib::Display::Get().SetHDREnable(false);

	PartIdHideBitmap.Finalize();

	mm::Delete(SysMemHandle, ModelManager);
	mm::Delete(SysMemHandle, CloudManager);

	for (uint32 i = 0; i < ml::RENDER_VIEW_MAX; ++i)
	{
		mm::Delete(SysMemHandle, EnvManagers[i]);
		mm::Delete(SysMemHandle, GlobalIBLManagers[i]);
		mm::Delete(SysMemHandle, LightManagers[i]);
		mm::Delete(SysMemHandle, FogManagers[i]);
		mm::Delete(SysMemHandle, PostParams[i]);
		mm::Delete(SysMemHandle, CalcManagers[i]);
	}

	mm::Delete(SysMemHandle, PixelManager);
	mm::Delete(SysMemHandle, ShaderManager);
	mm::Delete(SysMemHandle, FilterLutManager);
	mm::Delete(SysMemHandle, StreamingManager);
	mm::Delete(SysMemHandle, IniManager);
	mm::Delete(SysMemHandle, APCache);

	mm::DeleteMemSection(SysMemHandle);
	mm::DeleteMemSection(ClassMemHandle);
	mm::DeleteMemSection(WorkMemHandle);
	mm::DeleteMemSection(StreamMemHandle);
	mm::DeleteMemSection(DataMemHandle);
	mm::DeleteMemSection(GxWorkMemHandle);
	mm::DeleteMemSection(MemHandle);
}

mm::Lock& ml::DrManager::GetLock()
{
	static mm::Lock Lock;

	return Lock;
}

ml::Scene& ml::DrManager::GetScene()
{
	return *Scene;
}

mm::MemHandle ml::DrManager::GetClassMem()
{
	return ClassMemHandle;
}

mm::MemHandle ml::DrManager::GetSysMem()
{
	return SysMemHandle;
}

mm::MemHandle ml::DrManager::GetWorkMem()
{
	return WorkMemHandle;
}

mm::MemHandle ml::DrManager::GetDataMem()
{
	return DataMemHandle;
}

mm::MemHandle ml::DrManager::GetStreamMem()
{
	return StreamMemHandle;
}

mm::MemHandle ml::DrManager::GetGxWorkMem()
{
	return GxWorkMemHandle;
}

void ml::DrManager::Begin()
{
	BeginSetup();

	StreamingManager->Begin();

	for (uint8 i = 0; i < RENDER_VIEW_MAX; ++i)
	{
		SetActiveView(i);

		ModelManager->SetActiveView(i);
		ModelManager->ListAddDelete(i);
	}

	for (uint8 i = 0; i < RENDER_VIEW_MAX; ++i)
	{
		SetActiveView(i);

		ModelManager->SetActiveView(i);
		ModelManager->ListUpdate(i);
	}

	ModelManager->Update();
	CloudManager->Update(Speed);

	CallbackLock.Enter();

	for (const ml::DrCallbackParams& Callback : Callbacks)
	{
		Callback.Object->IDrDrawCallback_Begin();
	}

	CallbackLock.Leave();
}

void ml::DrManager::End()
{
	CallbackLock.Enter();

	for (const ml::DrCallbackParams& Callback : Callbacks)
	{
		Callback.Object->IDrDrawCallback_End();
	}

	CallbackLock.Leave();

	SetActiveView(0);
}

void ml::DrManager::Update()
{
	ModelManager->BeginUpdate();

	for (uint8 i = 0; i < RENDER_VIEW_MAX; ++i)
	{
		ml::DrRenderView& View = Views[i];

		if (View.Flags.Test(ml::DrRenderViewFlag_Active))
		{
			UpdateView(i);
		}
		else
		{
			UpdateViewOffScreen(i);
		}
	}

	SetActiveView(0);

	ModelManager->EndUpdate();
	PixelManager->EndUpdate();
	StreamingManager->DispatchUpdateJob();
}

void ml::DrManager::Render()
{
	for (uint8 i = 0; i < RENDER_VIEW_MAX; ++i)
	{
		uint8 ViewIndex = RENDER_VIEW_MAX - i - 1;
		ml::DrRenderView& View = Views[ViewIndex];

		if (View.Flags.Test(ml::DrRenderViewFlag_Active))
		{
			RenderView(ViewIndex);
		}
	}

	PostParams[ActiveViewIndex]->PendingWeatherFadeDuration_Dbl[ml::DrDblNow] = 60.0f;
	PostParams[ActiveViewIndex]->bPendingEndWeatherFade_Dbl[ml::DrDblNow] = false;
	PixelManager->SetOutputTarget();

	if (grlib::Display::Get().IsHDREnable())
	{
		PixelManager->RenderHDROutput(grlib::State::GetMainColorTarget(), grlib::Display::Get().GetHDROutputTarget());
	}
}

void ml::DrManager::Tail()
{
	StreamingManager->WaitUpdateJob();

	ml::DrDblNext = ml::DrDblNow;
	ml::DrDblNow = 1 - ml::DrDblNow;

	if (not bDebugPause)
	{
		ml::DrDblPauseNow = ml::DrDblNow;
	}
}

void ml::DrManager::BeginSetup()
{
	bStreamingRead_Dbl[ml::DrDblNow] = false;
	bSeamActive_Dbl[ml::DrDblNow] = false;
	bSeamRead_Dbl[ml::DrDblNow] = false;
	bShadowCacheRender_Dbl[ml::DrDblNow] = false;

	if (bPendingUpscaleParams_Dbl[ml::DrDblNow])
	{
		for (uint8 i = 0; i < RENDER_VIEW_MAX; ++i)
		{
			if (Views[i].Flags.Test(ml::DrRenderViewFlag_Active))
			{
				ApplyUpscaleParams(GetPostParams(i), PendingUpscaleParams_Dbl[ml::DrDblNow]);
			}
		}

		ApplyUpscaleParams(IniManager->GetDefaultPostParams(), PendingUpscaleParams_Dbl[ml::DrDblNow]);

		bPendingUpscaleParams_Dbl[ml::DrDblNow] = false;
	}

	if (bPendingHDRParams_Dbl[ml::DrDblNow])
	{
		ApplyHDRParams(PendingHDRParams_Dbl[ml::DrDblNow]);

		bPendingHDRParams_Dbl[ml::DrDblNow] = false;
	}

	grlib::Display::Get().SetHDREnable(PostParams[0]->bHDR);

	float NewDayTime = PendingDayTime_Dbl[ml::DrDblNow];

	if (mm::Math::Abs(NewDayTime - DayTime) < 0.2f)
	{
		DayTime += (NewDayTime - DayTime) * mm::Math::RateAlpha(0.1f, Speed);
	}
	else
	{
		DayTime = NewDayTime;
	}

	if (PendingPersistImage_Dbl[ml::DrDblNow])
	{
		PixelManager->GetPostManager().GetPersist().SetEnable(PendingPersistImage_Dbl[ml::DrDblNow] == 1 ? true : false);
		PendingPersistImage_Dbl[ml::DrDblNow] = 0;
	}

	if (bPendingQualityParams_Dbl[ml::DrDblNow])
	{
		ApplyQualityParams(GetPostParams(0), PendingQualityParams_Dbl[ml::DrDblNow]);
		ApplyQualityParams(IniManager->GetDefaultPostParams(), PendingQualityParams_Dbl[ml::DrDblNow]);

		bPendingQualityParams_Dbl[ml::DrDblNow] = false;
	}

	if (not PendingRemoveRenderViewIndices_Dbl[ml::DrDblNow].IsEmpty())
	{
		for (uint8 ViewIndex : PendingRemoveRenderViewIndices_Dbl[ml::DrDblNow])
		{
			RemoveView(ViewIndex);
		}

		SetActiveView(0);

		PendingRemoveRenderViewIndices_Dbl[ml::DrDblNow].Clear();
	}

	if (not PendingAddRenderViewParams_Dbl[ml::DrDblNow].IsEmpty())
	{
		for (const ml::DrRenderViewParams& Params : PendingAddRenderViewParams_Dbl[ml::DrDblNow])
		{
			ml::DrRenderView& View = Views[Params.ViewIndex];

			View.ViewIndex = Params.ViewIndex;

			View.OutputWidth = Params.Width;
			View.OutputHeight = Params.Height;
			View.RenderWidth = Params.Width;
			View.RenderHeight = Params.Height;
			View.PixelCount = Params.Width * Params.Height;
			View.Flags.Set(ml::DrRenderViewFlag_Active);

			if (Params.bOffscreenAlpha)
			{
				View.Flags.Set(ml::DrRenderViewFlag_OffscreenAlpha);
			}

			View.ClearColor = Params.ClearColor;
			View.bClear = Params.bClear;
			View.Handle = Params.Handle;

			AddView(Params.ViewIndex);
		}

		SetActiveView(0);

		PendingAddRenderViewParams_Dbl[ml::DrDblNow].Clear();
	}

	for (uint32 i = 0; i < RENDER_VIEW_MAX; ++i)
	{
		ReadyRenderViewHandles_Dbl[i][ml::DrDblNow] = Views[i].Handle;
		RenderViewColorTargets_Dbl[i][ml::DrDblNow] = PixelManager->GetOutputTarget(i);
	}

	uint32 MovieTextureBitmap = PendingMovieTextureBitmap_Dbl[ml::DrDblNow];

	if (MovieTextureBitmap)
	{
		for (uint32 i = 0; i < MOVIE_TEXTURE_MAX; ++i)
		{
			if (mm::Bit::Test(MovieTextureBitmap, i))
			{
				MovieTextureParams[i] = PendingMovieTextureParams_Dbl[i][ml::DrDblNow];
			}
		}

		PendingMovieTextureBitmap_Dbl[ml::DrDblNow] = 0;
	}

	if (not PendingAddCallbacks_Dbl[ml::DrDblNow].IsEmpty())
	{
		for (const ml::DrCallbackParams& Callback : PendingAddCallbacks_Dbl[ml::DrDblNow])
		{
			Callbacks.InsertWhere([&Callback](const ml::DrCallbackParams& IterCallback)
			{
				return Callback.Priority >= IterCallback.Priority;
			}, Callback);
		}

		PendingAddCallbacks_Dbl[ml::DrDblNow].Clear();
	}

	ViewSkipRenderBitmap |= PendingAddViewSkipRenderBitmap_Dbl[ml::DrDblNow];
	ViewSkipRenderBitmap &= ~PendingRemoveViewSkipRenderBitmap_Dbl[ml::DrDblNow];

	PendingAddViewSkipRenderBitmap_Dbl[ml::DrDblNow] = 0;
	PendingRemoveViewSkipRenderBitmap_Dbl[ml::DrDblNow] = 0;

	if (PendingOutputViewIndex != NO_INDEX)
	{
		OutputViewIndex = PendingOutputViewIndex;
		PendingOutputViewIndex = NO_INDEX;
	}

	for (uint8 i = 0; i < RENDER_VIEW_MAX; ++i)
	{
		ml::DrRenderView& View = Views[i];

		if (not View.Flags.Test(ml::DrRenderViewFlag_Active))
		{
			continue;
		}

		SetActiveView(i);

		ml::DrPostParams& PostParams = GetPostParams(i);
		uint16 OutputWidth = View.OutputWidth;
		uint16 OutputHeight = View.OutputHeight;
		bool bHDR = grlib::Display::Get().IsHDREnable() and (IsUpscaleView(i) or View.bHDR);

		if (i == 0 or IsOutputView(i))
		{
			grlib::ColorTarget* MainRenderTarget = grlib::State::GetMainColorTarget();

			OutputWidth = MainRenderTarget->GetWidth();
			OutputHeight = MainRenderTarget->GetHeight();
		}

		if (not OutputWidth or not OutputHeight)
		{
			continue;
		}

		mm::Vec2 RenderScale = PostParams.RenderScale;
		uint16 RenderWidth = OutputWidth * RenderScale.X;
		uint16 RenderHeight = OutputHeight * RenderScale.Y;
		float LodBias = 0.0f;
		const ml::DrPixelPostObjSuperResolution& SuperResolution = PixelManager->GetPostManager(i).GetSuperResolution();
		bool bUpscale = SuperResolution.GetRenderResolution(OutputWidth, OutputHeight, RenderWidth, RenderHeight);

		if (bUpscale)
		{
			RenderScale.X = mm::Math::FDiv(RenderWidth, OutputWidth);
			RenderScale.Y = mm::Math::FDiv(RenderHeight, OutputHeight);
			LodBias = mm::Math::Log2(RenderScale.X) - 1.0f + FLT_EPSILON;
		}
		else if (IsUpscaleView(i) and PostParams.bTMAA and SuperResolution.GetValidUpscaleMethod(PostParams.TMAAUpscaleMethod) == ml::DrUpscaleMethod_TAA)
		{
			switch (PostParams.TMAAUpscaleQuality)
			{
				case 1:
					RenderScale = mm::Vec2(0.5f);
					break;
				case 2:
					RenderScale = mm::Vec2(0.6f);
					break;
				case 3:
					RenderScale = mm::Vec2(0.7f);
					break;
				case 4:
					RenderScale = mm::Vec2(0.85f);
					break;
				case 5:
					RenderScale = mm::Vec2::One;
					break;
			}

			RenderWidth = OutputWidth * RenderScale.X;
			RenderHeight = OutputHeight * RenderScale.Y;
		}

		View.LodBias = LodBias;

		if (View.OutputWidth != OutputWidth or View.OutputHeight != OutputHeight or View.bHDR != bHDR or View.Flags.Test(ml::DrRenderViewFlag_New))
		{
			View.ResizeState = ml::DrViewResizeState_Both;
		}
		else if (View.RenderWidth != RenderWidth or View.RenderHeight != RenderHeight or View.bUpscale != bUpscale or PostParams.bViewReset)
		{
			View.ResizeState = ml::DrViewResizeState_Even;
		}
		else if (View.ResizeState == ml::DrViewResizeState_Even)
		{
			View.ResizeState = ml::DrViewResizeState_Odd;
		}
		else if (View.ResizeState == ml::DrViewResizeState_Odd)
		{
			View.ResizeState = ml::DrViewResizeState_None;

			continue;
		}
		else
		{
			continue;
		}

		PostParams.bViewReset = false;

		View.OutputWidth = OutputWidth;
		View.OutputHeight = OutputHeight;
		View.bHDR = bHDR;
		View.bUpscale = bUpscale;
		View.RenderWidth = RenderWidth;
		View.RenderHeight = RenderHeight;
		View.RenderScale = RenderScale;
		View.PixelCount = View.RenderWidth * View.RenderHeight;
		View.Flags.Clear(ml::DrRenderViewFlag_New);

		PixelManager->ResizeView(View.ResizeState);

		CallbackLock.Enter();

		for (const ml::DrCallbackParams& Callback : Callbacks)
		{
			Callback.Object->IDrDrawCallback_Resize(&DrawWorkInfo[ActiveViewIndex], View.ResizeState);
		}

		CallbackLock.Leave();
	}
}

void ml::DrManager::SetActiveView(uint8 InViewIndex)
{
	ActiveView = &Views[InViewIndex];
	ActiveViewIndex = InViewIndex;

	ActiveCalcManager = CalcManagers[InViewIndex];
	ActiveLightManager = LightManagers[InViewIndex];
	ActiveFogManager = FogManagers[InViewIndex];
	ActiveEnvManager = EnvManagers[InViewIndex];
	ActiveGlobalIBLManager = GlobalIBLManagers[InViewIndex];

	ModelManager->SetActiveView(InViewIndex);
	ShaderManager->SetActiveView(InViewIndex);
	PixelManager->SetActiveView(InViewIndex);
}

void ml::DrManager::AddView(uint8 InViewIndex)
{
	ActiveView = &Views[InViewIndex];
	ActiveViewIndex = InViewIndex;

	*PostParams[InViewIndex] = IniManager->GetDefaultPostParams();

	CalcManagers[InViewIndex] = mm::New<ml::DrCalcManager>(MM_TAG_ALLOC(SysMemHandle), this, InViewIndex);
	LightManagers[InViewIndex] = mm::New<ml::DrLightManager>(MM_TAG_ALLOC(SysMemHandle), this);
	FogManagers[InViewIndex] = mm::New<ml::DrFogManager>(MM_TAG_ALLOC(SysMemHandle), this);
	EnvManagers[InViewIndex] = mm::New<ml::DrEnvManager>(MM_TAG_ALLOC(SysMemHandle), this, LightManagers[InViewIndex], FogManagers[InViewIndex], InViewIndex);
	GlobalIBLManagers[InViewIndex] = mm::New<ml::DrGlobalIBLManager>(MM_TAG_ALLOC(SysMemHandle), this, InViewIndex);

	PixelManager->AddView(InViewIndex);
	ShaderManager->AddView(InViewIndex);
	ModelManager->AddView(InViewIndex);

	ActiveView->Flags.Set(ml::DrRenderViewFlag_New);
}

void ml::DrManager::RemoveView(uint8 InViewIndex)
{
	if (not Views[InViewIndex].Flags.Test(ml::DrRenderViewFlag_Active))
	{
		return;
	}

	SetActiveView(InViewIndex);

	mm::SafeDelete(SysMemHandle, EnvManagers[InViewIndex]);
	mm::SafeDelete(SysMemHandle, GlobalIBLManagers[InViewIndex]);
	mm::SafeDelete(SysMemHandle, LightManagers[InViewIndex]);
	mm::SafeDelete(SysMemHandle, FogManagers[InViewIndex]);
	mm::SafeDelete(SysMemHandle, CalcManagers[InViewIndex]);

	PixelManager->RemoveView(InViewIndex);
	ShaderManager->RemoveView(InViewIndex);
	ModelManager->RemoveView(InViewIndex);

	Views[InViewIndex] = ml::DrRenderView();
}

const ml::DrRenderView& ml::DrManager::GetView(uint8 InViewIndex) const
{
	if (InViewIndex == NO_INDEX)
	{
		return *ActiveView;
	}
	else
	{
		return Views[InViewIndex];
	}
}

ml::DrDrawWorkInfo& ml::DrManager::GetWorkInfo(uint8 InViewIndex)
{
	if (InViewIndex == NO_INDEX)
	{
		return DrawWorkInfo[ActiveViewIndex];
	}
	else
	{
		return DrawWorkInfo[InViewIndex];
	}
}

ml::DrPostParams& ml::DrManager::GetPostParams(uint8 InViewIndex) const
{
	if (InViewIndex == NO_INDEX)
	{
		return *PostParams[ActiveViewIndex];
	}
	else
	{
		return *PostParams[InViewIndex];
	}
}

ml::DrIniManager& ml::DrManager::GetIniManager() const
{
	return *IniManager;
}

ml::DrAPCache& ml::DrManager::GetAPCache() const
{
	return *APCache;
}

ml::DrLightManager& ml::DrManager::GetLightManager(uint8 InViewIndex) const
{
	if (InViewIndex == NO_INDEX)
	{
		return *ActiveLightManager;
	}
	else
	{
		return *LightManagers[InViewIndex];
	}
}

ml::DrFogManager& ml::DrManager::GetFogManager(uint8 InViewIndex) const
{
	if (InViewIndex == NO_INDEX)
	{
		return *ActiveFogManager;
	}
	else
	{
		return *FogManagers[InViewIndex];
	}
}

ml::DrEnvManager& ml::DrManager::GetEnvManager(uint8 InViewIndex) const
{
	if (InViewIndex == NO_INDEX)
	{
		return *ActiveEnvManager;
	}
	else
	{
		return *EnvManagers[InViewIndex];
	}
}

ml::DrGlobalIBLManager& ml::DrManager::GetGlobalIBLManager(uint8 InViewIndex) const
{
	if (InViewIndex == NO_INDEX)
	{
		return *ActiveGlobalIBLManager;
	}
	else
	{
		return *GlobalIBLManagers[InViewIndex];
	}
}

ml::DrCalcManager& ml::DrManager::GetCalcManager(uint8 InViewIndex) const
{
	if (InViewIndex == NO_INDEX)
	{
		return *ActiveCalcManager;
	}
	else
	{
		return *CalcManagers[InViewIndex];
	}
}

ml::DrShdManager& ml::DrManager::GetShaderManager() const
{
	return *ShaderManager;
}

ml::DrFilterLutManager& ml::DrManager::GetFilterLutManager() const
{
	return *FilterLutManager;
}

ml::DrMdoManager& ml::DrManager::GetModelManager() const
{
	return *ModelManager;
}

ml::DrPixelManager& ml::DrManager::GetPixelManager() const
{
	return *PixelManager;
}

ml::DrStreamingManager& ml::DrManager::GetStreamingManager() const
{
	return *StreamingManager;
}

cloud::Manager& ml::DrManager::GetCloudManager() const
{
	return *CloudManager;
}

void ml::DrManager::SetViewRenderSkip(uint8 InViewIndex, bool bInEnable)
{
	if (bInEnable)
	{
		mm::Bit::Set(PendingAddViewSkipRenderBitmap_Dbl[ml::DrDblNext], InViewIndex);
		mm::Bit::Clear(PendingRemoveViewSkipRenderBitmap_Dbl[ml::DrDblNext], InViewIndex);
	}
	else
	{
		mm::Bit::Set(PendingRemoveViewSkipRenderBitmap_Dbl[ml::DrDblNext], InViewIndex);
		mm::Bit::Clear(PendingAddViewSkipRenderBitmap_Dbl[ml::DrDblNext], InViewIndex);
	}
}

bool ml::DrManager::IsViewRenderSkip(uint8 InViewIndex) const
{
	return mm::Bit::Test(ViewSkipRenderBitmap, InViewIndex);
}

void ml::DrManager::SetOutputView(uint8 InViewIndex)
{
	PendingOutputViewIndex = InViewIndex;
}

bool ml::DrManager::IsOutputView(uint8 InViewIndex) const
{
	return OutputViewIndex == InViewIndex;
}

bool ml::DrManager::IsUpscaleView(uint8 InViewIndex) const
{
	return InViewIndex == 0 or IsOutputView(InViewIndex);
}

void ml::DrManager::UpdateView(uint8 InViewIndex)
{
	SetActiveView(InViewIndex);

	DrawWorkInfo[InViewIndex].ViewIndex = InViewIndex;
	DrawWorkInfo[InViewIndex].bDebugRender = GetDebugRenderMode() != ml::DrDebugRenderMode_None;

	APCache->Begin();
	ActiveCalcManager->BeginUpdateView();
	ActiveLightManager->BeginUpdateView();
	ActiveFogManager->BeginUpdateView();
	ActiveLightManager->UpdateView();
	ActiveEnvManager->UpdateView();
	FilterLutManager->Update(InViewIndex);
	ActiveGlobalIBLManager->UpdateView();
	ShaderManager->UpdateView();
	PixelManager->BeginUpdateView();
	ActiveFogManager->EndUpdateView();

	CallbackLock.Enter();

	for (const ml::DrCallbackParams& Callback : Callbacks)
	{
		Callback.Object->IDrDrawCallback_Update(&DrawWorkInfo[ActiveViewIndex]);
	}

	CallbackLock.Leave();

	ModelManager->UpdateView();
	ActiveLightManager->EndUpdateView();
	PixelManager->EndUpdateView();
	ActiveCalcManager->EndUpdateView();
}

void ml::DrManager::UpdateViewOffScreen(uint8 InViewIndex)
{
	ModelManager->SetActiveView(InViewIndex);
	ModelManager->UpdateViewOffScreen();
}

void ml::DrManager::RenderView(uint8 InViewIndex)
{
	GRL_DRAW_SCOPE_V("View %d", InViewIndex);

	SetActiveView(InViewIndex);

	if (InViewIndex != 0 and not ModelManager->GetRenderInfo().bModel)
	{
		return;
	}

	DrawWorkInfo[InViewIndex].ViewIndex = InViewIndex;

	{
		GRL_DRAW_SCOPE("Begin");

		APCache->Begin();
		PixelManager->BeginRenderView();
	}

	ml::DrPixelPostManager& PostManager = PixelManager->GetPostManager();

	RenderScene();

	if (not IsViewRenderSkip(InViewIndex))
	{
		PixelManager->ClearAccumBuffers();
		PixelManager->RenderDeferredFirst();
		PixelManager->RenderDeferredLast();

		if (PostManager.GetRefractionAlpha() < 0.05f)
		{
			RenderOcclusion(false);
		}
	}

	if (not IsViewRenderSkip(InViewIndex))
	{
		PixelManager->RenderSkydome();

		APCache->Begin();
		PixelManager->SetAlphaRenderTarget();

		bool bRenderGlass = ModelManager->GetRenderInfo().bGlass;
		bool bRenderSSR = PostManager.GetRefractionAlpha() > 0.0f and bAutoResetScene;

		if (bRenderGlass or bRenderSSR)
		{
			PostManager.RenderRefractionMap(bRenderGlass, bRenderSSR);
		}

		APCache->Begin();
		PixelManager->ResetRenderTarget();
		PixelManager->SetGodRayRenderTarget();
		PixelManager->RenderGodRay();

		{
			GRL_DRAW_SCOPE("Alpha");

			APCache->Begin();
			PixelManager->ResetRenderTarget();
			PixelManager->SetAlphaRenderTarget();
			ModelManager->RenderAlpha();

			CallbackLock.Enter();

			for (const ml::DrCallbackParams& Callback : Callbacks)
			{
				Callback.Object->IDrDrawCallback_RenderAlpha(&DrawWorkInfo[ActiveViewIndex]);
			}

			CallbackLock.Leave();
		}
	}

	if (not IsViewRenderSkip(InViewIndex))
	{
		CallbackLock.Enter();

		for (const ml::DrCallbackParams& Callback : Callbacks)
		{
			Callback.Object->IDrDrawCallback_RenderLastAlpha(&DrawWorkInfo[ActiveViewIndex]);
		}

		CallbackLock.Leave();

		bool bRenderGlass = ModelManager->GetRenderInfo().bSpGlass;
		bool bRenderSSR = PostManager.GetRefractionAlpha() > 0.0f and not bAutoResetScene;

		if (bRenderGlass or bRenderSSR)
		{
			PostManager.RenderRefractionMap(bRenderGlass, bRenderSSR);
		}

		APCache->Begin();
		PixelManager->ResetRenderTarget();
		PixelManager->SetAlphaRenderTarget();

		{
			GRL_DRAW_SCOPE("Sp alpha");

			ModelManager->RenderSpAlpha();
		}
	}

	PixelManager->RenderLast();

	if (InViewIndex == 0)
	{
		RenderCapture(false);
	}

	PixelManager->SetOutputTarget();

	if (InViewIndex == 0 and bPendingScreenshots_Dbl[ml::DrDblNow])
	{
		grlib::Device::Get().TakeScreenshot([](const void* InData, uint32 InWidth, uint32 InHeight)
		{
			ml::DeviceGraphics::SaveScreenshot(InData, InWidth, InHeight);
		});

		bPendingScreenshots_Dbl[ml::DrDblNow] = false;
	}

	DrawWorkInfo[ActiveViewIndex].FrameGenerationTarget = PostManager.GetSuperResolution().GetFrameGenerationTarget();

	CallbackLock.Enter();

	for (const ml::DrCallbackParams& Callback : Callbacks)
	{
		Callback.Object->IDrDrawCallback_RenderFinal(&DrawWorkInfo[ActiveViewIndex]);
	}

	CallbackLock.Leave();

	PostManager.GetSuperResolution().RenderFrameGenerationBegin();
	PixelManager->SetOutputTarget();

	CallbackLock.Enter();

	for (const ml::DrCallbackParams& Callback : Callbacks)
	{
		Callback.Object->IDrDrawCallback_RenderUI(&DrawWorkInfo[ActiveViewIndex]);
	}

	CallbackLock.Leave();

	PostManager.GetSuperResolution().RenderFrameGenerationEnd();
	PixelManager->GetPostManager().GetPersist().Render();

	if (InViewIndex == 0)
	{
		if (not IsViewRenderSkip(InViewIndex))
		{
			RenderCapture(true);
		}
	}

	{
		GRL_DRAW_SCOPE("End");

		ActiveCalcManager->EndRenderView();
		PixelManager->EndRenderView();
	}
}

void ml::DrManager::RenderOcclusion(bool bInFullResDepth)
{
	GRL_DRAW_SCOPE("Occlusion");

	ModelManager->RenderOcclusion(bInFullResDepth);

	if (bInFullResDepth)
	{
		PixelManager->SetRenderViewport();
		PixelManager->ResetRenderTarget();
	}
	else
	{
		PixelManager->SetOutputTarget();
	}
}

void ml::DrManager::RenderScene()
{
	if (not IsViewRenderSkip(ActiveViewIndex))
	{
		ml::DrPixelPostManager& PostManager = PixelManager->GetPostManager();

		PixelManager->RenderFirst();

		{
			GRL_DRAW_SCOPE("Setup");

			PixelManager->SetRenderViewport();
			APCache->Begin();
			PixelManager->SetGBufferRenderTarget();
			ModelManager->SetupRender();
		}

		{
			GRL_DRAW_SCOPE("Depth prepass");

			APCache->BeginDepthRender();
			PixelManager->SetDepthPrepassRenderTarget();
			ModelManager->RenderDepthPrepass();
			APCache->EndDepthRender();
		}

		{
			GRL_DRAW_SCOPE("Thickness first");

			PixelManager->SetThicknessRenderTarget();
			APCache->BeginThicknessFirstRender();
			ModelManager->RenderThicknessFirst();
			APCache->EndThicknessFirstRender();
			PixelManager->EndThicknessRenderTarget();
		}

		{
			GRL_DRAW_SCOPE("Thickness second");

			APCache->BeginThicknessSecondRender();
			ModelManager->RenderThicknessSecond();
			APCache->EndThicknessSecondRender();
		}

		{
			GRL_DRAW_SCOPE("Opacity");

			PixelManager->SetGBufferRenderTarget();
			APCache->Begin();
			ModelManager->RenderOpacity();
		}

		{
			GRL_DRAW_SCOPE("Shadow only");

			ModelManager->RenderShadowCacheOnly();
		}

		if (PostManager.GetRefractionAlpha() >= 0.05f)
		{
			bool bRenderDownDepth = PostManager.IsRenderDownDepth();

			PostManager.SetRenderDownDepth();
			PostManager.RenderDownDepth(false, false, false);

			PixelManager->RenderDownColor();
			PixelManager->SetRenderViewport();

			if (bRenderDownDepth)
			{
				PostManager.SetRenderDownDepth();
			}
		}

		if (PostManager.GetRefractionAlpha() >= 0.05f)
		{
			RenderOcclusion(true);
		}

		if (PixelManager->GetPostManager().IsRenderRefraction())
		{
			GRL_DRAW_SCOPE("Refraction");

			PixelManager->BeginRenderRefraction();
			ModelManager->RenderRefraction();
			PixelManager->EndRenderRefraction();
			APCache->EndRefractionRender();
		}

		{
			GRL_DRAW_SCOPE("GBuffer last");

			APCache->Begin();
			PixelManager->ResetRenderTarget();
			PixelManager->SetGBufferRenderTarget();
			ModelManager->RenderGBufferLast();
			APCache->EndGBufferRender();
			PixelManager->EndGBufferRenderTarget();
		}
	}

	CallbackLock.Enter();

	for (const ml::DrCallbackParams& Callback : Callbacks)
	{
		Callback.Object->IDrDrawCallback_RenderOpacity(&DrawWorkInfo[ActiveViewIndex]);
	}

	CallbackLock.Leave();

	APCache->Begin();
}

void ml::DrManager::RenderCapture(bool bInFinal)
{
	if (not bPendingCaptures_Dbl[ml::DrDblNow])
	{
		return;
	}

	const ml::DrCaptureParams& Params = PendingCaptureParams_Dbl[ml::DrDblNow];

	if (Params.bFinal != bInFinal)
	{
		return;
	}

	PixelManager->RenderCapture(Params.ColorTarget, Params.Width, Params.Height);
	bPendingCaptures_Dbl[ml::DrDblNow] = false;
}

void ml::DrManager::RenderBlurCallback()
{
	for (const ml::DrCallbackParams& Callback : Callbacks)
	{
		Callback.Object->IDrDrawCallback_RenderBlur(&DrawWorkInfo[ActiveViewIndex]);
	}
}

void ml::DrManager::RegisterCallback(ml::IDrDrawCallback* InCallback, int8 InPriority)
{
	ml::DrCallbackParams& Callback = PendingAddCallbacks_Dbl[ml::DrDblNext].Add();

	Callback.Object = InCallback;
	Callback.Priority = InPriority;
}

void ml::DrManager::UnregisterCallback(ml::IDrDrawCallback* InCallback)
{
	{
		MM_SCOPED_LOCK(CallbackLock);

		Callbacks.RemoveWhere([InCallback](const ml::DrCallbackParams& IterCallback)
		{
			return IterCallback.Object == InCallback;
		});
	}

	PendingAddCallbacks_Dbl[0].RemoveWhere([InCallback](const ml::DrCallbackParams& IterCallback)
	{
		return IterCallback.Object == InCallback;
	});

	PendingAddCallbacks_Dbl[1].RemoveWhere([InCallback](const ml::DrCallbackParams& IterCallback)
	{
		return IterCallback.Object == InCallback;
	});
}

uint32 ml::DrManager::AddRenderView(const ml::DrRenderViewParams& InParams)
{
	ml::DrRenderViewParams& Params = PendingAddRenderViewParams_Dbl[ml::DrDblNext].Add(InParams);

	Params.Handle = RenderViewHandleCounter.Next();

	return Params.Handle;
}

void ml::DrManager::RemoveRenderView(uint8 InViewIndex)
{
	PendingAddRenderViewParams_Dbl[ml::DrDblNext].RemoveWhere([&](const ml::DrRenderViewParams& IterRenderViewParams)
	{
		return IterRenderViewParams.ViewIndex == InViewIndex;
	});

	PendingRemoveRenderViewIndices_Dbl[ml::DrDblNext].Add(InViewIndex);
}

bool ml::DrManager::IsRenderViewReady(uint8 InViewIndex, uint32 InHandle)
{
	return ReadyRenderViewHandles_Dbl[InViewIndex][ml::DrDblNext] == InHandle;
}

grlib::ColorTarget* ml::DrManager::GetRenderViewColorTarget(uint8 InViewIndex) const
{
	return RenderViewColorTargets_Dbl[InViewIndex][ml::DrDblNext];
}

void ml::DrManager::SetMovieTexture(uint32 InIndex, const ml::DrMovieTextureParams& InParams)
{
	PendingMovieTextureParams_Dbl[InIndex][ml::DrDblNext] = InParams;

	mm::Bit::Set(PendingMovieTextureBitmap_Dbl[ml::DrDblNext], InIndex);
}

void ml::DrManager::ClearMovieTexture(uint32 InIndex)
{
	PendingMovieTextureParams_Dbl[InIndex][ml::DrDblNext] = ml::DrMovieTextureParams();

	mm::Bit::Set(PendingMovieTextureBitmap_Dbl[ml::DrDblNext], InIndex);
}

void ml::DrManager::StartCapture(const ml::DrCaptureParams& InParams)
{
	PendingCaptureParams_Dbl[ml::DrDblNext] = InParams;
	bPendingCaptures_Dbl[ml::DrDblNext] = true;
}

void ml::DrManager::TakeScreenshot()
{
	bPendingScreenshots_Dbl[ml::DrDblNext] = true;
}

void ml::DrManager::SetPersistImage(bool bInEnable)
{
	if (bInEnable)
	{
		PendingPersistImage_Dbl[ml::DrDblNext] = 1;
	}
	else
	{
		PendingPersistImage_Dbl[ml::DrDblNext] = 2;
	}
}

void ml::DrManager::SetHidePartId(uint16 InId, bool bInEnable)
{
	if (PartIdHideBitmap.Test(InId) == bInEnable)
	{
		return;
	}

	PartIdHideBitmap.Set(InId, bInEnable);
	PixelManager->GetShadowCacheManager().SetVariance();
}

void ml::DrManager::SetSpeed(float InSpeed)
{
	Speed = InSpeed;
}

void ml::DrManager::SetDayTime(float InTime)
{
	PendingDayTime_Dbl[ml::DrDblNext] = mm::Math::Sat(InTime);
}

void ml::DrManager::SetAutoResetScene(bool bInEnable)
{
	bAutoResetScene = bInEnable;
}

void ml::DrManager::SetLockViewer(bool bInEnable)
{
	bLockViewer = bInEnable;
}

void ml::DrManager::SetCameraLight(bool bInEnable)
{
	bCameraLight = bInEnable;
}

void ml::DrManager::SetGamma(float InGamma)
{
	Gamma = InGamma;
}

void ml::DrManager::SetUpscaleParams(const ml::DrUpscaleParams& InParams)
{
	PendingUpscaleParams_Dbl[ml::DrDblNext] = InParams;
	bPendingUpscaleParams_Dbl[ml::DrDblNext] = true;
}

void ml::DrManager::ApplyUpscaleParams(ml::DrPostParams& OutPostParams, const ml::DrUpscaleParams& InParams)
{
	bool bTMAA = InParams.Method != ml::DrUpscaleMethod_Off;

	if (OutPostParams.bTMAA != bTMAA)
	{
		OutPostParams.bTMAA = bTMAA;
		OutPostParams.bTMAAReset = true;
	}

	if (bTMAA)
	{
		OutPostParams.TMAAUpscaleMethod = InParams.Method;
	}

	OutPostParams.TMAAUpscaleQuality = InParams.Quality;
}

void ml::DrManager::SetHDRParams(const ml::DrHDRParams& InParams)
{
	PendingHDRParams_Dbl[ml::DrDblNext] = InParams;
	bPendingHDRParams_Dbl[ml::DrDblNext] = true;
}

void ml::DrManager::ApplyHDRParams(const ml::DrHDRParams& InParams)
{
	ml::DrPostParams& Params = GetPostParams(0);

	Params.bHDR = InParams.bEnable;
	Params.bHDRAuto = InParams.bAuto;
	Params.HDRPaperWhite = InParams.PaperWhite;
	Params.HDRPeakLuminance = InParams.PeakLuminance;
	Params.HDRHighlightScale = InParams.HighlightScale;
}

void ml::DrManager::SetQualityParams(const ml::DrQualityParams& InParams)
{
	PendingQualityParams_Dbl[ml::DrDblNext] = InParams;
	bPendingQualityParams_Dbl[ml::DrDblNext] = true;
}

void ml::DrManager::ApplyQualityParams(ml::DrPostParams& OutPostParams, const ml::DrQualityParams& InParams)
{
	cloud::ObjParams& CloudParams = CloudManager->GetObjManager().GetParams();
	bool bPrevIBLShadowHalfRes = OutPostParams.bIBLShadowHalfRes;
	uint8 PrevShadowRaytraceScaleLevel = OutPostParams.ShadowRaytraceScaleLevel;
	uint8 PrevSSRScaleLevel = OutPostParams.SSRScaleLevel;
	uint8 PrevBloomScaleLevel = OutPostParams.BloomScaleLevel;

	switch (InParams.Shadow)
	{
		case ml::DrQualityLevel_Low:
			OutPostParams.ShadowMapQuality = 1;
			OutPostParams.ShadowCharacterQuality = 1;
			OutPostParams.bIBLShadowHalfRes = true;
			OutPostParams.ShadowRaytraceScaleLevel = 2;
			break;
		case ml::DrQualityLevel_Medium:
			OutPostParams.ShadowMapQuality = 2;
			OutPostParams.ShadowCharacterQuality = 2;
			OutPostParams.bIBLShadowHalfRes = true;
			OutPostParams.ShadowRaytraceScaleLevel = 2;
			break;
		case ml::DrQualityLevel_High:
			OutPostParams.ShadowMapQuality = 3;
			OutPostParams.ShadowCharacterQuality = 3;
			OutPostParams.bIBLShadowHalfRes = false;
			OutPostParams.ShadowRaytraceScaleLevel = 1;
			break;
		case ml::DrQualityLevel_Ultra:
			OutPostParams.ShadowMapQuality = 4;
			OutPostParams.ShadowCharacterQuality = 4;
			OutPostParams.bIBLShadowHalfRes = false;
			OutPostParams.ShadowRaytraceScaleLevel = 0;
			break;
	}

	switch (InParams.Reflection)
	{
		case ml::DrQualityLevel_Low:
			OutPostParams.bSSR = false;
			break;
		case ml::DrQualityLevel_Medium:
			OutPostParams.bSSR = true;
			OutPostParams.SSRScaleLevel = 2;
			break;
		case ml::DrQualityLevel_High:
			OutPostParams.bSSR = true;
			OutPostParams.SSRScaleLevel = 1;
			break;
		case ml::DrQualityLevel_Ultra:
			OutPostParams.bSSR = true;
			OutPostParams.SSRScaleLevel = 0;
			break;
	}

	switch (InParams.PostProcessing)
	{
		case ml::DrQualityLevel_Low:
			OutPostParams.BloomScaleLevel = 2;
			OutPostParams.bMotionBlurHighQuality = false;
			OutPostParams.bMotionBlurGaussianBlur = false;
			OutPostParams.bTSSAO = false;
			OutPostParams.bTSSAONormalsQuarter = true;
			OutPostParams.bTSSAOSelectiveFiltering = false;
			break;
		case ml::DrQualityLevel_Medium:
			OutPostParams.BloomScaleLevel = 2;
			OutPostParams.bMotionBlurHighQuality = false;
			OutPostParams.bMotionBlurGaussianBlur = false;
			OutPostParams.bTSSAO = true;
			OutPostParams.bTSSAONormalsQuarter = true;
			OutPostParams.bTSSAOSelectiveFiltering = false;
			break;
		case ml::DrQualityLevel_High:
			OutPostParams.BloomScaleLevel = 1;
			OutPostParams.bMotionBlurHighQuality = true;
			OutPostParams.bMotionBlurGaussianBlur = true;
			OutPostParams.bTSSAO = true;
			OutPostParams.bTSSAONormalsQuarter = true;
			OutPostParams.bTSSAOSelectiveFiltering = false;
			break;
		case ml::DrQualityLevel_Ultra:
			OutPostParams.BloomScaleLevel = 0;
			OutPostParams.bMotionBlurHighQuality = true;
			OutPostParams.bMotionBlurGaussianBlur = true;
			OutPostParams.bTSSAO = true;
			OutPostParams.bTSSAONormalsQuarter = false;
			OutPostParams.bTSSAOSelectiveFiltering = true;
			break;
	}

	switch (InParams.Environment)
	{
		case ml::DrQualityLevel_Low:
			OutPostParams.MpfDistanceScale = 1.0f;
			OutPostParams.bRainHalfRes = true;
			break;
		case ml::DrQualityLevel_Medium:
			OutPostParams.MpfDistanceScale = 1.5f;
			OutPostParams.bRainHalfRes = true;
			break;
		case ml::DrQualityLevel_High:
			OutPostParams.MpfDistanceScale = 2.0f;
			OutPostParams.bRainHalfRes = false;
			break;
		case ml::DrQualityLevel_Ultra:
			OutPostParams.MpfDistanceScale = 3.0f;
			OutPostParams.bRainHalfRes = false;
			break;
	}

	switch (InParams.Cloud)
	{
		case ml::DrQualityLevel_Low:
			CloudParams.Sky.QualityLevel = 1;
			CloudParams.Plane.QualityLevel = 1;
			CloudParams.PlaneSide.QualityLevel = 1;
			CloudParams.ReductionWidthFactor = 0.25f;
			CloudParams.ReductionHeightFactor = 0.5f;
			break;
		case ml::DrQualityLevel_Medium:
			CloudParams.Sky.QualityLevel = 2;
			CloudParams.Plane.QualityLevel = 3;
			CloudParams.PlaneSide.QualityLevel = 3;
			CloudParams.ReductionWidthFactor = 0.25f;
			CloudParams.ReductionHeightFactor = 0.5f;
			break;
		case ml::DrQualityLevel_High:
			CloudParams.Sky.QualityLevel = 3;
			CloudParams.Plane.QualityLevel = 3;
			CloudParams.PlaneSide.QualityLevel = 3;
			CloudParams.ReductionWidthFactor = 0.375f;
			CloudParams.ReductionHeightFactor = 0.75f;
			break;
		case ml::DrQualityLevel_Ultra:
			CloudParams.Sky.QualityLevel = 4;
			CloudParams.Plane.QualityLevel = 3;
			CloudParams.PlaneSide.QualityLevel = 3;
			CloudParams.ReductionWidthFactor = 0.5f;
			CloudParams.ReductionHeightFactor = 1.0f;
			break;
	}

	if (OutPostParams.bIBLShadowHalfRes != bPrevIBLShadowHalfRes
		or OutPostParams.ShadowRaytraceScaleLevel != PrevShadowRaytraceScaleLevel
		or OutPostParams.SSRScaleLevel != PrevSSRScaleLevel
		or OutPostParams.BloomScaleLevel != PrevBloomScaleLevel)
	{
		OutPostParams.bViewReset = true;
	}
}

void ml::DrManager::SetStreamingRead()
{
	bStreamingRead_Dbl[ml::DrDblNow] = true;
}

void ml::DrManager::SetSeamRead()
{
	bSeamRead_Dbl[ml::DrDblNow] = true;
}

void ml::DrManager::SetSeamActive()
{
	bSeamActive_Dbl[ml::DrDblNow] = true;
}

void ml::DrManager::SetShadowCacheRender()
{
	bShadowCacheRender_Dbl[ml::DrDblNow] = true;
}

void ml::DrManager::SetGlobalWind(const mm::Vec3& InPower)
{
	GlobalWind_Dbl[ml::DrDblNext] = InPower;
}

void ml::DrManager::SetDebugPause(bool bInEnable)
{
	bDebugPause = bInEnable;
}

void ml::DrManager::SetDebugRenderMode(ml::DrDebugRenderMode InMode)
{
	DebugRenderMode = InMode;
}

uint8 ml::DrManager::GetActiveViewIndex() const
{
	return ActiveViewIndex;
}

ml::DrDebugRenderMode ml::DrManager::GetDebugRenderMode() const
{
	return IsOutputView(ActiveViewIndex) ? DebugRenderMode : ml::DrDebugRenderMode_None;
}

bool ml::DrManager::IsAutoResetScene() const
{
	return bAutoResetScene;
}

bool ml::DrManager::IsLockViewer() const
{
	return bLockViewer;
}

bool ml::DrManager::IsCameraLight() const
{
	return bCameraLight;
}

uint32 ml::DrManager::GetSeparateDepthPrepassSampleCount(uint8 InViewIndex) const
{
	return (Views[InViewIndex].RenderWidth * Views[InViewIndex].RenderHeight) / mm::Math::Sqr(20);
}

uint32 ml::DrManager::GetAnisotropyMax() const
{
	return 16;
}

float ml::DrManager::GetGamma() const
{
	if (grlib::Display::Get().IsHDREnable())
	{
		return 2.2f;
	}

	return Gamma;
}

ml::DrUpscaleParams ml::DrManager::GetUpscaleParams() const
{
	const ml::DrPostParams& Params = GetPostParams(0);
	ml::DrUpscaleParams UpscaleParams;

	UpscaleParams.Method = Params.bTMAA ? PixelManager->GetPostManager(0).GetSuperResolution().GetValidUpscaleMethod(Params.TMAAUpscaleMethod) : ml::DrUpscaleMethod_Off;
	UpscaleParams.Quality = Params.TMAAUpscaleQuality;

	return UpscaleParams;
}

ml::DrHDRParams ml::DrManager::GetHDRParams() const
{
	const ml::DrPostParams& Params = GetPostParams(0);
	ml::DrHDRParams HDRParams;

	HDRParams.bEnable = Params.bHDR;
	HDRParams.bAuto = Params.bHDRAuto;
	HDRParams.PaperWhite = Params.HDRPaperWhite;
	HDRParams.PeakLuminance = Params.HDRPeakLuminance;
	HDRParams.HighlightScale = Params.HDRHighlightScale;

	return HDRParams;
}

ml::DrMdoSeamReadLevel ml::DrManager::GetSeamReadLevel() const
{
	return SeamReadLevel;
}

float ml::DrManager::GetDayTime() const
{
	return DayTime;
}

float ml::DrManager::GetSpeed() const
{
	return Speed;
}

bool ml::DrManager::IsStreamingRead() const
{
	return bStreamingRead_Dbl[ml::DrDblNext];
}

bool ml::DrManager::IsSeamRead() const
{
	return bSeamRead_Dbl[ml::DrDblNext];
}

bool ml::DrManager::IsSeamActive() const
{
	return bSeamActive_Dbl[ml::DrDblNext];
}

bool ml::DrManager::IsShadowCacheRender() const
{
	return bShadowCacheRender_Dbl[ml::DrDblNext];
}

void ml::DrManager::SetSkipModelHighResTextures(bool bInEnable)
{
	bSkipModelHighResTextures = bInEnable;
}

bool ml::DrManager::IsSkipModelHighResTextures()
{
	return bSkipModelHighResTextures;
}

void ml::DrManager::SetSkipSeamHighResTextures(bool bInEnable)
{
	bSkipSeamHighResTextures = bInEnable;
}

bool ml::DrManager::IsSeamSkipHighResTextures() const
{
	return bSkipSeamHighResTextures;
}

void ml::DrManager::SetSeamPreload(bool bInEnable)
{
	bSeamPreload = bInEnable;
}

void ml::DrManager::SetSeamPreloadPos(const mm::Vec3& InPos)
{
	SeamPreloadPos = InPos;
}

bool ml::DrManager::IsSeamPreload() const
{
	return bSeamPreload;
}

mm::Vec3 ml::DrManager::GetSeamPreloadPos() const
{
	return SeamPreloadPos;
}

float ml::DrManager::GetSeamBaseChunkReadDistance() const
{
	return 2300.0f;
}

float ml::DrManager::GetSeamBaseChunkPartRadius() const
{
	return 1100.0f;
}

float ml::DrManager::GetSeamBaseChunkLodPartRadius() const
{
	return 4000.0f;
}

float ml::DrManager::GetSeamBaseForcedDepthPrepassDistance() const
{
	return 800.0f;
}

float ml::DrManager::GetSeamInstForcedDepthPrepassDistance() const
{
	return 90.0f;
}

float ml::DrManager::GetSeamLowChunkReadDistance() const
{
	return 5000.0f;
}

uint32 ml::DrManager::GetSeamFileReadPriority() const
{
	return ml::FILE_PRIO_DEFAULT + 1;
}

bool ml::DrManager::IsSeparateDepthPrepassEnabled() const
{
	return true;
}

bool ml::DrManager::IsStaticIBL() const
{
	return bStaticIBL;
}

bool ml::DrManager::IsIBLSkip() const
{
	return not GetShaderManager().GetLightManager().GetGlobalIBL().IsRender();
}

bool ml::DrManager::IsPartIdHide(uint16 InId) const
{
	if (not InId)
	{
		return false;
	}

	return PartIdHideBitmap.Test(InId);
}

const ml::DrMovieTextureParams& ml::DrManager::GetMovieTextureParams(uint32 InIndex) const
{
	return MovieTextureParams[InIndex];
}

const mm::Vec3& ml::DrManager::GetGlobalWind() const
{
	return GlobalWind_Dbl[ml::DrDblNow];
}
