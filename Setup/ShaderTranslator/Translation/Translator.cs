using ShaderTranslator.Decoders;
using ShaderTranslator.IntermediateRepresentation;
using System;
using System.Linq;
using static ShaderTranslator.IntermediateRepresentation.OperandHelper;

namespace ShaderTranslator.Translation
{
    public static class Translator
    {
        private const int ThreadsPerWarp = 32;
        private const int HeaderSize = 0x50;
        private const int AmpereHeaderSize = 0x80;
        private const int AmpereControlSize = 0xD8;

        internal readonly struct FunctionCode
        {
            public Operation[] Code { get; }

            public FunctionCode(Operation[] code)
            {
                Code = code;
            }
        }

        public static bool IsAmpereProgram(byte[] control)
        {
            return control.Length == AmpereControlSize;
        }

        public static TranslatorContext CreateContext(byte[] code, byte[] control, IGpuAccessor gpuAccessor, TranslationOptions options)
        {
            if (IsAmpereProgram(control))
            {
                return CreateAmpereContext(code, control, gpuAccessor, options);
            }

            NvnProgram nvnProgram = new(code, control);
            int localMemorySize;
            ShaderDefinitions definitions;
            DecodedProgram program;

            if (nvnProgram.Stage == ShaderStage.Compute)
            {
                definitions = CreateComputeDefinitions(gpuAccessor, nvnProgram);
                localMemorySize = nvnProgram.LocalMemorySize;

                program = Decoder.Decode(definitions, gpuAccessor, nvnProgram, (ulong)nvnProgram.CodeStart);
            }
            else
            {
                ShaderHeader header = new(code.AsSpan(nvnProgram.CodeStart, HeaderSize));

                if (header.Stage != nvnProgram.Stage)
                {
                    throw new NotSupportedException($"The shader header is for stage {header.Stage}, the control data for {nvnProgram.Stage}.");
                }

                definitions = CreateGraphicsDefinitions(gpuAccessor, header, nvnProgram.ImmediateConstants, nvnProgram.TransformFeedback);
                localMemorySize = GetLocalMemorySize(header);

                program = Decoder.Decode(definitions, gpuAccessor, nvnProgram, (ulong)(nvnProgram.CodeStart + HeaderSize));
            }

            return new TranslatorContext(localMemorySize, definitions, gpuAccessor, options, program, nvnProgram.EarlyFragmentTests);
        }

        private static TranslatorContext CreateAmpereContext(byte[] code, byte[] control, IGpuAccessor gpuAccessor, TranslationOptions options)
        {
            ShaderHeader header = new(code.AsSpan(0, AmpereHeaderSize));

            if (header.Stage != ShaderStage.Vertex && header.Stage != ShaderStage.Fragment && header.Stage != ShaderStage.Geometry)
            {
                throw new NotSupportedException($"Stage {header.Stage} isn't supported.");
            }

            int[] immediateConstants = NvnProgram.ReadAmpereImmediateConstants(code, control);
            ShaderDefinitions definitions = CreateGraphicsDefinitions(gpuAccessor, header, immediateConstants, null);
            DecodedProgram program = AmpereDecoder.Decode(gpuAccessor, code.AsSpan(AmpereHeaderSize), immediateConstants);

            return new TranslatorContext(GetLocalMemorySize(header), definitions, gpuAccessor, options, program, NvnProgram.ReadAmpereEarlyFragmentTests(control));
        }

        private static ShaderDefinitions CreateComputeDefinitions(IGpuAccessor gpuAccessor, NvnProgram nvnProgram)
        {
            return new ShaderDefinitions(
                gpuAccessor,
                ShaderStage.Compute,
                nvnProgram.ComputeLocalSizeX,
                nvnProgram.ComputeLocalSizeY,
                nvnProgram.ComputeLocalSizeZ,
                nvnProgram.ComputeSharedMemorySize,
                nvnProgram.ImmediateConstants);
        }

        private static ShaderDefinitions CreateGraphicsDefinitions(IGpuAccessor gpuAccessor, ShaderHeader header, int[] immediateConstants, TransformFeedbackLayout transformFeedback)
        {
            TransformFeedbackOutput[] transformFeedbackOutputs = GetTransformFeedbackOutputs(transformFeedback, out ulong transformFeedbackVecMap);

            return new ShaderDefinitions(
                gpuAccessor,
                header.Stage,
                immediateConstants,
                header.Stage == ShaderStage.Geometry && header.GpPassthrough,
                header.ThreadsPerInputPrimitive,
                header.OutputTopology,
                header.MaxOutputVertexCount,
                header.ImapTypes,
                header.OmapTargets,
                header.OmapDepth,
                transformFeedbackVecMap,
                transformFeedbackOutputs);
        }

        private static TransformFeedbackOutput[] GetTransformFeedbackOutputs(TransformFeedbackLayout layout, out ulong transformFeedbackVecMap)
        {
            transformFeedbackVecMap = 0UL;

            if (layout == null)
            {
                return null;
            }

            var transformFeedbackOutputs = new TransformFeedbackOutput[AttributeConsts.UserAttributeEnd / 4];
            int offset = 0;

            foreach (TransformFeedbackVarying varying in layout.Varyings)
            {
                for (int component = 0; component < varying.ComponentCount; component++)
                {
                    int wordOffset = (AttributeConsts.UserAttributeBase / 4) + varying.UserAttribute * 4 + component;

                    if (transformFeedbackOutputs[wordOffset].Valid)
                    {
                        throw new ArgumentException($"Transform feedback captures user attribute {varying.UserAttribute} more than once.");
                    }

                    transformFeedbackOutputs[wordOffset] = new TransformFeedbackOutput(offset, layout.Stride);
                    transformFeedbackVecMap |= 1UL << (wordOffset / 4);
                    offset += sizeof(float);
                }
            }

            return transformFeedbackOutputs;
        }

        private static int GetLocalMemorySize(ShaderHeader header)
        {
            return header.ShaderLocalMemoryLowSize + header.ShaderLocalMemoryHighSize + (header.ShaderLocalMemoryCrsSize / ThreadsPerWarp);
        }

        internal static FunctionCode[] EmitShader(
            TranslatorContext translatorContext,
            ResourceManager resourceManager,
            DecodedProgram program)
        {
            FunctionMatch.RunPass(program);

            foreach (DecodedFunction function in program.Where(x => !x.IsCompilerGenerated).OrderBy(x => x.Address))
            {
                program.AddFunctionAndSetId(function);
            }

            FunctionCode[] functions = new FunctionCode[program.FunctionsWithIdCount];

            for (int index = 0; index < functions.Length; index++)
            {
                EmitterContext context = new(translatorContext, resourceManager, program, index != 0);

                if (index == 0)
                {
                    EmitOutputsInitialization(context, translatorContext.Stage);
                }

                DecodedFunction function = program.GetFunctionById(index);

                foreach (Block block in function.Blocks)
                {
                    context.CurrBlock = block;

                    context.EnterBlock(block.Address);

                    EmitOps(context, block);
                }

                functions[index] = new(context.GetOperations());
            }

            return functions;
        }

        private static void EmitOutputsInitialization(EmitterContext context, ShaderStage stage)
        {
            if (stage == ShaderStage.Compute || stage == ShaderStage.Fragment)
            {
                return;
            }

            if (stage == ShaderStage.Vertex)
            {
                InitializeVertexOutputs(context);
            }

            UInt128 usedAttributes = context.TranslatorContext.AttributeUsage.NextInputAttributesComponents;
            while (usedAttributes != UInt128.Zero)
            {
                int index = (int)UInt128.TrailingZeroCount(usedAttributes);
                int vecIndex = index / 4;

                usedAttributes &= ~(UInt128.One << index);

                if ((context.TranslatorContext.AttributeUsage.PassthroughAttributes & (1 << vecIndex)) != 0)
                {
                    continue;
                }

                InitializeOutputComponent(context, vecIndex, index & 3, perPatch: false);
            }

            if (context.TranslatorContext.AttributeUsage.NextUsedInputAttributesPerPatch != null)
            {
                foreach (int vecIndex in context.TranslatorContext.AttributeUsage.NextUsedInputAttributesPerPatch.Order())
                {
                    InitializeOutput(context, vecIndex, perPatch: true);
                }
            }
        }

        private static void InitializeVertexOutputs(EmitterContext context)
        {
            for (int c = 0; c < 4; c++)
            {
                context.Store(StorageKind.Output, IoVariable.Position, null, Const(c), ConstF(c == 3 ? 1f : 0f));
            }
        }

        private static void InitializeOutput(EmitterContext context, int location, bool perPatch)
        {
            for (int c = 0; c < 4; c++)
            {
                InitializeOutputComponent(context, location, c, perPatch);
            }
        }

        private static void InitializeOutputComponent(EmitterContext context, int location, int c, bool perPatch)
        {
            StorageKind storageKind = perPatch ? StorageKind.OutputPerPatch : StorageKind.Output;

            if (context.TranslatorContext.Definitions.OaIndexing)
            {
                Operand invocationId = null;

                if (context.TranslatorContext.Definitions.Stage == ShaderStage.TessellationControl && !perPatch)
                {
                    invocationId = context.Load(StorageKind.Input, IoVariable.InvocationId);
                }

                int index = location * 4 + c;

                context.Store(storageKind, IoVariable.UserDefined, invocationId, Const(index), ConstF(c == 3 ? 1f : 0f));
            }
            else
            {
                if (context.TranslatorContext.Definitions.Stage == ShaderStage.TessellationControl && !perPatch)
                {
                    Operand invocationId = context.Load(StorageKind.Input, IoVariable.InvocationId);
                    context.Store(storageKind, IoVariable.UserDefined, Const(location), invocationId, Const(c), ConstF(c == 3 ? 1f : 0f));
                }
                else
                {
                    context.Store(storageKind, IoVariable.UserDefined, null, Const(location), Const(c), ConstF(c == 3 ? 1f : 0f));
                }
            }
        }

        private static void EmitOps(EmitterContext context, Block block)
        {
            for (int opIndex = 0; opIndex < block.OpCodes.Count; opIndex++)
            {
                InstOp op = block.OpCodes[opIndex];
                InstConditional opConditional = new(op.RawOpCode);

                bool noPred = op.Props.HasFlag(InstProps.NoPred);
                if (!noPred && opConditional.Pred == RegisterConsts.PredicateTrueIndex && opConditional.PredInv)
                {
                    continue;
                }

                Operand predSkipLbl = null;

                if (Decoder.IsPopBranch(op.Name))
                {
                    noPred = block.SyncTargets.Count <= 1;
                }
                else if (op.Name == InstName.Bra)
                {
                    noPred = true;
                }

                if (!(opConditional.Pred == RegisterConsts.PredicateTrueIndex || noPred))
                {
                    Operand label;

                    if (opIndex == block.OpCodes.Count - 1 && block.HasNext())
                    {
                        label = context.GetLabel(block.Successors[0].Address);
                    }
                    else
                    {
                        label = Label();

                        predSkipLbl = label;
                    }

                    Operand pred = Register(opConditional.Pred, RegisterType.Predicate);

                    if (opConditional.PredInv)
                    {
                        context.BranchIfTrue(label, pred);
                    }
                    else
                    {
                        context.BranchIfFalse(label, pred);
                    }
                }

                context.CurrOp = op;

                op.Emitter?.Invoke(context);

                if (predSkipLbl != null)
                {
                    context.MarkLabel(predSkipLbl);
                }
            }
        }
    }
}
