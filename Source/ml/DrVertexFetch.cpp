#include "DrVertexFetch.h"

#include "DrMdoMaterialBinary.h"
#include "DrShdDataManager.h"

ml::DrVertexFetch::~DrVertexFetch()
{
	Finalize();
}

void ml::DrVertexFetch::InitializeModel(uint32 InInputCount, const ml::bin::DrMdoFetchInput* InBinInputs)
{
	grlib::VertexFetchInput Inputs[64];
	uint32 InputCount = 0;

	for (uint32 i = 0; i < InInputCount; ++i)
	{
		const ml::bin::DrMdoFetchInput* BinInput = &InBinInputs[i];

		if (BinInput->Type == 52)
		{
			continue;
		}

		grlib::VertexFetchInput& Input = Inputs[InputCount++];

		Input.Index = i;
		Input.Offset = BinInput->Offset;

		switch (BinInput->Type)
		{
			case 0:
			case 1:
			case 15:
			case 18:
				Input.Format = grlib::Format_RGB32F;
				Input.Stream = 0;
				break;
			case 2:
			case 31:
				Input.Format = grlib::Format_RGBA8UI;
				Input.Stream = 0;
				break;
			case 3:
			case 4:
				Input.Format = grlib::Format_RG16UI;
				Input.Stream = 0;
				break;
			case 5:
			case 6:
			case 7:
			case 8:
			case 9:
			case 10:
			case 11:
			case 12:
			case 13:
				Input.Format = grlib::Format_RG32F;
				Input.Stream = 0;
				break;
			case 14:
			case 17:
				Input.Format = grlib::Format_RGBA8;
				Input.Stream = 0;
				break;
			case 16:
			case 19:
			case 20:
				Input.Format = grlib::Format_RGBA16SN;
				Input.Stream = 0;
				break;
			case 21:
				Input.Format = grlib::Format_RGB32F;
				Input.Stream = 1;
				break;
			case 22:
				Input.Format = grlib::Format_RG32F;
				Input.Stream = 1;
				break;
			case 23:
				Input.Format = grlib::Format_RGBA8;
				Input.Stream = 1;
				break;
			case 24:
			case 25:
			case 26:
				Input.Format = grlib::Format_RGBA32F;
				Input.Stream = 1;
				break;
			case 27:
				Input.Format = grlib::Format_R32UI;
				Input.Stream = 1;
				break;
			case 28:
			case 29:
			case 32:
			case 33:
				Input.Format = grlib::Format_RGBA8SN;
				Input.Stream = 0;
				break;
			case 30:
				Input.Format = grlib::Format_R32F;
				Input.Stream = 1;
				break;
			case 34:
				Input.Format = grlib::Format_RGBA8SN;
				Input.Stream = 1;
				break;
			case 35:
				Input.Format = grlib::Format_RGBA8;
				Input.Stream = 1;
				break;
			case 36:
			case 39:
				Input.Format = grlib::Format_RGB32F;
				Input.Stream = 2;
				break;
			case 37:
			case 40:
				Input.Format = grlib::Format_RGBA8;
				Input.Stream = 2;
				break;
			case 38:
				Input.Format = grlib::Format_RGBA32F;
				Input.Stream = 2;
				break;
			case 41:
			case 42:
			case 43:
			case 44:
			case 45:
			case 46:
			case 47:
			case 48:
			case 49:
			case 50:
			case 51:
				Input.Format = grlib::Format_RG16SN;
				Input.Stream = 0;
				break;
			default:
				MM_UNREACHABLE();
		}
	}

	VertexFetch.Initialize(Inputs, InputCount);
}

void ml::DrVertexFetch::InitializeLight()
{
	grlib::VertexFetchInput Inputs[2];

	Inputs[0].Index = 0;
	Inputs[0].Offset = 0;
	Inputs[0].Format = grlib::Format_RGB32F;
	Inputs[0].Stream = 0;

	Inputs[1].Index = 1;
	Inputs[1].Offset = 12;
	Inputs[1].Format = grlib::Format_RG32F;
	Inputs[1].Stream = 0;

	VertexFetch.Initialize(Inputs, mm::CountOf(Inputs));
}

void ml::DrVertexFetch::InitializeData(ml::DrShdDataFetchType InType)
{
	switch (InType)
	{
		case ml::DrShdDataFetchType_Texture2D:
			InitializeData_Texture2D();
			break;
		case ml::DrShdDataFetchType_PositionOnly:
			InitializeData_PositionOnly();
			break;
		case ml::DrShdDataFetchType_SkinWeightCalc:
			InitializeData_SkinWeightCalc();
			break;
		case ml::DrShdDataFetchType_ZBuffObj:
			InitializeData_ZBuffObj();
			break;
		case ml::DrShdDataFetchType_ZBuffObjTex:
			InitializeData_ZBuffObjTex();
			break;
		case ml::DrShdDataFetchType_ZBuffMot:
			InitializeData_ZBuffMot();
			break;
		case ml::DrShdDataFetchType_ZBuffMotTex:
			InitializeData_ZBuffMotTex();
			break;
		case ml::DrShdDataFetchType_ZBuffInst:
			InitializeData_ZBuffInst();
			break;
		case ml::DrShdDataFetchType_ZBuffInstTex:
			InitializeData_ZBuffInstTex();
			break;
		case ml::DrShdDataFetchType_ZBuffObjAL:
			InitializeData_ZBuffObjAL();
			break;
		case ml::DrShdDataFetchType_ZBuffObjTexAL:
			InitializeData_ZBuffObjTexAL();
			break;
		case ml::DrShdDataFetchType_ZBuffMotAL:
			InitializeData_ZBuffMotAL();
			break;
		case ml::DrShdDataFetchType_ZBuffMotTexAL:
			InitializeData_ZBuffMotTexAL();
			break;
		case ml::DrShdDataFetchType_ShadowObj:
			InitializeData_ShadowObj();
			break;
		case ml::DrShdDataFetchType_ShadowObjTex:
			InitializeData_ShadowObjTex();
			break;
		case ml::DrShdDataFetchType_ShadowMot:
			InitializeData_ShadowMot();
			break;
		case ml::DrShdDataFetchType_ShadowMotTex:
			InitializeData_ShadowMotTex();
			break;
		case ml::DrShdDataFetchType_ShadowMotInst:
			InitializeData_ShadowMotInst();
			break;
		case ml::DrShdDataFetchType_ShadowMotInstTex:
			InitializeData_ShadowMotInstTex();
			break;
		case ml::DrShdDataFetchType_Mpf_Stm_Bill:
			InitializeData_Mpf_Stm_Bill();
			break;
		case ml::DrShdDataFetchType_Mpf_Stm_Bill_Wind:
			InitializeData_Mpf_Stm_Bill_Wind();
			break;
		case ml::DrShdDataFetchType_Mpf_Stm_Mdl_Wind:
			InitializeData_Mpf_Stm_Mdl_Wind();
			break;
		case ml::DrShdDataFetchType_Mpf_Stm_Mdl_Wind_NoNom:
			InitializeData_Mpf_Stm_Mdl_Wind_NoNom();
			break;
		case ml::DrShdDataFetchType_Mpf_Stm_Mdl_NormalMap_Wind:
			InitializeData_Mpf_Stm_Mdl_NormalMap_Wind();
			break;
		case ml::DrShdDataFetchType_Mpf_Stm_Mdl_NormalMap_Wind_VNom:
			InitializeData_Mpf_Stm_Mdl_NormalMap_Wind_VNom();
			break;
		case ml::DrShdDataFetchType_Mpf_Pre_Bill:
			InitializeData_Mpf_Pre_Bill();
			break;
		case ml::DrShdDataFetchType_Mpf_Pre_Bill_Nuki:
			InitializeData_Mpf_Pre_Bill_Nuki();
			break;
		case ml::DrShdDataFetchType_Mpf_Pre_Bill_Nuki_Layer:
			InitializeData_Mpf_Pre_Bill_Nuki_Layer();
			break;
		case ml::DrShdDataFetchType_Mpf_Pre_Mdl:
			InitializeData_Mpf_Pre_Mdl();
			break;
		case ml::DrShdDataFetchType_Mpf_Pre_Mdl_Nuki:
			InitializeData_Mpf_Pre_Mdl_Nuki();
			break;
		case ml::DrShdDataFetchType_Mpf_Pre_Mdl_Nuki_Layer:
			InitializeData_Mpf_Pre_Mdl_Nuki_Layer();
			break;
		case ml::DrShdDataFetchType_Mpf_Pre_Mdl_Def:
			InitializeData_Mpf_Pre_Mdl_Def();
			break;
		case ml::DrShdDataFetchType_Mpf_Pre_Mdl_Def_Nuki:
			InitializeData_Mpf_Pre_Mdl_Def_Nuki();
			break;
		case ml::DrShdDataFetchType_Mpf_Pre_Mdl_Def_Nuki_Layer:
			InitializeData_Mpf_Pre_Mdl_Def_Nuki_Layer();
			break;
		case ml::DrShdDataFetchType_Mpf_Pre_Dithe_Bill:
			InitializeData_Mpf_Pre_Dithe_Bill();
			break;
		case ml::DrShdDataFetchType_Mpf_Pre_Dithe_Bill_Nuki:
			InitializeData_Mpf_Pre_Dithe_Bill_Nuki();
			break;
		case ml::DrShdDataFetchType_Mpf_Pre_Dithe_Bill_Nuki_Layer:
			InitializeData_Mpf_Pre_Dithe_Bill_Nuki_Layer();
			break;
		case ml::DrShdDataFetchType_Mpf_Pre_Dithe_Mdl:
			InitializeData_Mpf_Pre_Dithe_Mdl();
			break;
		case ml::DrShdDataFetchType_Mpf_Pre_Dithe_Mdl_Nuki:
			InitializeData_Mpf_Pre_Dithe_Mdl_Nuki();
			break;
		case ml::DrShdDataFetchType_Mpf_Pre_Dithe_Mdl_Nuki_Layer:
			InitializeData_Mpf_Pre_Dithe_Mdl_Nuki_Layer();
			break;
		case ml::DrShdDataFetchType_Mpf_Pre_Dithe_Mdl_Def:
			InitializeData_Mpf_Pre_Dithe_Mdl_Def();
			break;
		case ml::DrShdDataFetchType_Mpf_Pre_Dithe_Mdl_Def_Nuki:
			InitializeData_Mpf_Pre_Dithe_Mdl_Def_Nuki();
			break;
		case ml::DrShdDataFetchType_Mpf_Pre_Dithe_Mdl_Def_Nuki_Layer:
			InitializeData_Mpf_Pre_Dithe_Mdl_Def_Nuki_Layer();
			break;
		case ml::DrShdDataFetchType_Mpf_Drw_Bill:
			InitializeData_Mpf_Drw_Bill();
			break;
		case ml::DrShdDataFetchType_Mpf_Drw_Bill_Layer:
			InitializeData_Mpf_Drw_Bill_Layer();
			break;
		case ml::DrShdDataFetchType_Mpf_Drw_Mdl:
			InitializeData_Mpf_Drw_Mdl();
			break;
		case ml::DrShdDataFetchType_Mpf_Drw_Mdl_Layer:
			InitializeData_Mpf_Drw_Mdl_Layer();
			break;
		case ml::DrShdDataFetchType_Mpf_Drw_Mdl_NoNom:
			InitializeData_Mpf_Drw_Mdl_NoNom();
			break;
		case ml::DrShdDataFetchType_Mpf_Drw_Mdl_NoNom_Layer:
			InitializeData_Mpf_Drw_Mdl_NoNom_Layer();
			break;
		case ml::DrShdDataFetchType_Mpf_Drw_Mdl_Def:
			InitializeData_Mpf_Drw_Mdl_Def();
			break;
		case ml::DrShdDataFetchType_Mpf_Drw_Mdl_Def_Layer:
			InitializeData_Mpf_Drw_Mdl_Def_Layer();
			break;
		case ml::DrShdDataFetchType_Mpf_Drw_Mdl_Def_NoNom:
			InitializeData_Mpf_Drw_Mdl_Def_NoNom();
			break;
		case ml::DrShdDataFetchType_Mpf_Drw_Mdl_Def_NoNom_Layer:
			InitializeData_Mpf_Drw_Mdl_Def_NoNom_Layer();
			break;
		case ml::DrShdDataFetchType_Mpf_Drw_Mdl_NormalMap:
			InitializeData_Mpf_Drw_Mdl_NormalMap();
			break;
		case ml::DrShdDataFetchType_Mpf_Drw_Mdl_NormalMap_Wind:
			InitializeData_Mpf_Drw_Mdl_NormalMap_Wind();
			break;
		case ml::DrShdDataFetchType_Mpf_Drw_Mdl_NormalMap_Wind_Layer:
			InitializeData_Mpf_Drw_Mdl_NormalMap_Wind_Layer();
			break;
		case ml::DrShdDataFetchType_Mpf_Drw_Mdl_NormalMap_Wind_VNom:
			InitializeData_Mpf_Drw_Mdl_NormalMap_Wind_VNom();
			break;
		case ml::DrShdDataFetchType_Mpf_Drw_Mdl_NormalMap_Layer:
			InitializeData_Mpf_Drw_Mdl_NormalMap_Layer();
			break;
		case ml::DrShdDataFetchType_ZBuffInstDith:
			InitializeData_ZBuffInstDith();
			break;
		case ml::DrShdDataFetchType_ZBuffInstDithTex:
			InitializeData_ZBuffInstDithTex();
			break;
		case ml::DrShdDataFetchType_ZBuffInstBillDith:
			InitializeData_ZBuffInstBillDith();
			break;
		case ml::DrShdDataFetchType_ZBuffInstBillDithTex:
			InitializeData_ZBuffInstBillDithTex();
			break;
		case ml::DrShdDataFetchType_DebugPosColor:
			InitializeData_DebugPosColor();
			break;
		case ml::DrShdDataFetchType_XYZW:
			InitializeData_XYZW();
			break;
		case ml::DrShdDataFetchType_OutLineObj:
			InitializeData_OutLineObj();
			break;
		case ml::DrShdDataFetchType_GlassBrObj:
			InitializeData_GlassBrObj();
			break;
		case ml::DrShdDataFetchType_MofSetObj:
			InitializeData_MofSetObj();
			break;
		case ml::DrShdDataFetchType_MeshVtxObj:
			InitializeData_MeshVtxObj();
			break;
		case ml::DrShdDataFetchType_OutMeshVtx:
			InitializeData_OutMeshVtx();
			break;
		case ml::DrShdDataFetchType_Mpf_Cull_Fade_Mdl:
			InitializeData_Mpf_Cull_Fade_Mdl();
			break;
		case ml::DrShdDataFetchType_Mpf_Pre_Mdl_Layer:
			InitializeData_Mpf_Pre_Mdl_Layer();
			break;
		case ml::DrShdDataFetchType_Mpf_Pre_Dithe_Mdl_Layer:
			InitializeData_Mpf_Pre_Dithe_Mdl_Layer();
			break;
		case ml::DrShdDataFetchType_WeightVtx:
			InitializeData_WeightVtx();
			break;
		case ml::DrShdDataFetchType_ShadowFw:
			InitializeData_ShadowFw();
			break;
		case ml::DrShdDataFetchType_DepthCheck:
			InitializeData_DepthCheck();
			break;
		case ml::DrShdDataFetchType_DebTexStm:
			InitializeData_DebTexStm();
			break;
		case ml::DrShdDataFetchType_ZBuffFw:
			InitializeData_ZBuffFw();
			break;
		case ml::DrShdDataFetchType_ZBuffFwAL:
			InitializeData_ZBuffFwAL();
			break;
		case ml::DrShdDataFetchType_MofZBuffObj:
			InitializeData_MofZBuffObj();
			break;
		case ml::DrShdDataFetchType_MofZBuffObjTex:
			InitializeData_MofZBuffObjTex();
			break;
		case ml::DrShdDataFetchType_MofZBuffMot:
			InitializeData_MofZBuffMot();
			break;
		case ml::DrShdDataFetchType_MofZBuffMotTex:
			InitializeData_MofZBuffMotTex();
			break;
		case ml::DrShdDataFetchType_MofZBuffObjAL:
			InitializeData_MofZBuffObjAL();
			break;
		case ml::DrShdDataFetchType_MofZBuffObjTexAL:
			InitializeData_MofZBuffObjTexAL();
			break;
		case ml::DrShdDataFetchType_MofZBuffMotAL:
			InitializeData_MofZBuffMotAL();
			break;
		case ml::DrShdDataFetchType_MofZBuffMotTexAL:
			InitializeData_MofZBuffMotTexAL();
			break;
		case ml::DrShdDataFetchType_MofShadowObj:
			InitializeData_MofShadowObj();
			break;
		case ml::DrShdDataFetchType_MofShadowObjTex:
			InitializeData_MofShadowObjTex();
			break;
		case ml::DrShdDataFetchType_MofShadowMot:
			InitializeData_MofShadowMot();
			break;
		case ml::DrShdDataFetchType_MofShadowMotTex:
			InitializeData_MofShadowMotTex();
			break;
		case ml::DrShdDataFetchType_MeshVtxAdd:
			InitializeData_MeshVtxAdd();
			break;
	}
}

void ml::DrVertexFetch::Finalize()
{
	VertexFetch.Finalize();
}

void ml::DrVertexFetch::Bind()
{
	VertexFetch.BindVertexFetch();
}

void ml::DrVertexFetch::InitializeData_Texture2D()
{
	grlib::VertexFetchInput Inputs[2];

	Inputs[0].Index = 0;
	Inputs[0].Offset = 0;
	Inputs[0].Format = grlib::Format_RGB32F;
	Inputs[0].Stream = 0;

	Inputs[1].Index = 1;
	Inputs[1].Offset = 12;
	Inputs[1].Format = grlib::Format_RG32F;
	Inputs[1].Stream = 0;

	VertexFetch.Initialize(Inputs, mm::CountOf(Inputs));
}

void ml::DrVertexFetch::InitializeData_PositionOnly()
{
	grlib::VertexFetchInput Inputs[1];

	Inputs[0].Index = 0;
	Inputs[0].Offset = 0;
	Inputs[0].Format = grlib::Format_RGB32F;
	Inputs[0].Stream = 0;

	VertexFetch.Initialize(Inputs, mm::CountOf(Inputs));
}

void ml::DrVertexFetch::InitializeData_SkinWeightCalc()
{
	grlib::VertexFetchInput Inputs[2];

	Inputs[0].Index = 0;
	Inputs[0].Offset = 0;
	Inputs[0].Format = grlib::Format_RGB32F;
	Inputs[0].Stream = 0;

	Inputs[1].Index = 1;
	Inputs[1].Offset = 12;
	Inputs[1].Format = grlib::Format_RGBA8UI;
	Inputs[1].Stream = 0;

	VertexFetch.Initialize(Inputs, mm::CountOf(Inputs));
}

void ml::DrVertexFetch::InitializeData_ZBuffObj()
{
	grlib::VertexFetchInput Inputs[1];

	Inputs[0].Index = 0;
	Inputs[0].Offset = 0;
	Inputs[0].Format = grlib::Format_RGB32F;
	Inputs[0].Stream = 0;

	VertexFetch.Initialize(Inputs, mm::CountOf(Inputs));
}

void ml::DrVertexFetch::InitializeData_ZBuffObjTex()
{
	grlib::VertexFetchInput Inputs[2];

	Inputs[0].Index = 0;
	Inputs[0].Offset = 0;
	Inputs[0].Format = grlib::Format_RGB32F;
	Inputs[0].Stream = 0;

	Inputs[1].Index = 1;
	Inputs[1].Offset = 12;
	Inputs[1].Format = grlib::Format_RG32F;
	Inputs[1].Stream = 0;

	VertexFetch.Initialize(Inputs, mm::CountOf(Inputs));
}

void ml::DrVertexFetch::InitializeData_ZBuffMot()
{
	grlib::VertexFetchInput Inputs[2];

	Inputs[0].Index = 0;
	Inputs[0].Offset = 0;
	Inputs[0].Format = grlib::Format_RGB32F;
	Inputs[0].Stream = 0;

	Inputs[1].Index = 1;
	Inputs[1].Offset = 12;
	Inputs[1].Format = grlib::Format_RG16UI;
	Inputs[1].Stream = 0;

	VertexFetch.Initialize(Inputs, mm::CountOf(Inputs));
}

void ml::DrVertexFetch::InitializeData_ZBuffMotTex()
{
	grlib::VertexFetchInput Inputs[3];

	Inputs[0].Index = 0;
	Inputs[0].Offset = 0;
	Inputs[0].Format = grlib::Format_RGB32F;
	Inputs[0].Stream = 0;

	Inputs[1].Index = 1;
	Inputs[1].Offset = 12;
	Inputs[1].Format = grlib::Format_RG16UI;
	Inputs[1].Stream = 0;

	Inputs[2].Index = 2;
	Inputs[2].Offset = 16;
	Inputs[2].Format = grlib::Format_RG32F;
	Inputs[2].Stream = 0;

	VertexFetch.Initialize(Inputs, mm::CountOf(Inputs));
}

void ml::DrVertexFetch::InitializeData_ZBuffInst()
{
	grlib::VertexFetchInput Inputs[4];

	Inputs[0].Index = 0;
	Inputs[0].Offset = 0;
	Inputs[0].Format = grlib::Format_RGB32F;
	Inputs[0].Stream = 0;

	Inputs[1].Index = 1;
	Inputs[1].Offset = 0;
	Inputs[1].Format = grlib::Format_RGBA32F;
	Inputs[1].Stream = 1;

	Inputs[2].Index = 2;
	Inputs[2].Offset = 16;
	Inputs[2].Format = grlib::Format_RGBA32F;
	Inputs[2].Stream = 1;

	Inputs[3].Index = 3;
	Inputs[3].Offset = 32;
	Inputs[3].Format = grlib::Format_RGBA32F;
	Inputs[3].Stream = 1;

	VertexFetch.Initialize(Inputs, mm::CountOf(Inputs));
}

void ml::DrVertexFetch::InitializeData_ZBuffInstTex()
{
	grlib::VertexFetchInput Inputs[5];

	Inputs[0].Index = 0;
	Inputs[0].Offset = 0;
	Inputs[0].Format = grlib::Format_RGB32F;
	Inputs[0].Stream = 0;

	Inputs[1].Index = 1;
	Inputs[1].Offset = 12;
	Inputs[1].Format = grlib::Format_RG32F;
	Inputs[1].Stream = 0;

	Inputs[2].Index = 2;
	Inputs[2].Offset = 0;
	Inputs[2].Format = grlib::Format_RGBA32F;
	Inputs[2].Stream = 1;

	Inputs[3].Index = 3;
	Inputs[3].Offset = 16;
	Inputs[3].Format = grlib::Format_RGBA32F;
	Inputs[3].Stream = 1;

	Inputs[4].Index = 4;
	Inputs[4].Offset = 32;
	Inputs[4].Format = grlib::Format_RGBA32F;
	Inputs[4].Stream = 1;

	VertexFetch.Initialize(Inputs, mm::CountOf(Inputs));
}

void ml::DrVertexFetch::InitializeData_ZBuffObjAL()
{
	grlib::VertexFetchInput Inputs[2];

	Inputs[0].Index = 0;
	Inputs[0].Offset = 0;
	Inputs[0].Format = grlib::Format_RGB32F;
	Inputs[0].Stream = 0;

	Inputs[1].Index = 1;
	Inputs[1].Offset = 0;
	Inputs[1].Format = grlib::Format_R32F;
	Inputs[1].Stream = 1;

	VertexFetch.Initialize(Inputs, mm::CountOf(Inputs));
}

void ml::DrVertexFetch::InitializeData_ZBuffObjTexAL()
{
	grlib::VertexFetchInput Inputs[3];

	Inputs[0].Index = 0;
	Inputs[0].Offset = 0;
	Inputs[0].Format = grlib::Format_RGB32F;
	Inputs[0].Stream = 0;

	Inputs[1].Index = 1;
	Inputs[1].Offset = 12;
	Inputs[1].Format = grlib::Format_RG32F;
	Inputs[1].Stream = 0;

	Inputs[2].Index = 2;
	Inputs[2].Offset = 0;
	Inputs[2].Format = grlib::Format_R32F;
	Inputs[2].Stream = 1;

	VertexFetch.Initialize(Inputs, mm::CountOf(Inputs));
}

void ml::DrVertexFetch::InitializeData_ZBuffMotAL()
{
	grlib::VertexFetchInput Inputs[3];

	Inputs[0].Index = 0;
	Inputs[0].Offset = 0;
	Inputs[0].Format = grlib::Format_RGB32F;
	Inputs[0].Stream = 0;

	Inputs[1].Index = 1;
	Inputs[1].Offset = 12;
	Inputs[1].Format = grlib::Format_RG16UI;
	Inputs[1].Stream = 0;

	Inputs[2].Index = 2;
	Inputs[2].Offset = 0;
	Inputs[2].Format = grlib::Format_R32F;
	Inputs[2].Stream = 1;

	VertexFetch.Initialize(Inputs, mm::CountOf(Inputs));
}

void ml::DrVertexFetch::InitializeData_ZBuffMotTexAL()
{
	grlib::VertexFetchInput Inputs[4];

	Inputs[0].Index = 0;
	Inputs[0].Offset = 0;
	Inputs[0].Format = grlib::Format_RGB32F;
	Inputs[0].Stream = 0;

	Inputs[1].Index = 1;
	Inputs[1].Offset = 12;
	Inputs[1].Format = grlib::Format_RG16UI;
	Inputs[1].Stream = 0;

	Inputs[2].Index = 2;
	Inputs[2].Offset = 16;
	Inputs[2].Format = grlib::Format_RG32F;
	Inputs[2].Stream = 0;

	Inputs[3].Index = 3;
	Inputs[3].Offset = 0;
	Inputs[3].Format = grlib::Format_R32F;
	Inputs[3].Stream = 1;

	VertexFetch.Initialize(Inputs, mm::CountOf(Inputs));
}

void ml::DrVertexFetch::InitializeData_ShadowObj()
{
	grlib::VertexFetchInput Inputs[1];

	Inputs[0].Index = 0;
	Inputs[0].Offset = 0;
	Inputs[0].Format = grlib::Format_RGB32F;
	Inputs[0].Stream = 0;

	VertexFetch.Initialize(Inputs, mm::CountOf(Inputs));
}

void ml::DrVertexFetch::InitializeData_ShadowObjTex()
{
	grlib::VertexFetchInput Inputs[2];

	Inputs[0].Index = 0;
	Inputs[0].Offset = 0;
	Inputs[0].Format = grlib::Format_RGB32F;
	Inputs[0].Stream = 0;

	Inputs[1].Index = 1;
	Inputs[1].Offset = 12;
	Inputs[1].Format = grlib::Format_RG32F;
	Inputs[1].Stream = 0;

	VertexFetch.Initialize(Inputs, mm::CountOf(Inputs));
}

void ml::DrVertexFetch::InitializeData_ShadowMot()
{
	grlib::VertexFetchInput Inputs[2];

	Inputs[0].Index = 0;
	Inputs[0].Offset = 0;
	Inputs[0].Format = grlib::Format_RGB32F;
	Inputs[0].Stream = 0;

	Inputs[1].Index = 1;
	Inputs[1].Offset = 12;
	Inputs[1].Format = grlib::Format_RG16UI;
	Inputs[1].Stream = 0;

	VertexFetch.Initialize(Inputs, mm::CountOf(Inputs));
}

void ml::DrVertexFetch::InitializeData_ShadowMotTex()
{
	grlib::VertexFetchInput Inputs[3];

	Inputs[0].Index = 0;
	Inputs[0].Offset = 0;
	Inputs[0].Format = grlib::Format_RGB32F;
	Inputs[0].Stream = 0;

	Inputs[1].Index = 1;
	Inputs[1].Offset = 12;
	Inputs[1].Format = grlib::Format_RG16UI;
	Inputs[1].Stream = 0;

	Inputs[2].Index = 2;
	Inputs[2].Offset = 16;
	Inputs[2].Format = grlib::Format_RG32F;
	Inputs[2].Stream = 0;

	VertexFetch.Initialize(Inputs, mm::CountOf(Inputs));
}

void ml::DrVertexFetch::InitializeData_ShadowMotInst()
{
	grlib::VertexFetchInput Inputs[5];

	Inputs[0].Index = 0;
	Inputs[0].Offset = 0;
	Inputs[0].Format = grlib::Format_RGB32F;
	Inputs[0].Stream = 0;

	Inputs[1].Index = 1;
	Inputs[1].Offset = 12;
	Inputs[1].Format = grlib::Format_RG16UI;
	Inputs[1].Stream = 0;

	Inputs[2].Index = 2;
	Inputs[2].Offset = 0;
	Inputs[2].Format = grlib::Format_RGBA32F;
	Inputs[2].Stream = 1;

	Inputs[3].Index = 3;
	Inputs[3].Offset = 16;
	Inputs[3].Format = grlib::Format_RGBA32F;
	Inputs[3].Stream = 1;

	Inputs[4].Index = 4;
	Inputs[4].Offset = 32;
	Inputs[4].Format = grlib::Format_RGBA32F;
	Inputs[4].Stream = 1;

	VertexFetch.Initialize(Inputs, mm::CountOf(Inputs));
}

void ml::DrVertexFetch::InitializeData_ShadowMotInstTex()
{
	grlib::VertexFetchInput Inputs[6];

	Inputs[0].Index = 0;
	Inputs[0].Offset = 0;
	Inputs[0].Format = grlib::Format_RGB32F;
	Inputs[0].Stream = 0;

	Inputs[1].Index = 1;
	Inputs[1].Offset = 12;
	Inputs[1].Format = grlib::Format_RG16UI;
	Inputs[1].Stream = 0;

	Inputs[2].Index = 2;
	Inputs[2].Offset = 16;
	Inputs[2].Format = grlib::Format_RG32F;
	Inputs[2].Stream = 0;

	Inputs[3].Index = 3;
	Inputs[3].Offset = 0;
	Inputs[3].Format = grlib::Format_RGBA32F;
	Inputs[3].Stream = 1;

	Inputs[4].Index = 4;
	Inputs[4].Offset = 16;
	Inputs[4].Format = grlib::Format_RGBA32F;
	Inputs[4].Stream = 1;

	Inputs[5].Index = 5;
	Inputs[5].Offset = 32;
	Inputs[5].Format = grlib::Format_RGBA32F;
	Inputs[5].Stream = 1;

	VertexFetch.Initialize(Inputs, mm::CountOf(Inputs));
}

void ml::DrVertexFetch::InitializeData_Mpf_Stm_Bill()
{
	grlib::VertexFetchInput Inputs[2];

	Inputs[0].Index = 0;
	Inputs[0].Offset = 0;
	Inputs[0].Format = grlib::Format_RGB32F;
	Inputs[0].Stream = 0;

	Inputs[1].Index = 1;
	Inputs[1].Offset = 0;
	Inputs[1].Format = grlib::Format_RG32F;
	Inputs[1].Stream = 1;

	VertexFetch.Initialize(Inputs, mm::CountOf(Inputs));
}

void ml::DrVertexFetch::InitializeData_Mpf_Stm_Bill_Wind()
{
	grlib::VertexFetchInput Inputs[4];

	Inputs[0].Index = 0;
	Inputs[0].Offset = 0;
	Inputs[0].Format = grlib::Format_RGB32F;
	Inputs[0].Stream = 0;

	Inputs[1].Index = 1;
	Inputs[1].Offset = 20;
	Inputs[1].Format = grlib::Format_RGB32F;
	Inputs[1].Stream = 0;

	Inputs[2].Index = 2;
	Inputs[2].Offset = 0;
	Inputs[2].Format = grlib::Format_RG32F;
	Inputs[2].Stream = 1;

	Inputs[3].Index = 3;
	Inputs[3].Offset = 8;
	Inputs[3].Format = grlib::Format_R32UI;
	Inputs[3].Stream = 1;

	VertexFetch.Initialize(Inputs, mm::CountOf(Inputs));
}

void ml::DrVertexFetch::InitializeData_Mpf_Stm_Mdl_Wind()
{
	grlib::VertexFetchInput Inputs[3];

	Inputs[0].Index = 0;
	Inputs[0].Offset = 0;
	Inputs[0].Format = grlib::Format_RGB32F;
	Inputs[0].Stream = 0;

	Inputs[1].Index = 1;
	Inputs[1].Offset = 36;
	Inputs[1].Format = grlib::Format_RGB32F;
	Inputs[1].Stream = 0;

	Inputs[2].Index = 2;
	Inputs[2].Offset = 0;
	Inputs[2].Format = grlib::Format_R32UI;
	Inputs[2].Stream = 1;

	VertexFetch.Initialize(Inputs, mm::CountOf(Inputs));
}

void ml::DrVertexFetch::InitializeData_Mpf_Stm_Mdl_Wind_NoNom()
{
	grlib::VertexFetchInput Inputs[3];

	Inputs[0].Index = 0;
	Inputs[0].Offset = 0;
	Inputs[0].Format = grlib::Format_RGB32F;
	Inputs[0].Stream = 0;

	Inputs[1].Index = 1;
	Inputs[1].Offset = 24;
	Inputs[1].Format = grlib::Format_RGB32F;
	Inputs[1].Stream = 0;

	Inputs[2].Index = 2;
	Inputs[2].Offset = 0;
	Inputs[2].Format = grlib::Format_R32UI;
	Inputs[2].Stream = 1;

	VertexFetch.Initialize(Inputs, mm::CountOf(Inputs));
}

void ml::DrVertexFetch::InitializeData_Mpf_Stm_Mdl_NormalMap_Wind()
{
	grlib::VertexFetchInput Inputs[3];

	Inputs[0].Index = 0;
	Inputs[0].Offset = 0;
	Inputs[0].Format = grlib::Format_RGB32F;
	Inputs[0].Stream = 0;

	Inputs[1].Index = 1;
	Inputs[1].Offset = 44;
	Inputs[1].Format = grlib::Format_RGB32F;
	Inputs[1].Stream = 0;

	Inputs[2].Index = 2;
	Inputs[2].Offset = 0;
	Inputs[2].Format = grlib::Format_R32UI;
	Inputs[2].Stream = 1;

	VertexFetch.Initialize(Inputs, mm::CountOf(Inputs));
}

void ml::DrVertexFetch::InitializeData_Mpf_Stm_Mdl_NormalMap_Wind_VNom()
{
	grlib::VertexFetchInput Inputs[5];

	Inputs[0].Index = 0;
	Inputs[0].Offset = 0;
	Inputs[0].Format = grlib::Format_RGB32F;
	Inputs[0].Stream = 0;

	Inputs[1].Index = 1;
	Inputs[1].Offset = 20;
	Inputs[1].Format = grlib::Format_RGB32F;
	Inputs[1].Stream = 0;

	Inputs[2].Index = 2;
	Inputs[2].Offset = 32;
	Inputs[2].Format = grlib::Format_RGBA16SN;
	Inputs[2].Stream = 0;

	Inputs[3].Index = 3;
	Inputs[3].Offset = 44;
	Inputs[3].Format = grlib::Format_RGB32F;
	Inputs[3].Stream = 0;

	Inputs[4].Index = 4;
	Inputs[4].Offset = 0;
	Inputs[4].Format = grlib::Format_R32UI;
	Inputs[4].Stream = 1;

	VertexFetch.Initialize(Inputs, mm::CountOf(Inputs));
}

void ml::DrVertexFetch::InitializeData_Mpf_Pre_Bill()
{
	grlib::VertexFetchInput Inputs[2];

	Inputs[0].Index = 0;
	Inputs[0].Offset = 0;
	Inputs[0].Format = grlib::Format_RGB32F;
	Inputs[0].Stream = 1;

	Inputs[1].Index = 1;
	Inputs[1].Offset = 0;
	Inputs[1].Format = grlib::Format_RGB32F;
	Inputs[1].Stream = 2;

	VertexFetch.Initialize(Inputs, mm::CountOf(Inputs));
}

void ml::DrVertexFetch::InitializeData_Mpf_Pre_Bill_Nuki()
{
	grlib::VertexFetchInput Inputs[3];

	Inputs[0].Index = 0;
	Inputs[0].Offset = 12;
	Inputs[0].Format = grlib::Format_RG32F;
	Inputs[0].Stream = 0;

	Inputs[1].Index = 1;
	Inputs[1].Offset = 0;
	Inputs[1].Format = grlib::Format_RGB32F;
	Inputs[1].Stream = 1;

	Inputs[2].Index = 2;
	Inputs[2].Offset = 0;
	Inputs[2].Format = grlib::Format_RGB32F;
	Inputs[2].Stream = 2;

	VertexFetch.Initialize(Inputs, mm::CountOf(Inputs));
}

void ml::DrVertexFetch::InitializeData_Mpf_Pre_Bill_Nuki_Layer()
{
	grlib::VertexFetchInput Inputs[3];

	Inputs[0].Index = 0;
	Inputs[0].Offset = 12;
	Inputs[0].Format = grlib::Format_RG32F;
	Inputs[0].Stream = 0;

	Inputs[1].Index = 1;
	Inputs[1].Offset = 0;
	Inputs[1].Format = grlib::Format_RGB32F;
	Inputs[1].Stream = 1;

	Inputs[2].Index = 2;
	Inputs[2].Offset = 0;
	Inputs[2].Format = grlib::Format_RGB32F;
	Inputs[2].Stream = 2;

	VertexFetch.Initialize(Inputs, mm::CountOf(Inputs));
}

void ml::DrVertexFetch::InitializeData_Mpf_Pre_Mdl()
{
	grlib::VertexFetchInput Inputs[4];

	Inputs[0].Index = 0;
	Inputs[0].Offset = 0;
	Inputs[0].Format = grlib::Format_RGB32F;
	Inputs[0].Stream = 1;

	Inputs[1].Index = 1;
	Inputs[1].Offset = 0;
	Inputs[1].Format = grlib::Format_RGBA32F;
	Inputs[1].Stream = 2;

	Inputs[2].Index = 2;
	Inputs[2].Offset = 16;
	Inputs[2].Format = grlib::Format_RGBA32F;
	Inputs[2].Stream = 2;

	Inputs[3].Index = 3;
	Inputs[3].Offset = 32;
	Inputs[3].Format = grlib::Format_RGBA32F;
	Inputs[3].Stream = 2;

	VertexFetch.Initialize(Inputs, mm::CountOf(Inputs));
}

void ml::DrVertexFetch::InitializeData_Mpf_Pre_Mdl_Nuki()
{
	grlib::VertexFetchInput Inputs[5];

	Inputs[0].Index = 0;
	Inputs[0].Offset = 12;
	Inputs[0].Format = grlib::Format_RG32F;
	Inputs[0].Stream = 0;

	Inputs[1].Index = 1;
	Inputs[1].Offset = 0;
	Inputs[1].Format = grlib::Format_RGB32F;
	Inputs[1].Stream = 1;

	Inputs[2].Index = 2;
	Inputs[2].Offset = 0;
	Inputs[2].Format = grlib::Format_RGBA32F;
	Inputs[2].Stream = 2;

	Inputs[3].Index = 3;
	Inputs[3].Offset = 16;
	Inputs[3].Format = grlib::Format_RGBA32F;
	Inputs[3].Stream = 2;

	Inputs[4].Index = 4;
	Inputs[4].Offset = 32;
	Inputs[4].Format = grlib::Format_RGBA32F;
	Inputs[4].Stream = 2;

	VertexFetch.Initialize(Inputs, mm::CountOf(Inputs));
}

void ml::DrVertexFetch::InitializeData_Mpf_Pre_Mdl_Nuki_Layer()
{
	grlib::VertexFetchInput Inputs[5];

	Inputs[0].Index = 0;
	Inputs[0].Offset = 12;
	Inputs[0].Format = grlib::Format_RG32F;
	Inputs[0].Stream = 0;

	Inputs[1].Index = 1;
	Inputs[1].Offset = 0;
	Inputs[1].Format = grlib::Format_RGB32F;
	Inputs[1].Stream = 1;

	Inputs[2].Index = 2;
	Inputs[2].Offset = 0;
	Inputs[2].Format = grlib::Format_RGBA32F;
	Inputs[2].Stream = 2;

	Inputs[3].Index = 3;
	Inputs[3].Offset = 16;
	Inputs[3].Format = grlib::Format_RGBA32F;
	Inputs[3].Stream = 2;

	Inputs[4].Index = 4;
	Inputs[4].Offset = 32;
	Inputs[4].Format = grlib::Format_RGBA32F;
	Inputs[4].Stream = 2;

	VertexFetch.Initialize(Inputs, mm::CountOf(Inputs));
}

void ml::DrVertexFetch::InitializeData_Mpf_Pre_Mdl_Def()
{
	grlib::VertexFetchInput Inputs[4];

	Inputs[0].Index = 0;
	Inputs[0].Offset = 0;
	Inputs[0].Format = grlib::Format_RGB32F;
	Inputs[0].Stream = 0;

	Inputs[1].Index = 1;
	Inputs[1].Offset = 0;
	Inputs[1].Format = grlib::Format_RGBA32F;
	Inputs[1].Stream = 1;

	Inputs[2].Index = 2;
	Inputs[2].Offset = 16;
	Inputs[2].Format = grlib::Format_RGBA32F;
	Inputs[2].Stream = 1;

	Inputs[3].Index = 3;
	Inputs[3].Offset = 32;
	Inputs[3].Format = grlib::Format_RGBA32F;
	Inputs[3].Stream = 1;

	VertexFetch.Initialize(Inputs, mm::CountOf(Inputs));
}

void ml::DrVertexFetch::InitializeData_Mpf_Pre_Mdl_Def_Nuki()
{
	grlib::VertexFetchInput Inputs[5];

	Inputs[0].Index = 0;
	Inputs[0].Offset = 0;
	Inputs[0].Format = grlib::Format_RGB32F;
	Inputs[0].Stream = 0;

	Inputs[1].Index = 1;
	Inputs[1].Offset = 12;
	Inputs[1].Format = grlib::Format_RG32F;
	Inputs[1].Stream = 0;

	Inputs[2].Index = 2;
	Inputs[2].Offset = 0;
	Inputs[2].Format = grlib::Format_RGBA32F;
	Inputs[2].Stream = 1;

	Inputs[3].Index = 3;
	Inputs[3].Offset = 16;
	Inputs[3].Format = grlib::Format_RGBA32F;
	Inputs[3].Stream = 1;

	Inputs[4].Index = 4;
	Inputs[4].Offset = 32;
	Inputs[4].Format = grlib::Format_RGBA32F;
	Inputs[4].Stream = 1;

	VertexFetch.Initialize(Inputs, mm::CountOf(Inputs));
}

void ml::DrVertexFetch::InitializeData_Mpf_Pre_Mdl_Def_Nuki_Layer()
{
	grlib::VertexFetchInput Inputs[5];

	Inputs[0].Index = 0;
	Inputs[0].Offset = 12;
	Inputs[0].Format = grlib::Format_RG32F;
	Inputs[0].Stream = 0;

	Inputs[1].Index = 1;
	Inputs[1].Offset = 0;
	Inputs[1].Format = grlib::Format_RGB32F;
	Inputs[1].Stream = 0;

	Inputs[2].Index = 2;
	Inputs[2].Offset = 0;
	Inputs[2].Format = grlib::Format_RGBA32F;
	Inputs[2].Stream = 1;

	Inputs[3].Index = 3;
	Inputs[3].Offset = 16;
	Inputs[3].Format = grlib::Format_RGBA32F;
	Inputs[3].Stream = 1;

	Inputs[4].Index = 4;
	Inputs[4].Offset = 32;
	Inputs[4].Format = grlib::Format_RGBA32F;
	Inputs[4].Stream = 1;

	VertexFetch.Initialize(Inputs, mm::CountOf(Inputs));
}

void ml::DrVertexFetch::InitializeData_Mpf_Pre_Dithe_Bill()
{
	grlib::VertexFetchInput Inputs[3];

	Inputs[0].Index = 0;
	Inputs[0].Offset = 0;
	Inputs[0].Format = grlib::Format_RGB32F;
	Inputs[0].Stream = 1;

	Inputs[1].Index = 1;
	Inputs[1].Offset = 0;
	Inputs[1].Format = grlib::Format_RGB32F;
	Inputs[1].Stream = 2;

	Inputs[2].Index = 2;
	Inputs[2].Offset = 12;
	Inputs[2].Format = grlib::Format_RGBA8;
	Inputs[2].Stream = 2;

	VertexFetch.Initialize(Inputs, mm::CountOf(Inputs));
}

void ml::DrVertexFetch::InitializeData_Mpf_Pre_Dithe_Bill_Nuki()
{
	grlib::VertexFetchInput Inputs[4];

	Inputs[0].Index = 0;
	Inputs[0].Offset = 12;
	Inputs[0].Format = grlib::Format_RG32F;
	Inputs[0].Stream = 0;

	Inputs[1].Index = 1;
	Inputs[1].Offset = 0;
	Inputs[1].Format = grlib::Format_RGB32F;
	Inputs[1].Stream = 1;

	Inputs[2].Index = 2;
	Inputs[2].Offset = 0;
	Inputs[2].Format = grlib::Format_RGB32F;
	Inputs[2].Stream = 2;

	Inputs[3].Index = 3;
	Inputs[3].Offset = 12;
	Inputs[3].Format = grlib::Format_RGBA8;
	Inputs[3].Stream = 2;

	VertexFetch.Initialize(Inputs, mm::CountOf(Inputs));
}

void ml::DrVertexFetch::InitializeData_Mpf_Pre_Dithe_Bill_Nuki_Layer()
{
	grlib::VertexFetchInput Inputs[4];

	Inputs[0].Index = 0;
	Inputs[0].Offset = 12;
	Inputs[0].Format = grlib::Format_RG32F;
	Inputs[0].Stream = 0;

	Inputs[1].Index = 1;
	Inputs[1].Offset = 0;
	Inputs[1].Format = grlib::Format_RGB32F;
	Inputs[1].Stream = 1;

	Inputs[2].Index = 2;
	Inputs[2].Offset = 0;
	Inputs[2].Format = grlib::Format_RGB32F;
	Inputs[2].Stream = 2;

	Inputs[3].Index = 4;
	Inputs[3].Offset = 12;
	Inputs[3].Format = grlib::Format_RGBA8;
	Inputs[3].Stream = 2;

	VertexFetch.Initialize(Inputs, mm::CountOf(Inputs));
}

void ml::DrVertexFetch::InitializeData_Mpf_Pre_Dithe_Mdl()
{
	grlib::VertexFetchInput Inputs[5];

	Inputs[0].Index = 0;
	Inputs[0].Offset = 0;
	Inputs[0].Format = grlib::Format_RGB32F;
	Inputs[0].Stream = 1;

	Inputs[1].Index = 1;
	Inputs[1].Offset = 0;
	Inputs[1].Format = grlib::Format_RGBA32F;
	Inputs[1].Stream = 2;

	Inputs[2].Index = 2;
	Inputs[2].Offset = 16;
	Inputs[2].Format = grlib::Format_RGBA32F;
	Inputs[2].Stream = 2;

	Inputs[3].Index = 3;
	Inputs[3].Offset = 32;
	Inputs[3].Format = grlib::Format_RGBA32F;
	Inputs[3].Stream = 2;

	Inputs[4].Index = 4;
	Inputs[4].Offset = 48;
	Inputs[4].Format = grlib::Format_RGBA8;
	Inputs[4].Stream = 2;

	VertexFetch.Initialize(Inputs, mm::CountOf(Inputs));
}

void ml::DrVertexFetch::InitializeData_Mpf_Pre_Dithe_Mdl_Nuki()
{
	grlib::VertexFetchInput Inputs[6];

	Inputs[0].Index = 0;
	Inputs[0].Offset = 12;
	Inputs[0].Format = grlib::Format_RG32F;
	Inputs[0].Stream = 0;

	Inputs[1].Index = 1;
	Inputs[1].Offset = 0;
	Inputs[1].Format = grlib::Format_RGB32F;
	Inputs[1].Stream = 1;

	Inputs[2].Index = 2;
	Inputs[2].Offset = 0;
	Inputs[2].Format = grlib::Format_RGBA32F;
	Inputs[2].Stream = 2;

	Inputs[3].Index = 3;
	Inputs[3].Offset = 16;
	Inputs[3].Format = grlib::Format_RGBA32F;
	Inputs[3].Stream = 2;

	Inputs[4].Index = 4;
	Inputs[4].Offset = 32;
	Inputs[4].Format = grlib::Format_RGBA32F;
	Inputs[4].Stream = 2;

	Inputs[5].Index = 5;
	Inputs[5].Offset = 48;
	Inputs[5].Format = grlib::Format_RGBA8;
	Inputs[5].Stream = 2;

	VertexFetch.Initialize(Inputs, mm::CountOf(Inputs));
}

void ml::DrVertexFetch::InitializeData_Mpf_Pre_Dithe_Mdl_Nuki_Layer()
{
	grlib::VertexFetchInput Inputs[6];

	Inputs[0].Index = 0;
	Inputs[0].Offset = 12;
	Inputs[0].Format = grlib::Format_RG32F;
	Inputs[0].Stream = 0;

	Inputs[1].Index = 1;
	Inputs[1].Offset = 0;
	Inputs[1].Format = grlib::Format_RGB32F;
	Inputs[1].Stream = 1;

	Inputs[2].Index = 2;
	Inputs[2].Offset = 0;
	Inputs[2].Format = grlib::Format_RGBA32F;
	Inputs[2].Stream = 2;

	Inputs[3].Index = 3;
	Inputs[3].Offset = 16;
	Inputs[3].Format = grlib::Format_RGBA32F;
	Inputs[3].Stream = 2;

	Inputs[4].Index = 4;
	Inputs[4].Offset = 32;
	Inputs[4].Format = grlib::Format_RGBA32F;
	Inputs[4].Stream = 2;

	Inputs[5].Index = 6;
	Inputs[5].Offset = 48;
	Inputs[5].Format = grlib::Format_RGBA8;
	Inputs[5].Stream = 2;

	VertexFetch.Initialize(Inputs, mm::CountOf(Inputs));
}

void ml::DrVertexFetch::InitializeData_Mpf_Pre_Dithe_Mdl_Def()
{
	grlib::VertexFetchInput Inputs[5];

	Inputs[0].Index = 0;
	Inputs[0].Offset = 0;
	Inputs[0].Format = grlib::Format_RGB32F;
	Inputs[0].Stream = 0;

	Inputs[1].Index = 1;
	Inputs[1].Offset = 0;
	Inputs[1].Format = grlib::Format_RGBA32F;
	Inputs[1].Stream = 1;

	Inputs[2].Index = 2;
	Inputs[2].Offset = 16;
	Inputs[2].Format = grlib::Format_RGBA32F;
	Inputs[2].Stream = 1;

	Inputs[3].Index = 3;
	Inputs[3].Offset = 32;
	Inputs[3].Format = grlib::Format_RGBA32F;
	Inputs[3].Stream = 1;

	Inputs[4].Index = 4;
	Inputs[4].Offset = 48;
	Inputs[4].Format = grlib::Format_RGBA8;
	Inputs[4].Stream = 1;

	VertexFetch.Initialize(Inputs, mm::CountOf(Inputs));
}

void ml::DrVertexFetch::InitializeData_Mpf_Pre_Dithe_Mdl_Def_Nuki()
{
	grlib::VertexFetchInput Inputs[6];

	Inputs[0].Index = 0;
	Inputs[0].Offset = 0;
	Inputs[0].Format = grlib::Format_RGB32F;
	Inputs[0].Stream = 0;

	Inputs[1].Index = 1;
	Inputs[1].Offset = 12;
	Inputs[1].Format = grlib::Format_RG32F;
	Inputs[1].Stream = 0;

	Inputs[2].Index = 2;
	Inputs[2].Offset = 0;
	Inputs[2].Format = grlib::Format_RGBA32F;
	Inputs[2].Stream = 1;

	Inputs[3].Index = 3;
	Inputs[3].Offset = 16;
	Inputs[3].Format = grlib::Format_RGBA32F;
	Inputs[3].Stream = 1;

	Inputs[4].Index = 4;
	Inputs[4].Offset = 32;
	Inputs[4].Format = grlib::Format_RGBA32F;
	Inputs[4].Stream = 1;

	Inputs[5].Index = 5;
	Inputs[5].Offset = 48;
	Inputs[5].Format = grlib::Format_RGBA8;
	Inputs[5].Stream = 1;

	VertexFetch.Initialize(Inputs, mm::CountOf(Inputs));
}

void ml::DrVertexFetch::InitializeData_Mpf_Pre_Dithe_Mdl_Def_Nuki_Layer()
{
	grlib::VertexFetchInput Inputs[6];

	Inputs[0].Index = 0;
	Inputs[0].Offset = 12;
	Inputs[0].Format = grlib::Format_RG32F;
	Inputs[0].Stream = 0;

	Inputs[1].Index = 1;
	Inputs[1].Offset = 0;
	Inputs[1].Format = grlib::Format_RGB32F;
	Inputs[1].Stream = 0;

	Inputs[2].Index = 2;
	Inputs[2].Offset = 0;
	Inputs[2].Format = grlib::Format_RGBA32F;
	Inputs[2].Stream = 1;

	Inputs[3].Index = 3;
	Inputs[3].Offset = 16;
	Inputs[3].Format = grlib::Format_RGBA32F;
	Inputs[3].Stream = 1;

	Inputs[4].Index = 4;
	Inputs[4].Offset = 32;
	Inputs[4].Format = grlib::Format_RGBA32F;
	Inputs[4].Stream = 1;

	Inputs[5].Index = 6;
	Inputs[5].Offset = 48;
	Inputs[5].Format = grlib::Format_RGBA8;
	Inputs[5].Stream = 1;

	VertexFetch.Initialize(Inputs, mm::CountOf(Inputs));
}

void ml::DrVertexFetch::InitializeData_Mpf_Drw_Bill()
{
	grlib::VertexFetchInput Inputs[5];

	Inputs[0].Index = 0;
	Inputs[0].Offset = 12;
	Inputs[0].Format = grlib::Format_RG32F;
	Inputs[0].Stream = 0;

	Inputs[1].Index = 1;
	Inputs[1].Offset = 0;
	Inputs[1].Format = grlib::Format_RGB32F;
	Inputs[1].Stream = 1;

	Inputs[2].Index = 2;
	Inputs[2].Offset = 12;
	Inputs[2].Format = grlib::Format_RGB32F;
	Inputs[2].Stream = 1;

	Inputs[3].Index = 3;
	Inputs[3].Offset = 0;
	Inputs[3].Format = grlib::Format_RGB32F;
	Inputs[3].Stream = 2;

	Inputs[4].Index = 4;
	Inputs[4].Offset = 12;
	Inputs[4].Format = grlib::Format_RGBA8;
	Inputs[4].Stream = 2;

	VertexFetch.Initialize(Inputs, mm::CountOf(Inputs));
}

void ml::DrVertexFetch::InitializeData_Mpf_Drw_Bill_Layer()
{
	grlib::VertexFetchInput Inputs[6];

	Inputs[0].Index = 0;
	Inputs[0].Offset = 12;
	Inputs[0].Format = grlib::Format_RG32F;
	Inputs[0].Stream = 0;

	Inputs[1].Index = 1;
	Inputs[1].Offset = 0;
	Inputs[1].Format = grlib::Format_RGB32F;
	Inputs[1].Stream = 1;

	Inputs[2].Index = 2;
	Inputs[2].Offset = 12;
	Inputs[2].Format = grlib::Format_RGB32F;
	Inputs[2].Stream = 1;

	Inputs[3].Index = 3;
	Inputs[3].Offset = 0;
	Inputs[3].Format = grlib::Format_RGB32F;
	Inputs[3].Stream = 2;

	Inputs[4].Index = 4;
	Inputs[4].Offset = 12;
	Inputs[4].Format = grlib::Format_RGBA8;
	Inputs[4].Stream = 2;

	Inputs[5].Index = 6;
	Inputs[5].Offset = 16;
	Inputs[5].Format = grlib::Format_RGBA8SN;
	Inputs[5].Stream = 2;

	VertexFetch.Initialize(Inputs, mm::CountOf(Inputs));
}

void ml::DrVertexFetch::InitializeData_Mpf_Drw_Mdl()
{
	grlib::VertexFetchInput Inputs[9];

	Inputs[0].Index = 0;
	Inputs[0].Offset = 12;
	Inputs[0].Format = grlib::Format_RG32F;
	Inputs[0].Stream = 0;

	Inputs[1].Index = 1;
	Inputs[1].Offset = 20;
	Inputs[1].Format = grlib::Format_RGB32F;
	Inputs[1].Stream = 0;

	Inputs[2].Index = 2;
	Inputs[2].Offset = 32;
	Inputs[2].Format = grlib::Format_RGBA8;
	Inputs[2].Stream = 0;

	Inputs[3].Index = 3;
	Inputs[3].Offset = 0;
	Inputs[3].Format = grlib::Format_RGB32F;
	Inputs[3].Stream = 1;

	Inputs[4].Index = 4;
	Inputs[4].Offset = 12;
	Inputs[4].Format = grlib::Format_RGB32F;
	Inputs[4].Stream = 1;

	Inputs[5].Index = 5;
	Inputs[5].Offset = 0;
	Inputs[5].Format = grlib::Format_RGBA32F;
	Inputs[5].Stream = 2;

	Inputs[6].Index = 6;
	Inputs[6].Offset = 16;
	Inputs[6].Format = grlib::Format_RGBA32F;
	Inputs[6].Stream = 2;

	Inputs[7].Index = 7;
	Inputs[7].Offset = 32;
	Inputs[7].Format = grlib::Format_RGBA32F;
	Inputs[7].Stream = 2;

	Inputs[8].Index = 8;
	Inputs[8].Offset = 48;
	Inputs[8].Format = grlib::Format_RGBA8;
	Inputs[8].Stream = 2;

	VertexFetch.Initialize(Inputs, mm::CountOf(Inputs));
}

void ml::DrVertexFetch::InitializeData_Mpf_Drw_Mdl_Layer()
{
	grlib::VertexFetchInput Inputs[9];

	Inputs[0].Index = 0;
	Inputs[0].Offset = 12;
	Inputs[0].Format = grlib::Format_RG32F;
	Inputs[0].Stream = 0;

	Inputs[1].Index = 1;
	Inputs[1].Offset = 20;
	Inputs[1].Format = grlib::Format_RGB32F;
	Inputs[1].Stream = 0;

	Inputs[2].Index = 2;
	Inputs[2].Offset = 32;
	Inputs[2].Format = grlib::Format_RGBA8;
	Inputs[2].Stream = 0;

	Inputs[3].Index = 3;
	Inputs[3].Offset = 0;
	Inputs[3].Format = grlib::Format_RGB32F;
	Inputs[3].Stream = 1;

	Inputs[4].Index = 4;
	Inputs[4].Offset = 12;
	Inputs[4].Format = grlib::Format_RGB32F;
	Inputs[4].Stream = 1;

	Inputs[5].Index = 5;
	Inputs[5].Offset = 0;
	Inputs[5].Format = grlib::Format_RGBA32F;
	Inputs[5].Stream = 2;

	Inputs[6].Index = 6;
	Inputs[6].Offset = 16;
	Inputs[6].Format = grlib::Format_RGBA32F;
	Inputs[6].Stream = 2;

	Inputs[7].Index = 7;
	Inputs[7].Offset = 32;
	Inputs[7].Format = grlib::Format_RGBA32F;
	Inputs[7].Stream = 2;

	Inputs[8].Index = 8;
	Inputs[8].Offset = 48;
	Inputs[8].Format = grlib::Format_RGBA8;
	Inputs[8].Stream = 2;

	VertexFetch.Initialize(Inputs, mm::CountOf(Inputs));
}

void ml::DrVertexFetch::InitializeData_Mpf_Drw_Mdl_NoNom()
{
	grlib::VertexFetchInput Inputs[8];

	Inputs[0].Index = 0;
	Inputs[0].Offset = 12;
	Inputs[0].Format = grlib::Format_RG32F;
	Inputs[0].Stream = 0;

	Inputs[1].Index = 1;
	Inputs[1].Offset = 20;
	Inputs[1].Format = grlib::Format_RGBA8;
	Inputs[1].Stream = 0;

	Inputs[2].Index = 2;
	Inputs[2].Offset = 0;
	Inputs[2].Format = grlib::Format_RGB32F;
	Inputs[2].Stream = 1;

	Inputs[3].Index = 3;
	Inputs[3].Offset = 12;
	Inputs[3].Format = grlib::Format_RGB32F;
	Inputs[3].Stream = 1;

	Inputs[4].Index = 4;
	Inputs[4].Offset = 0;
	Inputs[4].Format = grlib::Format_RGBA32F;
	Inputs[4].Stream = 2;

	Inputs[5].Index = 5;
	Inputs[5].Offset = 16;
	Inputs[5].Format = grlib::Format_RGBA32F;
	Inputs[5].Stream = 2;

	Inputs[6].Index = 6;
	Inputs[6].Offset = 32;
	Inputs[6].Format = grlib::Format_RGBA32F;
	Inputs[6].Stream = 2;

	Inputs[7].Index = 7;
	Inputs[7].Offset = 48;
	Inputs[7].Format = grlib::Format_RGBA8;
	Inputs[7].Stream = 2;

	VertexFetch.Initialize(Inputs, mm::CountOf(Inputs));
}

void ml::DrVertexFetch::InitializeData_Mpf_Drw_Mdl_NoNom_Layer()
{
	grlib::VertexFetchInput Inputs[8];

	Inputs[0].Index = 0;
	Inputs[0].Offset = 12;
	Inputs[0].Format = grlib::Format_RG32F;
	Inputs[0].Stream = 0;

	Inputs[1].Index = 1;
	Inputs[1].Offset = 20;
	Inputs[1].Format = grlib::Format_RGBA8;
	Inputs[1].Stream = 0;

	Inputs[2].Index = 2;
	Inputs[2].Offset = 0;
	Inputs[2].Format = grlib::Format_RGB32F;
	Inputs[2].Stream = 1;

	Inputs[3].Index = 3;
	Inputs[3].Offset = 12;
	Inputs[3].Format = grlib::Format_RGB32F;
	Inputs[3].Stream = 1;

	Inputs[4].Index = 4;
	Inputs[4].Offset = 0;
	Inputs[4].Format = grlib::Format_RGBA32F;
	Inputs[4].Stream = 2;

	Inputs[5].Index = 5;
	Inputs[5].Offset = 16;
	Inputs[5].Format = grlib::Format_RGBA32F;
	Inputs[5].Stream = 2;

	Inputs[6].Index = 6;
	Inputs[6].Offset = 32;
	Inputs[6].Format = grlib::Format_RGBA32F;
	Inputs[6].Stream = 2;

	Inputs[7].Index = 7;
	Inputs[7].Offset = 48;
	Inputs[7].Format = grlib::Format_RGBA8;
	Inputs[7].Stream = 2;

	VertexFetch.Initialize(Inputs, mm::CountOf(Inputs));
}

void ml::DrVertexFetch::InitializeData_Mpf_Drw_Mdl_Def()
{
	grlib::VertexFetchInput Inputs[8];

	Inputs[0].Index = 0;
	Inputs[0].Offset = 0;
	Inputs[0].Format = grlib::Format_RGB32F;
	Inputs[0].Stream = 0;

	Inputs[1].Index = 1;
	Inputs[1].Offset = 12;
	Inputs[1].Format = grlib::Format_RG32F;
	Inputs[1].Stream = 0;

	Inputs[2].Index = 2;
	Inputs[2].Offset = 20;
	Inputs[2].Format = grlib::Format_RGB32F;
	Inputs[2].Stream = 0;

	Inputs[3].Index = 3;
	Inputs[3].Offset = 32;
	Inputs[3].Format = grlib::Format_RGBA8;
	Inputs[3].Stream = 0;

	Inputs[4].Index = 4;
	Inputs[4].Offset = 0;
	Inputs[4].Format = grlib::Format_RGBA32F;
	Inputs[4].Stream = 1;

	Inputs[5].Index = 5;
	Inputs[5].Offset = 16;
	Inputs[5].Format = grlib::Format_RGBA32F;
	Inputs[5].Stream = 1;

	Inputs[6].Index = 6;
	Inputs[6].Offset = 32;
	Inputs[6].Format = grlib::Format_RGBA32F;
	Inputs[6].Stream = 1;

	Inputs[7].Index = 7;
	Inputs[7].Offset = 48;
	Inputs[7].Format = grlib::Format_RGBA8;
	Inputs[7].Stream = 1;

	VertexFetch.Initialize(Inputs, mm::CountOf(Inputs));
}

void ml::DrVertexFetch::InitializeData_Mpf_Drw_Mdl_Def_Layer()
{
	grlib::VertexFetchInput Inputs[8];

	Inputs[0].Index = 0;
	Inputs[0].Offset = 0;
	Inputs[0].Format = grlib::Format_RGB32F;
	Inputs[0].Stream = 0;

	Inputs[1].Index = 1;
	Inputs[1].Offset = 12;
	Inputs[1].Format = grlib::Format_RG32F;
	Inputs[1].Stream = 0;

	Inputs[2].Index = 2;
	Inputs[2].Offset = 20;
	Inputs[2].Format = grlib::Format_RGB32F;
	Inputs[2].Stream = 0;

	Inputs[3].Index = 3;
	Inputs[3].Offset = 32;
	Inputs[3].Format = grlib::Format_RGBA8;
	Inputs[3].Stream = 0;

	Inputs[4].Index = 4;
	Inputs[4].Offset = 0;
	Inputs[4].Format = grlib::Format_RGBA32F;
	Inputs[4].Stream = 1;

	Inputs[5].Index = 5;
	Inputs[5].Offset = 16;
	Inputs[5].Format = grlib::Format_RGBA32F;
	Inputs[5].Stream = 1;

	Inputs[6].Index = 6;
	Inputs[6].Offset = 32;
	Inputs[6].Format = grlib::Format_RGBA32F;
	Inputs[6].Stream = 1;

	Inputs[7].Index = 7;
	Inputs[7].Offset = 48;
	Inputs[7].Format = grlib::Format_RGBA8;
	Inputs[7].Stream = 1;

	VertexFetch.Initialize(Inputs, mm::CountOf(Inputs));
}

void ml::DrVertexFetch::InitializeData_Mpf_Drw_Mdl_Def_NoNom()
{
	grlib::VertexFetchInput Inputs[7];

	Inputs[0].Index = 0;
	Inputs[0].Offset = 0;
	Inputs[0].Format = grlib::Format_RGB32F;
	Inputs[0].Stream = 0;

	Inputs[1].Index = 1;
	Inputs[1].Offset = 12;
	Inputs[1].Format = grlib::Format_RG32F;
	Inputs[1].Stream = 0;

	Inputs[2].Index = 2;
	Inputs[2].Offset = 20;
	Inputs[2].Format = grlib::Format_RGBA8;
	Inputs[2].Stream = 0;

	Inputs[3].Index = 3;
	Inputs[3].Offset = 0;
	Inputs[3].Format = grlib::Format_RGBA32F;
	Inputs[3].Stream = 1;

	Inputs[4].Index = 4;
	Inputs[4].Offset = 16;
	Inputs[4].Format = grlib::Format_RGBA32F;
	Inputs[4].Stream = 1;

	Inputs[5].Index = 5;
	Inputs[5].Offset = 32;
	Inputs[5].Format = grlib::Format_RGBA32F;
	Inputs[5].Stream = 1;

	Inputs[6].Index = 6;
	Inputs[6].Offset = 48;
	Inputs[6].Format = grlib::Format_RGBA8;
	Inputs[6].Stream = 1;

	VertexFetch.Initialize(Inputs, mm::CountOf(Inputs));
}

void ml::DrVertexFetch::InitializeData_Mpf_Drw_Mdl_Def_NoNom_Layer()
{
	grlib::VertexFetchInput Inputs[7];

	Inputs[0].Index = 0;
	Inputs[0].Offset = 0;
	Inputs[0].Format = grlib::Format_RGB32F;
	Inputs[0].Stream = 0;

	Inputs[1].Index = 1;
	Inputs[1].Offset = 12;
	Inputs[1].Format = grlib::Format_RG32F;
	Inputs[1].Stream = 0;

	Inputs[2].Index = 2;
	Inputs[2].Offset = 20;
	Inputs[2].Format = grlib::Format_RGBA8;
	Inputs[2].Stream = 0;

	Inputs[3].Index = 3;
	Inputs[3].Offset = 0;
	Inputs[3].Format = grlib::Format_RGBA32F;
	Inputs[3].Stream = 1;

	Inputs[4].Index = 4;
	Inputs[4].Offset = 16;
	Inputs[4].Format = grlib::Format_RGBA32F;
	Inputs[4].Stream = 1;

	Inputs[5].Index = 5;
	Inputs[5].Offset = 32;
	Inputs[5].Format = grlib::Format_RGBA32F;
	Inputs[5].Stream = 1;

	Inputs[6].Index = 6;
	Inputs[6].Offset = 48;
	Inputs[6].Format = grlib::Format_RGBA8;
	Inputs[6].Stream = 1;

	VertexFetch.Initialize(Inputs, mm::CountOf(Inputs));
}

void ml::DrVertexFetch::InitializeData_Mpf_Drw_Mdl_NormalMap()
{
	grlib::VertexFetchInput Inputs[9];

	Inputs[0].Index = 0;
	Inputs[0].Offset = 0;
	Inputs[0].Format = grlib::Format_RGB32F;
	Inputs[0].Stream = 0;

	Inputs[1].Index = 1;
	Inputs[1].Offset = 12;
	Inputs[1].Format = grlib::Format_RG32F;
	Inputs[1].Stream = 0;

	Inputs[2].Index = 2;
	Inputs[2].Offset = 20;
	Inputs[2].Format = grlib::Format_RGB32F;
	Inputs[2].Stream = 0;

	Inputs[3].Index = 3;
	Inputs[3].Offset = 32;
	Inputs[3].Format = grlib::Format_RGBA16SN;
	Inputs[3].Stream = 0;

	Inputs[4].Index = 4;
	Inputs[4].Offset = 40;
	Inputs[4].Format = grlib::Format_RGBA8;
	Inputs[4].Stream = 0;

	Inputs[5].Index = 5;
	Inputs[5].Offset = 0;
	Inputs[5].Format = grlib::Format_RGBA32F;
	Inputs[5].Stream = 1;

	Inputs[6].Index = 6;
	Inputs[6].Offset = 16;
	Inputs[6].Format = grlib::Format_RGBA32F;
	Inputs[6].Stream = 1;

	Inputs[7].Index = 7;
	Inputs[7].Offset = 32;
	Inputs[7].Format = grlib::Format_RGBA32F;
	Inputs[7].Stream = 1;

	Inputs[8].Index = 8;
	Inputs[8].Offset = 48;
	Inputs[8].Format = grlib::Format_RGBA8;
	Inputs[8].Stream = 1;

	VertexFetch.Initialize(Inputs, mm::CountOf(Inputs));
}

void ml::DrVertexFetch::InitializeData_Mpf_Drw_Mdl_NormalMap_Wind()
{
	grlib::VertexFetchInput Inputs[10];

	Inputs[0].Index = 0;
	Inputs[0].Offset = 12;
	Inputs[0].Format = grlib::Format_RG32F;
	Inputs[0].Stream = 0;

	Inputs[1].Index = 1;
	Inputs[1].Offset = 20;
	Inputs[1].Format = grlib::Format_RGB32F;
	Inputs[1].Stream = 0;

	Inputs[2].Index = 2;
	Inputs[2].Offset = 32;
	Inputs[2].Format = grlib::Format_RGBA16SN;
	Inputs[2].Stream = 0;

	Inputs[3].Index = 3;
	Inputs[3].Offset = 40;
	Inputs[3].Format = grlib::Format_RGBA8;
	Inputs[3].Stream = 0;

	Inputs[4].Index = 4;
	Inputs[4].Offset = 0;
	Inputs[4].Format = grlib::Format_RGB32F;
	Inputs[4].Stream = 1;

	Inputs[5].Index = 5;
	Inputs[5].Offset = 12;
	Inputs[5].Format = grlib::Format_RGB32F;
	Inputs[5].Stream = 1;

	Inputs[6].Index = 6;
	Inputs[6].Offset = 0;
	Inputs[6].Format = grlib::Format_RGBA32F;
	Inputs[6].Stream = 2;

	Inputs[7].Index = 7;
	Inputs[7].Offset = 16;
	Inputs[7].Format = grlib::Format_RGBA32F;
	Inputs[7].Stream = 2;

	Inputs[8].Index = 8;
	Inputs[8].Offset = 32;
	Inputs[8].Format = grlib::Format_RGBA32F;
	Inputs[8].Stream = 2;

	Inputs[9].Index = 9;
	Inputs[9].Offset = 48;
	Inputs[9].Format = grlib::Format_RGBA8;
	Inputs[9].Stream = 2;

	VertexFetch.Initialize(Inputs, mm::CountOf(Inputs));
}

void ml::DrVertexFetch::InitializeData_Mpf_Drw_Mdl_NormalMap_Wind_Layer()
{
	grlib::VertexFetchInput Inputs[10];

	Inputs[0].Index = 0;
	Inputs[0].Offset = 12;
	Inputs[0].Format = grlib::Format_RG32F;
	Inputs[0].Stream = 0;

	Inputs[1].Index = 1;
	Inputs[1].Offset = 20;
	Inputs[1].Format = grlib::Format_RGB32F;
	Inputs[1].Stream = 0;

	Inputs[2].Index = 2;
	Inputs[2].Offset = 32;
	Inputs[2].Format = grlib::Format_RGBA16SN;
	Inputs[2].Stream = 0;

	Inputs[3].Index = 3;
	Inputs[3].Offset = 40;
	Inputs[3].Format = grlib::Format_RGBA8;
	Inputs[3].Stream = 0;

	Inputs[4].Index = 4;
	Inputs[4].Offset = 0;
	Inputs[4].Format = grlib::Format_RGB32F;
	Inputs[4].Stream = 1;

	Inputs[5].Index = 5;
	Inputs[5].Offset = 12;
	Inputs[5].Format = grlib::Format_RGB32F;
	Inputs[5].Stream = 1;

	Inputs[6].Index = 6;
	Inputs[6].Offset = 0;
	Inputs[6].Format = grlib::Format_RGBA32F;
	Inputs[6].Stream = 2;

	Inputs[7].Index = 7;
	Inputs[7].Offset = 16;
	Inputs[7].Format = grlib::Format_RGBA32F;
	Inputs[7].Stream = 2;

	Inputs[8].Index = 8;
	Inputs[8].Offset = 32;
	Inputs[8].Format = grlib::Format_RGBA32F;
	Inputs[8].Stream = 2;

	Inputs[9].Index = 9;
	Inputs[9].Offset = 48;
	Inputs[9].Format = grlib::Format_RGBA8;
	Inputs[9].Stream = 2;

	VertexFetch.Initialize(Inputs, mm::CountOf(Inputs));
}

void ml::DrVertexFetch::InitializeData_Mpf_Drw_Mdl_NormalMap_Wind_VNom()
{
	grlib::VertexFetchInput Inputs[10];

	Inputs[0].Index = 0;
	Inputs[0].Offset = 12;
	Inputs[0].Format = grlib::Format_RG32F;
	Inputs[0].Stream = 0;

	Inputs[1].Index = 1;
	Inputs[1].Offset = 24;
	Inputs[1].Format = grlib::Format_RGB32F;
	Inputs[1].Stream = 1;

	Inputs[2].Index = 2;
	Inputs[2].Offset = 36;
	Inputs[2].Format = grlib::Format_RGBA32F;
	Inputs[2].Stream = 1;

	Inputs[3].Index = 3;
	Inputs[3].Offset = 40;
	Inputs[3].Format = grlib::Format_RGBA8;
	Inputs[3].Stream = 0;

	Inputs[4].Index = 4;
	Inputs[4].Offset = 0;
	Inputs[4].Format = grlib::Format_RGB32F;
	Inputs[4].Stream = 1;

	Inputs[5].Index = 5;
	Inputs[5].Offset = 12;
	Inputs[5].Format = grlib::Format_RGB32F;
	Inputs[5].Stream = 1;

	Inputs[6].Index = 6;
	Inputs[6].Offset = 0;
	Inputs[6].Format = grlib::Format_RGBA32F;
	Inputs[6].Stream = 2;

	Inputs[7].Index = 7;
	Inputs[7].Offset = 16;
	Inputs[7].Format = grlib::Format_RGBA32F;
	Inputs[7].Stream = 2;

	Inputs[8].Index = 8;
	Inputs[8].Offset = 32;
	Inputs[8].Format = grlib::Format_RGBA32F;
	Inputs[8].Stream = 2;

	Inputs[9].Index = 9;
	Inputs[9].Offset = 48;
	Inputs[9].Format = grlib::Format_RGBA8;
	Inputs[9].Stream = 2;

	VertexFetch.Initialize(Inputs, mm::CountOf(Inputs));
}

void ml::DrVertexFetch::InitializeData_Mpf_Drw_Mdl_NormalMap_Layer()
{
	grlib::VertexFetchInput Inputs[9];

	Inputs[0].Index = 0;
	Inputs[0].Offset = 12;
	Inputs[0].Format = grlib::Format_RG32F;
	Inputs[0].Stream = 0;

	Inputs[1].Index = 1;
	Inputs[1].Offset = 20;
	Inputs[1].Format = grlib::Format_RGB32F;
	Inputs[1].Stream = 0;

	Inputs[2].Index = 2;
	Inputs[2].Offset = 32;
	Inputs[2].Format = grlib::Format_RGBA16SN;
	Inputs[2].Stream = 0;

	Inputs[3].Index = 3;
	Inputs[3].Offset = 40;
	Inputs[3].Format = grlib::Format_RGBA8;
	Inputs[3].Stream = 0;

	Inputs[4].Index = 4;
	Inputs[4].Offset = 0;
	Inputs[4].Format = grlib::Format_RGB32F;
	Inputs[4].Stream = 0;

	Inputs[5].Index = 5;
	Inputs[5].Offset = 0;
	Inputs[5].Format = grlib::Format_RGBA32F;
	Inputs[5].Stream = 1;

	Inputs[6].Index = 6;
	Inputs[6].Offset = 16;
	Inputs[6].Format = grlib::Format_RGBA32F;
	Inputs[6].Stream = 1;

	Inputs[7].Index = 7;
	Inputs[7].Offset = 32;
	Inputs[7].Format = grlib::Format_RGBA32F;
	Inputs[7].Stream = 1;

	Inputs[8].Index = 8;
	Inputs[8].Offset = 48;
	Inputs[8].Format = grlib::Format_RGBA8;
	Inputs[8].Stream = 1;

	VertexFetch.Initialize(Inputs, mm::CountOf(Inputs));
}

void ml::DrVertexFetch::InitializeData_ZBuffInstDith()
{
	grlib::VertexFetchInput Inputs[5];

	Inputs[0].Index = 0;
	Inputs[0].Offset = 0;
	Inputs[0].Format = grlib::Format_RGB32F;
	Inputs[0].Stream = 0;

	Inputs[1].Index = 1;
	Inputs[1].Offset = 0;
	Inputs[1].Format = grlib::Format_RGBA32F;
	Inputs[1].Stream = 1;

	Inputs[2].Index = 2;
	Inputs[2].Offset = 16;
	Inputs[2].Format = grlib::Format_RGBA32F;
	Inputs[2].Stream = 1;

	Inputs[3].Index = 3;
	Inputs[3].Offset = 32;
	Inputs[3].Format = grlib::Format_RGBA32F;
	Inputs[3].Stream = 1;

	Inputs[4].Index = 4;
	Inputs[4].Offset = 48;
	Inputs[4].Format = grlib::Format_R32F;
	Inputs[4].Stream = 1;

	VertexFetch.Initialize(Inputs, mm::CountOf(Inputs));
}

void ml::DrVertexFetch::InitializeData_ZBuffInstDithTex()
{
	grlib::VertexFetchInput Inputs[6];

	Inputs[0].Index = 0;
	Inputs[0].Offset = 0;
	Inputs[0].Format = grlib::Format_RGB32F;
	Inputs[0].Stream = 0;

	Inputs[1].Index = 1;
	Inputs[1].Offset = 12;
	Inputs[1].Format = grlib::Format_RG32F;
	Inputs[1].Stream = 0;

	Inputs[2].Index = 2;
	Inputs[2].Offset = 0;
	Inputs[2].Format = grlib::Format_RGBA32F;
	Inputs[2].Stream = 1;

	Inputs[3].Index = 3;
	Inputs[3].Offset = 16;
	Inputs[3].Format = grlib::Format_RGBA32F;
	Inputs[3].Stream = 1;

	Inputs[4].Index = 4;
	Inputs[4].Offset = 32;
	Inputs[4].Format = grlib::Format_RGBA32F;
	Inputs[4].Stream = 1;

	Inputs[5].Index = 5;
	Inputs[5].Offset = 48;
	Inputs[5].Format = grlib::Format_R32F;
	Inputs[5].Stream = 1;

	VertexFetch.Initialize(Inputs, mm::CountOf(Inputs));
}

void ml::DrVertexFetch::InitializeData_ZBuffInstBillDith()
{
	grlib::VertexFetchInput Inputs[6];

	Inputs[0].Index = 0;
	Inputs[0].Offset = 0;
	Inputs[0].Format = grlib::Format_RGB32F;
	Inputs[0].Stream = 0;

	Inputs[1].Index = 1;
	Inputs[1].Offset = 12;
	Inputs[1].Format = grlib::Format_RG16UI;
	Inputs[1].Stream = 0;

	Inputs[2].Index = 2;
	Inputs[2].Offset = 0;
	Inputs[2].Format = grlib::Format_RGBA32F;
	Inputs[2].Stream = 1;

	Inputs[3].Index = 3;
	Inputs[3].Offset = 16;
	Inputs[3].Format = grlib::Format_RGBA32F;
	Inputs[3].Stream = 1;

	Inputs[4].Index = 4;
	Inputs[4].Offset = 32;
	Inputs[4].Format = grlib::Format_RGBA32F;
	Inputs[4].Stream = 1;

	Inputs[5].Index = 5;
	Inputs[5].Offset = 48;
	Inputs[5].Format = grlib::Format_R32F;
	Inputs[5].Stream = 1;

	VertexFetch.Initialize(Inputs, mm::CountOf(Inputs));
}

void ml::DrVertexFetch::InitializeData_ZBuffInstBillDithTex()
{
	grlib::VertexFetchInput Inputs[7];

	Inputs[0].Index = 0;
	Inputs[0].Offset = 0;
	Inputs[0].Format = grlib::Format_RGB32F;
	Inputs[0].Stream = 0;

	Inputs[1].Index = 1;
	Inputs[1].Offset = 12;
	Inputs[1].Format = grlib::Format_RG16UI;
	Inputs[1].Stream = 0;

	Inputs[2].Index = 2;
	Inputs[2].Offset = 16;
	Inputs[2].Format = grlib::Format_RG32F;
	Inputs[2].Stream = 0;

	Inputs[3].Index = 3;
	Inputs[3].Offset = 0;
	Inputs[3].Format = grlib::Format_RGBA32F;
	Inputs[3].Stream = 1;

	Inputs[4].Index = 4;
	Inputs[4].Offset = 16;
	Inputs[4].Format = grlib::Format_RGBA32F;
	Inputs[4].Stream = 1;

	Inputs[5].Index = 5;
	Inputs[5].Offset = 32;
	Inputs[5].Format = grlib::Format_RGBA32F;
	Inputs[5].Stream = 1;

	Inputs[6].Index = 6;
	Inputs[6].Offset = 52;
	Inputs[6].Format = grlib::Format_R32F;
	Inputs[6].Stream = 1;

	VertexFetch.Initialize(Inputs, mm::CountOf(Inputs));
}

void ml::DrVertexFetch::InitializeData_DebugPosColor()
{
	grlib::VertexFetchInput Inputs[2];

	Inputs[0].Index = 0;
	Inputs[0].Offset = 0;
	Inputs[0].Format = grlib::Format_RGB32F;
	Inputs[0].Stream = 0;

	Inputs[1].Index = 1;
	Inputs[1].Offset = 12;
	Inputs[1].Format = grlib::Format_RGBA8;
	Inputs[1].Stream = 0;

	VertexFetch.Initialize(Inputs, mm::CountOf(Inputs));
}

void ml::DrVertexFetch::InitializeData_XYZW()
{
	grlib::VertexFetchInput Inputs[1];

	Inputs[0].Index = 0;
	Inputs[0].Offset = 0;
	Inputs[0].Format = grlib::Format_RGBA32F;
	Inputs[0].Stream = 0;

	VertexFetch.Initialize(Inputs, mm::CountOf(Inputs));
}

void ml::DrVertexFetch::InitializeData_OutLineObj()
{
	grlib::VertexFetchInput Inputs[3];

	Inputs[0].Index = 0;
	Inputs[0].Offset = 0;
	Inputs[0].Format = grlib::Format_RGB32F;
	Inputs[0].Stream = 0;

	Inputs[1].Index = 1;
	Inputs[1].Offset = 0;
	Inputs[1].Format = grlib::Format_RGBA8SN;
	Inputs[1].Stream = 1;

	Inputs[2].Index = 2;
	Inputs[2].Offset = 4;
	Inputs[2].Format = grlib::Format_RGBA8;
	Inputs[2].Stream = 1;

	VertexFetch.Initialize(Inputs, mm::CountOf(Inputs));
}

void ml::DrVertexFetch::InitializeData_GlassBrObj()
{
	grlib::VertexFetchInput Inputs[2];

	Inputs[0].Index = 0;
	Inputs[0].Offset = 0;
	Inputs[0].Format = grlib::Format_RGBA16I;
	Inputs[0].Stream = 0;

	Inputs[1].Index = 1;
	Inputs[1].Offset = 8;
	Inputs[1].Format = grlib::Format_RGBA8SN;
	Inputs[1].Stream = 0;

	VertexFetch.Initialize(Inputs, mm::CountOf(Inputs));
}

void ml::DrVertexFetch::InitializeData_MofSetObj()
{
	grlib::VertexFetchInput Inputs[2];

	Inputs[0].Index = 0;
	Inputs[0].Offset = 0;
	Inputs[0].Format = grlib::Format_RGBA32F;
	Inputs[0].Stream = 0;

	Inputs[1].Index = 1;
	Inputs[1].Offset = 16;
	Inputs[1].Format = grlib::Format_RGBA32UI;
	Inputs[1].Stream = 0;

	VertexFetch.Initialize(Inputs, mm::CountOf(Inputs));
}

void ml::DrVertexFetch::InitializeData_MeshVtxObj()
{
	grlib::VertexFetchInput Inputs[2];

	Inputs[0].Index = 0;
	Inputs[0].Offset = 0;
	Inputs[0].Format = grlib::Format_RGBA16I;
	Inputs[0].Stream = 0;

	Inputs[1].Index = 1;
	Inputs[1].Offset = 8;
	Inputs[1].Format = grlib::Format_RGBA8SN;
	Inputs[1].Stream = 0;

	VertexFetch.Initialize(Inputs, mm::CountOf(Inputs));
}

void ml::DrVertexFetch::InitializeData_OutMeshVtx()
{
	grlib::VertexFetchInput Inputs[4];

	Inputs[0].Index = 0;
	Inputs[0].Offset = 0;
	Inputs[0].Format = grlib::Format_RG32F;
	Inputs[0].Stream = 0;

	Inputs[1].Index = 1;
	Inputs[1].Offset = 8;
	Inputs[1].Format = grlib::Format_RGBA8;
	Inputs[1].Stream = 0;

	Inputs[2].Index = 2;
	Inputs[2].Offset = 0;
	Inputs[2].Format = grlib::Format_RGB32F;
	Inputs[2].Stream = 1;

	Inputs[3].Index = 3;
	Inputs[3].Offset = 12;
	Inputs[3].Format = grlib::Format_RGBA8;
	Inputs[3].Stream = 1;

	VertexFetch.Initialize(Inputs, mm::CountOf(Inputs));
}

void ml::DrVertexFetch::InitializeData_Mpf_Cull_Fade_Mdl()
{
	grlib::VertexFetchInput Inputs[4];

	Inputs[0].Index = 0;
	Inputs[0].Offset = 0;
	Inputs[0].Format = grlib::Format_RGBA32F;
	Inputs[0].Stream = 0;

	Inputs[1].Index = 1;
	Inputs[1].Offset = 16;
	Inputs[1].Format = grlib::Format_RGBA32F;
	Inputs[1].Stream = 0;

	Inputs[2].Index = 2;
	Inputs[2].Offset = 32;
	Inputs[2].Format = grlib::Format_RGBA32F;
	Inputs[2].Stream = 0;

	Inputs[3].Index = 3;
	Inputs[3].Offset = 48;
	Inputs[3].Format = grlib::Format_RGBA32UI;
	Inputs[3].Stream = 0;

	VertexFetch.Initialize(Inputs, mm::CountOf(Inputs));
}

void ml::DrVertexFetch::InitializeData_Mpf_Pre_Mdl_Layer()
{
	grlib::VertexFetchInput Inputs[4];

	Inputs[0].Index = 0;
	Inputs[0].Offset = 0;
	Inputs[0].Format = grlib::Format_RGB32F;
	Inputs[0].Stream = 1;

	Inputs[1].Index = 1;
	Inputs[1].Offset = 0;
	Inputs[1].Format = grlib::Format_RGBA32F;
	Inputs[1].Stream = 2;

	Inputs[2].Index = 2;
	Inputs[2].Offset = 16;
	Inputs[2].Format = grlib::Format_RGBA32F;
	Inputs[2].Stream = 2;

	Inputs[3].Index = 3;
	Inputs[3].Offset = 32;
	Inputs[3].Format = grlib::Format_RGBA32F;
	Inputs[3].Stream = 2;

	VertexFetch.Initialize(Inputs, mm::CountOf(Inputs));
}

void ml::DrVertexFetch::InitializeData_Mpf_Pre_Dithe_Mdl_Layer()
{
	grlib::VertexFetchInput Inputs[5];

	Inputs[0].Index = 0;
	Inputs[0].Offset = 0;
	Inputs[0].Format = grlib::Format_RGB32F;
	Inputs[0].Stream = 1;

	Inputs[1].Index = 1;
	Inputs[1].Offset = 0;
	Inputs[1].Format = grlib::Format_RGBA32F;
	Inputs[1].Stream = 2;

	Inputs[2].Index = 2;
	Inputs[2].Offset = 16;
	Inputs[2].Format = grlib::Format_RGBA32F;
	Inputs[2].Stream = 2;

	Inputs[3].Index = 3;
	Inputs[3].Offset = 32;
	Inputs[3].Format = grlib::Format_RGBA32F;
	Inputs[3].Stream = 2;

	Inputs[4].Index = 5;
	Inputs[4].Offset = 48;
	Inputs[4].Format = grlib::Format_RGBA8;
	Inputs[4].Stream = 2;

	VertexFetch.Initialize(Inputs, mm::CountOf(Inputs));
}

void ml::DrVertexFetch::InitializeData_WeightVtx()
{
	grlib::VertexFetchInput Inputs[2];

	Inputs[0].Index = 0;
	Inputs[0].Offset = 0;
	Inputs[0].Format = grlib::Format_RGBA16;
	Inputs[0].Stream = 0;

	Inputs[1].Index = 1;
	Inputs[1].Offset = 8;
	Inputs[1].Format = grlib::Format_RGBA8UI;
	Inputs[1].Stream = 0;

	VertexFetch.Initialize(Inputs, mm::CountOf(Inputs));
}

void ml::DrVertexFetch::InitializeData_ShadowFw()
{
	grlib::VertexFetchInput Inputs[4];

	Inputs[0].Index = 0;
	Inputs[0].Offset = 0;
	Inputs[0].Format = grlib::Format_RGB32F;
	Inputs[0].Stream = 0;

	Inputs[1].Index = 1;
	Inputs[1].Offset = 12;
	Inputs[1].Format = grlib::Format_RG32F;
	Inputs[1].Stream = 0;

	Inputs[2].Index = 2;
	Inputs[2].Offset = 20;
	Inputs[2].Format = grlib::Format_RGBA8;
	Inputs[2].Stream = 0;

	Inputs[3].Index = 3;
	Inputs[3].Offset = 24;
	Inputs[3].Format = grlib::Format_RGBA8SN;
	Inputs[3].Stream = 0;

	VertexFetch.Initialize(Inputs, mm::CountOf(Inputs));
}

void ml::DrVertexFetch::InitializeData_DepthCheck()
{
	grlib::VertexFetchInput Inputs[2];

	Inputs[0].Index = 0;
	Inputs[0].Offset = 0;
	Inputs[0].Format = grlib::Format_RGB32F;
	Inputs[0].Stream = 0;

	Inputs[1].Index = 1;
	Inputs[1].Offset = 0;
	Inputs[1].Format = grlib::Format_RGBA32F;
	Inputs[1].Stream = 1;

	VertexFetch.Initialize(Inputs, mm::CountOf(Inputs));
}

void ml::DrVertexFetch::InitializeData_DebTexStm()
{
	grlib::VertexFetchInput Inputs[3];

	Inputs[0].Index = 0;
	Inputs[0].Offset = 0;
	Inputs[0].Format = grlib::Format_RG32F;
	Inputs[0].Stream = 0;

	Inputs[1].Index = 1;
	Inputs[1].Offset = 0;
	Inputs[1].Format = grlib::Format_RGBA32F;
	Inputs[1].Stream = 1;

	Inputs[2].Index = 2;
	Inputs[2].Offset = 16;
	Inputs[2].Format = grlib::Format_RGBA8;
	Inputs[2].Stream = 1;

	VertexFetch.Initialize(Inputs, mm::CountOf(Inputs));
}

void ml::DrVertexFetch::InitializeData_ZBuffFw()
{
	grlib::VertexFetchInput Inputs[4];

	Inputs[0].Index = 0;
	Inputs[0].Offset = 0;
	Inputs[0].Format = grlib::Format_RGB32F;
	Inputs[0].Stream = 0;

	Inputs[1].Index = 1;
	Inputs[1].Offset = 12;
	Inputs[1].Format = grlib::Format_RG32F;
	Inputs[1].Stream = 0;

	Inputs[2].Index = 2;
	Inputs[2].Offset = 20;
	Inputs[2].Format = grlib::Format_RGBA8;
	Inputs[2].Stream = 0;

	Inputs[3].Index = 3;
	Inputs[3].Offset = 24;
	Inputs[3].Format = grlib::Format_RGBA8SN;
	Inputs[3].Stream = 0;

	VertexFetch.Initialize(Inputs, mm::CountOf(Inputs));
}

void ml::DrVertexFetch::InitializeData_ZBuffFwAL()
{
	grlib::VertexFetchInput Inputs[5];

	Inputs[0].Index = 0;
	Inputs[0].Offset = 0;
	Inputs[0].Format = grlib::Format_RGB32F;
	Inputs[0].Stream = 0;

	Inputs[1].Index = 1;
	Inputs[1].Offset = 12;
	Inputs[1].Format = grlib::Format_RG32F;
	Inputs[1].Stream = 0;

	Inputs[2].Index = 2;
	Inputs[2].Offset = 20;
	Inputs[2].Format = grlib::Format_RGBA8;
	Inputs[2].Stream = 0;

	Inputs[3].Index = 3;
	Inputs[3].Offset = 24;
	Inputs[3].Format = grlib::Format_RGBA8SN;
	Inputs[3].Stream = 0;

	Inputs[4].Index = 4;
	Inputs[4].Offset = 0;
	Inputs[4].Format = grlib::Format_R32F;
	Inputs[4].Stream = 1;

	VertexFetch.Initialize(Inputs, mm::CountOf(Inputs));
}

void ml::DrVertexFetch::InitializeData_MofZBuffObj()
{
	grlib::VertexFetchInput Inputs[1];

	Inputs[0].Index = 0;
	Inputs[0].Offset = 0;
	Inputs[0].Format = grlib::Format_RGB32F;
	Inputs[0].Stream = 2;

	VertexFetch.Initialize(Inputs, mm::CountOf(Inputs));
}

void ml::DrVertexFetch::InitializeData_MofZBuffObjTex()
{
	grlib::VertexFetchInput Inputs[2];

	Inputs[0].Index = 0;
	Inputs[0].Offset = 0;
	Inputs[0].Format = grlib::Format_RGB32F;
	Inputs[0].Stream = 2;

	Inputs[1].Index = 1;
	Inputs[1].Offset = 0;
	Inputs[1].Format = grlib::Format_RG32F;
	Inputs[1].Stream = 0;

	VertexFetch.Initialize(Inputs, mm::CountOf(Inputs));
}

void ml::DrVertexFetch::InitializeData_MofZBuffMot()
{
	grlib::VertexFetchInput Inputs[2];

	Inputs[0].Index = 0;
	Inputs[0].Offset = 0;
	Inputs[0].Format = grlib::Format_RGB32F;
	Inputs[0].Stream = 2;

	Inputs[1].Index = 1;
	Inputs[1].Offset = 0;
	Inputs[1].Format = grlib::Format_RG16UI;
	Inputs[1].Stream = 0;

	VertexFetch.Initialize(Inputs, mm::CountOf(Inputs));
}

void ml::DrVertexFetch::InitializeData_MofZBuffMotTex()
{
	grlib::VertexFetchInput Inputs[3];

	Inputs[0].Index = 0;
	Inputs[0].Offset = 0;
	Inputs[0].Format = grlib::Format_RGB32F;
	Inputs[0].Stream = 2;

	Inputs[1].Index = 1;
	Inputs[1].Offset = 0;
	Inputs[1].Format = grlib::Format_RG16UI;
	Inputs[1].Stream = 0;

	Inputs[2].Index = 2;
	Inputs[2].Offset = 4;
	Inputs[2].Format = grlib::Format_RG32F;
	Inputs[2].Stream = 0;

	VertexFetch.Initialize(Inputs, mm::CountOf(Inputs));
}

void ml::DrVertexFetch::InitializeData_MofZBuffObjAL()
{
	grlib::VertexFetchInput Inputs[2];

	Inputs[0].Index = 0;
	Inputs[0].Offset = 0;
	Inputs[0].Format = grlib::Format_RGB32F;
	Inputs[0].Stream = 2;

	Inputs[1].Index = 1;
	Inputs[1].Offset = 0;
	Inputs[1].Format = grlib::Format_R32F;
	Inputs[1].Stream = 1;

	VertexFetch.Initialize(Inputs, mm::CountOf(Inputs));
}

void ml::DrVertexFetch::InitializeData_MofZBuffObjTexAL()
{
	grlib::VertexFetchInput Inputs[3];

	Inputs[0].Index = 0;
	Inputs[0].Offset = 0;
	Inputs[0].Format = grlib::Format_RGB32F;
	Inputs[0].Stream = 2;

	Inputs[1].Index = 1;
	Inputs[1].Offset = 0;
	Inputs[1].Format = grlib::Format_RG32F;
	Inputs[1].Stream = 0;

	Inputs[2].Index = 2;
	Inputs[2].Offset = 0;
	Inputs[2].Format = grlib::Format_R32F;
	Inputs[2].Stream = 1;

	VertexFetch.Initialize(Inputs, mm::CountOf(Inputs));
}

void ml::DrVertexFetch::InitializeData_MofZBuffMotAL()
{
	grlib::VertexFetchInput Inputs[3];

	Inputs[0].Index = 0;
	Inputs[0].Offset = 0;
	Inputs[0].Format = grlib::Format_RGB32F;
	Inputs[0].Stream = 2;

	Inputs[1].Index = 1;
	Inputs[1].Offset = 0;
	Inputs[1].Format = grlib::Format_RG16UI;
	Inputs[1].Stream = 0;

	Inputs[2].Index = 2;
	Inputs[2].Offset = 0;
	Inputs[2].Format = grlib::Format_R32F;
	Inputs[2].Stream = 1;

	VertexFetch.Initialize(Inputs, mm::CountOf(Inputs));
}

void ml::DrVertexFetch::InitializeData_MofZBuffMotTexAL()
{
	grlib::VertexFetchInput Inputs[4];

	Inputs[0].Index = 0;
	Inputs[0].Offset = 0;
	Inputs[0].Format = grlib::Format_RGB32F;
	Inputs[0].Stream = 2;

	Inputs[1].Index = 1;
	Inputs[1].Offset = 0;
	Inputs[1].Format = grlib::Format_RG16UI;
	Inputs[1].Stream = 0;

	Inputs[2].Index = 2;
	Inputs[2].Offset = 4;
	Inputs[2].Format = grlib::Format_RG32F;
	Inputs[2].Stream = 0;

	Inputs[3].Index = 3;
	Inputs[3].Offset = 0;
	Inputs[3].Format = grlib::Format_R32F;
	Inputs[3].Stream = 1;

	VertexFetch.Initialize(Inputs, mm::CountOf(Inputs));
}

void ml::DrVertexFetch::InitializeData_MofShadowObj()
{
	grlib::VertexFetchInput Inputs[1];

	Inputs[0].Index = 0;
	Inputs[0].Offset = 0;
	Inputs[0].Format = grlib::Format_RGB32F;
	Inputs[0].Stream = 2;

	VertexFetch.Initialize(Inputs, mm::CountOf(Inputs));
}

void ml::DrVertexFetch::InitializeData_MofShadowObjTex()
{
	grlib::VertexFetchInput Inputs[2];

	Inputs[0].Index = 0;
	Inputs[0].Offset = 0;
	Inputs[0].Format = grlib::Format_RGB32F;
	Inputs[0].Stream = 2;

	Inputs[1].Index = 1;
	Inputs[1].Offset = 0;
	Inputs[1].Format = grlib::Format_RG32F;
	Inputs[1].Stream = 0;

	VertexFetch.Initialize(Inputs, mm::CountOf(Inputs));
}

void ml::DrVertexFetch::InitializeData_MofShadowMot()
{
	grlib::VertexFetchInput Inputs[2];

	Inputs[0].Index = 0;
	Inputs[0].Offset = 0;
	Inputs[0].Format = grlib::Format_RGB32F;
	Inputs[0].Stream = 2;

	Inputs[1].Index = 1;
	Inputs[1].Offset = 0;
	Inputs[1].Format = grlib::Format_RG16UI;
	Inputs[1].Stream = 0;

	VertexFetch.Initialize(Inputs, mm::CountOf(Inputs));
}

void ml::DrVertexFetch::InitializeData_MofShadowMotTex()
{
	grlib::VertexFetchInput Inputs[3];

	Inputs[0].Index = 0;
	Inputs[0].Offset = 0;
	Inputs[0].Format = grlib::Format_RGB32F;
	Inputs[0].Stream = 2;

	Inputs[1].Index = 1;
	Inputs[1].Offset = 0;
	Inputs[1].Format = grlib::Format_RG16UI;
	Inputs[1].Stream = 0;

	Inputs[2].Index = 2;
	Inputs[2].Offset = 4;
	Inputs[2].Format = grlib::Format_RG32F;
	Inputs[2].Stream = 0;

	VertexFetch.Initialize(Inputs, mm::CountOf(Inputs));
}

void ml::DrVertexFetch::InitializeData_MeshVtxAdd()
{
	grlib::VertexFetchInput Inputs[3];

	Inputs[0].Index = 0;
	Inputs[0].Offset = 0;
	Inputs[0].Format = grlib::Format_RGB32F;
	Inputs[0].Stream = 0;

	Inputs[1].Index = 1;
	Inputs[1].Offset = 12;
	Inputs[1].Format = grlib::Format_RGBA8;
	Inputs[1].Stream = 0;

	Inputs[2].Index = 2;
	Inputs[2].Offset = 16;
	Inputs[2].Format = grlib::Format_RGBA32F;
	Inputs[2].Stream = 0;

	VertexFetch.Initialize(Inputs, mm::CountOf(Inputs));
}
