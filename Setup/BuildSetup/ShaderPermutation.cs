using System.Runtime.InteropServices;

namespace BuildSetup
{
	public class ShaderProgram
	{
		public required ShaderProgramType Type { get; init; }
		public required byte[] ControlData { get; init; }
		public required byte[] ProgramData { get; init; }
	}

	public class ShaderBuffer
	{
		public required string Name { get; init; }
		public required short ValueCount { get; init; }
		public required ushort FirstValueIndex { get; init; }
		public required byte Location { get; init; }
		public required ushort Size { get; init; }
		public required ShaderBinding[] Bindings { get; init; }
	}

	public class ShaderImage
	{
		public required string Name { get; init; }
		public required byte Location { get; set; }
		public required ShaderBinding[] Bindings { get; init; }
	}

	public record struct ShaderInput(string Name, uint Location);

	public record struct ShaderValue(string Name, uint Offset);

	public class ShaderPermutation
	{
		private const uint SPIRV_MAGIC = 0x434D5053;
		private const uint SPIRV_VERSION = 3;
		private const int PROGRAM_ALIGNMENT = 4;

		public ShaderProgram[] Programs { get; private init; } = [];
		public ShaderBuffer[] UniformBlocks { get; init; } = [];
		public sbyte[] UniformBlockSlots { get; init; } = [];
		public ShaderBuffer[] StorageBuffers { get; init; } = [];
		public sbyte[] StorageBufferSlots { get; init; } = [];
		public ShaderImage[] Textures { get; init; } = [];
		public sbyte[] TextureSlots { get; set; } = [];
		public ShaderImage[] Images { get; init; } = [];
		public sbyte[] ImageSlots { get; init; } = [];
		public ShaderInput[] Inputs { get; init; } = [];
		public ShaderValue[] Values { get; init; } = [];

		private uint BinaryData1 { get; init; }
		private uint BinaryData2 { get; init; }
		private uint BinaryMagic { get; init; }
		private uint BinaryVersion { get; init; }

		public ShaderPermutation()
		{
		}

		public ShaderPermutation(ReadOnlySpan<byte> data, ReadOnlySpan<byte> controlData, ReadOnlySpan<byte> programData)
		{
			var header = Utils.Read<ShaderPermutationHeader>(data, 0);
			var programs = Utils.ReadArray<ShaderProgramItem>(data, header.ProgramsOffset, header.ProgramCount);
			var inputs = Utils.ReadArray<ShaderInputItem>(data, header.InputsOffset, header.InputCount);
			var values = Utils.ReadArray<ShaderValueItem>(data, header.ValuesOffset, header.ValueCount);

			Programs = new ShaderProgram[programs.Length];
			Inputs = new ShaderInput[inputs.Length];
			Values = new ShaderValue[values.Length];

			for (int i = 0; i < programs.Length; ++i)
			{
				Programs[i] = new ShaderProgram
				{
					Type = programs[i].Type,
					ControlData = controlData.Slice(programs[i].ControlDataOffset, programs[i].ControlDataSize).ToArray(),
					ProgramData = programData.Slice(programs[i].ProgramDataOffset, programs[i].ProgramDataSize).ToArray(),
				};
			}

			for (int i = 0; i < inputs.Length; ++i)
			{
				Inputs[i] = new ShaderInput(Utils.ReadString(data[inputs[i].NameOffset..]), inputs[i].Location);
			}

			for (int i = 0; i < values.Length; ++i)
			{
				Values[i] = new ShaderValue(Utils.ReadString(data[values[i].NameOffset..]), values[i].Offset);
			}

			UniformBlocks = ReadBuffers(data, header.UniformBlocksOffset, header.UniformBlockCount);
			UniformBlockSlots = Utils.ReadArray<sbyte>(data, header.UniformBlockSlotsOffset, header.UniformBlockSlotCount);
			StorageBuffers = ReadBuffers(data, header.StorageBuffersOffset, header.StorageBufferCount);
			StorageBufferSlots = Utils.ReadArray<sbyte>(data, header.StorageBufferSlotsOffset, header.StorageBufferSlotCount);
			Textures = ReadImages(data, header.TexturesOffset, header.TextureCount);
			TextureSlots = Utils.ReadArray<sbyte>(data, header.TextureSlotsOffset, header.TextureSlotCount);
			Images = ReadImages(data, header.ImagesOffset, header.ImageCount);
			ImageSlots = Utils.ReadArray<sbyte>(data, header.ImageSlotsOffset, header.ImageSlotCount);
			BinaryData1 = header.BinaryData1;
			BinaryData2 = header.BinaryData2;
			BinaryMagic = header.BinaryMagic;
			BinaryVersion = header.BinaryVersion;
		}

		private static ShaderBuffer[] ReadBuffers(ReadOnlySpan<byte> data, int offset, int count)
		{
			var items = Utils.ReadArray<ShaderBufferItem>(data, offset, count);
			var buffers = new ShaderBuffer[count];

			for (int i = 0; i < count; ++i)
			{
				buffers[i] = new ShaderBuffer
				{
					Name = Utils.ReadString(data[items[i].NameOffset..]),
					ValueCount = items[i].ValueCount,
					FirstValueIndex = items[i].FirstValueIndex,
					Location = items[i].Location,
					Size = items[i].Size,
					Bindings = Utils.ReadArray<ShaderBinding>(data, items[i].BindingsOffset, items[i].BindingCount),
				};
			}

			return buffers;
		}

		private static ShaderImage[] ReadImages(ReadOnlySpan<byte> data, int offset, int count)
		{
			var items = Utils.ReadArray<ShaderImageItem>(data, offset, count);
			var images = new ShaderImage[count];

			for (int i = 0; i < count; ++i)
			{
				images[i] = new ShaderImage
				{
					Name = Utils.ReadString(data[items[i].NameOffset..]),
					Location = items[i].Location,
					Bindings = Utils.ReadArray<ShaderBinding>(data, items[i].BindingsOffset, items[i].BindingCount),
				};
			}

			return images;
		}

		public ShaderPermutation WithSpirv(byte[]?[] programs)
		{
			return new ShaderPermutation
			{
				Programs = [.. programs.Index().Where(program => program.Item != null).Select(program => new ShaderProgram
				{
					Type = (ShaderProgramType)program.Index,
					ControlData = BitConverter.GetBytes(program.Item!.Length),
					ProgramData = program.Item,
				})],
				UniformBlocks = UniformBlocks,
				UniformBlockSlots = UniformBlockSlots,
				StorageBuffers = StorageBuffers,
				StorageBufferSlots = StorageBufferSlots,
				Textures = Textures,
				TextureSlots = TextureSlots,
				Images = Images,
				ImageSlots = ImageSlots,
				Inputs = Inputs,
				Values = Values,
				BinaryMagic = SPIRV_MAGIC,
				BinaryVersion = SPIRV_VERSION,
			};
		}

		public ShaderPermutation WithUniformBlock(string name, ShaderProgramType stage, byte location, ushort size, ShaderValue[] values)
		{
			if (UniformBlocks.Any(uniformBlock => uniformBlock.Location == location))
			{
				throw new InvalidDataException($"Uniform block location {location} is already used");
			}

			var slots = new sbyte[Math.Max(UniformBlockSlots.Length, location + 1)];

			Array.Fill(slots, (sbyte)-1);
			UniformBlockSlots.CopyTo(slots, 0);
			slots[location] = (sbyte)UniformBlocks.Length;

			return new ShaderPermutation
			{
				Programs = Programs,
				UniformBlocks = [.. UniformBlocks, new ShaderBuffer
				{
					Name = name,
					ValueCount = (short)values.Length,
					FirstValueIndex = (ushort)Values.Length,
					Location = location,
					Size = size,
					Bindings = [new() { Stage = (byte)stage, Register = location }],
				}],
				UniformBlockSlots = slots,
				StorageBuffers = StorageBuffers,
				StorageBufferSlots = StorageBufferSlots,
				Textures = Textures,
				TextureSlots = TextureSlots,
				Images = Images,
				ImageSlots = ImageSlots,
				Inputs = Inputs,
				Values = [.. Values, .. values],
				BinaryData1 = BinaryData1,
				BinaryData2 = BinaryData2,
				BinaryMagic = BinaryMagic,
				BinaryVersion = BinaryVersion,
			};
		}

		public byte[] SaveCacheFile()
		{
			var controlWriter = new StructWriter();
			var programWriter = new StructWriter();
			var data = Save(controlWriter, programWriter);
			var header = Utils.Read<ShaderPermutationHeader>(data, 0);

			header.ControlSectionOffset = data.Length;
			header.ProgramSectionOffset = data.Length + controlWriter.Size;

			MemoryMarshal.Write(data, in header);

			return [.. data, .. controlWriter.ToArray(), .. programWriter.ToArray()];
		}

		public byte[] Save(StructWriter controlWriter, StructWriter programWriter)
		{
			var header = new ShaderPermutationHeader
			{
				BinaryData1 = BinaryData1,
				BinaryData2 = BinaryData2,
				BinaryMagic = BinaryMagic,
				BinaryVersion = BinaryVersion,
				ProgramCount = Programs.Length,
				UniformBlockCount = (short)UniformBlocks.Length,
				UniformBlockSlotCount = (short)UniformBlockSlots.Length,
				StorageBufferCount = (short)StorageBuffers.Length,
				StorageBufferSlotCount = (short)StorageBufferSlots.Length,
				TextureCount = (short)Textures.Length,
				TextureSlotCount = (short)TextureSlots.Length,
				ImageCount = (short)Images.Length,
				ImageSlotCount = (short)ImageSlots.Length,
				InputCount = Inputs.Length,
				ValueCount = Values.Length,
			};

			var programItems = new ShaderProgramItem[Programs.Length];
			var valueItems = new ShaderValueItem[Values.Length];
			var inputItems = new ShaderInputItem[Inputs.Length];
			var controlDataStart = controlWriter.Size;
			var programDataStart = programWriter.Size;
			var writer = new StructWriter();

			writer.Skip<ShaderPermutationHeader>(1);

			header.ProgramsOffset = writer.Skip<ShaderProgramItem>(header.ProgramCount);
			header.UniformBlocksOffset = writer.Skip<ShaderBufferItem>(UniformBlocks.Length);
			header.StorageBuffersOffset = writer.Skip<ShaderBufferItem>(StorageBuffers.Length);
			header.TexturesOffset = writer.Skip<ShaderImageItem>(Textures.Length);
			header.ImagesOffset = writer.Skip<ShaderImageItem>(Images.Length);
			header.InputsOffset = writer.Skip<ShaderInputItem>(Inputs.Length);
			header.ValuesOffset = writer.Skip<ShaderValueItem>(Values.Length);

			for (int i = 0; i < Programs.Length; ++i)
			{
				programItems[i] = new ShaderProgramItem
				{
					Type = Programs[i].Type,
					ControlDataOffset = controlWriter.Align(PROGRAM_ALIGNMENT) - controlDataStart,
					ControlDataSize = Programs[i].ControlData.Length,
					ProgramDataOffset = programWriter.Align(PROGRAM_ALIGNMENT) - programDataStart,
					ProgramDataSize = Programs[i].ProgramData.Length,
				};

				controlWriter.Write<byte>(Programs[i].ControlData);
				programWriter.Write<byte>(Programs[i].ProgramData);
			}

			header.ControlDataSize = controlWriter.Size - controlDataStart;
			header.ProgramDataSize = programWriter.Size - programDataStart;

			var uniformBlockItems = WriteBufferBindings(writer, UniformBlocks);
			var storageBufferItems = WriteBufferBindings(writer, StorageBuffers);
			var textureItems = WriteImageBindings(writer, Textures);
			var imageItems = WriteImageBindings(writer, Images);

			WriteBufferNames(writer, UniformBlocks, uniformBlockItems, valueItems);
			WriteBufferNames(writer, StorageBuffers, storageBufferItems, valueItems);
			WriteImageNames(writer, Textures, textureItems);
			WriteImageNames(writer, Images, imageItems);

			for (int i = 0; i < Inputs.Length; ++i)
			{
				inputItems[i].NameOffset = writer.WriteString(Inputs[i].Name);
				inputItems[i].Location = Inputs[i].Location;
			}

			header.UniformBlockSlotsOffset = writer.Write<sbyte>(UniformBlockSlots);
			header.StorageBufferSlotsOffset = writer.Write<sbyte>(StorageBufferSlots);
			header.TextureSlotsOffset = writer.Write<sbyte>(TextureSlots);
			header.ImageSlotsOffset = writer.Write<sbyte>(ImageSlots);

			writer.Align(PROGRAM_ALIGNMENT);

			writer.WriteAt<ShaderPermutationHeader>([header], 0);
			writer.WriteAt<ShaderProgramItem>(programItems, header.ProgramsOffset);
			writer.WriteAt<ShaderBufferItem>(uniformBlockItems, header.UniformBlocksOffset);
			writer.WriteAt<ShaderBufferItem>(storageBufferItems, header.StorageBuffersOffset);
			writer.WriteAt<ShaderImageItem>(textureItems, header.TexturesOffset);
			writer.WriteAt<ShaderImageItem>(imageItems, header.ImagesOffset);
			writer.WriteAt<ShaderInputItem>(inputItems, header.InputsOffset);
			writer.WriteAt<ShaderValueItem>(valueItems, header.ValuesOffset);

			return writer.ToArray();
		}

		private static ShaderBufferItem[] WriteBufferBindings(StructWriter writer, ShaderBuffer[] buffers)
		{
			return [.. buffers.Select(buffer => new ShaderBufferItem
			{
				ValueCount = buffer.ValueCount,
				FirstValueIndex = buffer.FirstValueIndex,
				BindingsOffset = writer.Write<ShaderBinding>(buffer.Bindings),
				Location = buffer.Location,
				BindingCount = (sbyte)buffer.Bindings.Length,
				Size = buffer.Size,
			})];
		}

		private static ShaderImageItem[] WriteImageBindings(StructWriter writer, ShaderImage[] images)
		{
			return [.. images.Select(image => new ShaderImageItem
			{
				BindingsOffset = writer.Write<ShaderBinding>(image.Bindings),
				Location = image.Location,
				BindingCount = (sbyte)image.Bindings.Length,
			})];
		}

		private void WriteBufferNames(StructWriter writer, ShaderBuffer[] buffers, ShaderBufferItem[] items, ShaderValueItem[] valueItems)
		{
			for (int i = 0; i < buffers.Length; ++i)
			{
				items[i].NameOffset = writer.WriteString(buffers[i].Name);

				for (int j = 0; j < buffers[i].ValueCount; ++j)
				{
					var valueIndex = buffers[i].FirstValueIndex + j;

					valueItems[valueIndex].NameOffset = writer.WriteString(Values[valueIndex].Name);
					valueItems[valueIndex].Offset = Values[valueIndex].Offset;
				}
			}
		}

		private static void WriteImageNames(StructWriter writer, ShaderImage[] images, ShaderImageItem[] items)
		{
			for (int i = 0; i < images.Length; ++i)
			{
				items[i].NameOffset = writer.WriteString(images[i].Name);
			}
		}
	}
}
