#include "DrShdDataShader.h"

#include "DrVertexFetch.h"

void ml::DrShdDataShader::BindShader(uint32 InFetchIndex)
{
	VertexFetches[InFetchIndex]->Bind();

	BindProgram();
}

void ml::DrShdDataShader::BindShader(ml::DrVertexFetch& InFetchIndex)
{
	InFetchIndex.Bind();

	BindProgram();
}

void ml::DrShdDataShader::SetVertexFetch(uint32 InIndex, ml::DrVertexFetch* InVertexFetch)
{
	VertexFetches[InIndex] = InVertexFetch;
}
