using System;

namespace ShaderTranslator.StructuredIr
{
    [Flags]
    enum HelperFunctionsMask
    {
        SwizzleAdd = 1 << 10,
        FSI = 1 << 11,
    }
}
