using ShaderTranslator.IntermediateRepresentation;
using System.Collections.Generic;

namespace ShaderTranslator.Translation.Optimizations
{
    static class ImmediateCBufferReplacement
    {
        public static void RunPass(BasicBlock block, int[] immediateConstants)
        {
            for (LinkedListNode<INode> node = block.Operations.First; node != null; node = node.Next)
            {
                if (!(node.Value is Operation operation))
                {
                    continue;
                }

                for (int i = 0; i < operation.SourcesCount; ++i)
                {
                    var source = operation.GetSource(i);

                    if (source.Type == OperandType.ConstantBuffer && source.GetCbufSlot() == Constants.ImmediateConstantBufferSlot)
                    {
                        int offset = source.GetCbufOffset();
                        int value = offset < immediateConstants.Length ? immediateConstants[offset] : 0;

                        operation.SetSource(i, new Operand(OperandType.Constant, value));
                    }
                }
            }
        }
    }
}
