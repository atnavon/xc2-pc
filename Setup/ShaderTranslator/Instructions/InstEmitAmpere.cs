using ShaderTranslator.Decoders;
using ShaderTranslator.IntermediateRepresentation;
using ShaderTranslator.Translation;
using System;
using System.Collections.Generic;
using System.Numerics;

using static ShaderTranslator.Instructions.InstEmitAluHelper;
using static ShaderTranslator.Instructions.InstEmitHelper;
using static ShaderTranslator.IntermediateRepresentation.OperandHelper;

namespace ShaderTranslator.Instructions
{
    static partial class InstEmit
    {
        private const int SystemRegisterZero = 0xFF;
        private const int HalfSwizzleLow = 2;
        private const int HalfSwizzleHigh = 3;

        public static void EmitAmpereBranch(EmitterContext context, AmpereInstruction inst, ulong target)
        {
            Operand condition = Const(IrConsts.True);

            foreach ((int index, bool inverted) in new[] { (inst.Pred, inst.PredInv), (inst.GetField(87, 3), inst.GetBit(90)) })
            {
                if (index != RegisterConsts.PredicateTrueIndex || inverted)
                {
                    condition = context.BitwiseAnd(condition, GetPredicate(context, index, inverted));
                }
            }

            context.BranchIfTrue(context.GetLabel(target), condition);
        }

        public static void EmitAmpereExit(EmitterContext context, AmpereInstruction inst)
        {
            bool hasSecondCondition = (inst.Pred != RegisterConsts.PredicateTrueIndex || inst.PredInv) && !(inst.GetField(87, 3) == RegisterConsts.PredicateTrueIndex && !inst.GetBit(90));
            Operand skipLabel = hasSecondCondition ? Label() : null;

            if (hasSecondCondition)
            {
                context.BranchIfFalse(skipLabel, GetPredicate(context, inst.GetField(87, 3), inst.GetBit(90)));
            }

            if (inst.Opcode == AmpereOpcode.Kill)
            {
                context.Discard();
            }
            else
            {
                context.PrepareForReturn();
                context.Return();
            }

            if (hasSecondCondition)
            {
                context.MarkLabel(skipLabel);
            }
        }

        public static void EmitAmpereIndexedBranch(EmitterContext context, AmpereInstruction inst, KeyValuePair<int, ulong>[] targets)
        {
            Operand value = context.Copy(GetSrcReg(context, inst.SrcA));

            for (int index = 0; index < targets.Length - 1; index++)
            {
                context.BranchIfTrue(context.GetLabel(targets[index].Value), context.ICompareEqual(value, Const(targets[index].Key)));
            }

            context.Branch(context.GetLabel(targets[^1].Value));
        }

        public static void EmitAmpere(EmitterContext context, AmpereInstruction inst)
        {
            switch (inst.Opcode)
            {
                case AmpereOpcode.Ald:
                    EmitAmpereAld(context, inst);
                    return;
                case AmpereOpcode.Ast:
                    EmitAmpereAst(context, inst);
                    return;
                case AmpereOpcode.Atomg:
                    EmitAmpereAtomg(context, inst);
                    return;
                case AmpereOpcode.Cs2r:
                    EmitAmpereCs2r(context, inst);
                    return;
                case AmpereOpcode.Isberd:
                    context.Copy(GetDest(inst.Dest), GetSrcReg(context, inst.SrcA));
                    return;
                case AmpereOpcode.Ipa:
                    EmitAmpereIpa(context, inst);
                    return;
                case AmpereOpcode.Ldc:
                    EmitAmpereLdc(context, inst);
                    return;
                case AmpereOpcode.Ldg:
                case AmpereOpcode.LdgUniform:
                    EmitAmpereLdg(context, inst);
                    return;
                case AmpereOpcode.Lepc:
                    context.Copy(GetDest(inst.Dest), Const(0));
                    context.Copy(GetDest(inst.Dest + 1), Const(0));
                    return;
                case AmpereOpcode.Ldl:
                case AmpereOpcode.Stl:
                    EmitAmpereLocalMemory(context, inst);
                    return;
                case AmpereOpcode.Out:
                    EmitAmpereOut(context, inst);
                    return;
                case AmpereOpcode.Plop3:
                    EmitAmperePlop3(context, inst);
                    return;
                case AmpereOpcode.R2ur:
                    context.Copy(GetUniformDest(inst), GetSrcReg(context, inst.SrcA));
                    return;
                case AmpereOpcode.S2r:
                    EmitS2r(context, (SReg)inst.GetField(72, 8), inst.Dest);
                    return;
                case AmpereOpcode.Shfl:
                    EmitAmpereShfl(context, inst);
                    return;
                case AmpereOpcode.Stg:
                case AmpereOpcode.StgUniform:
                    EmitAmpereStg(context, inst);
                    return;
                case AmpereOpcode.Suatom:
                    EmitAmpereSuatom(context, inst);
                    return;
                case AmpereOpcode.Suld:
                    EmitAmpereSuld(context, inst);
                    return;
                case AmpereOpcode.Sust:
                    EmitAmpereSust(context, inst);
                    return;
                case AmpereOpcode.Tex:
                case AmpereOpcode.Tld:
                    EmitAmpereTex(context, inst);
                    return;
                case AmpereOpcode.Tld4:
                    EmitAmpereTld4(context, inst);
                    return;
                case AmpereOpcode.Uldc:
                case AmpereOpcode.UldcIndexed:
                    EmitAmpereUldc(context, inst);
                    return;
                case AmpereOpcode.UmovReg:
                    context.Copy(GetAluDest(inst), GetMiddleSrc(context, inst));
                    return;
                case AmpereOpcode.Uvote:
                    EmitAmpereUvote(context, inst);
                    return;
            }

            switch (inst.AluOpcode)
            {
                case AmpereOpcode.AluFadd:
                    EmitAmpereFadd(context, inst);
                    break;
                case AmpereOpcode.AluFfma:
                    EmitAmpereFfma(context, inst);
                    break;
                case AmpereOpcode.AluFmnmx:
                    EmitAmpereFmnmx(context, inst);
                    break;
                case AmpereOpcode.AluFmul:
                    EmitAmpereFmul(context, inst);
                    break;
                case AmpereOpcode.AluFlo:
                    EmitAmpereFlo(context, inst);
                    break;
                case AmpereOpcode.AluFrnd:
                    EmitAmpereFrnd(context, inst);
                    break;
                case AmpereOpcode.AluFsel:
                    context.Copy(GetDest(inst.Dest), context.ConditionalSelect(GetAmperePredicate(context, inst, 87), GetFloatSrcA(context, inst), GetFloatSrcB(context, inst)));
                    break;
                case AmpereOpcode.AluFset:
                    EmitAmpereFset(context, inst);
                    break;
                case AmpereOpcode.AluFsetp:
                    EmitAmpereFsetp(context, inst);
                    break;
                case AmpereOpcode.AluF2i:
                    EmitAmpereF2i(context, inst);
                    break;
                case AmpereOpcode.AluHadd2:
                    EmitAmpereHadd2(context, inst);
                    break;
                case AmpereOpcode.AluIadd3:
                case AmpereOpcode.AluUiadd3:
                    EmitAmpereIadd3(context, inst);
                    break;
                case AmpereOpcode.AluImad:
                case AmpereOpcode.AluUimad:
                    EmitAmpereImad(context, inst);
                    break;
                case AmpereOpcode.AluImnmx:
                    EmitAmpereImnmx(context, inst);
                    break;
                case AmpereOpcode.AluIsetp:
                case AmpereOpcode.AluUisetp:
                    EmitAmpereIsetp(context, inst);
                    break;
                case AmpereOpcode.AluI2f:
                case AmpereOpcode.AluI2fp:
                    EmitAmpereI2f(context, inst);
                    break;
                case AmpereOpcode.AluLea:
                case AmpereOpcode.AluUlea:
                    EmitAmpereLea(context, inst);
                    break;
                case AmpereOpcode.AluLop3:
                case AmpereOpcode.AluUlop3:
                    EmitAmpereLop3(context, inst);
                    break;
                case AmpereOpcode.AluMov:
                    Require(inst, inst.GetField(72, 4) == 0xF);
                    context.Copy(GetDest(inst.Dest), GetAluSrcB(context, inst));
                    break;
                case AmpereOpcode.AluMufu:
                    EmitAmpereMufu(context, inst);
                    break;
                case AmpereOpcode.AluPopc:
                    context.Copy(GetDest(inst.Dest), context.BitCount(context.BitwiseNot(GetAluSrcB(context, inst), HasMiddleModifiers(inst) && inst.GetBit(63))));
                    break;
                case AmpereOpcode.AluPrmt:
                    EmitAmperePrmt(context, inst);
                    break;
                case AmpereOpcode.AluR2p:
                    Require(inst, inst.GetField(72, 33) == 0);
                    EmitR2p(context, GetSrcReg(context, inst.SrcA), GetAluSrcB(context, inst), ByteSel.B0, false);
                    break;
                case AmpereOpcode.AluSel:
                case AmpereOpcode.AluUsel:
                    context.Copy(GetAluDest(inst), context.ConditionalSelect(GetAmperePredicate(context, inst, 87), GetAluSrcA(context, inst), GetAluSrcB(context, inst)));
                    break;
                case AmpereOpcode.AluShf:
                case AmpereOpcode.AluUshf:
                    EmitAmpereShf(context, inst);
                    break;
                case AmpereOpcode.AluUmov:
                    context.Copy(GetAluDest(inst), GetAluSrcB(context, inst));
                    break;
                default:
                    throw new NotSupportedException($"The instruction 0x{inst.Opcode:X3} at 0x{inst.Address:X} is unsupported.");
            }
        }

        private static void Require(AmpereInstruction inst, bool condition)
        {
            if (!condition)
            {
                throw new NotSupportedException($"The instruction 0x{inst.Opcode:X3} at 0x{inst.Address:X} has unsupported options.");
            }
        }

        private static Operand GetUniformReg(int index)
        {
            return index == RegisterConsts.UniformZeroIndex ? Const(0) : Register(index, RegisterType.Uniform);
        }

        private static Operand GetUniformDest(AmpereInstruction inst)
        {
            int index = inst.GetField(16, 6);

            return index == RegisterConsts.UniformZeroIndex ? GetDest(RegisterConsts.RegisterZeroIndex) : Register(index, RegisterType.Uniform);
        }

        private static bool IsUniformAlu(AmpereInstruction inst)
        {
            return inst.AluOpcode >= AmpereOpcode.AluUniformStart && inst.AluOpcode < AmpereOpcode.AluUniformEnd;
        }

        private static Operand GetAluReg(EmitterContext context, AmpereInstruction inst, int start)
        {
            return IsUniformAlu(inst) ? GetUniformReg(inst.GetField(start, 6)) : GetSrcReg(context, inst.GetField(start, 8));
        }

        private static Operand GetAluSrcA(EmitterContext context, AmpereInstruction inst)
        {
            return GetAluReg(context, inst, 24);
        }

        private static Operand GetAluDest(AmpereInstruction inst)
        {
            return IsUniformAlu(inst) ? GetUniformDest(inst) : GetDest(inst.Dest);
        }

        private static bool IsSrcCZero(AmpereInstruction inst)
        {
            return IsUniformAlu(inst) ? inst.GetField(64, 6) == RegisterConsts.UniformZeroIndex : inst.SrcC == RegisterConsts.RegisterZeroIndex;
        }

        private static Operand GetPredicateReg(AmpereInstruction inst, int index)
        {
            bool isUniform = IsUniformAlu(inst) && index != RegisterConsts.PredicateTrueIndex;

            return Register(index, isUniform ? RegisterType.UniformPredicate : RegisterType.Predicate);
        }

        private static Operand GetPredicateDest(AmpereInstruction inst, int start)
        {
            return GetPredicateReg(inst, inst.GetField(start, 3));
        }

        private static Operand GetAmperePredicate(EmitterContext context, AmpereInstruction inst, int start)
        {
            return context.BitwiseNot(GetPredicateReg(inst, inst.GetField(start, 3)), inst.GetBit(start + 3));
        }

        private static bool IsFalse(AmpereInstruction inst, int start)
        {
            return inst.GetField(start, 3) == RegisterConsts.PredicateTrueIndex && inst.GetBit(start + 3);
        }

        private static Operand GetAmpereCbuf(AmpereInstruction inst)
        {
            Require(inst, !inst.GetBit(91) && inst.GetField(38, 2) == 0);

            return Cbuf(inst.GetField(54, 5), inst.GetField(40, 14));
        }

        private static bool IsSrcCInMiddle(AmpereInstruction inst)
        {
            return inst.AluForm == 2 || inst.AluForm == 3 || inst.AluForm == 7;
        }

        private static Operand GetMiddleSrc(EmitterContext context, AmpereInstruction inst)
        {
            return inst.AluForm switch
            {
                1 => GetAluReg(context, inst, 32),
                2 or 4 => Const(inst.Imm32),
                3 or 5 => GetAmpereCbuf(inst),
                6 or 7 => GetUniformReg(inst.GetField(32, 6)),
                _ => throw new NotSupportedException($"The instruction 0x{inst.Opcode:X3} at 0x{inst.Address:X} has an unsupported form."),
            };
        }

        private static bool HasMiddleModifiers(AmpereInstruction inst)
        {
            return inst.AluForm != 2 && inst.AluForm != 4;
        }

        private static Operand GetAluSrcB(EmitterContext context, AmpereInstruction inst)
        {
            return IsSrcCInMiddle(inst) ? GetAluReg(context, inst, 64) : GetMiddleSrc(context, inst);
        }

        private static Operand GetAluSrcC(EmitterContext context, AmpereInstruction inst)
        {
            return IsSrcCInMiddle(inst) ? GetMiddleSrc(context, inst) : GetAluReg(context, inst, 64);
        }

        private static Operand GetFloatMiddleSrc(EmitterContext context, AmpereInstruction inst)
        {
            Operand src = GetMiddleSrc(context, inst);

            return HasMiddleModifiers(inst) ? context.FPAbsNeg(src, inst.GetBit(62), inst.GetBit(63)) : src;
        }

        private static Operand GetFloatLastSrc(EmitterContext context, AmpereInstruction inst)
        {
            return context.FPAbsNeg(GetSrcReg(context, inst.SrcC), inst.GetBit(74), inst.GetBit(75));
        }

        private static Operand GetFloatSrcA(EmitterContext context, AmpereInstruction inst)
        {
            return context.FPAbsNeg(GetSrcReg(context, inst.SrcA), inst.GetBit(73), inst.GetBit(72));
        }

        private static Operand GetFloatSrcB(EmitterContext context, AmpereInstruction inst)
        {
            return IsSrcCInMiddle(inst) ? GetFloatLastSrc(context, inst) : GetFloatMiddleSrc(context, inst);
        }

        private static Operand GetFloatSrcC(EmitterContext context, AmpereInstruction inst)
        {
            return IsSrcCInMiddle(inst) ? GetFloatMiddleSrc(context, inst) : GetFloatLastSrc(context, inst);
        }

        private static void EmitAmpereAld(EmitterContext context, AmpereInstruction inst)
        {
            bool hasPrimitiveVertex = AttributeMap.HasPrimitiveVertex(context.TranslatorContext.Definitions.Stage, isOutput: false) && HasPrimitiveVertex(inst.GetField(40, 10));

            Require(inst, inst.SrcA == RegisterConsts.RegisterZeroIndex && (hasPrimitiveVertex || inst.SrcB == RegisterConsts.RegisterZeroIndex) && inst.GetField(76, 4) == 0);

            Operand primitiveVertex = hasPrimitiveVertex ? context.Copy(GetSrcReg(context, inst.SrcB)) : null;

            for (int index = 0; index < inst.GetField(74, 2) + 1; index++)
            {
                Register rd = new(inst.Dest + index, RegisterType.Gpr);

                if (rd.IsRZ)
                {
                    break;
                }

                context.Copy(Register(rd), AttributeMap.GenerateAttributeLoad(context, primitiveVertex, inst.GetField(40, 10) + index * 4, isOutput: false, isPerPatch: false));
            }
        }

        private static void EmitAmpereAst(EmitterContext context, AmpereInstruction inst)
        {
            bool hasOutputHandle = context.TranslatorContext.Definitions.Stage == ShaderStage.Geometry;

            Require(inst, inst.SrcA == RegisterConsts.RegisterZeroIndex && (hasOutputHandle || inst.SrcC == RegisterConsts.RegisterZeroIndex) && inst.GetField(76, 2) == 0);

            for (int index = 0; index < inst.GetField(74, 2) + 1; index++)
            {
                int rb = Math.Min(inst.SrcB + index, RegisterConsts.RegisterZeroIndex);

                AttributeMap.GenerateAttributeStore(context, inst.GetField(40, 10) + index * 4, isPerPatch: false, GetSrcReg(context, rb));
            }
        }

        private static void EmitAmpereOut(EmitterContext context, AmpereInstruction inst)
        {
            OutType type = (OutType)inst.GetField(78, 2);

            Require(inst, inst.SrcB == RegisterConsts.RegisterZeroIndex);

            if (type != 0)
            {
                EmitOut(context, type.HasFlag(OutType.Emit), type.HasFlag(OutType.Cut));
            }

            context.Copy(GetDest(inst.Dest), Const(0));
        }

        private static void EmitAmpereCs2r(EmitterContext context, AmpereInstruction inst)
        {
            Require(inst, inst.GetField(72, 8) == SystemRegisterZero);

            context.Copy(GetDest(inst.Dest), Const(0));

            if (inst.GetBit(80))
            {
                context.Copy(GetDest(inst.Dest + 1), Const(0));
            }
        }

        private static void EmitAmpereIpa(EmitterContext context, AmpereInstruction inst)
        {
            Require(inst, inst.SrcB == RegisterConsts.RegisterZeroIndex && inst.GetField(81, 3) == RegisterConsts.PredicateTrueIndex);

            int offset = inst.GetField(64, 8) * 4;
            Operand res = AttributeMap.GenerateAttributeLoad(context, null, offset, isOutput: false, isPerPatch: false);

            if (offset >= AttributeConsts.UserAttributeBase && offset < AttributeConsts.UserAttributeEnd)
            {
                int index = (offset - AttributeConsts.UserAttributeBase) >> 4;

                if (context.TranslatorContext.Definitions.ImapTypes[index].GetFirstUsedType() == PixelImap.Perspective)
                {
                    res = context.FPMultiply(res, context.Load(StorageKind.Input, IoVariable.FragmentCoord, null, Const(3)));
                }
            }

            context.Copy(GetDest(inst.Dest), res);
        }

        private static void EmitAmpereLdc(EmitterContext context, AmpereInstruction inst)
        {
            LsSize size = (LsSize)inst.GetField(73, 3);

            Require(inst, !inst.GetBit(91) && inst.GetField(78, 2) == 0 && (size == LsSize.B32 || size == LsSize.B64));

            Operand slot = Const(inst.GetField(54, 5));
            Operand address = context.IAdd(GetSrcReg(context, inst.SrcA), Const(inst.GetSignedField(38, 16)));
            Operand wordOffset = context.ShiftRightU32(address, Const(2));

            for (int index = 0; index < GetVectorCount(size); index++)
            {
                Register rd = new(inst.Dest + index, RegisterType.Gpr);

                if (rd.IsRZ)
                {
                    break;
                }

                context.Copy(Register(rd), EmitLoadConstant(context, slot, context.IAdd(wordOffset, Const(index))));
            }
        }

        private static void EmitAmpereUldc(EmitterContext context, AmpereInstruction inst)
        {
            LsSize size = (LsSize)inst.GetField(73, 3);

            bool isIndexed = inst.Opcode == AmpereOpcode.UldcIndexed;

            Require(inst, inst.GetBit(91) == isIndexed && inst.GetField(38, 2) == 0 && (size == LsSize.B32 || size == LsSize.B64));

            int slot = inst.GetField(54, 5);
            int wordOffset = inst.GetField(40, 14);
            Operand baseOffset = isIndexed ? context.ShiftRightU32(GetUniformReg(inst.GetField(24, 6)), Const(2)) : null;

            for (int index = 0; index < GetVectorCount(size); index++)
            {
                Operand value = isIndexed
                    ? EmitLoadConstant(context, Const(slot), context.IAdd(baseOffset, Const(wordOffset + index)))
                    : Cbuf(slot, wordOffset + index);

                context.Copy(Register(inst.GetField(16, 6) + index, RegisterType.Uniform), value);
            }
        }

        private static void EmitAmpereLdg(EmitterContext context, AmpereInstruction inst)
        {
            LsSize size = (LsSize)inst.GetField(73, 3);
            int offset = inst.GetSignedField(40, 24);
            bool hasUniform = inst.Opcode == AmpereOpcode.LdgUniform;
            StorageKind storageKind = GetStorageKind(size);

            Require(inst, !hasUniform || inst.GetBit(91));

            (Operand addressLow, Operand addressHigh) = GetGlobalAddress(context, inst, hasUniform, hasUniform ? 90 : 72, 32);

            for (int index = 0; index < GetVectorCount(size); index++)
            {
                Register rd = new(inst.Dest + index, RegisterType.Gpr);

                if (rd.IsRZ)
                {
                    break;
                }

                context.Copy(Register(rd), context.Load(storageKind, context.IAdd(addressLow, Const(offset + index * 4)), addressHigh));
            }
        }

        private static (Operand, Operand) GetGlobalAddress(EmitterContext context, AmpereInstruction inst, bool hasUniform, int extendedBit, int uniformStart)
        {
            bool isExtended = inst.GetBit(extendedBit) && inst.SrcA != RegisterConsts.RegisterZeroIndex;

            Operand addressLow = context.Copy(GetSrcReg(context, inst.SrcA));
            Operand addressHigh = isExtended ? context.Copy(GetSrcReg(context, inst.SrcA + 1)) : Const(0);

            if (hasUniform)
            {
                Require(inst, inst.GetBit(72));

                int uniform = inst.GetField(uniformStart, 6);

                addressLow = context.IAdd(addressLow, GetUniformReg(uniform));

                if (uniform != RegisterConsts.UniformZeroIndex)
                {
                    addressHigh = context.IAdd(addressHigh, GetUniformReg(uniform + 1));
                }
            }

            return (addressLow, addressHigh);
        }

        private static void EmitAmpereStg(EmitterContext context, AmpereInstruction inst)
        {
            LsSize size = (LsSize)inst.GetField(73, 3);
            int offset = inst.GetSignedField(40, 24);
            bool hasUniform = inst.Opcode == AmpereOpcode.StgUniform;
            StorageKind storageKind = GetStorageKind(size);

            Require(inst, inst.GetBit(91) == hasUniform);

            (Operand addressLow, Operand addressHigh) = GetGlobalAddress(context, inst, hasUniform, hasUniform ? 90 : 72, 64);

            context.TranslatorContext.StoreGlobal = true;

            for (int index = 0; index < GetVectorCount(size); index++)
            {
                int rb = inst.SrcB == RegisterConsts.RegisterZeroIndex ? inst.SrcB : inst.SrcB + index;

                context.Store(storageKind, context.IAdd(addressLow, Const(offset + index * 4)), addressHigh, GetSrcReg(context, rb));
            }
        }

        private static void EmitAmpereAtomg(EmitterContext context, AmpereInstruction inst)
        {
            AtomSize size = (AtomSize)inst.GetField(73, 3);

            Require(inst, inst.GetBit(91) && (size == AtomSize.U32 || size == AtomSize.S32));

            (Operand addressLow, Operand addressHigh) = GetGlobalAddress(context, inst, hasUniform: true, 70, 64);

            Operand address = context.IAdd(addressLow, Const(inst.GetSignedField(40, 24)));

            context.Copy(GetDest(inst.Dest), EmitAtomicOp(context, StorageKind.GlobalMemory, (AtomOp)inst.GetField(87, 4), size, address, addressHigh, GetSrcReg(context, inst.SrcB)));
        }

        private static void EmitAmpereShfl(EmitterContext context, AmpereInstruction inst)
        {
            Require(inst, inst.GetField(58, 2) == 0);

            (Operand res, Operand valid) = context.Shuffle(GetSrcReg(context, inst.SrcA), GetSrcReg(context, inst.SrcB), Const(inst.GetField(40, 13)));

            context.Copy(GetDest(inst.Dest), res);
            context.Copy(GetPredicateDest(inst, 81), valid);
        }

        private static void EmitAmpereUvote(EmitterContext context, AmpereInstruction inst)
        {
            Operand pred = GetPredicate(context, inst.GetField(87, 3), inst.GetBit(90));

            Require(inst, inst.GetField(81, 3) == RegisterConsts.PredicateTrueIndex);

            context.Copy(GetUniformDest(inst), EmitBallot(context, pred));
        }

        private static void EmitAmpereLocalMemory(EmitterContext context, AmpereInstruction inst)
        {
            LsSize2 size = (LsSize2)inst.GetField(73, 3);
            int offset = inst.GetSignedField(40, 24);
            Operand address = GetSrcReg(context, inst.SrcA);

            if (inst.Opcode == AmpereOpcode.Ldl)
            {
                if (inst.GetBit(91))
                {
                    address = context.IAdd(address, GetUniformReg(inst.GetField(32, 6)));
                }

                EmitLoad(context, StorageKind.LocalMemory, size, address, inst.Dest, offset);
            }
            else
            {
                EmitStore(context, StorageKind.LocalMemory, size, address, inst.SrcB, offset);
            }
        }

        private static void EmitAmperePlop3(EmitterContext context, AmpereInstruction inst)
        {
            Require(inst, !inst.GetBit(67));

            Operand srcA = GetAmperePredicate(context, inst, 87);
            Operand srcB = GetAmperePredicate(context, inst, 77);
            Operand srcC = GetAmperePredicate(context, inst, 68);

            Operand p0Res = context.Copy(Lop3Expression.GetFromTruthTable(context, srcA, srcB, srcC, inst.GetField(64, 3) | (inst.GetField(72, 5) << 3)));
            Operand p1Res = context.Copy(Lop3Expression.GetFromTruthTable(context, srcA, srcB, srcC, inst.GetField(16, 8)));

            context.Copy(GetPredicateDest(inst, 81), p0Res);
            context.Copy(GetPredicateDest(inst, 84), p1Res);
        }

        private static SamplerType GetAmpereSamplerType(AmpereInstruction inst)
        {
            return inst.GetField(61, 3) switch
            {
                0 => SamplerType.Texture1D,
                1 => SamplerType.Texture2D,
                2 => SamplerType.Texture3D,
                3 => SamplerType.TextureCube,
                4 => SamplerType.Texture1D | SamplerType.Array,
                5 => SamplerType.Texture2D | SamplerType.Array,
                7 => SamplerType.TextureCube | SamplerType.Array,
                _ => throw new NotSupportedException($"The texture at 0x{inst.Address:X} has unsupported dimensions."),
            };
        }

        private static List<Operand> GetAmpereTexSources(EmitterContext context, AmpereInstruction inst, int firstCount, int secondCount)
        {
            List<Operand> sources = new();
            int count = firstCount + secondCount;
            int splitIndex = inst.GetBit(60) ? (count <= 2 ? 1 : 2) : firstCount;

            Require(inst, !inst.GetBit(60) || count <= 4);

            for (int index = 0; index < count; index++)
            {
                sources.Add(context.Copy(GetSrcReg(context, index < splitIndex ? inst.SrcA + index : inst.SrcB + index - splitIndex)));
            }

            return sources;
        }

        private static Operand[] GetAmpereTexDests(AmpereInstruction inst, int componentMask)
        {
            Operand[] dests = new Operand[BitOperations.PopCount((uint)componentMask)];

            for (int index = 0; index < dests.Length; index++)
            {
                int register = index < 2 ? inst.Dest : inst.SrcC;

                dests[index] = Register(register == RegisterConsts.RegisterZeroIndex ? register : register + (index & 1), RegisterType.Gpr);
            }

            return dests;
        }

        private static void EmitAmpereTex(EmitterContext context, AmpereInstruction inst)
        {
            bool isFetch = inst.Opcode == AmpereOpcode.Tld;
            bool hasOffset = inst.GetBit(76);
            bool hasDepthCompare = inst.GetBit(78);
            int lodMode = inst.GetField(87, 3);

            Require(inst, inst.GetField(81, 3) == RegisterConsts.PredicateTrueIndex && inst.GetField(54, 5) == AmpereOpcode.TextureCbufSlot);
            Require(inst, (lodMode == 0 || lodMode == 1 || lodMode == 2 || lodMode == 3) && !(isFetch && (hasOffset || hasDepthCompare || lodMode == 2)));

            SamplerType type = GetAmpereSamplerType(inst);
            TextureFlags flags = isFetch ? TextureFlags.IntCoords : TextureFlags.None;
            bool isArray = type.HasFlag(SamplerType.Array);
            bool hasLod = lodMode == 2 || lodMode == 3;
            int coordsCount = type.GetDimensions();

            List<Operand> registers = GetAmpereTexSources(context, inst, coordsCount + (isArray ? 1 : 0), (hasLod ? 1 : 0) + (hasOffset ? 1 : 0) + (hasDepthCompare ? 1 : 0));
            List<Operand> sources = registers.GetRange(isArray ? 1 : 0, coordsCount);
            bool is1DTo2D = Sample1DAs2D && (type & SamplerType.Mask) == SamplerType.Texture1D;

            if (is1DTo2D)
            {
                sources.Add(isFetch ? Const(0) : ConstF(0));

                type = SamplerType.Texture2D | (type & SamplerType.Array);
            }

            if (isArray)
            {
                sources.Add(registers[0]);
            }

            if (hasDepthCompare)
            {
                sources.Add(registers[^1]);

                type |= SamplerType.Shadow;
            }

            Operand lod = hasLod ? registers[coordsCount + (isArray ? 1 : 0)] : isFetch ? Const(0) : ConstF(0);

            if (lodMode == 1 || lodMode == 3)
            {
                sources.Add(lod);

                flags |= TextureFlags.LodLevel;
            }

            if (hasOffset)
            {
                for (int index = 0; index < coordsCount; index++)
                {
                    sources.Add(context.BitfieldExtractS32(registers[hasDepthCompare ? ^2 : ^1], Const(index * 4), Const(4)));
                }

                if (is1DTo2D)
                {
                    sources.Add(Const(0));
                }

                flags |= TextureFlags.Offset;
            }

            if (lodMode == 2)
            {
                sources.Add(lod);

                flags |= TextureFlags.LodBias;
            }

            int componentMask = inst.GetField(72, 4);

            EmitTextureSample(context, type, flags, inst.GetField(40, 14), componentMask, GetAmpereTexDests(inst, componentMask), sources.ToArray());
        }

        private static void EmitAmpereTld4(EmitterContext context, AmpereInstruction inst)
        {
            bool hasOffsets = inst.GetField(76, 2) == 2;

            Require(inst, inst.GetBit(60) && (hasOffsets || inst.GetField(76, 2) == 0) && !inst.GetBit(78) && inst.GetField(81, 3) == RegisterConsts.PredicateTrueIndex && inst.GetField(54, 5) == AmpereOpcode.TextureCbufSlot);

            SamplerType type = GetAmpereSamplerType(inst);

            Require(inst, type == SamplerType.Texture2D);

            int coordsCount = type.GetDimensions();
            List<Operand> registers = GetAmpereTexSources(context, inst, coordsCount, hasOffsets ? 2 : 0);
            List<Operand> sources = registers.GetRange(0, coordsCount);
            TextureFlags flags = TextureFlags.Gather;
            int componentMask = inst.GetField(72, 4);

            if (hasOffsets)
            {
                for (int index = 0; index < coordsCount * 4; index++)
                {
                    sources.Add(context.BitfieldExtractS32(registers[coordsCount + (index >> 2)], Const((index & 3) * 8), Const(6)));
                }

                flags |= TextureFlags.Offsets;
            }

            sources.Add(Const(inst.GetField(87, 2)));

            EmitTextureSample(context, type, flags, inst.GetField(40, 14), componentMask, GetAmpereTexDests(inst, componentMask), sources.ToArray());
        }

        private static void EmitAmpereSuatom(EmitterContext context, AmpereInstruction inst)
        {
            SuatomSize size = (SuatomSize)inst.GetField(73, 3);

            Require(inst, !inst.GetBit(72) && (size == SuatomSize.U32 || size == SuatomSize.S32) && inst.GetField(54, 5) == AmpereOpcode.TextureCbufSlot);

            EmitSuatom(context, (SuDim)inst.GetField(61, 3), (SuatomOp)inst.GetField(87, 4), size, inst.GetField(40, 14), inst.SrcA, inst.SrcB, inst.Dest, byteAddress: false, compareAndSwap: false);
        }

        private static void EmitAmpereSuld(EmitterContext context, AmpereInstruction inst)
        {
            Require(inst, (SuDim)inst.GetField(61, 3) == SuDim._2d && inst.GetField(54, 5) == AmpereOpcode.TextureCbufSlot);

            EmitSuld(context, CacheOpLd.Ca, SuDim._2d, 0, inst.GetField(40, 14), (SuRgba)inst.GetField(72, 4), inst.SrcA, inst.Dest, useComponents: true, byteAddress: false);
        }

        private static void EmitAmpereSust(EmitterContext context, AmpereInstruction inst)
        {
            Require(inst, (SuDim)inst.GetField(61, 3) == SuDim._2d && inst.GetField(72, 4) == 0xF && inst.GetField(54, 5) == AmpereOpcode.TextureCbufSlot);

            EmitSust(context, CacheOpSt.Wb, SuDim._2d, 0, inst.GetField(40, 14), (SuRgba)inst.GetField(72, 4), inst.SrcA, inst.SrcB, useComponents: true, byteAddress: false);
        }

        private static void EmitAmpereFadd(EmitterContext context, AmpereInstruction inst)
        {
            Operand res = context.FPAdd(GetFloatSrcA(context, inst), GetFloatMiddleSrc(context, inst));

            context.Copy(GetDest(inst.Dest), context.FPSaturate(res, inst.GetBit(77)));
        }

        private static void EmitAmpereFfma(EmitterContext context, AmpereInstruction inst)
        {
            Operand res = context.FPFusedMultiplyAdd(GetFloatSrcA(context, inst), GetFloatSrcB(context, inst), GetFloatSrcC(context, inst));

            context.Copy(GetDest(inst.Dest), context.FPSaturate(res, inst.GetBit(77)));
        }

        private static void EmitAmpereFmul(EmitterContext context, AmpereInstruction inst)
        {
            int scale = inst.GetField(84, 3) - 4;
            Operand srcA = GetFloatSrcA(context, inst);

            if (scale != 0)
            {
                srcA = context.FPMultiply(srcA, ConstF(MathF.ScaleB(1f, scale)));
            }

            Operand res = context.FPMultiply(srcA, GetFloatSrcB(context, inst));

            context.Copy(GetDest(inst.Dest), context.FPSaturate(res, inst.GetBit(77)));
        }

        private static void EmitAmpereFmnmx(EmitterContext context, AmpereInstruction inst)
        {
            Require(inst, inst.GetField(81, 2) == 0);

            Operand srcA = GetFloatSrcA(context, inst);
            Operand srcB = GetFloatSrcB(context, inst);

            context.Copy(GetDest(inst.Dest), context.ConditionalSelect(GetAmperePredicate(context, inst, 87), context.FPMinimum(srcA, srcB), context.FPMaximum(srcA, srcB)));
        }

        private static void EmitAmpereFrnd(EmitterContext context, AmpereInstruction inst)
        {
            Require(inst, inst.GetField(75, 2) == 2 && inst.GetField(84, 2) == 2);

            Operand src = GetFloatSrcB(context, inst);

            Operand res = (RoundMode2)inst.GetField(78, 2) switch
            {
                RoundMode2.Round => context.FPRound(src),
                RoundMode2.Floor => context.FPFloor(src),
                RoundMode2.Ceil => context.FPCeiling(src),
                _ => context.FPTruncate(src),
            };

            context.Copy(GetDest(inst.Dest), res);
        }

        private static void EmitAmpereFset(EmitterContext context, AmpereInstruction inst)
        {
            Operand comparison = GetFPComparison(context, (FComp)inst.GetField(76, 4), GetFloatSrcA(context, inst), GetFloatSrcB(context, inst));
            Operand res = GetPredLogicalOp(context, (BoolOp)inst.GetField(74, 2), comparison, GetAmperePredicate(context, inst, 87));

            context.Copy(GetDest(inst.Dest), context.ConditionalSelect(res, ConstF(1), ConstF(0)));
        }

        private static void EmitAmpereFsetp(EmitterContext context, AmpereInstruction inst)
        {
            BoolOp logicOp = (BoolOp)inst.GetField(74, 2);
            Operand pred = GetAmperePredicate(context, inst, 87);
            Operand res = GetFPComparison(context, (FComp)inst.GetField(76, 4), GetFloatSrcA(context, inst), GetFloatSrcB(context, inst));

            EmitAmperePredicates(context, inst, res, logicOp, pred);
        }

        private static void EmitAmperePredicates(EmitterContext context, AmpereInstruction inst, Operand res, BoolOp logicOp, Operand pred)
        {
            Operand p0Res = GetPredLogicalOp(context, logicOp, res, pred);
            Operand p1Res = GetPredLogicalOp(context, logicOp, context.BitwiseNot(res), pred);

            context.Copy(GetPredicateDest(inst, 81), p0Res);
            context.Copy(GetPredicateDest(inst, 84), p1Res);
        }

        private static void EmitAmpereF2i(EmitterContext context, AmpereInstruction inst)
        {
            bool isSmall = inst.GetField(75, 2) == 1;

            Require(inst, (isSmall || inst.GetField(75, 2) == 2) && inst.GetField(84, 2) == 2);

            IDstFmt dstType = isSmall ? (inst.GetBit(72) ? IDstFmt.S16 : IDstFmt.U16) : (inst.GetBit(72) ? IDstFmt.S32 : IDstFmt.U32);

            EmitF2I(context, DstFmt.F32, dstType, (RoundMode2)inst.GetField(78, 2), GetFloatSrcB(context, inst), inst.Dest, absolute: false, negate: false);
        }

        private static void EmitAmpereI2f(EmitterContext context, AmpereInstruction inst)
        {
            bool isByte = inst.GetField(84, 2) == 0;
            int byteIndex = HasMiddleModifiers(inst) ? inst.GetField(60, 2) : 0;

            Require(inst, inst.GetField(75, 2) == 2 && (isByte || (inst.GetField(84, 2) == 2 && byteIndex == 0)) && (!HasMiddleModifiers(inst) || inst.GetField(62, 2) == 0));

            Operand src = GetAluSrcB(context, inst);

            if (isByte)
            {
                src = inst.GetBit(74)
                    ? context.BitfieldExtractS32(src, Const(byteIndex * 8), Const(8))
                    : context.BitfieldExtractU32(src, Const(byteIndex * 8), Const(8));
            }

            context.Copy(GetDest(inst.Dest), inst.GetBit(74) ? context.IConvertS32ToFP32(src) : context.IConvertU32ToFP32(src));
        }

        private static void EmitAmpereMufu(EmitterContext context, AmpereInstruction inst)
        {
            Operand src = GetFloatSrcB(context, inst);

            Operand res = (MufuOp)inst.GetField(74, 6) switch
            {
                MufuOp.Cos => context.FPCosine(context.FPMultiply(src, ConstF(MathF.Tau))),
                MufuOp.Sin => context.FPSine(context.FPMultiply(src, ConstF(MathF.Tau))),
                MufuOp.Ex2 => context.FPExponentB2(src),
                MufuOp.Lg2 => context.FPLogarithmB2(src),
                MufuOp.Rcp => context.FPReciprocal(src),
                MufuOp.Rsq => context.FPReciprocalSquareRoot(src),
                MufuOp.Sqrt => context.FPSquareRoot(src),
                _ => throw new NotSupportedException($"The function at 0x{inst.Address:X} is unsupported."),
            };

            context.Copy(GetDest(inst.Dest), res);
        }

        private static void EmitAmpereIadd3(EmitterContext context, AmpereInstruction inst)
        {
            Operand srcA = GetAluSrcA(context, inst);
            Operand srcB = GetAluSrcB(context, inst);
            Operand srcC = GetAluSrcC(context, inst);
            bool isMiddleNegated = HasMiddleModifiers(inst) && inst.GetBit(63);
            bool negateB = IsSrcCInMiddle(inst) ? inst.GetBit(75) : isMiddleNegated;
            bool negateC = IsSrcCInMiddle(inst) ? isMiddleNegated : inst.GetBit(75);
            bool hasCarryOut = inst.GetField(81, 3) != RegisterConsts.PredicateTrueIndex || inst.GetField(84, 3) != RegisterConsts.PredicateTrueIndex;

            if (inst.GetBit(74))
            {
                Require(inst, !hasCarryOut);

                srcA = context.BitwiseNot(srcA, inst.GetBit(72));
                srcB = context.BitwiseNot(srcB, negateB);
                srcC = context.BitwiseNot(srcC, negateC);

                Operand res = context.IAdd(context.IAdd(srcA, srcB), srcC);

                foreach (int start in new[] { 87, 77 })
                {
                    if (!IsFalse(inst, start))
                    {
                        res = context.IAdd(res, context.ConditionalSelect(GetAmperePredicate(context, inst, start), Const(1), Const(0)));
                    }
                }

                context.Copy(GetAluDest(inst), res);

                return;
            }

            srcA = context.Copy(context.INegate(srcA, inst.GetBit(72)));
            srcB = context.Copy(context.INegate(srcB, negateB));
            srcC = context.Copy(context.INegate(srcC, negateC));

            Operand partial = context.IAdd(srcA, srcB);
            Operand sum = context.IAdd(partial, srcC);

            context.Copy(GetAluDest(inst), sum);

            if (hasCarryOut)
            {
                Require(inst, !inst.GetBit(72) && !negateB && !negateC);

                Operand carryA = context.ICompareLessUnsigned(partial, srcA);
                Operand carryB = context.ICompareLessUnsigned(sum, srcC);

                context.Copy(GetPredicateDest(inst, 81), context.BitwiseOr(carryA, carryB));
                context.Copy(GetPredicateDest(inst, 84), context.BitwiseAnd(carryA, carryB));
            }
        }

        private static void EmitAmpereImad(EmitterContext context, AmpereInstruction inst)
        {
            Require(inst, !inst.GetBit(72) && inst.GetField(81, 3) == RegisterConsts.PredicateTrueIndex && !(inst.GetBit(74) && HasMiddleModifiers(inst) && inst.GetBit(63)));

            bool isMiddleNegated = HasMiddleModifiers(inst) && inst.GetBit(63);
            Operand srcB = context.INegate(GetAluSrcB(context, inst), IsSrcCInMiddle(inst) ? inst.GetBit(75) : isMiddleNegated);
            Operand srcC = context.INegate(GetAluSrcC(context, inst), IsSrcCInMiddle(inst) ? isMiddleNegated : inst.GetBit(75));

            Operand res = context.IAdd(context.IMultiply(GetAluSrcA(context, inst), srcB), srcC);

            if (inst.GetBit(74))
            {
                Require(inst, !inst.GetBit(75));

                res = context.IAdd(res, context.ConditionalSelect(GetAmperePredicate(context, inst, 87), Const(1), Const(0)));
            }

            context.Copy(GetAluDest(inst), res);
        }

        private static void EmitAmpereImnmx(EmitterContext context, AmpereInstruction inst)
        {
            Operand srcA = GetAluSrcA(context, inst);
            Operand srcB = GetAluSrcB(context, inst);
            bool isSigned = inst.GetBit(73);

            Operand min = isSigned ? context.IMinimumS32(srcA, srcB) : context.IMinimumU32(srcA, srcB);
            Operand max = isSigned ? context.IMaximumS32(srcA, srcB) : context.IMaximumU32(srcA, srcB);

            context.Copy(GetAluDest(inst), context.ConditionalSelect(GetAmperePredicate(context, inst, 87), min, max));
        }

        private static void EmitAmpereIsetp(EmitterContext context, AmpereInstruction inst)
        {
            Require(inst, !inst.GetBit(72));

            Operand srcA = GetAluSrcA(context, inst);
            Operand srcB = GetAluSrcB(context, inst);
            bool isSigned = inst.GetBit(73);

            Operand res = (IComp)inst.GetField(76, 3) switch
            {
                IComp.F => Const(IrConsts.False),
                IComp.T => Const(IrConsts.True),
                IComp.Eq => context.ICompareEqual(srcA, srcB),
                IComp.Ne => context.ICompareNotEqual(srcA, srcB),
                IComp.Lt => isSigned ? context.ICompareLess(srcA, srcB) : context.ICompareLessUnsigned(srcA, srcB),
                IComp.Le => isSigned ? context.ICompareGreaterOrEqual(srcB, srcA) : context.ICompareLessOrEqualUnsigned(srcA, srcB),
                IComp.Gt => isSigned ? context.ICompareGreater(srcA, srcB) : context.ICompareGreaterUnsigned(srcA, srcB),
                _ => isSigned ? context.ICompareGreaterOrEqual(srcA, srcB) : context.ICompareGreaterOrEqualUnsigned(srcA, srcB),
            };

            EmitAmperePredicates(context, inst, res, (BoolOp)inst.GetField(74, 2), GetAmperePredicate(context, inst, 87));
        }

        private static void EmitAmpereLop3(EmitterContext context, AmpereInstruction inst)
        {
            Require(inst, !inst.GetBit(80) && IsFalse(inst, 87));

            Operand res = Lop3Expression.GetFromTruthTable(context, GetAluSrcA(context, inst), GetAluSrcB(context, inst), GetAluSrcC(context, inst), inst.GetField(72, 8));

            context.Copy(GetAluDest(inst), res);
            context.Copy(GetPredicateDest(inst, 81), context.ICompareNotEqual(res, Const(0)));
        }

        private static void EmitAmpereShf(EmitterContext context, AmpereInstruction inst)
        {
            int type = inst.GetField(73, 2);
            bool isSigned = type == 0 || type == 2;
            bool isRight = inst.GetBit(76);
            bool isHigh = inst.GetBit(80);
            Operand shift = GetAluSrcB(context, inst);

            if (isHigh && !isRight)
            {
                Require(inst, shift.Type == OperandType.Constant && shift.Value > 0 && shift.Value < 32);

                Operand high = context.ShiftLeft(GetAluSrcC(context, inst), shift);
                Operand low = context.ShiftRightU32(GetAluSrcA(context, inst), Const(32 - shift.Value));

                context.Copy(GetAluDest(inst), context.BitwiseOr(high, low));

                return;
            }

            Require(inst, isHigh || (IsSrcCZero(inst) && !IsSrcCInMiddle(inst)));

            Operand src = isHigh ? GetAluSrcC(context, inst) : GetAluSrcA(context, inst);

            if (inst.GetBit(75))
            {
                shift = context.BitwiseAnd(shift, Const(31));
            }

            Operand isInRange = context.ICompareLessUnsigned(shift, Const(32));
            Operand res;

            if (isRight && isHigh && isSigned)
            {
                res = context.ShiftRightS32(src, context.IMinimumU32(shift, Const(31)));
            }
            else
            {
                Operand shifted = isRight ? context.ShiftRightU32(src, shift) : context.ShiftLeft(src, shift);

                res = context.ConditionalSelect(isInRange, shifted, Const(0));
            }

            context.Copy(GetAluDest(inst), res);
        }

        private static void EmitAmpereLea(EmitterContext context, AmpereInstruction inst)
        {
            int shift = inst.GetField(75, 5);
            bool isHigh = inst.GetBit(80);
            bool hasCarryOut = inst.GetField(81, 3) != RegisterConsts.PredicateTrueIndex;
            bool isNegated = inst.GetBit(72);

            Require(inst, !inst.GetBit(74) && !(HasMiddleModifiers(inst) && inst.GetBit(63)) && !(isHigh && (shift == 0 || isNegated)) && !(hasCarryOut && isNegated));

            Operand src = GetAluSrcA(context, inst);
            Operand shifted = context.ShiftLeft(src, Const(shift));

            if (isHigh)
            {
                shifted = context.BitwiseOr(context.ShiftLeft(GetAluSrcC(context, inst), Const(shift)), context.ShiftRightU32(src, Const(32 - shift)));
            }

            Operand srcB = context.Copy(GetAluSrcB(context, inst));
            Operand res = context.IAdd(context.INegate(shifted, isNegated), srcB);

            context.Copy(GetAluDest(inst), res);

            if (hasCarryOut)
            {
                context.Copy(GetPredicateDest(inst, 81), context.ICompareLessUnsigned(res, srcB));
            }
        }

        private static void EmitAmpereFlo(EmitterContext context, AmpereInstruction inst)
        {
            Require(inst, inst.GetField(73, 2) == 0 && !(HasMiddleModifiers(inst) && inst.GetBit(63)));

            context.Copy(GetDest(inst.Dest), context.FindMSBU32(GetAluSrcB(context, inst)));
        }

        private static void EmitAmpereHadd2(EmitterContext context, AmpereInstruction inst)
        {
            int swizzle = inst.GetField(60, 4);

            Require(inst, inst.AluForm == 1 && inst.SrcA == RegisterConsts.RegisterZeroIndex && inst.GetBit(78) && !inst.GetBit(77) && (swizzle == HalfSwizzleLow || swizzle == HalfSwizzleHigh));

            Operand src = GetSrcReg(context, inst.SrcB);

            context.Copy(GetDest(inst.Dest), swizzle == HalfSwizzleLow ? context.UnpackHalf2x16Low(src) : context.UnpackHalf2x16High(src));
        }

        private static void EmitAmperePrmt(EmitterContext context, AmpereInstruction inst)
        {
            Require(inst, inst.AluForm == 4 && inst.GetField(72, 3) == 0);

            Operand srcA = GetSrcReg(context, inst.SrcA);
            Operand srcC = GetSrcReg(context, inst.SrcC);
            Operand res = Const(0);

            for (int index = 0; index < sizeof(int); index++)
            {
                int selector = (inst.Imm32 >> (index * 4)) & 0xF;

                Require(inst, selector < 8);

                Operand value = context.BitfieldExtractU32(selector < 4 ? srcA : srcC, Const((selector & 3) * 8), Const(8));

                res = context.BitwiseOr(res, context.ShiftLeft(value, Const(index * 8)));
            }

            context.Copy(GetDest(inst.Dest), res);
        }
    }
}
