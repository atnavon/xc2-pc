using System.Buffers.Binary;

namespace BuildSetup
{
	public static class AmbientOcclusionPatch
	{
		private const string SHADER = "post/shd_post/tssao_ssao";
		private const string NORMAL_TEXTURE = "gTNom";
		private const ulong OPCODE_MASK = 0xFFF;
		private const ulong MULTIPLY_OPCODE = 0x220;
		private const int INSTRUCTION_SIZE = 16;
		private const int SOURCE_B_SHIFT = 32;
		private const int NEGATE_SOURCE_A_BYTE = 9;
		private const int NORMAL_SIZE = 3;

		public static bool IsNeeded(string path)
		{
			return path.StartsWith($"{SHADER}[");
		}

		public static void Apply(ShaderPermutation permutation)
		{
			if (permutation.Textures.Any(texture => texture.Name == NORMAL_TEXTURE))
			{
				return;
			}

			var programIndex = Array.FindIndex(permutation.Programs, program => program.Type == ShaderProgramType.Fragment);
			var program = permutation.Programs[programIndex];
			var offsets = new List<int>();

			for (int offset = 0; offset + (INSTRUCTION_SIZE * NORMAL_SIZE) <= program.ProgramData.Length; offset += INSTRUCTION_SIZE)
			{
				var instructions = Enumerable.Range(0, NORMAL_SIZE).Select(i => BinaryPrimitives.ReadUInt64LittleEndian(program.ProgramData.AsSpan(offset + (i * INSTRUCTION_SIZE)))).ToArray();

				if (instructions.All(bits => (bits & OPCODE_MASK) == MULTIPLY_OPCODE && bits >> SOURCE_B_SHIFT == instructions[0] >> SOURCE_B_SHIFT))
				{
					offsets.Add(offset);
				}
			}

			if (offsets.Count != 1)
			{
				throw new InvalidDataException("The normal of the ambient occlusion shader was not found");
			}

			var data = program.ProgramData.ToArray();

			data[offsets[0] + INSTRUCTION_SIZE + NEGATE_SOURCE_A_BYTE] ^= 1;

			permutation.Programs[programIndex] = new ShaderProgram
			{
				Type = program.Type,
				ControlData = program.ControlData,
				ProgramData = data,
			};
		}
	}
}
