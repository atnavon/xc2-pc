using ShaderTranslator.CodeGen;
using ShaderTranslator.CodeGen.Spirv;
using ShaderTranslator.Decoders;
using ShaderTranslator.IntermediateRepresentation;
using ShaderTranslator.StructuredIr;
using ShaderTranslator.Translation.Optimizations;
using ShaderTranslator.Translation.Transforms;
using System;
using System.Collections.Generic;
using System.Numerics;
using static ShaderTranslator.Translation.Translator;

namespace ShaderTranslator.Translation
{
    public class TranslatorContext
    {
        private readonly DecodedProgram _program;
        private readonly int _localMemorySize;
        private readonly bool _earlyFragmentTests;

        internal AttributeUsage AttributeUsage => _program.AttributeUsage;

        internal ShaderDefinitions Definitions { get; }

        public ShaderStage Stage => Definitions.Stage;

        internal IGpuAccessor GpuAccessor { get; }

        internal TranslationOptions Options { get; }

        internal bool StoreGlobal { get; set; }
        internal bool StoreImage { get; set; }

        internal TranslatorContext(
            int localMemorySize,
            ShaderDefinitions definitions,
            IGpuAccessor gpuAccessor,
            TranslationOptions options,
            DecodedProgram program,
            bool earlyFragmentTests)
        {
            _program = program;
            _localMemorySize = localMemorySize;
            _earlyFragmentTests = earlyFragmentTests;
            Definitions = definitions;
            GpuAccessor = gpuAccessor;
            Options = options;
        }

        internal int GetDepthRegister()
        {
            return BitOperations.PopCount((uint)Definitions.OmapTargets) + 1;
        }

        public void SetNextStage(TranslatorContext nextStage)
        {
            AttributeUsage.MergeFromtNextStage(Definitions.GpPassthrough, nextStage.AttributeUsage);

            if (nextStage.Definitions.Stage != ShaderStage.Fragment &&
                (nextStage.Definitions.Stage != ShaderStage.Geometry || !nextStage.Definitions.GpPassthrough))
            {
                Definitions.LastInVertexPipeline = false;
            }

            if (nextStage.Stage == ShaderStage.Fragment && Definitions.TransformFeedbackEnabled)
            {
                nextStage.Definitions.InheritTransformFeedback(Definitions);
            }
        }

        public ShaderProgram Translate()
        {
            if (Definitions.TransformFeedbackEnabled && Stage != ShaderStage.Fragment && !Definitions.LastInVertexPipeline)
            {
                throw new NotSupportedException($"Transform feedback in stage {Stage}, which isn't the last of the vertex pipeline.");
            }

            ResourceManager resourceManager = new(Definitions.Stage, GpuAccessor, Definitions.ImmediateConstants.Length * sizeof(int));

            bool usesLocalMemory = _program.UsedFeatures.HasFlag(FeatureFlags.LocalMemory);

            resourceManager.SetCurrentLocalMemory(_localMemorySize, usesLocalMemory);

            if (Stage == ShaderStage.Compute)
            {
                bool usesSharedMemory = _program.UsedFeatures.HasFlag(FeatureFlags.SharedMemory);

                resourceManager.SetCurrentSharedMemory(Definitions.ComputeSharedMemorySize, usesSharedMemory);
            }

            FunctionCode[] code = EmitShader(this, resourceManager, _program);

            if (Stage == ShaderStage.Fragment && (_earlyFragmentTests || StoreGlobal || StoreImage))
            {
                if (Options.Flags.HasFlag(TranslationFlags.ForceLateDepthTest))
                {
                    throw new NotSupportedException("The program needs early fragment tests, but late ones are forced.");
                }

                Definitions.EarlyZForce = true;
            }

            return Translate(code, resourceManager);
        }

        private ShaderProgram Translate(FunctionCode[] functions, ResourceManager resourceManager)
        {
            var cfgs = new ControlFlowGraph[functions.Length];
            var frus = new RegisterUsage.FunctionRegisterUsage[functions.Length];

            for (int i = 0; i < functions.Length; i++)
            {
                cfgs[i] = ControlFlowGraph.Create(functions[i].Code);

                if (i != 0)
                {
                    frus[i] = RegisterUsage.RunPass(cfgs[i]);
                }
            }

            List<Function> funcs = new(functions.Length);

            for (int i = 0; i < functions.Length; i++)
            {
                funcs.Add(null);
            }

            HelperFunctionManager hfm = new(funcs);

            for (int i = 0; i < functions.Length; i++)
            {
                var cfg = cfgs[i];

                int inArgumentsCount = 0;
                int outArgumentsCount = 0;

                if (i != 0)
                {
                    var fru = frus[i];

                    inArgumentsCount = fru.InArguments.Length;
                    outArgumentsCount = fru.OutArguments.Length;
                }

                if (cfg.Blocks.Length != 0)
                {
                    RegisterUsage.FixupCalls(cfg.Blocks, frus);

                    Dominance.FindDominators(cfg);
                    Dominance.FindDominanceFrontiers(cfg.Blocks);

                    Ssa.Rename(cfg.Blocks);

                    TransformContext context = new(
                        hfm,
                        cfg.Blocks,
                        resourceManager,
                        GpuAccessor,
                        Definitions.Stage,
                        _program.UsedFeatures,
                        Definitions.ImmediateConstants);

                    Optimizer.RunPass(context);
                    TransformPasses.RunPass(context);
                }

                funcs[i] = new Function(cfg.Blocks, false, inArgumentsCount, outArgumentsCount);
            }

            return Generate(funcs, resourceManager);
        }

        private ShaderProgram Generate(IReadOnlyList<Function> funcs, ResourceManager resourceManager)
        {
            var sInfo = StructuredProgram.MakeStructuredProgram(funcs, AttributeUsage, Definitions, resourceManager);
            var parameters = new CodeGenParameters(
                AttributeUsage,
                Definitions,
                resourceManager.Properties,
                GpuAccessor.QueryHostSupportsGeometryShaderPassthrough());

            return new ShaderProgram(SpirvGenerator.Generate(sInfo, parameters));
        }
    }
}
