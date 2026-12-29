namespace BuildSetup
{
	public class PostShaderPatch(SetupContext context) : SetupStep(context)
	{
		private const string SHADER_LIST_FILE = "monolib/shader/shd_post.wishp";
		private const int POST_CATEGORY = 3;
		private const string VERTEX_COUNT_INPUT = "vVtxSize";
		private const string VERTEX_COUNT_BLOCK = "U_MpfVtx";
		private const byte VERTEX_COUNT_LOCATION = 3;

		private static readonly ShaderBinding _fragmentBinding = new() { Stage = (byte)ShaderProgramType.Fragment, Register = 0 };

		private int _completedCount;
		private int _totalCount;

		public override SetupProgress Progress => new("Compiling", _completedCount, _totalCount);

		protected override void Execute()
		{
			var vulkanSdk = new VulkanSdk(Context);
			var shaderList = new ShaderList(Context.GameFiles.Read(SHADER_LIST_FILE));

			foreach (var permutation in shaderList.Shaders.SelectMany(shader => shader.Permutations))
			{
				ShaderTranslation.RemapShader(permutation);
			}

			var lutShader = FindShader(shaderList, "LutSRGBBldDep");
			var resolveShader = FindShader(shaderList, "tmaaResolve");
			var raytraceShader = FindShader(shaderList, "swRaytrace");
			var raytraceBlurShader = FindShader(shaderList, "swRaytraceBlur");

			Shader[] motionVectorShaders = Context.Version == GameVersion.Switch2 ? [] : [CreateShader("superResMvec", [], 0)];

			Shader[] newShaders =
			[
				CreateShader("HdrDebug", [new("gParm", 0)], 16),
				CreateShader("HdrOutput", [new("gParm", 0)], 16),
				CloneShader(lutShader, "HdrLut", "hdrParm"),
				CloneShader(resolveShader, "HdrResolve"),
				.. motionVectorShaders,
				CreateShader("superResMvecCloud", [new("gFragToUV", 0), new("gProjInv", 16), new("gProj", 80), new("gToPrevScreen", 144)], 208),
				CreateShader("blmBlurWide", [new("gSize", 0), new("ofs[0]", 16)], 96),
			];

			var streamOutShaders = shaderList.Shaders.Where(shader => shader.Permutations.Any(permutation => permutation.Inputs.Any(input => input.Name == VERTEX_COUNT_INPUT))).ToArray();

			_totalCount = newShaders.Concat(streamOutShaders).Sum(shader => shader.Permutations.Length) + raytraceShader.Permutations.Length + raytraceBlurShader.Permutations.Length;

			foreach (var shader in newShaders)
			{
				Compile(vulkanSdk, shader, "Screen_Vertex.glsl", $"{shader.Name}_Fragment.glsl");
				shaderList.Add(POST_CATEGORY, shader);
			}

			Compile(vulkanSdk, raytraceShader, "swRaytrace_Vertex.glsl", "swRaytrace_Fragment.glsl");
			Compile(vulkanSdk, raytraceBlurShader, "Screen_Vertex.glsl", "swRaytraceBlur_Fragment.glsl");

			foreach (var shader in streamOutShaders)
			{
				PatchVertexCount(vulkanSdk, shader);
			}

			var outputPath = Context.GetWorkPath(SHADER_LIST_FILE);

			Directory.CreateDirectory(Path.GetDirectoryName(outputPath)!);
			File.WriteAllBytes(outputPath, shaderList.Save());

			Context.Log(SetupMessageType.Info, $"Post shaders: {newShaders.Length} added, {streamOutShaders.Length + 2} replaced");
		}

		private void PatchVertexCount(VulkanSdk vulkanSdk, Shader shader)
		{
			for (int i = 0; i < shader.Permutations.Length; ++i)
			{
				var permutation = shader.Permutations[i].WithUniformBlock(VERTEX_COUNT_BLOCK, ShaderProgramType.Vertex, VERTEX_COUNT_LOCATION, 16, [new(VERTEX_COUNT_INPUT, 0)]);
				var messages = new HashSet<string>();
				var programs = ShaderTranslation.TranslateSpirv(permutation, false, messages);

				foreach (var message in messages)
				{
					Context.Log(SetupMessageType.Warning, $"{shader.Name}: {message}");
				}

				shader.Permutations[i] = permutation.WithSpirv([.. programs.Select(program => program != null ? vulkanSdk.OptimizeSpirv(program) : null)]);

				Interlocked.Increment(ref _completedCount);
			}
		}

		private static Shader FindShader(ShaderList shaderList, string name)
		{
			return shaderList.Shaders.FirstOrDefault(shader => shader.Name == name) ?? throw new InvalidDataException($"{SHADER_LIST_FILE} has no shader {name}");
		}

		private static Shader CreateShader(string name, ShaderValue[] values, ushort uniformBlockSize)
		{
			return new Shader
			{
				Name = name,
				Permutations =
				[
					new ShaderPermutation
					{
						Textures = [new ShaderImage { Name = "s0", Location = 0, Bindings = [_fragmentBinding] }],
						TextureSlots = [0],
						Values = values,
						UniformBlocks = values.Length == 0 ? [] : [new ShaderBuffer
						{
							Name = "U_POST",
							ValueCount = (short)values.Length,
							FirstValueIndex = 0,
							Location = 0,
							Size = uniformBlockSize,
							Bindings = [_fragmentBinding],
						}],
						UniformBlockSlots = values.Length == 0 ? [] : [0],
					},
				],
			};
		}

		private static Shader CloneShader(Shader baseShader, string name, string? extraValue = null)
		{
			return new Shader
			{
				Name = name,
				ShaderMode = baseShader.ShaderMode,
				FetchType = baseShader.FetchType,
				FetchMode = baseShader.FetchMode,
				Declarations = baseShader.Declarations,
				Permutations = [.. baseShader.Permutations.Select(permutation => ClonePermutation(permutation, extraValue))],
			};
		}

		private static ShaderPermutation ClonePermutation(ShaderPermutation basePermutation, string? extraValue)
		{
			var baseBlock = basePermutation.UniformBlocks.Single();

			return new ShaderPermutation
			{
				Textures = basePermutation.Textures,
				TextureSlots = basePermutation.TextureSlots,
				Inputs = basePermutation.Inputs,
				Values = extraValue == null ? basePermutation.Values : [.. basePermutation.Values, new ShaderValue(extraValue, baseBlock.Size)],
				UniformBlocks =
				[
					new ShaderBuffer
					{
						Name = baseBlock.Name,
						ValueCount = (short)(baseBlock.ValueCount + (extraValue == null ? 0 : 1)),
						FirstValueIndex = baseBlock.FirstValueIndex,
						Location = baseBlock.Location,
						Size = (ushort)(baseBlock.Size + (extraValue == null ? 0 : 16)),
						Bindings = baseBlock.Bindings,
					},
				],
				UniformBlockSlots = basePermutation.UniformBlockSlots,
			};
		}

		internal static (string Name, int Value)[] GetVersionDefines(GameVersion version)
		{
			return version == GameVersion.Switch2 ? [("SWITCH2_EDITION", 1)] : [];
		}

		internal static byte[] ReadSource(string file)
		{
			using var stream = typeof(PostShaderPatch).Assembly.GetManifestResourceStream(file) ?? throw new FileNotFoundException($"The setup has no shader {file}");

			var source = new byte[stream.Length];

			stream.ReadExactly(source);

			return source;
		}

		private void Compile(VulkanSdk vulkanSdk, Shader shader, string vertexFile, string fragmentFile)
		{
			var vertexSource = ReadSource(vertexFile);
			var fragmentSource = ReadSource(fragmentFile);

			Parallel.For(0, shader.Permutations.Length, i =>
			{
				var defines = shader.Declarations.Select(declaration => (declaration.Name, (i / declaration.IndexMultiplier % declaration.MaxValue) + 1)).ToArray();
				var programs = new byte[]?[(int)ShaderProgramType.Count];

				programs[(int)ShaderProgramType.Vertex] = vulkanSdk.CompileGlsl(vertexFile, vertexSource, ShaderProgramType.Vertex, []);
				programs[(int)ShaderProgramType.Fragment] = vulkanSdk.CompileGlsl(fragmentFile, fragmentSource, ShaderProgramType.Fragment, [.. defines, .. GetVersionDefines(Context.Version)]);

				shader.Permutations[i] = shader.Permutations[i].WithSpirv(programs);

				Interlocked.Increment(ref _completedCount);
			});
		}
	}
}
