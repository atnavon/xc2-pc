#pragma once

#include "ml.h"

MM_NAMESPACE(ml)

class DrMdoOccMatrixManager : public mm::NoCopy
{
public:
	explicit DrMdoOccMatrixManager(ml::DrManager* InDrawManager, uint32 InMatrixMax);
	~DrMdoOccMatrixManager();
	void BeginUpdate();
	void EndUpdate();
	mm::Mat44* AllocMatrix();
	const mm::Mat44* GetMatrix(uint32 InIndex) const;
	uint32 GetMatrixCount() const;

private:
	ml::DrManager* DrawManager = nullptr;
	uint32 MatrixCount = 0;
	uint32 MatrixMax = 0;
	mm::Mat44* Matrices = nullptr;
	void* WorkBuffer = nullptr;
};

MM_NAMESPACE_END()
