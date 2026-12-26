using ShaderTranslator.IntermediateRepresentation;

namespace ShaderTranslator.StructuredIr
{
    class AstTextureOperation : AstOperation
    {
        public SamplerType Type { get; }
        public TextureFormat Format { get; }
        public TextureFlags Flags { get; }

        public int Set { get; }
        public int Binding { get; }
        public AstTextureOperation(
            Instruction inst,
            SamplerType type,
            TextureFormat format,
            TextureFlags flags,
            int set,
            int binding,
            int index,
            params IAstNode[] sources) : base(inst, StorageKind.None, index, sources, sources.Length)
        {
            Type = type;
            Format = format;
            Flags = flags;
            Set = set;
            Binding = binding;
        }

        public SetBindingPair GetTextureSetAndBinding()
        {
            return new SetBindingPair(Set, Binding);
        }
    }
}
