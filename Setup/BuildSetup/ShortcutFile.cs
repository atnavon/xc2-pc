using System.Runtime.InteropServices;
using System.Runtime.InteropServices.ComTypes;
using System.Text;

namespace BuildSetup
{
	internal static class ShortcutFile
	{
		private const int MAX_PATH = 260;

		[ComImport]
		[Guid("00021401-0000-0000-C000-000000000046")]
		private class ShellLink
		{
		}

		[ComImport]
		[Guid("000214F9-0000-0000-C000-000000000046")]
		[InterfaceType(ComInterfaceType.InterfaceIsIUnknown)]
		private interface IShellLink
		{
			void GetPath([Out, MarshalAs(UnmanagedType.LPWStr)] StringBuilder path, int maxLength, nint findData, uint flags);
			void GetIDList(out nint idList);
			void SetIDList(nint idList);
			void GetDescription([Out, MarshalAs(UnmanagedType.LPWStr)] StringBuilder text, int maxLength);
			void SetDescription([MarshalAs(UnmanagedType.LPWStr)] string text);
			void GetWorkingDirectory([Out, MarshalAs(UnmanagedType.LPWStr)] StringBuilder dir, int maxLength);
			void SetWorkingDirectory([MarshalAs(UnmanagedType.LPWStr)] string dir);
			void GetArguments([Out, MarshalAs(UnmanagedType.LPWStr)] StringBuilder arguments, int maxLength);
			void SetArguments([MarshalAs(UnmanagedType.LPWStr)] string arguments);
			void GetHotkey(out short hotkey);
			void SetHotkey(short hotkey);
			void GetShowCmd(out int command);
			void SetShowCmd(int command);
			void GetIconLocation([Out, MarshalAs(UnmanagedType.LPWStr)] StringBuilder path, int maxLength, out int index);
			void SetIconLocation([MarshalAs(UnmanagedType.LPWStr)] string path, int index);
			void SetRelativePath([MarshalAs(UnmanagedType.LPWStr)] string path, uint reserved);
			void Resolve(nint window, uint flags);
			void SetPath([MarshalAs(UnmanagedType.LPWStr)] string path);
		}

		public static void Write(string path, string targetPath)
		{
			var link = (IShellLink)new ShellLink();

			link.SetPath(targetPath);
			link.SetWorkingDirectory(Path.GetDirectoryName(targetPath)!);

			((IPersistFile)link).Save(path, true);
		}

		public static string ReadTargetPath(string path)
		{
			var link = (IShellLink)new ShellLink();
			var targetPath = new StringBuilder(MAX_PATH);

			((IPersistFile)link).Load(path, 0);

			link.GetPath(targetPath, targetPath.Capacity, 0, 0);

			return targetPath.ToString();
		}
	}
}
