namespace BuildSetup
{
	public class ShaderList
	{
		private const int SHADER_ALIGNMENT = 4;
		private const int CONTROL_SECTION_ALIGNMENT = 8;
		private const int PROGRAM_SECTION_ALIGNMENT = 4096;

		public uint Tag { get; }
		public ShaderCategory[] Categories { get; }
		public List<Shader> Shaders { get; } = [];

		public ShaderList(ReadOnlySpan<byte> data)
		{
			var header = Utils.Read<ShaderListHeader>(data, 0);

			if (header.Magic != ShaderListHeader.SPCH_MAGIC)
			{
				throw new InvalidDataException("Not a shader list");
			}

			var shaderTable = Utils.ReadArray<ShaderTableItem>(data, header.ShaderTableOffset, header.ShaderCount);
			var nameTable = Utils.ReadArray<int>(data, header.NameTableOffset, header.ShaderCount);

			Tag = header.Tag;
			Categories = Utils.ReadArray<ShaderCategory>(data, header.CategoriesOffset, header.CategoryCount);

			for (int i = 0; i < header.ShaderCount; ++i)
			{
				Shaders.Add(new Shader(data[(header.ShaderSectionOffset + shaderTable[i].ShaderOffset)..], data[header.ControlSectionOffset..], data[header.ProgramSectionOffset..])
				{
					Name = Utils.ReadString(data[nameTable[i]..]),
					FetchType = shaderTable[i].FetchType,
					FetchMode = shaderTable[i].FetchMode,
				});
			}
		}

		public void Add(int categoryIndex, Shader shader)
		{
			Shaders.Insert(Categories[categoryIndex].FirstShaderIndex + Categories[categoryIndex].ShaderCount, shader);
			Categories[categoryIndex].ShaderCount++;

			for (int i = categoryIndex + 1; i < Categories.Length; ++i)
			{
				Categories[i].FirstShaderIndex++;
			}
		}

		public byte[] Save()
		{
			var header = new ShaderListHeader
			{
				Magic = ShaderListHeader.SPCH_MAGIC,
				Version = ShaderListHeader.VERSION,
				ShaderCount = Shaders.Count,
				CategoryCount = Categories.Length,
				Tag = Tag,
			};

			var shaderTable = new ShaderTableItem[Shaders.Count];
			var controlWriter = new StructWriter();
			var programWriter = new StructWriter();
			var writer = new StructWriter();

			writer.Skip<ShaderListHeader>(1);

			header.ShaderTableOffset = writer.Skip<ShaderTableItem>(Shaders.Count);
			header.CategoriesOffset = writer.Write<ShaderCategory>(Categories);
			header.NameTableOffset = writer.Skip<int>(Shaders.Count);

			var nameTable = Shaders.Select(shader => writer.WriteString(shader.Name)).ToArray();

			header.ShaderSectionOffset = writer.Align(SHADER_ALIGNMENT);

			for (int i = 0; i < shaderTable.Length; ++i)
			{
				shaderTable[i].ShaderOffset = writer.Align(SHADER_ALIGNMENT) - header.ShaderSectionOffset;
				shaderTable[i].FetchType = Shaders[i].FetchType;
				shaderTable[i].FetchMode = Shaders[i].FetchMode;

				writer.Write<byte>(Shaders[i].Save(controlWriter, programWriter));
			}

			header.ShaderSectionSize = writer.Size - header.ShaderSectionOffset;
			header.ControlSectionOffset = writer.Align(CONTROL_SECTION_ALIGNMENT);
			header.ControlSectionSize = controlWriter.Size;

			writer.Write<byte>(controlWriter.ToArray());

			header.ProgramSectionOffset = writer.Align(PROGRAM_SECTION_ALIGNMENT);
			header.ProgramSectionSize = Utils.AlignUp(Utils.AlignUp(programWriter.Size, PROGRAM_SECTION_ALIGNMENT) + 1, PROGRAM_SECTION_ALIGNMENT);

			writer.Write<byte>(programWriter.ToArray());

			writer.WriteAt<ShaderListHeader>([header], 0);
			writer.WriteAt<ShaderTableItem>(shaderTable, header.ShaderTableOffset);
			writer.WriteAt<int>(nameTable, header.NameTableOffset);

			return writer.ToArray();
		}
	}
}
