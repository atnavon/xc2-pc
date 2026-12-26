using System.Diagnostics;
using System.Text;

namespace BuildSetup
{
	public class VulkanSdk
	{
		public const string DIR = "External/Vulkan";
		public const string OPTIMIZER_NAME = "spirv-opt.exe";
		public const string COMPILER_NAME = "glslangValidator.exe";

		private const string TARGET = "--target-env=vulkan1.4";

		private readonly SetupContext _context;
		private readonly string _optimizerPath;
		private readonly string _compilerPath;

		public VulkanSdk(SetupContext context)
		{
			_context = context;
			_optimizerPath = context.GetSourcePath($"{DIR}/bin/{OPTIMIZER_NAME}");
			_compilerPath = context.GetSourcePath($"{DIR}/bin/{COMPILER_NAME}");

			if (!File.Exists(_optimizerPath) || !File.Exists(_compilerPath))
			{
				throw new FileNotFoundException($"{Path.GetDirectoryName(_optimizerPath)} has no shader tools, the step that downloads the Vulkan SDK has to run first");
			}
		}

		public byte[] CompileGlsl(string name, byte[] source, ShaderProgramType type, IEnumerable<(string Name, int Value)> defines)
		{
			var outputPath = _context.GetTempPath($"{Guid.NewGuid()}.spv");

			try
			{
				var startInfo = new ProcessStartInfo
				{
					FileName = _compilerPath,
					RedirectStandardInput = true,
					RedirectStandardOutput = true,
					RedirectStandardError = true,
					UseShellExecute = false,
					CreateNoWindow = true,
				};

				startInfo.ArgumentList.Add("--target-env");
				startInfo.ArgumentList.Add("vulkan1.4");
				startInfo.ArgumentList.Add("-g");
				startInfo.ArgumentList.Add("--stdin");
				startInfo.ArgumentList.Add("-S");
				startInfo.ArgumentList.Add(type switch
				{
					ShaderProgramType.Vertex => "vert",
					ShaderProgramType.Fragment => "frag",
					ShaderProgramType.Geometry => "geom",
					ShaderProgramType.TessControl => "tesc",
					ShaderProgramType.TessEvaluation => "tese",
					ShaderProgramType.Compute => "comp",
					_ => throw new ArgumentOutOfRangeException(nameof(type)),
				});

				foreach (var (define, value) in defines)
				{
					startInfo.ArgumentList.Add($"-D{define}={value}");
				}

				startInfo.ArgumentList.Add("-o");
				startInfo.ArgumentList.Add(outputPath);

				using var process = Process.Start(startInfo)!;

				process.StandardInput.BaseStream.Write(source);
				process.StandardInput.Close();

				var errorTask = process.StandardError.ReadToEndAsync();
				var output = process.StandardOutput.ReadToEnd();

				output += errorTask.Result;

				process.WaitForExit();

				if (process.ExitCode != 0)
				{
					throw new InvalidOperationException($"{name} could not be compiled: {output.Trim()}");
				}

				return OptimizeSpirv(File.ReadAllBytes(outputPath));
			}
			finally
			{
				File.Delete(outputPath);
			}
		}

		public byte[] OptimizeSpirv(byte[] spirv)
		{
			using var output = new MemoryStream();

			if (RunOptimizer(spirv, startInfo => startInfo.RedirectStandardOutput = true, process => process.StandardOutput.BaseStream.CopyTo(output)) != 0)
			{
				var errors = "";

				RunOptimizer(spirv, startInfo => startInfo.RedirectStandardError = true, process => errors = process.StandardError.ReadToEnd());

				throw new InvalidOperationException($"spirv-opt failed: {errors.Trim()}");
			}

			return output.ToArray();
		}

		private int RunOptimizer(byte[] spirv, Action<ProcessStartInfo> setRedirect, Action<Process> readOutput)
		{
			var startInfo = new ProcessStartInfo
			{
				FileName = _optimizerPath,
				RedirectStandardInput = true,
				StandardInputEncoding = new UTF8Encoding(false),
				UseShellExecute = false,
				CreateNoWindow = true,
			};

			setRedirect(startInfo);

			startInfo.ArgumentList.Add(TARGET);
			startInfo.ArgumentList.Add("-O");
			startInfo.ArgumentList.Add("--strip-debug");
			startInfo.ArgumentList.Add("-o");
			startInfo.ArgumentList.Add("-");
			startInfo.ArgumentList.Add("-");

			using var process = Process.Start(startInfo)!;

			try
			{
				process.StandardInput.BaseStream.Write(spirv);
				process.StandardInput.Close();
			}
			catch (IOException)
			{
			}

			readOutput(process);
			process.WaitForExit();

			return process.ExitCode;
		}
	}
}
