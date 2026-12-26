#include "BuildInfoBdat.h"

#include "Util.h"

#include "bdat/Manager.h"
#include "bdat/Sheet.h"

ui::BuildInfoBdat::BuildInfoBdat(const char* InSheetName)
{
	SheetName = InSheetName;
}

ui::BuildInfoBdat::~BuildInfoBdat()
{
}

uint32 ui::BuildInfoBdat::GetObjCount() const
{
	const bdat::Sheet* Sheet = bdat::Manager::GetSheet(SheetName);

	return Sheet->GetRowCount();
}

ui::BuildInfoObj ui::BuildInfoBdat::GetObjBuildInfo(uint32 InIndex) const
{
	const bdat::Sheet* Sheet = bdat::Manager::GetSheet(SheetName);

	ui::BuildInfoObj BuildInfo;

	BuildInfo.Type = Sheet->GetUInt8("type", InIndex);

	if (const bdat::Property* Property = Sheet->GetProperty("name"))
	{
		BuildInfo.Name = ui::Name(Sheet->GetString(Property, InIndex));
	}

	if (const bdat::Property* Property = Sheet->GetProperty("parent"))
	{
		BuildInfo.Parent = ui::Name(Sheet->GetString(Property, InIndex));
	}

	if (const bdat::Property* Property = Sheet->GetProperty("attach_layout"))
	{
		BuildInfo.AttachLayout = Sheet->GetString(Property, InIndex);
	}

	if (const bdat::Property* OffsetXProperty = Sheet->GetProperty("offs_x"))
	{
		if (const bdat::Property* OffsetYProperty = Sheet->GetProperty("offs_y"))
		{
			BuildInfo.Offset.X = Sheet->GetUInt16(OffsetXProperty, InIndex);
			BuildInfo.Offset.Y = Sheet->GetUInt16(OffsetYProperty, InIndex);
		}
	}

	if (const bdat::Property* Property = Sheet->GetProperty("priority"))
	{
		BuildInfo.Priority = Sheet->GetUInt16(Property, InIndex);
	}

	if (const bdat::Property* Property = Sheet->GetProperty("def_undisp"))
	{
		BuildInfo.bHide = Sheet->GetUInt8(Property, InIndex) == 1;
	}

	if (const bdat::Property* Property = Sheet->GetProperty("resource"))
	{
		if (uint32 FileId = Sheet->GetUInt16(Property, InIndex))
		{
			const bdat::Sheet* ResourceSheet = nullptr;

			switch (BuildInfo.Type)
			{
				case 2:
				case 6:
					ResourceSheet = ui::Util::GetBdatSheet(ui::BdatSheet_MNU_ResImage);
					break;
				case 3:
				case 7:
					ResourceSheet = ui::Util::GetBdatSheet(ui::BdatSheet_MNU_ResLayout);
					break;
				case 8:
					ResourceSheet = ui::Util::GetBdatSheet(ui::BdatSheet_MNU_ResFont);
					break;
				case 9:
					ResourceSheet = ui::Util::GetBdatSheet(ui::BdatSheet_MNU_ResFontStyle);
					BuildInfo.bLocalize = true;
					break;
				case 10:
					ResourceSheet = ui::Util::GetBdatSheet(ui::BdatSheet_MNU_ResMSProj);
					break;
			}

			if (ResourceSheet)
			{
				BuildInfo.Resource = ResourceSheet->GetString("file", FileId);
			}
		}
	}

	if (const bdat::Property* TextIdProperty = Sheet->GetProperty("text_id"))
	{
		BuildInfo.TextId = Sheet->GetUInt32(TextIdProperty, InIndex);

		if (const bdat::Property* Property = Sheet->GetProperty("text_align_h"))
		{
			BuildInfo.TextAlignHor = Sheet->GetUInt8(Property, InIndex);
		}

		if (const bdat::Property* Property = Sheet->GetProperty("text_align_v"))
		{
			BuildInfo.TextAlignVert = Sheet->GetUInt8(Property, InIndex);
		}

		if (const bdat::Property* Property = Sheet->GetProperty("text_prop"))
		{
			BuildInfo.TextPropertyId = Sheet->GetUInt8(Property, InIndex);
		}
	}

	if (const bdat::Property* InputTypeProperty = Sheet->GetProperty("input_type"))
	{
		if (const bdat::Property* InputIdProperty = Sheet->GetProperty("input_id"))
		{
			BuildInfo.InputType = Sheet->GetUInt8(InputTypeProperty, InIndex);
			BuildInfo.InputId = Sheet->GetUInt16(InputIdProperty, InIndex);
		}
	}

	return BuildInfo;
}

const char* ui::BuildInfoBdat::GetName() const
{
	return SheetName;
}
