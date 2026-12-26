#include "BuildData.h"

#include "ObjBinary.h"

static constexpr const char* ParamNames[] =
{
	"type",
	"resource",
	"name",
	"parent",
	"attach_layout",
	"text_id",
	"text_align_h",
	"text_align_v",
	"text_property",
	"priority",
	"def_undisp",
	"offs_x",
	"offs_y",
	"input_type",
	"input_id",
	"rot",
	"alpha",
	"col_name_mul",
	"col_name_add",
	"screen_w",
	"screen_h",
	"border_weight",
	"slope",
	"input_disable",
	"screen_on_mem",
	"img_stream_list",
	"img_index",
	"img_capture",
	"img_capture_w",
	"img_capture_h",
	"poly_v_num",
	"scale_x",
	"scale_y",
	"img_hflip",
	"img_vflip",
	"localize",
	"text_face_ptn",
	"poly_shape_type",
	"poly_face_v_num",
	"poly_ring_div",
	"poly_ring_w",
	"blend_type",
	"poly_particle_file",
	"save_def_col",
	"col_link_name",
	"ignore_sizing",
	"mask_link_name",
	"img_mask",
	"dlc",
};

static uint32 ParamNameHashes[mm::CountOf(ParamNames)];

void ui::BuildData::Initialize()
{
	for (uint32 i = 0; i < mm::CountOf(ParamNames); ++i)
	{
		ParamNameHashes[i] = mm::String::Hash(ParamNames[i]);
	}
}

ui::BuildData::BuildData(mm::MemHandle InMemHandle)
{
	MemHandle = InMemHandle;
	Objects.Initialize(InMemHandle);
	Strings.Initialize(InMemHandle);
}

ui::BuildData::~BuildData()
{
}

void ui::BuildData::Clear()
{
	Objects.Initialize(MemHandle);
	Strings.Initialize(MemHandle);
}

void ui::BuildData::Deserialize(const void* InBinData, uint32 InSize)
{
	if (not InBinData)
	{
		return;
	}

	const ui::bin::ObjData* BinObjData = mm::Cast<ui::bin::ObjData> (InBinData);

	if (BinObjData->Magic != ui::bin::UIO_MAGIC)
	{
		return;
	}

	if (BinObjData->Version != 2)
	{
		return;
	}

	Clear();

	const void* ObjPtr = mm::Mem::Offset<uint8>(BinObjData, BinObjData->ObjectsOffset);

	for (uint32 i = 0; i < BinObjData->ObjectCount; ++i)
	{
		const ui::bin::Obj* BinObj = mm::Cast<ui::bin::Obj>(ObjPtr);

		ui::BuildDataObj& Object = Objects.Add();

		Object.BinParams.Initialize(MemHandle, BinObj->ParamCount);

		ObjPtr = mm::Mem::Offset(ObjPtr, sizeof(ui::bin::Obj));

		for (uint32 j = 0; j < BinObj->ParamCount; ++j)
		{
			const ui::bin::ObjParam* BinParam = mm::Cast<ui::bin::ObjParam>(ObjPtr);

			Object.BinParams.Add(BinParam);

			ObjPtr = mm::Mem::Offset(ObjPtr, sizeof(ui::bin::ObjParam));
		}
	}

	const void* StringPtr = mm::Mem::Offset<uint8>(BinObjData, BinObjData->StringsOffset);

	for (uint32 i = 0; i < BinObjData->StringCount; ++i)
	{
		const char* String = mm::Cast<char>(StringPtr);

		Strings.Add(String);

		StringPtr = mm::Mem::Offset(StringPtr, mm::String::Length(String) + 1);
	}
}

uint32 ui::BuildData::GetObjCount() const
{
	return Objects.GetSize();
}

bool ui::BuildData::GetParam(uint32 InObjIndex, const char* InParamName, ui::BuildDataValue& OutValue)
{
	mm::Mem::ZeroN(&OutValue, 1);

	if (InObjIndex >= Objects.GetSize())
	{
		return false;
	}

	uint32 ParamNameHash = mm::String::Hash(InParamName);
	int32 ParamIndex = NO_INDEX;

	for (uint32 i = 0; i < mm::CountOf(ParamNames); ++i)
	{
		if (ParamNameHash == ParamNameHashes[i])
		{
			ParamIndex = i;

			break;
		}
	}

	if (ParamIndex == NO_INDEX)
	{
		return false;
	}

	const ui::BuildDataObj& Object = Objects[InObjIndex];

	for (const ui::bin::ObjParam* BinParam : Object.BinParams)
	{
		if (BinParam->Index != ParamIndex)
		{
			continue;
		}

		if (BinParam->Flags == ui::bin::ObjParamFlag_None)
		{
			OutValue.Integer = BinParam->Value.Integer;

			return true;
		}

		if (BinParam->Flags & ui::bin::ObjParamFlag_String)
		{
			OutValue.String = Strings[BinParam->Value.Integer];

			return true;
		}

		if (BinParam->Flags & ui::bin::ObjParamFlag_Scalar)
		{
			OutValue.Scalar = BinParam->Value.Scalar;

			return true;
		}
	}

	return false;
}
