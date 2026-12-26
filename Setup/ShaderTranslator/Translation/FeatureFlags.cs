using System;

namespace ShaderTranslator.Translation
{
    [Flags]
    public enum FeatureFlags
    {
        None = 0,

        Shuffle = 1 << 6,
        LocalMemory = 1 << 10,
        SharedMemory = 1 << 11,
    }
}
