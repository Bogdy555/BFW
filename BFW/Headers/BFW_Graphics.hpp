#ifndef BFW_Graphics_hpp

#define BFW_Graphics_hpp



#include "BFW.hpp"



namespace BFW
{

	namespace Graphics
	{

		class BFW_API VertexBuffer
		{

		public:

			VertexBuffer();
			VertexBuffer(const VertexBuffer& _Other) = delete;
			VertexBuffer(VertexBuffer&& _Other) noexcept;
			~VertexBuffer();

			const bool Create(const size_t _Size, const void* _Data);
			void Destroy();

			const bool Upload(const size_t _Offset, const size_t _Size, const void* _Data);

			const bool Bind() const;

			const bool CheckCreated() const;

			VertexBuffer& operator= (const VertexBuffer& _Other) = delete;
			VertexBuffer& operator= (VertexBuffer&& _Other) noexcept;

			static void Unbind();

		private:

			IdType Id;

		};

		class BFW_API IndexBuffer
		{

		public:

			IndexBuffer();
			IndexBuffer(const IndexBuffer& _Other) = delete;
			IndexBuffer(IndexBuffer&& _Other) noexcept;
			~IndexBuffer();

			const bool Create(const size_t _Size, const void* _Data);
			void Destroy();

			const bool Upload(const size_t _Offset, const size_t _Size, const void* _Data);

			const bool Bind() const;

			const bool CheckCreated() const;

			IndexBuffer& operator= (const IndexBuffer& _Other) = delete;
			IndexBuffer& operator= (IndexBuffer&& _Other) noexcept;

			static void Unbind();

		private:

			IdType Id;

		};

		class BFW_API UniformBuffer
		{

		public:

			UniformBuffer();
			UniformBuffer(const UniformBuffer& _Other) = delete;
			UniformBuffer(UniformBuffer&& _Other) noexcept;
			~UniformBuffer();

			const bool Create(const size_t _Size, const void* _Data);
			void Destroy();

			const bool Upload(const size_t _Offset, const size_t _Size, const void* _Data);

			const bool Bind() const;

			const bool CheckCreated() const;

			UniformBuffer& operator= (const UniformBuffer& _Other) = delete;
			UniformBuffer& operator= (UniformBuffer&& _Other) noexcept;

			static void Unbind();

		private:

			friend Context;

			IdType Id;

		};

		class BFW_API VertexArray
		{

		public:

			VertexArray();
			VertexArray(const VertexArray& _Other) = delete;
			VertexArray(VertexArray&& _Other) noexcept;
			~VertexArray();

			const bool Create();
			void Destroy();

			const bool EnableVertexAttributeArray(const size_t _Index);
			const bool DisableVertexAttributeArray(const size_t _Index);
			const bool VertexAttributePointer(const size_t _Index, const size_t _Count, const uint8_t _DataType, const bool _Normalize, const size_t _Stride, const size_t _Offset);

			const bool Bind() const;

			const bool CheckCreated() const;

			VertexArray& operator= (const VertexArray& _Other) = delete;
			VertexArray& operator= (VertexArray&& _Other) noexcept;

			static void Unbind();

		private:

			IdType Id;

		};

		class BFW_API Program
		{

		public:

			Program();
			Program(const Program& _Other) = delete;
			Program(Program&& _Other) noexcept;
			~Program();

#if defined BFW_WINDOWS_PLATFORM || defined BFW_LINUX_PLATFORM

			const bool Create(const BFW_CHAR_TYPE_A* _VertexShader, const BFW_CHAR_TYPE_A* _FragmentShader, const Vector<BFW_STRING_TYPE_A>& _UniformBlocks, const Vector<uint32_t>& _UniformBlockBindings, Vector<BFW_STRING_TYPE_A>& _Errors, const BFW_CHAR_TYPE_A* _GeometryShader = nullptr);

#endif

#ifdef BFW_ESP32_PLATFORM

			const bool Create(const Rasterizer::Program& _ProgramData, Vector<BFW_STRING_TYPE_A>& _Errors);
			const bool Create(const BFW_CHAR_TYPE* _Lib, const BFW_CHAR_TYPE* _NameSpace, Vector<BFW_STRING_TYPE_A>& _Errors);

#endif

			void Destroy();

			void Uniform1f(const BFW_CHAR_TYPE_A* _Name, const float _XVal);
			void Uniform2f(const BFW_CHAR_TYPE_A* _Name, const float _XVal, const float _YVal);
			void Uniform3f(const BFW_CHAR_TYPE_A* _Name, const float _XVal, const float _YVal, const float _ZVal);
			void Uniform4f(const BFW_CHAR_TYPE_A* _Name, const float _XVal, const float _YVal, const float _ZVal, const float _WVal);
			void Uniform1i(const BFW_CHAR_TYPE_A* _Name, const int32_t _XVal);
			void Uniform2i(const BFW_CHAR_TYPE_A* _Name, const int32_t _XVal, const int32_t _YVal);
			void Uniform3i(const BFW_CHAR_TYPE_A* _Name, const int32_t _XVal, const int32_t _YVal, const int32_t _ZVal);
			void Uniform4i(const BFW_CHAR_TYPE_A* _Name, const int32_t _XVal, const int32_t _YVal, const int32_t _ZVal, const int32_t _WVal);
			void Uniform1ui(const BFW_CHAR_TYPE_A* _Name, const uint32_t _XVal);
			void Uniform2ui(const BFW_CHAR_TYPE_A* _Name, const uint32_t _XVal, const uint32_t _YVal);
			void Uniform3ui(const BFW_CHAR_TYPE_A* _Name, const uint32_t _XVal, const uint32_t _YVal, const uint32_t _ZVal);
			void Uniform4ui(const BFW_CHAR_TYPE_A* _Name, const uint32_t _XVal, const uint32_t _YVal, const uint32_t _ZVal, const uint32_t _WVal);
			void Uniform2m(const BFW_CHAR_TYPE_A* _Name, const float* _Data);
			void Uniform3m(const BFW_CHAR_TYPE_A* _Name, const float* _Data);
			void Uniform4m(const BFW_CHAR_TYPE_A* _Name, const float* _Data);
			void Uniformui64(const BFW_CHAR_TYPE_A* _Name, const uint64_t _UInt64);

			const bool Bind() const;

			const bool CheckCreated() const;

			Program& operator= (const Program& _Other) = delete;
			Program& operator= (Program&& _Other) noexcept;

			static void Unbind();

		private:

			IdType Id;

#if defined BFW_WINDOWS_PLATFORM || defined BFW_LINUX_PLATFORM

			Trie<int32_t, BFW_CHAR_TYPE_A> UniformLocations;

#endif

		};

		class BFW_API TextureSDR
		{

		public:

			TextureSDR();
			TextureSDR(const TextureSDR& _Other) = delete;
			TextureSDR(TextureSDR&& _Other) noexcept;
			~TextureSDR();

			const bool Create(const size_t _Width, const size_t _Height, const size_t _ChannelsCount, const uint8_t* _Data, const uint8_t _FilteringType, const uint8_t _MipFilteringType, const uint8_t _XWrappingType, const uint8_t _YWrappingType);
			void Destroy();

			const bool Data(const size_t _Level, const size_t _Width, const size_t _Height, const size_t _ChannelsCount, const uint8_t* _Data);
			const bool FilteringType(const uint8_t _FilteringType, const uint8_t _MipFilteringType);
			const bool WrappingTypes(const uint8_t _XWrappingType, const uint8_t _YWrappingType);

			const bool Bind() const;

			const bool CheckCreated() const;

			const uint64_t GetHandle() const;

			TextureSDR& operator= (const TextureSDR& _Other) = delete;
			TextureSDR& operator= (TextureSDR&& _Other) noexcept;

			static void Unbind();

		private:

			friend FrameBuffer;

			IdType Id;
			uint64_t Handle;

		};

		class BFW_API TextureHDR
		{

		public:

			TextureHDR();
			TextureHDR(const TextureHDR& _Other) = delete;
			TextureHDR(TextureHDR&& _Other) noexcept;
			~TextureHDR();

			const bool Create(const size_t _Width, const size_t _Height, const size_t _ChannelsCount, const float* _Data, const uint8_t _FilteringType, const uint8_t _MipFilteringType, const uint8_t _XWrappingType, const uint8_t _YWrappingType);
			const bool CreateDepth(const size_t _Width, const size_t _Height, const float* _Data, const uint8_t _FilteringType, const uint8_t _MipFilteringType, const uint8_t _XWrappingType, const uint8_t _YWrappingType);
			void Destroy();

			const bool Data(const size_t _Level, const size_t _Width, const size_t _Height, const size_t _ChannelsCount, const float* _Data);
			const bool DataDepth(const size_t _Level, const size_t _Width, const size_t _Height, const float* _Data);
			const bool FilteringType(const uint8_t _FilteringType, const uint8_t _MipFilteringType);
			const bool WrappingTypes(const uint8_t _XWrappingType, const uint8_t _YWrappingType);

			const bool Bind() const;

			const bool CheckCreated() const;

			const uint64_t GetHandle() const;

			TextureHDR& operator= (const TextureHDR& _Other) = delete;
			TextureHDR& operator= (TextureHDR&& _Other) noexcept;

			static void Unbind();

		private:

			friend FrameBuffer;

			IdType Id;
			uint64_t Handle;

		};

		class BFW_API CubeTextureSDR
		{

		public:

			CubeTextureSDR();
			CubeTextureSDR(const CubeTextureSDR& _Other) = delete;
			CubeTextureSDR(CubeTextureSDR&& _Other) noexcept;
			~CubeTextureSDR();

			const bool Create(const size_t _Width, const size_t _Height, const size_t _ChannelsCount, const uint8_t _FilteringType, const uint8_t _MipFilteringType);
			void Destroy();

			const bool Data(const size_t _Face, const size_t _Level, const size_t _Width, const size_t _Height, const size_t _ChannelsCount, const uint8_t* _Data);
			const bool FilteringType(const uint8_t _FilteringType, const uint8_t _MipFilteringType);

			const bool Bind() const;

			const bool CheckCreated() const;

			const uint64_t GetHandle() const;

			CubeTextureSDR& operator= (const CubeTextureSDR& _Other) = delete;
			CubeTextureSDR& operator= (CubeTextureSDR&& _Other) noexcept;

			static void Unbind();

		private:

			friend FrameBuffer;

			IdType Id;
			uint64_t Handle;

		};

		class BFW_API CubeTextureHDR
		{

		public:

			CubeTextureHDR();
			CubeTextureHDR(const CubeTextureHDR& _Other) = delete;
			CubeTextureHDR(CubeTextureHDR&& _Other) noexcept;
			~CubeTextureHDR();

			const bool Create(const size_t _Width, const size_t _Height, const size_t _ChannelsCount, const uint8_t _FilteringType, const uint8_t _MipFilteringType);
			const bool CreateDepth(const size_t _Width, const size_t _Height, const uint8_t _FilteringType, const uint8_t _MipFilteringType);
			void Destroy();

			const bool Data(const size_t _Face, const size_t _Level, const size_t _Width, const size_t _Height, const size_t _ChannelsCount, const float* _Data);
			const bool DataDepth(const size_t _Face, const size_t _Level, const size_t _Width, const size_t _Height, const float* _Data);
			const bool FilteringType(const uint8_t _FilteringType, const uint8_t _MipFilteringType);

			const bool Bind() const;

			const bool CheckCreated() const;

			const uint64_t GetHandle() const;

			CubeTextureHDR& operator= (const CubeTextureHDR& _Other) = delete;
			CubeTextureHDR& operator= (CubeTextureHDR&& _Other) noexcept;

			static void Unbind();

		private:

			friend FrameBuffer;

			IdType Id;
			uint64_t Handle;

		};

		class BFW_API FrameBuffer
		{

		public:

			FrameBuffer();
			FrameBuffer(const FrameBuffer& _Other) = delete;
			FrameBuffer(FrameBuffer&& _Other) noexcept;
			~FrameBuffer();

			const bool Create();
			void Destroy();

			const bool AttachColorSDR(const TextureSDR& _Texture, const size_t _Level);
			const bool AttachColorHDR(const TextureHDR& _Texture, const size_t _Level);
			const bool AttachColorCubeSDR(const CubeTextureSDR& _Texture, const size_t _Face, const size_t _Level);
			const bool AttachColorCubeHDR(const CubeTextureHDR& _Texture, const size_t _Face, const size_t _Level);
			const bool AttachDepth(const TextureHDR& _Texture, const size_t _Level);
			const bool DetachColor();
			const bool DetachDepth();
			const bool IsValid();
			const bool ReadSDR(const intptr_t _PositionX, const intptr_t _PositionY, const size_t _Width, const size_t _Height, const size_t _ChannelsCount, uint8_t* _Data);
			const bool ReadHDR(const intptr_t _PositionX, const intptr_t _PositionY, const size_t _Width, const size_t _Height, const size_t _ChannelsCount, float* _Data);
			const bool ReadDepth(const intptr_t _PositionX, const intptr_t _PositionY, const size_t _Width, const size_t _Height, float* _Data);

			const bool Bind() const;

			const bool CheckCreated() const;

			FrameBuffer& operator= (const FrameBuffer& _Other) = delete;
			FrameBuffer& operator= (FrameBuffer&& _Other) noexcept;

			static void Unbind();

		private:

			IdType Id;

		};

		class BFW_API Context
		{

		public:

			Context();
			Context(const Context& _Other) = delete;
			Context(Context&& _Other) noexcept;
			~Context();

#ifdef BFW_WINDOWS_PLATFORM

			const bool Create(const HWND _Wnd, const Context* _SharedContext = nullptr);

#endif

#ifdef BFW_LINUX_PLATFORM

			const bool Create(Display* _Disp, Window _Wnd, const Context* _SharedContext = nullptr);

#endif

#ifdef BFW_ESP32_PLATFORM

			const bool Create(const Context* _SharedContext = nullptr);

#endif

			void Destroy();

			const bool Clear();
			const bool ClearColor();
			const bool ClearDepth();
			const bool DrawArrays(const uint8_t _ShapeType, const uint32_t _First, const size_t _Count, const size_t _InstanceCount);
			const bool DrawElements(const uint8_t _ShapeType, const size_t _Count, const void* _Indices, const size_t _InstanceCount);
			const bool SetClearColorValue(const float _XVal, const float _YVal, const float _ZVal, const float _WVal);
			const bool SetClearDepthValue(const float _ClearDepthValue);
			const bool SetViewPort(const intptr_t _ViewPortX, const intptr_t _ViewPortY, const size_t _ViewPortWidth, const size_t _ViewPortHeight);
			const bool SetCullingType(const uint8_t _CullingType);
			const bool SetDepthTestingType(const uint8_t _DepthTestingType);
			const bool SetBlendingType(const uint8_t _BlendingType);
			const bool SetPointSize(const float _PointSize);
			const bool SetLineWidth(const float _LineWidth);
			const bool SetUniformBufferBinding(const size_t _Slot, const UniformBuffer& _UniformBufferBinding, const size_t _UniformBufferBindingOffset, const size_t _UniformBufferBindingSize);
			const bool SetVSync(const bool _VSync);

			const bool Bind() const;

			const bool CheckCreated() const;

			Context& operator= (const Context& _Other) = delete;
			Context& operator= (Context&& _Other) noexcept;

			static void Unbind();

		private:

			HandleType Handle;

#ifdef BFW_WINDOWS_PLATFORM

			HWND Wnd;

#endif

#ifdef BFW_LINUX_PLATFORM

			Display* Disp;
			Window Wnd;

#endif

		};

		const bool BFW_API Init();
		void BFW_API Stop();

	}

}



#endif
