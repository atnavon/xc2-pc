using System.Runtime.InteropServices;

namespace BuildSetup
{
	internal record BdatMember(string Name, BdatMemberType Type, BdatValueType ValueType, string? FlagMember = null)
	{
		public int ValueCount { get; init; } = 1;
		public byte FlagShift { get; init; }
		public uint FlagMask { get; init; }

		public int ValueSize => ValueType switch
		{
			BdatValueType.UInt8 or BdatValueType.Int8 => 1,
			BdatValueType.UInt16 or BdatValueType.Int16 => 2,
			_ => 4,
		};

		public int Size => Type == BdatMemberType.Flag ? 0 : ValueSize * ValueCount;
	}

	internal record BdatSheet(string Name, BdatMember[] Members);

	internal class BdatFile
	{
		private const int SHEET_OFFSETS_OFFSET = 0x8;
		private const int SHEET_ALIGNMENT = 0x8;

		private readonly List<(string Name, byte[] Data)> _sheets = [];

		public IEnumerable<BdatSheet> Sheets => _sheets.Select(sheet => ReadSheet(sheet.Data));

		public BdatFile(ReadOnlySpan<byte> data)
		{
			var offsets = Utils.ReadArray<int>(data, SHEET_OFFSETS_OFFSET, Utils.Read<int>(data, 0));

			for (int i = 0; i < offsets.Length; ++i)
			{
				var sheetData = data[offsets[i]..(i + 1 < offsets.Length ? offsets[i + 1] : data.Length)].ToArray();

				Unscramble(sheetData);

				_sheets.Add((ReadName(sheetData), sheetData));
			}
		}

		public bool HasSheet(string name)
		{
			return _sheets.Any(sheet => sheet.Name == name);
		}

		public BdatTable ReadTable(string name)
		{
			var index = _sheets.FindIndex(sheet => sheet.Name == name);

			if (index < 0)
			{
				throw new InvalidDataException($"There is no sheet {name}");
			}

			return new BdatTable(ReadSheet(_sheets[index].Data), _sheets[index].Data);
		}

		public void WriteTable(BdatTable table)
		{
			var name = table.Sheet.Name;
			var index = _sheets.FindIndex(sheet => string.CompareOrdinal(sheet.Name, name) >= 0);

			if (index < 0)
			{
				index = _sheets.Count;
			}

			if (index < _sheets.Count && _sheets[index].Name == name)
			{
				_sheets.RemoveAt(index);
			}

			_sheets.Insert(index, (name, table.ToArray()));
		}

		public byte[] ToArray()
		{
			var writer = new StructWriter();
			var offsets = new int[_sheets.Count];

			writer.Skip<byte>(SHEET_OFFSETS_OFFSET);
			writer.Skip<int>(offsets.Length);

			for (int i = 0; i < offsets.Length; ++i)
			{
				writer.Align(SHEET_ALIGNMENT);

				offsets[i] = writer.Write<byte>(_sheets[i].Data);
			}

			writer.WriteAt<int>([offsets.Length, writer.Size], 0);
			writer.WriteAt<int>(offsets, SHEET_OFFSETS_OFFSET);

			return writer.ToArray();
		}

		private static string ReadName(ReadOnlySpan<byte> data)
		{
			return Utils.ReadString(data[Utils.Read<BdatSheetHeader>(data, 0).NamesOffset..]);
		}

		private static BdatSheet ReadSheet(ReadOnlySpan<byte> data)
		{
			var header = Utils.Read<BdatSheetHeader>(data, 0);
			var memberHeaders = Utils.ReadArray<BdatMemberHeader>(data, header.MembersOffset, header.MemberCount);
			var memberNames = new List<string>();

			foreach (var memberHeader in memberHeaders)
			{
				var name = Utils.ReadString(data[memberHeader.NameOffset..]);
				var uniqueName = name;

				for (int i = 1; memberNames.Contains(uniqueName); ++i)
				{
					uniqueName = $"{name}_{i}";
				}

				memberNames.Add(uniqueName);
			}

			var members = new BdatMember[memberHeaders.Length];

			for (int i = 0; i < members.Length; ++i)
			{
				var info = Utils.Read<BdatMemberInfo>(data, memberHeaders[i].InfoOffset);

				members[i] = info.Type switch
				{
					BdatMemberType.Value => new(memberNames[i], info.Type, info.ValueType),
					BdatMemberType.Array => new(memberNames[i], info.Type, info.ValueType) { ValueCount = info.ValueCount },
					BdatMemberType.Flag => new(memberNames[i], info.Type, BdatValueType.UInt32, memberNames[(info.FlagMemberOffset - header.MembersOffset) / Marshal.SizeOf<BdatMemberHeader>()]) { FlagShift = info.FlagShift, FlagMask = info.FlagMask },
					_ => throw new InvalidDataException($"Unknown type of {memberNames[i]}"),
				};
			}

			return new BdatSheet(ReadName(data), members);
		}

		private static void Unscramble(Span<byte> data)
		{
			ref var header = ref MemoryMarshal.AsRef<BdatSheetHeader>(data);

			if (header.Magic != BdatSheetHeader.BDAT_MAGIC)
			{
				throw new InvalidDataException("Not a bdat file");
			}

			if (header.Flags.HasFlag(BdatSheetFlags.Scrambled))
			{
				Unscramble(data[header.NamesOffset..header.HashTableOffset], header.ScrambleKey);
				Unscramble(data.Slice(header.StringsOffset, header.StringsSize), header.ScrambleKey);

				header.Flags &= ~BdatSheetFlags.Scrambled;
			}
		}

		private static void Unscramble(Span<byte> data, ushort key)
		{
			Span<byte> keys = [(byte)(~key >> 8), (byte)~key];

			for (int i = 0; i < data.Length; ++i)
			{
				var value = data[i];

				data[i] ^= keys[i % 2];
				keys[i % 2] += value;
			}
		}
	}
}