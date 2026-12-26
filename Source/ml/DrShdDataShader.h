#pragma once

#include "ml.h"

#include "grlib/Shader.h"

MM_NAMESPACE(ml)

class DrShdDataShader : public grlib::Shader
{
public:
	void BindShader(uint32 InFetchIndex);
	void BindShader(ml::DrVertexFetch& InFetchIndex);
	void SetVertexFetch(uint32 InIndex, ml::DrVertexFetch* InVertexFetch);

private:
	ml::DrVertexFetch* VertexFetches[2] = {};
};

MM_NAMESPACE_END()
