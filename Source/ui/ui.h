#pragma once

#include "mm/mm.h"
#include "fw/fw.h"
#include "layer/layer.h"

MM_NAMESPACE(ui)

MM_HANDLE_TYPE(ObjHandle, uint32, 0, uint32 Handle, , );
MM_HANDLE_TYPE(InputHandle, uint32, 0, uint32 Hash, , );
MM_HANDLE_TYPE(TimerHandle, uint32, 0, uint32 Handle, , );
MM_HANDLE_TYPE(ControlHandle, uint32, 0, uint32 Index : 8, uint32 Counter : 24, );

inline mm::MemHandle Mem_Proc;
inline mm::MemHandle Mem_Resource;

static constexpr uint32 PRIORITY_MAX = 32;

struct Name
{
	const char* Text = nullptr;
	uint32 NameHash = 0;

	explicit constexpr Name()
	{
	}

	explicit constexpr Name(const char* InName, uint32 InNameHash)
		: Text(InName)
		, NameHash(InNameHash)
	{
	}

	explicit Name(const char* InName)
		: Text(InName)
		, NameHash(mm::String::Hash(InName))
	{
	}

	explicit constexpr operator bool() const
	{
		return Text != nullptr;
	}
};

using NameList = ui::Name(*)(uint32);

enum GroupType : uint8
{
	GroupType_Movie,
	GroupType_Cursor,
	GroupType_Field,
	GroupType_Menu,
	GroupType_Dialog,
	GroupType_Fade,
	GroupType_COUNT,
};

enum ObjScaleAnchor : uint8
{
	ObjScaleAnchor_None,
	ObjScaleAnchor_Position,
	ObjScaleAnchor_Left,
	ObjScaleAnchor_Right,
	ObjScaleAnchor_Top,
	ObjScaleAnchor_Bottom,
	ObjScaleAnchor_LeftTop,
	ObjScaleAnchor_LeftBottom,
	ObjScaleAnchor_RightTop,
	ObjScaleAnchor_RightBottom,
	ObjScaleAnchor_Center,
};

struct EventBase
{
	int16 Type;

	EventBase()
		: Type(0)
	{
	}

	explicit EventBase(int16 InType)
		: Type(InType)
	{
	}

	explicit operator bool() const
	{
		return Type != 0;
	}
};

#define UI_EVENT(type, value) struct type : ui::EventBase \
	{\
		static constexpr uint16 EventType = value; \
		type() \
			: ui::EventBase(value) \
		{ \
		} \
	}

#define UI_EVENT1(type, value, type1, name1) struct type : ui::EventBase \
	{\
		static constexpr uint16 EventType = value; \
		type() \
			: ui::EventBase(value) \
		{ \
		} \
		type(type1 name1) \
			: ui::EventBase(value) \
			, name1(name1) \
		{ \
		} \
		type1 name1; \
	}

#define UI_EVENT2(type, value, type1, name1, type2, name2) struct type : ui::EventBase \
	{\
		static constexpr uint16 EventType = value; \
		type() \
			: ui::EventBase(value) \
		{ \
		} \
		type(type1 name1, type2 name2) \
			: ui::EventBase(value) \
			, name1(name1) \
			, name2(name2) \
		{ \
		} \
		type1 name1; \
		type2 name2; \
	}

#define UI_EVENT3(type, value, type1, name1, type2, name2, type3, name3) struct type : ui::EventBase \
	{\
		static constexpr uint16 EventType = value; \
		type() \
			: ui::EventBase(value) \
		{ \
		} \
		type(type1 name1, type2 name2, type3 name3) \
			: ui::EventBase(value) \
			, name1(name1) \
			, name2(name2) \
			, name3(name3) \
		{ \
		} \
		type1 name1; \
		type2 name2; \
		type3 name3; \
	}

#define UI_EVENT4(type, value, type1, name1, type2, name2, type3, name3, type4, name4) struct type : ui::EventBase \
	{\
		static constexpr uint16 EventType = value; \
		type() \
			: ui::EventBase(value) \
		{ \
		} \
		type(type1 name1, type2 name2, type3 name3, type4 name4) \
			: ui::EventBase(value) \
			, name1(name1) \
			, name2(name2) \
			, name3(name3) \
			, name4(name4) \
		{ \
		} \
		type1 name1; \
		type2 name2; \
		type3 name3; \
		type4 name4; \
	}

#define UI_EVENT5(type, value, type1, name1, type2, name2, type3, name3, type4, name4, type5, name5) struct type : ui::EventBase \
	{\
		static constexpr uint16 EventType = value; \
		type() \
			: ui::EventBase(value) \
		{ \
		} \
		type(type1 name1, type2 name2, type3 name3, type4 name4, type5 name5) \
			: ui::EventBase(value) \
			, name1(name1) \
			, name2(name2) \
			, name3(name3) \
			, name4(name4) \
			, name5(name5) \
		{ \
		} \
		type1 name1; \
		type2 name2; \
		type3 name3; \
		type4 name4; \
		type5 name5; \
	}

MM_NAMESPACE_END()

// FWDECL_START
MM_NAMESPACE(ui)
enum BdatSheet : uint32;
enum ControlCursorSelectType : uint32;
enum ControlRevolveSelectType : uint8;
enum ControlSlotFlags : uint32;
enum CurveType : uint32;
enum DockMode : uint8;
enum EventConditionResult : uint32;
enum GroupFlag : uint8;
enum ImageGaugeMode : uint32;
enum InputActionType : uint8;
enum InputButtonType : uint8;
enum InputLimitType : uint8;
enum InputType : uint8;
enum MotionFrameFlag : uint8;
enum ObjBuildInfoType : uint8;
enum ObjColorMode : uint8;
enum ObjDispFlag : uint8;
enum ObjDockMode : uint32;
enum ObjDockOffsetMode : uint32;
enum ObjFitFlags : uint8;
enum ObjFlag : uint8;
enum ObjNumberMode : uint32;
enum ObjPluginFlag : uint8;
enum ObjPositionOffsetMode : uint32;
enum ObjSyncFlags : uint8;
enum ObjTimeFormat : uint32;
enum ObjType : uint8;
enum PadSelectType : uint8;
enum PixelFormat : uint32;
enum PolygonShapeType : uint32;
enum StrType : uint8;
enum TagParserMode : uint32;
enum TextAlignHor : uint8;
enum TextAlignVert : uint8;
enum TextDirection : uint8;
struct ActiveLayer;
struct Animation;
struct BuildDataObj;
struct BuildInfoObj;
struct CaptureInfo;
struct ColorInfo;
struct ControlCursorColorParams;
struct ControlCursorSelectParams;
struct ControlFrameObjInfo;
struct ControlFrameParams;
struct ControlMethodInfo;
struct ControlMethodTimeInfo;
struct ControlRadarGraphPoint;
struct ControlRevolveSelectParams;
struct ControlSlot;
struct EventObjInfo;
struct FontFacePattern;
struct FontFamily;
struct GameEvent;
struct GroupInput;
struct GroupRoot;
struct InputButton;
struct InputLayerInfo;
struct InputLayerParams;
struct InputPadParams;
struct InputPointerParams;
struct InputPointerSelectParams;
struct ListInfoParams;
struct Motion;
struct MotionFrame;
struct MotionInfo;
struct ObjBuildParams;
struct ObjEvent;
struct ObjEventInfo;
struct ObjFactoryBuild;
struct ObjFactoryPreloadResource;
struct Particle;
struct ParticleEmitterParams;
struct PolygonShapeParams;
struct QueuedGameEvent;
struct RenderViewInfo;
struct ResourceInfo;
struct SavedColor;
struct ShapeVertex;
struct StreamDynamicImage;
struct StreamImage;
struct StreamImageList;
struct TextFileInfo;
struct TimerInfo;
struct UIOInfo;
union BuildDataValue;
class AnimationManager;
class BuildData;
class BuildInfo;
class BuildInfoBdat;
class BuildInfoUIO;
class ColorLibrary;
class Control;
class ControlCursorColor;
class ControlCursorSelect;
class ControlCurve;
class ControlCurveLinear;
class ControlCurveSin180;
class ControlCurveSin180Rev;
class ControlCurveSin90;
class ControlCurveSin90Rev;
class ControlCurveTriangle;
class ControlFrame;
class ControlManager;
class ControlMethod;
class ControlMethodAlpha;
class ControlMethodBrightness;
class ControlMethodColorAdd;
class ControlMethodColorMul;
class ControlMethodMotion;
class ControlMethodPosition;
class ControlMethodRotation;
class ControlMethodScale;
class ControlObj;
class ControlRadarGraph;
class ControlRevolveSelect;
class DisplayInfo;
class EventCondition;
class EventConditionDisp;
class EventConditionNumber;
class EventConditionPosition;
class EventManager;
class FontManager;
class Group;
class IControlUpdater;
class IGameEventListener;
class IInputSelectChecker;
class InputLayer;
class InputManager;
class InputPad;
class InputPointer;
class InputSwitcher;
class IPadRead;
class IUpdateCallback;
class LayoutData;
class ListInfoBase;
class Manager;
class MotionData;
class MotionLibrary;
class Obj;
class ObjAcc;
class ObjEventListener;
class ObjFactory;
class ObjImage;
class ObjLayout;
class ObjList;
class ObjParam;
class ObjParamAlpha;
class ObjPlugin;
class ObjPluginColor;
class ObjPluginDisp;
class ObjPluginDock;
class ObjPluginFit;
class ObjPluginNumber;
class ObjPluginOffset;
class ObjPluginPattern;
class ObjPluginPosition;
class ObjPluginScrollbar;
class ObjPluginSync;
class ObjPluginText;
class ObjPluginTime;
class ObjPluginWorldPosition;
class ObjPolygon;
class ObjScreen;
class ObjText;
class ParticleEmitter;
class ParticleManager;
class ResourcePack;
class SelectObjList;
class Shape;
class ShapeFace;
class ShapeParticle;
class ShapeRing;
class Str;
class StreamManager;
class TagConverter;
class TagParser;
class TextFile;
class TextManager;
class Timer;
class TimerManager;
class Transform;
class UIOLibrary;
class Util;
MM_NAMESPACE(bin)
enum MotionParamFlags : uint16;
enum MotionParamType : uint16;
enum ObjParamFlags : uint16;
enum ParticleParamType : uint32;
struct Motion;
struct MotionData;
struct MotionFrame;
struct MotionParam;
struct Obj;
struct ObjData;
struct ObjParam;
struct ParticleData;
struct ParticleParam;
struct ParticleParamData;
MM_NAMESPACE_END()
MM_NAMESPACE_END()
// FWDECL_END
