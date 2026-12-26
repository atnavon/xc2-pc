#include "ObjPluginDisp.h"

#include "ObjAcc.h"
#include "ObjParamAlpha.h"
#include "Util.h"

ui::ObjPluginDisp* ui::ObjPluginDisp::Create(ui::ObjHandle InObjHandle)
{
	mm::Ref<ui::ObjPluginDisp> Plugin;

	Plugin <<= mm::New<ui::ObjPluginDisp>(MM_TAG_ALLOC(ui::Mem_Proc));

	if (not ui::Util::AttachPlugin(InObjHandle, Plugin))
	{
		return nullptr;
	}

	Plugin->Initialize(InObjHandle);

	return Plugin;
}

ui::ObjPluginDisp::ObjPluginDisp()
{
}

ui::ObjPluginDisp::~ObjPluginDisp()
{
	mm::Delete(ui::Mem_Proc, AlphaParam);
}

void ui::ObjPluginDisp::Update(ui::ObjAcc InObjAcc)
{
	if (bEnable)
	{
		bool bObjDisp = bDisp;

		if (FollowObjHandle)
		{
			ui::ObjAcc FollowObjAcc(FollowObjHandle);

			bObjDisp = FollowObjAcc.IsDisp();
		}

		if (DispFlags.Test(ui::ObjDispFlag_Reverse))
		{
			bObjDisp = not bObjDisp;
		}

		if (DispFlags.Test(ui::ObjDispFlag_Alpha))
		{
			InObjAcc.SetDisp(true);

			if (DispFlags.Test(ui::ObjDispFlag_Fade))
			{
				if (AlphaParam)
				{
					if (AlphaControlUpdater.IsActive())
					{
						AlphaParam->SetAlpha(AlphaControl.GetValue(0));

						if (not AlphaControl.IsBusy())
						{
							AlphaControlUpdater.Stop();
						}
					}

					if (DispFlags.Test(ui::ObjDispFlag_Suspend))
					{
						InObjAcc.SetSuspend(AlphaParam->GetAlpha() == 0.0f);
					}
				}
				else
				{
					AlphaParam = mm::New<ui::ObjParamAlpha>(MM_TAG_ALLOC(ui::Mem_Proc), InObjAcc);
					AlphaParam->SetAlpha(bObjDisp ? 1.0f : 0.0f);
				}
			}
			else
			{
				InObjAcc.SetAlpha(bObjDisp ? 1.0f : 0.0f);

				if (DispFlags.Test(ui::ObjDispFlag_Suspend))
				{
					InObjAcc.SetSuspend(not bObjDisp);
				}
			}
		}
		else
		{
			if (DispFlags.Test(ui::ObjDispFlag_Suspend))
			{
				InObjAcc.SetSuspend(not bObjDisp);
			}

			InObjAcc.SetDisp(bObjDisp);
		}
	}

	ui::ObjPlugin::Update(InObjAcc);
}

bool ui::ObjPluginDisp::IsUpdate(ui::ObjAcc InObjAcc) const
{
	if (Flags.Test(ui::ObjPluginFlag_Update))
	{
		return true;
	}

	if (InObjAcc.IsDisp() != bDisp)
	{
		return true;
	}

	if (AlphaControlUpdater.IsActive())
	{
		return true;
	}

	if (FollowObjHandle)
	{
		return true;
	}

	return false;
}

void ui::ObjPluginDisp::Initialize(ui::ObjHandle InObjHandle)
{
	ui::ObjAcc ObjAcc(InObjHandle);

	bDisp = ObjAcc.IsDisp();
}

void ui::ObjPluginDisp::SetFollowObjHandle(ui::ObjHandle InObjHandle)
{
	FollowObjHandle = InObjHandle;
}

void ui::ObjPluginDisp::SetFadeMode(float InDuration)
{
	FadeDuration = InDuration;
	DispFlags.Set(ui::ObjDispFlag_Alpha);
	DispFlags.Set(ui::ObjDispFlag_Fade);
}

void ui::ObjPluginDisp::SetSuspendMode(bool bInEnable)
{
	if (DispFlags.Set(ui::ObjDispFlag_Suspend, bInEnable))
	{
		SetUpdate();
	}
}

void ui::ObjPluginDisp::SetReverseMode(bool bInEnable)
{
	if (DispFlags.Set(ui::ObjDispFlag_Reverse, bInEnable))
	{
		SetUpdate();
	}
}

void ui::ObjPluginDisp::SetAlphaMode(bool bInEnable)
{
	if (DispFlags.Set(ui::ObjDispFlag_Alpha, bInEnable))
	{
		SetUpdate();
	}
}

void ui::ObjPluginDisp::SetDisp(bool bInEnable)
{
	if (not bEnable)
	{
		return;
	}

	if (FollowObjHandle)
	{
		return;
	}

	if (bDisp == bInEnable)
	{
		return;
	}

	bDisp = bInEnable;

	SetUpdate();

	if (DispFlags.Test(ui::ObjDispFlag_Fade))
	{
		if (AlphaParam)
		{
			float StartValue;
			float EndValue;

			if (AlphaControl.IsBusy())
			{
				StartValue = AlphaControl.GetValue(0);
			}
			else
			{
				StartValue = AlphaParam->GetAlpha();
			}

			bool bReverse = DispFlags.Test(ui::ObjDispFlag_Reverse);

			if (bInEnable)
			{
				EndValue = bReverse ? 0.0f : 1.0f;
			}
			else
			{
				EndValue = bReverse ? 1.0f : 0.0f;
			}

			AlphaControl.SetRange(0, StartValue, EndValue);
			AlphaControl.Start(FadeDuration);
			AlphaControlUpdater.Start(&AlphaControl);
		}
	}
}

void ui::ObjPluginDisp::SetEnabled(bool bInEnable)
{
	bEnable = bInEnable;
}

bool ui::ObjPluginDisp::IsDisp() const
{
	return bDisp;
}
