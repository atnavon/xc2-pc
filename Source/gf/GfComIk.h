#pragma once

#include "gf.h"

#include "GfComponent.h"

#include "fw/AnimIkResolver.h"
#include "fw/IGroundIkInterface.h"

MM_NAMESPACE(gf)

enum GfIkSolverSlot : uint32
{
	GfIkSolverSlot_Rotate,
	GfIkSolverSlot_Blow,
	GfIkSolverSlot_Feet,
	GfIkSolverSlot_Look,
	GfIkSolverSlot_Spine,
	GfIkSolverSlot_LookAt,
	GfIkSolverSlot_EyeLeft,
	GfIkSolverSlot_EyeRight,
	GfIkSolverSlot_SphericalCoordinates,
	GfIkSolverSlot_COUNT,
};

class GfComIk : public GfComponent, public fw::IGroundIKInterface
{
public:
	MM_RTTI_CHILD(GfComIk, GfComponent);

	GfComIk();
	virtual ~GfComIk() override;
	virtual void ChangeLayer(uint8 InPrevLayerIndex, uint8 InNewLayerIndex) override;
	virtual const mm::Plane* IGroundIKInterface_GetPlane() const override;
	virtual const mm::Plane* IGroundIKInterface_GetPlane(uint32 InGroundIndex) const override;
	virtual const mm::Vec3* IGroundIKInterface_GetPos() const override;
	virtual const mm::Vec3* IGroundIKInterface_GetPos(uint32 InGroundIndex) const override;
	virtual void Cleanup() override;
	void Setup();
	fw::PlacementGroundIkSolver* CreatePlacementGroundSolver(float InHeightLimit);
	fw::SlopeGroundIkSolver* CreateSlopeGroundSolver(float InPitchLimit, float InRollLimit);
	fw::TwoCharaGroundIkSolver* CreateTwoCharaGroundSolver(float InHeightLimit, uint16 InMainBoneIndex, uint16 InSubBoneIndex);
	fw::BlowRotateIkSolver* CreateBlowRotateSolver(uint16 InBoneIndex);
	fw::LookIkSolver* CreateLookSolver(float InSpineFadeInDuration, float InSpineFadeOutDuration);
	fw::SpineRotateIkSolver* CreateSpineRotateSolver(const fw::SpineRotateIkParams* InParams, uint16 InBoneIndex0, uint16 InBoneIndex1);
	fw::RotateIkSolver* CreateBodyRotateSolver(uint16 InBoneIndex);
	fw::RotateLocalIkSolver* CreateEyeRotateSolver(GfIkSolverSlot InSlot, uint16 InBoneIndex);
	fw::TranslateLocalIkSolver* CreateEyeTranslateSolver(GfIkSolverSlot InSlot, uint16 InBoneIndex);
	fw::SphericalCoordinatesIkSolver* CreateSphericalCoordinatesSolver(const fw::SphericalCoordinatesIkParams* InParams, uint16 InBoneIndex);
	fw::IkSolver* GetSolver(GfIkSolverSlot InSlot) const;

	template <typename TType>
	TType* GetSolver(GfIkSolverSlot InSlot)
	{
		return mm::RTTI::Cast<TType>(GetSolver(InSlot));
	}

private:
	fw::AnimIkResolver IkResolver;
	uint32 FootCount = 0;
	GfEnvProperty* EnvProperty = nullptr;
};

MM_NAMESPACE_END()
