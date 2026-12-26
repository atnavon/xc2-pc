using ShaderTranslator.Translation;

namespace ShaderTranslator.StructuredIr
{
    readonly struct MemoryDefinition
    {
        public AggregateType Type { get; }
        public int ArrayLength { get; }

        public MemoryDefinition(AggregateType type, int arrayLength = 1)
        {
            Type = type;
            ArrayLength = arrayLength;
        }
    }
}
