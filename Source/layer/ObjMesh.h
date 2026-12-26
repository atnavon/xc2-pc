#pragma once

#include "layer.h"

#include "ObjPlace.h"

MM_NAMESPACE(layer)

struct MeshUniformUpdateParams
{
	bool* bPartDispPtr;
	const layer::bin::DefMesh* BinMesh;
	const layer::Matrix* Matrix;
	const layer::Color* Color;
	const layer::Node* Node;
};

class ObjMesh : public layer::ObjPlace
{
public:
	ObjMesh();
	virtual ~ObjMesh() override;
	void UpdateUniformWin(grlib::BufferWriter& InWriter, const layer::MeshUniformUpdateParams& InUpdateParams);
	void UpdateUniformWinHor(grlib::BufferWriter& InWriter, const layer::MeshUniformUpdateParams& InUpdateParams, bool bInStretch);
	void UpdateUniformWinVert(grlib::BufferWriter& InWriter, const layer::MeshUniformUpdateParams& InUpdateParams, bool bInStretch);
	void UpdateUniformWinFrame(grlib::BufferWriter& InWriter, const layer::MeshUniformUpdateParams& InUpdateParams, bool bInStretch);
	void UpdateMeshUniformBlock(grlib::Buffer2* InUniformBlock, const layer::MeshUniformUpdateParams& InUpdateParams);
	void UpdateUniform_Def(grlib::BufferWriter& InWriter, const layer::MeshUniformUpdateParams& InUpdateParams);
	void UpdateUniform_Win(grlib::BufferWriter& InWriter, const layer::MeshUniformUpdateParams& InUpdateParams);
	void UpdateUniform_WinHor(grlib::BufferWriter& InWriter, const layer::MeshUniformUpdateParams& InUpdateParams);
	void UpdateUniform_WinVert(grlib::BufferWriter& InWriter, const layer::MeshUniformUpdateParams& InUpdateParams);
	void UpdateUniform_Icon(grlib::BufferWriter& InWriter, const layer::MeshUniformUpdateParams& InUpdateParams);
	void UpdateUniform_Number(grlib::BufferWriter& InWriter, const layer::MeshUniformUpdateParams& InUpdateParams);
	void UpdateUniform_NoImage(grlib::BufferWriter& InWriter, const layer::MeshUniformUpdateParams& InUpdateParams);
	void UpdateUniform_WinFrame(grlib::BufferWriter& InWriter, const layer::MeshUniformUpdateParams& InUpdateParams);
	void UpdateUniform_WinFrameStretch(grlib::BufferWriter& InWriter, const layer::MeshUniformUpdateParams& InUpdateParams);
	void UpdateUniform_WinHorStretch(grlib::BufferWriter& InWriter, const layer::MeshUniformUpdateParams& InUpdateParams);
	void UpdateUniform_WinVertStretch(grlib::BufferWriter& InWriter, const layer::MeshUniformUpdateParams& InUpdateParams);
	void UpdateUniform_HDR(grlib::BufferWriter& InWriter, const layer::MeshUniformUpdateParams& InUpdateParams);

protected:
};

MM_NAMESPACE_END()
