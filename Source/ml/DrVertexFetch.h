#pragma once

#include "ml.h"

#include "grlib/VertexFetch.h"

MM_NAMESPACE(ml)

class DrVertexFetch : public mm::NoCopy
{
public:
	~DrVertexFetch();
	void InitializeModel(uint32 InInputCount, const ml::bin::DrMdoFetchInput* InBinInputs);
	void InitializeLight();
	void InitializeData(ml::DrShdDataFetchType InType);
	void Finalize();
	void Bind();
	void InitializeData_Texture2D();
	void InitializeData_PositionOnly();
	void InitializeData_SkinWeightCalc();
	void InitializeData_ZBuffObj();
	void InitializeData_ZBuffObjTex();
	void InitializeData_ZBuffMot();
	void InitializeData_ZBuffMotTex();
	void InitializeData_ZBuffInst();
	void InitializeData_ZBuffInstTex();
	void InitializeData_ZBuffObjAL();
	void InitializeData_ZBuffObjTexAL();
	void InitializeData_ZBuffMotAL();
	void InitializeData_ZBuffMotTexAL();
	void InitializeData_ShadowObj();
	void InitializeData_ShadowObjTex();
	void InitializeData_ShadowMot();
	void InitializeData_ShadowMotTex();
	void InitializeData_ShadowMotInst();
	void InitializeData_ShadowMotInstTex();
	void InitializeData_Mpf_Stm_Bill();
	void InitializeData_Mpf_Stm_Bill_Wind();
	void InitializeData_Mpf_Stm_Mdl_Wind();
	void InitializeData_Mpf_Stm_Mdl_Wind_NoNom();
	void InitializeData_Mpf_Stm_Mdl_NormalMap_Wind();
	void InitializeData_Mpf_Stm_Mdl_NormalMap_Wind_VNom();
	void InitializeData_Mpf_Pre_Bill();
	void InitializeData_Mpf_Pre_Bill_Nuki();
	void InitializeData_Mpf_Pre_Bill_Nuki_Layer();
	void InitializeData_Mpf_Pre_Mdl();
	void InitializeData_Mpf_Pre_Mdl_Nuki();
	void InitializeData_Mpf_Pre_Mdl_Nuki_Layer();
	void InitializeData_Mpf_Pre_Mdl_Def();
	void InitializeData_Mpf_Pre_Mdl_Def_Nuki();
	void InitializeData_Mpf_Pre_Mdl_Def_Nuki_Layer();
	void InitializeData_Mpf_Pre_Dithe_Bill();
	void InitializeData_Mpf_Pre_Dithe_Bill_Nuki();
	void InitializeData_Mpf_Pre_Dithe_Bill_Nuki_Layer();
	void InitializeData_Mpf_Pre_Dithe_Mdl();
	void InitializeData_Mpf_Pre_Dithe_Mdl_Nuki();
	void InitializeData_Mpf_Pre_Dithe_Mdl_Nuki_Layer();
	void InitializeData_Mpf_Pre_Dithe_Mdl_Def();
	void InitializeData_Mpf_Pre_Dithe_Mdl_Def_Nuki();
	void InitializeData_Mpf_Pre_Dithe_Mdl_Def_Nuki_Layer();
	void InitializeData_Mpf_Drw_Bill();
	void InitializeData_Mpf_Drw_Bill_Layer();
	void InitializeData_Mpf_Drw_Mdl();
	void InitializeData_Mpf_Drw_Mdl_Layer();
	void InitializeData_Mpf_Drw_Mdl_NoNom();
	void InitializeData_Mpf_Drw_Mdl_NoNom_Layer();
	void InitializeData_Mpf_Drw_Mdl_Def();
	void InitializeData_Mpf_Drw_Mdl_Def_Layer();
	void InitializeData_Mpf_Drw_Mdl_Def_NoNom();
	void InitializeData_Mpf_Drw_Mdl_Def_NoNom_Layer();
	void InitializeData_Mpf_Drw_Mdl_NormalMap();
	void InitializeData_Mpf_Drw_Mdl_NormalMap_Wind();
	void InitializeData_Mpf_Drw_Mdl_NormalMap_Wind_Layer();
	void InitializeData_Mpf_Drw_Mdl_NormalMap_Wind_VNom();
	void InitializeData_Mpf_Drw_Mdl_NormalMap_Layer();
	void InitializeData_ZBuffInstDith();
	void InitializeData_ZBuffInstDithTex();
	void InitializeData_ZBuffInstBillDith();
	void InitializeData_ZBuffInstBillDithTex();
	void InitializeData_DebugPosColor();
	void InitializeData_XYZW();
	void InitializeData_OutLineObj();
	void InitializeData_GlassBrObj();
	void InitializeData_MofSetObj();
	void InitializeData_MeshVtxObj();
	void InitializeData_OutMeshVtx();
	void InitializeData_Mpf_Cull_Fade_Mdl();
	void InitializeData_Mpf_Pre_Mdl_Layer();
	void InitializeData_Mpf_Pre_Dithe_Mdl_Layer();
	void InitializeData_WeightVtx();
	void InitializeData_ShadowFw();
	void InitializeData_DepthCheck();
	void InitializeData_DebTexStm();
	void InitializeData_ZBuffFw();
	void InitializeData_ZBuffFwAL();
	void InitializeData_MofZBuffObj();
	void InitializeData_MofZBuffObjTex();
	void InitializeData_MofZBuffMot();
	void InitializeData_MofZBuffMotTex();
	void InitializeData_MofZBuffObjAL();
	void InitializeData_MofZBuffObjTexAL();
	void InitializeData_MofZBuffMotAL();
	void InitializeData_MofZBuffMotTexAL();
	void InitializeData_MofShadowObj();
	void InitializeData_MofShadowObjTex();
	void InitializeData_MofShadowMot();
	void InitializeData_MofShadowMotTex();
	void InitializeData_MeshVtxAdd();

private:
	grlib::VertexFetch VertexFetch;
};

MM_NAMESPACE_END()
