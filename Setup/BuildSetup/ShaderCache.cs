namespace BuildSetup
{
	public class ShaderCache(SetupContext context) : SetupStep(context)
	{
		private readonly TaskRunner _runner = new();

		private int _fileCount;
		private int _readFileCount;
		private int _shaderCount;
		private int _translatedShaderCount;

		public override SetupProgress Progress => _readFileCount == _fileCount && _fileCount > 0
			? new("Translating", _translatedShaderCount, _shaderCount)
			: new("Searching", _readFileCount, _fileCount);

		protected override void Execute()
		{
			var vulkanSdk = new VulkanSdk(Context);

			var outputDir = Context.GetWorkPath("shadercache/vk");

			RecreateDirectory(outputDir);

			var files = new ShaderFinder(Context.GameFiles).FindFiles();

			var keys = new HashSet<string>();
			var keyMap = new SortedDictionary<string, string>(StringComparer.Ordinal);

			_fileCount = files.Count;

			foreach (var shaders in files.AsParallel().AsOrdered().WithMergeOptions(ParallelMergeOptions.NotBuffered).Select(file => ReadShaders(file.File, file.Read)))
			{
				foreach (var (path, key, permutation, readsStencil) in shaders)
				{
					if (permutation.Programs.Any(program => program.Type == ShaderProgramType.Compute))
					{
						continue;
					}

					keyMap.TryAdd(path, key);

					if (keys.Add(key))
					{
						_shaderCount++;
						_runner.Run(() => TranslateShader(vulkanSdk, path, key, permutation, readsStencil, outputDir));
					}
				}

				_readFileCount++;
			}

			_runner.Wait();

			File.WriteAllLines(Path.Combine(outputDir, "keymap.txt"), keyMap.Select(pair => $"{pair.Key}={pair.Value}"));

			DeleteUserCache();

			Context.Log(SetupMessageType.Info, $"Shaders: {keyMap.Count}, different ones: {keys.Count}");

			if (ErrorCount > 0)
			{
				Context.Log(SetupMessageType.Error, $"{ErrorCount} files or shaders failed");
			}
		}

		private static void RecreateDirectory(string path)
		{
			if (Directory.Exists(path))
			{
				Directory.Delete(path, true);
			}

			Directory.CreateDirectory(path);
		}

		private void DeleteUserCache()
		{
			if (!Directory.Exists(Context.UserShaderCacheDir))
			{
				return;
			}

			try
			{
				Directory.Delete(Context.UserShaderCacheDir, true);
			}
			catch (Exception e) when (e is IOException or UnauthorizedAccessException)
			{
				Context.Log(SetupMessageType.Warning, $"{Context.UserShaderCacheDir} could not be deleted: {e.Message}");
			}
		}

		private List<(string Path, string Key, ShaderPermutation Permutation, bool ReadsStencil)> ReadShaders(string file, Func<List<FoundShader>> read)
		{
			try
			{
				return [.. read().SelectMany(shader => shader.Shader.Permutations.Select((permutation, index) =>
					($"{shader.Path}[{index}]", ShaderTranslation.FormatKey(ShaderTranslation.GetKey(permutation)), permutation, shader.ReadsStencil)))];
			}
			catch (Exception e)
			{
				ReportError($"{file}: {e.Message}");

				return [];
			}
		}

		private void TranslateShader(VulkanSdk vulkanSdk, string path, string key, ShaderPermutation permutation, bool readsStencil, string outputDir)
		{
			try
			{
				if (Context.Version == GameVersion.Switch2)
				{
					if (ParticleShadowPatch.IsNeeded(path))
					{
						ParticleShadowPatch.Apply(permutation);
					}

					if (AmbientOcclusionPatch.IsNeeded(path))
					{
						AmbientOcclusionPatch.Apply(permutation);
					}
				}

				var messages = new HashSet<string>();
				var programs = ShaderTranslation.TranslateSpirv(permutation, readsStencil, messages);

				foreach (var message in messages)
				{
					Context.Log(SetupMessageType.Warning, $"{path}: {message}");
				}

				var optimizedPrograms = programs.Select(program => program != null ? vulkanSdk.OptimizeSpirv(program) : null).ToArray();

				File.WriteAllBytes(Path.Combine(outputDir, key), permutation.WithSpirv(optimizedPrograms).SaveCacheFile());
			}
			catch (Exception e)
			{
				ReportError($"{path}: {e.Message}");
			}

			Interlocked.Increment(ref _translatedShaderCount);
		}
	}
}
