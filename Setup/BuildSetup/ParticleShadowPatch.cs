using System.Buffers.Binary;

namespace BuildSetup
{
	public static class ParticleShadowPatch
	{
		private const string SHADOW_BLOCK = "ShadowBuff";
		private const uint MAP_SIZE_BITS = 0x44800000;
		private const ulong OPCODE_MASK = 0xFFF;
		private const ulong MOVE_CONSTANT_OPCODE = 0x802;
		private const ulong MOVE_UNIFORM_OPCODE = 0xA02;
		private const int INSTRUCTION_SIZE = 16;
		private const int UNIFORM_OFFSET_SHIFT = 40;
		private const int UNIFORM_SLOT_SHIFT = 54;
		private const int FIRST_UNIFORM_SLOT = 3;

		private static readonly string[] _shaders =
		[
			"post/shd_effect/normal_particle",
			"post/shd_effect/screen_particle",
			"post/shd_effect/string_particle",
			"post/shd_effect/strip_particle",
			"post/shd_effect/strip2_particle",
		];

		private static readonly string[] _mapSizeValues = ["gOfs2[0]", "gOfs3"];

		public static bool IsNeeded(string path)
		{
			return _shaders.Any(shader => path.StartsWith($"{shader}["));
		}

		public static void Apply(ShaderPermutation permutation)
		{
			if (permutation.UniformBlocks.FirstOrDefault(block => block.Name == SHADOW_BLOCK) is not ShaderBuffer shadowBlock)
			{
				return;
			}

			var programIndex = Array.FindIndex(permutation.Programs, program => program.Type == ShaderProgramType.Vertex);
			var program = permutation.Programs[programIndex];
			var offsets = new List<int>();

			for (int offset = 0; offset + INSTRUCTION_SIZE <= program.ProgramData.Length; offset += INSTRUCTION_SIZE)
			{
				var bits = BinaryPrimitives.ReadUInt64LittleEndian(program.ProgramData.AsSpan(offset));

				if ((bits & OPCODE_MASK) == MOVE_CONSTANT_OPCODE && bits >> 32 == MAP_SIZE_BITS)
				{
					offsets.Add(offset);
				}
			}

			if (offsets.Count == 0)
			{
				return;
			}

			if (offsets.Count != _mapSizeValues.Length)
			{
				throw new InvalidDataException("The shader has an unknown number of shadow map sizes");
			}

			var data = program.ProgramData.ToArray();
			var slot = shadowBlock.Bindings.First(binding => binding.Stage == (byte)program.Type).Register + FIRST_UNIFORM_SLOT;
			var values = permutation.Values.AsSpan(shadowBlock.FirstValueIndex, shadowBlock.ValueCount).ToArray();

			foreach (var (offset, name) in offsets.Zip(_mapSizeValues))
			{
				var instruction = data.AsSpan(offset);
				var bits = BinaryPrimitives.ReadUInt64LittleEndian(instruction) & uint.MaxValue & ~OPCODE_MASK;
				var valueOffset = values.First(value => value.Name == name).Offset;

				bits |= MOVE_UNIFORM_OPCODE | ((ulong)(valueOffset / sizeof(float)) << UNIFORM_OFFSET_SHIFT) | ((ulong)slot << UNIFORM_SLOT_SHIFT);

				BinaryPrimitives.WriteUInt64LittleEndian(instruction, bits);
			}

			permutation.Programs[programIndex] = new ShaderProgram
			{
				Type = program.Type,
				ControlData = program.ControlData,
				ProgramData = data,
			};
		}
	}
}
