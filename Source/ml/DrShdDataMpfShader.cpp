#include "DrShdDataMpfShader.h"

#include "DrShdDataShader.h"

#include "grlib/ShaderProgram.h"

ml::DrShdDataMpfShader::DrShdDataMpfShader(ml::DrShdDataShader* InShader, ml::DrShdDataMpfType InType)
{
	Shader = InShader;
	Type = InType;
	UniformBlockDeclarationIndex = InShader->GetDeclarationIndex("MODE_UMATE_ON");
	DitherDeclarationIndex = InShader->GetDeclarationIndex("DECL_DITHER");

	switch (InType)
	{
		case ml::DrShdDataMpfType_MpfStmBill:
			MpfUniformBlockLocation = 0;
			break;
		case ml::DrShdDataMpfType_MpfStmBillWind:
			MpfUniformBlockLocation = 0;
			WindUniformBlockLocation = 1;
			OldWindUniformBlockLocation = 2;
			break;
		case ml::DrShdDataMpfType_MpfStmWind:
			WindUniformBlockLocation = 1;
			OldWindUniformBlockLocation = 2;
			break;
		case ml::DrShdDataMpfType_MpfPreBill:
			MpfUniformBlockLocation = 0;
			AlphaTestUniformBlockLocation = 2;
			DitherTextureLocation = 1;
			break;
		case ml::DrShdDataMpfType_MpfPreBillNuki:
			MpfUniformBlockLocation = 0;
			AlphaTestUniformBlockLocation = 2;
			MaskTextureLocation = 0;
			DitherTextureLocation = 1;
			break;
		case ml::DrShdDataMpfType_MpfPreMdl:
			MpfUniformBlockLocation = 0;
			AlphaTestUniformBlockLocation = 2;
			DitherTextureLocation = 1;
			break;
		case ml::DrShdDataMpfType_MpfPreMdlNuki:
			MpfUniformBlockLocation = 0;
			AlphaTestUniformBlockLocation = 2;
			MaskTextureLocation = 0;
			DitherTextureLocation = 1;
			break;
		case ml::DrShdDataMpfType_MpfPreMdlDef:
			MpfUniformBlockLocation = 0;
			AlphaTestUniformBlockLocation = 2;
			DitherTextureLocation = 1;
			break;
		case ml::DrShdDataMpfType_MpfPreMdlDefNuki:
			MpfUniformBlockLocation = 0;
			AlphaTestUniformBlockLocation = 2;
			MaskTextureLocation = 0;
			DitherTextureLocation = 1;
			break;
		case ml::DrShdDataMpfType_MpfDrwBill:
			MpfUniformBlockLocation = 0;
			MaterialUniformBlockLocation = 1;
			ColorTextureLocation = 0;
			break;
		case ml::DrShdDataMpfType_MpfDrwMdl:
			MpfUniformBlockLocation = 0;
			MaterialUniformBlockLocation = 1;
			ColorTextureLocation = 0;
			break;
		case ml::DrShdDataMpfType_MpfDrwMdlNoNom:
			MpfUniformBlockLocation = 0;
			ColorTextureLocation = 0;
			break;
		case ml::DrShdDataMpfType_MpfDrwMdlDef:
			MpfUniformBlockLocation = 0;
			MaterialUniformBlockLocation = 1;
			ColorTextureLocation = 0;
			break;
		case ml::DrShdDataMpfType_MpfDrwMdlDefNoNom:
			MpfUniformBlockLocation = 0;
			ColorTextureLocation = 0;
			break;
		case ml::DrShdDataMpfType_MpfDrwMdlNomMap:
			MpfUniformBlockLocation = 0;
			MaterialUniformBlockLocation = 1;
			ColorTextureLocation = 0;
			NormalTextureLocation = 1;
			break;
		case ml::DrShdDataMpfType_MpfPreDithBill:
			MpfUniformBlockLocation = 0;
			AlphaTestUniformBlockLocation = 2;
			MaskTextureLocation = 0;
			DitherTextureLocation = 1;
			bForceDither = true;
			break;
		case ml::DrShdDataMpfType_MpfPreDithBillNuki:
			MpfUniformBlockLocation = 0;
			AlphaTestUniformBlockLocation = 2;
			MaskTextureLocation = 0;
			DitherTextureLocation = 1;
			bForceDither = true;
			break;
		case ml::DrShdDataMpfType_MpfPreDithMdl:
			MpfUniformBlockLocation = 0;
			AlphaTestUniformBlockLocation = 2;
			DitherTextureLocation = 1;
			bForceDither = true;
			break;
		case ml::DrShdDataMpfType_MpfPreDithMdlNuki:
			MpfUniformBlockLocation = 0;
			AlphaTestUniformBlockLocation = 2;
			MaskTextureLocation = 0;
			DitherTextureLocation = 1;
			bForceDither = true;
			break;
		case ml::DrShdDataMpfType_MpfPreDithMdlDef:
			MpfUniformBlockLocation = 0;
			AlphaTestUniformBlockLocation = 2;
			DitherTextureLocation = 1;
			bForceDither = true;
			break;
		case ml::DrShdDataMpfType_MpfPreDithMdlDefNuki:
			MpfUniformBlockLocation = 0;
			AlphaTestUniformBlockLocation = 2;
			MaskTextureLocation = 0;
			DitherTextureLocation = 1;
			bForceDither = true;
			break;
		case ml::DrShdDataMpfType_MpfDrwMdlNomMapWind:
			MpfUniformBlockLocation = 0;
			MaterialUniformBlockLocation = 1;
			ColorTextureLocation = 0;
			NormalTextureLocation = 1;
			break;
		case ml::DrShdDataMpfType_MpfStmNomMapWind:
			WindUniformBlockLocation = 1;
			OldWindUniformBlockLocation = 2;
			break;
		case ml::DrShdDataMpfType_MpfStmNomMapWindVNom:
			WindUniformBlockLocation = 1;
			OldWindUniformBlockLocation = 2;
			break;
		case ml::DrShdDataMpfType_MpfDrwMdlNomMapWindVNom:
			MpfUniformBlockLocation = 0;
			ColorTextureLocation = 0;
			NormalTextureLocation = 1;
			break;
		case ml::DrShdDataMpfType_MpfPreMdlNukiLayer:
			MpfUniformBlockLocation = 0;
			AlphaTestUniformBlockLocation = 2;
			MaskTextureLocation = 0;
			DitherTextureLocation = 1;
			break;
		case ml::DrShdDataMpfType_MpfDrwMdlNomMapWindLayer:
			MpfUniformBlockLocation = 0;
			MaterialUniformBlockLocation = 1;
			ColorTextureLocation = 0;
			NormalTextureLocation = 1;
			break;
		case ml::DrShdDataMpfType_MpfPreMdlNukiLayer2:
			MpfUniformBlockLocation = 0;
			AlphaTestUniformBlockLocation = 2;
			MaskTextureLocation = 0;
			DitherTextureLocation = 1;
			break;
		case ml::DrShdDataMpfType_MpfDrwMdlNomMapLayer:
			MpfUniformBlockLocation = 0;
			MaterialUniformBlockLocation = 1;
			ColorTextureLocation = 0;
			NormalTextureLocation = 1;
			break;
		case ml::DrShdDataMpfType_MpfDrwMdlLayer:
			MpfUniformBlockLocation = 0;
			MaterialUniformBlockLocation = 1;
			ColorTextureLocation = 0;
			break;
		case ml::DrShdDataMpfType_MpfDrwMdlDefLayer:
			MpfUniformBlockLocation = 0;
			MaterialUniformBlockLocation = 1;
			ColorTextureLocation = 0;
			break;
		case ml::DrShdDataMpfType_MpfPreBillNukiLayer:
			MpfUniformBlockLocation = 0;
			AlphaTestUniformBlockLocation = 2;
			MaskTextureLocation = 0;
			DitherTextureLocation = 1;
			break;
		case ml::DrShdDataMpfType_MpfDrwBillLayer:
			MpfUniformBlockLocation = 0;
			ColorTextureLocation = 0;
			break;
		case ml::DrShdDataMpfType_MpfDrwMdlDefNoNomLayer:
			MpfUniformBlockLocation = 0;
			MaterialUniformBlockLocation = 1;
			ColorTextureLocation = 0;
			break;
		case ml::DrShdDataMpfType_MpfDrwMdlNoNomLayer:
			MpfUniformBlockLocation = 0;
			MaterialUniformBlockLocation = 1;
			ColorTextureLocation = 0;
			break;
		case ml::DrShdDataMpfType_MpfStmWind2:
			WindUniformBlockLocation = 1;
			OldWindUniformBlockLocation = 2;
			break;
		case ml::DrShdDataMpfType_MpfCullFadeMdl:
			MpfUniformBlockLocation = 0;
			break;
		case ml::DrShdDataMpfType_MpfPreMdlLayer:
			MpfUniformBlockLocation = 0;
			AlphaTestUniformBlockLocation = 2;
			DitherTextureLocation = 1;
			break;
	}
}

void ml::DrShdDataMpfShader::BindShader(uint32 InFetchIndex)
{
	Shader->BindShader(InFetchIndex);
}

void ml::DrShdDataMpfShader::SetUniformBlockMode(uint32 InMode)
{
	Shader->SetDeclaration(UniformBlockDeclarationIndex, InMode);
}

void ml::DrShdDataMpfShader::SetDitherMode(uint32 InMode)
{
	Shader->SetDeclaration(DitherDeclarationIndex, InMode);
}

grlib::ShaderProgram* ml::DrShdDataMpfShader::GetActiveProgram()
{
	return Shader->GetActiveProgram();
}

uint32 ml::DrShdDataMpfShader::GetMpfUniformBlockLocation()
{
	return MpfUniformBlockLocation;
}

uint32 ml::DrShdDataMpfShader::GetMaterialUniformBlockLocation()
{
	return MaterialUniformBlockLocation;
}

uint32 ml::DrShdDataMpfShader::GetAlphaTestUniformBlockLocation()
{
	return AlphaTestUniformBlockLocation;
}

uint32 ml::DrShdDataMpfShader::GetWindUniformBlockLocation()
{
	return WindUniformBlockLocation;
}

uint32 ml::DrShdDataMpfShader::GetOldWindUniformBlockLocation()
{
	return OldWindUniformBlockLocation;
}

uint32 ml::DrShdDataMpfShader::GetColorTextureLocation()
{
	return ColorTextureLocation;
}

uint32 ml::DrShdDataMpfShader::GetMaskTextureLocation()
{
	return MaskTextureLocation;
}

uint32 ml::DrShdDataMpfShader::GetNormalTextureLocation()
{
	return NormalTextureLocation;
}

uint32 ml::DrShdDataMpfShader::GetDitherTextureLocation()
{
	return DitherTextureLocation;
}

bool ml::DrShdDataMpfShader::IsForceDither()
{
	return bForceDither;
}
