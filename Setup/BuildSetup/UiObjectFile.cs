namespace BuildSetup
{
	public class UiObject
	{
		public List<(UiParameterType Type, object Value)> Parameters { get; } = [];

		public string Name => GetString(UiParameterType.Name);

		public string Parent => GetString(UiParameterType.Parent);

		private int FindIndex(UiParameterType type)
		{
			return Parameters.FindIndex(parameter => parameter.Type == type);
		}

		private string GetString(UiParameterType type)
		{
			var index = FindIndex(type);

			return index >= 0 ? (string)Parameters[index].Value : "";
		}

		public void Set(UiParameterType type, object value)
		{
			var index = FindIndex(type);

			if (index < 0)
			{
				throw new InvalidDataException($"{Name} has no {type}");
			}

			Parameters[index] = (type, value);
		}

		public void Insert(UiParameterType nextType, UiParameterType type, object value)
		{
			var index = FindIndex(nextType);

			if (index < 0 || FindIndex(type) >= 0)
			{
				throw new InvalidDataException($"{type} can't be added to {Name}");
			}

			Parameters.Insert(index, (type, value));
		}

		public UiObject Clone()
		{
			var clone = new UiObject();

			clone.Parameters.AddRange(Parameters);

			return clone;
		}
	}

	public class UiObjectFile
	{
		public List<UiObject> Objects { get; } = [];

		public UiObjectFile(ReadOnlySpan<byte> data)
		{
			var header = Utils.Read<UiObjectFileHeader>(data, 0);

			if (header.Magic != UiObjectFileHeader.UIB_MAGIC || header.Version != UiObjectFileHeader.VERSION)
			{
				throw new InvalidDataException("Not a menu object file");
			}

			var strings = new string[header.StringCount];
			var cursor = header.StringsOffset;

			for (int i = 0; i < strings.Length; ++i)
			{
				strings[i] = Utils.ReadString(data[cursor..]);
				cursor += strings[i].Length + 1;
			}

			cursor = header.ObjectsOffset;

			for (int i = 0; i < header.ObjectCount; ++i)
			{
				var obj = new UiObject();
				var parameterCount = Utils.Read<int>(data, cursor);

				cursor += sizeof(int);

				foreach (var item in Utils.ReadArray<UiParameterItem>(data, cursor, parameterCount))
				{
					obj.Parameters.Add((item.Type, item.Flags switch
					{
						UiParameterFlag.None => item.Value,
						UiParameterFlag.String => strings[item.Value],
						UiParameterFlag.Float => BitConverter.Int32BitsToSingle(item.Value),
						_ => throw new InvalidDataException($"Unknown value of {item.Type}"),
					}));
				}

				cursor += parameterCount * 8;

				Objects.Add(obj);
			}
		}

		public byte[] Save()
		{
			var strings = new List<string>();
			var stringIndices = new Dictionary<string, int>();
			var writer = new StructWriter();

			var header = new UiObjectFileHeader
			{
				Magic = UiObjectFileHeader.UIB_MAGIC,
				Version = UiObjectFileHeader.VERSION,
				ObjectCount = Objects.Count,
			};

			int GetStringIndex(string value)
			{
				if (!stringIndices.TryGetValue(value, out var index))
				{
					index = strings.Count;

					strings.Add(value);
					stringIndices.Add(value, index);
				}

				return index;
			}

			writer.Skip<UiObjectFileHeader>(1);

			header.ObjectsOffset = writer.Size;

			foreach (var obj in Objects)
			{
				writer.Write<int>([obj.Parameters.Count]);

				foreach (var (type, value) in obj.Parameters)
				{
					var (flags, bits) = value switch
					{
						int intValue => (UiParameterFlag.None, intValue),
						string stringValue => (UiParameterFlag.String, GetStringIndex(stringValue)),
						float floatValue => (UiParameterFlag.Float, BitConverter.SingleToInt32Bits(floatValue)),
						_ => throw new InvalidDataException($"{type} of {obj.Name} has a value that can't be saved"),
					};

					writer.Write<UiParameterItem>([new UiParameterItem { Type = type, Flags = flags, Value = bits }]);
				}
			}

			header.StringCount = strings.Count;
			header.StringsOffset = writer.Size;

			foreach (var value in strings)
			{
				writer.WriteString(value);
			}

			writer.WriteAt<UiObjectFileHeader>([header], 0);

			return writer.ToArray();
		}

		public UiObject Get(string name)
		{
			return Objects[GetIndex(name)];
		}

		public int GetIndex(string name)
		{
			var index = Objects.FindIndex(obj => obj.Name == name);

			return index >= 0 ? index : throw new InvalidDataException($"The menu has no {name}");
		}

		public List<UiObject> GetTree(string name)
		{
			var tree = new List<UiObject> { Get(name) };
			var names = new HashSet<string> { name };

			foreach (var obj in Objects.Where(obj => names.Contains(obj.Parent)))
			{
				tree.Add(obj);
				names.Add(obj.Name);
			}

			return tree;
		}
	}
}
