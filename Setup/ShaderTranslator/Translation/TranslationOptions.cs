namespace ShaderTranslator.Translation
{
    public readonly struct TranslationOptions
    {
        public TranslationFlags Flags { get; }

        public TranslationOptions(TranslationFlags flags)
        {
            Flags = flags;
        }
    }
}
