#include "SoundResSource.h"

#include "mm/BinaryImporter.h"

fw::SoundResSource* fw::SoundResSource::Import(const void* InBinData)
{
	return mm::BinaryImporter::Import<fw::SoundResSource>(InBinData, 'BSDS', 2);
}

fw::SoundResSource::SoundResSource(mm::BinarySerialize)
{
}

fw::SoundResSource::~SoundResSource()
{
}

const mm::BinaryArray<fw::SoundResSourceSimple>& fw::SoundResSource::GetSimpleSources() const
{
	return SimpleSources;
}

const mm::BinaryArray<fw::SoundResSourceComplex>& fw::SoundResSource::GetComplexSources() const
{
	return ComplexSources;
}
