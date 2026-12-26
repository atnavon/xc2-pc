using System;

namespace ShaderTranslator
{
    [Flags]
    public enum TextureUsageFlags
    {
        None = 0,
        ImageStore = 1 << 2,
        ImageCoherent = 1 << 3,

        ImageAliased = 1 << 4,
    }
}
