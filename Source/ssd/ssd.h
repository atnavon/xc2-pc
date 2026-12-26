#pragma once

#include "mm/mm.h"

MM_NAMESPACE(ssd)

MM_HANDLE_TYPE(VoiceHandle, uint32, 0, uint32 Index : 12, uint32 Counter : 20, );

inline mm::MemHandle Mem_Proc;
inline mm::MemHandle Mem_Wave;

MM_NAMESPACE_END()

// FWDECL_START
MM_NAMESPACE(ssd)
enum AudioDataType : uint8;
enum DecodeState : uint32;
enum IOStreamSeekMode : uint32;
enum ObjectType : uint32;
enum StreamState : uint32;
enum VoiceSeekMode : uint32;
enum VoiceState : uint32;
struct AdpcmContext;
struct AdpcmFrame;
struct AdpcmHeader;
struct AdpcmParameter;
struct AudioDataInfo;
struct Category;
struct SoundParams;
struct SystemParams;
class Actor;
class Actor3D;
class AudioDecoderAdpcm;
class AudioDecoderOpus;
class AudioFileSadf;
class Bank;
class Entry;
class Fader;
class FileStream;
class Group;
class IOStream;
class Listener;
class MemoryStream;
class Object;
class Sound;
class Source;
class StreamBuffer;
class StreamController;
class System;
class Voice;
MM_NAMESPACE(bin)
enum SadfFlags : uint8;
struct SadfHeader;
MM_NAMESPACE_END()
MM_NAMESPACE_END()
// FWDECL_END
