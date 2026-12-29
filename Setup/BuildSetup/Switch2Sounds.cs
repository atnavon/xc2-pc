namespace BuildSetup
{
	public class Switch2Sounds(SetupContext context) : SetupStep(context)
	{
		private const string EFFECT_DIR = "sound/se";
		private const string EFFECT_EXTENSION = ".xsp";
		private const string VOICE_EXTENSION = ".nop";

		private const string VOICE_BANK = "Voice_voice";
		private const string VOICE_PREFIX = "voice_";
		private const string QUEST_BANK = "Voice_sev";
		private const string EVENT_BANK = "Voice_cs";

		private const int VOICE_SUFFIX_LENGTH = 6;
		private const int QUEST_LINE_COUNT = 100;

		private static readonly string[] _effectPackages = ["sound/se.pck", "sound/system.pck"];
		private static readonly (string Dir, string Package)[] _languages = [("jp", "sound/jp.pck"), ("us", "sound/en.pck")];

		private static readonly string[] _characterIds = ["231", "232", "810"];
		private static readonly string[] _extraSuffixes = ["500301", "650102", "970301"];

		private static readonly string[] _otherVoices =
		[
			"01250177",
			"01250178",
			"01440158",
			"01440159",
			"02250177",
			"02250178",
			"03440147",
			"05250177",
			"05250178",
			"06250177",
			"06250178",
			"54440118",
			"54440119",
			"54440120",
			"59440106",
		];

		private static readonly string[] _quests = ["qst650603", "qst650616", "qst650652", "qst650655", "qst650676"];
		private static readonly string[] _events = ["bf80303201", "qst650602", "qst650605", "qst650666"];

		private int _packCount;
		private int _completedPackCount;
		private int _missingSoundCount;

		public override SetupProgress Progress => new("Converting", _completedPackCount, _packCount);

		protected override void Execute()
		{
			CreateEffectPacks();

			var voiceCount = CreateVoices();

			Context.Log(SetupMessageType.Info, $"Sounds: {_packCount} packs, {voiceCount} voices, {_missingSoundCount} sounds are missing in the game files");
		}

		private void CreateEffectPacks()
		{
			var paths = Context.GameFiles.Find(EFFECT_EXTENSION, EFFECT_DIR);
			var packages = _effectPackages.Select(path => new WwisePackage(Context.GameFiles.OpenRead(path))).ToArray();

			_packCount = paths.Length;

			try
			{
				Parallel.ForEach(paths, path =>
				{
					var pack = Path.GetFileNameWithoutExtension(path);

					WriteFile(Context.GetWorkPath(path), Sar1.Fill(Context.GameFiles.Read(path), name => ReadEffect(packages, pack, name)));

					Interlocked.Increment(ref _completedPackCount);
				});
			}
			finally
			{
				foreach (var package in packages)
				{
					package.Dispose();
				}
			}
		}

		private byte[] ReadEffect(WwisePackage[] packages, string pack, string name)
		{
			var sound = packages.Select(package => package.FindSound(pack, name)).FirstOrDefault(sound => sound != null);

			if (sound == null)
			{
				Interlocked.Increment(ref _missingSoundCount);

				return WwiseSound.CreateSilence();
			}

			return WwiseSound.Convert(sound);
		}

		private int CreateVoices()
		{
			var voiceCount = 0;

			void AddVoice(WwisePackage package, string bank, string name, string path)
			{
				WriteFile(Context.GetOutputPath($"{StreamCopy.STREAM_DIR}/{path}{VOICE_EXTENSION}"), WwiseSound.Convert(package.ReadSound(bank, name)));

				voiceCount++;
			}

			foreach (var (language, packagePath) in _languages)
			{
				var voices = Context.GameFiles.Find(VOICE_EXTENSION, $"{StreamCopy.STREAM_DIR}/voice/{language}");

				if (voices.Length == 0)
				{
					continue;
				}

				using var package = new WwisePackage(Context.GameFiles.OpenRead(packagePath));

				var suffixes = voices.Select(Path.GetFileNameWithoutExtension).Where(name => name!.Length >= VOICE_SUFFIX_LENGTH).Select(name => name![^VOICE_SUFFIX_LENGTH..]).Concat(_extraSuffixes).Distinct().ToArray();

				foreach (var name in _characterIds.SelectMany(id => suffixes.Select(suffix => $"{id}{suffix}")).Where(name => package.HasSound(VOICE_BANK, $"{VOICE_PREFIX}{name}")).Concat(_otherVoices))
				{
					AddVoice(package, VOICE_BANK, $"{VOICE_PREFIX}{name}", $"voice/{language}/{name[..^VOICE_SUFFIX_LENGTH]}/{name}");
				}

				foreach (var quest in _quests)
				{
					foreach (var name in Enumerable.Range(1, QUEST_LINE_COUNT).Select(line => $"{quest}_{line:D4}").Where(name => package.HasSound(QUEST_BANK, name)))
					{
						AddVoice(package, QUEST_BANK, name, $"sev/{language}/{quest}/{name}");
					}
				}

				foreach (var name in _events)
				{
					AddVoice(package, EVENT_BANK, name, $"cs/{language}/{name}");
				}
			}

			return voiceCount;
		}

		private static void WriteFile(string path, byte[] data)
		{
			Directory.CreateDirectory(Path.GetDirectoryName(path)!);
			File.WriteAllBytes(path, data);
		}
	}
}
