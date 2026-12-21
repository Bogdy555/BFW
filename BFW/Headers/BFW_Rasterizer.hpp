#ifndef BFW_Rasterizer_hpp

#define BFW_Rasterizer_hpp



#include "BFW.hpp"



namespace BFW
{

	namespace Rasterizer
	{

		enum BFW_API DataTypes : const uint8_t
		{
			_FloatDataType = 0,
			_8BitIntDataType = 1,
			_8BitUnsignedIntDataType = 2,
			_16BitIntDataType = 3,
			_16BitUnsignedIntDataType = 4,
			_32BitIntDataType = 5,
			_32BitUnsignedIntDataType = 6,
			_64BitIntDataType = 7,
			_64BitUnsignedIntDataType = 8
		};

		enum BFW_API UniformTypes : const uint8_t
		{
			_1fUniformType = 0,
			_2fUniformType = 1,
			_3fUniformType = 2,
			_4fUniformType = 3,
			_1iUniformType = 4,
			_2iUniformType = 5,
			_3iUniformType = 6,
			_4iUniformType = 7,
			_1uiUniformType = 8,
			_2uiUniformType = 9,
			_3uiUniformType = 10,
			_4uiUniformType = 11,
			_2mUniformType = 12,
			_3mUniformType = 13,
			_4mUniformType = 14,
			_ui64UniformType = 15
		};

		enum BFW_API FilteringTypes : const uint8_t
		{
			_NearestFilteringType = 0,
			_LinearFilteringType = 1
		};

		enum BFW_API WrappingTypes : const uint8_t
		{
			_BlackWrappingType = 0,
			_ClampWrappingType = 1,
			_RepeatWrappingType = 2,
			_MirrorWrappingType = 3
		};

		enum BFW_API CubeMapFaces : const size_t
		{
			_RightCubeMapFace = 0,
			_LeftCubeMapFace = 1,
			_TopCubeMapFace = 2,
			_BottomCubeMapFace = 3,
			_BackCubeMapFace = 4,
			_FrontCubeMapFace = 5
		};

		enum BFW_API ShapeTypes : const uint8_t
		{
			_PointShapeType = 0,
			_LineShapeType = 1,
			_LineStripShapeType = 2,
			_LineLoopShapeType = 3,
			_TriangleShapeType = 4,
			_TriangleStripShapeType = 5,
			_TriangleFanShapeType = 6
		};

		enum BFW_API CullingTypes : const uint8_t
		{
			_NoCullingType = 0,
			_ClockWiseCullingType = 1,
			_CounterClockWiseCullingType = 2
		};

		enum BFW_API DepthTestingTypes : const uint8_t
		{
			_NoDepthTestingType = 0,
			_LowerDepthTestingType = 1,
			_LowerOrEqualDepthTestingType = 2,
			_HigherDepthTestingType = 3,
			_HigherOrEqualDepthTestingType = 4
		};

		enum BFW_API BlendingTypes : const uint8_t
		{
			_NoBlendingType = 0,
			_AlphaBlendingType = 1,
			_AdditiveBlendingType = 2
		};

		class BFW_API VertexBuffer
		{

		public:

			VertexBuffer();
			VertexBuffer(const VertexBuffer& _Other);
			VertexBuffer(VertexBuffer&& _Other) noexcept;
			~VertexBuffer();

			void Data(const size_t _Size, const uint8_t* _Data);
			void SubData(const size_t _Offset, const size_t _Size, const uint8_t* _Data);

			VertexBuffer& operator= (const VertexBuffer& _Other);
			VertexBuffer& operator= (VertexBuffer&& _Other) noexcept;

		private:

			friend VertexArray;
			friend Context;

			Vector<uint8_t> DataVector;

		};

		class BFW_API IndexBuffer
		{

		public:

			IndexBuffer();
			IndexBuffer(const IndexBuffer& _Other);
			IndexBuffer(IndexBuffer&& _Other) noexcept;
			~IndexBuffer();

			void Data(const size_t _Size, const uint32_t* _Data);
			void SubData(const size_t _Offset, const size_t _Size, const uint32_t* _Data);

			IndexBuffer& operator= (const IndexBuffer& _Other);
			IndexBuffer& operator= (IndexBuffer&& _Other) noexcept;

		private:

			friend Context;

			Vector<uint32_t> DataVector;

		};

		class BFW_API UniformBuffer
		{

		public:

			UniformBuffer();
			UniformBuffer(const UniformBuffer& _Other);
			UniformBuffer(UniformBuffer&& _Other) noexcept;
			~UniformBuffer();

			void Data(const size_t _Size, const uint8_t* _Data);
			void SubData(const size_t _Offset, const size_t _Size, const uint8_t* _Data);

			const uint8_t* GetData() const;

			UniformBuffer& operator= (const UniformBuffer& _Other);
			UniformBuffer& operator= (UniformBuffer&& _Other) noexcept;

		private:

			friend Context;

			Vector<uint8_t> DataVector;

		};

		struct BFW_API VertexArrayEntry
		{

			const VertexBuffer* VBO;
			size_t Count;
			uint8_t DataType;
			bool Normalize;
			size_t Stride;
			size_t Offset;

			VertexArrayEntry();
			VertexArrayEntry(const VertexBuffer* _VBO, const size_t _Count, const uint8_t _DataType, const bool _Normalize, const size_t _Stride, const size_t _Offset);
			VertexArrayEntry(const VertexArrayEntry& _Other) = default;
			VertexArrayEntry(VertexArrayEntry&& _Other) noexcept;
			VertexArrayEntry& operator= (const VertexArrayEntry& _Other) = default;
			VertexArrayEntry& operator= (VertexArrayEntry&& _Other) noexcept;

		};

		class BFW_API VertexArray
		{

		public:

			VertexArray();
			VertexArray(const VertexArray& _Other);
			VertexArray(VertexArray&& _Other) noexcept;
			~VertexArray();

			void EnableAttribute(const size_t _Index);
			void DisableAttribute(const size_t _Index);
			void AttributePointer(const size_t _Index, const VertexArrayEntry& _Entry);

			void BindIBO(const IndexBuffer* _IBO);

			VertexArray& operator= (const VertexArray& _Other);
			VertexArray& operator= (VertexArray&& _Other) noexcept;

		private:

			friend Context;
			friend Driver;

			const IndexBuffer* IBO;
			Vector<bool> EnabledEntries;
			Vector<VertexArrayEntry> Entries;

		};

		class BFW_API Vertex
		{

		public:

			Math::Vec4 Position;
			UniquePointer<float> Varyings;
			UniquePointer<uint8_t> Flats;

			Vertex();
			Vertex(const Vertex& _Other);
			Vertex(Vertex&& _Other) noexcept;
			~Vertex();

			Vertex& MixThis(const Vertex& _AVertex, const Vertex& _BVertex, const float _Percentage);

			const Vertex operator* (const float _Value) const;
			Vertex& operator*= (const float _Value);
			const Vertex operator/ (const float _Value) const;
			Vertex& operator/= (const float _Value);

			Vertex& operator= (const Vertex& _Other);
			Vertex& operator= (Vertex&& _Other) noexcept;

			static const Vertex Mix(const Vertex& _AVertex, const Vertex& _BVertex, const float _Percentage);

		};

		class BFW_API GeometryShaderOutput
		{

		public:

			GeometryShaderOutput();
			GeometryShaderOutput(const GeometryShaderOutput& _Other);
			GeometryShaderOutput(GeometryShaderOutput&& _Other) noexcept;
			~GeometryShaderOutput();

			void EmitVertex(const Vertex& _Vertex);
			void EndPrimitive();

			GeometryShaderOutput& operator= (const GeometryShaderOutput& _Other);
			GeometryShaderOutput& operator= (GeometryShaderOutput&& _Other) noexcept;

		private:

			friend Context;

			Vector<Vertex> EmittedVertices;
			Vector<size_t> EmittedPrimitives;

		};

		class BFW_API Uniform
		{

		public:

			Uniform();
			Uniform(const Uniform& _Other);
			Uniform(Uniform&& _Other) noexcept;
			~Uniform();

			void Set1f(const float _XVal);
			void Set2f(const float _XVal, const float _YVal);
			void Set3f(const float _XVal, const float _YVal, const float _ZVal);
			void Set4f(const float _XVal, const float _YVal, const float _ZVal, const float _WVal);

			void Set1i(const int32_t _XVal);
			void Set2i(const int32_t _XVal, const int32_t _YVal);
			void Set3i(const int32_t _XVal, const int32_t _YVal, const int32_t _ZVal);
			void Set4i(const int32_t _XVal, const int32_t _YVal, const int32_t _ZVal, const int32_t _WVal);

			void Set1ui(const uint32_t _XVal);
			void Set2ui(const uint32_t _XVal, const uint32_t _YVal);
			void Set3ui(const uint32_t _XVal, const uint32_t _YVal, const uint32_t _ZVal);
			void Set4ui(const uint32_t _XVal, const uint32_t _YVal, const uint32_t _ZVal, const uint32_t _WVal);

			void Set2m(const float* _Data);
			void Set3m(const float* _Data);
			void Set4m(const float* _Data);

			void Setui64(const uint64_t _UInt64);

			const float& Get1f() const;
			const Math::Vec2& Get2f() const;
			const Math::Vec3& Get3f() const;
			const Math::Vec4& Get4f() const;

			const int32_t& Get1i() const;
			const int32_t* Get2i() const;
			const int32_t* Get3i() const;
			const int32_t* Get4i() const;

			const uint32_t& Get1ui() const;
			const uint32_t* Get2ui() const;
			const uint32_t* Get3ui() const;
			const uint32_t* Get4ui() const;

			const Math::Mat2& Get2m() const;
			const Math::Mat3& Get3m() const;
			const Math::Mat4& Get4m() const;

			const uint64_t& Getui64() const;

			Uniform& operator= (const Uniform& _Other);
			Uniform& operator= (Uniform&& _Other) noexcept;

		private:

			float Floats[16];
			int32_t Ints[4];
			uint32_t UInts[4];
			uint64_t UInt64;

		};

		class BFW_API Program
		{

		public:

			VertexShaderFnc VertexShader;
			GeometryShaderFnc GeometryShader;
			FragmentShaderFnc FragmentShader;
			size_t ThreadsCountVertexShader;
			size_t ThreadsCountGeometryShader;
			size_t ThreadsCountFragmentShader;
			uint8_t GeometryShaderInShapeType;
			uint8_t GeometryShaderOutShapeType;
			size_t VaryingsVertexToGeometry;
			size_t FlatsVertexToGeometry;
			size_t VaryingsGeometryToFragment;
			size_t FlatsGeometryToFragment;
			Vector<BFW_STRING_TYPE_A> UniformBlocks;
			Trie<Uniform, BFW_CHAR_TYPE_A> Uniforms;
			Trie<size_t, BFW_CHAR_TYPE_A> UniformBlockBindings;

			Program();
			Program(const VertexShaderFnc _VertexShader, const GeometryShaderFnc _GeometryShader, const FragmentShaderFnc _FragmentShader, const size_t _ThreadsCountVertexShader, const size_t _ThreadsCountGeometryShader, const size_t _ThreadsCountFragmentShader, const uint8_t _GeometryShaderInShapeType, const uint8_t _GeometryShaderOutShapeType, const size_t _VaryingsVertexToGeometry, const size_t _FlatsVertexToGeometry, const size_t _VaryingsGeometryToFragment, const size_t _FlatsGeometryToFragment, const Vector<BFW_STRING_TYPE_A>& _UniformBlocks, const Vector<size_t>& _UniformBlockBindings);
			Program(const Program& _Other);
			Program(Program&& _Other) noexcept;
			~Program();

			const bool IsValid() const;

			Program& operator= (const Program& _Other);
			Program& operator= (Program&& _Other) noexcept;

		};

		class BFW_API Texture
		{

		public:

			virtual const Math::Vec4 Sample(const Math::Vec2& _TextureCoords, const float _MipLevel = 0.0f) const = 0;

		protected:

			Texture();
			Texture(const Texture& _Other);
			Texture(Texture&& _Other) noexcept;
			virtual ~Texture();

			Texture& operator= (const Texture& _Other);
			Texture& operator= (Texture&& _Other) noexcept;

		};

		class BFW_API TextureSDR : public Texture
		{

		public:

			TextureSDR();
			TextureSDR(const TextureSDR& _Other);
			TextureSDR(TextureSDR&& _Other) noexcept;
			~TextureSDR();

			void Data(const size_t _Level, const size_t _Width, const size_t _Height, const size_t _ChannelsCount, const uint8_t* _Data);
			void FilteringTypes(const uint8_t _XFilteringType, const uint8_t _YFilteringType, const uint8_t _ZFilteringType);
			void WrappingTypes(const uint8_t _XWrappingType, const uint8_t _YWrappingType);

			const Math::Vec4 Sample(const Math::Vec2& _TextureCoords, const float _MipLevel = 0.0f) const override;

			TextureSDR& operator= (const TextureSDR& _Other);
			TextureSDR& operator= (TextureSDR&& _Other) noexcept;

		private:

			friend CubeTextureSDR;
			friend FrameBuffer;
			friend Context;
			friend Assets::CubeBitMap;

			Vector<Assets::BitMap> TextureChain;
			uint8_t XFilteringType;
			uint8_t YFilteringType;
			uint8_t ZFilteringType;
			uint8_t XWrappingType;
			uint8_t YWrappingType;
			bool FilteringTypeSet;
			bool WrappingTypeSet;

		};

		class BFW_API TextureHDR : public Texture
		{

		public:

			TextureHDR();
			TextureHDR(const TextureHDR& _Other);
			TextureHDR(TextureHDR&& _Other) noexcept;
			~TextureHDR();

			void Data(const size_t _Level, const size_t _Width, const size_t _Height, const size_t _ChannelsCount, const float* _Data);
			void FilteringTypes(const uint8_t _XFilteringType, const uint8_t _YFilteringType, const uint8_t _ZFilteringType);
			void WrappingTypes(const uint8_t _XWrappingType, const uint8_t _YWrappingType);

			const Math::Vec4 Sample(const Math::Vec2& _TextureCoords, const float _MipLevel = 0.0f) const override;

			TextureHDR& operator= (const TextureHDR& _Other);
			TextureHDR& operator= (TextureHDR&& _Other) noexcept;

		private:

			friend CubeTextureHDR;
			friend FrameBuffer;
			friend Context;
			friend Assets::CubeHdr;

			Vector<Assets::Hdr> TextureChain;
			uint8_t XFilteringType;
			uint8_t YFilteringType;
			uint8_t ZFilteringType;
			uint8_t XWrappingType;
			uint8_t YWrappingType;
			bool FilteringTypeSet;
			bool WrappingTypeSet;

		};

		class BFW_API CubeTexture
		{

		public:

			virtual const Math::Vec4 Sample(const Math::Vec3& _Direction, const float _MipLevel = 0.0f) const = 0;

		protected:

			CubeTexture();
			CubeTexture(const CubeTexture& _Other);
			CubeTexture(CubeTexture&& _Other) noexcept;
			virtual ~CubeTexture();

			CubeTexture& operator= (const CubeTexture& _Other);
			CubeTexture& operator= (CubeTexture&& _Other) noexcept;

		};

		class BFW_API CubeTextureSDR : public CubeTexture
		{

		public:

			CubeTextureSDR();
			CubeTextureSDR(const CubeTextureSDR& _Other);
			CubeTextureSDR(CubeTextureSDR&& _Other) noexcept;
			~CubeTextureSDR();

			void Data(const size_t _Face, const size_t _Level, const size_t _Width, const size_t _Height, const size_t _ChannelsCount, const uint8_t* _Data);
			void FilteringTypes(const uint8_t _XFilteringType, const uint8_t _YFilteringType, const uint8_t _ZFilteringType);

			const Math::Vec4 Sample(const Math::Vec3& _Direction, const float _MipLevel = 0.0f) const override;

			CubeTextureSDR& operator= (const CubeTextureSDR& _Other);
			CubeTextureSDR& operator= (CubeTextureSDR&& _Other) noexcept;

		private:

			friend FrameBuffer;
			friend Context;

			Vector<TextureSDR> Textures;

		};

		class BFW_API CubeTextureHDR : public CubeTexture
		{

		public:

			CubeTextureHDR();
			CubeTextureHDR(const CubeTextureHDR& _Other);
			CubeTextureHDR(CubeTextureHDR&& _Other) noexcept;
			~CubeTextureHDR();

			void Data(const size_t _Face, const size_t _Level, const size_t _Width, const size_t _Height, const size_t _ChannelsCount, const float* _Data);
			void FilteringTypes(const uint8_t _XFilteringType, const uint8_t _YFilteringType, const uint8_t _ZFilteringType);

			const Math::Vec4 Sample(const Math::Vec3& _Direction, const float _MipLevel = 0.0f) const override;

			CubeTextureHDR& operator= (const CubeTextureHDR& _Other);
			CubeTextureHDR& operator= (CubeTextureHDR&& _Other) noexcept;

		private:

			friend FrameBuffer;
			friend Context;

			Vector<TextureHDR> Textures;

		};

		class BFW_API FrameBuffer
		{

		public:

			FrameBuffer();
			FrameBuffer(const FrameBuffer& _Other);
			FrameBuffer(FrameBuffer&& _Other) noexcept;
			~FrameBuffer();

			void AttachColorSDR(TextureSDR& _Texture, const size_t _Level);
			void AttachColorHDR(TextureHDR& _Texture, const size_t _Level);
			void AttachColorCubeSDR(CubeTextureSDR& _Texture, const size_t _Face, const size_t _Level);
			void AttachColorCubeHDR(CubeTextureHDR& _Texture, const size_t _Face, const size_t _Level);
			void AttachDepth(TextureHDR& _Texture, const size_t _Level);
			void DetachColor();
			void DetachDepth();

			const bool IsValid() const;

			void ReadSDR(const intptr_t _PositionX, const intptr_t _PositionY, const size_t _Width, const size_t _Height, const size_t _ChannelsCount, uint8_t* _Data);
			void ReadHDR(const intptr_t _PositionX, const intptr_t _PositionY, const size_t _Width, const size_t _Height, const size_t _ChannelsCount, float* _Data);
			void ReadDepth(const intptr_t _PositionX, const intptr_t _PositionY, const size_t _Width, const size_t _Height, float* _Data);

			FrameBuffer& operator= (const FrameBuffer& _Other);
			FrameBuffer& operator= (FrameBuffer&& _Other) noexcept;

		private:

			friend Context;

			TextureSDR* ColorSDR;
			TextureHDR* ColorHDR;
			TextureHDR* Depth;
			size_t ColorMip;
			size_t DepthMip;

		};

		class BFW_API Context
		{

		public:

			Context();
			Context(const Context& _Other);
			Context(Context&& _Other) noexcept;
			~Context();

			void Clear(FrameBuffer& _FBO);
			void ClearColor(FrameBuffer& _FBO);
			void ClearDepth(FrameBuffer& _FBO);

			void DrawArrays(const uint8_t _ShapeType, const uint32_t _First, const size_t _Count, const size_t _InstanceCount, const VertexArray& _VAO, const Program& _Program, FrameBuffer& _FBO, const Vector<ShareGroup>& _ShareGroups);
			void DrawElements(const uint8_t _ShapeType, const size_t _Count, const void* _Indices, const size_t _InstanceCount, const VertexArray& _VAO, const Program& _Program, FrameBuffer& _FBO, const Vector<ShareGroup>& _ShareGroups);

			const Math::Vec4 Sample(const uint64_t _GUID, const Vector<ShareGroup>& _ShareGroups, const Math::Vec2& _TextureCoords, const float _MipLevel = 0.0f) const;
			const Math::Vec4 Sample(const uint64_t _GUID, const Vector<ShareGroup>& _ShareGroups, const Math::Vec3& _Direction, const float _MipLevel = 0.0f) const;

			void SetClearColorValue(const float _XVal, const float _YVal, const float _ZVal, const float _WVal);
			void SetClearDepthValue(const float _ClearDepthValue);

			void SetViewPort(const intptr_t _ViewPortX, const intptr_t _ViewPortY, const size_t _ViewPortWidth, const size_t _ViewPortHeight);

			const bool SetCullingType(const uint8_t _CullingType);
			const bool SetDepthTestingType(const uint8_t _DepthTestingType);
			const bool SetBlendingType(const uint8_t _BlendingType);

			void SetPointSize(const float _PointSize);
			void SetLineWidth(const float _LineWidth);

			void SetTextureGUID(const Texture* _Texture, const uint64_t _GUID);
			void SetCubeTextureGUID(const CubeTexture* _Texture, const uint64_t _GUID);

			void SetUniformBufferBinding(const size_t _Slot, const UniformBuffer* _UniformBufferBinding, const size_t _UniformBufferBindingOffset, const size_t _UniformBufferBindingSize);

			Context& operator= (const Context& _Other);
			Context& operator= (Context&& _Other) noexcept;

		private:

			const Trie<Vertex> VertexPass(const VertexArray& _VAO, const IndexBuffer& _IBO, const uint32_t _First, const Program& _Program, const Vector<const void*>& _UniformBuffers, const size_t _Instance, const Vector<ShareGroup>& _ShareGroups);
			const Vector<Shape> GeometryPass(const uint8_t _ShapeType, uint8_t& _NewShapeType, const Trie<Vertex>& _Vertices, const IndexBuffer& _IBO, const Program& _Program, const Vector<const void*>& _UniformBuffers, const size_t _Instance, const Vector<ShareGroup>& _ShareGroups);
			const Vector<Shape> ClippingPass(const uint8_t _ShapeType, Vector<Shape>& _Shapes);
			const Vector<bool> CullingPass(const uint8_t _ShapeType, const Vector<Shape>& _Shapes);
			void RasterizingPass(const uint8_t _ShapeType, const Vector<Shape>& _Shapes, const Vector<bool>& _ValidShapes, const Program& _Program, const Vector<const void*>& _UniformBuffers, FrameBuffer& _FBO, const size_t _Instance, const Vector<ShareGroup>& _ShareGroups);

			Math::Vec4 ClearColorValue;
			float ClearDepthValue;

			intptr_t ViewPortX;
			intptr_t ViewPortY;
			size_t ViewPortWidth;
			size_t ViewPortHeight;

			uint8_t CullingType;
			uint8_t DepthTestingType;
			uint8_t BlendingType;

			float PointSize;
			float LineWidth;

			Vector<uint64_t> TextureGUIDs;
			Trie<const Texture*> Textures;
			Vector<uint64_t> CubeTextureGUIDs;
			Trie<const CubeTexture*> CubeTextures;

			Vector<const UniformBuffer*> UniformBufferBindings;
			Vector<size_t> UniformBufferBindingOffsets;

		};

		class BFW_API VAOStorage : public Storage<VertexArray>
		{

		public:

			Vector<SharedPointer<VBOStorage, false>> VBOs;
			SharedPointer<IBOStorage, false> IBO;

			VAOStorage(ContextStorage* _Owner = nullptr);
			VAOStorage(const VAOStorage& _Other) = delete;
			VAOStorage(VAOStorage&& _Other) noexcept;
			~VAOStorage();

			VAOStorage& operator= (const VAOStorage& _Other) = delete;
			VAOStorage& operator= (VAOStorage&& _Other) noexcept;

		};

		class BFW_API ProgramStorage : public Storage<Program>
		{

		public:

#ifdef BFW_WINDOWS_PLATFORM

			HMODULE Handle;

#endif

#ifdef BFW_LINUX_PLATFORM

			void* Handle;

#endif

#ifdef BFW_ESP32_PLATFORM

			Trie<void*> Handle;

#endif

			ProgramStorage(ContextStorage* _Owner = nullptr);
			ProgramStorage(const ProgramStorage& _Other) = delete;
			ProgramStorage(ProgramStorage&& _Other) noexcept;
			~ProgramStorage();

			ProgramStorage& operator= (const ProgramStorage& _Other) = delete;
			ProgramStorage& operator= (ProgramStorage&& _Other) noexcept;

			const bool Load(const BFW_CHAR_TYPE* _Lib);
			const Program* GetProgramData(const BFW_CHAR_TYPE* _NameSpace);
			void Unload();

		};

		class BFW_API FBOStorage : public Storage<FrameBuffer>
		{

		public:

			SharedPointer<TextureSDRStorage, false> ColorSDR;
			SharedPointer<TextureHDRStorage, false> ColorHDR;
			SharedPointer<CubeTextureSDRStorage, false> CubeColorSDR;
			SharedPointer<CubeTextureHDRStorage, false> CubeColorHDR;
			SharedPointer<TextureHDRStorage, false> Depth;

			FBOStorage(ContextStorage* _Owner = nullptr);
			FBOStorage(const FBOStorage& _Other) = delete;
			FBOStorage(FBOStorage&& _Other) noexcept;
			~FBOStorage();

			FBOStorage& operator= (const FBOStorage& _Other) = delete;
			FBOStorage& operator= (FBOStorage&& _Other) noexcept;

		};

		class BFW_API ContextStorage : public Storage<Context>
		{

		public:

			Vector<uint64_t> TextureSDRsGUIDs;
			Trie<SharedPointer<TextureSDRStorage, false>> TextureSDRs;
			Vector<uint64_t> TextureHDRsGUIDs;
			Trie<SharedPointer<TextureHDRStorage, false>> TextureHDRs;
			Vector<uint64_t> CubeTextureSDRsGUIDs;
			Trie<SharedPointer<CubeTextureSDRStorage, false>> CubeTextureSDRs;
			Vector<uint64_t> CubeTextureHDRsGUIDs;
			Trie<SharedPointer<CubeTextureHDRStorage, false>> CubeTextureHDRs;
			Vector<SharedPointer<UBOStorage, false>> UniformBufferBindings;

			ContextStorage(ContextStorage* _Owner = nullptr);
			ContextStorage(const ContextStorage& _Other) = delete;
			ContextStorage(ContextStorage&& _Other) noexcept;
			~ContextStorage();

			ContextStorage& operator= (const ContextStorage& _Other) = delete;
			ContextStorage& operator= (ContextStorage&& _Other) noexcept;

		};

		class BFW_API Driver
		{

		public:

			const uint64_t GenerateVertexBuffer();
			void DeleteVertexBuffer(const uint64_t _GUID);
			void BindVertexBuffer(const uint64_t _GUID);
			void VertexBufferData(const size_t _Size, const uint8_t* _Data);
			void VertexBufferSubData(const size_t _Offset, const size_t _Size, const uint8_t* _Data);

			const uint64_t GenerateIndexBuffer();
			void DeleteIndexBuffer(const uint64_t _GUID);
			void BindIndexBuffer(const uint64_t _GUID);
			void IndexBufferData(const size_t _Size, const uint32_t* _Data);
			void IndexBufferSubData(const size_t _Offset, const size_t _Size, const uint32_t* _Data);

			const uint64_t GenerateUniformBuffer();
			void DeleteUniformBuffer(const uint64_t _GUID);
			void BindUniformBuffer(const uint64_t _GUID);
			void UniformBufferData(const size_t _Size, const uint8_t* _Data);
			void UniformBufferSubData(const size_t _Offset, const size_t _Size, const uint8_t* _Data);

			const uint64_t GenerateVertexArray();
			void DeleteVertexArray(const uint64_t _GUID);
			void BindVertexArray(const uint64_t _GUID);
			void EnableVertexAttributeArray(const size_t _Index);
			void DisableVertexAttributeArray(const size_t _Index);
			void VertexAttributePointer(const size_t _Index, const size_t _Count, const uint8_t _DataType, const bool _Normalize, const size_t _Stride, const size_t _Offset);

			const uint64_t GenerateProgram();
			void DeleteProgram(const uint64_t _GUID);
			void BindProgram(const uint64_t _GUID);
			void LinkProgram(const Program& _ProgramData, const uint64_t _GUID);
			void LinkProgram(const BFW_CHAR_TYPE* _Lib, const BFW_CHAR_TYPE* _NameSpace, const uint64_t _GUID);
			const bool ValidateProgram(const uint64_t _GUID);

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

			const uint64_t GenerateTextureSDR();
			void DeleteTextureSDR(const uint64_t _GUID);
			void BindTextureSDR(const uint64_t _GUID);
			void TextureSDRData(const size_t _Level, const size_t _Width, const size_t _Height, const size_t _ChannelsCount, const uint8_t* _Data);
			void TextureSDRFilteringTypes(const uint8_t _XFilteringType, const uint8_t _YFilteringType, const uint8_t _ZFilteringType);
			void TextureSDRWrappingTypes(const uint8_t _XWrappingType, const uint8_t _YWrappingType);

			const uint64_t GenerateTextureHDR();
			void DeleteTextureHDR(const uint64_t _GUID);
			void BindTextureHDR(const uint64_t _GUID);
			void TextureHDRData(const size_t _Level, const size_t _Width, const size_t _Height, const size_t _ChannelsCount, const float* _Data);
			void TextureHDRFilteringTypes(const uint8_t _XFilteringType, const uint8_t _YFilteringType, const uint8_t _ZFilteringType);
			void TextureHDRWrappingTypes(const uint8_t _XWrappingType, const uint8_t _YWrappingType);

			const uint64_t GenerateCubeTextureSDR();
			void DeleteCubeTextureSDR(const uint64_t _GUID);
			void BindCubeTextureSDR(const uint64_t _GUID);
			void CubeTextureSDRData(const size_t _Face, const size_t _Level, const size_t _Width, const size_t _Height, const size_t _ChannelsCount, const uint8_t* _Data);
			void CubeTextureSDRFilteringTypes(const uint8_t _XFilteringType, const uint8_t _YFilteringType, const uint8_t _ZFilteringType);

			const uint64_t GenerateCubeTextureHDR();
			void DeleteCubeTextureHDR(const uint64_t _GUID);
			void BindCubeTextureHDR(const uint64_t _GUID);
			void CubeTextureHDRData(const size_t _Face, const size_t _Level, const size_t _Width, const size_t _Height, const size_t _ChannelsCount, const float* _Data);
			void CubeTextureHDRFilteringTypes(const uint8_t _XFilteringType, const uint8_t _YFilteringType, const uint8_t _ZFilteringType);

			const uint64_t GenerateFrameBuffer();
			void DeleteFrameBuffer(const uint64_t _GUID);
			void BindFrameBuffer(const uint64_t _GUID);
			void FrameBufferAttachColorSDR(const uint64_t _Texture, const size_t _Level);
			void FrameBufferAttachColorHDR(const uint64_t _Texture, const size_t _Level);
			void FrameBufferAttachColorCubeSDR(const uint64_t _Texture, const size_t _Face, const size_t _Level);
			void FrameBufferAttachColorCubeHDR(const uint64_t _Texture, const size_t _Face, const size_t _Level);
			void FrameBufferAttachDepth(const uint64_t _Texture, const size_t _Level);
			void FrameBufferDetachColor();
			void FrameBufferDetachDepth();
			const bool FrameBufferIsValid();
			void FrameBufferReadSDR(const intptr_t _PositionX, const intptr_t _PositionY, const size_t _Width, const size_t _Height, const size_t _ChannelsCount, uint8_t* _Data);
			void FrameBufferReadHDR(const intptr_t _PositionX, const intptr_t _PositionY, const size_t _Width, const size_t _Height, const size_t _ChannelsCount, float* _Data);
			void FrameBufferReadDepth(const intptr_t _PositionX, const intptr_t _PositionY, const size_t _Width, const size_t _Height, float* _Data);

			const uint64_t GenerateContext(const uint64_t _Parent);
			void DeleteContext(const uint64_t _GUID);
			const bool BindContext(const uint64_t _GUID);
			const uint64_t GetBoundContext();
			void Clear();
			void ClearColor();
			void ClearDepth();
			void DrawArrays(const uint8_t _ShapeType, const uint32_t _First, const size_t _Count, const size_t _InstanceCount);
			void DrawElements(const uint8_t _ShapeType, const size_t _Count, const void* _Indices, const size_t _InstanceCount);
			void SetClearColorValue(const float _XVal, const float _YVal, const float _ZVal, const float _WVal);
			void SetClearDepthValue(const float _ClearDepthValue);
			void SetViewPort(const intptr_t _ViewPortX, const intptr_t _ViewPortY, const size_t _ViewPortWidth, const size_t _ViewPortHeight);
			const bool SetCullingType(const uint8_t _CullingType);
			const bool SetDepthTestingType(const uint8_t _DepthTestingType);
			const bool SetBlendingType(const uint8_t _BlendingType);
			void SetPointSize(const float _PointSize);
			void SetLineWidth(const float _LineWidth);
			void SetTextureSDRGUID(const uint64_t _Texture, const uint64_t _GUID);
			void SetTextureHDRGUID(const uint64_t _Texture, const uint64_t _GUID);
			void SetCubeTextureSDRGUID(const uint64_t _Texture, const uint64_t _GUID);
			void SetCubeTextureHDRGUID(const uint64_t _Texture, const uint64_t _GUID);
			void SetUniformBufferBinding(const size_t _Slot, const uint64_t _UniformBufferBinding, const size_t _UniformBufferBindingOffset, const size_t _UniformBufferBindingSize);

			static Driver& GetInstance();
			static const bool GetLastError();

		private:

			Driver();
			Driver(const Driver& _Other) = delete;
			Driver(Driver&& _Other) noexcept = delete;
			~Driver();

			Driver& operator= (const Driver& _Other) = delete;
			Driver& operator= (Driver&& _Other) noexcept = delete;

			std::mutex* VBOsMutex;
			Trie<SharedPointer<VBOStorage, false>> VBOs;
			Vector<uint64_t> VBOsGUIDs;

			std::mutex* IBOsMutex;
			Trie<SharedPointer<IBOStorage, false>> IBOs;
			Vector<uint64_t> IBOsGUIDs;

			std::mutex* UBOsMutex;
			Trie<SharedPointer<UBOStorage, false>> UBOs;
			Vector<uint64_t> UBOsGUIDs;

			std::mutex* VAOsMutex;
			Trie<SharedPointer<VAOStorage, false>> VAOs;
			Vector<uint64_t> VAOsGUIDs;

			std::mutex* ProgramsMutex;
			Trie<SharedPointer<ProgramStorage, false>> Programs;
			Vector<uint64_t> ProgramsGUIDs;

			std::mutex* TextureSDRsMutex;
			Trie<SharedPointer<TextureSDRStorage, false>> TextureSDRs;
			Vector<uint64_t> TextureSDRsGUIDs;

			std::mutex* TextureHDRsMutex;
			Trie<SharedPointer<TextureHDRStorage, false>> TextureHDRs;
			Vector<uint64_t> TextureHDRsGUIDs;

			std::mutex* CubeTextureSDRsMutex;
			Trie<SharedPointer<CubeTextureSDRStorage, false>> CubeTextureSDRs;
			Vector<uint64_t> CubeTextureSDRsGUIDs;

			std::mutex* CubeTextureHDRsMutex;
			Trie<SharedPointer<CubeTextureHDRStorage, false>> CubeTextureHDRs;
			Vector<uint64_t> CubeTextureHDRsGUIDs;

			std::mutex* FBOsMutex;
			Trie<SharedPointer<FBOStorage, false>> FBOs;
			Vector<uint64_t> FBOsGUIDs;

			std::mutex* ContextsMutex;
			Trie<SharedPointer<ContextStorage, false>> Contexts;
			Vector<uint64_t> ContextsGUIDs;

			std::mutex* ShareGroupsMutex;
			Vector<ShareGroup> ShareGroups;

		};

	}

}



#endif
