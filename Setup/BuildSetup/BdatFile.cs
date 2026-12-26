using System.Runtime.InteropServices;

namespace BuildSetup
{
	internal record BdatMember(string Name, BdatMemberType Type, BdatValueType ValueType, string? FlagMember);

	internal record BdatSheet(string Name, BdatMember[] Members);

	internal class BdatFile
	{
		private const int SHEET_OFFSETS_OFFSET = 0x8;
		private const int SHEET_ALIGNMENT = 0x8;

		public BdatSheet[] Sheets { get; }

		public BdatFile(ReadOnlySpan<byte> data)
		{
			var sheetOffsets = Utils.ReadArray<int>(data, SHEET_OFFSETS_OFFSET, Utils.Read<int>(data, 0));

			Sheets = new BdatSheet[sheetOffsets.Length];

			for (int i = 0; i < Sheets.Length; ++i)
			{
				Sheets[i] = ReadSheet(data[sheetOffsets[i]..]);
			}
		}

		public static byte[] AddSheet(ReadOnlySpan<byte> data, string name, byte[] sheet)
		{
			var names = new BdatFile(data).Sheets.Select(sheet => sheet.Name).ToList();
			var offsets = Utils.ReadArray<int>(data, SHEET_OFFSETS_OFFSET, names.Count);
			var sheets = new List<byte[]>();

			if (names.Contains(name))
			{
				throw new InvalidDataException($"The file already has the sheet {name}");
			}

			for (int i = 0; i < offsets.Length; ++i)
			{
				sheets.Add(data[offsets[i]..(i + 1 < offsets.Length ? offsets[i + 1] : data.Length)].ToArray());
			}

			var index = names.FindIndex(other => string.CompareOrdinal(other, name) > 0);

			sheets.Insert(index >= 0 ? index : sheets.Count, sheet);

			var writer = new StructWriter();

			offsets = new int[sheets.Count];

			writer.Skip<byte>(SHEET_OFFSETS_OFFSET);
			writer.Skip<int>(offsets.Length);

			for (int i = 0; i < offsets.Length; ++i)
			{
				writer.Align(SHEET_ALIGNMENT);

				offsets[i] = writer.Write<byte>(sheets[i]);
			}

			writer.WriteAt<int>([offsets.Length, writer.Size], 0);
			writer.WriteAt<int>(offsets, SHEET_OFFSETS_OFFSET);

			return writer.ToArray();
		}

		private static BdatSheet ReadSheet(ReadOnlySpan<byte> data)
		{
			var header = Utils.Read<BdatSheetHeader>(data, 0);

			if (header.Magic != BdatSheetHeader.BDAT_MAGIC)
			{
				throw new InvalidDataException("Not a bdat file");
			}

			var structure = data[..header.HashTableOffset].ToArray();

			if (header.Flags.HasFlag(BdatSheetFlags.Scrambled))
			{
				Unscramble(structure.AsSpan(header.NamesOffset), header.ScrambleKey);
			}

			var memberHeaders = Utils.ReadArray<BdatMemberHeader>(structure, header.MembersOffset, header.MemberCount);
			var memberNames = new List<string>();

			foreach (var memberHeader in memberHeaders)
			{
				var name = Utils.ReadString(structure.AsSpan(memberHeader.NameOffset));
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
				var info = Utils.Read<BdatMemberInfo>(structure, memberHeaders[i].InfoOffset);

				members[i] = info.Type switch
				{
					BdatMemberType.Value or BdatMemberType.Array => new(memberNames[i], info.Type, info.ValueType, null),
					BdatMemberType.Flag => new(memberNames[i], info.Type, BdatValueType.UInt32, memberNames[(info.FlagMemberOffset - header.MembersOffset) / Marshal.SizeOf<BdatMemberHeader>()]),
					_ => throw new InvalidDataException($"Unknown type of {memberNames[i]}"),
				};
			}

			return new BdatSheet(Utils.ReadString(structure.AsSpan(header.NamesOffset)), members);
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
