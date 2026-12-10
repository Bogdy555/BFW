#include "../Headers/BFW.hpp"



#ifdef BFW_WINDOWS_PLATFORM

static HMODULE Driver;

#endif

#ifdef BFW_LINUX_PLATFORM

static void* Driver;

#endif

#ifdef BFW_ESP32_PLATFORM

static BFW::Rasterizer::Driver* Driver = nullptr;

#endif



#ifdef BFW_WINDOWS_PLATFORM

#define GL_CALLING_CONVENTION __stdcall

#endif

#ifdef BFW_LINUX_PLATFORM

#define GL_CALLING_CONVENTION

#endif

#if defined BFW_WINDOWS_PLATFORM || defined BFW_LINUX_PLATFORM

#define GL_ARRAY_BUFFER 0x8892
#define GL_ELEMENT_ARRAY_BUFFER 0x8893
#define GL_UNIFORM_BUFFER 0x8A11
#define GL_DYNAMIC_DRAW 0x88E8
#define GL_BYTE 0x1400
#define GL_UNSIGNED_BYTE 0x1401
#define GL_SHORT 0x1402
#define GL_UNSIGNED_SHORT 0x1403
#define GL_INT 0x1404
#define GL_UNSIGNED_INT 0x1405
#define GL_INT64_ARB 0x140E
#define GL_UNSIGNED_INT64_ARB 0x140F
#define GL_FLOAT 0x1406

static void (GL_CALLING_CONVENTION* glGenBuffers)(int32_t n, uint32_t* buffers) = nullptr;
static void (GL_CALLING_CONVENTION* glDeleteBuffers)(int32_t n, const uint32_t* buffers) = nullptr;
static void (GL_CALLING_CONVENTION* glBindBuffer)(uint32_t target, uint32_t buffer) = nullptr;
static void (GL_CALLING_CONVENTION* glBufferData)(uint32_t target, size_t size, const void* data, uint32_t usage) = nullptr;
static void (GL_CALLING_CONVENTION* glBufferSubData)(uint32_t target, intptr_t offset, size_t size, const void* data) = nullptr;
static void (GL_CALLING_CONVENTION* glGenVertexArrays)(int32_t n, uint32_t* arrays) = nullptr;
static void (GL_CALLING_CONVENTION* glDeleteVertexArrays)(int32_t n, const uint32_t* arrays) = nullptr;
static void (GL_CALLING_CONVENTION* glBindVertexArray)(uint32_t array) = nullptr;
static void (GL_CALLING_CONVENTION* glEnableVertexAttribArray)(uint32_t index) = nullptr;
static void (GL_CALLING_CONVENTION* glDisableVertexAttribArray)(uint32_t index) = nullptr;
static void (GL_CALLING_CONVENTION* glVertexAttribPointer)(uint32_t index, int32_t size, uint32_t type, uint8_t normalized, size_t stride, const void* pointer) = nullptr;

#endif



#ifdef BFW_WINDOWS_PLATFORM

#define BFW_GL_LOAD(Fnc) Fnc = (decltype(Fnc))(wglGetProcAddress(#Fnc));\
if (!Fnc)\
{\
	wglDeleteContext(_wglContext);\
	ReleaseDC(_hWnd, _WndDC);\
	DestroyWindow(_hWnd);\
	UnregisterClass(BFW_STRING_PREFIX("BFW_GLDummyWndClass"), GetModuleHandle(nullptr));\
	Stop();\
	return false;\
}

const bool BFW_API BFW::Graphics::Init()
{
	if (Driver)
	{
		return true;
	}

	WNDCLASSEX _WndClass = { 0 };

	_WndClass.cbSize = sizeof(WNDCLASSEX);
	_WndClass.style = CS_OWNDC | CS_HREDRAW | CS_VREDRAW | CS_DBLCLKS;
	_WndClass.lpfnWndProc = DefWindowProc;
	_WndClass.cbClsExtra = 0;
	_WndClass.cbWndExtra = 0;
	_WndClass.hInstance = GetModuleHandle(nullptr);
	_WndClass.hIcon = LoadIcon(NULL, IDI_APPLICATION);
	_WndClass.hCursor = LoadCursor(NULL, IDC_ARROW);
	_WndClass.hbrBackground = NULL;
	_WndClass.lpszMenuName = nullptr;
	_WndClass.lpszClassName = BFW_STRING_PREFIX("BFW_GLDummyWndClass");
	_WndClass.hIconSm = LoadIcon(NULL, IDI_APPLICATION);

	if (!RegisterClassEx(&_WndClass))
	{
		return false;
	}

	HWND _hWnd = CreateWindowEx(NULL, BFW_STRING_PREFIX("BFW_GLDummyWndClass"), nullptr, WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, 0, CW_USEDEFAULT, 0, HWND_DESKTOP, NULL, GetModuleHandle(nullptr), nullptr);

	if (!_hWnd)
	{
		UnregisterClass(BFW_STRING_PREFIX("BFW_GLDummyWndClass"), GetModuleHandle(nullptr));
		return false;
	}

	HDC _WndDC = GetDC(_hWnd);

	if (!_WndDC)
	{
		DestroyWindow(_hWnd);
		UnregisterClass(BFW_STRING_PREFIX("BFW_GLDummyWndClass"), GetModuleHandle(nullptr));
		return false;
	}

	PIXELFORMATDESCRIPTOR _PFD = { 0 };

	_PFD.nSize = sizeof(PIXELFORMATDESCRIPTOR);
	_PFD.nVersion = 1;
	_PFD.dwFlags = PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER;
	_PFD.iPixelType = PFD_TYPE_RGBA;
	_PFD.cColorBits = 24;
	_PFD.cAlphaBits = 8;
	_PFD.cDepthBits = 32;
	_PFD.cStencilBits = 0;
	_PFD.iLayerType = PFD_MAIN_PLANE;

	int32_t _PF = ChoosePixelFormat(_WndDC, &_PFD);

	if (!_PF)
	{
		ReleaseDC(_hWnd, _WndDC);
		DestroyWindow(_hWnd);
		UnregisterClass(BFW_STRING_PREFIX("BFW_GLDummyWndClass"), GetModuleHandle(nullptr));
		return false;
	}

	if (!SetPixelFormat(_WndDC, _PF, &_PFD))
	{
		ReleaseDC(_hWnd, _WndDC);
		DestroyWindow(_hWnd);
		UnregisterClass(BFW_STRING_PREFIX("BFW_GLDummyWndClass"), GetModuleHandle(nullptr));
		return false;
	}

	HGLRC _wglContext = wglCreateContext(_WndDC);

	if (!_wglContext)
	{
		ReleaseDC(_hWnd, _WndDC);
		DestroyWindow(_hWnd);
		UnregisterClass(BFW_STRING_PREFIX("BFW_GLDummyWndClass"), GetModuleHandle(nullptr));
		return false;
	}

	if (!wglMakeCurrent(_WndDC, _wglContext))
	{
		wglDeleteContext(_wglContext);
		ReleaseDC(_hWnd, _WndDC);
		DestroyWindow(_hWnd);
		UnregisterClass(BFW_STRING_PREFIX("BFW_GLDummyWndClass"), GetModuleHandle(nullptr));
		return false;
	}

	Driver = LoadLibrary(BFW_STRING_PREFIX("opengl32.dll"));

	if (!Driver)
	{
		wglMakeCurrent(NULL, NULL);
		wglDeleteContext(_wglContext);
		ReleaseDC(_hWnd, _WndDC);
		DestroyWindow(_hWnd);
		UnregisterClass(BFW_STRING_PREFIX("BFW_GLDummyWndClass"), GetModuleHandle(nullptr));
		return false;
	}

	BFW_GL_LOAD(glGenBuffers);
	BFW_GL_LOAD(glDeleteBuffers);
	BFW_GL_LOAD(glBindBuffer);
	BFW_GL_LOAD(glBufferData);
	BFW_GL_LOAD(glBufferSubData);
	BFW_GL_LOAD(glGenVertexArrays);
	BFW_GL_LOAD(glDeleteVertexArrays);
	BFW_GL_LOAD(glBindVertexArray);
	BFW_GL_LOAD(glEnableVertexAttribArray);
	BFW_GL_LOAD(glDisableVertexAttribArray);
	BFW_GL_LOAD(glVertexAttribPointer);

	wglMakeCurrent(NULL, NULL);
	wglDeleteContext(_wglContext);
	ReleaseDC(_hWnd, _WndDC);
	DestroyWindow(_hWnd);
	UnregisterClass(BFW_STRING_PREFIX("BFW_GLDummyWndClass"), GetModuleHandle(nullptr));

	return true;
}

#undef BFW_GL_LOAD

void BFW_API BFW::Graphics::Stop()
{
	if (!Driver)
	{
		return;
	}

	glGenBuffers = nullptr;
	glDeleteBuffers = nullptr;
	glBindBuffer = nullptr;
	glBufferData = nullptr;
	glBufferSubData = nullptr;
	glGenVertexArrays = nullptr;
	glDeleteVertexArrays = nullptr;
	glBindVertexArray = nullptr;
	glEnableVertexAttribArray = nullptr;
	glDisableVertexAttribArray = nullptr;
	glVertexAttribPointer = nullptr;

	FreeLibrary(Driver);
	Driver = NULL;
}

#endif

#ifdef BFW_LINUX_PLATFORM

#define BFW_GL_LOAD(Fnc) Fnc = (decltype(Fnc))(glXGetProcAddressARB((const unsigned BFW_CHAR_TYPE_A*)(#Fnc)));\
if (!Fnc)\
{\
	glXMakeCurrent(_Display, None, nullptr);\
	glXDestroyContext(_Display, _Context);\
	XDestroyWindow(_Display, _Window);\
	XFreeColormap(_Display, _ColorMap);\
	XFree(_Visual);\
	XCloseDisplay(_Display);\
	Stop();\
	return false;\
}

const bool BFW_API BFW::Graphics::Init()
{
	if (Driver)
	{
		return true;
	}

	Display* _Display = XOpenDisplay(nullptr);

	if (!_Display)
	{
		return false;
	}

	int32_t _Screen = DefaultScreen(_Display);

	int _Attributes[] =
	{
		GLX_RGBA,
		GLX_DOUBLEBUFFER,
		GLX_DEPTH_SIZE, 24,
		None
	};

	XVisualInfo* _Visual = glXChooseVisual(_Display, _Screen, _Attributes);

	if (!_Visual)
	{
		XCloseDisplay(_Display);
		return false;
	}

	Colormap _ColorMap = XCreateColormap(_Display, RootWindow(_Display, _Screen), _Visual->visual, AllocNone);

	if (_ColorMap == None)
	{
		XFree(_Visual);
		XCloseDisplay(_Display);
		return false;
	}

	XSetWindowAttributes _SetWindowAttributes = { 0 };

	_SetWindowAttributes.colormap = _ColorMap;

	Window _Window = XCreateWindow(_Display, RootWindow(_Display, _Screen), 0, 0, 1, 1, 0, _Visual->depth, InputOutput, _Visual->visual, CWColormap, &_SetWindowAttributes);

	if (!_Window)
	{
		XFreeColormap(_Display, _ColorMap);
		XFree(_Visual);
		XCloseDisplay(_Display);
		return false;
	}

	GLXContext _Context = glXCreateContext(_Display, _Visual, nullptr, True);

	if (!_Context)
	{
		XDestroyWindow(_Display, _Window);
		XFreeColormap(_Display, _ColorMap);
		XFree(_Visual);
		XCloseDisplay(_Display);
		return false;
	}

	if (!glXMakeCurrent(_Display, _Window, _Context))
	{
		glXDestroyContext(_Display, _Context);
		XDestroyWindow(_Display, _Window);
		XFreeColormap(_Display, _ColorMap);
		XFree(_Visual);
		XCloseDisplay(_Display);
		return false;
	}

	Driver = dlopen("libGL.so.1", RTLD_LAZY);

	if (!Driver)
	{
		glXMakeCurrent(_Display, None, nullptr);
		glXDestroyContext(_Display, _Context);
		XDestroyWindow(_Display, _Window);
		XFreeColormap(_Display, _ColorMap);
		XFree(_Visual);
		XCloseDisplay(_Display);
		return false;
	}

	BFW_GL_LOAD(glGenBuffers);
	BFW_GL_LOAD(glDeleteBuffers);
	BFW_GL_LOAD(glBindBuffer);
	BFW_GL_LOAD(glBufferData);
	BFW_GL_LOAD(glBufferSubData);
	BFW_GL_LOAD(glGenVertexArrays);
	BFW_GL_LOAD(glDeleteVertexArrays);
	BFW_GL_LOAD(glBindVertexArray);
	BFW_GL_LOAD(glEnableVertexAttribArray);
	BFW_GL_LOAD(glDisableVertexAttribArray);
	BFW_GL_LOAD(glVertexAttribPointer);

	glXMakeCurrent(_Display, None, nullptr);
	glXDestroyContext(_Display, _Context);
	XDestroyWindow(_Display, _Window);
	XFreeColormap(_Display, _ColorMap);
	XFree(_Visual);
	XCloseDisplay(_Display);

	return true;
}

#undef BFW_GL_LOAD

void BFW_API BFW::Graphics::Stop()
{
	if (!Driver)
	{
		return;
	}

	glGenBuffers = nullptr;
	glDeleteBuffers = nullptr;
	glBindBuffer = nullptr;
	glBufferData = nullptr;
	glBufferSubData = nullptr;
	glGenVertexArrays = nullptr;
	glDeleteVertexArrays = nullptr;
	glBindVertexArray = nullptr;
	glEnableVertexAttribArray = nullptr;
	glDisableVertexAttribArray = nullptr;
	glVertexAttribPointer = nullptr;

	dlclose(Driver);
	Driver = nullptr;
}

#endif

#ifdef BFW_ESP32_PLATFORM

const bool BFW_API BFW::Graphics::Init()
{
	Driver = &BFW::Rasterizer::Driver::GetInstance();
	return true;
}

void BFW_API BFW::Graphics::Stop()
{
	Driver = nullptr;
}

#endif
