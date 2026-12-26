using System.Runtime.InteropServices;
using System.Text;

namespace BuildSetup
{
	internal static class BdatTextSheet
	{
		private const int HEADER_SIZE = 0x40;
		private const int HASH_TABLE_SIZE = 61;
		private const int HASH_LENGTH = 8;
		private const int ROW_SIZE = sizeof(ushort) + sizeof(int);
		private const int ALIGNMENT = 0x10;

		private static readonly (string Name, BdatValueType Type, int Offset)[] _members =
		[
			("style", BdatValueType.UInt16, 0),
			("name", BdatValueType.String, sizeof(ushort)),
		];

		public static byte[] Create(string name, (int Style, string Text)[] rows)
		{
			var writer = new StructWriter();
			var members = new BdatMemberHeader[_members.Length];
			var hashTable = new ushort[HASH_TABLE_SIZE];

			writer.Skip<byte>(HEADER_SIZE);

			for (int i = 0; i < members.Length; ++i)
			{
				members[i].InfoOffset = (ushort)writer.Write<BdatMemberInfo>([new BdatMemberInfo { Type = BdatMemberType.Value, ValueType = _members[i].Type, ValueOffset = (ushort)_members[i].Offset }]);
			}

			var header = new BdatSheetHeader
			{
				Magic = BdatSheetHeader.BDAT_MAGIC,
				NamesOffset = (ushort)writer.WriteString(name),
				RowSize = ROW_SIZE,
				HashTableSize = HASH_TABLE_SIZE,
				RowCount = (ushort)rows.Length,
				FirstRowId = 1,
				Unknown = 2,
				MemberCount = (ushort)members.Length,
			};

			for (int i = 0; i < members.Length; ++i)
			{
				members[i].NameOffset = (ushort)writer.WriteString(_members[i].Name);
			}

			header.MembersOffset = (ushort)writer.Align(sizeof(ushort));

			for (int i = 0; i < members.Length; ++i)
			{
				ref var firstMemberOffset = ref hashTable[GetHash(_members[i].Name) % HASH_TABLE_SIZE];

				members[i].NextMemberOffset = firstMemberOffset;
				firstMemberOffset = (ushort)(header.MembersOffset + i * Marshal.SizeOf<BdatMemberHeader>());
			}

			writer.Write<BdatMemberHeader>(members);

			header.HashTableOffset = (ushort)writer.Write<ushort>(hashTable);
			header.RowsOffset = (ushort)writer.Align(ALIGNMENT);

			writer.Skip<byte>(rows.Length * ROW_SIZE);

			header.StringsOffset = writer.Align(ALIGNMENT);

			for (int i = 0; i < rows.Length; ++i)
			{
				var textOffset = writer.Write<byte>([.. Encoding.UTF8.GetBytes(rows[i].Text), 0]);
				var rowOffset = header.RowsOffset + i * ROW_SIZE;

				writer.WriteAt<ushort>([(ushort)rows[i].Style], rowOffset + _members[0].Offset);
				writer.WriteAt<int>([textOffset], rowOffset + _members[1].Offset);
			}

			header.StringsSize = writer.Align(ALIGNMENT) - header.StringsOffset;

			writer.WriteAt<BdatSheetHeader>([header], 0);

			return writer.ToArray();
		}

		private static uint GetHash(string name)
		{
			return name.Take(HASH_LENGTH).Aggregate(0u, (hash, c) => c + 7 * hash);
		}
	}
}
