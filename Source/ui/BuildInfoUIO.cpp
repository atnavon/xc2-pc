#include "BuildInfoUIO.h"

#include "BuildData.h"
#include "InputLayer.h"
#include "Obj.h"
#include "ObjFactory.h"
#include "Util.h"

#include "bdat/Manager.h"
#include "bdat/Sheet.h"

#include "fw/CommonResource.h"

ui::BuildInfoUIO::BuildInfoUIO(const char* InFileName)
{
	FileName = InFileName;
	Resource <<= fw::CommonResource::Request(ui::Mem_Resource, ui::Util::MakePathBuildInfo(InFileName));
	ObjBuildInfos.Initialize(ui::Mem_Proc, 0);
}

ui::BuildInfoUIO::~BuildInfoUIO()
{
}

void ui::BuildInfoUIO::Update()
{
	if (ObjBuildInfos.GetSize())
	{
		return;
	}

	if (not Resource)
	{
		return;
	}

	if (not Resource->IsLoaded())
	{
		return;
	}

	ui::BuildData* BuildData = mm::New<ui::BuildData>(MM_TAG_ALLOC(ui::Mem_Proc), ui::Mem_Proc);

	BuildData->Deserialize(Resource->GetAssetData(), Resource->GetAssetSize());

	uint32 ObjCount = BuildData->GetObjCount();

	if (ObjCount > 0)
	{
		ObjBuildInfos.Resize(ObjCount);

		for (uint32 i = 0; i < ObjCount; ++i)
		{
			SetupObj(i, BuildData);
		}

		mm::Delete(ui::Mem_Proc, BuildData);
	}
	else
	{
		mm::Delete(ui::Mem_Proc, BuildData);
		mm::SafeRelease(Resource);
	}
}

bool ui::BuildInfoUIO::IsReady() const
{
	return ObjBuildInfos.GetSize() > 0;
}

bool ui::BuildInfoUIO::IsValid() const
{
	return Resource;
}

uint32 ui::BuildInfoUIO::GetObjCount() const
{
	return ObjBuildInfos.GetSize();
}

ui::BuildInfoObj ui::BuildInfoUIO::GetObjBuildInfo(uint32 InIndex) const
{
	return ObjBuildInfos[InIndex];
}

const char* ui::BuildInfoUIO::GetName() const
{
	return FileName;
}

void ui::BuildInfoUIO::SetupObj(uint32 InIndex, ui::BuildData* InBuildData)
{
	ui::BuildInfoObj& BuildInfo = ObjBuildInfos[InIndex];
	ui::BuildDataValue Value;

	if (not InBuildData->GetParam(InIndex, "type", Value))
	{
		return;
	}

	BuildInfo.Type = Value.Integer;

	if (not InBuildData->GetParam(InIndex, "name", Value))
	{
		return;
	}

	BuildInfo.Name = mm::String::IsNullOrEmpty(Value.String) ? ui::Name() : ui::Name(Value.String);

	if (InBuildData->GetParam(InIndex, "offs_x", Value))
	{
		BuildInfo.Offset.X = Value.Integer;
	}

	if (InBuildData->GetParam(InIndex, "offs_y", Value))
	{
		BuildInfo.Offset.Y = Value.Integer;
	}

	if (InBuildData->GetParam(InIndex, "scale_x", Value))
	{
		BuildInfo.Scale.X = Value.Scalar;
	}

	if (InBuildData->GetParam(InIndex, "scale_y", Value))
	{
		BuildInfo.Scale.Y = Value.Scalar;
	}

	if (InBuildData->GetParam(InIndex, "rot", Value))
	{
		BuildInfo.Rotation = Value.Integer;
	}

	if (InBuildData->GetParam(InIndex, "alpha", Value))
	{
		BuildInfo.Alpha = Value.Integer / 100.0f;
	}

	if (InBuildData->GetParam(InIndex, "priority", Value))
	{
		BuildInfo.Priority = Value.Integer;
	}

	if (InBuildData->GetParam(InIndex, "def_undisp", Value))
	{
		BuildInfo.bHide = Value.Integer != 0;
	}

	if (InBuildData->GetParam(InIndex, "localize", Value))
	{
		BuildInfo.bLocalize = Value.Integer != 0;
	}

	if (InBuildData->GetParam(InIndex, "dlc", Value))
	{
		BuildInfo.bDLC = Value.Integer != 0;
	}

	if (InBuildData->GetParam(InIndex, "save_def_col", Value))
	{
		BuildInfo.bSaveDefaultColor = Value.Integer != 0;
	}

	if (InBuildData->GetParam(InIndex, "ignore_sizing", Value))
	{
		BuildInfo.bIgnoreSize = Value.Integer != 0;
	}

	if (InBuildData->GetParam(InIndex, "col_link_name", Value))
	{
		BuildInfo.ColorLink = mm::String::IsNullOrEmpty(Value.String) ? ui::Name() : ui::Name(Value.String);
	}

	if (InBuildData->GetParam(InIndex, "mask_link_name", Value))
	{
		BuildInfo.MaskLink = mm::String::IsNullOrEmpty(Value.String) ? ui::Name() : ui::Name(Value.String);
	}

	if (InBuildData->GetParam(InIndex, "parent", Value))
	{
		BuildInfo.Parent = mm::String::IsNullOrEmpty(Value.String) ? ui::Name() : ui::Name(Value.String);
	}

	if (InBuildData->GetParam(InIndex, "attach_layout", Value))
	{
		BuildInfo.AttachLayout = Value.String;
	}

	if (InBuildData->GetParam(InIndex, "col_name_mul", Value))
	{
		BuildInfo.ColorMul = Value.String;
	}

	if (InBuildData->GetParam(InIndex, "col_name_add", Value))
	{
		BuildInfo.ColorAdd = Value.String;
	}

	if (InBuildData->GetParam(InIndex, "blend_type", Value))
	{
		BuildInfo.BlendType = Value.Integer;
	}

	if (InBuildData->GetParam(InIndex, "resource", Value))
	{
		BuildInfo.Resource = Value.String;
	}

	if (InBuildData->GetParam(InIndex, "img_stream_list", Value))
	{
		BuildInfo.ImageList = Value.String;
	}

	if (InBuildData->GetParam(InIndex, "img_index", Value))
	{
		BuildInfo.ImageIndex = Value.Integer;
	}

	if (InBuildData->GetParam(InIndex, "img_capture", Value))
	{
		BuildInfo.bImageCapture = Value.Integer != 0;
	}

	if (InBuildData->GetParam(InIndex, "img_capture_w", Value))
	{
		BuildInfo.ImageCaptureWidth = Value.Integer;
	}

	if (InBuildData->GetParam(InIndex, "img_capture_h", Value))
	{
		BuildInfo.ImageCaptureHeight = Value.Integer;
	}

	if (InBuildData->GetParam(InIndex, "img_hflip", Value))
	{
		BuildInfo.bImageFlipHor = Value.Integer == 1;
	}

	if (InBuildData->GetParam(InIndex, "img_vflip", Value))
	{
		BuildInfo.bImageFlipVert = Value.Integer == 1;
	}

	if (InBuildData->GetParam(InIndex, "img_mask", Value))
	{
		BuildInfo.bImageMask = Value.Integer == 1;
	}

	if (InBuildData->GetParam(InIndex, "screen_w", Value))
	{
		BuildInfo.ScreenWidth = Value.Integer;
	}

	if (InBuildData->GetParam(InIndex, "screen_h", Value))
	{
		BuildInfo.ScreenHeight = Value.Integer;
	}

	if (InBuildData->GetParam(InIndex, "screen_on_mem", Value))
	{
		BuildInfo.bScreenOnMemory = Value.Integer != 0;
	}

	if (BuildInfo.Type == ui::ObjType_Polygon)
	{
		if (InBuildData->GetParam(InIndex, "poly_shape_type", Value))
		{
			BuildInfo.PolyShapeType = Value.Integer;
		}

		if (InBuildData->GetParam(InIndex, "poly_face_v_num", Value))
		{
			BuildInfo.PolyShapeFaceVertexCount = Value.Integer;
		}

		if (InBuildData->GetParam(InIndex, "poly_ring_div", Value))
		{
			BuildInfo.PolyShapeRingDiv = Value.Integer;
		}

		if (InBuildData->GetParam(InIndex, "poly_ring_w", Value))
		{
			BuildInfo.PolyShapeRingWidth = Value.Integer;
		}

		if (InBuildData->GetParam(InIndex, "poly_particle_file", Value))
		{
			BuildInfo.PolyParticleName = Value.String;
		}
	}

	mm::Str64 SheetName = mm::Str64::Concat(FileName, "_txt");

	if (const bdat::Sheet* Sheet = bdat::Manager::GetSheet(SheetName))
	{
		uint32 ObjTextId = 0;

		for (uint32 IterObjTextId : Sheet)
		{
			if (mm::String::Equals(BuildInfo.Name.Text, Sheet->GetString("obj_name", IterObjTextId)))
			{
				ObjTextId = IterObjTextId;

				break;
			}
		}

		if (ObjTextId)
		{
			BuildInfo.TextId = Sheet->GetUInt16("text_id", ObjTextId);

			if (InBuildData->GetParam(InIndex, "text_align_h", Value))
			{
				BuildInfo.TextAlignHor = Value.Integer;
			}

			if (InBuildData->GetParam(InIndex, "text_align_v", Value))
			{
				BuildInfo.TextAlignVert = Value.Integer;
			}

			if (InBuildData->GetParam(InIndex, "border_weight", Value))
			{
				BuildInfo.TextBorderWeight = Value.Integer * 0.1f;
			}

			if (InBuildData->GetParam(InIndex, "slope", Value))
			{
				BuildInfo.TextSlopeRotation = Value.Integer;
			}

			if (InBuildData->GetParam(InIndex, "text_face_ptn", Value))
			{
				BuildInfo.TextFacePattern = Value.String;
			}

			if (InBuildData->GetParam(InIndex, "text_property", Value))
			{
				BuildInfo.TextPropertyId = Value.Integer;
			}
		}
	}

	if (InBuildData->GetParam(InIndex, "input_type", Value))
	{
		BuildInfo.InputType = Value.Integer;
	}

	if (InBuildData->GetParam(InIndex, "input_id", Value))
	{
		const bdat::Sheet* InputSheet = nullptr;

		switch (BuildInfo.InputType)
		{
			case ui::InputType_Pad:
				InputSheet = ui::Util::GetBdatSheet(ui::BdatSheet_MNU_InputPad);
				break;
			case ui::InputType_Pointer:
				InputSheet = ui::Util::GetBdatSheet(ui::BdatSheet_MNU_InputPointer);
				break;
		}

		if (InputSheet)
		{
			for (uint32 IterInputId : InputSheet)
			{
				if (mm::String::Equals(Value.String, InputSheet->GetString("name", IterInputId)))
				{
					BuildInfo.InputId = IterInputId;

					break;
				}
			}
		}
	}

	if (InBuildData->GetParam(InIndex, "input_disable", Value))
	{
		BuildInfo.bInputDisable = Value.Integer != 0;
	}
}
