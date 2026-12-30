using System.Text;

namespace BuildSetup
{
	internal static class BdatTextSheet
	{
		private const string STYLE_MEMBER = "style";
		private const string TEXT_MEMBER = "name";
		private const int FIRST_ROW_ID = 1;

		private static readonly BdatMember[] _members =
		[
			new(STYLE_MEMBER, BdatMemberType.Value, BdatValueType.UInt16),
			new(TEXT_MEMBER, BdatMemberType.Value, BdatValueType.String),
		];

		public static BdatTable Create(string name, (int Style, string Text)[] rows)
		{
			var table = new BdatTable(new BdatSheet(name, _members), FIRST_ROW_ID);

			foreach (var (style, text) in rows)
			{
				AddRow(table, style, text);
			}

			return table;
		}

		public static void AddRow(BdatTable table, int style, string text)
		{
			table.AddRow();
			table.SetInteger(table.LastRowId, STYLE_MEMBER, style);

			SetText(table, table.LastRowId, text);
		}

		public static int GetStyle(BdatTable table, int rowId)
		{
			return (int)table.GetInteger(rowId, STYLE_MEMBER);
		}

		public static string GetText(BdatTable table, int rowId)
		{
			return Encoding.UTF8.GetString(Utils.StringEncoding.GetBytes(table.GetString(rowId, TEXT_MEMBER)));
		}

		public static void SetText(BdatTable table, int rowId, string text)
		{
			table.SetString(rowId, TEXT_MEMBER, Utils.StringEncoding.GetString(Encoding.UTF8.GetBytes(text)));
		}
	}
}