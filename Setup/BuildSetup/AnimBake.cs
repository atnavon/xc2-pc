namespace BuildSetup
{
	public class AnimBake(SetupContext context) : SetupStep(context)
	{
		private static readonly HashSet<int> _noFrames = [];
		private readonly TaskRunner _runner = new();

		private int _animationCount;
		private int _changedCount;
		private int _poseHoldCount;
		private int _trackHoldCount;
		private int _fileCount;
		private int _completedFileCount;
		private long _oldSize;
		private long _newSize;

		public override SetupProgress Progress => new("Patching", _completedFileCount, _fileCount);

		protected override void Execute()
		{
			var files = new List<(string File, Action<string> Bake)>();

			files.AddRange(Context.GameFiles.Find(".mot").Select(file => (file, (Action<string>)BakeMotionFile)));
			files.AddRange(Context.GameFiles.Find(".evpa", "event").Select(file => (file, (Action<string>)BakeEventPack)));
			files.AddRange(Context.GameFiles.Find(".motstm", "event").Select(file => (file, (Action<string>)BakeEventStreamPack)));

			_fileCount = files.Count;

			foreach (var (file, bake) in files)
			{
				_runner.Run(() =>
				{
					bake(file);

					Interlocked.Increment(ref _completedFileCount);
				});
			}

			_runner.Wait();

			Context.Log(SetupMessageType.Info, $"Animations: {_animationCount}, changed: {_changedCount}, whole poses held: {_poseHoldCount}, tracks with holds: {_trackHoldCount}");
			Context.Log(SetupMessageType.Info, $"Size of the written files: {_oldSize >> 20} MB before, {_newSize >> 20} MB now");

			if (ErrorCount > 0)
			{
				Context.Log(SetupMessageType.Error, $"{ErrorCount} animations failed and were not changed");
			}
		}

		private void AddSizes(long oldSize, long newSize)
		{
			Interlocked.Add(ref _oldSize, oldSize);
			Interlocked.Add(ref _newSize, newSize);
		}

		private void BakeMotionFile(string file)
		{
			var data = Context.GameFiles.Read(file);
			var isChanged = false;

			var newData = Sar1.Repack(data, (name, fileData) =>
			{
				if (!Animation.IsAnimation(fileData))
				{
					return fileData;
				}

				var newFileData = BakeAnimation($"{Path.GetFileName(file)}/{name}", fileData, _noFrames);

				isChanged |= newFileData != fileData;

				return newFileData;
			});

			if (!isChanged)
			{
				return;
			}

			var outputPath = Context.GetWorkPath(file);

			Directory.CreateDirectory(Path.GetDirectoryName(outputPath)!);
			File.WriteAllBytes(outputPath, newData);
			AddSizes(data.Length, newData.Length);
		}

		private void BakeEventPack(string file)
		{
			var data = Context.GameFiles.Read(file);
			var pack = EventPack.Read(file, data);
			var isChanged = false;

			foreach (var packFile in pack.Files)
			{
				if (!Animation.IsAnimation(packFile.Data))
				{
					continue;
				}

				var newData = BakeAnimation(packFile.Path, packFile.Data, _noFrames);

				isChanged |= newData != packFile.Data;
				packFile.Data = newData;
			}

			if (!isChanged)
			{
				return;
			}

			var outputPath = Context.GetWorkPath(file);

			pack.Write(outputPath);
			AddSizes(data.Length, new FileInfo(outputPath).Length);
		}

		private void BakeEventStreamPack(string file)
		{
			var index = Context.GameFiles.Read(file);
			var data = Context.GameFiles.Read($"{file}_data");
			EventPack pack;

			try
			{
				pack = EventPack.ReadStream(file, index, data);

				if (pack.Files.Any(packFile => !IsValidStreamFile(packFile)))
				{
					throw new InvalidDataException($"{file} doesn't match its data");
				}
			}
			catch (InvalidDataException e)
			{
				Context.Log(SetupMessageType.Warning, $"{e.Message}, skipped");

				return;
			}

			var isChanged = false;

			foreach (var shot in pack.Files.GroupBy(packFile => (GetShotDir(packFile.Path), packFile.Frame)))
			{
				isChanged |= BakeShot([.. shot]);
			}

			if (!isChanged)
			{
				return;
			}

			var outputPath = Context.GetWorkPath(file);

			pack.Write(outputPath);
			AddSizes(data.Length, new FileInfo($"{outputPath}_data").Length);
		}

		private static bool IsValidStreamFile(EventPackFile packFile)
		{
			return Path.GetExtension(packFile.Path).ToLowerInvariant() switch
			{
				".anm" => Animation.IsAnimation(packFile.Data),
				".eva" => Rcha.IsRcha(packFile.Data),
				_ => true,
			};
		}

		private static string GetShotDir(string path)
		{
			var dir = Path.GetDirectoryName(path)!.Replace('\\', '/').ToLowerInvariant();

			return dir[(dir.IndexOf('/') + 1)..];
		}

		private bool BakeShot(EventPackFile[] shot)
		{
			var isChanged = false;
			var cutFrames = new HashSet<int>();
			var tracks = shot.Where(packFile => Rcha.IsRcha(packFile.Data)).Select(packFile => (File: packFile, Rcha: new Rcha(packFile.Data))).ToArray();

			foreach (var (packFile, rcha) in tracks)
			{
				if (rcha.IsCamera)
				{
					cutFrames.UnionWith(rcha.FindHolds().Select((flags, frame) => (flags, frame)).Where(hold => hold.flags != RchaHoldFlag.None).Select(hold => hold.frame));
				}
			}

			foreach (var (packFile, rcha) in tracks)
			{
				var holds = rcha.FindHolds();

				foreach (var frame in cutFrames)
				{
					if (frame + 1 < holds.Length)
					{
						holds[frame] = RchaHoldFlag.All;
					}
				}

				if (holds.All(flags => flags == RchaHoldFlag.None))
				{
					continue;
				}

				packFile.Data = rcha.AddTrack(Rcha.HOLD_TRACK_NAME, [.. holds.Select(flags => (float)(uint)flags)]);
				isChanged = true;

				Interlocked.Increment(ref _trackHoldCount);
			}

			foreach (var packFile in shot)
			{
				if (Animation.IsAnimation(packFile.Data))
				{
					var newData = BakeAnimation(packFile.Path, packFile.Data, cutFrames);

					isChanged |= newData != packFile.Data;
					packFile.Data = newData;
				}
			}

			return isChanged;
		}

		private byte[] BakeAnimation(string path, byte[] data, HashSet<int> cutFrames)
		{
			Interlocked.Increment(ref _animationCount);

			try
			{
				var animation = Animation.Parse(data);

				if (animation == null)
				{
					return data;
				}

				var poseHolds = AnimationBaker.Bake(animation, cutFrames);
				var newData = animation.Save();

				if (newData == data)
				{
					return data;
				}

				var errors = AnimationBaker.CalcWholeFrameError(Animation.Parse(data)!, Animation.Parse(newData)!);

				if (!(errors[(int)AnimationChannel.Position] < 0.001f && errors[(int)AnimationChannel.Rotation] < 0.002f && errors[(int)AnimationChannel.Scale] < 0.001f))
				{
					ReportError($"{path}: whole frames changed by {string.Join(", ", errors)}");

					return data;
				}

				Interlocked.Increment(ref _changedCount);
				Interlocked.Add(ref _poseHoldCount, poseHolds.Count);

				return newData;
			}
			catch (Exception e)
			{
				ReportError($"{path}: {e.Message}");

				return data;
			}
		}
	}
}
