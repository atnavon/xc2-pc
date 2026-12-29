using ShaderTranslator.Instructions;
using ShaderTranslator.Translation;
using System;
using System.Collections.Generic;
using System.Linq;

namespace ShaderTranslator.Decoders
{
    static class AmpereDecoder
    {
        public static DecodedProgram Decode(IGpuAccessor gpuAccessor, ReadOnlySpan<byte> code, int[] immediateConstants)
        {
            AttributeUsage attributeUsage = new(gpuAccessor);
            FeatureFlags usedFeatures = FeatureFlags.None;
            SortedDictionary<ulong, AmpereInstruction> instructions = new();
            SortedDictionary<ulong, Block> blocks = new();
            Queue<ulong> workQueue = new();

            void AddBlock(ulong address)
            {
                if (blocks.TryAdd(address, new Block(address)))
                {
                    workQueue.Enqueue(address);
                }
            }

            AddBlock(0);

            while (workQueue.TryDequeue(out ulong address))
            {
                while (!instructions.ContainsKey(address))
                {
                    AmpereInstruction inst = new(code.Slice(checked((int)address), AmpereInstruction.Size), address);

                    instructions.Add(address, inst);
                    address += AmpereInstruction.Size;

                    if (IsBranch(inst))
                    {
                        AddBlock(GetBranchTarget(inst));
                    }
                    else if (inst.Opcode == AmpereOpcode.Brx)
                    {
                        foreach (KeyValuePair<int, ulong> target in GetIndexedTargets(inst, immediateConstants))
                        {
                            AddBlock(target.Value);
                        }
                    }

                    if (IsBlockEnd(inst))
                    {
                        if (!IsUnconditional(inst))
                        {
                            AddBlock(address);
                        }

                        break;
                    }
                }
            }

            foreach (Block block in blocks.Values)
            {
                ulong address = block.Address;

                do
                {
                    AmpereInstruction inst = instructions[address];

                    block.OpCodes.Add(CreateOp(inst, immediateConstants));
                    SetAttributeUsage(attributeUsage, inst);

                    if (inst.Opcode == AmpereOpcode.Ldl || inst.Opcode == AmpereOpcode.Stl)
                    {
                        usedFeatures |= FeatureFlags.LocalMemory;
                    }
                    else if (inst.Opcode == AmpereOpcode.Shfl)
                    {
                        usedFeatures |= FeatureFlags.Shuffle;
                    }

                    address += AmpereInstruction.Size;

                    if (IsBlockEnd(inst))
                    {
                        break;
                    }
                }
                while (!blocks.ContainsKey(address));

                block.EndAddress = address;

                AmpereInstruction lastInst = instructions[address - AmpereInstruction.Size];

                if (!IsBlockEnd(lastInst) || !IsUnconditional(lastInst))
                {
                    AddSuccessor(block, blocks[address]);
                }

                if (IsBranch(lastInst))
                {
                    AddSuccessor(block, blocks[GetBranchTarget(lastInst)]);
                }
                else if (lastInst.Opcode == AmpereOpcode.Brx)
                {
                    foreach (KeyValuePair<int, ulong> target in GetIndexedTargets(lastInst, immediateConstants))
                    {
                        AddSuccessor(block, blocks[target.Value]);
                    }
                }
            }

            DecodedFunction function = new(0);

            function.SetBlocks(blocks.Values.ToArray());

            return new DecodedProgram(function, new Dictionary<ulong, DecodedFunction> { { 0, function } }, attributeUsage, usedFeatures);
        }

        private static void AddSuccessor(Block block, Block successor)
        {
            block.Successors.Add(successor);
            successor.Predecessors.Add(block);
        }

        private static ulong GetBranchTarget(AmpereInstruction inst)
        {
            return inst.Address + AmpereInstruction.Size + (ulong)((long)inst.GetSignedField(34, 32) * 4);
        }

        private static KeyValuePair<int, ulong>[] GetIndexedTargets(AmpereInstruction inst, int[] immediateConstants)
        {
            ulong baseAddress = GetBranchTarget(inst);

            return immediateConstants.Distinct().Select(value => new KeyValuePair<int, ulong>(value, baseAddress + (ulong)(long)value)).ToArray();
        }

        private static bool IsBranch(AmpereInstruction inst)
        {
            return inst.Opcode == AmpereOpcode.Bra || inst.Opcode == AmpereOpcode.Call;
        }

        private static bool IsBlockEnd(AmpereInstruction inst)
        {
            return IsBranch(inst) || inst.Opcode == AmpereOpcode.Brx || inst.Opcode == AmpereOpcode.Exit || inst.Opcode == AmpereOpcode.Kill;
        }

        private static bool IsUnconditional(AmpereInstruction inst)
        {
            (int pred, bool predInv) = GetPredicate(inst);

            return pred == RegisterConsts.PredicateTrueIndex && !predInv;
        }

        private static (int, bool) GetPredicate(AmpereInstruction inst)
        {
            if (!IsBlockEnd(inst))
            {
                return (inst.Pred, inst.PredInv);
            }

            int condition = inst.GetField(87, 3);
            bool conditionInv = inst.GetBit(90);

            if (condition == RegisterConsts.PredicateTrueIndex && !conditionInv)
            {
                return (inst.Pred, inst.PredInv);
            }

            if (inst.Pred != RegisterConsts.PredicateTrueIndex || inst.PredInv)
            {
                return (inst.Pred, inst.PredInv);
            }

            return (condition, conditionInv);
        }

        private static InstOp CreateOp(AmpereInstruction inst, int[] immediateConstants)
        {
            (int pred, bool predInv) = GetPredicate(inst);
            ulong rawOpCode = (ulong)Ccc.T | ((ulong)pred << 16) | (predInv ? 1UL << 19 : 0UL);

            return inst.Opcode switch
            {
                AmpereOpcode.Bra or
                AmpereOpcode.Call => new InstOp(inst.Address, rawOpCode, InstName.Bra, context => InstEmit.EmitAmpereBranch(context, inst, GetBranchTarget(inst)), InstProps.Bra),
                AmpereOpcode.Brx => new InstOp(inst.Address, rawOpCode, InstName.Bra, context => InstEmit.EmitAmpereIndexedBranch(context, inst, GetIndexedTargets(inst, immediateConstants)), InstProps.Bra),
                AmpereOpcode.Exit => new InstOp(inst.Address, rawOpCode, InstName.Exit, context => InstEmit.EmitAmpereExit(context, inst), InstProps.Bra),
                AmpereOpcode.Kill => new InstOp(inst.Address, rawOpCode, InstName.Kil, context => InstEmit.EmitAmpereExit(context, inst), InstProps.Bra),
                AmpereOpcode.AtExit or
                AmpereOpcode.AtExitUniform or
                AmpereOpcode.Break or
                AmpereOpcode.Bssy or
                AmpereOpcode.Bsync or
                AmpereOpcode.Depbar or
                AmpereOpcode.Nop or
                AmpereOpcode.Warpsync => new InstOp(inst.Address, rawOpCode, InstName.Nop, InstEmit.Nop, InstProps.NoPred),
                _ => new InstOp(inst.Address, rawOpCode, InstName.Invalid, context => InstEmit.EmitAmpere(context, inst), InstProps.None),
            };
        }

        private static void SetAttributeUsage(AttributeUsage attributeUsage, AmpereInstruction inst)
        {
            int offset;
            int count;

            switch (inst.Opcode)
            {
                case AmpereOpcode.Ipa:
                    offset = inst.GetField(64, 8) * 4;
                    count = 1;
                    break;
                case AmpereOpcode.Ald:
                case AmpereOpcode.Ast:
                    offset = inst.GetField(40, 10);
                    count = inst.GetField(74, 2) + 1;
                    break;
                default:
                    return;
            }

            for (int i = 0; i < count; i++)
            {
                int attribute = offset + i * 4;

                if (attribute < AttributeConsts.UserAttributeBase || attribute >= AttributeConsts.UserAttributeEnd)
                {
                    continue;
                }

                int userAttribute = attribute - AttributeConsts.UserAttributeBase;

                if (inst.Opcode == AmpereOpcode.Ast)
                {
                    attributeUsage.SetOutputUserAttribute(userAttribute / 16);
                }
                else
                {
                    attributeUsage.SetInputUserAttribute(userAttribute / 16, (userAttribute >> 2) & 3);
                }
            }
        }
    }
}
