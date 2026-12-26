using System.Text;

namespace BuildSetup
{
	internal class ArchiveNameTree
	{
		private const int BLOCK_SIZE = 256;
		private const int SEARCH_BLOCK_COUNT = 16;

		private readonly byte[][] _names;
		private readonly List<ArchiveNode> _nodes = [];
		private readonly List<int> _freeCounts = [];
		private readonly StructWriter _strings = new();
		private int _firstFreeBlock;

		public ArchiveNode[] Nodes => [.. _nodes];
		public byte[] Strings { get; }

		public ArchiveNameTree(IEnumerable<string> names)
		{
			_names = [.. names.Select(name => Ascii.IsValid(name) && !name.Contains('\0') ? Encoding.ASCII.GetBytes(name) : throw new InvalidDataException($"{name} has characters that don't work in an archive"))];

			AddBlock();

			_nodes[0] = new ArchiveNode { NextIndex = 0, PrevIndex = -1 };
			_freeCounts[0]--;

			_strings.Skip<int>(1);

			AddChildren(0, 0, _names.Length, 0);

			_strings.WriteAt<int>([_strings.Size], 0);

			Strings = _strings.ToArray();
		}

		private bool IsFree(int index)
		{
			return index != 0 && _nodes[index].PrevIndex < 0;
		}

		private void AddBlock()
		{
			_nodes.AddRange(Enumerable.Repeat(new ArchiveNode { NextIndex = 0, PrevIndex = -1 }, BLOCK_SIZE));
			_freeCounts.Add(BLOCK_SIZE);
		}

		private void AddChildren(int index, int start, int end, int depth)
		{
			if (index != 0 && end - start == 1 && _names[start].Length > depth)
			{
				SetNext(index, -_strings.Write<byte>(_names[start].AsSpan(depth)));

				_strings.Write<byte>([0]);
				_strings.Write<byte>(BitConverter.GetBytes(start));

				return;
			}

			var children = new List<(byte Character, int Start)>();

			for (int i = start; i < end; ++i)
			{
				var character = _names[i].Length > depth ? _names[i][depth] : (byte)0;

				if (children.Count == 0 || children[^1].Character != character)
				{
					children.Add((character, i));
				}
			}

			var nextIndex = index == 0 ? 0 : FindNextIndex(children);

			SetNext(index, nextIndex);

			foreach (var (character, _) in children)
			{
				var childIndex = nextIndex ^ character;

				_nodes[childIndex] = new ArchiveNode { NextIndex = 0, PrevIndex = index };
				_freeCounts[childIndex / BLOCK_SIZE]--;
			}

			for (int i = 0; i < children.Count; ++i)
			{
				var (character, childStart) = children[i];
				var childIndex = nextIndex ^ character;

				if (character == 0)
				{
					SetNext(childIndex, childStart);
				}
				else
				{
					AddChildren(childIndex, childStart, i + 1 < children.Count ? children[i + 1].Start : end, depth + 1);
				}
			}
		}

		private void SetNext(int index, int nextIndex)
		{
			_nodes[index] = _nodes[index] with { NextIndex = nextIndex };
		}

		private int FindNextIndex(List<(byte Character, int Start)> children)
		{
			while (_firstFreeBlock < _freeCounts.Count && _freeCounts[_firstFreeBlock] == 0)
			{
				_firstFreeBlock++;
			}

			var firstBlock = children.Count == 1 ? _firstFreeBlock : Math.Max(_firstFreeBlock, _freeCounts.Count - SEARCH_BLOCK_COUNT);

			for (int i = firstBlock; i < _freeCounts.Count; ++i)
			{
				if (_freeCounts[i] < children.Count)
				{
					continue;
				}

				for (int j = 0; j < BLOCK_SIZE; ++j)
				{
					var nextIndex = (i * BLOCK_SIZE) + j;

					if (children.All(child => IsFree(nextIndex ^ child.Character)))
					{
						return nextIndex;
					}
				}
			}

			AddBlock();

			return (_freeCounts.Count - 1) * BLOCK_SIZE;
		}
	}
}
