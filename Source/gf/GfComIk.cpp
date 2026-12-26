#include "GfComIk.h"

#include "GfComModel.h"
#include "GfComProperty.h"
#include "GfComTransform.h"
#include "GfObj.h"

#include "anm/Pose.h"
#include "anm/Skeleton.h"

#include "fw/AnimationManager.h"
#include "fw/BlowRotateIkSolver.h"
#include "fw/LookIkSolver.h"
#include "fw/PlacementGroundIkSolver.h"
#include "fw/RotateLocalIkSolver.h"
#include "fw/SlopeGroundIkSolver.h"
#include "fw/SphericalCoordinatesIkSolver.h"
#include "fw/SpineRotateIkSolver.h"
#include "fw/TranslateLocalIkSolver.h"
#include "fw/TwoCharaGroundIkSolver.h"

GfComIk::GfComIk()
{
}

GfComIk::~GfComIk()
{
}

void GfComIk::ChangeLayer(uint8 InPrevLayerIndex, uint8 InNewLayerIndex)
{
	if (fw::AnimationManager* AnimationManager = fw::AnimationManager::GetPtr())
	{
		AnimationManager->RemoveIkResolver(GetLayerIndex(), &IkResolver);
		AnimationManager->AddIkResolver(InNewLayerIndex, &IkResolver);
	}
}

const mm::Plane* GfComIk::IGroundIKInterface_GetPlane() const
{
	if (EnvProperty and EnvProperty->bLanding and EnvProperty->Flags.Test(GfEnvPropertyFlag_Ground))
	{
		return &EnvProperty->Ground[0].Plane;
	}

	return nullptr;
}

const mm::Plane* GfComIk::IGroundIKInterface_GetPlane(uint32 InGroundIndex) const
{
	if (EnvProperty and EnvProperty->bLanding and EnvProperty->Flags.Test(GfEnvPropertyFlag_Ground + InGroundIndex))
	{
		return &EnvProperty->Ground[InGroundIndex].Plane;
	}

	return nullptr;
}

const mm::Vec3* GfComIk::IGroundIKInterface_GetPos() const
{
	if (EnvProperty and EnvProperty->bLanding and EnvProperty->Flags.Test(GfEnvPropertyFlag_Ground))
	{
		return &EnvProperty->Ground[0].Position;
	}

	return nullptr;
}

const mm::Vec3* GfComIk::IGroundIKInterface_GetPos(uint32 InGroundIndex) const
{
	if (EnvProperty and EnvProperty->bLanding and EnvProperty->Flags.Test(GfEnvPropertyFlag_Ground + InGroundIndex))
	{
		return &EnvProperty->Ground[InGroundIndex].Position;
	}

	return nullptr;
}

void GfComIk::Cleanup()
{
	if (fw::AnimationManager* AnimationManager = fw::AnimationManager::GetPtr())
	{
		AnimationManager->RemoveIkResolver(GetLayerIndex(), &IkResolver);
	}

	for (uint32 i = 0; i < GfIkSolverSlot_COUNT; ++i)
	{
		mm::Release(IkResolver.GetSolver(i));
	}

	IkResolver.Finalize();
}

void GfComIk::Setup()
{
	IkResolver.Initialize(GfMem_Program, GfIkSolverSlot_COUNT);

	FootCount = 0;

	if (GfComModel* ModelComponent = GetObj()->GetModelComponent())
	{
		if (const anm::Pose* Pose = ModelComponent->GetPose())
		{
			if (const anm::Skeleton* Skeleton = Pose->GetSkeleton())
			{
				for (uint32 i = GF_ENV_FOOT_SIDE_MAX; i > 0; --i)
				{
					if (Skeleton->GetBoneIndexFromLabel(GfSkelLabel_FootL, i - 1) != NO_INDEX)
					{
						FootCount = i * 2;

						break;
					}
				}
			}
		}
	}

	if (GfComProperty* PropertyComponent = GetObj()->GetPropertyComponent())
	{
		EnvProperty = PropertyComponent->GetEnvProperty();
	}

	if (fw::AnimationManager* AnimationManager = fw::AnimationManager::GetPtr())
	{
		AnimationManager->AddIkResolver(GetLayerIndex(), &IkResolver);
	}
}

fw::PlacementGroundIkSolver* GfComIk::CreatePlacementGroundSolver(float InHeightLimit)
{
	GfComTransform* TransformComponent = GetObj()->GetTransformComponent();
	anm::Pose* Pose = GetObj()->GetModelComponent()->GetPose();

	if (not Pose)
	{
		return nullptr;
	}

	fw::PlacementGroundIkSolverDesc SolverDesc;

	SolverDesc.OffsetLimit = InHeightLimit;
	SolverDesc.FootCount = FootCount;

	fw::PlacementGroundIkSolver* Solver = fw::PlacementGroundIkSolver::Create(SolverDesc, TransformComponent->GetFrame(), Pose, this);

	IkResolver.SetSolver(GfIkSolverSlot_Feet, Solver);

	return Solver;
}

fw::SlopeGroundIkSolver* GfComIk::CreateSlopeGroundSolver(float InPitchLimit, float InRollLimit)
{
	GfComTransform* TransformComponent = GetObj()->GetTransformComponent();
	anm::Pose* Pose = GetObj()->GetModelComponent()->GetPose();

	if (not Pose)
	{
		return nullptr;
	}

	fw::SlopeGroundIkSolverDesc SolverDesc;

	SolverDesc.PitchLimit = InPitchLimit;
	SolverDesc.RollLimit = InRollLimit;
	SolverDesc.FootCount = FootCount;

	fw::SlopeGroundIkSolver* Solver = fw::SlopeGroundIkSolver::Create(SolverDesc, TransformComponent->GetFrame(), Pose, this);

	IkResolver.SetSolver(GfIkSolverSlot_Rotate, Solver);

	return Solver;
}

fw::TwoCharaGroundIkSolver* GfComIk::CreateTwoCharaGroundSolver(float InHeightLimit, uint16 InMainBoneIndex, uint16 InSubBoneIndex)
{
	GfComTransform* TransformComponent = GetObj()->GetTransformComponent();
	anm::Pose* Pose = GetObj()->GetModelComponent()->GetPose();

	if (not Pose)
	{
		return nullptr;
	}

	fw::TwoCharaGroundIkSolverDesc SolverDesc;

	SolverDesc.OffsetLimit = InHeightLimit;
	SolverDesc.FootCount = FootCount;
	SolverDesc.MainBoneIndex = InMainBoneIndex;
	SolverDesc.SubBoneIndex = InSubBoneIndex;
	SolverDesc.SubGroundIndex = GfEnvGroundType_RootAfterMovement;

	fw::TwoCharaGroundIkSolver* Solver = fw::TwoCharaGroundIkSolver::Create(SolverDesc, TransformComponent->GetFrame(), Pose, this);

	IkResolver.SetSolver(GfIkSolverSlot_Feet, Solver);

	return Solver;
}

fw::BlowRotateIkSolver* GfComIk::CreateBlowRotateSolver(uint16 InBoneIndex)
{
	GfComTransform* TransformComponent = GetObj()->GetTransformComponent();
	anm::Pose* Pose = GetObj()->GetModelComponent()->GetPose();

	if (not Pose)
	{
		return nullptr;
	}

	fw::BlowRotateIkSolver* Solver = fw::BlowRotateIkSolver::Create(InBoneIndex, TransformComponent->GetFrame(), Pose);

	IkResolver.SetSolver(GfIkSolverSlot_Blow, Solver);

	return Solver;
}

fw::LookIkSolver* GfComIk::CreateLookSolver(float InSpineFadeInDuration, float InSpineFadeOutDuration)
{
	GfComTransform* TransformComponent = GetObj()->GetTransformComponent();
	anm::Pose* Pose = GetObj()->GetModelComponent()->GetPose();

	if (not Pose)
	{
		return nullptr;
	}

	fw::LookIkSolverDesc SolverDesc;

	SolverDesc.SpineFadeInDuration = InSpineFadeInDuration;
	SolverDesc.SpineFadeOutDuration = InSpineFadeOutDuration;

	fw::LookIkSolver* Solver = fw::LookIkSolver::Create(SolverDesc, TransformComponent->GetFrame(), Pose);

	IkResolver.SetSolver(GfIkSolverSlot_Look, Solver);

	return Solver;
}

fw::SpineRotateIkSolver* GfComIk::CreateSpineRotateSolver(const fw::SpineRotateIkParams* InParams, uint16 InBoneIndex0, uint16 InBoneIndex1)
{
	GfComTransform* TransformComponent = GetObj()->GetTransformComponent();
	anm::Pose* Pose = GetObj()->GetModelComponent()->GetPose();

	if (not Pose)
	{
		return nullptr;
	}

	fw::SpineRotateIkSolver* Solver = fw::SpineRotateIkSolver::Create(InParams, InBoneIndex0, InBoneIndex1, TransformComponent->GetFrame(), Pose);

	IkResolver.SetSolver(GfIkSolverSlot_Spine, Solver);

	return Solver;
}

fw::RotateIkSolver* GfComIk::CreateBodyRotateSolver(uint16 InBoneIndex)
{
	GfComTransform* TransformComponent = GetObj()->GetTransformComponent();
	anm::Pose* Pose = GetObj()->GetModelComponent()->GetPose();

	if (not Pose)
	{
		return nullptr;
	}

	fw::RotateIkSolver* Solver = fw::RotateIkSolver::Create(InBoneIndex, TransformComponent->GetFrame(), Pose);

	IkResolver.SetSolver(GfIkSolverSlot_Rotate, Solver);

	return Solver;
}

fw::RotateLocalIkSolver* GfComIk::CreateEyeRotateSolver(GfIkSolverSlot InSlot, uint16 InBoneIndex)
{
	GfComTransform* TransformComponent = GetObj()->GetTransformComponent();
	anm::Pose* Pose = GetObj()->GetModelComponent()->GetPose();

	if (not Pose)
	{
		return nullptr;
	}

	fw::RotateLocalIkSolver* Solver = fw::RotateLocalIkSolver::Create(InBoneIndex, TransformComponent->GetFrame(), Pose);

	IkResolver.SetSolver(InSlot, Solver);

	return Solver;
}

fw::TranslateLocalIkSolver* GfComIk::CreateEyeTranslateSolver(GfIkSolverSlot InSlot, uint16 InBoneIndex)
{
	GfComTransform* TransformComponent = GetObj()->GetTransformComponent();
	anm::Pose* Pose = GetObj()->GetModelComponent()->GetPose();

	if (not Pose)
	{
		return nullptr;
	}

	fw::TranslateLocalIkSolver* Solver = fw::TranslateLocalIkSolver::Create(InBoneIndex, TransformComponent->GetFrame(), Pose);

	IkResolver.SetSolver(InSlot, Solver);

	return Solver;
}

fw::SphericalCoordinatesIkSolver* GfComIk::CreateSphericalCoordinatesSolver(const fw::SphericalCoordinatesIkParams* InParams, uint16 InBoneIndex)
{
	GfComTransform* TransformComponent = GetObj()->GetTransformComponent();
	anm::Pose* Pose = GetObj()->GetModelComponent()->GetPose();

	if (not Pose)
	{
		return nullptr;
	}

	fw::SphericalCoordinatesIkSolver* Solver = fw::SphericalCoordinatesIkSolver::Create(InParams, InBoneIndex, TransformComponent->GetFrame(), Pose);

	IkResolver.SetSolver(GfIkSolverSlot_SphericalCoordinates, Solver);

	return Solver;
}

fw::IkSolver* GfComIk::GetSolver(GfIkSolverSlot InSlot) const
{
	return IkResolver.GetSolver(InSlot);
}
