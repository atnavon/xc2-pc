#pragma once

#include "layer.h"

#include "ObjMesh.h"

MM_NAMESPACE(layer)

class ObjDraw : public layer::ObjMesh
{
public:
	ObjDraw();
	virtual ~ObjDraw() override;
	void RenderMesh(grlib::Buffer2* InUniformBlock, const layer::bin::DefMesh* InBinMesh);
	void Render_Quad(grlib::Buffer2* InUniformBlock, const layer::bin::DefDraw* InBinDraw);
	void Render_QuadTex(grlib::Buffer2* InUniformBlock, const layer::bin::DefDraw* InBinDraw);
	void Render_Mesh(grlib::Buffer2* InUniformBlock, const layer::bin::DefDraw* InBinDraw);
	void Render_MeshTex(grlib::Buffer2* InUniformBlock, const layer::bin::DefDraw* InBinDraw);
	void Render_Win(grlib::Buffer2* InUniformBlock, const layer::bin::DefDraw* InBinDraw);
	void Render_Icon(grlib::Buffer2* InUniformBlock, const layer::bin::DefDraw* InBinDraw);
	void Render_Number(grlib::Buffer2* InUniformBlock, const layer::bin::DefDraw* InBinDraw);
	void Render_HDR(grlib::Buffer2* InUniformBlock, const layer::bin::DefDraw* InBinDraw);

protected:
};

MM_NAMESPACE_END()
