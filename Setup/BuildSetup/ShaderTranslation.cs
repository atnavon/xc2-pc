using ShaderTranslator;
using ShaderTranslator.CodeGen;
using ShaderTranslator.Translation;
using System.Buffers.Binary;

namespace BuildSetup
{
	public static class ShaderTranslation
	{
		public const uint KEY_VERSION = 1;

		private const ulong FNV_OFFSET_BASIS = 0xCBF29CE484222325;
		private const ulong FNV_PRIME = 0x100000001B3;

		private static ulong Fnv1a64(ulong hash, ReadOnlySpan<byte> data)
		{
			foreach (byte value in data)
			{
				hash ^= value;
				hash *= FNV_PRIME;
			}

			return hash;
		}

		private static ulong Fnv1a64(ulong hash, uint value)
		{
			Span<byte> bytes = stackalloc byte[sizeof(uint)];

			BinaryPrimitives.WriteUInt32LittleEndian(bytes, value);

			return Fnv1a64(hash, bytes);
		}

		public static ulong GetKey(ShaderPermutation permutation)
		{
			ulong hash = Fnv1a64(FNV_OFFSET_BASIS, KEY_VERSION);

			foreach (var program in permutation.Programs)
			{
				hash = Fnv1a64(hash, (uint)program.Type);
				hash = Fnv1a64(hash, (uint)program.ProgramData.Length);
				hash = Fnv1a64(hash, program.ProgramData);
				hash = Fnv1a64(hash, (uint)program.ControlData.Length);
				hash = Fnv1a64(hash, program.ControlData);
			}

			return hash;
		}

		public static string FormatKey(ulong key)
		{
			return key.ToString("x16");
		}

		private static readonly int[] _stageOrder = [0, 4, 3, 1, 2, 5];

		public static void RemapShader(ShaderPermutation permutation)
		{
			var anyRemapped = false;
			var locations = new sbyte[32];

			for (int i = 0; i < 32; ++i)
			{
				locations[i] = -1;
			}

			for (int i = 0; i < permutation.Textures.Length; ++i)
			{
				var texture = permutation.Textures[i];

				if (locations[texture.Location] == -1)
				{
					locations[texture.Location] = (sbyte)i;
				}
			}

			for (int i = 0; i < permutation.Textures.Length; ++i)
			{
				var texture = permutation.Textures[i];

				if (locations[texture.Location] != i)
				{
					int newLocation = -1;

					for (int j = 0; j < 32; ++j)
					{
						if (locations[j] == -1)
						{
							newLocation = j;
							break;
						}
					}

					if (newLocation == -1)
					{
						throw new InvalidDataException("There is no free texture location");
					}

					texture.Location = (byte)newLocation;
					locations[newLocation] = (sbyte)i;
					anyRemapped = true;

					break;
				}
			}

			if (anyRemapped)
			{
				var locationCount = permutation.Textures.Select(t => t.Location + 1).Max();

				permutation.TextureSlots = locations.Take(locationCount).ToArray();
			}
		}

		public static byte[]?[] TranslateSpirv(ShaderPermutation permutation, bool isEarlyZDisabled, ISet<string> messages)
		{
			var stages = new byte[]?[(int)ShaderProgramType.Count];
			var orderedPrograms = permutation.Programs.OrderByDescending(t => _stageOrder[(int)t.Type]);
			var translationOptions = new TranslationOptions(isEarlyZDisabled ? TranslationFlags.ForceLateDepthTest : TranslationFlags.None);
			var contexts = new List<(ShaderProgram Program, TranslatorContext Context)>();
			TranslatorContext? nextStage = null;

			RemapShader(permutation);

			foreach (var program in orderedPrograms)
			{
				var gpu = new FakeGpuAccessor()
				{
					Program = program,
					Permutation = permutation,
					Messages = messages,
				};

				var context = Translator.CreateContext(program.ProgramData, program.ControlData, gpu, translationOptions);

				if (nextStage != null)
				{
					context.SetNextStage(nextStage);
				}

				nextStage = context;
				contexts.Add((program, context));
			}

			foreach (var (program, context) in contexts)
			{
				stages[(int)program.Type] = context.Translate().BinaryCode;
			}

			return stages;
		}
	}

	class FakeGpuAccessor : IGpuAccessor
	{
		public required ShaderProgram Program { get; init; }
		public required ShaderPermutation Permutation { get; init; }
		public required ISet<string> Messages { get; init; }

		private const int DESCRIPTOR_SET = 0;
		private const int FIRST_UNIFORM_SLOT = 3;
		private const string FUR_LAYER_INPUT = "vFurAlpha";

		void ILogger.Log(string message)
		{
			Messages.Add($"{Program.Type}: {message}");
		}

		uint IGpuAccessor.QueryConstantBufferUse()
		{
			return 0xffff;
		}

		int IGpuAccessor.QueryConstantBufferSize(int slot)
		{
			if (slot < 3)
			{
				throw new NotSupportedException($"Constant buffer {slot} isn't one of the game's uniform blocks.");
			}

			int register = slot - 3;

			foreach (var uniformBlock in Permutation.UniformBlocks)
			{
				foreach (var binding in uniformBlock.Bindings)
				{
					if (binding.Stage == (byte)Program.Type && binding.Register == register)
					{
						return Utils.AlignUp(uniformBlock.Size, 16);
					}
				}
			}

			throw new NotSupportedException($"Constant buffer {slot} isn't one of the game's uniform blocks.");
		}

		bool IGpuAccessor.QueryInputAttributeInstanceIndex(int index)
		{
			return Permutation.Inputs.Any(input => input.Name == FUR_LAYER_INPUT && input.Location == index);
		}

		bool IGpuAccessor.QueryInputAttributeConstantBuffer(int index, out int slot, out int offset)
		{
			slot = 0;
			offset = 0;

			var name = Permutation.Inputs.FirstOrDefault(input => input.Location == index).Name;

			if (name == null)
			{
				return false;
			}

			foreach (var uniformBlock in Permutation.UniformBlocks)
			{
				foreach (var value in Permutation.Values.AsSpan(uniformBlock.FirstValueIndex, uniformBlock.ValueCount))
				{
					if (value.Name == name)
					{
						slot = uniformBlock.Bindings.First(binding => binding.Stage == (byte)Program.Type).Register + FIRST_UNIFORM_SLOT;
						offset = (int)value.Offset;

						return true;
					}
				}
			}

			return false;
		}

		SetBindingPair IGpuAccessor.CreateConstantBufferBinding(int index)
		{
			if (index < 3)
			{
				throw new NotSupportedException($"Constant buffer {index} isn't one of the game's uniform blocks.");
			}

			int register = index - 3;

			foreach (var uniformBlock in Permutation.UniformBlocks)
			{
				foreach (var binding in uniformBlock.Bindings)
				{
					if (binding.Stage == (byte)Program.Type && binding.Register == register)
					{
						return new SetBindingPair(DESCRIPTOR_SET, uniformBlock.Location);
					}
				}
			}

			throw new InvalidDataException("The shader uses a resource that it does not declare");
		}

		SetBindingPair IGpuAccessor.CreateStorageBufferBinding(int index)
		{
			int register = index;

			foreach (var storageBuffer in Permutation.StorageBuffers)
			{
				foreach (var binding in storageBuffer.Bindings)
				{
					if (binding.Stage == (byte)Program.Type && binding.Register == register)
					{
						return new SetBindingPair(DESCRIPTOR_SET, storageBuffer.Location);
					}
				}
			}

			throw new InvalidDataException("The shader uses a resource that it does not declare");
		}

		SetBindingPair IGpuAccessor.CreateTextureBinding(int handle)
		{
			var register = (handle / 2) - 4;

			foreach (var texture in Permutation.Textures)
			{
				foreach (var binding in texture.Bindings)
				{
					if (binding.Stage == (byte)Program.Type && binding.Register == register)
					{
						return new SetBindingPair(DESCRIPTOR_SET, texture.Location);
					}
				}
			}

			throw new InvalidDataException("The shader uses a resource that it does not declare");
		}

		SetBindingPair IGpuAccessor.CreateImageBinding(int handle, bool isStore)
		{
			var register = (handle / 2) - 36;

			foreach (var image in Permutation.Images)
			{
				foreach (var binding in image.Bindings)
				{
					if (binding.Stage == (byte)Program.Type && binding.Register == register)
					{
						if (isStore || Translator.IsAmpereProgram(Program.ControlData))
						{
							return new SetBindingPair(DESCRIPTOR_SET, image.Location * 2 + 1);
						}
						else
						{
							return new SetBindingPair(DESCRIPTOR_SET, image.Location * 2);
						}
					}
				}
			}

			throw new InvalidDataException("The shader uses a resource that it does not declare");
		}
	}
}
