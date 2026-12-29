namespace BuildSetup
{
	public class LayoutShaderPatch(SetupContext context) : SetupStep(context)
	{
		private const string SHADER_LIST_FILE = "monolib/shader/shd_layout.wishp";
		private const string BASE_SHADER_NAME = "layTex";
		private const string SHADER_NAME = "layTexHdr";

		private static readonly HashSet<string> _declarationNames = ["MENU_WORLD_TYPE", "MENU_MASKOBJ_TYPE", "MENU_SECTEX_TYPE"];

		private int _completedCount;
		private int _totalCount;

		public override SetupProgress Progress => new("Compiling", _completedCount, _totalCount);

		protected override void Execute()
		{
			var vulkanSdk = new VulkanSdk(Context);
			var shaderList = new ShaderList(Context.GameFiles.Read(SHADER_LIST_FILE));
			var baseShader = shaderList.Shaders.FirstOrDefault(shader => shader.Name == BASE_SHADER_NAME) ?? throw new InvalidDataException($"{SHADER_LIST_FILE} has no shader {BASE_SHADER_NAME}");
			var baseDeclarations = baseShader.Declarations.Where(declaration => _declarationNames.Contains(declaration.Name)).OrderBy(declaration => declaration.IndexMultiplier).ToArray();

			if (baseDeclarations.Length != _declarationNames.Count)
			{
				throw new InvalidDataException($"{BASE_SHADER_NAME} doesn't have the declarations {string.Join(", ", _declarationNames)}");
			}

			var declarations = new ShaderDeclaration[baseDeclarations.Length];
			var permutationCount = 1;

			for (int i = 0; i < declarations.Length; ++i)
			{
				declarations[i] = baseDeclarations[i] with { IndexMultiplier = permutationCount };
				permutationCount *= baseDeclarations[i].MaxValue;
			}

			_totalCount = permutationCount;

			var source = PostShaderPatch.ReadSource($"{SHADER_NAME}_Fragment.glsl");
			var permutations = new ShaderPermutation[permutationCount];

			Parallel.For(0, permutationCount, i =>
			{
				var values = declarations.Select(declaration => i / declaration.IndexMultiplier % declaration.MaxValue).ToArray();
				var basePermutation = baseShader.Permutations[values.Select((value, index) => value * baseDeclarations[index].IndexMultiplier).Sum()];
				var messages = new HashSet<string>();
				var programs = ShaderTranslation.TranslateSpirv(basePermutation, false, messages);

				foreach (var message in messages)
				{
					Context.Log(SetupMessageType.Warning, $"{BASE_SHADER_NAME}: {message}");
				}

				programs[(int)ShaderProgramType.Vertex] = vulkanSdk.OptimizeSpirv(programs[(int)ShaderProgramType.Vertex]!);
				programs[(int)ShaderProgramType.Fragment] = vulkanSdk.CompileGlsl(SHADER_NAME, source, ShaderProgramType.Fragment, [.. declarations.Select((declaration, index) => (declaration.Name, values[index] + 1)), .. PostShaderPatch.GetVersionDefines(Context.Version)]);

				permutations[i] = basePermutation.WithSpirv(programs);

				Interlocked.Increment(ref _completedCount);
			});

			shaderList.Add(shaderList.Categories.Length - 1, new Shader
			{
				Name = SHADER_NAME,
				ShaderMode = baseShader.ShaderMode,
				FetchType = baseShader.FetchType,
				FetchMode = baseShader.FetchMode,
				Declarations = declarations,
				Permutations = permutations,
			});

			var outputPath = Context.GetWorkPath(SHADER_LIST_FILE);

			Directory.CreateDirectory(Path.GetDirectoryName(outputPath)!);
			File.WriteAllBytes(outputPath, shaderList.Save());

			Context.Log(SetupMessageType.Info, "Menu shaders: 1 added");
		}
	}
}
