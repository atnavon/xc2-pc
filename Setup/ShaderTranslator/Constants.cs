namespace ShaderTranslator
{
    static class Constants
    {
        public const int InputPrimitiveVertexCount = 1;

        public const int MaxAttributes = 16;
        public const int AllAttributesMask = (int)(uint.MaxValue >> (32 - MaxAttributes));

        public const int ImmediateConstantBufferSlot = 1;

        public const int NvnBaseVertexByteOffset = 0x640;
        public const int NvnBaseInstanceByteOffset = 0x644;
        public const int NvnDrawIndexByteOffset = 0x648;
    }
}
