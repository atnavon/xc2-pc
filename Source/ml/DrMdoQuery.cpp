#include "DrMdoQuery.h"

#include "DrCalcManager.h"
#include "DrCalcViewManager.h"
#include "DrManager.h"
#include "DrMdoManager.h"
#include "DrMdoQueryRenderer.h"
#include "WorkCpu.h"

ml::DrMdoQuery::DrMdoQuery(uint8 InViewIndex, bool bInEffect)
{
	OcclusionQuery.Initialize(grlib::OcclusionQueryFlag_CpuRead);

	ViewIndex = InViewIndex;

	if (bInEffect)
	{
		Flags.Set(ml::DrMdoQueryFlag_Effect);
	}
}

ml::DrMdoQuery::~DrMdoQuery()
{
}

void ml::DrMdoQuery::Release()
{
	Flags.Set(ml::DrMdoQueryFlag_PendingReleaseEven + ml::DrDblNext);
}

void ml::DrMdoQuery::Render()
{
	if (not Flags.Test(ml::DrMdoQueryFlag_Render))
	{
		return;
	}

	GRL_DRAW_SCOPE(Name);

	OcclusionQuery.Begin();

	ml::DrManager::Get().GetModelManager().GetQueryRenderer().Render(InstanceBufferOffset, Flags.Test(ml::DrMdoQueryFlag_Effect));

	OcclusionQuery.End();

	Flags.Set(ml::DrMdoQueryFlag_RenderedEven + ml::DrDblNow);
}

bool ml::DrMdoQuery::Update()
{
	if (Flags.Test(ml::DrMdoQueryFlag_PendingParamsEven + ml::DrDblNow))
	{
		Params = PendingParams_Dbl[ml::DrDblNow];
		Flags.Clear(ml::DrMdoQueryFlag_PendingParamsEven + ml::DrDblNow);
	}

	if (not Flags.Test(ml::DrMdoQueryFlag_Pause))
	{
		ml::DrMdoQueryRenderer& QueryRenderer = ml::DrManager::Get().GetModelManager().GetQueryRenderer();
		float DeltaFrame = mm::Math::Min(ml::TimeToFrame(ml::WorkCpu::GetFrameElapsedTime()), 1.0f);

		if (Flags.Test(ml::DrMdoQueryFlag_Effect))
		{
			const ml::DrCalcViewManager& ViewManager = ml::DrManager::Get().GetCalcManager().GetViewManager();
			mm::Vec3 Position = mm::Vec3(Params.X, Params.Y, Params.Z);

			if (ViewManager.IsCloudPlane() and not ViewManager.IsCloudHole() and (Position.Y < ViewManager.GetCloudPlaneHeight() - 4.0f))
			{
				VisibleRemaining = 0.0f;
				Flags.Clear(ml::DrMdoQueryFlag_Pass);

				return false;
			}

			float NearPassRadius = Params.W + ViewManager.GetNear() + 0.1f;
			mm::Vec3 CameraVector = ViewManager.GetCameraPos() - Position;

			if (mm::Math::Abs(CameraVector.X) <= NearPassRadius
				and mm::Math::Abs(CameraVector.Y) <= NearPassRadius
				and mm::Math::Abs(CameraVector.Z) <= NearPassRadius)
			{
				VisibleRemaining = 3.0f;
				Flags.Set(ml::DrMdoQueryFlag_Pass);

				return false;
			}

			VisibleRemaining = mm::Math::Max(VisibleRemaining - DeltaFrame, 0.0f);

			if (QueryRenderer.AddQueryData(InstanceBufferOffset, Position, Params.W))
			{
				Flags.Set(ml::DrMdoQueryFlag_Render);

				if (not Flags.Test(ml::DrMdoQueryFlag_RenderedEven + ml::DrDblNow))
				{
					if (VisibleRemaining == 0.0f)
					{
						Flags.Clear(ml::DrMdoQueryFlag_Pass);
					}
				}
				else if (OcclusionQuery.GetSamplesPassed() or VisibleRemaining > 0.0f)
				{
					Flags.Set(ml::DrMdoQueryFlag_Pass);
				}
				else
				{
					Flags.Clear(ml::DrMdoQueryFlag_Pass);
				}

				if (VisibleRemaining > 0.0f)
				{
					if (ViewManager.IsSceneReset())
					{
						VisibleRemaining = 3.0f;
						Flags.Set(ml::DrMdoQueryFlag_Pass);
					}
				}

				return true;
			}
		}
		else
		{
			if (QueryRenderer.AddQueryData(InstanceBufferOffset, mm::Vec3(Params.X, Params.Y, Params.Z), 1.0f))
			{
				Flags.Set(ml::DrMdoQueryFlag_Render);

				if (not Flags.Test(ml::DrMdoQueryFlag_RenderedEven + ml::DrDblNow))
				{
					VisibleRemaining = 0.0f;
					Flags.Clear(ml::DrMdoQueryFlag_Pass);
				}
				else if (OcclusionQuery.GetSamplesPassed())
				{
					VisibleRemaining = 10.0f;
					Flags.Set(ml::DrMdoQueryFlag_Pass);
				}
				else
				{
					VisibleRemaining -= DeltaFrame;

					if (VisibleRemaining < 0.0f)
					{
						VisibleRemaining = 0.0f;
						Flags.Clear(ml::DrMdoQueryFlag_Pass);
					}
				}

				return true;
			}
		}
	}

	VisibleRemaining = 0.0f;
	Flags.Clear(ml::DrMdoQueryFlag_RenderedEven + ml::DrDblNow);
	Flags.Clear(ml::DrMdoQueryFlag_Render);
	Flags.Clear(ml::DrMdoQueryFlag_Pass);

	return false;
}

void ml::DrMdoQuery::SetParams(const mm::Vec3& InPosition, float InRadius)
{
	if (Flags.Test(ml::DrMdoQueryFlag_Effect))
	{
		Params = mm::Vec4(InPosition, InRadius);

		if (ml::DrManager::Get().GetCalcManager().GetViewManager().IsSceneReset())
		{
			VisibleRemaining = 3.0f;
			Flags.Set(ml::DrMdoQueryFlag_Pass);
		}
	}
	else
	{
		Flags.Set(ml::DrMdoQueryFlag_PendingParamsEven + ml::DrDblNext);
		PendingParams_Dbl[ml::DrDblNext] = mm::Vec4(InPosition, InRadius);
	}
}

void ml::DrMdoQuery::SetName(const char* InName)
{
	Name = InName;
}

uint8 ml::DrMdoQuery::GetViewIndex() const
{
	return ViewIndex;
}

bool ml::DrMdoQuery::IsPendingRelease() const
{
	return Flags.Test(ml::DrMdoQueryFlag_PendingReleaseEven + ml::DrDblNow);
}

bool ml::DrMdoQuery::IsRender() const
{
	return Flags.Test(ml::DrMdoQueryFlag_Pass);
}
