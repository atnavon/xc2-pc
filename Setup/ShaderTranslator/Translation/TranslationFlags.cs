using System;

namespace ShaderTranslator.Translation
{
    [Flags]
    public enum TranslationFlags
    {
        None = 0,

        ForceLateDepthTest = 1 << 4,
    }
}
