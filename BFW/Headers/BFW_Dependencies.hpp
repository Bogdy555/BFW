#ifndef BFW_Dependencies_hpp

#define BFW_Dependencies_hpp



#ifdef BFW_WINDOWS_PLATFORM

#pragma comment(lib, "WinMM.Lib")
#pragma comment(lib, "Xinput9_1_0.lib")
#pragma comment(lib, "OpenGL32.lib")

#endif



#ifdef BFW_WINDOWS_PLATFORM

#include "BFW_WinTargetVer.hpp"
#include <Windows.h>
#include <Xinput.h>
#include <gl\GL.h>

#endif

#ifdef BFW_LINUX_PLATFORM

#include <unistd.h>
#include <sys/file.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <signal.h>
#include <sys/mman.h>
#include <semaphore.h>
#include <linux/joystick.h>
#include <X11/Xlib.h>
#include <X11/cursorfont.h>
#include <X11/keysym.h>
#include <X11/extensions/Xrandr.h>
#include <GL/glx.h>
#include <GL/gl.h>
#include <dlfcn.h>

#endif

#ifdef BFW_ESP32_PLATFORM

#include <Arduino.h>
#include <esp_err.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <esp_pthread.h>
#include <SD_MMC.h>
#include <TFT_eSPI.h>

#endif

#include <type_traits>
#include <concepts>
#include <cstdint>
#include <limits>
#include <iostream>
#include <fstream>
#include <string>
#include <string_view>
#include <sstream>
#include <cctype>
#include <locale>
#include <thread>
#include <mutex>
#include <cstdlib>
#include <functional>
#include <cmath>
#include <random>
#include <chrono>
#include <ctime>
#include <filesystem>



#include "BFW_Macros.hpp"



namespace BFW
{

	enum BFW_API PlatformIds : const size_t
	{
		_WindowsPlatformId = 0,
		_LinuxPlatformId = 1,
		_ESP32PlatformId = 2
	};

#ifdef BFW_WINDOWS_PLATFORM

	static constexpr size_t PlatformId = _WindowsPlatformId;

#endif

#ifdef BFW_LINUX_PLATFORM

	static constexpr size_t PlatformId = _LinuxPlatformId;

#endif

#ifdef BFW_ESP32_PLATFORM

	static constexpr size_t PlatformId = _ESP32PlatformId;

#endif

	enum BFW_API States : const size_t
	{
		_PreviousState = 0,
		_CurrentState = 1
	};

	template <typename T, bool HasCopy = true> class Vector;

	template <typename T, bool HasCopy = true> class UniquePointer;

	template <typename T, bool HasCopy = true> class SharedPointer;

	template <typename T, bool HasCopy = true> class WeakPointer;

	template <typename T> class SafePointer;

	template <typename T, typename CharT = BFW_CHAR_TYPE, bool HasCopy = true> requires (!std::is_const_v<CharT>) class Trie;

	template <typename T, typename ValueT = float, const bool (*Rule)(const ValueT _Parent, const ValueT _Child) = [](const ValueT _Parent, const ValueT _Child) -> const bool { return _Parent <= _Child; }, bool HasCopy = true > requires (!std::is_const_v<ValueT>) class Heap;

	namespace Animation
	{

		template <typename T> struct State;

		template <typename T> class Sequence;

		template <typename T> class StepSequence;

		template <typename T, std::add_const_t<T>(*Lerper)(std::add_const_t<T>&, std::add_const_t<T>&, const float)> class LinearSequence;

	}

	namespace Rasterizer
	{

		template <typename T> class Storage;

	}

	namespace String
	{



	}

	namespace GUID
	{



	}

	namespace Debug
	{

		struct BFW_API HeapPointer;

		class BFW_API HeapTracker;

	}

	namespace Log
	{

#if defined BFW_WINDOWS_PLATFORM || defined BFW_LINUX_PLATFORM

		enum BFW_API Attributes : const uint16_t;

#endif

	}

	namespace Cryptography
	{



	}

	namespace Math
	{

		class BFW_API Vec2;

		class BFW_API Vec3;

		class BFW_API Vec4;

		class BFW_API Mat2;

		class BFW_API Mat3;

		class BFW_API Mat4;

		class BFW_API Quat;

		class BFW_API RandomUInt64;

		class BFW_API RandomFloat;

	}

	namespace Time
	{

		class BFW_API Timer;

		typedef void (*LogScopeTimeFnc)(const Timer& _ScopeTimer, const BFW_CHAR_TYPE* _File, const size_t _Line, const BFW_CHAR_TYPE* _Name);

		class BFW_API ScopeTimer;

	}

	namespace MultiProcessing
	{

		enum BFW_API ReturnValues : const int32_t;

#if defined BFW_WINDOWS_PLATFORM || defined BFW_LINUX_PLATFORM

		class BFW_API Process;

		class BFW_API SharedMemory;

		class BFW_API SharedMutex;

#endif

	}

	namespace Rasterizer
	{

		enum BFW_API DataTypes : const uint8_t;

		enum BFW_API UniformTypes : const uint8_t;

		enum BFW_API FilteringTypes : const uint8_t;

		enum BFW_API WrappingTypes : const uint8_t;

		enum BFW_API CubeMapFaces : const size_t;

		enum BFW_API ShapeTypes : const uint8_t;

		enum BFW_API CullingTypes : const uint8_t;

		enum BFW_API DepthTestingTypes : const uint8_t;

		enum BFW_API BlendingTypes : const uint8_t;

		class BFW_API VertexBuffer;

		class BFW_API IndexBuffer;

		class BFW_API UniformBuffer;

		struct BFW_API VertexArrayEntry;

		class BFW_API VertexArray;

		class BFW_API Vertex;

		typedef Vector<Vertex> Shape;

		class BFW_API GeometryShaderOutput;

		class BFW_API Uniform;

		class BFW_API Program;

		class BFW_API Texture;

		class BFW_API TextureSDR;

		class BFW_API TextureHDR;

		class BFW_API CubeTexture;

		class BFW_API CubeTextureSDR;

		class BFW_API CubeTextureHDR;

		class BFW_API FrameBuffer;

		class BFW_API Context;

		typedef Vector<Context*> ShareGroup;

		typedef const Math::Vec4 (*VertexShaderFnc)(const void* _Vertex, const uint32_t _VertexID, void* _Varyings, void* _Flats, const Trie<Uniform, BFW_CHAR_TYPE_A>& _Uniforms, const Vector<const void*>& _UniformBuffers, const Context& _Context, const Vector<ShareGroup>& _ShareGroups, const size_t _Instance);

		typedef void (*GeometryShaderFnc)(const Shape& _Shape, GeometryShaderOutput& _Output, const Trie<Uniform, BFW_CHAR_TYPE_A>& _Uniforms, const Vector<const void*>& _UniformBuffers, const Context& _Context, const Vector<ShareGroup>& _ShareGroups, const size_t _Instance);

		typedef const bool (*FragmentShaderFnc)(const void* _Varyings, const void* _Flats, const Math::Vec4& _FragCoord, const bool _FrontFacing, Math::Vec4& _Color, float& _Depth, const Trie<Uniform, BFW_CHAR_TYPE_A>& _Uniforms, const Vector<const void*>& _UniformBuffers, const Context& _Context, const Vector<ShareGroup>& _ShareGroups, const size_t _Instance);

		typedef Storage<VertexBuffer> VBOStorage;

		typedef Storage<IndexBuffer> IBOStorage;

		typedef Storage<UniformBuffer> UBOStorage;

		class BFW_API VAOStorage;

		class BFW_API ProgramStorage;

		typedef Storage<TextureSDR> TextureSDRStorage;

		typedef Storage<TextureHDR> TextureHDRStorage;

		typedef Storage<CubeTextureSDR> CubeTextureSDRStorage;

		typedef Storage<CubeTextureHDR> CubeTextureHDRStorage;

		class BFW_API FBOStorage;

		class BFW_API ContextStorage;

		class BFW_API Driver;

	}

	namespace RunTime
	{

		class BFW_API Application;

		enum BFW_API Menus : const uint64_t;

		class BFW_API Menu;

	}

	namespace Input
	{

#if defined BFW_WINDOWS_PLATFORM || defined BFW_LINUX_PLATFORM

		enum BFW_API KeyIds : const uint8_t;

#endif

		class BFW_API Key;

		struct BFW_API ClickEvent;

		struct BFW_API WheelEvent;

#if defined BFW_WINDOWS_PLATFORM || defined BFW_LINUX_PLATFORM

		class BFW_API Controller;

#endif

	}

	namespace Graphics
	{

#if defined BFW_WINDOWS_PLATFORM || defined BFW_LINUX_PLATFORM

		typedef uint32_t IdType;

#endif

#ifdef BFW_ESP32_PLATFORM

		typedef uint64_t IdType;

#endif

#ifdef BFW_WINDOWS_PLATFORM

		typedef HGLRC HandleType;

#endif

#ifdef BFW_LINUX_PLATFORM

		typedef GLXContext HandleType;

#endif

#ifdef BFW_ESP32_PLATFORM

		typedef uint64_t HandleType;

#endif

		class BFW_API VertexBuffer;

		class BFW_API IndexBuffer;

		class BFW_API UniformBuffer;

		class BFW_API VertexArray;

		class BFW_API Program;

		class BFW_API TextureSDR;

		class BFW_API TextureHDR;

		class BFW_API CubeTextureSDR;

		class BFW_API CubeTextureHDR;

		class BFW_API FrameBuffer;

		class BFW_API Context;

	}

	namespace GUI
	{

#if defined BFW_WINDOWS_PLATFORM || defined BFW_LINUX_PLATFORM

		class BFW_API Window;

		typedef const bool (*ThreadInitFnc)(void* _UserData);
		typedef void (*ThreadCleanUpFnc)(void* _UserData);
		typedef const bool (*WndInitFnc)(Window* _Wnd);
		typedef void (*WndCleanUpFnc)(Window* _Wnd);

#ifdef BFW_LINUX_PLATFORM

		typedef void (*WndCallbackFnc)(Window& _Wnd, const XEvent _Event);

#endif

#endif

		enum BFW_API PopUpIds : const uint64_t;

		enum BFW_API PanelTypes : const uint8_t;

		struct BFW_API RenderingDescriptor;

		class BFW_API PopUp;

		typedef void* (*GenerateUserDataFnc)(const uint64_t _PopUpId, void* _Global);
		typedef void (*ReleaseUserDataFnc)(void* _PopUpUserData);
		typedef void (*SetupRenderDataFnc)(PopUp& _Wnd, PopUp& _Parent, void* _Global);
		typedef void (*CleanUpRenderDataFnc)(PopUp& _Wnd, void* _Global);
		typedef void (*RenderFnc)(PopUp& _Wnd, void* _Global);
		typedef void (*CompositFnc)(PopUp& _Parent, PopUp& _ChildWnd, void* _Global);
		typedef const bool (*HitBoxFnc)(const intptr_t _PositionX, const intptr_t _PositionY, const size_t _Width, const size_t _Height);
		typedef const size_t (*GetMinFnc)(const PopUp& _PopUp);
		typedef const bool (*IgnoreScrollFnc)(const uint64_t _PopUpId);
		typedef const bool (*ForceScrollFnc)(const uint64_t _PopUpId);
		typedef const bool (*IsMovableFnc)(const uint64_t _PopUpId);
		typedef const bool (*IsScrollableFnc)(const uint64_t _PopUpId);
		typedef const HitBoxFnc (*GetHitBoxFnc)(const uint64_t _PopUpId);
		typedef const RenderingDescriptor& (*GetRenderingDescriptorFnc)(const uint64_t _PopUpId);
		typedef void (*ResizePopUpLayerFnc)(PopUp& _Parent, const size_t _Layer, const GetMinFnc _GetMinX, const GetMinFnc _GetMinY, const size_t _ResizeSize, const ForceScrollFnc _ForceHScroll, const ForceScrollFnc _ForceVScroll, const size_t _ScrollSize, const size_t _ScrollTopPadding, const size_t _ScrollPadding, const GetRenderingDescriptorFnc _GetRenderingDescriptor, const GetHitBoxFnc _GetHitBox, const GenerateUserDataFnc _GenerateUserData, const ReleaseUserDataFnc _ReleaseUserData, void* _Global);

	}

	namespace Assets
	{

		class BFW_API FileContent;

		class BFW_API BitMap;

		class BFW_API Hdr;

		class BFW_API CubeBitMap;

		class BFW_API CubeHdr;

		struct BFW_API WaveFormat;

		class BFW_API Wave;

		struct BFW_API Sprite;

		class BFW_API TextureAtlas;

		struct BFW_API TriangleVertexData;

		struct BFW_API TriangleIndexData;

		struct BFW_API LineVertexData;

		struct BFW_API LineIndexData;

		class BFW_API Mesh;

		class BFW_API WaveFrontObj;

		class BFW_API TextureSettings;

		class BFW_API Material;

		struct BFW_API MaterialStorage;

		class BFW_API MaterialLib;

		class BFW_API ShaderProgram;

		enum BFW_API XMLNodeTypes : const uint8_t;

		class BFW_API XMLNode;

		class BFW_API XML;

		enum BFW_API JsonTypes : const uint8_t;

		class BFW_API JsonObjectData;

		class BFW_API Json;

		struct BFW_API Script;

		class BFW_API ScriptLib;

		class BFW_API Manager;

	}

	namespace Renderer
	{

		class BFW_API Settings;

		class BFW_API SpriteSettings;

		class BFW_API MeshSettings;

		struct BFW_API DefaultsStorage;

		class BFW_API Frame;

		class BFW_API Queue;

	}

	namespace ECS
	{

		class BFW_API TransformComponent;

		class BFW_API SpriteComponent;

		class BFW_API MeshComponent;

		class BFW_API CameraComponent;

		enum BFW_API LightTypes : const uint8_t;

		class BFW_API LightComponent;

		class BFW_API ScriptComponent;

		class BFW_API Entity;

		class BFW_API Scene;

	}

}



#include "BFW_Templates.hpp"



#endif
