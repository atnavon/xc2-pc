using ShaderTranslator.IntermediateRepresentation;

namespace ShaderTranslator.Translation
{
    readonly ref struct TransformContext
    {
        public readonly HelperFunctionManager Hfm;
        public readonly BasicBlock[] Blocks;
        public readonly ResourceManager ResourceManager;
        public readonly IGpuAccessor GpuAccessor;
        public readonly ShaderStage Stage;
        public readonly FeatureFlags UsedFeatures;
        public readonly int[] ImmediateConstants;

        public TransformContext(
            HelperFunctionManager hfm,
            BasicBlock[] blocks,
            ResourceManager resourceManager,
            IGpuAccessor gpuAccessor,
            ShaderStage stage,
            FeatureFlags usedFeatures,
            int[] immediateConstants)
        {
            Hfm = hfm;
            Blocks = blocks;
            ResourceManager = resourceManager;
            GpuAccessor = gpuAccessor;
            Stage = stage;
            UsedFeatures = usedFeatures;
            ImmediateConstants = immediateConstants;
        }
    }
}
