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
static void (GL_CALLING_CONVENTION* glBindBufferRange)(uint32_t target, uint32_t index, uint32_t buffer, intptr_t offset, size_t size) = nullptr;

#endif



#if defined BFW_WINDOWS_PLATFORM || defined BFW_LINUX_PLATFORM

static void DriverClearErrors()
{
	while (glGetError() != GL_NO_ERROR)
	{

	}
}

static const bool DriverHasErrors()
{
	bool _Result = false;

	while (glGetError() != GL_NO_ERROR)
	{
		_Result = true;
	}

	return _Result;
}

static const uint32_t CompileShader(const uint32_t _Type, const BFW_CHAR_TYPE_A* _Source, BFW::Vector<BFW_STRING_TYPE_A>& _Errors)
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
			BFW_STRING_TYPE_A& _String = _Errors.EmplaceBack(BFW_STRING_TYPE_A());
			_String.resize(_Length + 1);

			DriverClearErrors();
			glGetShaderInfoLog(_Shader, _Length, nullptr, _String.data());
			if (DriverHasErrors() || _String[0] == '\0')
			{
				_String = "Shader compilation failed!";
			}
		}
		else
		{
			_Errors.EmplaceBack("Shader compilation failed!");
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
	Destroy();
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
	DriverClearErrors();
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
	DriverClearErrors();
	glBindBuffer(GL_ARRAY_BUFFER, Id);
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
	Destroy();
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
	DriverClearErrors();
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
	Destroy();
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
	DriverClearErrors();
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
	DriverClearErrors();
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, Id);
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
	Destroy();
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
	Driver->IndexBufferData(_Size, (const uint32_t*)(_Data));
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
	DriverClearErrors();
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
	Driver->IndexBufferSubData(_Offset, _Size, (const uint32_t*)(_Data));
	return !DriverHasErrors();
}

const bool BFW::Graphics::IndexBuffer::Bind() const
{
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
	Destroy();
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
	DriverClearErrors();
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
	DriverClearErrors();
	glBindBuffer(GL_UNIFORM_BUFFER, Id);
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
	Destroy();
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
	DriverClearErrors();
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
	Destroy();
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
	DriverClearErrors();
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
	static thread_local const Vector<uint32_t> _DataTypes = { GL_FLOAT, GL_BYTE, GL_UNSIGNED_BYTE, GL_SHORT, GL_UNSIGNED_SHORT, GL_INT, GL_UNSIGNED_INT, GL_INT64_ARB, GL_UNSIGNED_INT64_ARB };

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
	DriverClearErrors();
	glBindVertexArray(Id);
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
	Destroy();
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
	DriverClearErrors();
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
	Destroy();
}

const bool BFW::Graphics::Program::Create(const BFW_CHAR_TYPE_A* _VertexShader, const BFW_CHAR_TYPE_A* _FragmentShader, const Vector<BFW_STRING_TYPE_A>& _UniformBlocks, const Vector<uint32_t>& _UniformBlockBindings, Vector<BFW_STRING_TYPE_A>& _Errors, const BFW_CHAR_TYPE_A* _GeometryShader)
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

	uint32_t _VS = CompileShader(GL_VERTEX_SHADER, _VertexShader, _Errors);

	if (!_VS)
	{
		Destroy();
		return false;
	}

	uint32_t _FS = CompileShader(GL_FRAGMENT_SHADER, _FragmentShader, _Errors);

	if (!_FS)
	{
		DriverClearErrors();
		glDeleteShader(_VS);
		DriverClearErrors();
		Destroy();
		return false;
	}

	uint32_t _GS = CompileShader(GL_GEOMETRY_SHADER, _GeometryShader, _Errors);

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
			BFW_STRING_TYPE_A& _String = _Errors.EmplaceBack(BFW_STRING_TYPE_A());
			_String.resize(_Length + 1);

			DriverClearErrors();
			glGetProgramInfoLog(Id, _Length, nullptr, _String.data());
			if (DriverHasErrors() || _String[0] == '\0')
			{
				_String = "Shader linking failed!";
			}
		}
		else
		{
			_Errors.EmplaceBack("Shader linking failed!");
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
	DriverClearErrors();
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
	DriverClearErrors();
	glUseProgram(Id);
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
	UniformLocations = (Trie<int32_t, BFW_CHAR_TYPE_A>&&)(_Other.UniformLocations);

	_Other.Id = 0;

	return *this;
}

void BFW::Graphics::Program::Unbind()
{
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
	Destroy();
}

const bool BFW::Graphics::Program::Create(const Rasterizer::Program& _ProgramData, Vector<BFW_STRING_TYPE_A>& _Errors)
{
	Destroy();

	if (!_ProgramData.IsValid())
	{
		_Errors.PushBack("Shader linking failed!");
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
		_Errors.PushBack("Shader linking failed!");
		Destroy();
		return false;
	}

	DriverClearErrors();
	if (!Driver->ValidateProgram(Id))
	{
		DriverClearErrors();
		_Errors.PushBack("Shader linking failed!");
		Destroy();
		return false;
	}
	DriverClearErrors();

	return true;
}

const bool BFW::Graphics::Program::Create(const BFW_CHAR_TYPE* _Lib, const BFW_CHAR_TYPE* _NameSpace, Vector<BFW_STRING_TYPE_A>& _Errors)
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
		_Errors.PushBack("Shader linking failed!");
		Destroy();
		return false;
	}

	DriverClearErrors();
	if (!Driver->ValidateProgram(Id))
	{
		DriverClearErrors();
		_Errors.PushBack("Shader linking failed!");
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
	DriverClearErrors();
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
	Destroy();
}

const bool BFW::Graphics::TextureSDR::Create(const size_t _Width, const size_t _Height, const size_t _ChannelsCount, const uint8_t* _Data, const uint8_t _FilteringType, const uint8_t _MipFilteringType, const uint8_t _XWrappingType, const uint8_t _YWrappingType)
{
	static thread_local const Vector<uint32_t> _Formats = { GL_RED, GL_RG, GL_RGB, GL_RGBA };
	static thread_local const Vector<uint32_t> _FilteringTypes[] = { { GL_NEAREST_MIPMAP_NEAREST, GL_LINEAR_MIPMAP_NEAREST }, { GL_NEAREST_MIPMAP_LINEAR, GL_LINEAR_MIPMAP_LINEAR } };
	static thread_local const Vector<uint32_t> _MagFilteringTypes = { GL_NEAREST, GL_LINEAR };
	static thread_local const Vector<uint32_t> _WrappingTypes = { GL_CLAMP_TO_BORDER, GL_CLAMP_TO_EDGE, GL_REPEAT, GL_MIRRORED_REPEAT };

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
	DriverClearErrors();
	Id = 0;
	Handle = 0;
}

const bool BFW::Graphics::TextureSDR::Data(const size_t _Level, const size_t _Width, const size_t _Height, const size_t _ChannelsCount, const uint8_t* _Data)
{
	static thread_local const Vector<uint32_t> _Formats = { GL_RED, GL_RG, GL_RGB, GL_RGBA };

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
	static thread_local const Vector<uint32_t> _FilteringTypes[] = { { GL_NEAREST_MIPMAP_NEAREST, GL_LINEAR_MIPMAP_NEAREST }, { GL_NEAREST_MIPMAP_LINEAR, GL_LINEAR_MIPMAP_LINEAR } };
	static thread_local const Vector<uint32_t> _MagFilteringTypes = { GL_NEAREST, GL_LINEAR };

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
	static thread_local const Vector<uint32_t> _WrappingTypes = { GL_CLAMP_TO_BORDER, GL_CLAMP_TO_EDGE, GL_REPEAT, GL_MIRRORED_REPEAT };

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
	DriverClearErrors();
	glBindTexture(GL_TEXTURE_2D, Id);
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
	Destroy();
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
	DriverClearErrors();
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
	Destroy();
}

const bool BFW::Graphics::TextureHDR::Create(const size_t _Width, const size_t _Height, const size_t _ChannelsCount, const float* _Data, const uint8_t _FilteringType, const uint8_t _MipFilteringType, const uint8_t _XWrappingType, const uint8_t _YWrappingType)
{
	static thread_local const Vector<uint32_t> _Formats = { GL_RED, GL_RG, GL_RGB, GL_RGBA };
	static thread_local const Vector<uint32_t> _FilteringTypes[] = { { GL_NEAREST_MIPMAP_NEAREST, GL_LINEAR_MIPMAP_NEAREST }, { GL_NEAREST_MIPMAP_LINEAR, GL_LINEAR_MIPMAP_LINEAR } };
	static thread_local const Vector<uint32_t> _MagFilteringTypes = { GL_NEAREST, GL_LINEAR };
	static thread_local const Vector<uint32_t> _WrappingTypes = { GL_CLAMP_TO_BORDER, GL_CLAMP_TO_EDGE, GL_REPEAT, GL_MIRRORED_REPEAT };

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
	static thread_local const Vector<uint32_t> _FilteringTypes[] = { { GL_NEAREST_MIPMAP_NEAREST, GL_LINEAR_MIPMAP_NEAREST }, { GL_NEAREST_MIPMAP_LINEAR, GL_LINEAR_MIPMAP_LINEAR } };
	static thread_local const Vector<uint32_t> _MagFilteringTypes = { GL_NEAREST, GL_LINEAR };
	static thread_local const Vector<uint32_t> _WrappingTypes = { GL_CLAMP_TO_BORDER, GL_CLAMP_TO_EDGE, GL_REPEAT, GL_MIRRORED_REPEAT };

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
	DriverClearErrors();
	Id = 0;
	Handle = 0;
}

const bool BFW::Graphics::TextureHDR::Data(const size_t _Level, const size_t _Width, const size_t _Height, const size_t _ChannelsCount, const float* _Data)
{
	static thread_local const Vector<uint32_t> _Formats = { GL_RED, GL_RG, GL_RGB, GL_RGBA };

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
	static thread_local const Vector<uint32_t> _FilteringTypes[] = { { GL_NEAREST_MIPMAP_NEAREST, GL_LINEAR_MIPMAP_NEAREST }, { GL_NEAREST_MIPMAP_LINEAR, GL_LINEAR_MIPMAP_LINEAR } };
	static thread_local const Vector<uint32_t> _MagFilteringTypes = { GL_NEAREST, GL_LINEAR };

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
	static thread_local const Vector<uint32_t> _WrappingTypes = { GL_CLAMP_TO_BORDER, GL_CLAMP_TO_EDGE, GL_REPEAT, GL_MIRRORED_REPEAT };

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
	DriverClearErrors();
	glBindTexture(GL_TEXTURE_2D, Id);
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
	Destroy();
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
	DriverClearErrors();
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
	Destroy();
}

const bool BFW::Graphics::CubeTextureSDR::Create(const size_t _Width, const size_t _Height, const size_t _ChannelsCount, const uint8_t _FilteringType, const uint8_t _MipFilteringType)
{
	static thread_local const Vector<uint32_t> _Formats = { GL_RED, GL_RG, GL_RGB, GL_RGBA };
	static thread_local const Vector<uint32_t> _FilteringTypes[] = { { GL_NEAREST_MIPMAP_NEAREST, GL_LINEAR_MIPMAP_NEAREST },{ GL_NEAREST_MIPMAP_LINEAR, GL_LINEAR_MIPMAP_LINEAR } };
	static thread_local const Vector<uint32_t> _MagFilteringTypes = { GL_NEAREST, GL_LINEAR };
	static thread_local const Vector<uint32_t> _WrappingTypes = { GL_CLAMP_TO_BORDER, GL_CLAMP_TO_EDGE, GL_REPEAT, GL_MIRRORED_REPEAT };
	static thread_local const Vector<uint32_t> _Faces = { GL_TEXTURE_CUBE_MAP_POSITIVE_X, GL_TEXTURE_CUBE_MAP_NEGATIVE_X, GL_TEXTURE_CUBE_MAP_POSITIVE_Y, GL_TEXTURE_CUBE_MAP_NEGATIVE_Y, GL_TEXTURE_CUBE_MAP_POSITIVE_Z, GL_TEXTURE_CUBE_MAP_NEGATIVE_Z };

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
	DriverClearErrors();
	Id = 0;
	Handle = 0;
}

const bool BFW::Graphics::CubeTextureSDR::Data(const size_t _Face, const size_t _Level, const size_t _Width, const size_t _Height, const size_t _ChannelsCount, const uint8_t* _Data)
{
	static thread_local const Vector<uint32_t> _Formats = { GL_RED, GL_RG, GL_RGB, GL_RGBA };
	static thread_local const Vector<uint32_t> _Faces = { GL_TEXTURE_CUBE_MAP_POSITIVE_X, GL_TEXTURE_CUBE_MAP_NEGATIVE_X, GL_TEXTURE_CUBE_MAP_POSITIVE_Y, GL_TEXTURE_CUBE_MAP_NEGATIVE_Y, GL_TEXTURE_CUBE_MAP_POSITIVE_Z, GL_TEXTURE_CUBE_MAP_NEGATIVE_Z };

	if (!Id || _Face > Rasterizer::_BackCubeMapFace || !_Width || !_Height || !_ChannelsCount || _ChannelsCount > 4 || !_Data)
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
	static thread_local const Vector<uint32_t> _FilteringTypes[] = { { GL_NEAREST_MIPMAP_NEAREST, GL_LINEAR_MIPMAP_NEAREST },{ GL_NEAREST_MIPMAP_LINEAR, GL_LINEAR_MIPMAP_LINEAR } };
	static thread_local const Vector<uint32_t> _MagFilteringTypes = { GL_NEAREST, GL_LINEAR };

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
	DriverClearErrors();
	glBindTexture(GL_TEXTURE_CUBE_MAP, Id);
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
	Destroy();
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
	DriverClearErrors();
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
	Destroy();
}

const bool BFW::Graphics::CubeTextureHDR::Create(const size_t _Width, const size_t _Height, const size_t _ChannelsCount, const uint8_t _FilteringType, const uint8_t _MipFilteringType)
{
	static thread_local const Vector<uint32_t> _Formats = { GL_RED, GL_RG, GL_RGB, GL_RGBA };
	static thread_local const Vector<uint32_t> _FilteringTypes[] = { { GL_NEAREST_MIPMAP_NEAREST, GL_LINEAR_MIPMAP_NEAREST },{ GL_NEAREST_MIPMAP_LINEAR, GL_LINEAR_MIPMAP_LINEAR } };
	static thread_local const Vector<uint32_t> _MagFilteringTypes = { GL_NEAREST, GL_LINEAR };
	static thread_local const Vector<uint32_t> _WrappingTypes = { GL_CLAMP_TO_BORDER, GL_CLAMP_TO_EDGE, GL_REPEAT, GL_MIRRORED_REPEAT };
	static thread_local const Vector<uint32_t> _Faces = { GL_TEXTURE_CUBE_MAP_POSITIVE_X, GL_TEXTURE_CUBE_MAP_NEGATIVE_X, GL_TEXTURE_CUBE_MAP_POSITIVE_Y, GL_TEXTURE_CUBE_MAP_NEGATIVE_Y, GL_TEXTURE_CUBE_MAP_POSITIVE_Z, GL_TEXTURE_CUBE_MAP_NEGATIVE_Z };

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
	static thread_local const Vector<uint32_t> _FilteringTypes[] = { { GL_NEAREST_MIPMAP_NEAREST, GL_LINEAR_MIPMAP_NEAREST },{ GL_NEAREST_MIPMAP_LINEAR, GL_LINEAR_MIPMAP_LINEAR } };
	static thread_local const Vector<uint32_t> _MagFilteringTypes = { GL_NEAREST, GL_LINEAR };
	static thread_local const Vector<uint32_t> _WrappingTypes = { GL_CLAMP_TO_BORDER, GL_CLAMP_TO_EDGE, GL_REPEAT, GL_MIRRORED_REPEAT };
	static thread_local const Vector<uint32_t> _Faces = { GL_TEXTURE_CUBE_MAP_POSITIVE_X, GL_TEXTURE_CUBE_MAP_NEGATIVE_X, GL_TEXTURE_CUBE_MAP_POSITIVE_Y, GL_TEXTURE_CUBE_MAP_NEGATIVE_Y, GL_TEXTURE_CUBE_MAP_POSITIVE_Z, GL_TEXTURE_CUBE_MAP_NEGATIVE_Z };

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
	DriverClearErrors();
	Id = 0;
	Handle = 0;
}

const bool BFW::Graphics::CubeTextureHDR::Data(const size_t _Face, const size_t _Level, const size_t _Width, const size_t _Height, const size_t _ChannelsCount, const float* _Data)
{
	static thread_local const Vector<uint32_t> _Formats = { GL_RED, GL_RG, GL_RGB, GL_RGBA };
	static thread_local const Vector<uint32_t> _Faces = { GL_TEXTURE_CUBE_MAP_POSITIVE_X, GL_TEXTURE_CUBE_MAP_NEGATIVE_X, GL_TEXTURE_CUBE_MAP_POSITIVE_Y, GL_TEXTURE_CUBE_MAP_NEGATIVE_Y, GL_TEXTURE_CUBE_MAP_POSITIVE_Z, GL_TEXTURE_CUBE_MAP_NEGATIVE_Z };

	if (!Id || _Face > Rasterizer::_BackCubeMapFace || !_Width || !_Height || !_ChannelsCount || _ChannelsCount > 4 || !_Data)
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
	static thread_local const Vector<uint32_t> _Faces = { GL_TEXTURE_CUBE_MAP_POSITIVE_X, GL_TEXTURE_CUBE_MAP_NEGATIVE_X, GL_TEXTURE_CUBE_MAP_POSITIVE_Y, GL_TEXTURE_CUBE_MAP_NEGATIVE_Y, GL_TEXTURE_CUBE_MAP_POSITIVE_Z, GL_TEXTURE_CUBE_MAP_NEGATIVE_Z };

	if (!Id || _Face > Rasterizer::_BackCubeMapFace || !_Width || !_Height || !_Data)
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
	static thread_local const Vector<uint32_t> _FilteringTypes[] = { { GL_NEAREST_MIPMAP_NEAREST, GL_LINEAR_MIPMAP_NEAREST },{ GL_NEAREST_MIPMAP_LINEAR, GL_LINEAR_MIPMAP_LINEAR } };
	static thread_local const Vector<uint32_t> _MagFilteringTypes = { GL_NEAREST, GL_LINEAR };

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
	DriverClearErrors();
	glBindTexture(GL_TEXTURE_CUBE_MAP, Id);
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
	Destroy();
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
	DriverClearErrors();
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
	Destroy();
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
	DriverClearErrors();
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
	static thread_local const Vector<uint32_t> _Faces = { GL_TEXTURE_CUBE_MAP_POSITIVE_X, GL_TEXTURE_CUBE_MAP_NEGATIVE_X, GL_TEXTURE_CUBE_MAP_POSITIVE_Y, GL_TEXTURE_CUBE_MAP_NEGATIVE_Y, GL_TEXTURE_CUBE_MAP_POSITIVE_Z, GL_TEXTURE_CUBE_MAP_NEGATIVE_Z };

	if (!Id || !_Texture.Id || _Face > Rasterizer::_BackCubeMapFace)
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
	static thread_local const Vector<uint32_t> _Faces = { GL_TEXTURE_CUBE_MAP_POSITIVE_X, GL_TEXTURE_CUBE_MAP_NEGATIVE_X, GL_TEXTURE_CUBE_MAP_POSITIVE_Y, GL_TEXTURE_CUBE_MAP_NEGATIVE_Y, GL_TEXTURE_CUBE_MAP_POSITIVE_Z, GL_TEXTURE_CUBE_MAP_NEGATIVE_Z };

	if (!Id || !_Texture.Id || _Face > Rasterizer::_BackCubeMapFace)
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
	static thread_local const Vector<uint32_t> _Formats = { GL_RED, GL_RG, GL_RGB, GL_RGBA };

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
	static thread_local const Vector<uint32_t> _Formats = { GL_RED, GL_RG, GL_RGB, GL_RGBA };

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
	DriverClearErrors();
	glBindFramebuffer(GL_FRAMEBUFFER, Id);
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
	Destroy();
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
	DriverClearErrors();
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
