#include "ResAsmStateArray.h"

#include "mm/BinaryImporter.h"

anm::ResAsmStateArray* anm::ResAsmStateArray::Import(const void* InBinData)
{
	return mm::BinaryImporter::Import<anm::ResAsmStateArray>(InBinData, 'BMSA', 7);
}

anm::ResAsmStateArray::ResAsmStateArray(mm::BinarySerialize)
{
}

const mm::BinaryArray<const char*>& anm::ResAsmStateArray::GetPackFilePaths() const
{
	return PackFilePaths;
}

const mm::BinaryArray<anm::ResAsmState*>& anm::ResAsmStateArray::GetStates() const
{
	return States;
}

const mm::BinaryArray<anm::ResAsmVariable>& anm::ResAsmStateArray::GetVariables() const
{
	return Variables;
}

const mm::BinaryArray<anm::ResAsmAppendix>& anm::ResAsmStateArray::GetAppendices() const
{
	return Appendices;
}

const char* anm::ResAsmStateArray::GetRetargetSkeletonFileName() const
{
	return RetargetSkeletonFileName;
}
