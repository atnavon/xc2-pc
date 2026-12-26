using ShaderTranslator.IntermediateRepresentation;
using System.Collections.Generic;

using static ShaderTranslator.IntermediateRepresentation.OperandHelper;

namespace ShaderTranslator.Translation.Transforms
{
    class NvnCBufferEliminationPass : ITransformPass
    {
        public static bool IsEnabled(IGpuAccessor gpuAccessor, ShaderStage stage, FeatureFlags usedFeatures)
        {
            return true;
        }

        public static LinkedListNode<INode> RunPass(TransformContext context, LinkedListNode<INode> node)
        {
            bool canReadDrawParameters = context.Stage == ShaderStage.Vertex;
            INode instruction = node.Value;

            for (int srcIndex = 0; srcIndex < instruction.SourcesCount; srcIndex++)
            {
                Operand source = instruction.GetSource(srcIndex);

                if (source.Type != OperandType.ConstantBuffer || source.GetCbufSlot() != 0)
                {
                    continue;
                }

                IoVariable input = canReadDrawParameters ? GetDrawParameter(source.GetCbufOffset()) : IoVariable.Invalid;

                if (input == IoVariable.Invalid)
                {
                    instruction.SetSource(srcIndex, Const(0));
                    continue;
                }

                Operand value = Local();
                Operation load = new(Instruction.Load, StorageKind.Input, value, Const((int)input));

                if (instruction is PhiNode phi)
                {
                    phi.GetBlock(srcIndex).Append(load);
                }
                else
                {
                    node.List.AddBefore(node, load);
                }

                instruction.SetSource(srcIndex, value);
            }

            return node;
        }

        private static IoVariable GetDrawParameter(int wordOffset)
        {
            return wordOffset switch
            {
                Constants.NvnBaseVertexByteOffset / 4 => IoVariable.BaseVertex,
                Constants.NvnBaseInstanceByteOffset / 4 => IoVariable.BaseInstance,
                Constants.NvnDrawIndexByteOffset / 4 => IoVariable.DrawIndex,
                _ => IoVariable.Invalid,
            };
        }
    }
}
