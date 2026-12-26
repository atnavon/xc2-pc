#pragma once

#include "ml.h"

#include "grlib/Shader.h"

MM_NAMESPACE(ml)

class DrShdModelShader : public grlib::Shader
{
public:
	virtual ~DrShdModelShader() override;
	void CreateVertexFetch(uint32 InInputCount, const ml::bin::DrMdoFetchInput* InBinInputs);
	void ReleaseVertexFetch();
	ml::DrShdVertexFetch* GetVertexFetch();

private:
	ml::DrShdVertexFetch* VertexFetch = nullptr;
};

MM_NAMESPACE_END()
