using ShaderTranslator.Decoders;
using ShaderTranslator.Translation;

namespace ShaderTranslator.Instructions
{
    static partial class InstEmit
    {
        public static void Nop(EmitterContext context)
        {
            context.GetOp<InstNop>();
        }
    }
}
