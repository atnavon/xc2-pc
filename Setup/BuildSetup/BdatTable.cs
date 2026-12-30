using System.Buffers.Binary;
using System.Runtime.InteropServices;

namespace BuildSetup
{
	internal class BdatTable
	{
		private const int HEADER_SIZE = 0x40;
		private const int HASH_TABLE_SIZE = 61;
		private const int HASH_LENGTH = 8;
		private const int ROW_ALIGNMENT = 4;
		private const int SECTION_ALIGNMENT = 0x10;

		private readonly List<byte[]> _rows = [];
		private readonly List<string> _strings = [];
		private readonly Dictionary<string, int> _stringIndices = [];
		private readonly Dictionary<string, (BdatMember Member, int Offset)> _members = [];
		private readonly int _rowSize;

		public BdatSheet Sheet { get; }
		public int FirstRowId { get; }
		public int RowCount => _rows.Count;
		public int LastRowId => FirstRowId + RowCount - 1;

		public BdatTable(BdatSheet sheet, int firstRowId)
		{
			Sheet = sheet;
			FirstRowId = firstRowId;

			AddString("");

			foreach (var member in Sheet.Members.Where(member => member.Type != BdatMemberType.Flag))
			{
				_members.Add(member.Name, (member, _rowSize));
				_rowSize += member.Size;
			}

			_rowSize = Utils.AlignUp(_rowSize, ROW_ALIGNMENT);
		}

		public BdatTable(BdatSheet sheet, ReadOnlySpan<byte> data) : this(sheet, Utils.Read<BdatSheetHeader>(data, 0).FirstRowId)
		{
			var header = Utils.Read<BdatSheetHeader>(data, 0);

			if (header.RowSize != _rowSize)
			{
				throw new InvalidDataException($"{sheet.Name} has an unknown layout");
			}

			for (int i = 0; i < header.RowCount; ++i)
			{
				_rows.Add(data.Slice(header.RowsOffset + i * _rowSize, _rowSize).ToArray());

				foreach (var (member, _) in _members.Values.Where(item => item.Member.ValueType == BdatValueType.String))
				{
					for (int j = 0; j < member.ValueCount; ++j)
					{
						var value = GetData(FirstRowId + i, member.Name, j);

						BinaryPrimitives.WriteInt32LittleEndian(value, AddString(Utils.ReadString(data[BinaryPrimitives.ReadInt32LittleEndian(value)..])));
					}
				}
			}
		}

		private int AddString(string value)
		{
			if (!_stringIndices.TryGetValue(value, out var index))
			{
				index = _strings.Count;

				_strings.Add(value);
				_stringIndices.Add(value, index);
			}

			return index;
		}

		private BdatMember GetMember(string name)
		{
			return _members.TryGetValue(name, out var item) ? item.Member : throw new InvalidDataException($"{Sheet.Name} has no member {name}");
		}

		public void AddRow()
		{
			_rows.Add(new byte[_rowSize]);
		}

		public void RemoveLastRow()
		{
			_rows.RemoveAt(_rows.Count - 1);
		}

		private Span<byte> GetData(int rowId, string memberName, int index)
		{
			var rowIndex = rowId - FirstRowId;

			if (rowIndex < 0 || rowIndex >= _rows.Count)
			{
				throw new InvalidDataException($"{Sheet.Name} has no row {rowId}");
			}

			var (member, offset) = _members[memberName];

			return _rows[rowIndex].AsSpan(offset + index * member.ValueSize, member.ValueSize);
		}

		public long GetInteger(int rowId, string memberName, int index = 0)
		{
			var data = GetData(rowId, memberName, index);

			return GetMember(memberName).ValueType switch
			{
				BdatValueType.UInt8 => data[0],
				BdatValueType.UInt16 => BinaryPrimitives.ReadUInt16LittleEndian(data),
				BdatValueType.UInt32 => BinaryPrimitives.ReadUInt32LittleEndian(data),
				BdatValueType.Int8 => (sbyte)data[0],
				BdatValueType.Int16 => BinaryPrimitives.ReadInt16LittleEndian(data),
				BdatValueType.Int32 => BinaryPrimitives.ReadInt32LittleEndian(data),
				_ => throw new InvalidDataException($"{Sheet.Name}: {memberName} is not an integer"),
			};
		}

		public int FindRow(string memberName, string value)
		{
			for (int rowId = FirstRowId; rowId <= LastRowId; ++rowId)
			{
				if (GetString(rowId, memberName) == value)
				{
					return rowId;
				}
			}

			throw new InvalidDataException($"{Sheet.Name} has no row with {value}");
		}

		public void SetInteger(int rowId, string memberName, long value, int index = 0)
		{
			var data = GetData(rowId, memberName, index);

			switch (GetMember(memberName).ValueType)
			{
				case BdatValueType.UInt8:
					data[0] = checked((byte)value);
					break;
				case BdatValueType.UInt16:
					BinaryPrimitives.WriteUInt16LittleEndian(data, checked((ushort)value));
					break;
				case BdatValueType.UInt32:
					BinaryPrimitives.WriteUInt32LittleEndian(data, checked((uint)value));
					break;
				case BdatValueType.Int8:
					data[0] = (byte)checked((sbyte)value);
					break;
				case BdatValueType.Int16:
					BinaryPrimitives.WriteInt16LittleEndian(data, checked((short)value));
					break;
				case BdatValueType.Int32:
					BinaryPrimitives.WriteInt32LittleEndian(data, checked((int)value));
					break;
				default:
					throw new InvalidDataException($"{Sheet.Name}: {memberName} is not an integer");
			}
		}

		public string GetString(int rowId, string memberName, int index = 0)
		{
			return _strings[BinaryPrimitives.ReadInt32LittleEndian(GetData(rowId, memberName, index))];
		}

		public void SetString(int rowId, string memberName, string value, int index = 0)
		{
			BinaryPrimitives.WriteInt32LittleEndian(GetData(rowId, memberName, index), AddString(value));
		}

		public byte[] ToArray()
		{
			var writer = new StructWriter();
			var members = Sheet.Members;
			var memberHeaders = new BdatMemberHeader[members.Length];
			var hashTable = new ushort[HASH_TABLE_SIZE];

			writer.Skip<byte>(HEADER_SIZE);

			for (int i = 0; i < members.Length; ++i)
			{
				memberHeaders[i].InfoOffset = checked((ushort)writer.Skip<BdatMemberInfo>(1));
			}

			var header = new BdatSheetHeader
			{
				Magic = BdatSheetHeader.BDAT_MAGIC,
				NamesOffset = checked((ushort)writer.WriteString(Sheet.Name)),
				RowSize = checked((ushort)_rowSize),
				HashTableSize = HASH_TABLE_SIZE,
				RowCount = checked((ushort)_rows.Count),
				FirstRowId = checked((ushort)FirstRowId),
				Unknown = 2,
				MemberCount = checked((ushort)members.Length),
			};

			for (int i = 0; i < members.Length; ++i)
			{
				memberHeaders[i].NameOffset = checked((ushort)writer.WriteString(members[i].Name));
			}

			header.MembersOffset = checked((ushort)writer.Align(sizeof(ushort)));

			for (int i = 0; i < members.Length; ++i)
			{
				ref var firstMemberOffset = ref hashTable[GetHash(members[i].Name) % HASH_TABLE_SIZE];

				memberHeaders[i].NextMemberOffset = firstMemberOffset;
				firstMemberOffset = GetMemberOffset(header, i);

				writer.WriteAt<BdatMemberInfo>([CreateInfo(header, members[i])], memberHeaders[i].InfoOffset);
			}

			writer.Write<BdatMemberHeader>(memberHeaders);

			header.HashTableOffset = checked((ushort)writer.Write<ushort>(hashTable));
			header.RowsOffset = checked((ushort)writer.Align(SECTION_ALIGNMENT));

			writer.Skip<byte>(_rows.Count * _rowSize);

			header.StringsOffset = writer.Align(SECTION_ALIGNMENT);

			var stringOffsets = _strings.Select(writer.WriteString).ToArray();

			header.StringsSize = writer.Align(SECTION_ALIGNMENT) - header.StringsOffset;

			for (int i = 0; i < _rows.Count; ++i)
			{
				var row = _rows[i].ToArray();

				foreach (var (member, offset) in _members.Values.Where(item => item.Member.ValueType == BdatValueType.String))
				{
					foreach (ref var value in MemoryMarshal.Cast<byte, int>(row.AsSpan(offset, member.Size)))
					{
						value = stringOffsets[value];
					}
				}

				writer.WriteAt<byte>(row, header.RowsOffset + i * _rowSize);
			}

			writer.WriteAt<BdatSheetHeader>([header], 0);

			return writer.ToArray();
		}

		private BdatMemberInfo CreateInfo(BdatSheetHeader header, BdatMember member)
		{
			if (member.Type == BdatMemberType.Flag)
			{
				return new BdatMemberInfo { Type = member.Type, FlagShift = member.FlagShift, FlagMask = member.FlagMask, FlagMemberOffset = GetMemberOffset(header, Array.FindIndex(Sheet.Members, other => other.Name == member.FlagMember)) };
			}

			return new BdatMemberInfo { Type = member.Type, ValueType = member.ValueType, ValueOffset = checked((ushort)_members[member.Name].Offset), ValueCount = checked((ushort)(member.Type == BdatMemberType.Array ? member.ValueCount : 0)) };
		}

		private static ushort GetMemberOffset(BdatSheetHeader header, int index)
		{
			return checked((ushort)(header.MembersOffset + index * Marshal.SizeOf<BdatMemberHeader>()));
		}

		private static uint GetHash(string name)
		{
			return name.Take(HASH_LENGTH).Aggregate(0u, (hash, c) => c + 7 * hash);
		}
	}
}