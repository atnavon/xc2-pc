#pragma once

#include "ml.h"

MM_NAMESPACE(ml)

enum DrShdDataMpfType : uint32
{
	DrShdDataMpfType_MpfStmBill,
	DrShdDataMpfType_MpfStmBillWind,
	DrShdDataMpfType_MpfStmWind,
	DrShdDataMpfType_MpfPreBill,
	DrShdDataMpfType_MpfPreBillNuki,
	DrShdDataMpfType_MpfPreMdl,
	DrShdDataMpfType_MpfPreMdlNuki,
	DrShdDataMpfType_MpfPreMdlDef,
	DrShdDataMpfType_MpfPreMdlDefNuki,
	DrShdDataMpfType_MpfDrwBill,
	DrShdDataMpfType_MpfDrwMdl,
	DrShdDataMpfType_MpfDrwMdlNoNom,
	DrShdDataMpfType_MpfDrwMdlDef,
	DrShdDataMpfType_MpfDrwMdlDefNoNom,
	DrShdDataMpfType_MpfDrwMdlNomMap,
	DrShdDataMpfType_MpfPreDithBill,
	DrShdDataMpfType_MpfPreDithBillNuki,
	DrShdDataMpfType_MpfPreDithMdl,
	DrShdDataMpfType_MpfPreDithMdlNuki,
	DrShdDataMpfType_MpfPreDithMdlDef,
	DrShdDataMpfType_MpfPreDithMdlDefNuki,
	DrShdDataMpfType_MpfDrwMdlNomMapWind,
	DrShdDataMpfType_MpfStmNomMapWind,
	DrShdDataMpfType_MpfStmNomMapWindVNom,
	DrShdDataMpfType_MpfDrwMdlNomMapWindVNom,
	DrShdDataMpfType_MpfPreMdlNukiLayer,
	DrShdDataMpfType_MpfDrwMdlNomMapWindLayer,
	DrShdDataMpfType_MpfPreMdlNukiLayer2,
	DrShdDataMpfType_MpfDrwMdlNomMapLayer,
	DrShdDataMpfType_MpfDrwMdlLayer,
	DrShdDataMpfType_MpfDrwMdlDefLayer,
	DrShdDataMpfType_MpfPreBillNukiLayer,
	DrShdDataMpfType_MpfDrwBillLayer,
	DrShdDataMpfType_MpfDrwMdlDefNoNomLayer,
	DrShdDataMpfType_MpfDrwMdlNoNomLayer,
	DrShdDataMpfType_MpfStmWind2,
	DrShdDataMpfType_MpfCullFadeMdl,
	DrShdDataMpfType_MpfPreMdlLayer,
	DrShdDataMpfType_COUNT,
};

class DrShdDataMpfShader : public mm::NoCopy
{
public:
	explicit DrShdDataMpfShader(ml::DrShdDataShader* InShader, ml::DrShdDataMpfType InType);
	void BindShader(uint32 InFetchIndex);
	void SetUniformBlockMode(uint32 InMode);
	void SetDitherMode(uint32 InMode);
	grlib::ShaderProgram* GetActiveProgram();
	uint32 GetMpfUniformBlockLocation();
	uint32 GetMaterialUniformBlockLocation();
	uint32 GetAlphaTestUniformBlockLocation();
	uint32 GetWindUniformBlockLocation();
	uint32 GetOldWindUniformBlockLocation();
	uint32 GetColorTextureLocation();
	uint32 GetMaskTextureLocation();
	uint32 GetNormalTextureLocation();
	uint32 GetDitherTextureLocation();
	bool IsForceDither();

private:
	ml::DrShdDataShader* Shader = nullptr;
	ml::DrShdDataMpfType Type;
	uint32 UniformBlockDeclarationIndex = NO_INDEX;
	uint32 DitherDeclarationIndex = NO_INDEX;
	uint32 MpfUniformBlockLocation = NO_INDEX;
	uint32 MaterialUniformBlockLocation = NO_INDEX;
	uint32 AlphaTestUniformBlockLocation = NO_INDEX;
	uint32 WindUniformBlockLocation = NO_INDEX;
	uint32 OldWindUniformBlockLocation = NO_INDEX;
	uint32 ColorTextureLocation = NO_INDEX;
	uint32 MaskTextureLocation = NO_INDEX;
	uint32 NormalTextureLocation = NO_INDEX;
	uint32 DitherTextureLocation = NO_INDEX;
	bool bForceDither = false;
};

MM_NAMESPACE_END()
