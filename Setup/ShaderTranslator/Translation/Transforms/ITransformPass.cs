using ShaderTranslator.IntermediateRepresentation;
using System.Collections.Generic;

namespace ShaderTranslator.Translation.Transforms
{
    interface ITransformPass
    {
        abstract static bool IsEnabled(IGpuAccessor gpuAccessor, ShaderStage stage, FeatureFlags usedFeatures);
        abstract static LinkedListNode<INode> RunPass(TransformContext context, LinkedListNode<INode> node);
    }
}
