#include "ResDynamics.h"

#include "mm/BinaryImporter.h"

skd::ResDynamics* skd::ResDynamics::Import(const void* InBinData)
{
	return mm::BinaryImporter::Import<skd::ResDynamics>(InBinData, 'YDKS', 2);
}

skd::ResDynamics::ResDynamics(mm::BinarySerialize)
{
}

skd::ResDynamics::~ResDynamics()
{
}

const skd::ResCollisionArray* skd::ResDynamics::GetCollisionArray() const
{
	return CollisionArray;
}

const skd::ResSolverArray* skd::ResDynamics::GetSolverArray() const
{
	return SolverArray;
}
