#include "DrMdoOccMatrixManager.h"

#include "DrManager.h"

#include "mm/PackedBufferBuilder.h"

ml::DrMdoOccMatrixManager::DrMdoOccMatrixManager(ml::DrManager* InDrawManager, uint32 InMatrixMax)
{
	DrawManager = InDrawManager;
	MatrixMax = InMatrixMax;

	mm::PackedBufferBuilder Builder;

	Builder.Reserve<mm::Mat44>(InMatrixMax);

	WorkBuffer = Builder.Allocate(MM_TAG_ALLOC(InDrawManager->GetWorkMem()));

	Matrices = Builder.AddMany<mm::Mat44>(InMatrixMax);
}

ml::DrMdoOccMatrixManager::~DrMdoOccMatrixManager()
{
	mm::Free(DrawManager->GetWorkMem(), WorkBuffer);
}

void ml::DrMdoOccMatrixManager::BeginUpdate()
{
	MatrixCount = 0;
}

void ml::DrMdoOccMatrixManager::EndUpdate()
{
}

mm::Mat44* ml::DrMdoOccMatrixManager::AllocMatrix()
{
	if (MatrixCount >= MatrixMax)
	{
		return nullptr;
	}

	return &Matrices[MatrixCount++];
}

const mm::Mat44* ml::DrMdoOccMatrixManager::GetMatrix(uint32 InIndex) const
{
	MM_ASSERT(InIndex < MatrixCount);

	return &Matrices[InIndex];
}

uint32 ml::DrMdoOccMatrixManager::GetMatrixCount() const
{
	return MatrixCount;
}
