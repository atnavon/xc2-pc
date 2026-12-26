namespace ShaderTranslator.Translation
{
    readonly struct TransformFeedbackOutput
    {
        public readonly bool Valid;
        public readonly int Offset;
        public readonly int Stride;

        public TransformFeedbackOutput(int offset, int stride)
        {
            Valid = true;
            Offset = offset;
            Stride = stride;
        }
    }
}
