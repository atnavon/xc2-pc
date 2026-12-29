using ShaderTranslator.IntermediateRepresentation;
using ShaderTranslator.StructuredIr;
using System;
using System.Collections.Generic;
using System.Globalization;
using System.Linq;

namespace ShaderTranslator.Translation
{
    class ResourceManager
    {
        private const int DefaultLocalMemorySize = 128;
        private const int DefaultSharedMemorySize = 4096;

        private static readonly string[] _stagePrefixes = new string[] { "cp", "vp", "tcp", "tep", "gp", "fp" };

        private readonly IGpuAccessor _gpuAccessor;
        private readonly ShaderStage _stage;
        private readonly string _stagePrefix;

        private readonly SetBindingPair[] _cbSlotToBindingMap;
        private readonly SetBindingPair[] _sbSlotToBindingMap;

        private readonly Dictionary<int, int> _sbSlots;
        private readonly Dictionary<int, int> _sbSlotsReverse;

        private readonly record struct TextureInfo(
            int CbufSlot, int Handle, TextureFormat Format, bool WriteBinding);

        private struct TextureMeta
        {
            public int Set;
            public int Binding;
            public bool AccurateType;
            public SamplerType Type;
            public TextureUsageFlags UsageFlags;
        }

        private readonly Dictionary<TextureInfo, TextureMeta> _usedTextures;
        private readonly Dictionary<TextureInfo, TextureMeta> _usedImages;

        public int LocalMemoryId { get; private set; }
        public int SharedMemoryId { get; private set; }

        public ShaderProperties Properties { get; }

        private const int ImmediateConstantBufferBinding = int.MaxValue;

        private readonly int _immediateConstantBufferSize;

        public ResourceManager(ShaderStage stage, IGpuAccessor gpuAccessor, int immediateConstantBufferSize)
        {
            _gpuAccessor = gpuAccessor;
            _immediateConstantBufferSize = immediateConstantBufferSize;
            Properties = new();
            _stage = stage;
            _stagePrefix = GetShaderStagePrefix(stage);

            _cbSlotToBindingMap = new SetBindingPair[18];
            _sbSlotToBindingMap = new SetBindingPair[16];
            _cbSlotToBindingMap.AsSpan().Fill(new(-1, -1));
            _sbSlotToBindingMap.AsSpan().Fill(new(-1, -1));

            _sbSlots = new();
            _sbSlotsReverse = new();

            _usedTextures = new();
            _usedImages = new();

            LocalMemoryId = -1;
            SharedMemoryId = -1;
        }

        public void SetCurrentLocalMemory(int size, bool isUsed)
        {
            if (isUsed)
            {
                if (size <= 0)
                {
                    size = DefaultLocalMemorySize;
                }

                var lmem = new MemoryDefinition(AggregateType.Array | AggregateType.U32, BitUtils.DivRoundUp(size, sizeof(uint)));

                LocalMemoryId = Properties.AddLocalMemory(lmem);
            }
            else
            {
                LocalMemoryId = -1;
            }
        }

        public void SetCurrentSharedMemory(int size, bool isUsed)
        {
            if (isUsed)
            {
                if (size <= 0)
                {
                    size = DefaultSharedMemorySize;
                }

                var smem = new MemoryDefinition(AggregateType.Array | AggregateType.U32, BitUtils.DivRoundUp(size, sizeof(uint)));

                SharedMemoryId = Properties.AddSharedMemory(smem);
            }
            else
            {
                SharedMemoryId = -1;
            }
        }

        public int GetConstantBufferBinding(int slot)
        {
            SetBindingPair setAndBinding = _cbSlotToBindingMap[slot];
            if (setAndBinding.Binding < 0)
            {
                string slotNumber = slot.ToString(CultureInfo.InvariantCulture);
                string name;
                int size;

                if (slot == Constants.ImmediateConstantBufferSlot)
                {
                    setAndBinding = new SetBindingPair(0, ImmediateConstantBufferBinding);
                    name = $"{_stagePrefix}_c{slotNumber}";
                    size = _immediateConstantBufferSize;
                    Properties.ImmediateConstantBufferBinding = setAndBinding.Binding;
                }
                else
                {
                    setAndBinding = _gpuAccessor.CreateConstantBufferBinding(slot);
                    if (!_gpuAccessor.QueryConstantBufferName(slot, out name))
                    {
                        name = $"{_stagePrefix}_c{slotNumber}";
                    }
                    size = _gpuAccessor.QueryConstantBufferSize(slot);
                }

                _cbSlotToBindingMap[slot] = setAndBinding;
                AddNewConstantBuffer(setAndBinding.SetIndex, setAndBinding.Binding, name, size);
            }

            return setAndBinding.Binding;
        }

        public bool TryGetStorageBufferBinding(int sbCbSlot, int sbCbOffset, out int binding)
        {
            if (!TryGetSbSlot((byte)sbCbSlot, (ushort)sbCbOffset, out int slot))
            {
                binding = 0;
                return false;
            }

            SetBindingPair setAndBinding = _sbSlotToBindingMap[slot];

            if (setAndBinding.Binding < 0)
            {
                setAndBinding = _gpuAccessor.CreateStorageBufferBinding(slot);
                _sbSlotToBindingMap[slot] = setAndBinding;
                string slotNumber = slot.ToString(CultureInfo.InvariantCulture);
                string name;
                if (!_gpuAccessor.QueryStorageBufferName(slot, out name))
                {
                    name = $"{_stagePrefix}_s{slotNumber}";
                }
                AddNewStorageBuffer(setAndBinding.SetIndex, setAndBinding.Binding, name);
            }

            binding = setAndBinding.Binding;
            return true;
        }

        private bool TryGetSbSlot(byte sbCbSlot, ushort sbCbOffset, out int slot)
        {
            int key = PackSbCbInfo(sbCbSlot, sbCbOffset);

            if (!_sbSlots.TryGetValue(key, out slot))
            {
                int baseOffset;

                switch (_stage)
                {
                    case ShaderStage.Fragment:
                        baseOffset = 324;
                        break;
                    case ShaderStage.Vertex:
                        baseOffset = 68;
                        break;
                    case ShaderStage.Compute:
                        baseOffset = 196;
                        break;
                    default:
                        throw new NotSupportedException();
                }

                slot = (sbCbOffset - baseOffset) / 4;

                if (slot >= _sbSlotToBindingMap.Length)
                {
                    return false;
                }

                _sbSlots.Add(key, slot);
                _sbSlotsReverse.Add(slot, key);
            }

            return true;
        }

        public bool TryGetConstantBufferSlot(int binding, out int slot)
        {
            for (slot = 0; slot < _cbSlotToBindingMap.Length; slot++)
            {
                if (_cbSlotToBindingMap[slot].Binding == binding)
                {
                    return true;
                }
            }

            slot = 0;
            return false;
        }

        public SetBindingPair GetTextureOrImageBinding(
            Instruction inst,
            SamplerType type,
            TextureFormat format,
            TextureFlags flags,
            int cbufSlot,
            int handle)
        {
            inst &= Instruction.Mask;
            bool isImage = inst.IsImage();
            bool isWrite = inst.IsImageStore();
            bool accurateType = !inst.IsTextureQuery();
            bool coherent = flags.HasFlag(TextureFlags.Coherent);

            if (!isImage)
            {
                format = TextureFormat.Unknown;
            }

            return GetTextureOrImageBinding(
                cbufSlot,
                handle,
                type,
                format,
                isImage,
                isWrite,
                accurateType,
                coherent);
        }

        private SetBindingPair GetTextureOrImageBinding(
            int cbufSlot,
            int handle,
            SamplerType type,
            TextureFormat format,
            bool isImage,
            bool write,
            bool accurateType,
            bool coherent)
        {
            var dict = isImage ? _usedImages : _usedTextures;

            var usageFlags = TextureUsageFlags.None;

            if (write)
            {
                usageFlags |= TextureUsageFlags.ImageStore;
            }

            if (coherent)
            {
                usageFlags |= TextureUsageFlags.ImageCoherent;
            }

            bool isSeparateWrite = isImage && write && _gpuAccessor.CreateImageBinding(handle, true) != _gpuAccessor.CreateImageBinding(handle, false);

            var info = new TextureInfo(cbufSlot, handle, format, isSeparateWrite);
            var meta = new TextureMeta()
            {
                AccurateType = accurateType,
                Type = type,
                UsageFlags = usageFlags,
            };

            int setIndex;
            int binding;

            if (dict.TryGetValue(info, out var existingMeta))
            {
                meta = MergeTextureMeta(meta, existingMeta);
                dict[info] = meta;
                setIndex = existingMeta.Set;
                binding = existingMeta.Binding;
            }
            else
            {
                SetBindingPair setAndBinding = isImage
                    ? _gpuAccessor.CreateImageBinding(handle, write)
                    : _gpuAccessor.CreateTextureBinding(handle);

                setIndex = setAndBinding.SetIndex;
                binding = setAndBinding.Binding;

                meta.Set = setIndex;
                meta.Binding = binding;

                if (isImage)
                {
                    meta.UsageFlags |= MarkAliasedImages(info, meta);
                }

                dict.Add(info, meta);
            }

            string name;

            if (isImage)
            {
                if (!_gpuAccessor.QueryImageName(handle, out name))
                {
                    name = cbufSlot < 0
                        ? $"{_stagePrefix}_i_tcb_{handle:X}_{format.ToGlslFormat()}"
                        : $"{_stagePrefix}_i_cb{cbufSlot}_{handle:X}_{format.ToGlslFormat()}";
                }
                else
                {
                    string formatString = format.ToGlslFormat();

                    if (!string.IsNullOrEmpty(formatString))
                    {
                        name += $"_{format.ToGlslFormat()}";
                    }
                }
            }
            else
            {
                if (!_gpuAccessor.QueryTextureName(handle, out name))
                {
                    name = cbufSlot < 0 ? $"{_stagePrefix}_t_tcb_{handle:X}" : $"{_stagePrefix}_t_cb{cbufSlot}_{handle:X}";
                }
            }

            var definition = new TextureDefinition(
                setIndex,
                binding,
                name,
                meta.Type,
                info.Format,
                meta.UsageFlags);

            if (isImage)
            {
                Properties.AddOrUpdateImage(definition);
            }
            else
            {
                Properties.AddOrUpdateTexture(definition);
            }

            return new SetBindingPair(setIndex, binding);
        }

        private TextureUsageFlags MarkAliasedImages(TextureInfo info, TextureMeta meta)
        {
            var flags = TextureUsageFlags.None;

            foreach (var (otherInfo, otherMeta) in _usedImages.ToArray())
            {
                if (otherMeta.Set == meta.Set && otherMeta.Binding == meta.Binding)
                {
                    throw new NotSupportedException(
                        $"Image 0x{info.Handle:X} is accessed as {otherInfo.Format} and {info.Format} through the same binding {meta.Binding}.");
                }

                if (otherInfo.CbufSlot == info.CbufSlot && otherInfo.Handle == info.Handle)
                {
                    flags |= TextureUsageFlags.ImageAliased;

                    if (!otherMeta.UsageFlags.HasFlag(TextureUsageFlags.ImageAliased))
                    {
                        var otherDefinition = Properties.Images[new(otherMeta.Set, otherMeta.Binding)];

                        _usedImages[otherInfo] = otherMeta with { UsageFlags = otherMeta.UsageFlags | TextureUsageFlags.ImageAliased };
                        Properties.AddOrUpdateImage(new TextureDefinition(
                            otherDefinition.Set,
                            otherDefinition.Binding,
                            otherDefinition.Name,
                            otherDefinition.Type,
                            otherDefinition.Format,
                            otherDefinition.Flags | TextureUsageFlags.ImageAliased));
                    }
                }
            }

            return flags;
        }

        private static TextureMeta MergeTextureMeta(TextureMeta meta, TextureMeta existingMeta)
        {
            meta.Set = existingMeta.Set;
            meta.Binding = existingMeta.Binding;
            meta.UsageFlags |= existingMeta.UsageFlags;

            if (existingMeta.AccurateType)
            {
                meta.AccurateType = true;
                meta.Type = existingMeta.Type;
            }

            return meta;
        }

        public void SetUsedConstantBufferBinding(int binding)
        {
            Properties.UsedConstantBufferBindings.Add(binding);
        }

        private void AddNewConstantBuffer(int setIndex, int binding, string name, int size)
        {
            StructureType type = new(new[]
            {
                new StructureField(AggregateType.Array | AggregateType.Vector4 | AggregateType.FP32, "data", size / 16),
            });

            Properties.AddOrUpdateConstantBuffer(new(BufferLayout.Std140, setIndex, binding, name, type));
        }

        private void AddNewStorageBuffer(int setIndex, int binding, string name)
        {
            StructureType type = new(new[]
            {
                new StructureField(AggregateType.Array | AggregateType.U32, "data", 0),
            });

            Properties.AddOrUpdateStorageBuffer(new(BufferLayout.Std430, setIndex, binding, name, type));
        }

        public static string GetShaderStagePrefix(ShaderStage stage)
        {
            uint index = (uint)stage;

            return index >= _stagePrefixes.Length ? "invalid" : _stagePrefixes[index];
        }

        private static int PackSbCbInfo(int sbCbSlot, int sbCbOffset)
        {
            return sbCbOffset | (sbCbSlot << 16);
        }
    }
}
