#include "CharaCmdMount.h"

#include "CharaDynamicsUpdater.h"

#include "gf/GfComTransform.h"
#include "gf/GfEventModel.h"
#include "gf/GfObj.h"
#include "gf/GfObjUtil.h"

void event::CharaCmdMount::ICmd_Finalize()
{
	if (GameModel and MountedToGameModel)
	{
		GfComTransform* TransformComponent = GfObjUtil::GetObj(GameModel->GetObjHandle())->GetTransformComponent();

		GameModel->ResetMount();

		TransformComponent->SetPosition(UnmountPosition);
		TransformComponent->SetRotation(UnmountRotation);

		MountedToGameModel = nullptr;
	}
}

event::CmdResult event::CharaCmdMount::ICmd_Update(const event::CmdUpdateParams& InUpdateParams)
{
	if (InUpdateParams.IterIndex == 0)
	{
		if (GameModel)
		{
			GfEventModel* MountToGameModel = InUpdateParams.Params.Args[0].GetPtr<GfEventModel>();
			const char* MountToBoneName = InUpdateParams.Params.Args[1].GetString();
			GfComTransform* TransformComponent = GfObjUtil::GetObj(GameModel->GetObjHandle())->GetTransformComponent();

			if (MountedToGameModel)
			{
				GameModel->ResetMount();

				TransformComponent->SetPosition(UnmountPosition);
				TransformComponent->SetRotation(UnmountRotation);

				MountedToGameModel = nullptr;
			}

			if (MountToGameModel)
			{
				UnmountPosition = TransformComponent->GetPosition();
				UnmountRotation = TransformComponent->GetRotation();

				mm::Vec3 Position = mm::Vec3(InUpdateParams.Params.Args[2].GetFloat(), InUpdateParams.Params.Args[3].GetFloat(), InUpdateParams.Params.Args[4].GetFloat());
				mm::Vec3 Rotation = mm::Vec3(InUpdateParams.Params.Args[5].GetFloat(), InUpdateParams.Params.Args[6].GetFloat(), InUpdateParams.Params.Args[7].GetFloat());

				GameModel->SetMount(MountToGameModel, MountToBoneName, Position, Rotation);

				DynamicsUpdater->ResetDynamics(0);

				MountedToGameModel = MountToGameModel;
			}
		}
	}

	return event::CmdResult_Continue;
}

void event::CharaCmdMount::Setup(GfEventModel* InGameModel, event::CharaDynamicsUpdater* InDynamicsUpdater)
{
	GameModel = InGameModel;
	DynamicsUpdater = InDynamicsUpdater;
}

void event::CharaCmdMount::Cleanup()
{
	GameModel = nullptr;
	DynamicsUpdater = nullptr;
}
