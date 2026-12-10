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

#define WGL_ACCELERATION_ARB 0x2003
#define WGL_FULL_ACCELERATION_ARB 0x2027
#define WGL_DRAW_TO_WINDOW_ARB 0x2001
#define WGL_SUPPORT_OPENGL_ARB 0x2010
#define WGL_DOUBLE_BUFFER_ARB 0x2011
#define WGL_PIXEL_TYPE_ARB 0x2013
#define WGL_COLOR_BITS_ARB 0x2014
#define WGL_DEPTH_BITS_ARB 0x2022
#define WGL_STENCIL_BITS_ARB 0x2023
#define WGL_TYPE_RGBA_ARB 0x202B
#define WGL_CONTEXT_MAJOR_VERSION_ARB 0x2091
#define WGL_CONTEXT_MINOR_VERSION_ARB 0x2092
#define WGL_CONTEXT_PROFILE_MASK_ARB 0x9126
#define WGL_CONTEXT_CORE_PROFILE_BIT_ARB 0x00000001

static BOOL (GL_CALLING_CONVENTION* wglChoosePixelFormatARB)(HDC hdc, const int32_t* piAttribIList, const float* pfAttribFList, uint32_t nMaxFormats, int32_t* piFormats, uint32_t* nNumFormats) = nullptr;
static HGLRC (GL_CALLING_CONVENTION* wglCreateContextAttribsARB)(HDC hDC, HGLRC hShareContext, const int32_t* attribList) = nullptr;
static BOOL (GL_CALLING_CONVENTION* wglSwapIntervalEXT)(int32_t interval) = nullptr;

#endif

#ifdef BFW_LINUX_PLATFORM

#define GL_CALLING_CONVENTION

#define GLX_X_RENDERABLE 0x8012
#define GLX_DRAWABLE_TYPE 0x8010
#define GLX_WINDOW_BIT 0x00000001
#define GLX_RENDER_TYPE 0x8011
#define GLX_RGBA_BIT 0x00000001
#define GLX_DOUBLEBUFFER 5
#define GLX_RED_SIZE 8
#define GLX_GREEN_SIZE 9
#define GLX_BLUE_SIZE 10
#define GLX_ALPHA_SIZE 11
#define GLX_DEPTH_SIZE 12
#define GLX_STENCIL_SIZE 13
#define GLX_CONTEXT_MAJOR_VERSION_ARB 0x2091
#define GLX_CONTEXT_MINOR_VERSION_ARB 0x2092
#define GLX_CONTEXT_PROFILE_MASK_ARB 0x9126
#define GLX_CONTEXT_CORE_PROFILE_BIT_ARB 0x00000001

static GLXFBConfig* (GL_CALLING_CONVENTION* glXChooseFBConfig)(Display* dpy, int32_t screen, const int32_t* attrib_list, int32_t* nelements) = nullptr;
static GLXContext (GL_CALLING_CONVENTION* glXCreateContextAttribsARB)(Display* dpy, GLXFBConfig config, GLXContext share_context, Bool direct, const int32_t* attrib_list) = nullptr;
static int32_t (GL_CALLING_CONVENTION* glXSwapIntervalEXT)(Display* dpy, GLXDrawable drawable, int32_t interval) = nullptr;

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
#define GL_VERTEX_SHADER 0x8B31
#define GL_FRAGMENT_SHADER 0x8B30
#define GL_GEOMETRY_SHADER 0x8DD9
#define GL_INFO_LOG_LENGTH 0x8B84
#define GL_COMPILE_STATUS 0x8B81
#define GL_LINK_STATUS 0x8B82
#define GL_VALIDATE_STATUS 0x8B83
#define GL_TEXTURE_CUBE_MAP 0x8513
#define GL_TEXTURE_WRAP_R 0x8072
#define GL_CLAMP_TO_EDGE 0x812F
#define GL_TEXTURE_CUBE_MAP_POSITIVE_X 0x8515
#define GL_TEXTURE_CUBE_MAP_NEGATIVE_X 0x8516
#define GL_TEXTURE_CUBE_MAP_POSITIVE_Y 0x8517
#define GL_TEXTURE_CUBE_MAP_NEGATIVE_Y 0x8518
#define GL_TEXTURE_CUBE_MAP_POSITIVE_Z 0x8519
#define GL_TEXTURE_CUBE_MAP_NEGATIVE_Z 0x851A
#define GL_FRAMEBUFFER 0x8D40
#define GL_COLOR_ATTACHMENT0 0x8CE0
#define GL_DEPTH_ATTACHMENT 0x8D00
#define GL_FRAMEBUFFER_COMPLETE 0x8CD5

static void (GL_CALLING_CONVENTION* glGenBuffers)(int32_t n, uint32_t* buffers) = nullptr;
static void (GL_CALLING_CONVENTION* glDeleteBuffers)(int32_t n, const uint32_t* buffers) = nullptr;
static void (GL_CALLING_CONVENTION* glBindBuffer)(uint32_t target, uint32_t buffer) = nullptr;
static void (GL_CALLING_CONVENTION* glBufferData)(uint32_t target, intptr_t size, const void* data, uint32_t usage) = nullptr;
static void (GL_CALLING_CONVENTION* glBufferSubData)(uint32_t target, intptr_t offset, intptr_t size, const void* data) = nullptr;
static void (GL_CALLING_CONVENTION* glGenVertexArrays)(int32_t n, uint32_t* arrays) = nullptr;
static void (GL_CALLING_CONVENTION* glDeleteVertexArrays)(int32_t n, const uint32_t* arrays) = nullptr;
static void (GL_CALLING_CONVENTION* glBindVertexArray)(uint32_t array) = nullptr;
static void (GL_CALLING_CONVENTION* glEnableVertexAttribArray)(uint32_t index) = nullptr;
static void (GL_CALLING_CONVENTION* glDisableVertexAttribArray)(uint32_t index) = nullptr;
static void (GL_CALLING_CONVENTION* glVertexAttribPointer)(uint32_t index, int32_t size, uint32_t type, uint8_t normalized, int32_t stride, const void* pointer) = nullptr;
static uint32_t (GL_CALLING_CONVENTION* glCreateShader)(uint32_t type) = nullptr;
static void (GL_CALLING_CONVENTION* glDeleteShader)(uint32_t shader) = nullptr;
static void (GL_CALLING_CONVENTION* glShaderSource)(uint32_t shader, int32_t count, const BFW_CHAR_TYPE_A* const* string, const int32_t* length) = nullptr;
static void (GL_CALLING_CONVENTION* glCompileShader)(uint32_t shader) = nullptr;
static void (GL_CALLING_CONVENTION* glAttachShader)(uint32_t program, uint32_t shader) = nullptr;
static void (GL_CALLING_CONVENTION* glDetachShader)(uint32_t program, uint32_t shader) = nullptr;
static void (GL_CALLING_CONVENTION* glGetShaderiv)(uint32_t shader, uint32_t pname, int32_t* params) = nullptr;
static void (GL_CALLING_CONVENTION* glGetShaderInfoLog)(uint32_t shader, int32_t maxLength, int32_t* length, BFW_CHAR_TYPE_A* infoLog) = nullptr;
static uint32_t (GL_CALLING_CONVENTION* glCreateProgram)() = nullptr;
static void (GL_CALLING_CONVENTION* glDeleteProgram)(uint32_t program) = nullptr;
static void (GL_CALLING_CONVENTION* glUseProgram)(uint32_t program) = nullptr;
static void (GL_CALLING_CONVENTION* glLinkProgram)(uint32_t program) = nullptr;
static void (GL_CALLING_CONVENTION* glValidateProgram)(uint32_t program) = nullptr;
static void (GL_CALLING_CONVENTION* glGetProgramiv)(uint32_t program, uint32_t pname, int32_t* params) = nullptr;
static void (GL_CALLING_CONVENTION* glGetProgramInfoLog)(uint32_t program, int32_t maxLength, int32_t* length, BFW_CHAR_TYPE_A* infoLog) = nullptr;
static int32_t (GL_CALLING_CONVENTION* glGetUniformLocation)(uint32_t program, const BFW_CHAR_TYPE_A* name) = nullptr;
static uint32_t (GL_CALLING_CONVENTION* glGetUniformBlockIndex)(uint32_t program, const BFW_CHAR_TYPE_A* uniformBlockName) = nullptr;
static void (GL_CALLING_CONVENTION* glUniform1f)(int32_t location, float v0) = nullptr;
static void (GL_CALLING_CONVENTION* glUniform2f)(int32_t location, float v0, float v1) = nullptr;
static void (GL_CALLING_CONVENTION* glUniform3f)(int32_t location, float v0, float v1, float v2) = nullptr;
static void (GL_CALLING_CONVENTION* glUniform4f)(int32_t location, float v0, float v1, float v2, float v3) = nullptr;
static void (GL_CALLING_CONVENTION* glUniform1i)(int32_t location, int32_t v0) = nullptr;
static void (GL_CALLING_CONVENTION* glUniform2i)(int32_t location, int32_t v0, int32_t v1) = nullptr;
static void (GL_CALLING_CONVENTION* glUniform3i)(int32_t location, int32_t v0, int32_t v1, int32_t v2) = nullptr;
static void (GL_CALLING_CONVENTION* glUniform4i)(int32_t location, int32_t v0, int32_t v1, int32_t v2, int32_t v3) = nullptr;
static void (GL_CALLING_CONVENTION* glUniform1ui)(int32_t location, uint32_t v0) = nullptr;
static void (GL_CALLING_CONVENTION* glUniform2ui)(int32_t location, uint32_t v0, uint32_t v1) = nullptr;
static void (GL_CALLING_CONVENTION* glUniform3ui)(int32_t location, uint32_t v0, uint32_t v1, uint32_t v2) = nullptr;
static void (GL_CALLING_CONVENTION* glUniform4ui)(int32_t location, uint32_t v0, uint32_t v1, uint32_t v2, uint32_t v3) = nullptr;
static void (GL_CALLING_CONVENTION* glUniformMatrix2fv)(int32_t location, int32_t count, uint8_t transpose, const float* value) = nullptr;
static void (GL_CALLING_CONVENTION* glUniformMatrix3fv)(int32_t location, int32_t count, uint8_t transpose, const float* value) = nullptr;
static void (GL_CALLING_CONVENTION* glUniformMatrix4fv)(int32_t location, int32_t count, uint8_t transpose, const float* value) = nullptr;
static void (GL_CALLING_CONVENTION* glUniformHandleui64ARB)(int32_t location, uint64_t value) = nullptr;
static void (GL_CALLING_CONVENTION* glUniformBlockBinding)(uint32_t program, uint32_t uniformBlockIndex, uint32_t uniformBlockBinding) = nullptr;
static uint64_t (GL_CALLING_CONVENTION* glGetTextureHandleARB)(uint32_t texture);
static void (GL_CALLING_CONVENTION* glMakeTextureHandleResidentARB)(uint64_t handle);
static void (GL_CALLING_CONVENTION* glGenFramebuffers)(int32_t n, uint32_t* framebuffers) = nullptr;
static void (GL_CALLING_CONVENTION* glDeleteFramebuffers)(int32_t n, const uint32_t* framebuffers) = nullptr;
static void (GL_CALLING_CONVENTION* glBindFramebuffer)(uint32_t target, uint32_t framebuffer) = nullptr;
static void (GL_CALLING_CONVENTION* glFramebufferTexture2D)(uint32_t target, uint32_t attachment, uint32_t textarget, uint32_t texture, int32_t level) = nullptr;
static uint32_t (GL_CALLING_CONVENTION* glCheckFramebufferStatus)(uint32_t target) = nullptr;
static void (GL_CALLING_CONVENTION* glBindBufferRange)(uint32_t target, uint32_t index, uint32_t buffer, intptr_t offset, size_t size) = nullptr;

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

	BFW_GL_LOAD(wglChoosePixelFormatARB);
	BFW_GL_LOAD(wglCreateContextAttribsARB);
	BFW_GL_LOAD(wglSwapIntervalEXT);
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
	BFW_GL_LOAD(glCreateShader);
	BFW_GL_LOAD(glDeleteShader);
	BFW_GL_LOAD(glShaderSource);
	BFW_GL_LOAD(glCompileShader);
	BFW_GL_LOAD(glAttachShader);
	BFW_GL_LOAD(glDetachShader);
	BFW_GL_LOAD(glGetShaderiv);
	BFW_GL_LOAD(glGetShaderInfoLog);
	BFW_GL_LOAD(glCreateProgram);
	BFW_GL_LOAD(glDeleteProgram);
	BFW_GL_LOAD(glUseProgram);
	BFW_GL_LOAD(glLinkProgram);
	BFW_GL_LOAD(glValidateProgram);
	BFW_GL_LOAD(glGetProgramiv);
	BFW_GL_LOAD(glGetProgramInfoLog);
	BFW_GL_LOAD(glGetUniformLocation);
	BFW_GL_LOAD(glGetUniformBlockIndex);
	BFW_GL_LOAD(glUniform1f);
	BFW_GL_LOAD(glUniform2f);
	BFW_GL_LOAD(glUniform3f);
	BFW_GL_LOAD(glUniform4f);
	BFW_GL_LOAD(glUniform1i);
	BFW_GL_LOAD(glUniform2i);
	BFW_GL_LOAD(glUniform3i);
	BFW_GL_LOAD(glUniform4i);
	BFW_GL_LOAD(glUniform1ui);
	BFW_GL_LOAD(glUniform2ui);
	BFW_GL_LOAD(glUniform3ui);
	BFW_GL_LOAD(glUniform4ui);
	BFW_GL_LOAD(glUniformMatrix2fv);
	BFW_GL_LOAD(glUniformMatrix3fv);
	BFW_GL_LOAD(glUniformMatrix4fv);
	BFW_GL_LOAD(glUniformHandleui64ARB);
	BFW_GL_LOAD(glUniformBlockBinding);
	BFW_GL_LOAD(glGetTextureHandleARB);
	BFW_GL_LOAD(glMakeTextureHandleResidentARB);
	BFW_GL_LOAD(glGenFramebuffers);
	BFW_GL_LOAD(glDeleteFramebuffers);
	BFW_GL_LOAD(glBindFramebuffer);
	BFW_GL_LOAD(glFramebufferTexture2D);
	BFW_GL_LOAD(glCheckFramebufferStatus);
	BFW_GL_LOAD(glBindBufferRange);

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

	wglChoosePixelFormatARB = nullptr;
	wglCreateContextAttribsARB = nullptr;
	wglSwapIntervalEXT = nullptr;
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
	glCreateShader = nullptr;
	glDeleteShader = nullptr;
	glShaderSource = nullptr;
	glCompileShader = nullptr;
	glAttachShader = nullptr;
	glDetachShader = nullptr;
	glGetShaderiv = nullptr;
	glGetShaderInfoLog = nullptr;
	glCreateProgram = nullptr;
	glDeleteProgram = nullptr;
	glUseProgram = nullptr;
	glLinkProgram = nullptr;
	glValidateProgram = nullptr;
	glGetProgramiv = nullptr;
	glGetProgramInfoLog = nullptr;
	glGetUniformLocation = nullptr;
	glGetUniformBlockIndex = nullptr;
	glUniform1f = nullptr;
	glUniform2f = nullptr;
	glUniform3f = nullptr;
	glUniform4f = nullptr;
	glUniform1i = nullptr;
	glUniform2i = nullptr;
	glUniform3i = nullptr;
	glUniform4i = nullptr;
	glUniform1ui = nullptr;
	glUniform2ui = nullptr;
	glUniform3ui = nullptr;
	glUniform4ui = nullptr;
	glUniformMatrix2fv = nullptr;
	glUniformMatrix3fv = nullptr;
	glUniformMatrix4fv = nullptr;
	glUniformHandleui64ARB = nullptr;
	glUniformBlockBinding = nullptr;
	glGetTextureHandleARB = nullptr;
	glMakeTextureHandleResidentARB = nullptr;
	glGenFramebuffers = nullptr;
	glDeleteFramebuffers = nullptr;
	glBindFramebuffer = nullptr;
	glFramebufferTexture2D = nullptr;
	glCheckFramebufferStatus = nullptr;
	glBindBufferRange = nullptr;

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

	BFW_GL_LOAD(glXChooseFBConfig);
	BFW_GL_LOAD(glXCreateContextAttribsARB);
	BFW_GL_LOAD(glXSwapIntervalEXT);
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
	BFW_GL_LOAD(glCreateShader);
	BFW_GL_LOAD(glDeleteShader);
	BFW_GL_LOAD(glShaderSource);
	BFW_GL_LOAD(glCompileShader);
	BFW_GL_LOAD(glAttachShader);
	BFW_GL_LOAD(glDetachShader);
	BFW_GL_LOAD(glGetShaderiv);
	BFW_GL_LOAD(glGetShaderInfoLog);
	BFW_GL_LOAD(glCreateProgram);
	BFW_GL_LOAD(glDeleteProgram);
	BFW_GL_LOAD(glUseProgram);
	BFW_GL_LOAD(glLinkProgram);
	BFW_GL_LOAD(glValidateProgram);
	BFW_GL_LOAD(glGetProgramiv);
	BFW_GL_LOAD(glGetProgramInfoLog);
	BFW_GL_LOAD(glGetUniformLocation);
	BFW_GL_LOAD(glGetUniformBlockIndex);
	BFW_GL_LOAD(glUniform1f);
	BFW_GL_LOAD(glUniform2f);
	BFW_GL_LOAD(glUniform3f);
	BFW_GL_LOAD(glUniform4f);
	BFW_GL_LOAD(glUniform1i);
	BFW_GL_LOAD(glUniform2i);
	BFW_GL_LOAD(glUniform3i);
	BFW_GL_LOAD(glUniform4i);
	BFW_GL_LOAD(glUniform1ui);
	BFW_GL_LOAD(glUniform2ui);
	BFW_GL_LOAD(glUniform3ui);
	BFW_GL_LOAD(glUniform4ui);
	BFW_GL_LOAD(glUniformMatrix2fv);
	BFW_GL_LOAD(glUniformMatrix3fv);
	BFW_GL_LOAD(glUniformMatrix4fv);
	BFW_GL_LOAD(glUniformHandleui64ARB);
	BFW_GL_LOAD(glUniformBlockBinding);
	BFW_GL_LOAD(glGetTextureHandleARB);
	BFW_GL_LOAD(glMakeTextureHandleResidentARB);
	BFW_GL_LOAD(glGenFramebuffers);
	BFW_GL_LOAD(glDeleteFramebuffers);
	BFW_GL_LOAD(glBindFramebuffer);
	BFW_GL_LOAD(glFramebufferTexture2D);
	BFW_GL_LOAD(glCheckFramebufferStatus);
	BFW_GL_LOAD(glBindBufferRange);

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

	glXChooseFBConfig = nullptr;
	glXCreateContextAttribsARB = nullptr;
	glXSwapIntervalEXT = nullptr;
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
	glCreateShader = nullptr;
	glDeleteShader = nullptr;
	glShaderSource = nullptr;
	glCompileShader = nullptr;
	glAttachShader = nullptr;
	glDetachShader = nullptr;
	glGetShaderiv = nullptr;
	glGetShaderInfoLog = nullptr;
	glCreateProgram = nullptr;
	glDeleteProgram = nullptr;
	glUseProgram = nullptr;
	glLinkProgram = nullptr;
	glValidateProgram = nullptr;
	glGetProgramiv = nullptr;
	glGetProgramInfoLog = nullptr;
	glGetUniformLocation = nullptr;
	glGetUniformBlockIndex = nullptr;
	glUniform1f = nullptr;
	glUniform2f = nullptr;
	glUniform3f = nullptr;
	glUniform4f = nullptr;
	glUniform1i = nullptr;
	glUniform2i = nullptr;
	glUniform3i = nullptr;
	glUniform4i = nullptr;
	glUniform1ui = nullptr;
	glUniform2ui = nullptr;
	glUniform3ui = nullptr;
	glUniform4ui = nullptr;
	glUniformMatrix2fv = nullptr;
	glUniformMatrix3fv = nullptr;
	glUniformMatrix4fv = nullptr;
	glUniformHandleui64ARB = nullptr;
	glUniformBlockBinding = nullptr;
	glGetTextureHandleARB = nullptr;
	glMakeTextureHandleResidentARB = nullptr;
	glGenFramebuffers = nullptr;
	glDeleteFramebuffers = nullptr;
	glBindFramebuffer = nullptr;
	glFramebufferTexture2D = nullptr;
	glCheckFramebufferStatus = nullptr;
	glBindBufferRange = nullptr;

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
