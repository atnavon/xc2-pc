using System.Collections.Concurrent;
using System.Runtime.InteropServices;
using System.Text;

namespace BuildSetup
{
	public sealed class WwisePackage : IDisposable
	{
		private const uint PACKAGE_MAGIC = 0x4B504B41;
		private const uint HEADER_MAGIC = 0x44484B42;
		private const uint MEDIA_INDEX_MAGIC = 0x58444944;
		private const uint MEDIA_DATA_MAGIC = 0x41544144;
		private const uint OBJECTS_MAGIC = 0x43524948;

		private const uint HASH_OFFSET = 2166136261;
		private const uint HASH_PRIME = 16777619;
		private const string PLAY_EVENT_SUFFIX = "_Play";

		private const byte SOUND_TYPE = 2;
		private const byte ACTION_TYPE = 3;
		private const byte EVENT_TYPE = 4;

		private const int ACTION_TARGET_OFFSET = 2;
		private const int SOUND_SOURCE_OFFSET = 5;
		private const int SOUND_PARENT_OFFSET = 26;

		[StructLayout(LayoutKind.Sequential)]
		private struct PackageHeader
		{
			public uint Magic;
			public int HeaderSize;
			public uint Version;
			public int LanguagesSize;
			public int BanksSize;
			public int StreamsSize;
			public int ExternalsSize;
		}

		[StructLayout(LayoutKind.Sequential)]
		private struct PackageFile
		{
			public uint Id;
			public uint Alignment;
			public int Size;
			public uint Offset;
			public uint LanguageId;
		}

		[StructLayout(LayoutKind.Sequential)]
		private struct MediaItem
		{
			public uint Id;
			public int Offset;
			public int Size;
		}

		private class Bank
		{
			public Dictionary<uint, MediaItem> Media { get; } = [];
			public byte[] MediaData { get; set; } = [];
			public Dictionary<uint, byte[]> Events { get; } = [];
			public Dictionary<uint, byte[]> Actions { get; } = [];
			public Dictionary<uint, byte[]> Sounds { get; } = [];
			public Dictionary<uint, byte[]> SoundsByParent { get; } = [];
		}

		private readonly Stream _stream;
		private readonly Dictionary<uint, PackageFile> _banks;
		private readonly Dictionary<uint, PackageFile> _streams;
		private readonly ConcurrentDictionary<uint, Bank> _loadedBanks = [];
		private readonly Lazy<Dictionary<uint, uint>> _eventBankIds;

		public WwisePackage(Stream stream)
		{
			_stream = stream;

			var header = Utils.Read<PackageHeader>(Read(0, Marshal.SizeOf<PackageHeader>()), 0);

			if (header.Magic != PACKAGE_MAGIC)
			{
				throw new InvalidDataException("Not a sound package");
			}

			var banksOffset = Marshal.SizeOf<PackageHeader>() + header.LanguagesSize;

			_banks = ReadFiles(banksOffset, header.BanksSize);
			_streams = ReadFiles(banksOffset + header.BanksSize, header.StreamsSize);
			_eventBankIds = new(() => _banks.Keys.SelectMany(bankId => GetBank(bankId).Events.Keys.Select(eventId => (EventId: eventId, BankId: bankId))).DistinctBy(item => item.EventId).ToDictionary(item => item.EventId, item => item.BankId));
		}

		public void Dispose()
		{
			_stream.Dispose();
		}

		public bool HasSound(string bankName, string name)
		{
			return GetBank(GetHash(bankName)).Events.ContainsKey(GetEventId(name));
		}

		public byte[]? FindSound(string preferredBankName, string name)
		{
			var bankId = GetHash(preferredBankName);

			if ((_banks.ContainsKey(bankId) && HasSound(preferredBankName, name)) || _eventBankIds.Value.TryGetValue(GetEventId(name), out bankId))
			{
				return ReadSound(GetBank(bankId), name);
			}

			return null;
		}

		public byte[] ReadSound(string bankName, string name)
		{
			return ReadSound(GetBank(GetHash(bankName)), name);
		}

		private byte[] ReadSound(Bank bank, string name)
		{
			var actionId = Utils.Read<uint>(bank.Events[GetEventId(name)], 1);
			var targetId = Utils.Read<uint>(bank.Actions[actionId], ACTION_TARGET_OFFSET);
			var sound = bank.Sounds.TryGetValue(targetId, out var directSound) ? directSound : bank.SoundsByParent[targetId];
			var sourceId = Utils.Read<uint>(sound, SOUND_SOURCE_OFFSET);

			if (bank.Media.TryGetValue(sourceId, out var media))
			{
				return bank.MediaData.AsSpan(media.Offset, media.Size).ToArray();
			}

			return Read(_streams[sourceId]);
		}

		private static uint GetEventId(string name)
		{
			return GetHash($"{name}{PLAY_EVENT_SUFFIX}");
		}

		private Bank GetBank(uint id)
		{
			return _loadedBanks.GetOrAdd(id, id => LoadBank(Read(_banks[id])));
		}

		private static Bank LoadBank(byte[] data)
		{
			if (Utils.Read<uint>(data, 0) != HEADER_MAGIC)
			{
				throw new InvalidDataException("Not a sound bank");
			}

			var bank = new Bank();

			for (int offset = 0; offset < data.Length;)
			{
				var magic = Utils.Read<uint>(data, offset);
				var size = Utils.Read<int>(data, offset + 4);
				var section = data.AsSpan(offset + 8, size);

				switch (magic)
				{
					case MEDIA_INDEX_MAGIC:
						foreach (var item in MemoryMarshal.Cast<byte, MediaItem>(section))
						{
							bank.Media[item.Id] = item;
						}

						break;
					case MEDIA_DATA_MAGIC:
						bank.MediaData = section.ToArray();
						break;
					case OBJECTS_MAGIC:
						LoadObjects(bank, section);
						break;
				}

				offset += 8 + size;
			}

			return bank;
		}

		private static void LoadObjects(Bank bank, ReadOnlySpan<byte> data)
		{
			var count = Utils.Read<int>(data, 0);
			var offset = 4;

			for (int i = 0; i < count; ++i)
			{
				var type = data[offset];
				var size = Utils.Read<int>(data, offset + 1);
				var id = Utils.Read<uint>(data, offset + 5);
				var content = data.Slice(offset + 9, size - 4).ToArray();

				switch (type)
				{
					case EVENT_TYPE:
						bank.Events[id] = content;
						break;
					case ACTION_TYPE:
						bank.Actions[id] = content;
						break;
					case SOUND_TYPE:
						bank.Sounds[id] = content;
						bank.SoundsByParent.TryAdd(Utils.Read<uint>(content, SOUND_PARENT_OFFSET), content);
						break;
				}

				offset += 5 + size;
			}
		}

		private Dictionary<uint, PackageFile> ReadFiles(int offset, int size)
		{
			var data = Read(offset, size);
			var count = Utils.Read<int>(data, 0);

			return Utils.ReadArray<PackageFile>(data, 4, count).DistinctBy(file => file.Id).ToDictionary(file => file.Id);
		}

		private byte[] Read(PackageFile file)
		{
			return Read((long)file.Offset * file.Alignment, file.Size);
		}

		private byte[] Read(long offset, int size)
		{
			var data = new byte[size];

			lock (_stream)
			{
				_stream.Position = offset;
				_stream.ReadExactly(data);
			}

			return data;
		}

		private static uint GetHash(string name)
		{
			var hash = HASH_OFFSET;

			foreach (var value in Encoding.ASCII.GetBytes(name.ToLowerInvariant()))
			{
				hash = (hash * HASH_PRIME) ^ value;
			}

			return hash;
		}
	}
}
