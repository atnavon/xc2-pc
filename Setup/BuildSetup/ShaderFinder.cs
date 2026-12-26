namespace BuildSetup
{
	public record FoundShader(string Path, Shader Shader, bool ReadsStencil);

	public class ShaderFinder(GameFiles gameFiles)
	{
		public List<(string File, Func<List<FoundShader>> Read)> FindFiles()
		{
			var files = new List<(string File, Func<List<FoundShader>> Read)>();

			void Add(string extension, string dir, Func<string, List<FoundShader>> read)
			{
				files.AddRange(gameFiles.Find(extension, dir).Order(StringComparer.OrdinalIgnoreCase).Select(file => (file, (Func<List<FoundShader>>)(() => read(file)))));
			}

			Add(".wishp", "", file => GetShaders("post", Path.GetFileNameWithoutExtension(file), new ShaderList(gameFiles.Read(file)), []));
			Add(".wiefb", "effect", file => ReadEffect(gameFiles.Read(file)));
			Add(".evpa", "event", ReadEventPack);
			Add(".wimdo", "", file => ReadModel(gameFiles.Read(file), "model", Path.GetFileNameWithoutExtension(file), Path.ChangeExtension(file, ".wismt")));
			Add(".wismhd", "map", ReadMap);

			return files;
		}

		private static List<FoundShader> GetShaders(string type, string name, ShaderList shaderList, bool[] readsStencil)
		{
			return [.. shaderList.Shaders.Select((shader, index) => new FoundShader($"{type}/{name}/{shader.Name}", shader, index < readsStencil.Length && readsStencil[index]))];
		}

		private static bool[] ReadStencilUse(ReadOnlySpan<byte> materials)
		{
			var header = Utils.Read<MaterialListHeader>(materials, 0);
			var techniques = Utils.ReadArray<MaterialTechnique>(materials, header.TechniquesOffset, header.TechniqueCount);
			var readsStencil = new bool[techniques.Length];

			for (int i = 0; i < techniques.Length; ++i)
			{
				readsStencil[i] = Utils.ReadArray<MaterialTechniqueTextureType>(materials, techniques[i].TexturesOffset, techniques[i].TextureCount).Contains(MaterialTechniqueTextureType.Stencil);
			}

			return readsStencil;
		}

		private List<FoundShader> ReadEventPack(string file)
		{
			var pack = EventPack.Read(file, gameFiles.Read(file));

			return [.. pack.Files.Where(packFile => packFile.Path.EndsWith(".wiefb", StringComparison.OrdinalIgnoreCase)).SelectMany(packFile => ReadEffect(packFile.Data))];
		}

		private List<FoundShader> ReadEffect(byte[] data)
		{
			return [.. EffectPack.ReadModels(data).SelectMany(model => ReadModel(model.Data, "effect", model.Name, null))];
		}

		private List<FoundShader> ReadModel(ReadOnlySpan<byte> data, string type, string name, string? streamingFile)
		{
			var header = Utils.Read<ModelHeader>(data, 0);

			if (header.Magic != ModelHeader.MXMD_MAGIC || header.Version != ModelHeader.VERSION)
			{
				return [];
			}

			var readsStencil = ReadStencilUse(data[header.MaterialsOffset..]);

			if (header.StreamingOffset != 0)
			{
				var streamingData = data[header.StreamingOffset..];
				var streamingHeader = Utils.Read<ModelStreamingHeader>(streamingData, 0);

				if (streamingHeader.Version == ModelStreamingHeader.VERSION && streamingHeader.Flags.HasFlag(ModelStreamingFlag.HasShaders))
				{
					if (streamingFile == null || !gameFiles.Exists(streamingFile))
					{
						return [];
					}

					var blocks = Utils.ReadArray<ModelStreamingBlock>(streamingData, streamingHeader.BlocksOffset, streamingHeader.BlockCount);
					var resources = Utils.ReadArray<ModelStreamingResource>(streamingData, streamingHeader.ResourcesOffset, streamingHeader.ResourceCount);
					var resource = resources[streamingHeader.ShaderResourceIndex];
					var block = gameFiles.ReadCompressedBlock(streamingFile, blocks[streamingHeader.MiscBlockIndex].DataOffset);

					return GetShaders(type, name, new ShaderList(block.AsSpan(resource.DataOffset, resource.DataSize)), readsStencil);
				}
			}

			if (header.ShadersOffset == 0)
			{
				throw new InvalidDataException($"{type} {name} has no shaders");
			}

			return GetShaders(type, name, new ShaderList(data[header.ShadersOffset..]), readsStencil);
		}

		private List<FoundShader> ReadMap(string file)
		{
			ReadOnlySpan<byte> data = gameFiles.Read(file);

			var header = Utils.Read<MapHeader>(data, 0);

			if (header.Magic != MapHeader.MSMD_MAGIC || header.Version != MapHeader.VERSION)
			{
				return [];
			}

			var shaders = new List<FoundShader>();
			var mapName = Path.GetFileNameWithoutExtension(file);
			var dir = file[..(file.LastIndexOf('/') + 1)];
			var streamingFileName = header.StreamingFileNameOffset != 0 ? Utils.ReadString(data[(header.StringsOffset + header.StreamingFileNameOffset)..]) : "";
			var streamingFile = $"{dir}{(streamingFileName == "" ? mapName : streamingFileName)}.wismda";

			if (header.InstanceModelsOffset != 0)
			{
				var modelsData = data[header.InstanceModelsOffset..];
				var modelsHeader = Utils.Read<MapInstanceModelsHeader>(modelsData, 0);

				foreach (var group in Utils.ReadArray<MapInstanceModelGroup>(modelsData, modelsHeader.GroupsOffset, modelsHeader.GroupCount))
				{
					var modelFileName = group.StreamingFileNameOffset != 0 ? Utils.ReadString(modelsData[group.StreamingFileNameOffset..]) : "";

					shaders.AddRange(ReadModel(modelsData[group.ModelOffset..], "seam", $"{mapName}_{modelFileName}", $"{dir}{(modelFileName == "" ? mapName : modelFileName)}.wismt"));
				}
			}

			void AddResources(string kind, IEnumerable<int> dataOffsets, Func<byte[], (int Materials, int Shaders)> readOffsets)
			{
				foreach (var (index, dataOffset) in dataOffsets.Index())
				{
					var resourceData = gameFiles.ReadCompressedBlock(streamingFile, dataOffset);
					var offsets = readOffsets(resourceData);

					shaders.AddRange(GetShaders("seam", $"{mapName}_{kind}_{index}", new ShaderList(resourceData.AsSpan(offsets.Shaders)), ReadStencilUse(resourceData.AsSpan(offsets.Materials))));
				}
			}

			AddResources("base", Utils.ReadArray<MapBaseResource>(data, header.BaseResourcesOffset, header.BaseResourceCount).Select(resource => resource.DataOffset), resourceData =>
			{
				var resourceHeader = Utils.Read<MapBaseHeader>(resourceData, 0);

				return (resourceHeader.MaterialsOffset, resourceHeader.ShadersOffset);
			});

			AddResources("env", Utils.ReadArray<MapEnvironmentResource>(data, header.EnvironmentResourcesOffset, header.EnvironmentResourceCount).Select(resource => resource.DataOffset), resourceData =>
			{
				var resourceHeader = Utils.Read<MapEnvironmentHeader>(resourceData, 0);

				return (resourceHeader.MaterialsOffset, resourceHeader.ShadersOffset);
			});

			AddResources("inst", Utils.ReadArray<MapInstanceResource>(data, header.InstanceResourcesOffset, header.InstanceResourceCount).Select(resource => resource.DataOffset), resourceData =>
			{
				var resourceHeader = Utils.Read<MapInstanceHeader>(resourceData, 0);

				return (resourceHeader.MaterialsOffset, resourceHeader.ShadersOffset);
			});

			AddResources("low", Utils.ReadArray<MapLowResource>(data, header.LowResourcesOffset, header.LowResourceCount).Select(resource => resource.DataOffset), resourceData =>
			{
				var resourceHeader = Utils.Read<MapLowHeader>(resourceData, 0);

				return (resourceHeader.MaterialsOffset, resourceHeader.ShadersOffset);
			});

			return shaders;
		}
	}
}
