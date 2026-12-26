namespace BuildSetup
{
	public record struct ShaderDeclaration(string Name, int MaxValue, int IndexMultiplier);

	public class Shader
	{
		private const int PERMUTATION_ALIGNMENT = 4;

		public required string Name { get; init; }

		public ushort FetchType { get; init; }
		public ushort FetchMode { get; init; }
		public int ShaderMode { get; init; }
		public ShaderDeclaration[] Declarations { get; init; } = [];
		public ShaderPermutation[] Permutations { get; init; } = [];

		public Shader()
		{
		}

		public Shader(ReadOnlySpan<byte> data, ReadOnlySpan<byte> controlSection, ReadOnlySpan<byte> programSection)
		{
			var header = Utils.Read<ShaderHeader>(data, 0);

			if (header.Magic != ShaderHeader.TCLS_MAGIC || (header.Version & 0xFFF0) != 0x1000)
			{
				throw new InvalidDataException("Not a shader");
			}

			var declarations = Utils.ReadArray<ShaderDeclarationItem>(data, header.DeclarationsOffset, header.DeclarationCount);
			var permutationTable = Utils.ReadArray<ShaderPermutationTableItem>(data, header.PermutationTableOffset, header.PermutationCount);
			var dataTable = Utils.ReadArray<ShaderDataTableItem>(data, header.DataTableOffset, header.PermutationCount);

			ShaderMode = header.ShaderMode;
			Declarations = new ShaderDeclaration[header.DeclarationCount];
			Permutations = new ShaderPermutation[header.PermutationCount];

			for (int i = 0; i < declarations.Length; ++i)
			{
				Declarations[i] = new ShaderDeclaration(Utils.ReadString(data[declarations[i].NameOffset..]), declarations[i].MaxValue, declarations[i].IndexMultiplier);
			}

			for (int i = 0; i < Permutations.Length; ++i)
			{
				Permutations[i] = new ShaderPermutation(
					data.Slice(permutationTable[i].PermutationOffset, permutationTable[i].PermutationSize),
					controlSection[(header.ControlSectionOffset + dataTable[i].ControlDataOffset)..],
					programSection[(header.ProgramSectionOffset + dataTable[i].ProgramDataOffset)..]);
			}
		}

		public byte[] Save(StructWriter controlWriter, StructWriter programWriter)
		{
			var header = new ShaderHeader
			{
				Magic = ShaderHeader.TCLS_MAGIC,
				Version = ShaderHeader.VERSION,
				DeclarationCount = Declarations.Length,
				PermutationCount = Permutations.Length,
				ShaderMode = ShaderMode,
				ControlSectionOffset = controlWriter.Size,
				ProgramSectionOffset = programWriter.Size,
			};

			var permutationTable = new ShaderPermutationTableItem[Permutations.Length];
			var dataTable = new ShaderDataTableItem[Permutations.Length];
			var writer = new StructWriter();

			writer.Skip<ShaderHeader>(1);

			header.DeclarationsOffset = writer.Skip<ShaderDeclarationItem>(Declarations.Length);
			header.PermutationTableOffset = writer.Skip<ShaderPermutationTableItem>(Permutations.Length);
			header.DataTableOffset = writer.Skip<ShaderDataTableItem>(Permutations.Length);

			var declarations = Declarations.Select(declaration => new ShaderDeclarationItem
			{
				MaxValue = declaration.MaxValue,
				IndexMultiplier = declaration.IndexMultiplier,
				NameOffset = writer.WriteString(declaration.Name),
			}).ToArray();

			header.PermutationSectionOffset = writer.Align(PERMUTATION_ALIGNMENT);

			for (int i = 0; i < Permutations.Length; ++i)
			{
				dataTable[i].ControlDataOffset = controlWriter.Size - header.ControlSectionOffset;
				dataTable[i].ProgramDataOffset = programWriter.Size - header.ProgramSectionOffset;

				var permutationData = Permutations[i].Save(controlWriter, programWriter);

				permutationTable[i].PermutationOffset = writer.Align(PERMUTATION_ALIGNMENT);
				permutationTable[i].PermutationSize = permutationData.Length;

				writer.Write<byte>(permutationData);
			}

			header.PermutationSectionSize = writer.Size - header.PermutationSectionOffset;
			header.ControlSectionSize = controlWriter.Size - header.ControlSectionOffset;
			header.ProgramSectionSize = programWriter.Size - header.ProgramSectionOffset;

			writer.WriteAt<ShaderHeader>([header], 0);
			writer.WriteAt<ShaderDeclarationItem>(declarations, header.DeclarationsOffset);
			writer.WriteAt<ShaderPermutationTableItem>(permutationTable, header.PermutationTableOffset);
			writer.WriteAt<ShaderDataTableItem>(dataTable, header.DataTableOffset);

			return writer.ToArray();
		}
	}
}
