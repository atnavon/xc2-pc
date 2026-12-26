#include "DrShdModelShader.h"

#include "DrManager.h"
#include "DrShdManager.h"
#include "DrShdVertexFetchManager.h"

ml::DrShdModelShader::~DrShdModelShader()
{
	ReleaseVertexFetch();
}

void ml::DrShdModelShader::CreateVertexFetch(uint32 InInputCount, const ml::bin::DrMdoFetchInput* InBinInputs)
{
	ReleaseVertexFetch();

	VertexFetch = ml::DrManager::Get().GetShaderManager().GetVertexFetchManager().CreateVertexFetch(InInputCount, InBinInputs);
}

void ml::DrShdModelShader::ReleaseVertexFetch()
{
	if (VertexFetch)
	{
		ml::DrManager::Get().GetShaderManager().GetVertexFetchManager().ReleaseVertexFetch(VertexFetch);
		VertexFetch = nullptr;
	}
}

ml::DrShdVertexFetch* ml::DrShdModelShader::GetVertexFetch()
{
	return VertexFetch;
}
