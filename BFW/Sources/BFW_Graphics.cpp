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



#if defined BFW_WINDOWS_PLATFORM || defined BFW_LINUX_PLATFORM

static thread_local BFW::Graphics::IdType BoundVBO = 0;
static thread_local BFW::Graphics::IdType BoundIBO = 0;
static thread_local BFW::Graphics::IdType BoundUBO = 0;
static thread_local BFW::Graphics::IdType BoundVAO = 0;
static thread_local BFW::Graphics::IdType BoundProgram = 0;
static thread_local BFW::Graphics::IdType BoundTexture = 0;
static thread_local BFW::Graphics::IdType BoundCubeTexture = 0;
static thread_local BFW::Graphics::IdType BoundFBO = 0;
static thread_local BFW::Graphics::HandleType BoundContext = 0;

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
#define WGL_CONTEXT_FLAGS_ARB 0x2094
#define WGL_CONTEXT_DEBUG_BIT_ARB 0x0001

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
#define GLX_CONTEXT_FLAGS_ARB 0x2094

static GLXContext (GL_CALLING_CONVENTION* glXCreateContextAttribsARB)(Display* dpy, GLXFBConfig config, GLXContext share_context, Bool direct, const int32_t* attrib_list) = nullptr;
static int32_t (GL_CALLING_CONVENTION* glXSwapIntervalEXT)(Display* dpy, GLXDrawable drawable, int32_t interval) = nullptr;

#endif

#if defined BFW_WINDOWS_PLATFORM || defined BFW_LINUX_PLATFORM

#define GL_ARRAY_BUFFER 0x8892
#define GL_ELEMENT_ARRAY_BUFFER 0x8893
#define GL_UNIFORM_BUFFER 0x8A11
#define GL_DYNAMIC_DRAW 0x88E8
#define GL_FLOAT 0x1406
#define GL_BYTE 0x1400
#define GL_UNSIGNED_BYTE 0x1401
#define GL_SHORT 0x1402
#define GL_UNSIGNED_SHORT 0x1403
#define GL_INT 0x1404
#define GL_UNSIGNED_INT 0x1405
#define GL_INT64_ARB 0x140E
#define GL_UNSIGNED_INT64_ARB 0x140F
#define GL_VERTEX_SHADER 0x8B31
#define GL_FRAGMENT_SHADER 0x8B30
#define GL_GEOMETRY_SHADER 0x8DD9
#define GL_INFO_LOG_LENGTH 0x8B84
#define GL_COMPILE_STATUS 0x8B81
#define GL_LINK_STATUS 0x8B82
#define GL_VALIDATE_STATUS 0x8B83
#define GL_RG 0x8227
#define GL_RGBA32F 0x8814
#define GL_DEPTH_COMPONENT32F 0x8CAC
#define GL_CLAMP_TO_BORDER 0x812D
#define GL_MIRRORED_REPEAT 0x8370
#define GL_TEXTURE_CUBE_MAP 0x8513
#define GL_TEXTURE_WRAP_R 0x8072
#define GL_CLAMP_TO_EDGE 0x812F
#define GL_TEXTURE_CUBE_MAP_POSITIVE_X 0x8515
#define GL_TEXTURE_CUBE_MAP_NEGATIVE_X 0x8516
#define GL_TEXTURE_CUBE_MAP_POSITIVE_Y 0x8517
#define GL_TEXTURE_CUBE_MAP_NEGATIVE_Y 0x8518
#define GL_TEXTURE_CUBE_MAP_POSITIVE_Z 0x8519
#define GL_TEXTURE_CUBE_MAP_NEGATIVE_Z 0x851A
#define GL_TEXTURE_CUBE_MAP_SEAMLESS 0x884F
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
static void (GL_CALLING_CONVENTION* glGenerateMipmap)(uint32_t target);
static uint64_t (GL_CALLING_CONVENTION* glGetTextureHandleARB)(uint32_t texture);
static void (GL_CALLING_CONVENTION* glMakeTextureHandleResidentARB)(uint64_t handle);
static void (GL_CALLING_CONVENTION* glMakeTextureHandleNonResidentARB)(uint64_t handle);
static void (GL_CALLING_CONVENTION* glGenFramebuffers)(int32_t n, uint32_t* framebuffers) = nullptr;
static void (GL_CALLING_CONVENTION* glDeleteFramebuffers)(int32_t n, const uint32_t* framebuffers) = nullptr;
static void (GL_CALLING_CONVENTION* glBindFramebuffer)(uint32_t target, uint32_t framebuffer) = nullptr;
static void (GL_CALLING_CONVENTION* glFramebufferTexture2D)(uint32_t target, uint32_t attachment, uint32_t textarget, uint32_t texture, int32_t level) = nullptr;
static uint32_t (GL_CALLING_CONVENTION* glCheckFramebufferStatus)(uint32_t target) = nullptr;
static void (GL_CALLING_CONVENTION* glDrawArraysInstanced)(uint32_t mode, int32_t first, int32_t count, int32_t instancecount) = nullptr;
static void (GL_CALLING_CONVENTION* glDrawElementsInstanced)(uint32_t mode, int32_t count, uint32_t type, const void* indices, int32_t instancecount) = nullptr;
static void (GL_CALLING_CONVENTION* glBindBufferRange)(uint32_t target, uint32_t index, uint32_t buffer, intptr_t offset, size_t size) = nullptr;

#endif



#if defined BFW_WINDOWS_PLATFORM || defined BFW_LINUX_PLATFORM

static void DriverClearErrors()
{
#ifdef BFW_WINDOWS_PLATFORM

	if (!wglGetCurrentContext())
	{
		return;
	}

#endif

#ifdef BFW_LINUX_PLATFORM

	if (!glXGetCurrentContext())
	{
		return;
	}

#endif

	while (glGetError() != GL_NO_ERROR)
	{

	}
}

static const bool DriverHasErrors()
{
#ifdef BFW_WINDOWS_PLATFORM

	if (!wglGetCurrentContext())
	{
		return true;
	}

#endif

#ifdef BFW_LINUX_PLATFORM

	if (!glXGetCurrentContext())
	{
		return true;
	}

#endif

	bool _Result = false;

	while (glGetError() != GL_NO_ERROR)
	{
		_Result = true;
	}

	return _Result;
}

static const uint32_t CompileShader(const uint32_t _Type, const BFW_CHAR_TYPE_A* _Source)
{
	if (!_Source)
	{
		return 0;
	}

	DriverClearErrors();
	uint32_t _Shader = glCreateShader(_Type);
	if (DriverHasErrors())
	{
		return 0;
	}

	if (!_Shader)
	{
		return 0;
	}

	DriverClearErrors();
	glShaderSource(_Shader, 1, &_Source, nullptr);
	if (DriverHasErrors())
	{
		DriverClearErrors();
		glDeleteShader(_Shader);
		DriverClearErrors();
		return 0;
	}

	DriverClearErrors();
	glCompileShader(_Shader);
	if (DriverHasErrors())
	{
		DriverClearErrors();
		glDeleteShader(_Shader);
		DriverClearErrors();
		return 0;
	}

	int32_t _CompileStatus = false;

	DriverClearErrors();
	glGetShaderiv(_Shader, GL_COMPILE_STATUS, &_CompileStatus);
	if (DriverHasErrors())
	{
		DriverClearErrors();
		glDeleteShader(_Shader);
		DriverClearErrors();
		return 0;
	}

	if (!_CompileStatus)
	{
		int32_t _Length = 0;

		DriverClearErrors();
		glGetShaderiv(_Shader, GL_INFO_LOG_LENGTH, &_Length);
		if (!DriverHasErrors() && _Length > 0)
		{
			BFW_STRING_TYPE_A _String;
			_String.resize(_Length + 1);

			DriverClearErrors();
			glGetShaderInfoLog(_Shader, _Length, nullptr, _String.data());
			if (DriverHasErrors() || _String.c_str()[0] == '\0')
			{
				BFW::Log::Error(BFW_STRING_PREFIX("Shader compilation failed!"));
			}
			else
			{
				bool _Error = false;

				BFW_STRING_TYPE _MachineString = BFW_UTF8_TO_MACHINE(_String.c_str(), &_Error);

				if (_Error || _MachineString.c_str()[0] == BFW_STRING_PREFIX('\0'))
				{
					BFW::Log::Error(BFW_STRING_PREFIX("Shader compilation failed!"));
				}
				else
				{
					BFW::Log::Error(_MachineString.c_str());
				}
			}
		}
		else
		{
			BFW::Log::Error(BFW_STRING_PREFIX("Shader compilation failed!"));
		}

		DriverClearErrors();
		glDeleteShader(_Shader);
		DriverClearErrors();
		return 0;
	}

	return _Shader;
}

#endif

#ifdef BFW_ESP32_PLATFORM

static void DriverClearErrors()
{
	Driver->GetLastError();
}

static const bool DriverHasErrors()
{
	return Driver->GetLastError();
}

#endif



#if defined BFW_WINDOWS_PLATFORM || defined BFW_LINUX_PLATFORM

BFW::Graphics::VertexBuffer::VertexBuffer() : Id(0)
{

}

BFW::Graphics::VertexBuffer::VertexBuffer(VertexBuffer&& _Other) noexcept : Id(_Other.Id)
{
	_Other.Id = 0;
}

BFW::Graphics::VertexBuffer::~VertexBuffer()
{
	if (Id)
	{
		BFW_MESSAGE_BOX(0, BFW_STRING_PREFIX("Error!"), BFW_STRING_PREFIX("GPU memory leak detected!"));
	}
}

const bool BFW::Graphics::VertexBuffer::Create(const size_t _Size, const void* _Data)
{
	Destroy();

	if (!_Size)
	{
		return false;
	}

	DriverClearErrors();
	glGenBuffers(1, &Id);
	if (DriverHasErrors())
	{
		return false;
	}

	if (!Id)
	{
		return false;
	}

	if (!Bind())
	{
		Destroy();
		return false;
	}

	DriverClearErrors();
	glBufferData(GL_ARRAY_BUFFER, _Size, _Data, GL_DYNAMIC_DRAW);
	if (DriverHasErrors())
	{
		Destroy();
		return false;
	}

	return true;
}

void BFW::Graphics::VertexBuffer::Destroy()
{
	if (!Id)
	{
		return;
	}

	DriverClearErrors();
	glDeleteBuffers(1, &Id);
	if (DriverHasErrors())
	{
		BFW_MESSAGE_BOX(0, BFW_STRING_PREFIX("Error!"), BFW_STRING_PREFIX("GPU memory leak detected!"));
	}
	Id = 0;
}

const bool BFW::Graphics::VertexBuffer::Upload(const size_t _Offset, const size_t _Size, const void* _Data)
{
	if (!Id || !_Size || !_Data)
	{
		return false;
	}

	if (!Bind())
	{
		return false;
	}

	DriverClearErrors();
	glBufferSubData(GL_ARRAY_BUFFER, _Offset, _Size, _Data);
	return !DriverHasErrors();
}

const bool BFW::Graphics::VertexBuffer::Bind() const
{
	if (!Id)
	{
		Unbind();
		return false;
	}

	if (Id == BoundVBO)
	{
		return true;
	}

	DriverClearErrors();
	glBindBuffer(GL_ARRAY_BUFFER, Id);
	bool _Result = !DriverHasErrors();

	if (_Result)
	{
		BoundVBO = Id;
	}

	return _Result;
}

const bool BFW::Graphics::VertexBuffer::CheckCreated() const
{
	return Id != 0;
}

BFW::Graphics::VertexBuffer& BFW::Graphics::VertexBuffer::operator= (VertexBuffer&& _Other) noexcept
{
	if (this == &_Other)
	{
		return *this;
	}

	Destroy();

	Id = _Other.Id;

	_Other.Id = 0;

	return *this;
}

void BFW::Graphics::VertexBuffer::Unbind()
{
	BoundVBO = 0;
	DriverClearErrors();
	glBindBuffer(GL_ARRAY_BUFFER, 0);
	DriverClearErrors();
}

#endif

#ifdef BFW_ESP32_PLATFORM

BFW::Graphics::VertexBuffer::VertexBuffer() : Id(0)
{

}

BFW::Graphics::VertexBuffer::VertexBuffer(VertexBuffer&& _Other) noexcept : Id(_Other.Id)
{
	_Other.Id = 0;
}

BFW::Graphics::VertexBuffer::~VertexBuffer()
{
	if (Id)
	{
		BFW_MESSAGE_BOX(0, BFW_STRING_PREFIX("Error!"), BFW_STRING_PREFIX("GPU memory leak detected!"));
	}
}

const bool BFW::Graphics::VertexBuffer::Create(const size_t _Size, const void* _Data)
{
	Destroy();

	if (!_Size)
	{
		return false;
	}

	DriverClearErrors();
	Id = Driver->GenerateVertexBuffer();
	if (DriverHasErrors())
	{
		return false;
	}

	if (!Id)
	{
		return false;
	}

	if (!Bind())
	{
		Destroy();
		return false;
	}

	DriverClearErrors();
	Driver->VertexBufferData(_Size, (const uint8_t*)(_Data));
	if (DriverHasErrors())
	{
		Destroy();
		return false;
	}

	return true;
}

void BFW::Graphics::VertexBuffer::Destroy()
{
	if (!Id)
	{
		return;
	}

	DriverClearErrors();
	Driver->DeleteVertexBuffer(Id);
	if (DriverHasErrors())
	{
		BFW_MESSAGE_BOX(0, BFW_STRING_PREFIX("Error!"), BFW_STRING_PREFIX("GPU memory leak detected!"));
	}
	Id = 0;
}

const bool BFW::Graphics::VertexBuffer::Upload(const size_t _Offset, const size_t _Size, const void* _Data)
{
	if (!Id || !_Size || !_Data)
	{
		return false;
	}

	if (!Bind())
	{
		return false;
	}

	DriverClearErrors();
	Driver->VertexBufferSubData(_Offset, _Size, (const uint8_t*)(_Data));
	return !DriverHasErrors();
}

const bool BFW::Graphics::VertexBuffer::Bind() const
{
	if (!Id)
	{
		Unbind();
		return false;
	}

	DriverClearErrors();
	Driver->BindVertexBuffer(Id);
	return !DriverHasErrors();
}

const bool BFW::Graphics::VertexBuffer::CheckCreated() const
{
	return Id != 0;
}

BFW::Graphics::VertexBuffer& BFW::Graphics::VertexBuffer::operator= (VertexBuffer&& _Other) noexcept
{
	if (this == &_Other)
	{
		return *this;
	}

	Destroy();

	Id = _Other.Id;

	_Other.Id = 0;

	return *this;
}

void BFW::Graphics::VertexBuffer::Unbind()
{
	DriverClearErrors();
	Driver->BindVertexBuffer(0);
	DriverClearErrors();
}

#endif



#if defined BFW_WINDOWS_PLATFORM || defined BFW_LINUX_PLATFORM

BFW::Graphics::IndexBuffer::IndexBuffer() : Id(0)
{

}

BFW::Graphics::IndexBuffer::IndexBuffer(IndexBuffer&& _Other) noexcept : Id(_Other.Id)
{
	_Other.Id = 0;
}

BFW::Graphics::IndexBuffer::~IndexBuffer()
{
	if (Id)
	{
		BFW_MESSAGE_BOX(0, BFW_STRING_PREFIX("Error!"), BFW_STRING_PREFIX("GPU memory leak detected!"));
	}
}

const bool BFW::Graphics::IndexBuffer::Create(const size_t _Size, const void* _Data)
{
	Destroy();

	if (!_Size)
	{
		return false;
	}

	DriverClearErrors();
	glGenBuffers(1, &Id);
	if (DriverHasErrors())
	{
		return false;
	}

	if (!Id)
	{
		return false;
	}

	if (!Bind())
	{
		Destroy();
		return false;
	}

	DriverClearErrors();
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, _Size, _Data, GL_DYNAMIC_DRAW);
	if (DriverHasErrors())
	{
		Destroy();
		return false;
	}

	return true;
}

void BFW::Graphics::IndexBuffer::Destroy()
{
	if (!Id)
	{
		return;
	}

	DriverClearErrors();
	glDeleteBuffers(1, &Id);
	if (DriverHasErrors())
	{
		BFW_MESSAGE_BOX(0, BFW_STRING_PREFIX("Error!"), BFW_STRING_PREFIX("GPU memory leak detected!"));
	}
	Id = 0;
}

const bool BFW::Graphics::IndexBuffer::Upload(const size_t _Offset, const size_t _Size, const void* _Data)
{
	if (!Id || !_Size || !_Data)
	{
		return false;
	}

	if (!Bind())
	{
		return false;
	}

	DriverClearErrors();
	glBufferSubData(GL_ELEMENT_ARRAY_BUFFER, _Offset, _Size, _Data);
	return !DriverHasErrors();
}

const bool BFW::Graphics::IndexBuffer::Bind() const
{
	if (!Id)
	{
		Unbind();
		return false;
	}

	if (Id == BoundIBO)
	{
		return true;
	}

	DriverClearErrors();
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, Id);
	bool _Result = !DriverHasErrors();

	if (_Result)
	{
		BoundIBO = Id;
	}

	return _Result;
}

const bool BFW::Graphics::IndexBuffer::CheckCreated() const
{
	return Id != 0;
}

BFW::Graphics::IndexBuffer& BFW::Graphics::IndexBuffer::operator= (IndexBuffer&& _Other) noexcept
{
	if (this == &_Other)
	{
		return *this;
	}

	Destroy();

	Id = _Other.Id;

	_Other.Id = 0;

	return *this;
}

void BFW::Graphics::IndexBuffer::Unbind()
{
	BoundIBO = 0;
	DriverClearErrors();
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
	DriverClearErrors();
}

#endif

#ifdef BFW_ESP32_PLATFORM

BFW::Graphics::IndexBuffer::IndexBuffer() : Id(0)
{

}

BFW::Graphics::IndexBuffer::IndexBuffer(IndexBuffer&& _Other) noexcept : Id(_Other.Id)
{
	_Other.Id = 0;
}

BFW::Graphics::IndexBuffer::~IndexBuffer()
{
	if (Id)
	{
		BFW_MESSAGE_BOX(0, BFW_STRING_PREFIX("Error!"), BFW_STRING_PREFIX("GPU memory leak detected!"));
	}
}

const bool BFW::Graphics::IndexBuffer::Create(const size_t _Size, const void* _Data)
{
	Destroy();

	if (!_Size)
	{
		return false;
	}

	DriverClearErrors();
	Id = Driver->GenerateIndexBuffer();
	if (DriverHasErrors())
	{
		return false;
	}

	if (!Id)
	{
		return false;
	}

	if (!Bind())
	{
		Destroy();
		return false;
	}

	DriverClearErrors();
	Driver->IndexBufferData(_Size / sizeof(uint32_t), (const uint32_t*)(_Data));
	if (DriverHasErrors())
	{
		Destroy();
		return false;
	}

	return true;
}

void BFW::Graphics::IndexBuffer::Destroy()
{
	if (!Id)
	{
		return;
	}

	DriverClearErrors();
	Driver->DeleteIndexBuffer(Id);
	if (DriverHasErrors())
	{
		BFW_MESSAGE_BOX(0, BFW_STRING_PREFIX("Error!"), BFW_STRING_PREFIX("GPU memory leak detected!"));
	}
	Id = 0;
}

const bool BFW::Graphics::IndexBuffer::Upload(const size_t _Offset, const size_t _Size, const void* _Data)
{
	if (!Id || !_Size || !_Data)
	{
		return false;
	}

	if (!Bind())
	{
		return false;
	}

	DriverClearErrors();
	Driver->IndexBufferSubData(_Offset / sizeof(uint32_t), _Size / sizeof(uint32_t), (const uint32_t*)(_Data));
	return !DriverHasErrors();
}

const bool BFW::Graphics::IndexBuffer::Bind() const
{
	if (!Id)
	{
		Unbind();
		return false;
	}

	DriverClearErrors();
	Driver->BindIndexBuffer(Id);
	return !DriverHasErrors();
}

const bool BFW::Graphics::IndexBuffer::CheckCreated() const
{
	return Id != 0;
}

BFW::Graphics::IndexBuffer& BFW::Graphics::IndexBuffer::operator= (IndexBuffer&& _Other) noexcept
{
	if (this == &_Other)
	{
		return *this;
	}

	Destroy();

	Id = _Other.Id;

	_Other.Id = 0;

	return *this;
}

void BFW::Graphics::IndexBuffer::Unbind()
{
	DriverClearErrors();
	Driver->BindIndexBuffer(0);
	DriverClearErrors();
}

#endif



#if defined BFW_WINDOWS_PLATFORM || defined BFW_LINUX_PLATFORM

BFW::Graphics::UniformBuffer::UniformBuffer() : Id(0)
{

}

BFW::Graphics::UniformBuffer::UniformBuffer(UniformBuffer&& _Other) noexcept : Id(_Other.Id)
{
	_Other.Id = 0;
}

BFW::Graphics::UniformBuffer::~UniformBuffer()
{
	if (Id)
	{
		BFW_MESSAGE_BOX(0, BFW_STRING_PREFIX("Error!"), BFW_STRING_PREFIX("GPU memory leak detected!"));
	}
}

const bool BFW::Graphics::UniformBuffer::Create(const size_t _Size, const void* _Data)
{
	Destroy();

	if (!_Size)
	{
		return false;
	}

	DriverClearErrors();
	glGenBuffers(1, &Id);
	if (DriverHasErrors())
	{
		return false;
	}

	if (!Id)
	{
		return false;
	}

	if (!Bind())
	{
		Destroy();
		return false;
	}

	DriverClearErrors();
	glBufferData(GL_UNIFORM_BUFFER, _Size, _Data, GL_DYNAMIC_DRAW);
	if (DriverHasErrors())
	{
		Destroy();
		return false;
	}

	return true;
}

void BFW::Graphics::UniformBuffer::Destroy()
{
	if (!Id)
	{
		return;
	}

	DriverClearErrors();
	glDeleteBuffers(1, &Id);
	if (DriverHasErrors())
	{
		BFW_MESSAGE_BOX(0, BFW_STRING_PREFIX("Error!"), BFW_STRING_PREFIX("GPU memory leak detected!"));
	}
	Id = 0;
}

const bool BFW::Graphics::UniformBuffer::Upload(const size_t _Offset, const size_t _Size, const void* _Data)
{
	if (!Id || !_Size || !_Data)
	{
		return false;
	}

	if (!Bind())
	{
		return false;
	}

	DriverClearErrors();
	glBufferSubData(GL_UNIFORM_BUFFER, _Offset, _Size, _Data);
	return !DriverHasErrors();
}

const bool BFW::Graphics::UniformBuffer::Bind() const
{
	if (!Id)
	{
		Unbind();
		return false;
	}

	if (Id == BoundUBO)
	{
		return true;
	}

	DriverClearErrors();
	glBindBuffer(GL_UNIFORM_BUFFER, Id);
	bool _Result = !DriverHasErrors();

	if (_Result)
	{
		BoundUBO = Id;
	}

	return _Result;
}

const bool BFW::Graphics::UniformBuffer::CheckCreated() const
{
	return Id != 0;
}

BFW::Graphics::UniformBuffer& BFW::Graphics::UniformBuffer::operator= (UniformBuffer&& _Other) noexcept
{
	if (this == &_Other)
	{
		return *this;
	}

	Destroy();

	Id = _Other.Id;

	_Other.Id = 0;

	return *this;
}

void BFW::Graphics::UniformBuffer::Unbind()
{
	BoundUBO = 0;
	DriverClearErrors();
	glBindBuffer(GL_UNIFORM_BUFFER, 0);
	DriverClearErrors();
}

#endif

#ifdef BFW_ESP32_PLATFORM

BFW::Graphics::UniformBuffer::UniformBuffer() : Id(0)
{

}

BFW::Graphics::UniformBuffer::UniformBuffer(UniformBuffer&& _Other) noexcept : Id(_Other.Id)
{
	_Other.Id = 0;
}

BFW::Graphics::UniformBuffer::~UniformBuffer()
{
	if (Id)
	{
		BFW_MESSAGE_BOX(0, BFW_STRING_PREFIX("Error!"), BFW_STRING_PREFIX("GPU memory leak detected!"));
	}
}

const bool BFW::Graphics::UniformBuffer::Create(const size_t _Size, const void* _Data)
{
	Destroy();

	if (!_Size)
	{
		return false;
	}

	DriverClearErrors();
	Id = Driver->GenerateUniformBuffer();
	if (DriverHasErrors())
	{
		return false;
	}

	if (!Id)
	{
		return false;
	}

	if (!Bind())
	{
		Destroy();
		return false;
	}

	DriverClearErrors();
	Driver->UniformBufferData(_Size, (const uint8_t*)(_Data));
	if (DriverHasErrors())
	{
		Destroy();
		return false;
	}

	return true;
}

void BFW::Graphics::UniformBuffer::Destroy()
{
	if (!Id)
	{
		return;
	}

	DriverClearErrors();
	Driver->DeleteUniformBuffer(Id);
	if (DriverHasErrors())
	{
		BFW_MESSAGE_BOX(0, BFW_STRING_PREFIX("Error!"), BFW_STRING_PREFIX("GPU memory leak detected!"));
	}
	Id = 0;
}

const bool BFW::Graphics::UniformBuffer::Upload(const size_t _Offset, const size_t _Size, const void* _Data)
{
	if (!Id || !_Size || !_Data)
	{
		return false;
	}

	if (!Bind())
	{
		return false;
	}

	DriverClearErrors();
	Driver->UniformBufferSubData(_Offset, _Size, (const uint8_t*)(_Data));
	return !DriverHasErrors();
}

const bool BFW::Graphics::UniformBuffer::Bind() const
{
	if (!Id)
	{
		Unbind();
		return false;
	}

	DriverClearErrors();
	Driver->BindUniformBuffer(Id);
	return !DriverHasErrors();
}

const bool BFW::Graphics::UniformBuffer::CheckCreated() const
{
	return Id != 0;
}

BFW::Graphics::UniformBuffer& BFW::Graphics::UniformBuffer::operator= (UniformBuffer&& _Other) noexcept
{
	if (this == &_Other)
	{
		return *this;
	}

	Destroy();

	Id = _Other.Id;

	_Other.Id = 0;

	return *this;
}

void BFW::Graphics::UniformBuffer::Unbind()
{
	DriverClearErrors();
	Driver->BindUniformBuffer(0);
	DriverClearErrors();
}

#endif



#if defined BFW_WINDOWS_PLATFORM || defined BFW_LINUX_PLATFORM

BFW::Graphics::VertexArray::VertexArray() : Id(0)
{

}

BFW::Graphics::VertexArray::VertexArray(VertexArray&& _Other) noexcept : Id(_Other.Id)
{
	_Other.Id = 0;
}

BFW::Graphics::VertexArray::~VertexArray()
{
	if (Id)
	{
		BFW_MESSAGE_BOX(0, BFW_STRING_PREFIX("Error!"), BFW_STRING_PREFIX("GPU memory leak detected!"));
	}
}

const bool BFW::Graphics::VertexArray::Create()
{
	Destroy();

	DriverClearErrors();
	glGenVertexArrays(1, &Id);
	if (DriverHasErrors())
	{
		return false;
	}

	if (!Id)
	{
		return false;
	}

	if (!Bind())
	{
		Destroy();
		return false;
	}

	return true;
}

void BFW::Graphics::VertexArray::Destroy()
{
	if (!Id)
	{
		return;
	}

	DriverClearErrors();
	glDeleteVertexArrays(1, &Id);
	if (DriverHasErrors())
	{
		BFW_MESSAGE_BOX(0, BFW_STRING_PREFIX("Error!"), BFW_STRING_PREFIX("GPU memory leak detected!"));
	}
	Id = 0;
}

const bool BFW::Graphics::VertexArray::EnableVertexAttributeArray(const size_t _Index)
{
	if (!Id)
	{
		return false;
	}

	if (!Bind())
	{
		return false;
	}

	DriverClearErrors();
	glEnableVertexAttribArray((uint32_t)(_Index));
	return !DriverHasErrors();
}

const bool BFW::Graphics::VertexArray::DisableVertexAttributeArray(const size_t _Index)
{
	if (!Id)
	{
		return false;
	}

	if (!Bind())
	{
		return false;
	}

	DriverClearErrors();
	glDisableVertexAttribArray((uint32_t)(_Index));
	return !DriverHasErrors();
}

const bool BFW::Graphics::VertexArray::VertexAttributePointer(const size_t _Index, const size_t _Count, const uint8_t _DataType, const bool _Normalize, const size_t _Stride, const size_t _Offset)
{
	static const Vector<uint32_t> _DataTypes = { GL_FLOAT, GL_BYTE, GL_UNSIGNED_BYTE, GL_SHORT, GL_UNSIGNED_SHORT, GL_INT, GL_UNSIGNED_INT, GL_INT64_ARB, GL_UNSIGNED_INT64_ARB };

	if (!Id || _DataType > Rasterizer::_64BitUnsignedIntDataType)
	{
		return false;
	}

	if (!Bind())
	{
		return false;
	}

	DriverClearErrors();
	glVertexAttribPointer((uint32_t)(_Index), (int32_t)(_Count), _DataTypes[_DataType], (uint8_t)(_Normalize), (int32_t)(_Stride), (void*)(_Offset));
	return !DriverHasErrors();
}

const bool BFW::Graphics::VertexArray::Bind() const
{
	if (!Id)
	{
		Unbind();
		return false;
	}

	if (Id == BoundVAO)
	{
		return true;
	}

	DriverClearErrors();
	glBindVertexArray(Id);
	bool _Result = !DriverHasErrors();

	if (_Result)
	{
		BoundVAO = Id;
	}

	return _Result;
}

const bool BFW::Graphics::VertexArray::CheckCreated() const
{
	return Id != 0;
}

BFW::Graphics::VertexArray& BFW::Graphics::VertexArray::operator= (VertexArray&& _Other) noexcept
{
	if (this == &_Other)
	{
		return *this;
	}

	Destroy();

	Id = _Other.Id;

	_Other.Id = 0;

	return *this;
}

void BFW::Graphics::VertexArray::Unbind()
{
	BoundVAO = 0;
	DriverClearErrors();
	glBindVertexArray(0);
	DriverClearErrors();
}

#endif

#ifdef BFW_ESP32_PLATFORM

BFW::Graphics::VertexArray::VertexArray() : Id(0)
{

}

BFW::Graphics::VertexArray::VertexArray(VertexArray&& _Other) noexcept : Id(_Other.Id)
{
	_Other.Id = 0;
}

BFW::Graphics::VertexArray::~VertexArray()
{
	if (Id)
	{
		BFW_MESSAGE_BOX(0, BFW_STRING_PREFIX("Error!"), BFW_STRING_PREFIX("GPU memory leak detected!"));
	}
}

const bool BFW::Graphics::VertexArray::Create()
{
	Destroy();

	DriverClearErrors();
	Id = Driver->GenerateVertexArray();
	if (DriverHasErrors())
	{
		return false;
	}

	if (!Id)
	{
		return false;
	}

	if (!Bind())
	{
		Destroy();
		return false;
	}

	return true;
}

void BFW::Graphics::VertexArray::Destroy()
{
	if (!Id)
	{
		return;
	}

	DriverClearErrors();
	Driver->DeleteVertexArray(Id);
	if (DriverHasErrors())
	{
		BFW_MESSAGE_BOX(0, BFW_STRING_PREFIX("Error!"), BFW_STRING_PREFIX("GPU memory leak detected!"));
	}
	Id = 0;
}

const bool BFW::Graphics::VertexArray::EnableVertexAttributeArray(const size_t _Index)
{
	if (!Id)
	{
		return false;
	}

	if (!Bind())
	{
		return false;
	}

	DriverClearErrors();
	Driver->EnableVertexAttributeArray(_Index);
	return !DriverHasErrors();
}

const bool BFW::Graphics::VertexArray::DisableVertexAttributeArray(const size_t _Index)
{
	if (!Id)
	{
		return false;
	}

	if (!Bind())
	{
		return false;
	}

	DriverClearErrors();
	Driver->DisableVertexAttributeArray(_Index);
	return !DriverHasErrors();
}

const bool BFW::Graphics::VertexArray::VertexAttributePointer(const size_t _Index, const size_t _Count, const uint8_t _DataType, const bool _Normalize, const size_t _Stride, const size_t _Offset)
{
	if (!Id || _DataType > Rasterizer::_64BitUnsignedIntDataType)
	{
		return false;
	}

	if (!Bind())
	{
		return false;
	}

	DriverClearErrors();
	Driver->VertexAttributePointer(_Index, _Count, _DataType, _Normalize, _Stride, _Offset);
	return !DriverHasErrors();
}

const bool BFW::Graphics::VertexArray::Bind() const
{
	if (!Id)
	{
		Unbind();
		return false;
	}

	DriverClearErrors();
	Driver->BindVertexArray(Id);
	return !DriverHasErrors();
}

const bool BFW::Graphics::VertexArray::CheckCreated() const
{
	return Id != 0;
}

BFW::Graphics::VertexArray& BFW::Graphics::VertexArray::operator= (VertexArray&& _Other) noexcept
{
	if (this == &_Other)
	{
		return *this;
	}

	Destroy();

	Id = _Other.Id;

	_Other.Id = 0;

	return *this;
}

void BFW::Graphics::VertexArray::Unbind()
{
	DriverClearErrors();
	Driver->BindVertexArray(0);
	DriverClearErrors();
}

#endif



#if defined BFW_WINDOWS_PLATFORM || defined BFW_LINUX_PLATFORM

BFW::Graphics::Program::Program() : Id(0), UniformLocations()
{

}

BFW::Graphics::Program::Program(Program&& _Other) noexcept : Id(_Other.Id), UniformLocations((Trie<int32_t, BFW_CHAR_TYPE_A>&&)(_Other.UniformLocations))
{
	_Other.Id = 0;
}

BFW::Graphics::Program::~Program()
{
	if (Id)
	{
		BFW_MESSAGE_BOX(0, BFW_STRING_PREFIX("Error!"), BFW_STRING_PREFIX("GPU memory leak detected!"));
	}
}

const bool BFW::Graphics::Program::Create(const BFW_CHAR_TYPE_A* _VertexShader, const BFW_CHAR_TYPE_A* _FragmentShader, const Vector<BFW_STRING_TYPE_A>& _UniformBlocks, const Vector<size_t>& _UniformBlockBindings, const BFW_CHAR_TYPE_A* _GeometryShader)
{
	Destroy();

	if (!_VertexShader || !_FragmentShader || _UniformBlocks.GetSize() != _UniformBlockBindings.GetSize())
	{
		return false;
	}

	DriverClearErrors();
	Id = glCreateProgram();
	if (DriverHasErrors())
	{
		return false;
	}

	if (!Id)
	{
		return false;
	}

	if (!Bind())
	{
		Destroy();
		return false;
	}

	uint32_t _VS = CompileShader(GL_VERTEX_SHADER, _VertexShader);

	if (!_VS)
	{
		Destroy();
		return false;
	}

	uint32_t _FS = CompileShader(GL_FRAGMENT_SHADER, _FragmentShader);

	if (!_FS)
	{
		DriverClearErrors();
		glDeleteShader(_VS);
		DriverClearErrors();
		Destroy();
		return false;
	}

	uint32_t _GS = CompileShader(GL_GEOMETRY_SHADER, _GeometryShader);

	if (!_GS && _GeometryShader)
	{
		DriverClearErrors();
		glDeleteShader(_VS);
		glDeleteShader(_FS);
		DriverClearErrors();
		Destroy();
		return false;
	}

	DriverClearErrors();
	glAttachShader(Id, _VS);
	glAttachShader(Id, _FS);
	if (_GS)
	{
		glAttachShader(Id, _GS);
	}
	if (DriverHasErrors())
	{
		DriverClearErrors();
		glDetachShader(Id, _VS);
		glDetachShader(Id, _FS);
		if (_GS)
		{
			glDetachShader(Id, _GS);
		}
		glDeleteShader(_VS);
		glDeleteShader(_FS);
		if (_GS)
		{
			glDeleteShader(_GS);
		}
		DriverClearErrors();

		Destroy();

		return false;
	}

	DriverClearErrors();
	glLinkProgram(Id);
	if (DriverHasErrors())
	{
		DriverClearErrors();
		glDetachShader(Id, _VS);
		glDetachShader(Id, _FS);
		if (_GS)
		{
			glDetachShader(Id, _GS);
		}
		glDeleteShader(_VS);
		glDeleteShader(_FS);
		if (_GS)
		{
			glDeleteShader(_GS);
		}
		DriverClearErrors();

		Destroy();

		Log::Error(BFW_STRING_PREFIX("Shader linking failed!"));

		return false;
	}

	DriverClearErrors();
	glDetachShader(Id, _VS);
	glDetachShader(Id, _FS);
	if (_GS)
	{
		glDetachShader(Id, _GS);
	}
	glDeleteShader(_VS);
	glDeleteShader(_FS);
	if (_GS)
	{
		glDeleteShader(_GS);
	}
	DriverClearErrors();

	int32_t _LinkStatus = false;

	DriverClearErrors();
	glGetProgramiv(Id, GL_LINK_STATUS, &_LinkStatus);
	if (DriverHasErrors())
	{
		Destroy();
		return false;
	}

	if (!_LinkStatus)
	{
		int32_t _Length = 0;

		DriverClearErrors();
		glGetProgramiv(Id, GL_INFO_LOG_LENGTH, &_Length);
		if (!DriverHasErrors() && _Length > 0)
		{
			BFW_STRING_TYPE_A _String;
			_String.resize(_Length + 1);

			DriverClearErrors();
			glGetProgramInfoLog(Id, _Length, nullptr, _String.data());
			if (DriverHasErrors() || _String.c_str()[0] == '\0')
			{
				_String = "Shader linking failed!";
			}
			else
			{
				bool _Error = false;

				BFW_STRING_TYPE _MachineString = BFW_UTF8_TO_MACHINE(_String.c_str(), &_Error);

				if (_Error || _MachineString.c_str()[0] == BFW_STRING_PREFIX('\0'))
				{
					Log::Error(BFW_STRING_PREFIX("Shader linking failed!"));
				}
				else
				{
					Log::Error(_MachineString.c_str());
				}
			}
		}
		else
		{
			Log::Error(BFW_STRING_PREFIX("Shader linking failed!"));
		}

		Destroy();
		return false;
	}

	for (size_t _Index = 0; _Index < _UniformBlocks.GetSize(); _Index++)
	{
		DriverClearErrors();
		uint32_t _UniformBlockIndex = glGetUniformBlockIndex(Id, _UniformBlocks[_Index].c_str());
		if (DriverHasErrors() || _UniformBlockIndex == std::numeric_limits<uint32_t>::max())
		{
			continue;
		}

		DriverClearErrors();
		glUniformBlockBinding(Id, _UniformBlockIndex, (uint32_t)(_UniformBlockBindings[_Index]));
		DriverClearErrors();
	}

	return true;
}

void BFW::Graphics::Program::Destroy()
{
	if (!Id)
	{
		return;
	}

	DriverClearErrors();
	glDeleteProgram(Id);
	if (DriverHasErrors())
	{
		BFW_MESSAGE_BOX(0, BFW_STRING_PREFIX("Error!"), BFW_STRING_PREFIX("GPU memory leak detected!"));
	}
	Id = 0;
	UniformLocations = Trie<int32_t, BFW_CHAR_TYPE_A>();
}

void BFW::Graphics::Program::Uniform1f(const BFW_CHAR_TYPE_A* _Name, const float _XVal)
{
	if (!Id)
	{
		return;
	}

	if (!Bind())
	{
		return;
	}

	if (!UniformLocations.GetData(_Name))
	{
		DriverClearErrors();
		UniformLocations.Push(_Name, glGetUniformLocation(Id, _Name));
		DriverClearErrors();
	}

	DriverClearErrors();
	glUniform1f(UniformLocations[_Name], _XVal);
	DriverClearErrors();
}

void BFW::Graphics::Program::Uniform2f(const BFW_CHAR_TYPE_A* _Name, const float _XVal, const float _YVal)
{
	if (!Id)
	{
		return;
	}

	if (!Bind())
	{
		return;
	}

	if (!UniformLocations.GetData(_Name))
	{
		DriverClearErrors();
		UniformLocations.Push(_Name, glGetUniformLocation(Id, _Name));
		DriverClearErrors();
	}

	DriverClearErrors();
	glUniform2f(UniformLocations[_Name], _XVal, _YVal);
	DriverClearErrors();
}

void BFW::Graphics::Program::Uniform3f(const BFW_CHAR_TYPE_A* _Name, const float _XVal, const float _YVal, const float _ZVal)
{
	if (!Id)
	{
		return;
	}

	if (!Bind())
	{
		return;
	}

	if (!UniformLocations.GetData(_Name))
	{
		DriverClearErrors();
		UniformLocations.Push(_Name, glGetUniformLocation(Id, _Name));
		DriverClearErrors();
	}

	DriverClearErrors();
	glUniform3f(UniformLocations[_Name], _XVal, _YVal, _ZVal);
	DriverClearErrors();
}

void BFW::Graphics::Program::Uniform4f(const BFW_CHAR_TYPE_A* _Name, const float _XVal, const float _YVal, const float _ZVal, const float _WVal)
{
	if (!Id)
	{
		return;
	}

	if (!Bind())
	{
		return;
	}

	if (!UniformLocations.GetData(_Name))
	{
		DriverClearErrors();
		UniformLocations.Push(_Name, glGetUniformLocation(Id, _Name));
		DriverClearErrors();
	}

	DriverClearErrors();
	glUniform4f(UniformLocations[_Name], _XVal, _YVal, _ZVal, _WVal);
	DriverClearErrors();
}

void BFW::Graphics::Program::Uniform1i(const BFW_CHAR_TYPE_A* _Name, const int32_t _XVal)
{
	if (!Id)
	{
		return;
	}

	if (!Bind())
	{
		return;
	}

	if (!UniformLocations.GetData(_Name))
	{
		DriverClearErrors();
		UniformLocations.Push(_Name, glGetUniformLocation(Id, _Name));
		DriverClearErrors();
	}

	DriverClearErrors();
	glUniform1i(UniformLocations[_Name], _XVal);
	DriverClearErrors();
}

void BFW::Graphics::Program::Uniform2i(const BFW_CHAR_TYPE_A* _Name, const int32_t _XVal, const int32_t _YVal)
{
	if (!Id)
	{
		return;
	}

	if (!Bind())
	{
		return;
	}

	if (!UniformLocations.GetData(_Name))
	{
		DriverClearErrors();
		UniformLocations.Push(_Name, glGetUniformLocation(Id, _Name));
		DriverClearErrors();
	}

	DriverClearErrors();
	glUniform2i(UniformLocations[_Name], _XVal, _YVal);
	DriverClearErrors();
}

void BFW::Graphics::Program::Uniform3i(const BFW_CHAR_TYPE_A* _Name, const int32_t _XVal, const int32_t _YVal, const int32_t _ZVal)
{
	if (!Id)
	{
		return;
	}

	if (!Bind())
	{
		return;
	}

	if (!UniformLocations.GetData(_Name))
	{
		DriverClearErrors();
		UniformLocations.Push(_Name, glGetUniformLocation(Id, _Name));
		DriverClearErrors();
	}

	DriverClearErrors();
	glUniform3i(UniformLocations[_Name], _XVal, _YVal, _ZVal);
	DriverClearErrors();
}

void BFW::Graphics::Program::Uniform4i(const BFW_CHAR_TYPE_A* _Name, const int32_t _XVal, const int32_t _YVal, const int32_t _ZVal, const int32_t _WVal)
{
	if (!Id)
	{
		return;
	}

	if (!Bind())
	{
		return;
	}

	if (!UniformLocations.GetData(_Name))
	{
		DriverClearErrors();
		UniformLocations.Push(_Name, glGetUniformLocation(Id, _Name));
		DriverClearErrors();
	}

	DriverClearErrors();
	glUniform4i(UniformLocations[_Name], _XVal, _YVal, _ZVal, _WVal);
	DriverClearErrors();
}

void BFW::Graphics::Program::Uniform1ui(const BFW_CHAR_TYPE_A* _Name, const uint32_t _XVal)
{
	if (!Id)
	{
		return;
	}

	if (!Bind())
	{
		return;
	}

	if (!UniformLocations.GetData(_Name))
	{
		DriverClearErrors();
		UniformLocations.Push(_Name, glGetUniformLocation(Id, _Name));
		DriverClearErrors();
	}

	DriverClearErrors();
	glUniform1ui(UniformLocations[_Name], _XVal);
	DriverClearErrors();
}

void BFW::Graphics::Program::Uniform2ui(const BFW_CHAR_TYPE_A* _Name, const uint32_t _XVal, const uint32_t _YVal)
{
	if (!Id)
	{
		return;
	}

	if (!Bind())
	{
		return;
	}

	if (!UniformLocations.GetData(_Name))
	{
		DriverClearErrors();
		UniformLocations.Push(_Name, glGetUniformLocation(Id, _Name));
		DriverClearErrors();
	}

	DriverClearErrors();
	glUniform2ui(UniformLocations[_Name], _XVal, _YVal);
	DriverClearErrors();
}

void BFW::Graphics::Program::Uniform3ui(const BFW_CHAR_TYPE_A* _Name, const uint32_t _XVal, const uint32_t _YVal, const uint32_t _ZVal)
{
	if (!Id)
	{
		return;
	}

	if (!Bind())
	{
		return;
	}

	if (!UniformLocations.GetData(_Name))
	{
		DriverClearErrors();
		UniformLocations.Push(_Name, glGetUniformLocation(Id, _Name));
		DriverClearErrors();
	}

	DriverClearErrors();
	glUniform3ui(UniformLocations[_Name], _XVal, _YVal, _ZVal);
	DriverClearErrors();
}

void BFW::Graphics::Program::Uniform4ui(const BFW_CHAR_TYPE_A* _Name, const uint32_t _XVal, const uint32_t _YVal, const uint32_t _ZVal, const uint32_t _WVal)
{
	if (!Id)
	{
		return;
	}

	if (!Bind())
	{
		return;
	}

	if (!UniformLocations.GetData(_Name))
	{
		DriverClearErrors();
		UniformLocations.Push(_Name, glGetUniformLocation(Id, _Name));
		DriverClearErrors();
	}

	DriverClearErrors();
	glUniform4ui(UniformLocations[_Name], _XVal, _YVal, _ZVal, _WVal);
	DriverClearErrors();
}

void BFW::Graphics::Program::Uniform2m(const BFW_CHAR_TYPE_A* _Name, const float* _Data)
{
	if (!Id)
	{
		return;
	}

	if (!Bind())
	{
		return;
	}

	if (!UniformLocations.GetData(_Name))
	{
		DriverClearErrors();
		UniformLocations.Push(_Name, glGetUniformLocation(Id, _Name));
		DriverClearErrors();
	}

	DriverClearErrors();
	glUniformMatrix2fv(UniformLocations[_Name], 1, false, _Data);
	DriverClearErrors();
}

void BFW::Graphics::Program::Uniform3m(const BFW_CHAR_TYPE_A* _Name, const float* _Data)
{
	if (!Id)
	{
		return;
	}

	if (!Bind())
	{
		return;
	}

	if (!UniformLocations.GetData(_Name))
	{
		DriverClearErrors();
		UniformLocations.Push(_Name, glGetUniformLocation(Id, _Name));
		DriverClearErrors();
	}

	DriverClearErrors();
	glUniformMatrix3fv(UniformLocations[_Name], 1, false, _Data);
	DriverClearErrors();
}

void BFW::Graphics::Program::Uniform4m(const BFW_CHAR_TYPE_A* _Name, const float* _Data)
{
	if (!Id)
	{
		return;
	}

	if (!Bind())
	{
		return;
	}

	if (!UniformLocations.GetData(_Name))
	{
		DriverClearErrors();
		UniformLocations.Push(_Name, glGetUniformLocation(Id, _Name));
		DriverClearErrors();
	}

	DriverClearErrors();
	glUniformMatrix4fv(UniformLocations[_Name], 1, false, _Data);
	DriverClearErrors();
}

void BFW::Graphics::Program::Uniformui64(const BFW_CHAR_TYPE_A* _Name, const uint64_t _UInt64)
{
	if (!Id)
	{
		return;
	}

	if (!Bind())
	{
		return;
	}

	if (!UniformLocations.GetData(_Name))
	{
		DriverClearErrors();
		UniformLocations.Push(_Name, glGetUniformLocation(Id, _Name));
		DriverClearErrors();
	}

	DriverClearErrors();
	glUniformHandleui64ARB(UniformLocations[_Name], _UInt64);
	DriverClearErrors();
}

const bool BFW::Graphics::Program::Bind() const
{
	if (!Id)
	{
		Unbind();
		return false;
	}

	if (Id == BoundProgram)
	{
		return true;
	}

	DriverClearErrors();
	glUseProgram(Id);
	bool _Result = !DriverHasErrors();

	if (_Result)
	{
		BoundProgram = Id;
	}

	return _Result;
}

const bool BFW::Graphics::Program::CheckCreated() const
{
	return Id != 0;
}

BFW::Graphics::Program& BFW::Graphics::Program::operator= (Program&& _Other) noexcept
{
	if (this == &_Other)
	{
		return *this;
	}

	Destroy();

	Id = _Other.Id;
	UniformLocations = (Trie<int32_t, BFW_CHAR_TYPE_A>&&)(_Other.UniformLocations);

	_Other.Id = 0;

	return *this;
}

void BFW::Graphics::Program::Unbind()
{
	BoundProgram = 0;
	DriverClearErrors();
	glUseProgram(0);
	DriverClearErrors();
}

#endif

#ifdef BFW_ESP32_PLATFORM

BFW::Graphics::Program::Program() : Id(0)
{

}

BFW::Graphics::Program::Program(Program&& _Other) noexcept : Id(_Other.Id)
{
	_Other.Id = 0;
}

BFW::Graphics::Program::~Program()
{
	if (Id)
	{
		BFW_MESSAGE_BOX(0, BFW_STRING_PREFIX("Error!"), BFW_STRING_PREFIX("GPU memory leak detected!"));
	}
}

const bool BFW::Graphics::Program::Create(const Rasterizer::Program& _ProgramData)
{
	Destroy();

	if (!_ProgramData.IsValid())
	{
		Log::Error(BFW_STRING_PREFIX("Shader linking failed!"));
		return false;
	}

	DriverClearErrors();
	Id = Driver->GenerateProgram();
	if (DriverHasErrors())
	{
		return false;
	}

	if (!Id)
	{
		return false;
	}

	if (!Bind())
	{
		Destroy();
		return false;
	}

	DriverClearErrors();
	Driver->LinkProgram(_ProgramData, Id);
	if (DriverHasErrors())
	{
		Log::Error(BFW_STRING_PREFIX("Shader linking failed!"));
		Destroy();
		return false;
	}

	DriverClearErrors();
	if (!Driver->ValidateProgram(Id))
	{
		DriverClearErrors();
		Log::Error(BFW_STRING_PREFIX("Shader linking failed!"));
		Destroy();
		return false;
	}
	DriverClearErrors();

	return true;
}

const bool BFW::Graphics::Program::Create(const BFW_CHAR_TYPE* _Lib, const BFW_CHAR_TYPE* _NameSpace)
{
	Destroy();

	DriverClearErrors();
	Id = Driver->GenerateProgram();
	if (DriverHasErrors())
	{
		return false;
	}

	if (!Id)
	{
		return false;
	}

	if (!Bind())
	{
		Destroy();
		return false;
	}

	DriverClearErrors();
	Driver->LinkProgram(_Lib, _NameSpace, Id);
	if (DriverHasErrors())
	{
		Log::Error(BFW_STRING_PREFIX("Shader linking failed!"));
		Destroy();
		return false;
	}

	DriverClearErrors();
	if (!Driver->ValidateProgram(Id))
	{
		DriverClearErrors();
		Log::Error(BFW_STRING_PREFIX("Shader linking failed!"));
		Destroy();
		return false;
	}
	DriverClearErrors();

	return true;
}

void BFW::Graphics::Program::Destroy()
{
	if (!Id)
	{
		return;
	}

	DriverClearErrors();
	Driver->DeleteProgram(Id);
	if (DriverHasErrors())
	{
		BFW_MESSAGE_BOX(0, BFW_STRING_PREFIX("Error!"), BFW_STRING_PREFIX("GPU memory leak detected!"));
	}
	Id = 0;
}

void BFW::Graphics::Program::Uniform1f(const BFW_CHAR_TYPE_A* _Name, const float _XVal)
{
	if (!Id)
	{
		return;
	}

	if (!Bind())
	{
		return;
	}

	DriverClearErrors();
	Driver->Uniform1f(_Name, _XVal);
	DriverClearErrors();
}

void BFW::Graphics::Program::Uniform2f(const BFW_CHAR_TYPE_A* _Name, const float _XVal, const float _YVal)
{
	if (!Id)
	{
		return;
	}

	if (!Bind())
	{
		return;
	}

	DriverClearErrors();
	Driver->Uniform2f(_Name, _XVal, _YVal);
	DriverClearErrors();
}

void BFW::Graphics::Program::Uniform3f(const BFW_CHAR_TYPE_A* _Name, const float _XVal, const float _YVal, const float _ZVal)
{
	if (!Id)
	{
		return;
	}

	if (!Bind())
	{
		return;
	}

	DriverClearErrors();
	Driver->Uniform3f(_Name, _XVal, _YVal, _ZVal);
	DriverClearErrors();
}

void BFW::Graphics::Program::Uniform4f(const BFW_CHAR_TYPE_A* _Name, const float _XVal, const float _YVal, const float _ZVal, const float _WVal)
{
	if (!Id)
	{
		return;
	}

	if (!Bind())
	{
		return;
	}

	DriverClearErrors();
	Driver->Uniform4f(_Name, _XVal, _YVal, _ZVal, _WVal);
	DriverClearErrors();
}

void BFW::Graphics::Program::Uniform1i(const BFW_CHAR_TYPE_A* _Name, const int32_t _XVal)
{
	if (!Id)
	{
		return;
	}

	if (!Bind())
	{
		return;
	}

	DriverClearErrors();
	Driver->Uniform1i(_Name, _XVal);
	DriverClearErrors();
}

void BFW::Graphics::Program::Uniform2i(const BFW_CHAR_TYPE_A* _Name, const int32_t _XVal, const int32_t _YVal)
{
	if (!Id)
	{
		return;
	}

	if (!Bind())
	{
		return;
	}

	DriverClearErrors();
	Driver->Uniform2i(_Name, _XVal, _YVal);
	DriverClearErrors();
}

void BFW::Graphics::Program::Uniform3i(const BFW_CHAR_TYPE_A* _Name, const int32_t _XVal, const int32_t _YVal, const int32_t _ZVal)
{
	if (!Id)
	{
		return;
	}

	if (!Bind())
	{
		return;
	}

	DriverClearErrors();
	Driver->Uniform3i(_Name, _XVal, _YVal, _ZVal);
	DriverClearErrors();
}

void BFW::Graphics::Program::Uniform4i(const BFW_CHAR_TYPE_A* _Name, const int32_t _XVal, const int32_t _YVal, const int32_t _ZVal, const int32_t _WVal)
{
	if (!Id)
	{
		return;
	}

	if (!Bind())
	{
		return;
	}

	DriverClearErrors();
	Driver->Uniform4i(_Name, _XVal, _YVal, _ZVal, _WVal);
	DriverClearErrors();
}

void BFW::Graphics::Program::Uniform1ui(const BFW_CHAR_TYPE_A* _Name, const uint32_t _XVal)
{
	if (!Id)
	{
		return;
	}

	if (!Bind())
	{
		return;
	}

	DriverClearErrors();
	Driver->Uniform1ui(_Name, _XVal);
	DriverClearErrors();
}

void BFW::Graphics::Program::Uniform2ui(const BFW_CHAR_TYPE_A* _Name, const uint32_t _XVal, const uint32_t _YVal)
{
	if (!Id)
	{
		return;
	}

	if (!Bind())
	{
		return;
	}

	DriverClearErrors();
	Driver->Uniform2ui(_Name, _XVal, _YVal);
	DriverClearErrors();
}

void BFW::Graphics::Program::Uniform3ui(const BFW_CHAR_TYPE_A* _Name, const uint32_t _XVal, const uint32_t _YVal, const uint32_t _ZVal)
{
	if (!Id)
	{
		return;
	}

	if (!Bind())
	{
		return;
	}

	DriverClearErrors();
	Driver->Uniform3ui(_Name, _XVal, _YVal, _ZVal);
	DriverClearErrors();
}

void BFW::Graphics::Program::Uniform4ui(const BFW_CHAR_TYPE_A* _Name, const uint32_t _XVal, const uint32_t _YVal, const uint32_t _ZVal, const uint32_t _WVal)
{
	if (!Id)
	{
		return;
	}

	if (!Bind())
	{
		return;
	}

	DriverClearErrors();
	Driver->Uniform4ui(_Name, _XVal, _YVal, _ZVal, _WVal);
	DriverClearErrors();
}

void BFW::Graphics::Program::Uniform2m(const BFW_CHAR_TYPE_A* _Name, const float* _Data)
{
	if (!Id)
	{
		return;
	}

	if (!Bind())
	{
		return;
	}

	DriverClearErrors();
	Driver->Uniform2m(_Name, _Data);
	DriverClearErrors();
}

void BFW::Graphics::Program::Uniform3m(const BFW_CHAR_TYPE_A* _Name, const float* _Data)
{
	if (!Id)
	{
		return;
	}

	if (!Bind())
	{
		return;
	}

	DriverClearErrors();
	Driver->Uniform3m(_Name, _Data);
	DriverClearErrors();
}

void BFW::Graphics::Program::Uniform4m(const BFW_CHAR_TYPE_A* _Name, const float* _Data)
{
	if (!Id)
	{
		return;
	}

	if (!Bind())
	{
		return;
	}

	DriverClearErrors();
	Driver->Uniform4m(_Name, _Data);
	DriverClearErrors();
}

void BFW::Graphics::Program::Uniformui64(const BFW_CHAR_TYPE_A* _Name, const uint64_t _UInt64)
{
	if (!Id)
	{
		return;
	}

	if (!Bind())
	{
		return;
	}

	DriverClearErrors();
	Driver->Uniformui64(_Name, _UInt64);
	DriverClearErrors();
}

const bool BFW::Graphics::Program::Bind() const
{
	if (!Id)
	{
		Unbind();
		return false;
	}

	DriverClearErrors();
	Driver->BindProgram(Id);
	return !DriverHasErrors();
}

const bool BFW::Graphics::Program::CheckCreated() const
{
	return Id != 0;
}

BFW::Graphics::Program& BFW::Graphics::Program::operator= (Program&& _Other) noexcept
{
	if (this == &_Other)
	{
		return *this;
	}

	Destroy();

	Id = _Other.Id;

	_Other.Id = 0;

	return *this;
}

void BFW::Graphics::Program::Unbind()
{
	DriverClearErrors();
	Driver->BindProgram(0);
	DriverClearErrors();
}

#endif



#if defined BFW_WINDOWS_PLATFORM || defined BFW_LINUX_PLATFORM

BFW::Graphics::TextureSDR::TextureSDR() : Id(0), Handle(0)
{

}

BFW::Graphics::TextureSDR::TextureSDR(TextureSDR&& _Other) noexcept : Id(_Other.Id), Handle(_Other.Handle)
{
	_Other.Id = 0;
	_Other.Handle = 0;
}

BFW::Graphics::TextureSDR::~TextureSDR()
{
	if (Id)
	{
		BFW_MESSAGE_BOX(0, BFW_STRING_PREFIX("Error!"), BFW_STRING_PREFIX("GPU memory leak detected!"));
	}
}

const bool BFW::Graphics::TextureSDR::Create(const size_t _Width, const size_t _Height, const size_t _ChannelsCount, const uint8_t* _Data, const uint8_t _FilteringType, const uint8_t _MipFilteringType, const uint8_t _XWrappingType, const uint8_t _YWrappingType)
{
	static const Vector<uint32_t> _Formats = { GL_RED, GL_RG, GL_RGB, GL_RGBA };
	static const Vector<uint32_t> _FilteringTypes[] = { { GL_NEAREST_MIPMAP_NEAREST, GL_LINEAR_MIPMAP_NEAREST }, { GL_NEAREST_MIPMAP_LINEAR, GL_LINEAR_MIPMAP_LINEAR } };
	static const Vector<uint32_t> _MagFilteringTypes = { GL_NEAREST, GL_LINEAR };
	static const Vector<uint32_t> _WrappingTypes = { GL_CLAMP_TO_BORDER, GL_CLAMP_TO_EDGE, GL_REPEAT, GL_MIRRORED_REPEAT };

	Destroy();

	if (!_Width || !_Height || !_ChannelsCount || _ChannelsCount > 4 || _FilteringType > Rasterizer::_LinearFilteringType || _MipFilteringType > Rasterizer::_LinearFilteringType || _XWrappingType > Rasterizer::_MirrorWrappingType || _YWrappingType > Rasterizer::_MirrorWrappingType)
	{
		return false;
	}

	DriverClearErrors();
	glGenTextures(1, &Id);
	if (DriverHasErrors())
	{
		return false;
	}

	if (!Id)
	{
		return false;
	}

	if (!Bind())
	{
		Destroy();
		return false;
	}

	DriverClearErrors();
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, (int32_t)(_Width), (int32_t)(_Height), 0, _Formats[_ChannelsCount - 1], GL_UNSIGNED_BYTE, _Data);
	if (DriverHasErrors())
	{
		Destroy();
		return false;
	}

	DriverClearErrors();
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, _FilteringTypes[_MipFilteringType][_FilteringType]);
	if (DriverHasErrors())
	{
		Destroy();
		return false;
	}

	DriverClearErrors();
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, _MagFilteringTypes[_FilteringType]);
	if (DriverHasErrors())
	{
		Destroy();
		return false;
	}

	DriverClearErrors();
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, _WrappingTypes[_XWrappingType]);
	if (DriverHasErrors())
	{
		Destroy();
		return false;
	}

	DriverClearErrors();
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, _WrappingTypes[_YWrappingType]);
	if (DriverHasErrors())
	{
		Destroy();
		return false;
	}

	DriverClearErrors();
	glGenerateMipmap(GL_TEXTURE_2D);
	if (DriverHasErrors())
	{
		Destroy();
		return false;
	}

	DriverClearErrors();
	Handle = glGetTextureHandleARB(Id);
	if (DriverHasErrors())
	{
		Destroy();
		return false;
	}

	DriverClearErrors();
	glMakeTextureHandleResidentARB(Handle);
	if (DriverHasErrors())
	{
		Destroy();
		return false;
	}

	return true;
}

void BFW::Graphics::TextureSDR::Destroy()
{
	if (!Id)
	{
		return;
	}

	DriverClearErrors();
	if (Handle)
	{
		glMakeTextureHandleNonResidentARB(Handle);
	}
	DriverClearErrors();
	DriverClearErrors();
	glDeleteTextures(1, &Id);
	if (DriverHasErrors())
	{
		BFW_MESSAGE_BOX(0, BFW_STRING_PREFIX("Error!"), BFW_STRING_PREFIX("GPU memory leak detected!"));
	}
	Id = 0;
	Handle = 0;
}

const bool BFW::Graphics::TextureSDR::Data(const size_t _Level, const size_t _Width, const size_t _Height, const size_t _ChannelsCount, const uint8_t* _Data)
{
	static const Vector<uint32_t> _Formats = { GL_RED, GL_RG, GL_RGB, GL_RGBA };

	if (!Id || !_Width || !_Height || !_ChannelsCount || _ChannelsCount > 4 || !_Data)
	{
		return false;
	}

	if (!Bind())
	{
		return false;
	}

	DriverClearErrors();
	glTexImage2D(GL_TEXTURE_2D, (int32_t)(_Level), GL_RGBA8, (int32_t)(_Width), (int32_t)(_Height), 0, _Formats[_ChannelsCount - 1], GL_UNSIGNED_BYTE, _Data);
	return !DriverHasErrors();
}

const bool BFW::Graphics::TextureSDR::FilteringType(const uint8_t _FilteringType, const uint8_t _MipFilteringType)
{
	static const Vector<uint32_t> _FilteringTypes[] = { { GL_NEAREST_MIPMAP_NEAREST, GL_LINEAR_MIPMAP_NEAREST }, { GL_NEAREST_MIPMAP_LINEAR, GL_LINEAR_MIPMAP_LINEAR } };
	static const Vector<uint32_t> _MagFilteringTypes = { GL_NEAREST, GL_LINEAR };

	if (!Id || _FilteringType > Rasterizer::_LinearFilteringType || _MipFilteringType > Rasterizer::_LinearFilteringType)
	{
		return false;
	}

	if (!Bind())
	{
		return false;
	}

	DriverClearErrors();
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, _FilteringTypes[_MipFilteringType][_FilteringType]);
	if (DriverHasErrors())
	{
		return false;
	}

	DriverClearErrors();
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, _MagFilteringTypes[_FilteringType]);
	return !DriverHasErrors();
}

const bool BFW::Graphics::TextureSDR::WrappingTypes(const uint8_t _XWrappingType, const uint8_t _YWrappingType)
{
	static const Vector<uint32_t> _WrappingTypes = { GL_CLAMP_TO_BORDER, GL_CLAMP_TO_EDGE, GL_REPEAT, GL_MIRRORED_REPEAT };

	if (!Id || _XWrappingType > Rasterizer::_MirrorWrappingType || _YWrappingType > Rasterizer::_MirrorWrappingType)
	{
		return false;
	}

	if (!Bind())
	{
		return false;
	}

	DriverClearErrors();
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, _WrappingTypes[_XWrappingType]);
	if (DriverHasErrors())
	{
		return false;
	}

	DriverClearErrors();
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, _WrappingTypes[_YWrappingType]);
	return !DriverHasErrors();
}

const bool BFW::Graphics::TextureSDR::Bind() const
{
	if (!Id)
	{
		Unbind();
		return false;
	}

	if (Id == BoundTexture)
	{
		return true;
	}

	DriverClearErrors();
	glBindTexture(GL_TEXTURE_2D, Id);
	bool _Result = !DriverHasErrors();

	if (_Result)
	{
		BoundTexture = Id;
	}

	return _Result;
}

const bool BFW::Graphics::TextureSDR::CheckCreated() const
{
	return Id != 0;
}

const uint64_t BFW::Graphics::TextureSDR::GetHandle() const
{
	return Handle;
}

BFW::Graphics::TextureSDR& BFW::Graphics::TextureSDR::operator= (TextureSDR&& _Other) noexcept
{
	if (this == &_Other)
	{
		return *this;
	}

	Destroy();

	Id = _Other.Id;
	Handle = _Other.Handle;

	_Other.Id = 0;
	_Other.Handle = 0;

	return *this;
}

void BFW::Graphics::TextureSDR::Unbind()
{
	BoundTexture = 0;
	DriverClearErrors();
	glBindTexture(GL_TEXTURE_2D, 0);
	DriverClearErrors();
}

#endif

#ifdef BFW_ESP32_PLATFORM

BFW::Graphics::TextureSDR::TextureSDR() : Id(0), Handle(0)
{

}

BFW::Graphics::TextureSDR::TextureSDR(TextureSDR&& _Other) noexcept : Id(_Other.Id), Handle(_Other.Handle)
{
	_Other.Id = 0;
	_Other.Handle = 0;
}

BFW::Graphics::TextureSDR::~TextureSDR()
{
	if (Id)
	{
		BFW_MESSAGE_BOX(0, BFW_STRING_PREFIX("Error!"), BFW_STRING_PREFIX("GPU memory leak detected!"));
	}
}

const bool BFW::Graphics::TextureSDR::Create(const size_t _Width, const size_t _Height, const size_t _ChannelsCount, const uint8_t* _Data, const uint8_t _FilteringType, const uint8_t _MipFilteringType, const uint8_t _XWrappingType, const uint8_t _YWrappingType)
{
	Destroy();

	if (!_Width || !_Height || !_ChannelsCount || _ChannelsCount > 4 || _FilteringType > Rasterizer::_LinearFilteringType || _MipFilteringType > Rasterizer::_LinearFilteringType || _XWrappingType > Rasterizer::_MirrorWrappingType || _YWrappingType > Rasterizer::_MirrorWrappingType)
	{
		return false;
	}

	DriverClearErrors();
	Id = Driver->GenerateTextureSDR();
	if (DriverHasErrors())
	{
		return false;
	}

	if (!Id)
	{
		return false;
	}

	if (!Bind())
	{
		Destroy();
		return false;
	}

	DriverClearErrors();
	Driver->TextureSDRData(0, _Width, _Height, _ChannelsCount, _Data);
	if (DriverHasErrors())
	{
		Destroy();
		return false;
	}

	DriverClearErrors();
	Driver->TextureSDRFilteringTypes(_FilteringType, _FilteringType, _MipFilteringType);
	if (DriverHasErrors())
	{
		Destroy();
		return false;
	}

	DriverClearErrors();
	Driver->TextureSDRWrappingTypes(_XWrappingType, _YWrappingType);
	if (DriverHasErrors())
	{
		Destroy();
		return false;
	}

	Handle = GUID::Get();

	DriverClearErrors();
	Driver->SetTextureSDRGUID(Id, Handle);
	if (DriverHasErrors())
	{
		Destroy();
		return false;
	}

	return true;
}

void BFW::Graphics::TextureSDR::Destroy()
{
	if (!Id)
	{
		return;
	}

	GUID::Release(Handle);
	DriverClearErrors();
	Driver->DeleteTextureSDR(Id);
	if (DriverHasErrors())
	{
		BFW_MESSAGE_BOX(0, BFW_STRING_PREFIX("Error!"), BFW_STRING_PREFIX("GPU memory leak detected!"));
	}
	Id = 0;
	Handle = 0;
}

const bool BFW::Graphics::TextureSDR::Data(const size_t _Level, const size_t _Width, const size_t _Height, const size_t _ChannelsCount, const uint8_t* _Data)
{
	if (!Id || !_Width || !_Height || !_ChannelsCount || _ChannelsCount > 4 || !_Data)
	{
		return false;
	}

	if (!Bind())
	{
		return false;
	}

	DriverClearErrors();
	Driver->TextureSDRData(_Level, _Width, _Height, _ChannelsCount, _Data);
	return !DriverHasErrors();
}

const bool BFW::Graphics::TextureSDR::FilteringType(const uint8_t _FilteringType, const uint8_t _MipFilteringType)
{
	if (!Id || _FilteringType > Rasterizer::_LinearFilteringType || _MipFilteringType > Rasterizer::_LinearFilteringType)
	{
		return false;
	}

	if (!Bind())
	{
		return false;
	}

	DriverClearErrors();
	Driver->TextureSDRFilteringTypes(_FilteringType, _FilteringType, _MipFilteringType);
	return !DriverHasErrors();
}

const bool BFW::Graphics::TextureSDR::WrappingTypes(const uint8_t _XWrappingType, const uint8_t _YWrappingType)
{
	if (!Id || _XWrappingType > Rasterizer::_MirrorWrappingType || _YWrappingType > Rasterizer::_MirrorWrappingType)
	{
		return false;
	}

	if (!Bind())
	{
		return false;
	}

	DriverClearErrors();
	Driver->TextureSDRWrappingTypes(_XWrappingType, _YWrappingType);
	return !DriverHasErrors();
}

const bool BFW::Graphics::TextureSDR::Bind() const
{
	if (!Id)
	{
		Unbind();
		return false;
	}

	DriverClearErrors();
	Driver->BindTextureSDR(Id);
	return !DriverHasErrors();
}

const bool BFW::Graphics::TextureSDR::CheckCreated() const
{
	return Id != 0;
}

const uint64_t BFW::Graphics::TextureSDR::GetHandle() const
{
	return Handle;
}

BFW::Graphics::TextureSDR& BFW::Graphics::TextureSDR::operator= (TextureSDR&& _Other) noexcept
{
	if (this == &_Other)
	{
		return *this;
	}

	Destroy();

	Id = _Other.Id;
	Handle = _Other.Handle;

	_Other.Id = 0;
	_Other.Handle = 0;

	return *this;
}

void BFW::Graphics::TextureSDR::Unbind()
{
	DriverClearErrors();
	Driver->BindTextureSDR(0);
	DriverClearErrors();
}

#endif



#if defined BFW_WINDOWS_PLATFORM || defined BFW_LINUX_PLATFORM

BFW::Graphics::TextureHDR::TextureHDR() : Id(0), Handle(0)
{

}

BFW::Graphics::TextureHDR::TextureHDR(TextureHDR&& _Other) noexcept : Id(_Other.Id), Handle(_Other.Handle)
{
	_Other.Id = 0;
	_Other.Handle = 0;
}

BFW::Graphics::TextureHDR::~TextureHDR()
{
	if (Id)
	{
		BFW_MESSAGE_BOX(0, BFW_STRING_PREFIX("Error!"), BFW_STRING_PREFIX("GPU memory leak detected!"));
	}
}

const bool BFW::Graphics::TextureHDR::Create(const size_t _Width, const size_t _Height, const size_t _ChannelsCount, const float* _Data, const uint8_t _FilteringType, const uint8_t _MipFilteringType, const uint8_t _XWrappingType, const uint8_t _YWrappingType)
{
	static const Vector<uint32_t> _Formats = { GL_RED, GL_RG, GL_RGB, GL_RGBA };
	static const Vector<uint32_t> _FilteringTypes[] = { { GL_NEAREST_MIPMAP_NEAREST, GL_LINEAR_MIPMAP_NEAREST }, { GL_NEAREST_MIPMAP_LINEAR, GL_LINEAR_MIPMAP_LINEAR } };
	static const Vector<uint32_t> _MagFilteringTypes = { GL_NEAREST, GL_LINEAR };
	static const Vector<uint32_t> _WrappingTypes = { GL_CLAMP_TO_BORDER, GL_CLAMP_TO_EDGE, GL_REPEAT, GL_MIRRORED_REPEAT };

	Destroy();

	if (!_Width || !_Height || !_ChannelsCount || _ChannelsCount > 4 || _FilteringType > Rasterizer::_LinearFilteringType || _MipFilteringType > Rasterizer::_LinearFilteringType || _XWrappingType > Rasterizer::_MirrorWrappingType || _YWrappingType > Rasterizer::_MirrorWrappingType)
	{
		return false;
	}

	DriverClearErrors();
	glGenTextures(1, &Id);
	if (DriverHasErrors())
	{
		return false;
	}

	if (!Id)
	{
		return false;
	}

	if (!Bind())
	{
		Destroy();
		return false;
	}

	DriverClearErrors();
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA32F, (int32_t)(_Width), (int32_t)(_Height), 0, _Formats[_ChannelsCount - 1], GL_FLOAT, _Data);
	if (DriverHasErrors())
	{
		Destroy();
		return false;
	}

	DriverClearErrors();
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, _FilteringTypes[_MipFilteringType][_FilteringType]);
	if (DriverHasErrors())
	{
		Destroy();
		return false;
	}

	DriverClearErrors();
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, _MagFilteringTypes[_FilteringType]);
	if (DriverHasErrors())
	{
		Destroy();
		return false;
	}

	DriverClearErrors();
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, _WrappingTypes[_XWrappingType]);
	if (DriverHasErrors())
	{
		Destroy();
		return false;
	}

	DriverClearErrors();
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, _WrappingTypes[_YWrappingType]);
	if (DriverHasErrors())
	{
		Destroy();
		return false;
	}

	DriverClearErrors();
	glGenerateMipmap(GL_TEXTURE_2D);
	if (DriverHasErrors())
	{
		Destroy();
		return false;
	}

	DriverClearErrors();
	Handle = glGetTextureHandleARB(Id);
	if (DriverHasErrors())
	{
		Destroy();
		return false;
	}

	DriverClearErrors();
	glMakeTextureHandleResidentARB(Handle);
	if (DriverHasErrors())
	{
		Destroy();
		return false;
	}

	return true;
}

const bool BFW::Graphics::TextureHDR::CreateDepth(const size_t _Width, const size_t _Height, const float* _Data, const uint8_t _FilteringType, const uint8_t _MipFilteringType, const uint8_t _XWrappingType, const uint8_t _YWrappingType)
{
	static const Vector<uint32_t> _FilteringTypes[] = { { GL_NEAREST_MIPMAP_NEAREST, GL_LINEAR_MIPMAP_NEAREST }, { GL_NEAREST_MIPMAP_LINEAR, GL_LINEAR_MIPMAP_LINEAR } };
	static const Vector<uint32_t> _MagFilteringTypes = { GL_NEAREST, GL_LINEAR };
	static const Vector<uint32_t> _WrappingTypes = { GL_CLAMP_TO_BORDER, GL_CLAMP_TO_EDGE, GL_REPEAT, GL_MIRRORED_REPEAT };

	Destroy();

	if (!_Width || !_Height || _FilteringType > Rasterizer::_LinearFilteringType || _MipFilteringType > Rasterizer::_LinearFilteringType || _XWrappingType > Rasterizer::_MirrorWrappingType || _YWrappingType > Rasterizer::_MirrorWrappingType)
	{
		return false;
	}

	DriverClearErrors();
	glGenTextures(1, &Id);
	if (DriverHasErrors())
	{
		return false;
	}

	if (!Id)
	{
		return false;
	}

	if (!Bind())
	{
		Destroy();
		return false;
	}

	DriverClearErrors();
	glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT32F, (int32_t)(_Width), (int32_t)(_Height), 0, GL_DEPTH_COMPONENT, GL_FLOAT, _Data);
	if (DriverHasErrors())
	{
		Destroy();
		return false;
	}

	DriverClearErrors();
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, _FilteringTypes[_MipFilteringType][_FilteringType]);
	if (DriverHasErrors())
	{
		Destroy();
		return false;
	}

	DriverClearErrors();
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, _MagFilteringTypes[_FilteringType]);
	if (DriverHasErrors())
	{
		Destroy();
		return false;
	}

	DriverClearErrors();
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, _WrappingTypes[_XWrappingType]);
	if (DriverHasErrors())
	{
		Destroy();
		return false;
	}

	DriverClearErrors();
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, _WrappingTypes[_YWrappingType]);
	if (DriverHasErrors())
	{
		Destroy();
		return false;
	}

	DriverClearErrors();
	glGenerateMipmap(GL_TEXTURE_2D);
	if (DriverHasErrors())
	{
		Destroy();
		return false;
	}

	DriverClearErrors();
	Handle = glGetTextureHandleARB(Id);
	if (DriverHasErrors())
	{
		Destroy();
		return false;
	}

	DriverClearErrors();
	glMakeTextureHandleResidentARB(Handle);
	if (DriverHasErrors())
	{
		Destroy();
		return false;
	}

	return true;
}

void BFW::Graphics::TextureHDR::Destroy()
{
	if (!Id)
	{
		return;
	}

	DriverClearErrors();
	if (Handle)
	{
		glMakeTextureHandleNonResidentARB(Handle);
	}
	DriverClearErrors();
	DriverClearErrors();
	glDeleteTextures(1, &Id);
	if (DriverHasErrors())
	{
		BFW_MESSAGE_BOX(0, BFW_STRING_PREFIX("Error!"), BFW_STRING_PREFIX("GPU memory leak detected!"));
	}
	Id = 0;
	Handle = 0;
}

const bool BFW::Graphics::TextureHDR::Data(const size_t _Level, const size_t _Width, const size_t _Height, const size_t _ChannelsCount, const float* _Data)
{
	static const Vector<uint32_t> _Formats = { GL_RED, GL_RG, GL_RGB, GL_RGBA };

	if (!Id || !_Width || !_Height || !_ChannelsCount || _ChannelsCount > 4 || !_Data)
	{
		return false;
	}

	if (!Bind())
	{
		return false;
	}

	DriverClearErrors();
	glTexImage2D(GL_TEXTURE_2D, (int32_t)(_Level), GL_RGBA32F, (int32_t)(_Width), (int32_t)(_Height), 0, _Formats[_ChannelsCount - 1], GL_FLOAT, _Data);
	return !DriverHasErrors();
}

const bool BFW::Graphics::TextureHDR::DataDepth(const size_t _Level, const size_t _Width, const size_t _Height, const float* _Data)
{
	if (!Id || !_Width || !_Height || !_Data)
	{
		return false;
	}

	if (!Bind())
	{
		return false;
	}

	DriverClearErrors();
	glTexImage2D(GL_TEXTURE_2D, (int32_t)(_Level), GL_DEPTH_COMPONENT32F, (int32_t)(_Width), (int32_t)(_Height), 0, GL_DEPTH_COMPONENT, GL_FLOAT, _Data);
	return !DriverHasErrors();
}

const bool BFW::Graphics::TextureHDR::FilteringType(const uint8_t _FilteringType, const uint8_t _MipFilteringType)
{
	static const Vector<uint32_t> _FilteringTypes[] = { { GL_NEAREST_MIPMAP_NEAREST, GL_LINEAR_MIPMAP_NEAREST }, { GL_NEAREST_MIPMAP_LINEAR, GL_LINEAR_MIPMAP_LINEAR } };
	static const Vector<uint32_t> _MagFilteringTypes = { GL_NEAREST, GL_LINEAR };

	if (!Id || _FilteringType > Rasterizer::_LinearFilteringType || _MipFilteringType > Rasterizer::_LinearFilteringType)
	{
		return false;
	}

	if (!Bind())
	{
		return false;
	}

	DriverClearErrors();
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, _FilteringTypes[_MipFilteringType][_FilteringType]);
	if (DriverHasErrors())
	{
		return false;
	}

	DriverClearErrors();
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, _MagFilteringTypes[_FilteringType]);
	return !DriverHasErrors();
}

const bool BFW::Graphics::TextureHDR::WrappingTypes(const uint8_t _XWrappingType, const uint8_t _YWrappingType)
{
	static const Vector<uint32_t> _WrappingTypes = { GL_CLAMP_TO_BORDER, GL_CLAMP_TO_EDGE, GL_REPEAT, GL_MIRRORED_REPEAT };

	if (!Id || _XWrappingType > Rasterizer::_MirrorWrappingType || _YWrappingType > Rasterizer::_MirrorWrappingType)
	{
		return false;
	}

	if (!Bind())
	{
		return false;
	}

	DriverClearErrors();
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, _WrappingTypes[_XWrappingType]);
	if (DriverHasErrors())
	{
		return false;
	}

	DriverClearErrors();
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, _WrappingTypes[_YWrappingType]);
	return !DriverHasErrors();
}

const bool BFW::Graphics::TextureHDR::Bind() const
{
	if (!Id)
	{
		Unbind();
		return false;
	}

	if (Id == BoundTexture)
	{
		return true;
	}

	DriverClearErrors();
	glBindTexture(GL_TEXTURE_2D, Id);
	bool _Result = !DriverHasErrors();

	if (_Result)
	{
		BoundTexture = Id;
	}

	return _Result;
}

const bool BFW::Graphics::TextureHDR::CheckCreated() const
{
	return Id != 0;
}

const uint64_t BFW::Graphics::TextureHDR::GetHandle() const
{
	return Handle;
}

BFW::Graphics::TextureHDR& BFW::Graphics::TextureHDR::operator= (TextureHDR&& _Other) noexcept
{
	if (this == &_Other)
	{
		return *this;
	}

	Destroy();

	Id = _Other.Id;
	Handle = _Other.Handle;

	_Other.Id = 0;
	_Other.Handle = 0;

	return *this;
}

void BFW::Graphics::TextureHDR::Unbind()
{
	BoundTexture = 0;
	DriverClearErrors();
	glBindTexture(GL_TEXTURE_2D, 0);
	DriverClearErrors();
}

#endif

#ifdef BFW_ESP32_PLATFORM

BFW::Graphics::TextureHDR::TextureHDR() : Id(0), Handle(0)
{

}

BFW::Graphics::TextureHDR::TextureHDR(TextureHDR&& _Other) noexcept : Id(_Other.Id), Handle(_Other.Handle)
{
	_Other.Id = 0;
	_Other.Handle = 0;
}

BFW::Graphics::TextureHDR::~TextureHDR()
{
	if (Id)
	{
		BFW_MESSAGE_BOX(0, BFW_STRING_PREFIX("Error!"), BFW_STRING_PREFIX("GPU memory leak detected!"));
	}
}

const bool BFW::Graphics::TextureHDR::Create(const size_t _Width, const size_t _Height, const size_t _ChannelsCount, const float* _Data, const uint8_t _FilteringType, const uint8_t _MipFilteringType, const uint8_t _XWrappingType, const uint8_t _YWrappingType)
{
	Destroy();

	if (!_Width || !_Height || !_ChannelsCount || _ChannelsCount > 4 || _FilteringType > Rasterizer::_LinearFilteringType || _MipFilteringType > Rasterizer::_LinearFilteringType || _XWrappingType > Rasterizer::_MirrorWrappingType || _YWrappingType > Rasterizer::_MirrorWrappingType)
	{
		return false;
	}

	DriverClearErrors();
	Id = Driver->GenerateTextureHDR();
	if (DriverHasErrors())
	{
		return false;
	}

	if (!Id)
	{
		return false;
	}

	if (!Bind())
	{
		Destroy();
		return false;
	}

	DriverClearErrors();
	Driver->TextureHDRData(0, _Width, _Height, _ChannelsCount, _Data);
	if (DriverHasErrors())
	{
		Destroy();
		return false;
	}

	DriverClearErrors();
	Driver->TextureHDRFilteringTypes(_FilteringType, _FilteringType, _MipFilteringType);
	if (DriverHasErrors())
	{
		Destroy();
		return false;
	}

	DriverClearErrors();
	Driver->TextureHDRWrappingTypes(_XWrappingType, _YWrappingType);
	if (DriverHasErrors())
	{
		Destroy();
		return false;
	}

	Handle = GUID::Get();

	DriverClearErrors();
	Driver->SetTextureHDRGUID(Id, Handle);
	if (DriverHasErrors())
	{
		Destroy();
		return false;
	}

	return true;
}

const bool BFW::Graphics::TextureHDR::CreateDepth(const size_t _Width, const size_t _Height, const float* _Data, const uint8_t _FilteringType, const uint8_t _MipFilteringType, const uint8_t _XWrappingType, const uint8_t _YWrappingType)
{
	Destroy();

	if (!_Width || !_Height || _FilteringType > Rasterizer::_LinearFilteringType || _MipFilteringType > Rasterizer::_LinearFilteringType || _XWrappingType > Rasterizer::_MirrorWrappingType || _YWrappingType > Rasterizer::_MirrorWrappingType)
	{
		return false;
	}

	DriverClearErrors();
	Id = Driver->GenerateTextureHDR();
	if (DriverHasErrors())
	{
		return false;
	}

	if (!Id)
	{
		return false;
	}

	if (!Bind())
	{
		Destroy();
		return false;
	}

	DriverClearErrors();
	Driver->TextureHDRData(0, _Width, _Height, 1, _Data);
	if (DriverHasErrors())
	{
		Destroy();
		return false;
	}

	DriverClearErrors();
	Driver->TextureHDRFilteringTypes(_FilteringType, _FilteringType, _MipFilteringType);
	if (DriverHasErrors())
	{
		Destroy();
		return false;
	}

	DriverClearErrors();
	Driver->TextureHDRWrappingTypes(_XWrappingType, _YWrappingType);
	if (DriverHasErrors())
	{
		Destroy();
		return false;
	}

	Handle = GUID::Get();

	DriverClearErrors();
	Driver->SetTextureHDRGUID(Id, Handle);
	if (DriverHasErrors())
	{
		Destroy();
		return false;
	}

	return true;
}

void BFW::Graphics::TextureHDR::Destroy()
{
	if (!Id)
	{
		return;
	}

	GUID::Release(Handle);
	DriverClearErrors();
	Driver->DeleteTextureHDR(Id);
	if (DriverHasErrors())
	{
		BFW_MESSAGE_BOX(0, BFW_STRING_PREFIX("Error!"), BFW_STRING_PREFIX("GPU memory leak detected!"));
	}
	Id = 0;
	Handle = 0;
}

const bool BFW::Graphics::TextureHDR::Data(const size_t _Level, const size_t _Width, const size_t _Height, const size_t _ChannelsCount, const float* _Data)
{
	if (!Id || !_Width || !_Height || !_ChannelsCount || _ChannelsCount > 4 || !_Data)
	{
		return false;
	}

	if (!Bind())
	{
		return false;
	}

	DriverClearErrors();
	Driver->TextureHDRData(_Level, _Width, _Height, _ChannelsCount, _Data);
	return !DriverHasErrors();
}

const bool BFW::Graphics::TextureHDR::DataDepth(const size_t _Level, const size_t _Width, const size_t _Height, const float* _Data)
{
	if (!Id || !_Width || !_Height || !_Data)
	{
		return false;
	}

	if (!Bind())
	{
		return false;
	}

	DriverClearErrors();
	Driver->TextureHDRData(_Level, _Width, _Height, 1, _Data);
	return !DriverHasErrors();
}

const bool BFW::Graphics::TextureHDR::FilteringType(const uint8_t _FilteringType, const uint8_t _MipFilteringType)
{
	if (!Id || _FilteringType > Rasterizer::_LinearFilteringType || _MipFilteringType > Rasterizer::_LinearFilteringType)
	{
		return false;
	}

	if (!Bind())
	{
		return false;
	}

	DriverClearErrors();
	Driver->TextureHDRFilteringTypes(_FilteringType, _FilteringType, _MipFilteringType);
	return !DriverHasErrors();
}

const bool BFW::Graphics::TextureHDR::WrappingTypes(const uint8_t _XWrappingType, const uint8_t _YWrappingType)
{
	if (!Id || _XWrappingType > Rasterizer::_MirrorWrappingType || _YWrappingType > Rasterizer::_MirrorWrappingType)
	{
		return false;
	}

	if (!Bind())
	{
		return false;
	}

	DriverClearErrors();
	Driver->TextureHDRWrappingTypes(_XWrappingType, _YWrappingType);
	return !DriverHasErrors();
}

const bool BFW::Graphics::TextureHDR::Bind() const
{
	if (!Id)
	{
		Unbind();
		return false;
	}

	DriverClearErrors();
	Driver->BindTextureHDR(Id);
	return !DriverHasErrors();
}

const bool BFW::Graphics::TextureHDR::CheckCreated() const
{
	return Id != 0;
}

const uint64_t BFW::Graphics::TextureHDR::GetHandle() const
{
	return Handle;
}

BFW::Graphics::TextureHDR& BFW::Graphics::TextureHDR::operator= (TextureHDR&& _Other) noexcept
{
	if (this == &_Other)
	{
		return *this;
	}

	Destroy();

	Id = _Other.Id;
	Handle = _Other.Handle;

	_Other.Id = 0;
	_Other.Handle = 0;

	return *this;
}

void BFW::Graphics::TextureHDR::Unbind()
{
	DriverClearErrors();
	Driver->BindTextureHDR(0);
	DriverClearErrors();
}

#endif



#if defined BFW_WINDOWS_PLATFORM || defined BFW_LINUX_PLATFORM

BFW::Graphics::CubeTextureSDR::CubeTextureSDR() : Id(0), Handle(0)
{

}

BFW::Graphics::CubeTextureSDR::CubeTextureSDR(CubeTextureSDR&& _Other) noexcept : Id(_Other.Id), Handle(_Other.Handle)
{
	_Other.Id = 0;
	_Other.Handle = 0;
}

BFW::Graphics::CubeTextureSDR::~CubeTextureSDR()
{
	if (Id)
	{
		BFW_MESSAGE_BOX(0, BFW_STRING_PREFIX("Error!"), BFW_STRING_PREFIX("GPU memory leak detected!"));
	}
}

const bool BFW::Graphics::CubeTextureSDR::Create(const size_t _Width, const size_t _Height, const size_t _ChannelsCount, const uint8_t _FilteringType, const uint8_t _MipFilteringType)
{
	static const Vector<uint32_t> _Formats = { GL_RED, GL_RG, GL_RGB, GL_RGBA };
	static const Vector<uint32_t> _FilteringTypes[] = { { GL_NEAREST_MIPMAP_NEAREST, GL_LINEAR_MIPMAP_NEAREST },{ GL_NEAREST_MIPMAP_LINEAR, GL_LINEAR_MIPMAP_LINEAR } };
	static const Vector<uint32_t> _MagFilteringTypes = { GL_NEAREST, GL_LINEAR };
	static const Vector<uint32_t> _WrappingTypes = { GL_CLAMP_TO_BORDER, GL_CLAMP_TO_EDGE, GL_REPEAT, GL_MIRRORED_REPEAT };
	static const Vector<uint32_t> _Faces = { GL_TEXTURE_CUBE_MAP_POSITIVE_X, GL_TEXTURE_CUBE_MAP_NEGATIVE_X, GL_TEXTURE_CUBE_MAP_POSITIVE_Y, GL_TEXTURE_CUBE_MAP_NEGATIVE_Y, GL_TEXTURE_CUBE_MAP_POSITIVE_Z, GL_TEXTURE_CUBE_MAP_NEGATIVE_Z };

	Destroy();

	if (!_Width || !_Height || !_ChannelsCount || _ChannelsCount > 4 || _FilteringType > Rasterizer::_LinearFilteringType || _MipFilteringType > Rasterizer::_LinearFilteringType)
	{
		return false;
	}

	DriverClearErrors();
	glGenTextures(1, &Id);
	if (DriverHasErrors())
	{
		return false;
	}

	if (!Id)
	{
		return false;
	}

	if (!Bind())
	{
		Destroy();
		return false;
	}

	for (size_t _Face = 0; _Face < 6; _Face++)
	{
		DriverClearErrors();
		glTexImage2D(_Faces[_Face], 0, GL_RGBA8, (int32_t)(_Width), (int32_t)(_Height), 0, _Formats[_ChannelsCount - 1], GL_UNSIGNED_BYTE, nullptr);
		if (DriverHasErrors())
		{
			Destroy();
			return false;
		}
	}

	DriverClearErrors();
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, _FilteringTypes[_MipFilteringType][_FilteringType]);
	if (DriverHasErrors())
	{
		Destroy();
		return false;
	}

	DriverClearErrors();
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, _MagFilteringTypes[_FilteringType]);
	if (DriverHasErrors())
	{
		Destroy();
		return false;
	}

	DriverClearErrors();
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, _WrappingTypes[Rasterizer::_ClampWrappingType]);
	if (DriverHasErrors())
	{
		Destroy();
		return false;
	}

	DriverClearErrors();
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, _WrappingTypes[Rasterizer::_ClampWrappingType]);
	if (DriverHasErrors())
	{
		Destroy();
		return false;
	}

	DriverClearErrors();
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, _WrappingTypes[Rasterizer::_ClampWrappingType]);
	if (DriverHasErrors())
	{
		Destroy();
		return false;
	}

	DriverClearErrors();
	glGenerateMipmap(GL_TEXTURE_CUBE_MAP);
	if (DriverHasErrors())
	{
		Destroy();
		return false;
	}

	DriverClearErrors();
	Handle = glGetTextureHandleARB(Id);
	if (DriverHasErrors())
	{
		Destroy();
		return false;
	}

	DriverClearErrors();
	glMakeTextureHandleResidentARB(Handle);
	if (DriverHasErrors())
	{
		Destroy();
		return false;
	}

	return true;
}

void BFW::Graphics::CubeTextureSDR::Destroy()
{
	if (!Id)
	{
		return;
	}

	DriverClearErrors();
	if (Handle)
	{
		glMakeTextureHandleNonResidentARB(Handle);
	}
	DriverClearErrors();
	DriverClearErrors();
	glDeleteTextures(1, &Id);
	if (DriverHasErrors())
	{
		BFW_MESSAGE_BOX(0, BFW_STRING_PREFIX("Error!"), BFW_STRING_PREFIX("GPU memory leak detected!"));
	}
	Id = 0;
	Handle = 0;
}

const bool BFW::Graphics::CubeTextureSDR::Data(const size_t _Face, const size_t _Level, const size_t _Width, const size_t _Height, const size_t _ChannelsCount, const uint8_t* _Data)
{
	static const Vector<uint32_t> _Formats = { GL_RED, GL_RG, GL_RGB, GL_RGBA };
	static const Vector<uint32_t> _Faces = { GL_TEXTURE_CUBE_MAP_POSITIVE_X, GL_TEXTURE_CUBE_MAP_NEGATIVE_X, GL_TEXTURE_CUBE_MAP_POSITIVE_Y, GL_TEXTURE_CUBE_MAP_NEGATIVE_Y, GL_TEXTURE_CUBE_MAP_POSITIVE_Z, GL_TEXTURE_CUBE_MAP_NEGATIVE_Z };

	if (!Id || _Face > Rasterizer::_FrontCubeMapFace || !_Width || !_Height || !_ChannelsCount || _ChannelsCount > 4 || !_Data)
	{
		return false;
	}

	if (!Bind())
	{
		return false;
	}

	DriverClearErrors();
	glTexImage2D(_Faces[_Face], (int32_t)(_Level), GL_RGBA8, (int32_t)(_Width), (int32_t)(_Height), 0, _Formats[_ChannelsCount - 1], GL_UNSIGNED_BYTE, _Data);
	return !DriverHasErrors();
}

const bool BFW::Graphics::CubeTextureSDR::FilteringType(const uint8_t _FilteringType, const uint8_t _MipFilteringType)
{
	static const Vector<uint32_t> _FilteringTypes[] = { { GL_NEAREST_MIPMAP_NEAREST, GL_LINEAR_MIPMAP_NEAREST },{ GL_NEAREST_MIPMAP_LINEAR, GL_LINEAR_MIPMAP_LINEAR } };
	static const Vector<uint32_t> _MagFilteringTypes = { GL_NEAREST, GL_LINEAR };

	if (!Id || _FilteringType > Rasterizer::_LinearFilteringType || _MipFilteringType > Rasterizer::_LinearFilteringType)
	{
		return false;
	}

	if (!Bind())
	{
		return false;
	}

	DriverClearErrors();
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, _FilteringTypes[_MipFilteringType][_FilteringType]);
	if (DriverHasErrors())
	{
		return false;
	}

	DriverClearErrors();
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, _MagFilteringTypes[_FilteringType]);
	return !DriverHasErrors();
}

const bool BFW::Graphics::CubeTextureSDR::Bind() const
{
	if (!Id)
	{
		Unbind();
		return false;
	}

	if (Id == BoundCubeTexture)
	{
		return true;
	}

	DriverClearErrors();
	glBindTexture(GL_TEXTURE_CUBE_MAP, Id);
	bool _Result = !DriverHasErrors();

	if (_Result)
	{
		BoundCubeTexture = Id;
	}

	return _Result;
}

const bool BFW::Graphics::CubeTextureSDR::CheckCreated() const
{
	return Id != 0;
}

const uint64_t BFW::Graphics::CubeTextureSDR::GetHandle() const
{
	return Handle;
}

BFW::Graphics::CubeTextureSDR& BFW::Graphics::CubeTextureSDR::operator= (CubeTextureSDR&& _Other) noexcept
{
	if (this == &_Other)
	{
		return *this;
	}

	Destroy();

	Id = _Other.Id;
	Handle = _Other.Handle;

	_Other.Id = 0;
	_Other.Handle = 0;

	return *this;
}

void BFW::Graphics::CubeTextureSDR::Unbind()
{
	BoundCubeTexture = 0;
	DriverClearErrors();
	glBindTexture(GL_TEXTURE_CUBE_MAP, 0);
	DriverClearErrors();
}

#endif

#ifdef BFW_ESP32_PLATFORM

BFW::Graphics::CubeTextureSDR::CubeTextureSDR() : Id(0), Handle(0)
{

}

BFW::Graphics::CubeTextureSDR::CubeTextureSDR(CubeTextureSDR&& _Other) noexcept : Id(_Other.Id), Handle(_Other.Handle)
{
	_Other.Id = 0;
	_Other.Handle = 0;
}

BFW::Graphics::CubeTextureSDR::~CubeTextureSDR()
{
	if (Id)
	{
		BFW_MESSAGE_BOX(0, BFW_STRING_PREFIX("Error!"), BFW_STRING_PREFIX("GPU memory leak detected!"));
	}
}

const bool BFW::Graphics::CubeTextureSDR::Create(const size_t _Width, const size_t _Height, const size_t _ChannelsCount, const uint8_t _FilteringType, const uint8_t _MipFilteringType)
{
	Destroy();

	if (!_Width || !_Height || !_ChannelsCount || _ChannelsCount > 4 || _FilteringType > Rasterizer::_LinearFilteringType || _MipFilteringType > Rasterizer::_LinearFilteringType)
	{
		return false;
	}

	DriverClearErrors();
	Id = Driver->GenerateCubeTextureSDR();
	if (DriverHasErrors())
	{
		return false;
	}

	if (!Id)
	{
		return false;
	}

	if (!Bind())
	{
		Destroy();
		return false;
	}

	for (size_t _Face = 0; _Face < 6; _Face++)
	{
		DriverClearErrors();
		Driver->CubeTextureSDRData(_Face, 0, _Width, _Height, _ChannelsCount, nullptr);
		if (DriverHasErrors())
		{
			Destroy();
			return false;
		}
	}

	DriverClearErrors();
	Driver->CubeTextureSDRFilteringTypes(_FilteringType, _FilteringType, _MipFilteringType);
	if (DriverHasErrors())
	{
		Destroy();
		return false;
	}

	Handle = GUID::Get();

	DriverClearErrors();
	Driver->SetCubeTextureSDRGUID(Id, Handle);
	if (DriverHasErrors())
	{
		Destroy();
		return false;
	}

	return true;
}

void BFW::Graphics::CubeTextureSDR::Destroy()
{
	if (!Id)
	{
		return;
	}

	GUID::Release(Handle);
	DriverClearErrors();
	Driver->DeleteCubeTextureSDR(Id);
	if (DriverHasErrors())
	{
		BFW_MESSAGE_BOX(0, BFW_STRING_PREFIX("Error!"), BFW_STRING_PREFIX("GPU memory leak detected!"));
	}
	Id = 0;
	Handle = 0;
}

const bool BFW::Graphics::CubeTextureSDR::Data(const size_t _Face, const size_t _Level, const size_t _Width, const size_t _Height, const size_t _ChannelsCount, const uint8_t* _Data)
{
	if (!Id || _Face > Rasterizer::_BackCubeMapFace || !_Width || !_Height || !_ChannelsCount || _ChannelsCount > 4 || !_Data)
	{
		return false;
	}

	if (!Bind())
	{
		return false;
	}

	DriverClearErrors();
	Driver->CubeTextureSDRData(_Face, _Level, _Width, _Height, _ChannelsCount, _Data);
	return !DriverHasErrors();
}

const bool BFW::Graphics::CubeTextureSDR::FilteringType(const uint8_t _FilteringType, const uint8_t _MipFilteringType)
{
	if (!Id || _FilteringType > Rasterizer::_LinearFilteringType || _MipFilteringType > Rasterizer::_LinearFilteringType)
	{
		return false;
	}

	if (!Bind())
	{
		return false;
	}

	DriverClearErrors();
	Driver->CubeTextureSDRFilteringTypes(_FilteringType, _FilteringType, _MipFilteringType);
	return !DriverHasErrors();
}

const bool BFW::Graphics::CubeTextureSDR::Bind() const
{
	if (!Id)
	{
		Unbind();
		return false;
	}

	DriverClearErrors();
	Driver->BindCubeTextureSDR(Id);
	return !DriverHasErrors();
}

const bool BFW::Graphics::CubeTextureSDR::CheckCreated() const
{
	return Id != 0;
}

const uint64_t BFW::Graphics::CubeTextureSDR::GetHandle() const
{
	return Handle;
}

BFW::Graphics::CubeTextureSDR& BFW::Graphics::CubeTextureSDR::operator= (CubeTextureSDR&& _Other) noexcept
{
	if (this == &_Other)
	{
		return *this;
	}

	Destroy();

	Id = _Other.Id;
	Handle = _Other.Handle;

	_Other.Id = 0;
	_Other.Handle = 0;

	return *this;
}

void BFW::Graphics::CubeTextureSDR::Unbind()
{
	DriverClearErrors();
	Driver->BindCubeTextureSDR(0);
	DriverClearErrors();
}

#endif



#if defined BFW_WINDOWS_PLATFORM || defined BFW_LINUX_PLATFORM

BFW::Graphics::CubeTextureHDR::CubeTextureHDR() : Id(0), Handle(0)
{

}

BFW::Graphics::CubeTextureHDR::CubeTextureHDR(CubeTextureHDR&& _Other) noexcept : Id(_Other.Id), Handle(_Other.Handle)
{
	_Other.Id = 0;
	_Other.Handle = 0;
}

BFW::Graphics::CubeTextureHDR::~CubeTextureHDR()
{
	if (Id)
	{
		BFW_MESSAGE_BOX(0, BFW_STRING_PREFIX("Error!"), BFW_STRING_PREFIX("GPU memory leak detected!"));
	}
}

const bool BFW::Graphics::CubeTextureHDR::Create(const size_t _Width, const size_t _Height, const size_t _ChannelsCount, const uint8_t _FilteringType, const uint8_t _MipFilteringType)
{
	static const Vector<uint32_t> _Formats = { GL_RED, GL_RG, GL_RGB, GL_RGBA };
	static const Vector<uint32_t> _FilteringTypes[] = { { GL_NEAREST_MIPMAP_NEAREST, GL_LINEAR_MIPMAP_NEAREST },{ GL_NEAREST_MIPMAP_LINEAR, GL_LINEAR_MIPMAP_LINEAR } };
	static const Vector<uint32_t> _MagFilteringTypes = { GL_NEAREST, GL_LINEAR };
	static const Vector<uint32_t> _WrappingTypes = { GL_CLAMP_TO_BORDER, GL_CLAMP_TO_EDGE, GL_REPEAT, GL_MIRRORED_REPEAT };
	static const Vector<uint32_t> _Faces = { GL_TEXTURE_CUBE_MAP_POSITIVE_X, GL_TEXTURE_CUBE_MAP_NEGATIVE_X, GL_TEXTURE_CUBE_MAP_POSITIVE_Y, GL_TEXTURE_CUBE_MAP_NEGATIVE_Y, GL_TEXTURE_CUBE_MAP_POSITIVE_Z, GL_TEXTURE_CUBE_MAP_NEGATIVE_Z };

	Destroy();

	if (!_Width || !_Height || !_ChannelsCount || _ChannelsCount > 4 || _FilteringType > Rasterizer::_LinearFilteringType || _MipFilteringType > Rasterizer::_LinearFilteringType)
	{
		return false;
	}

	DriverClearErrors();
	glGenTextures(1, &Id);
	if (DriverHasErrors())
	{
		return false;
	}

	if (!Id)
	{
		return false;
	}

	if (!Bind())
	{
		Destroy();
		return false;
	}

	for (size_t _Face = 0; _Face < 6; _Face++)
	{
		DriverClearErrors();
		glTexImage2D(_Faces[_Face], 0, GL_RGBA32F, (int32_t)(_Width), (int32_t)(_Height), 0, _Formats[_ChannelsCount - 1], GL_FLOAT, nullptr);
		if (DriverHasErrors())
		{
			Destroy();
			return false;
		}
	}

	DriverClearErrors();
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, _FilteringTypes[_MipFilteringType][_FilteringType]);
	if (DriverHasErrors())
	{
		Destroy();
		return false;
	}

	DriverClearErrors();
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, _MagFilteringTypes[_FilteringType]);
	if (DriverHasErrors())
	{
		Destroy();
		return false;
	}

	DriverClearErrors();
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, _WrappingTypes[Rasterizer::_ClampWrappingType]);
	if (DriverHasErrors())
	{
		Destroy();
		return false;
	}

	DriverClearErrors();
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, _WrappingTypes[Rasterizer::_ClampWrappingType]);
	if (DriverHasErrors())
	{
		Destroy();
		return false;
	}

	DriverClearErrors();
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, _WrappingTypes[Rasterizer::_ClampWrappingType]);
	if (DriverHasErrors())
	{
		Destroy();
		return false;
	}

	DriverClearErrors();
	glGenerateMipmap(GL_TEXTURE_CUBE_MAP);
	if (DriverHasErrors())
	{
		Destroy();
		return false;
	}

	DriverClearErrors();
	Handle = glGetTextureHandleARB(Id);
	if (DriverHasErrors())
	{
		Destroy();
		return false;
	}

	DriverClearErrors();
	glMakeTextureHandleResidentARB(Handle);
	if (DriverHasErrors())
	{
		Destroy();
		return false;
	}

	return true;
}

const bool BFW::Graphics::CubeTextureHDR::CreateDepth(const size_t _Width, const size_t _Height, const uint8_t _FilteringType, const uint8_t _MipFilteringType)
{
	static const Vector<uint32_t> _FilteringTypes[] = { { GL_NEAREST_MIPMAP_NEAREST, GL_LINEAR_MIPMAP_NEAREST },{ GL_NEAREST_MIPMAP_LINEAR, GL_LINEAR_MIPMAP_LINEAR } };
	static const Vector<uint32_t> _MagFilteringTypes = { GL_NEAREST, GL_LINEAR };
	static const Vector<uint32_t> _WrappingTypes = { GL_CLAMP_TO_BORDER, GL_CLAMP_TO_EDGE, GL_REPEAT, GL_MIRRORED_REPEAT };
	static const Vector<uint32_t> _Faces = { GL_TEXTURE_CUBE_MAP_POSITIVE_X, GL_TEXTURE_CUBE_MAP_NEGATIVE_X, GL_TEXTURE_CUBE_MAP_POSITIVE_Y, GL_TEXTURE_CUBE_MAP_NEGATIVE_Y, GL_TEXTURE_CUBE_MAP_POSITIVE_Z, GL_TEXTURE_CUBE_MAP_NEGATIVE_Z };

	Destroy();

	if (!_Width || !_Height || _FilteringType > Rasterizer::_LinearFilteringType || _MipFilteringType > Rasterizer::_LinearFilteringType)
	{
		return false;
	}

	DriverClearErrors();
	glGenTextures(1, &Id);
	if (DriverHasErrors())
	{
		return false;
	}

	if (!Id)
	{
		return false;
	}

	if (!Bind())
	{
		Destroy();
		return false;
	}

	for (size_t _Face = 0; _Face < 6; _Face++)
	{
		DriverClearErrors();
		glTexImage2D(_Faces[_Face], 0, GL_DEPTH_COMPONENT32F, (int32_t)(_Width), (int32_t)(_Height), 0, GL_DEPTH_COMPONENT, GL_FLOAT, nullptr);
		if (DriverHasErrors())
		{
			Destroy();
			return false;
		}
	}

	DriverClearErrors();
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, _FilteringTypes[_MipFilteringType][_FilteringType]);
	if (DriverHasErrors())
	{
		Destroy();
		return false;
	}

	DriverClearErrors();
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, _MagFilteringTypes[_FilteringType]);
	if (DriverHasErrors())
	{
		Destroy();
		return false;
	}

	DriverClearErrors();
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, _WrappingTypes[Rasterizer::_ClampWrappingType]);
	if (DriverHasErrors())
	{
		Destroy();
		return false;
	}

	DriverClearErrors();
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, _WrappingTypes[Rasterizer::_ClampWrappingType]);
	if (DriverHasErrors())
	{
		Destroy();
		return false;
	}

	DriverClearErrors();
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, _WrappingTypes[Rasterizer::_ClampWrappingType]);
	if (DriverHasErrors())
	{
		Destroy();
		return false;
	}

	DriverClearErrors();
	glGenerateMipmap(GL_TEXTURE_CUBE_MAP);
	if (DriverHasErrors())
	{
		Destroy();
		return false;
	}

	DriverClearErrors();
	Handle = glGetTextureHandleARB(Id);
	if (DriverHasErrors())
	{
		Destroy();
		return false;
	}

	DriverClearErrors();
	glMakeTextureHandleResidentARB(Handle);
	if (DriverHasErrors())
	{
		Destroy();
		return false;
	}

	return true;
}

void BFW::Graphics::CubeTextureHDR::Destroy()
{
	if (!Id)
	{
		return;
	}

	DriverClearErrors();
	if (Handle)
	{
		glMakeTextureHandleNonResidentARB(Handle);
	}
	DriverClearErrors();
	DriverClearErrors();
	glDeleteTextures(1, &Id);
	if (DriverHasErrors())
	{
		BFW_MESSAGE_BOX(0, BFW_STRING_PREFIX("Error!"), BFW_STRING_PREFIX("GPU memory leak detected!"));
	}
	Id = 0;
	Handle = 0;
}

const bool BFW::Graphics::CubeTextureHDR::Data(const size_t _Face, const size_t _Level, const size_t _Width, const size_t _Height, const size_t _ChannelsCount, const float* _Data)
{
	static const Vector<uint32_t> _Formats = { GL_RED, GL_RG, GL_RGB, GL_RGBA };
	static const Vector<uint32_t> _Faces = { GL_TEXTURE_CUBE_MAP_POSITIVE_X, GL_TEXTURE_CUBE_MAP_NEGATIVE_X, GL_TEXTURE_CUBE_MAP_POSITIVE_Y, GL_TEXTURE_CUBE_MAP_NEGATIVE_Y, GL_TEXTURE_CUBE_MAP_POSITIVE_Z, GL_TEXTURE_CUBE_MAP_NEGATIVE_Z };

	if (!Id || _Face > Rasterizer::_FrontCubeMapFace || !_Width || !_Height || !_ChannelsCount || _ChannelsCount > 4 || !_Data)
	{
		return false;
	}

	if (!Bind())
	{
		return false;
	}

	DriverClearErrors();
	glTexImage2D(_Faces[_Face], (int32_t)(_Level), GL_RGBA32F, (int32_t)(_Width), (int32_t)(_Height), 0, _Formats[_ChannelsCount - 1], GL_FLOAT, _Data);
	return !DriverHasErrors();
}

const bool BFW::Graphics::CubeTextureHDR::DataDepth(const size_t _Face, const size_t _Level, const size_t _Width, const size_t _Height, const float* _Data)
{
	static const Vector<uint32_t> _Faces = { GL_TEXTURE_CUBE_MAP_POSITIVE_X, GL_TEXTURE_CUBE_MAP_NEGATIVE_X, GL_TEXTURE_CUBE_MAP_POSITIVE_Y, GL_TEXTURE_CUBE_MAP_NEGATIVE_Y, GL_TEXTURE_CUBE_MAP_POSITIVE_Z, GL_TEXTURE_CUBE_MAP_NEGATIVE_Z };

	if (!Id || _Face > Rasterizer::_FrontCubeMapFace || !_Width || !_Height || !_Data)
	{
		return false;
	}

	if (!Bind())
	{
		return false;
	}

	DriverClearErrors();
	glTexImage2D(_Faces[_Face], (int32_t)(_Level), GL_DEPTH_COMPONENT32F, (int32_t)(_Width), (int32_t)(_Height), 0, GL_DEPTH_COMPONENT, GL_FLOAT, _Data);
	return !DriverHasErrors();
}

const bool BFW::Graphics::CubeTextureHDR::FilteringType(const uint8_t _FilteringType, const uint8_t _MipFilteringType)
{
	static const Vector<uint32_t> _FilteringTypes[] = { { GL_NEAREST_MIPMAP_NEAREST, GL_LINEAR_MIPMAP_NEAREST },{ GL_NEAREST_MIPMAP_LINEAR, GL_LINEAR_MIPMAP_LINEAR } };
	static const Vector<uint32_t> _MagFilteringTypes = { GL_NEAREST, GL_LINEAR };

	if (!Id || _FilteringType > Rasterizer::_LinearFilteringType || _MipFilteringType > Rasterizer::_LinearFilteringType)
	{
		return false;
	}

	if (!Bind())
	{
		return false;
	}

	DriverClearErrors();
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, _FilteringTypes[_MipFilteringType][_FilteringType]);
	if (DriverHasErrors())
	{
		return false;
	}

	DriverClearErrors();
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, _MagFilteringTypes[_FilteringType]);
	return !DriverHasErrors();
}

const bool BFW::Graphics::CubeTextureHDR::Bind() const
{
	if (!Id)
	{
		Unbind();
		return false;
	}

	if (Id == BoundCubeTexture)
	{
		return true;
	}

	DriverClearErrors();
	glBindTexture(GL_TEXTURE_CUBE_MAP, Id);
	bool _Result = !DriverHasErrors();

	if (_Result)
	{
		BoundCubeTexture = Id;
	}

	return _Result;
}

const bool BFW::Graphics::CubeTextureHDR::CheckCreated() const
{
	return Id != 0;
}

const uint64_t BFW::Graphics::CubeTextureHDR::GetHandle() const
{
	return Handle;
}

BFW::Graphics::CubeTextureHDR& BFW::Graphics::CubeTextureHDR::operator= (CubeTextureHDR&& _Other) noexcept
{
	if (this == &_Other)
	{
		return *this;
	}

	Destroy();

	Id = _Other.Id;
	Handle = _Other.Handle;

	_Other.Id = 0;
	_Other.Handle = 0;

	return *this;
}

void BFW::Graphics::CubeTextureHDR::Unbind()
{
	BoundCubeTexture = 0;
	DriverClearErrors();
	glBindTexture(GL_TEXTURE_CUBE_MAP, 0);
	DriverClearErrors();
}

#endif

#ifdef BFW_ESP32_PLATFORM

BFW::Graphics::CubeTextureHDR::CubeTextureHDR() : Id(0), Handle(0)
{

}

BFW::Graphics::CubeTextureHDR::CubeTextureHDR(CubeTextureHDR&& _Other) noexcept : Id(_Other.Id), Handle(_Other.Handle)
{
	_Other.Id = 0;
	_Other.Handle = 0;
}

BFW::Graphics::CubeTextureHDR::~CubeTextureHDR()
{
	if (Id)
	{
		BFW_MESSAGE_BOX(0, BFW_STRING_PREFIX("Error!"), BFW_STRING_PREFIX("GPU memory leak detected!"));
	}
}

const bool BFW::Graphics::CubeTextureHDR::Create(const size_t _Width, const size_t _Height, const size_t _ChannelsCount, const uint8_t _FilteringType, const uint8_t _MipFilteringType)
{
	Destroy();

	if (!_Width || !_Height || !_ChannelsCount || _ChannelsCount > 4 || _FilteringType > Rasterizer::_LinearFilteringType || _MipFilteringType > Rasterizer::_LinearFilteringType)
	{
		return false;
	}

	DriverClearErrors();
	Id = Driver->GenerateCubeTextureHDR();
	if (DriverHasErrors())
	{
		return false;
	}

	if (!Id)
	{
		return false;
	}

	if (!Bind())
	{
		Destroy();
		return false;
	}

	for (size_t _Face = 0; _Face < 6; _Face++)
	{
		DriverClearErrors();
		Driver->CubeTextureHDRData(_Face, 0, _Width, _Height, _ChannelsCount, nullptr);
		if (DriverHasErrors())
		{
			Destroy();
			return false;
		}
	}

	DriverClearErrors();
	Driver->CubeTextureHDRFilteringTypes(_FilteringType, _FilteringType, _MipFilteringType);
	if (DriverHasErrors())
	{
		Destroy();
		return false;
	}

	Handle = GUID::Get();

	DriverClearErrors();
	Driver->SetCubeTextureHDRGUID(Id, Handle);
	if (DriverHasErrors())
	{
		Destroy();
		return false;
	}

	return true;
}

const bool BFW::Graphics::CubeTextureHDR::CreateDepth(const size_t _Width, const size_t _Height, const uint8_t _FilteringType, const uint8_t _MipFilteringType)
{
	Destroy();

	if (!_Width || !_Height || _FilteringType > Rasterizer::_LinearFilteringType || _MipFilteringType > Rasterizer::_LinearFilteringType)
	{
		return false;
	}

	DriverClearErrors();
	Id = Driver->GenerateCubeTextureHDR();
	if (DriverHasErrors())
	{
		return false;
	}

	if (!Id)
	{
		return false;
	}

	if (!Bind())
	{
		Destroy();
		return false;
	}

	for (size_t _Face = 0; _Face < 6; _Face++)
	{
		DriverClearErrors();
		Driver->CubeTextureHDRData(_Face, 0, _Width, _Height, 1, nullptr);
		if (DriverHasErrors())
		{
			Destroy();
			return false;
		}
	}

	DriverClearErrors();
	Driver->CubeTextureHDRFilteringTypes(_FilteringType, _FilteringType, _MipFilteringType);
	if (DriverHasErrors())
	{
		Destroy();
		return false;
	}

	Handle = GUID::Get();

	DriverClearErrors();
	Driver->SetCubeTextureHDRGUID(Id, Handle);
	if (DriverHasErrors())
	{
		Destroy();
		return false;
	}

	return true;
}

void BFW::Graphics::CubeTextureHDR::Destroy()
{
	if (!Id)
	{
		return;
	}

	GUID::Release(Handle);
	DriverClearErrors();
	Driver->DeleteCubeTextureHDR(Id);
	if (DriverHasErrors())
	{
		BFW_MESSAGE_BOX(0, BFW_STRING_PREFIX("Error!"), BFW_STRING_PREFIX("GPU memory leak detected!"));
	}
	Id = 0;
	Handle = 0;
}

const bool BFW::Graphics::CubeTextureHDR::Data(const size_t _Face, const size_t _Level, const size_t _Width, const size_t _Height, const size_t _ChannelsCount, const float* _Data)
{
	if (!Id || _Face > Rasterizer::_BackCubeMapFace || !_Width || !_Height || !_ChannelsCount || _ChannelsCount > 4 || !_Data)
	{
		return false;
	}

	if (!Bind())
	{
		return false;
	}

	DriverClearErrors();
	Driver->CubeTextureHDRData(_Face, _Level, _Width, _Height, _ChannelsCount, _Data);
	return !DriverHasErrors();
}

const bool BFW::Graphics::CubeTextureHDR::DataDepth(const size_t _Face, const size_t _Level, const size_t _Width, const size_t _Height, const float* _Data)
{
	if (!Id || _Face > Rasterizer::_BackCubeMapFace || !_Width || !_Height || !_Data)
	{
		return false;
	}

	if (!Bind())
	{
		return false;
	}

	DriverClearErrors();
	Driver->CubeTextureHDRData(_Face, _Level, _Width, _Height, 1, _Data);
	return !DriverHasErrors();
}

const bool BFW::Graphics::CubeTextureHDR::FilteringType(const uint8_t _FilteringType, const uint8_t _MipFilteringType)
{
	if (!Id || _FilteringType > Rasterizer::_LinearFilteringType || _MipFilteringType > Rasterizer::_LinearFilteringType)
	{
		return false;
	}

	if (!Bind())
	{
		return false;
	}

	DriverClearErrors();
	Driver->CubeTextureHDRFilteringTypes(_FilteringType, _FilteringType, _MipFilteringType);
	return !DriverHasErrors();
}

const bool BFW::Graphics::CubeTextureHDR::Bind() const
{
	if (!Id)
	{
		Unbind();
		return false;
	}

	DriverClearErrors();
	Driver->BindCubeTextureHDR(Id);
	return !DriverHasErrors();
}

const bool BFW::Graphics::CubeTextureHDR::CheckCreated() const
{
	return Id != 0;
}

const uint64_t BFW::Graphics::CubeTextureHDR::GetHandle() const
{
	return Handle;
}

BFW::Graphics::CubeTextureHDR& BFW::Graphics::CubeTextureHDR::operator= (CubeTextureHDR&& _Other) noexcept
{
	if (this == &_Other)
	{
		return *this;
	}

	Destroy();

	Id = _Other.Id;
	Handle = _Other.Handle;

	_Other.Id = 0;
	_Other.Handle = 0;

	return *this;
}

void BFW::Graphics::CubeTextureHDR::Unbind()
{
	DriverClearErrors();
	Driver->BindCubeTextureHDR(0);
	DriverClearErrors();
}

#endif



#if defined BFW_WINDOWS_PLATFORM || defined BFW_LINUX_PLATFORM

BFW::Graphics::FrameBuffer::FrameBuffer() : Id(0)
{

}

BFW::Graphics::FrameBuffer::FrameBuffer(FrameBuffer&& _Other) noexcept : Id(_Other.Id)
{
	_Other.Id = 0;
}

BFW::Graphics::FrameBuffer::~FrameBuffer()
{
	if (Id)
	{
		BFW_MESSAGE_BOX(0, BFW_STRING_PREFIX("Error!"), BFW_STRING_PREFIX("GPU memory leak detected!"));
	}
}

const bool BFW::Graphics::FrameBuffer::Create()
{
	Destroy();

	DriverClearErrors();
	glGenFramebuffers(1, &Id);
	if (DriverHasErrors())
	{
		return false;
	}

	if (!Id)
	{
		return false;
	}

	if (!Bind())
	{
		Destroy();
		return false;
	}

	return true;
}

void BFW::Graphics::FrameBuffer::Destroy()
{
	if (!Id)
	{
		return;
	}

	DriverClearErrors();
	glDeleteFramebuffers(1, &Id);
	if (DriverHasErrors())
	{
		BFW_MESSAGE_BOX(0, BFW_STRING_PREFIX("Error!"), BFW_STRING_PREFIX("GPU memory leak detected!"));
	}
	Id = 0;
}

const bool BFW::Graphics::FrameBuffer::AttachColorSDR(const TextureSDR& _Texture, const size_t _Level)
{
	if (!Id || !_Texture.Id)
	{
		return false;
	}

	if (!Bind())
	{
		return false;
	}

	DriverClearErrors();
	glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, _Texture.Id, (int32_t)(_Level));
	return !DriverHasErrors();
}

const bool BFW::Graphics::FrameBuffer::AttachColorHDR(const TextureHDR& _Texture, const size_t _Level)
{
	if (!Id || !_Texture.Id)
	{
		return false;
	}

	if (!Bind())
	{
		return false;
	}

	DriverClearErrors();
	glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, _Texture.Id, (int32_t)(_Level));
	return !DriverHasErrors();
}

const bool BFW::Graphics::FrameBuffer::AttachColorCubeSDR(const CubeTextureSDR& _Texture, const size_t _Face, const size_t _Level)
{
	static const Vector<uint32_t> _Faces = { GL_TEXTURE_CUBE_MAP_POSITIVE_X, GL_TEXTURE_CUBE_MAP_NEGATIVE_X, GL_TEXTURE_CUBE_MAP_POSITIVE_Y, GL_TEXTURE_CUBE_MAP_NEGATIVE_Y, GL_TEXTURE_CUBE_MAP_POSITIVE_Z, GL_TEXTURE_CUBE_MAP_NEGATIVE_Z };

	if (!Id || !_Texture.Id || _Face > Rasterizer::_FrontCubeMapFace)
	{
		return false;
	}

	if (!Bind())
	{
		return false;
	}

	DriverClearErrors();
	glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, _Faces[_Face], _Texture.Id, (int32_t)(_Level));
	return !DriverHasErrors();
}

const bool BFW::Graphics::FrameBuffer::AttachColorCubeHDR(const CubeTextureHDR& _Texture, const size_t _Face, const size_t _Level)
{
	static const Vector<uint32_t> _Faces = { GL_TEXTURE_CUBE_MAP_POSITIVE_X, GL_TEXTURE_CUBE_MAP_NEGATIVE_X, GL_TEXTURE_CUBE_MAP_POSITIVE_Y, GL_TEXTURE_CUBE_MAP_NEGATIVE_Y, GL_TEXTURE_CUBE_MAP_POSITIVE_Z, GL_TEXTURE_CUBE_MAP_NEGATIVE_Z };

	if (!Id || !_Texture.Id || _Face > Rasterizer::_FrontCubeMapFace)
	{
		return false;
	}

	if (!Bind())
	{
		return false;
	}

	DriverClearErrors();
	glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, _Faces[_Face], _Texture.Id, (int32_t)(_Level));
	return !DriverHasErrors();
}

const bool BFW::Graphics::FrameBuffer::AttachDepth(const TextureHDR& _Texture, const size_t _Level)
{
	if (!Id || !_Texture.Id)
	{
		return false;
	}

	if (!Bind())
	{
		return false;
	}

	DriverClearErrors();
	glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, _Texture.Id, (int32_t)(_Level));
	return !DriverHasErrors();
}

const bool BFW::Graphics::FrameBuffer::DetachColor()
{
	if (!Bind())
	{
		return false;
	}

	DriverClearErrors();
	glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, 0, 0);
	return !DriverHasErrors();
}

const bool BFW::Graphics::FrameBuffer::DetachDepth()
{
	if (!Bind())
	{
		return false;
	}

	DriverClearErrors();
	glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, 0, 0);
	return !DriverHasErrors();
}

const bool BFW::Graphics::FrameBuffer::IsValid()
{
	if (!Bind())
	{
		return false;
	}

	DriverClearErrors();
	uint32_t _Result = glCheckFramebufferStatus(GL_FRAMEBUFFER);
	if (DriverHasErrors())
	{
		return false;
	}

	return _Result == GL_FRAMEBUFFER_COMPLETE;
}

const bool BFW::Graphics::FrameBuffer::ReadSDR(const intptr_t _PositionX, const intptr_t _PositionY, const size_t _Width, const size_t _Height, const size_t _ChannelsCount, uint8_t* _Data)
{
	static const Vector<uint32_t> _Formats = { GL_RED, GL_RG, GL_RGB, GL_RGBA };

	if (!_Width || !_Height || !_ChannelsCount || _ChannelsCount > 4 || !_Data)
	{
		return false;
	}

	if (!Bind())
	{
		return false;
	}

	DriverClearErrors();
	glPixelStorei(GL_PACK_ALIGNMENT, 1);
	if (DriverHasErrors())
	{
		return false;
	}

	DriverClearErrors();
	glReadPixels((int32_t)(_PositionX), (int32_t)(_PositionY), (uint32_t)(_Width), (uint32_t)(_Height), _Formats[_ChannelsCount - 1], GL_UNSIGNED_BYTE, _Data);
	return !DriverHasErrors();
}

const bool BFW::Graphics::FrameBuffer::ReadHDR(const intptr_t _PositionX, const intptr_t _PositionY, const size_t _Width, const size_t _Height, const size_t _ChannelsCount, float* _Data)
{
	static const Vector<uint32_t> _Formats = { GL_RED, GL_RG, GL_RGB, GL_RGBA };

	if (!_Width || !_Height || !_ChannelsCount || _ChannelsCount > 4 || !_Data)
	{
		return false;
	}

	if (!Bind())
	{
		return false;
	}

	DriverClearErrors();
	glPixelStorei(GL_PACK_ALIGNMENT, 1);
	if (DriverHasErrors())
	{
		return false;
	}

	DriverClearErrors();
	glReadPixels((int32_t)(_PositionX), (int32_t)(_PositionY), (uint32_t)(_Width), (uint32_t)(_Height), _Formats[_ChannelsCount - 1], GL_FLOAT, _Data);
	return !DriverHasErrors();
}

const bool BFW::Graphics::FrameBuffer::ReadDepth(const intptr_t _PositionX, const intptr_t _PositionY, const size_t _Width, const size_t _Height, float* _Data)
{
	if (!_Width || !_Height || !_Data)
	{
		return false;
	}

	if (!Bind())
	{
		return false;
	}

	DriverClearErrors();
	glPixelStorei(GL_PACK_ALIGNMENT, 1);
	if (DriverHasErrors())
	{
		return false;
	}

	DriverClearErrors();
	glReadPixels((int32_t)(_PositionX), (int32_t)(_PositionY), (uint32_t)(_Width), (uint32_t)(_Height), GL_DEPTH_COMPONENT, GL_FLOAT, _Data);
	return !DriverHasErrors();
}

const bool BFW::Graphics::FrameBuffer::Bind() const
{
	if (!Id)
	{
		Unbind();
		return false;
	}

	if (Id == BoundFBO)
	{
		return true;
	}

	DriverClearErrors();
	glBindFramebuffer(GL_FRAMEBUFFER, Id);
	bool _Result = !DriverHasErrors();

	if (_Result)
	{
		BoundFBO = Id;
	}

	return _Result;
}

const bool BFW::Graphics::FrameBuffer::CheckCreated() const
{
	return Id != 0;
}

BFW::Graphics::FrameBuffer& BFW::Graphics::FrameBuffer::operator= (FrameBuffer&& _Other) noexcept
{
	if (this == &_Other)
	{
		return *this;
	}

	Destroy();

	Id = _Other.Id;

	_Other.Id = 0;

	return *this;
}

void BFW::Graphics::FrameBuffer::Unbind()
{
	BoundFBO = 0;
	DriverClearErrors();
	glBindFramebuffer(GL_FRAMEBUFFER, 0);
	DriverClearErrors();
}

#endif

#ifdef BFW_ESP32_PLATFORM

BFW::Graphics::FrameBuffer::FrameBuffer() : Id(0)
{

}

BFW::Graphics::FrameBuffer::FrameBuffer(FrameBuffer&& _Other) noexcept : Id(_Other.Id)
{
	_Other.Id = 0;
}

BFW::Graphics::FrameBuffer::~FrameBuffer()
{
	if (Id)
	{
		BFW_MESSAGE_BOX(0, BFW_STRING_PREFIX("Error!"), BFW_STRING_PREFIX("GPU memory leak detected!"));
	}
}

const bool BFW::Graphics::FrameBuffer::Create()
{
	Destroy();

	DriverClearErrors();
	Id = Driver->GenerateFrameBuffer();
	if (DriverHasErrors())
	{
		return false;
	}

	if (!Id)
	{
		return false;
	}

	if (!Bind())
	{
		Destroy();
		return false;
	}

	return true;
}

void BFW::Graphics::FrameBuffer::Destroy()
{
	if (!Id)
	{
		return;
	}

	DriverClearErrors();
	Driver->DeleteFrameBuffer(Id);
	if (DriverHasErrors())
	{
		BFW_MESSAGE_BOX(0, BFW_STRING_PREFIX("Error!"), BFW_STRING_PREFIX("GPU memory leak detected!"));
	}
	Id = 0;
}

const bool BFW::Graphics::FrameBuffer::AttachColorSDR(const TextureSDR& _Texture, const size_t _Level)
{
	if (!Id || !_Texture.Id)
	{
		return false;
	}

	if (!Bind())
	{
		return false;
	}

	DriverClearErrors();
	Driver->FrameBufferAttachColorSDR(_Texture.Id, _Level);
	return !DriverHasErrors();
}

const bool BFW::Graphics::FrameBuffer::AttachColorHDR(const TextureHDR& _Texture, const size_t _Level)
{
	if (!Id || !_Texture.Id)
	{
		return false;
	}

	if (!Bind())
	{
		return false;
	}

	DriverClearErrors();
	Driver->FrameBufferAttachColorHDR(_Texture.Id, _Level);
	return !DriverHasErrors();
}

const bool BFW::Graphics::FrameBuffer::AttachColorCubeSDR(const CubeTextureSDR& _Texture, const size_t _Face, const size_t _Level)
{
	if (!Id || !_Texture.Id || _Face > Rasterizer::_BackCubeMapFace)
	{
		return false;
	}

	if (!Bind())
	{
		return false;
	}

	DriverClearErrors();
	Driver->FrameBufferAttachColorCubeSDR(_Texture.Id, _Face, _Level);
	return !DriverHasErrors();
}

const bool BFW::Graphics::FrameBuffer::AttachColorCubeHDR(const CubeTextureHDR& _Texture, const size_t _Face, const size_t _Level)
{
	if (!Id || !_Texture.Id || _Face > Rasterizer::_BackCubeMapFace)
	{
		return false;
	}

	if (!Bind())
	{
		return false;
	}

	DriverClearErrors();
	Driver->FrameBufferAttachColorCubeHDR(_Texture.Id, _Face, _Level);
	return !DriverHasErrors();
}

const bool BFW::Graphics::FrameBuffer::AttachDepth(const TextureHDR& _Texture, const size_t _Level)
{
	if (!Id || !_Texture.Id)
	{
		return false;
	}

	if (!Bind())
	{
		return false;
	}

	DriverClearErrors();
	Driver->FrameBufferAttachDepth(_Texture.Id, _Level);
	return !DriverHasErrors();
}

const bool BFW::Graphics::FrameBuffer::DetachColor()
{
	if (!Bind())
	{
		return false;
	}

	DriverClearErrors();
	Driver->FrameBufferDetachColor();
	return !DriverHasErrors();
}

const bool BFW::Graphics::FrameBuffer::DetachDepth()
{
	if (!Bind())
	{
		return false;
	}

	DriverClearErrors();
	Driver->FrameBufferDetachDepth();
	return !DriverHasErrors();
}

const bool BFW::Graphics::FrameBuffer::IsValid()
{
	if (!Bind())
	{
		return false;
	}

	DriverClearErrors();
	bool _Result = Driver->FrameBufferIsValid();
	if (DriverHasErrors())
	{
		return false;
	}

	return _Result;
}

const bool BFW::Graphics::FrameBuffer::ReadSDR(const intptr_t _PositionX, const intptr_t _PositionY, const size_t _Width, const size_t _Height, const size_t _ChannelsCount, uint8_t* _Data)
{
	if (!_Width || !_Height || !_ChannelsCount || _ChannelsCount > 4 || !_Data)
	{
		return false;
	}

	if (!Bind())
	{
		return false;
	}

	DriverClearErrors();
	Driver->FrameBufferReadSDR(_PositionX, _PositionY, _Width, _Height, _ChannelsCount, _Data);
	return !DriverHasErrors();
}

const bool BFW::Graphics::FrameBuffer::ReadHDR(const intptr_t _PositionX, const intptr_t _PositionY, const size_t _Width, const size_t _Height, const size_t _ChannelsCount, float* _Data)
{
	if (!_Width || !_Height || !_ChannelsCount || _ChannelsCount > 4 || !_Data)
	{
		return false;
	}

	if (!Bind())
	{
		return false;
	}

	DriverClearErrors();
	Driver->FrameBufferReadHDR(_PositionX, _PositionY, _Width, _Height, _ChannelsCount, _Data);
	return !DriverHasErrors();
}

const bool BFW::Graphics::FrameBuffer::ReadDepth(const intptr_t _PositionX, const intptr_t _PositionY, const size_t _Width, const size_t _Height, float* _Data)
{
	if (!_Width || !_Height || !_Data)
	{
		return false;
	}

	if (!Bind())
	{
		return false;
	}

	DriverClearErrors();
	Driver->FrameBufferReadDepth(_PositionX, _PositionY, _Width, _Height, _Data);
	return !DriverHasErrors();
}

const bool BFW::Graphics::FrameBuffer::Bind() const
{
	if (!Id)
	{
		Unbind();
		return false;
	}

	DriverClearErrors();
	Driver->BindFrameBuffer(Id);
	return !DriverHasErrors();
}

const bool BFW::Graphics::FrameBuffer::CheckCreated() const
{
	return Id != 0;
}

BFW::Graphics::FrameBuffer& BFW::Graphics::FrameBuffer::operator= (FrameBuffer&& _Other) noexcept
{
	if (this == &_Other)
	{
		return *this;
	}

	Destroy();

	Id = _Other.Id;

	_Other.Id = 0;

	return *this;
}

void BFW::Graphics::FrameBuffer::Unbind()
{
	DriverClearErrors();
	Driver->BindFrameBuffer(0);
	DriverClearErrors();
}

#endif



#if defined BFW_WINDOWS_PLATFORM || defined BFW_LINUX_PLATFORM

#ifdef BFW_WINDOWS_PLATFORM

BFW::Graphics::Context::Context() : Handle(NULL), Wnd(NULL)
{

}

BFW::Graphics::Context::Context(Context&& _Other) noexcept : Handle(_Other.Handle), Wnd(_Other.Wnd)
{
	_Other.Handle = NULL;
	_Other.Wnd = NULL;
}

#endif

#ifdef BFW_LINUX_PLATFORM

BFW::Graphics::Context::Context() : Handle(nullptr), Disp(nullptr), Wnd(None)
{

}

BFW::Graphics::Context::Context(Context&& _Other) noexcept : Handle(_Other.Handle), Disp(_Other.Disp), Wnd(_Other.Wnd)
{
	_Other.Handle = nullptr;
	_Other.Disp = nullptr;
	_Other.Wnd = None;
}

#endif

BFW::Graphics::Context::~Context()
{
	Destroy();
}

#ifdef BFW_WINDOWS_PLATFORM

const bool BFW::Graphics::Context::Create(const HWND _Wnd, const Context* _SharedContext)
{
	Destroy();

	if (!_Wnd)
	{
		return false;
	}

	HDC _WndDC = GetDC(_Wnd);

	if (!_WndDC)
	{
		return false;
	}

	int32_t _PixelDescriptionVec[] =
	{
		WGL_DRAW_TO_WINDOW_ARB, GL_TRUE,
		WGL_SUPPORT_OPENGL_ARB, GL_TRUE,
		WGL_DOUBLE_BUFFER_ARB, GL_TRUE,
		WGL_ACCELERATION_ARB, WGL_FULL_ACCELERATION_ARB,
		WGL_PIXEL_TYPE_ARB, WGL_TYPE_RGBA_ARB,
		WGL_COLOR_BITS_ARB, 32,
		WGL_DEPTH_BITS_ARB, 24,
		WGL_STENCIL_BITS_ARB, 8,
		0
	};

	int32_t _PixelFormat = 0;
	uint32_t _FormatCount = 0;

	if (!wglChoosePixelFormatARB(_WndDC, _PixelDescriptionVec, nullptr, 1, &_PixelFormat, &_FormatCount) || _FormatCount == 0)
	{
		ReleaseDC(_Wnd, _WndDC);
		return false;
	}

	PIXELFORMATDESCRIPTOR _PFD = { 0 };

	if (!DescribePixelFormat(_WndDC, _PixelFormat, sizeof(PIXELFORMATDESCRIPTOR), &_PFD))
	{
		ReleaseDC(_Wnd, _WndDC);
		return false;
	}

	if (!SetPixelFormat(_WndDC, _PixelFormat, &_PFD))
	{
		ReleaseDC(_Wnd, _WndDC);
		return false;
	}

	int32_t _AttribList[] =
	{
		WGL_CONTEXT_MAJOR_VERSION_ARB, 3,
		WGL_CONTEXT_MINOR_VERSION_ARB, 3,
		WGL_CONTEXT_PROFILE_MASK_ARB, WGL_CONTEXT_CORE_PROFILE_BIT_ARB,
#ifdef BFW_DEBUG
		WGL_CONTEXT_FLAGS_ARB, WGL_CONTEXT_DEBUG_BIT_ARB,
#endif
		0
	};

	if (_SharedContext)
	{
		Handle = wglCreateContextAttribsARB(_WndDC, _SharedContext->Handle, _AttribList);
	}
	else
	{
		Handle = wglCreateContextAttribsARB(_WndDC, NULL, _AttribList);
	}

	ReleaseDC(_Wnd, _WndDC);

	if (!Handle)
	{
		return false;
	}

	Wnd = _Wnd;

	if (!Bind())
	{
		Destroy();
		return false;
	}

	DriverClearErrors();
	glEnable(GL_TEXTURE_CUBE_MAP_SEAMLESS);
	DriverClearErrors();

	return true;
}

#endif

#ifdef BFW_LINUX_PLATFORM

const bool BFW::Graphics::Context::Create(Display* _Disp, Window _Wnd, const Context* _SharedContext)
{
	Destroy();

	if (!_Disp || !_Wnd)
	{
		return false;
	}

	int32_t _FBConfigAttribs[] =
	{
		GLX_X_RENDERABLE, true,
		GLX_DRAWABLE_TYPE, GLX_WINDOW_BIT,
		GLX_DOUBLEBUFFER, true,
		GLX_RENDER_TYPE, GLX_RGBA_BIT,
		GLX_RED_SIZE, 8,
		GLX_GREEN_SIZE, 8,
		GLX_BLUE_SIZE, 8,
		GLX_ALPHA_SIZE, 8,
		GLX_DEPTH_SIZE, 24,
		0
	};

	int32_t _FBConfigCount = 0;

	GLXFBConfig* _FBConfigs = glXChooseFBConfig(_Disp, DefaultScreen(_Disp), _FBConfigAttribs, &_FBConfigCount);

	if (!_FBConfigs)
	{
		return false;
	}

	if (_FBConfigCount == 0)
	{
		XFree(_FBConfigs);
		return false;
	}

	GLXFBConfig _FBConfig = _FBConfigs[0];

	XFree(_FBConfigs);

	int32_t _AttribList[] =
	{
		GLX_CONTEXT_MAJOR_VERSION_ARB, 3,
		GLX_CONTEXT_MINOR_VERSION_ARB, 3,
		GLX_CONTEXT_PROFILE_MASK_ARB, GLX_CONTEXT_CORE_PROFILE_BIT_ARB,
#ifdef BFW_DEBUG
		GLX_CONTEXT_FLAGS_ARB, GLX_CONTEXT_DEBUG_BIT_ARB,
#endif
		0
	};

	if (_SharedContext)
	{
		Handle = glXCreateContextAttribsARB(_Disp, _FBConfig, _SharedContext->Handle, true, _AttribList);
	}
	else
	{
		Handle = glXCreateContextAttribsARB(_Disp, _FBConfig, nullptr, true, _AttribList);
	}

	if (!Handle)
	{
		return false;
	}

	Disp = _Disp;
	Wnd = _Wnd;

	if (!Bind())
	{
		Destroy();
		return false;
	}

	DriverClearErrors();
	glEnable(GL_TEXTURE_CUBE_MAP_SEAMLESS);
	DriverClearErrors();

	return true;
}

#endif

#ifdef BFW_WINDOWS_PLATFORM

void BFW::Graphics::Context::Destroy()
{
	if (!Handle)
	{
		return;
	}

	if (wglGetCurrentContext() == Handle)
	{
		Unbind();
	}

	wglDeleteContext(Handle);
	Handle = NULL;
	Wnd = NULL;
}

#endif

#ifdef BFW_LINUX_PLATFORM

void BFW::Graphics::Context::Destroy()
{
	if (!Handle)
	{
		return;
	}

	if (glXGetCurrentContext() == Handle)
	{
		Unbind();
	}

	glXDestroyContext(Disp, Handle);
	Handle = nullptr;
	Disp = nullptr;
	Wnd = None;
}

#endif

const bool BFW::Graphics::Context::Clear()
{
	if (!Bind())
	{
		return false;
	}

	DriverClearErrors();
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	return !DriverHasErrors();
}

const bool BFW::Graphics::Context::ClearColor()
{
	if (!Bind())
	{
		return false;
	}

	DriverClearErrors();
	glClear(GL_COLOR_BUFFER_BIT);
	return !DriverHasErrors();
}

const bool BFW::Graphics::Context::ClearDepth()
{
	if (!Bind())
	{
		return false;
	}

	DriverClearErrors();
	glClear(GL_DEPTH_BUFFER_BIT);
	return !DriverHasErrors();
}

const bool BFW::Graphics::Context::DrawArrays(const uint8_t _ShapeType, const uint32_t _First, const size_t _Count, const size_t _InstanceCount)
{
	static const Vector<uint32_t> _ShapeTypes = { GL_POINTS, GL_LINES, GL_LINE_STRIP, GL_LINE_LOOP, GL_TRIANGLES, GL_TRIANGLE_STRIP, GL_TRIANGLE_FAN };

	if (_ShapeType > Rasterizer::_TriangleFanShapeType)
	{
		return false;
	}

	if (!Bind())
	{
		return false;
	}

	DriverClearErrors();
	glDrawArraysInstanced(_ShapeTypes[_ShapeType], _First, (int32_t)(_Count), (int32_t)(_InstanceCount));
	return !DriverHasErrors();
}

const bool BFW::Graphics::Context::DrawElements(const uint8_t _ShapeType, const size_t _Count, const void* _Indices, const size_t _InstanceCount)
{
	static const Vector<uint32_t> _ShapeTypes = { GL_POINTS, GL_LINES, GL_LINE_STRIP, GL_LINE_LOOP, GL_TRIANGLES, GL_TRIANGLE_STRIP, GL_TRIANGLE_FAN };

	if (_ShapeType > Rasterizer::_TriangleFanShapeType)
	{
		return false;
	}

	if (!Bind())
	{
		return false;
	}

	DriverClearErrors();
	glDrawElementsInstanced(_ShapeTypes[_ShapeType], (int32_t)(_Count), GL_UNSIGNED_INT, _Indices, (int32_t)(_InstanceCount));
	return !DriverHasErrors();
}

const bool BFW::Graphics::Context::SetClearColorValue(const float _XVal, const float _YVal, const float _ZVal, const float _WVal)
{
	if (!Bind())
	{
		return false;
	}

	DriverClearErrors();
	glClearColor(_XVal, _YVal, _ZVal, _WVal);
	return !DriverHasErrors();
}

const bool BFW::Graphics::Context::SetClearDepthValue(const float _ClearDepthValue)
{
	if (!Bind())
	{
		return false;
	}

	DriverClearErrors();
	glClearDepth(_ClearDepthValue);
	return !DriverHasErrors();
}

const bool BFW::Graphics::Context::SetViewPort(const intptr_t _ViewPortX, const intptr_t _ViewPortY, const size_t _ViewPortWidth, const size_t _ViewPortHeight)
{
	if (!Bind())
	{
		return false;
	}

	DriverClearErrors();
	glViewport((int32_t)(_ViewPortX), (int32_t)(_ViewPortY), (uint32_t)(_ViewPortWidth), (uint32_t)(_ViewPortHeight));
	return !DriverHasErrors();
}

const bool BFW::Graphics::Context::SetCullingType(const uint8_t _CullingType)
{
	if (_CullingType > Rasterizer::_CounterClockWiseCullingType)
	{
		return false;
	}

	if (!Bind())
	{
		return false;
	}

	DriverClearErrors();

	switch (_CullingType)
	{
	case Rasterizer::_ClockWiseCullingType:
	{
		glEnable(GL_CULL_FACE);

		if (DriverHasErrors())
		{
			return false;
		}

		DriverClearErrors();

		glFrontFace(GL_CCW);

		if (DriverHasErrors())
		{
			return false;
		}

		DriverClearErrors();

		glCullFace(GL_BACK);

		break;
	}
	case Rasterizer::_CounterClockWiseCullingType:
	{
		glEnable(GL_CULL_FACE);

		if (DriverHasErrors())
		{
			return false;
		}

		DriverClearErrors();

		glFrontFace(GL_CCW);

		if (DriverHasErrors())
		{
			return false;
		}

		DriverClearErrors();

		glCullFace(GL_FRONT);

		break;
	}
	default:
	{
		glDisable(GL_CULL_FACE);
		break;
	}
	}

	return !DriverHasErrors();
}

const bool BFW::Graphics::Context::SetDepthTestingType(const uint8_t _DepthTestingType)
{
	if (_DepthTestingType > Rasterizer::_HigherOrEqualDepthTestingType)
	{
		return false;
	}

	if (!Bind())
	{
		return false;
	}

	DriverClearErrors();

	switch (_DepthTestingType)
	{
	case Rasterizer::_LowerDepthTestingType:
	{
		glEnable(GL_DEPTH_TEST);

		if (DriverHasErrors())
		{
			return false;
		}

		DriverClearErrors();

		glDepthFunc(GL_LESS);

		break;
	}
	case Rasterizer::_LowerOrEqualDepthTestingType:
	{
		glEnable(GL_DEPTH_TEST);

		if (DriverHasErrors())
		{
			return false;
		}

		DriverClearErrors();

		glDepthFunc(GL_LEQUAL);

		break;
	}
	case Rasterizer::_HigherDepthTestingType:
	{
		glEnable(GL_DEPTH_TEST);

		if (DriverHasErrors())
		{
			return false;
		}

		DriverClearErrors();

		glDepthFunc(GL_GREATER);

		break;
	}
	case Rasterizer::_HigherOrEqualDepthTestingType:
	{
		glEnable(GL_DEPTH_TEST);

		if (DriverHasErrors())
		{
			return false;
		}

		DriverClearErrors();

		glDepthFunc(GL_GEQUAL);

		break;
	}
	default:
	{
		glDisable(GL_DEPTH_TEST);
		break;
	}
	}

	return !DriverHasErrors();
}

const bool BFW::Graphics::Context::SetBlendingType(const uint8_t _BlendingType)
{
	if (_BlendingType > Rasterizer::_AdditiveBlendingType)
	{
		return false;
	}

	if (!Bind())
	{
		return false;
	}

	DriverClearErrors();

	switch (_BlendingType)
	{
	case Rasterizer::_AlphaBlendingType:
	{
		glEnable(GL_BLEND);

		if (DriverHasErrors())
		{
			return false;
		}

		DriverClearErrors();

		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

		break;
	}
	case Rasterizer::_AdditiveBlendingType:
	{
		glEnable(GL_BLEND);

		if (DriverHasErrors())
		{
			return false;
		}

		DriverClearErrors();

		glBlendFunc(GL_SRC_ALPHA, GL_ONE);

		break;
	}
	default:
	{
		glDisable(GL_BLEND);
		break;
	}
	}

	return !DriverHasErrors();
}

const bool BFW::Graphics::Context::SetPointSize(const float _PointSize)
{
	if (!Bind())
	{
		return false;
	}

	DriverClearErrors();
	glPointSize(_PointSize);
	return !DriverHasErrors();
}

const bool BFW::Graphics::Context::SetLineWidth(const float _LineWidth)
{
	if (!Bind())
	{
		return false;
	}

	DriverClearErrors();
	glLineWidth(_LineWidth);
	return !DriverHasErrors();
}

const bool BFW::Graphics::Context::SetUniformBufferBinding(const size_t _Slot, const UniformBuffer& _UniformBufferBinding, const size_t _UniformBufferBindingOffset, const size_t _UniformBufferBindingSize)
{
	if (!_UniformBufferBinding.Id)
	{
		return false;
	}

	if (!Bind())
	{
		return false;
	}

	DriverClearErrors();
	glBindBufferRange(GL_UNIFORM_BUFFER, (uint32_t)(_Slot), _UniformBufferBinding.Id, _UniformBufferBindingOffset, _UniformBufferBindingSize);
	return !DriverHasErrors();
}

#ifdef BFW_WINDOWS_PLATFORM

const bool BFW::Graphics::Context::SetVSync(const bool _VSync)
{
	if (!Bind())
	{
		return false;
	}

	DriverClearErrors();
	wglSwapIntervalEXT(_VSync);
	return !DriverHasErrors();
}

#endif

#ifdef BFW_LINUX_PLATFORM

const bool BFW::Graphics::Context::SetVSync(const bool _VSync)
{
	if (!Bind())
	{
		return false;
	}

	DriverClearErrors();
	glXSwapIntervalEXT(Disp, Wnd, _VSync);
	return !DriverHasErrors();
}

#endif

#ifdef BFW_WINDOWS_PLATFORM

const bool BFW::Graphics::Context::Bind() const
{
	if (!Handle)
	{
		Unbind();
		return false;
	}

	if (Handle == BoundContext)
	{
		return true;
	}

	BoundVBO = 0;
	BoundIBO = 0;
	BoundUBO = 0;
	BoundVAO = 0;
	BoundProgram = 0;
	BoundTexture = 0;
	BoundCubeTexture = 0;
	BoundFBO = 0;
	BoundContext = 0;

	HDC _WndDC = GetDC(Wnd);

	if (!_WndDC)
	{
		return false;
	}

	bool _Result = wglMakeCurrent(_WndDC, Handle);

	ReleaseDC(Wnd, _WndDC);

	if (_Result)
	{
		BoundContext = Handle;
	}

	return _Result;
}

#endif

#ifdef BFW_LINUX_PLATFORM

const bool BFW::Graphics::Context::Bind() const
{
	if (!Handle)
	{
		Unbind();
		return false;
	}

	if (Handle == BoundContext)
	{
		return true;
	}

	BoundVBO = 0;
	BoundIBO = 0;
	BoundUBO = 0;
	BoundVAO = 0;
	BoundProgram = 0;
	BoundTexture = 0;
	BoundCubeTexture = 0;
	BoundFBO = 0;
	BoundContext = 0;

	bool _Result = glXMakeCurrent(Disp, Wnd, Handle);

	if (_Result)
	{
		BoundContext = Handle;
	}

	return _Result;
}

#endif

#ifdef BFW_WINDOWS_PLATFORM

const bool BFW::Graphics::Context::CheckCreated() const
{
	return Handle != NULL;
}

#endif

#ifdef BFW_LINUX_PLATFORM

const bool BFW::Graphics::Context::CheckCreated() const
{
	return Handle != nullptr;
}

#endif

#ifdef BFW_WINDOWS_PLATFORM

BFW::Graphics::Context& BFW::Graphics::Context::operator= (Context&& _Other) noexcept
{
	if (this == &_Other)
	{
		return *this;
	}

	Destroy();

	Handle = _Other.Handle;
	Wnd = _Other.Wnd;

	_Other.Handle = NULL;
	_Other.Wnd = NULL;

	return *this;
}

#endif

#ifdef BFW_LINUX_PLATFORM

BFW::Graphics::Context& BFW::Graphics::Context::operator= (Context&& _Other) noexcept
{
	if (this == &_Other)
	{
		return *this;
	}

	Destroy();

	Handle = _Other.Handle;
	Disp = _Other.Disp;
	Wnd = _Other.Wnd;

	_Other.Handle = nullptr;
	_Other.Disp = nullptr;
	_Other.Wnd = None;

	return *this;
}

#endif

#ifdef BFW_WINDOWS_PLATFORM

void BFW::Graphics::Context::Unbind()
{
	BoundVBO = 0;
	BoundIBO = 0;
	BoundUBO = 0;
	BoundVAO = 0;
	BoundProgram = 0;
	BoundTexture = 0;
	BoundCubeTexture = 0;
	BoundFBO = 0;
	BoundContext = 0;
	wglMakeCurrent(NULL, NULL);
}

#endif

#ifdef BFW_LINUX_PLATFORM

void BFW::Graphics::Context::Unbind()
{
	BoundVBO = 0;
	BoundIBO = 0;
	BoundUBO = 0;
	BoundVAO = 0;
	BoundProgram = 0;
	BoundTexture = 0;
	BoundCubeTexture = 0;
	BoundFBO = 0;
	BoundContext = 0;
	glXMakeCurrent(nullptr, None, nullptr);
}

#endif

#endif

#ifdef BFW_ESP32_PLATFORM

BFW::Graphics::Context::Context() : Handle(0)
{

}

BFW::Graphics::Context::Context(Context&& _Other) noexcept : Handle(_Other.Handle)
{
	_Other.Handle = 0;
}

BFW::Graphics::Context::~Context()
{
	Destroy();
}

const bool BFW::Graphics::Context::Create(const Context* _SharedContext)
{
	Destroy();

	if (_SharedContext)
	{
		Handle = Driver->GenerateContext(_SharedContext->Handle);
	}
	else
	{
		Handle = Driver->GenerateContext(0);
	}

	if (!Handle)
	{
		return false;
	}

	if (!Bind())
	{
		Destroy();
		return false;
	}

	return true;
}

void BFW::Graphics::Context::Destroy()
{
	if (!Handle)
	{
		return;
	}

	if (Driver->GetBoundContext() == Handle)
	{
		Unbind();
	}

	Driver->DeleteContext(Handle);
	Handle = 0;
}

const bool BFW::Graphics::Context::Clear()
{
	if (!Bind())
	{
		return false;
	}

	DriverClearErrors();
	Driver->Clear();
	return !DriverHasErrors();
}

const bool BFW::Graphics::Context::ClearColor()
{
	if (!Bind())
	{
		return false;
	}

	DriverClearErrors();
	Driver->ClearColor();
	return !DriverHasErrors();
}

const bool BFW::Graphics::Context::ClearDepth()
{
	if (!Bind())
	{
		return false;
	}

	DriverClearErrors();
	Driver->ClearDepth();
	return !DriverHasErrors();
}

const bool BFW::Graphics::Context::DrawArrays(const uint8_t _ShapeType, const uint32_t _First, const size_t _Count, const size_t _InstanceCount)
{
	if (_ShapeType > Rasterizer::_TriangleFanShapeType)
	{
		return false;
	}

	if (!Bind())
	{
		return false;
	}

	DriverClearErrors();
	Driver->DrawArrays(_ShapeType, _First, _Count, _InstanceCount);
	return !DriverHasErrors();
}

const bool BFW::Graphics::Context::DrawElements(const uint8_t _ShapeType, const size_t _Count, const void* _Indices, const size_t _InstanceCount)
{
	if (_ShapeType > Rasterizer::_TriangleFanShapeType)
	{
		return false;
	}

	if (!Bind())
	{
		return false;
	}

	DriverClearErrors();
	Driver->DrawElements(_ShapeType, _Count, _Indices, _InstanceCount);
	return !DriverHasErrors();
}

const bool BFW::Graphics::Context::SetClearColorValue(const float _XVal, const float _YVal, const float _ZVal, const float _WVal)
{
	if (!Bind())
	{
		return false;
	}

	DriverClearErrors();
	Driver->SetClearColorValue(_XVal, _YVal, _ZVal, _WVal);
	return !DriverHasErrors();
}

const bool BFW::Graphics::Context::SetClearDepthValue(const float _ClearDepthValue)
{
	if (!Bind())
	{
		return false;
	}

	DriverClearErrors();
	Driver->SetClearDepthValue(_ClearDepthValue);
	return !DriverHasErrors();
}

const bool BFW::Graphics::Context::SetViewPort(const intptr_t _ViewPortX, const intptr_t _ViewPortY, const size_t _ViewPortWidth, const size_t _ViewPortHeight)
{
	if (!Bind())
	{
		return false;
	}

	DriverClearErrors();
	Driver->SetViewPort(_ViewPortX, _ViewPortY, _ViewPortWidth, _ViewPortHeight);
	return !DriverHasErrors();
}

const bool BFW::Graphics::Context::SetCullingType(const uint8_t _CullingType)
{
	if (_CullingType > Rasterizer::_CounterClockWiseCullingType)
	{
		return false;
	}

	if (!Bind())
	{
		return false;
	}

	DriverClearErrors();
	Driver->SetCullingType(_CullingType);
	return !DriverHasErrors();
}

const bool BFW::Graphics::Context::SetDepthTestingType(const uint8_t _DepthTestingType)
{
	if (_DepthTestingType > Rasterizer::_HigherOrEqualDepthTestingType)
	{
		return false;
	}

	if (!Bind())
	{
		return false;
	}

	DriverClearErrors();
	Driver->SetDepthTestingType(_DepthTestingType);
	return !DriverHasErrors();
}

const bool BFW::Graphics::Context::SetBlendingType(const uint8_t _BlendingType)
{
	if (_BlendingType > Rasterizer::_AdditiveBlendingType)
	{
		return false;
	}

	if (!Bind())
	{
		return false;
	}

	DriverClearErrors();
	Driver->SetBlendingType(_BlendingType);
	return !DriverHasErrors();
}

const bool BFW::Graphics::Context::SetPointSize(const float _PointSize)
{
	if (!Bind())
	{
		return false;
	}

	DriverClearErrors();
	Driver->SetPointSize(_PointSize);
	return !DriverHasErrors();
}

const bool BFW::Graphics::Context::SetLineWidth(const float _LineWidth)
{
	if (!Bind())
	{
		return false;
	}

	DriverClearErrors();
	Driver->SetLineWidth(_LineWidth);
	return !DriverHasErrors();
}

const bool BFW::Graphics::Context::SetUniformBufferBinding(const size_t _Slot, const UniformBuffer& _UniformBufferBinding, const size_t _UniformBufferBindingOffset, const size_t _UniformBufferBindingSize)
{
	if (!Bind())
	{
		return false;
	}

	DriverClearErrors();
	Driver->SetUniformBufferBinding(_Slot, _UniformBufferBinding.Id, _UniformBufferBindingOffset, _UniformBufferBindingSize);
	return !DriverHasErrors();
}

const bool BFW::Graphics::Context::SetVSync(const bool _VSync)
{
	return true;
}

const bool BFW::Graphics::Context::Bind() const
{
	if (!Handle)
	{
		Unbind();
		return false;
	}

	return Driver->BindContext(Handle);
}

const bool BFW::Graphics::Context::CheckCreated() const
{
	return Handle != 0;
}

BFW::Graphics::Context& BFW::Graphics::Context::operator= (Context&& _Other) noexcept
{
	if (this == &_Other)
	{
		return *this;
	}

	Destroy();

	Handle = _Other.Handle;

	_Other.Handle = 0;

	return *this;
}

void BFW::Graphics::Context::Unbind()
{
	Driver->BindContext(0);
}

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
	_PFD.cDepthBits = 24;
	_PFD.cStencilBits = 8;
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
	BFW_GL_LOAD(glGenerateMipmap);
	BFW_GL_LOAD(glGetTextureHandleARB);
	BFW_GL_LOAD(glMakeTextureHandleResidentARB);
	BFW_GL_LOAD(glMakeTextureHandleNonResidentARB);
	BFW_GL_LOAD(glGenFramebuffers);
	BFW_GL_LOAD(glDeleteFramebuffers);
	BFW_GL_LOAD(glBindFramebuffer);
	BFW_GL_LOAD(glFramebufferTexture2D);
	BFW_GL_LOAD(glCheckFramebufferStatus);
	BFW_GL_LOAD(glDrawArraysInstanced);
	BFW_GL_LOAD(glDrawElementsInstanced);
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
	glGenerateMipmap = nullptr;
	glGetTextureHandleARB = nullptr;
	glMakeTextureHandleResidentARB = nullptr;
	glMakeTextureHandleNonResidentARB = nullptr;
	glGenFramebuffers = nullptr;
	glDeleteFramebuffers = nullptr;
	glBindFramebuffer = nullptr;
	glFramebufferTexture2D = nullptr;
	glCheckFramebufferStatus = nullptr;
	glDrawArraysInstanced = nullptr;
	glDrawElementsInstanced = nullptr;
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
		0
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

	GLXContext _Context = glXCreateContext(_Display, _Visual, nullptr, true);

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
	BFW_GL_LOAD(glGenerateMipmap);
	BFW_GL_LOAD(glGetTextureHandleARB);
	BFW_GL_LOAD(glMakeTextureHandleResidentARB);
	BFW_GL_LOAD(glMakeTextureHandleNonResidentARB);
	BFW_GL_LOAD(glGenFramebuffers);
	BFW_GL_LOAD(glDeleteFramebuffers);
	BFW_GL_LOAD(glBindFramebuffer);
	BFW_GL_LOAD(glFramebufferTexture2D);
	BFW_GL_LOAD(glCheckFramebufferStatus);
	BFW_GL_LOAD(glDrawArraysInstanced);
	BFW_GL_LOAD(glDrawElementsInstanced);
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
	glGenerateMipmap = nullptr;
	glGetTextureHandleARB = nullptr;
	glMakeTextureHandleResidentARB = nullptr;
	glMakeTextureHandleNonResidentARB = nullptr;
	glGenFramebuffers = nullptr;
	glDeleteFramebuffers = nullptr;
	glBindFramebuffer = nullptr;
	glFramebufferTexture2D = nullptr;
	glCheckFramebufferStatus = nullptr;
	glDrawArraysInstanced = nullptr;
	glDrawElementsInstanced = nullptr;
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
