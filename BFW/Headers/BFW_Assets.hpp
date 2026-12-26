#ifndef BFW_Assets_hpp

#define BFW_Assets_hpp



#include "BFW.hpp"



namespace BFW
{

	namespace Assets
	{

		class BFW_API FileContent
		{

		public:

			FileContent();
			FileContent(const FileContent& _Other);
			FileContent(FileContent&& _Other) noexcept;
			~FileContent();

			const bool Create(const size_t _Length);

			const bool Load(std::ifstream& _File);
			const bool Load(std::fstream& _File);

#ifdef BFW_WINDOWS_PLATFORM

			const bool Load(const size_t _ResourceType, const size_t _ResourceId);

#endif

			void Destroy();

			const bool Save(std::ofstream& _File) const;
			const bool Save(std::fstream& _File) const;

			const uint64_t Hash() const;

			uint8_t* GetData();
			const uint8_t* GetData() const;
			const size_t GetLength() const;

			explicit operator uint8_t* ();
			explicit operator const uint8_t* () const;

			uint8_t& operator* ();
			const uint8_t& operator* () const;

			uint8_t& operator[] (const size_t _Index);
			const uint8_t& operator[] (const size_t _Index) const;

			FileContent& operator= (const FileContent& _Other);
			FileContent& operator= (FileContent&& _Other) noexcept;

		private:

			uint8_t* Data;
			size_t Length;

		};

		class BFW_API BitMap
		{

		public:

			BitMap();
			BitMap(const BitMap& _Other);
			BitMap(BitMap&& _Other) noexcept;
			~BitMap();

			const bool Create(const size_t _Width, const size_t _Height, const size_t _ChannelsCount = 4);
			const bool Load(const FileContent& _FileContent, const bool _Flip = true);
			void Destroy();
			const bool CreateTexture(const Graphics::Context& _Context, std::mutex* _ContextMutex);

			const FileContent Save(const bool _Flip = true) const;

			uint8_t* GetData();
			const uint8_t* GetData() const;
			const size_t GetChannelsCount() const;
			const size_t GetWidth() const;
			const size_t GetHeight() const;
			Graphics::TextureSDR& GetTexture();
			const Graphics::TextureSDR& GetTexture() const;

			explicit operator uint8_t* ();
			explicit operator const uint8_t* () const;

			uint8_t& operator* ();
			const uint8_t& operator* () const;

			uint8_t* operator[] (const size_t _PositionY);
			const uint8_t* operator[] (const size_t _PositionY) const;

			BitMap& operator= (const BitMap& _Other);
			BitMap& operator= (BitMap&& _Other) noexcept;

		private:

			uint8_t* Data;
			size_t ChannelsCount;
			size_t Width;
			size_t Height;
			Graphics::TextureSDR Texture;
			const Graphics::Context* Context;
			std::mutex* ContextMutex;

		};

		class BFW_API Hdr
		{

		public:

			Hdr();
			Hdr(const Hdr& _Other);
			Hdr(Hdr&& _Other) noexcept;
			~Hdr();

			const bool Create(const size_t _Width, const size_t _Height, const size_t _ChannelsCount = 4);
			const bool Load(const FileContent& _FileContent, const bool _Flip = true);
			void Destroy();
			const bool CreateTexture(const Graphics::Context& _Context, std::mutex* _ContextMutex);

			const FileContent Save(const bool _Flip = true) const;

			float* GetData();
			const float* GetData() const;
			const size_t GetChannelsCount() const;
			const size_t GetWidth() const;
			const size_t GetHeight() const;
			Graphics::TextureHDR& GetTexture();
			const Graphics::TextureHDR& GetTexture() const;

			explicit operator float* ();
			explicit operator const float* () const;

			float& operator* ();
			const float& operator* () const;

			float* operator[] (const size_t _PositionY);
			const float* operator[] (const size_t _PositionY) const;

			Hdr& operator= (const Hdr& _Other);
			Hdr& operator= (Hdr&& _Other) noexcept;

		private:

			float* Data;
			size_t ChannelsCount;
			size_t Width;
			size_t Height;
			Graphics::TextureHDR Texture;
			const Graphics::Context* Context;
			std::mutex* ContextMutex;

		};

		class BFW_API CubeBitMap
		{

		public:

			CubeBitMap();
			CubeBitMap(const CubeBitMap& _Other);
			CubeBitMap(CubeBitMap&& _Other) noexcept;
			~CubeBitMap();

			const bool Create(const size_t _Size, const size_t _ChannelsCount = 4);
			const bool Load(const FileContent& _FileContent);
			const bool CompileHDRi(const size_t _Size, const BitMap& _HDRi);
			void Destroy();
			const bool CreateTexture(const Graphics::Context& _Context, std::mutex* _ContextMutex);

			const FileContent Save() const;

			uint8_t* GetData(const size_t _Face);
			const uint8_t* GetData(const size_t _Face) const;
			const size_t GetChannelsCount() const;
			const size_t GetSize() const;
			Graphics::CubeTextureSDR& GetTexture();
			const Graphics::CubeTextureSDR& GetTexture() const;

			BitMap& operator[] (const size_t _Face);
			const BitMap& operator[] (const size_t _Face) const;

			CubeBitMap& operator= (const CubeBitMap& _Other);
			CubeBitMap& operator= (CubeBitMap&& _Other) noexcept;

		private:

			Vector<BitMap> Images;
			size_t ChannelsCount;
			size_t Size;
			Graphics::CubeTextureSDR Texture;
			const Graphics::Context* Context;
			std::mutex* ContextMutex;

		};

		class BFW_API CubeHdr
		{

		public:

			CubeHdr();
			CubeHdr(const CubeHdr& _Other);
			CubeHdr(CubeHdr&& _Other) noexcept;
			~CubeHdr();

			const bool Create(const size_t _Size, const size_t _ChannelsCount = 4);
			const bool Load(const FileContent& _FileContent);
			const bool CompileHDRi(const size_t _Size, const Hdr& _HDRi);
			void Destroy();
			const bool CreateTexture(const Graphics::Context& _Context, std::mutex* _ContextMutex);

			const FileContent Save() const;

			float* GetData(const size_t _Face);
			const float* GetData(const size_t _Face) const;
			const size_t GetChannelsCount() const;
			const size_t GetSize() const;
			Graphics::CubeTextureHDR& GetTexture();
			const Graphics::CubeTextureHDR& GetTexture() const;

			Hdr& operator[] (const size_t _Face);
			const Hdr& operator[] (const size_t _Face) const;

			CubeHdr& operator= (const CubeHdr& _Other);
			CubeHdr& operator= (CubeHdr&& _Other) noexcept;

		private:

			Vector<Hdr> Images;
			size_t ChannelsCount;
			size_t Size;
			Graphics::CubeTextureHDR Texture;
			const Graphics::Context* Context;
			std::mutex* ContextMutex;

		};

#pragma pack(push, 1)

		struct BFW_API WaveFormat
		{

			uint16_t FormatTag;
			uint16_t Channels;
			uint32_t SamplesPerSec;
			uint32_t AvgBytesPerSec;
			uint16_t BlockAlign;
			uint16_t BitsPerSample;

			WaveFormat();
			WaveFormat(const WaveFormat& _Other) = default;
			WaveFormat(WaveFormat&& _Other) noexcept;
			WaveFormat& operator= (const WaveFormat& _Other) = default;
			WaveFormat& operator= (WaveFormat&& _Other) noexcept;

		};

#pragma pack(pop)

		class BFW_API Wave
		{

		public:

			Wave();
			Wave(const Wave& _Other);
			Wave(Wave&& _Other) noexcept;
			~Wave();

			const bool Create(const WaveFormat& _Info, const size_t _Size);
			const bool Load(const FileContent& _FileContent);
			void Destroy();

			const FileContent Save() const;

			const WaveFormat GetInfo() const;
			uint8_t* GetData8();
			const uint8_t* GetData8() const;
			int16_t* GetData16();
			const int16_t* GetData16() const;
			const size_t GetSize() const;

			explicit operator uint8_t* ();
			explicit operator const uint8_t* () const;

			uint8_t& operator* ();
			const uint8_t& operator* () const;

			uint8_t& operator[] (const size_t _Index);
			const uint8_t& operator[] (const size_t _Index) const;

			Wave& operator= (const Wave& _Other);
			Wave& operator= (Wave&& _Other) noexcept;

		private:

			WaveFormat Info;
			uint8_t* Data;
			size_t Size;

		};

		struct BFW_API Sprite
		{

			size_t UnitsX;
			size_t UnitsY;
			size_t OffsetX;
			size_t OffsetY;
			bool FlipX;
			bool FlipY;

			Sprite();
			Sprite(const size_t _UnitsX, const size_t _UnitsY, const size_t _OffsetX, const size_t _OffsetY, const bool _FlipX, const bool _FlipY);
			Sprite(const Sprite& _Other) = default;
			Sprite(Sprite&& _Other) noexcept;
			Sprite& operator= (const Sprite& _Other) = default;
			Sprite& operator= (Sprite&& _Other) noexcept;

		};

		class BFW_API TextureAtlas
		{

		public:

			TextureAtlas();
			TextureAtlas(const TextureAtlas& _Other);
			TextureAtlas(TextureAtlas&& _Other) noexcept;
			~TextureAtlas();

			const bool Create(const BFW_STRING_VIEW_TYPE& _Texture, const bool _TextureIsHDR, const size_t _UnitsX, const size_t _UnitsY);
			const bool Load(const FileContent& _FileContent, const BFW_CHAR_TYPE* _Path = nullptr, const BFW_CHAR_TYPE* _CurrentPath = nullptr);
			void Destroy();

			Sprite& Push(const BFW_CHAR_TYPE* _Name, const Sprite& _Data);
			Sprite& Emplace(const BFW_CHAR_TYPE* _Name, Sprite&& _Data);

			void Erase(const BFW_CHAR_TYPE* _Name);
			void Clear();

			const FileContent Save() const;

			const Vector<BFW_STRING_TYPE>& GetSpriteNames() const;

			Sprite* GetData(const BFW_CHAR_TYPE* _Name);
			const Sprite* GetData(const BFW_CHAR_TYPE* _Name) const;

			const BFW_STRING_TYPE& GetTexture() const;
			const bool GetTextureIsHdr() const;

			const size_t GetUnitsX() const;
			const size_t GetUnitsY() const;

			const Vector<BFW_STRING_TYPE> GetBitMaps() const;
			const Vector<BFW_STRING_TYPE> GetHdrs() const;

			Sprite& operator[] (const BFW_CHAR_TYPE* _Name);
			const Sprite& operator[] (const BFW_CHAR_TYPE* _Name) const;

			TextureAtlas& operator= (const TextureAtlas& _Other);
			TextureAtlas& operator= (TextureAtlas&& _Other) noexcept;

		private:

			Vector<BFW_STRING_TYPE> SpriteNames;
			Trie<Sprite> Sprites;
			BFW_STRING_TYPE Texture;
			bool TextureIsHDR;

			size_t UnitsX;
			size_t UnitsY;

		};

		struct BFW_API TriangleVertexData
		{

			Math::Vec4 Position;
			Math::Vec4 Color;
			Math::Vec3 Normal;
			Math::Vec3 Tangent;
			Math::Vec3 TextureCoords;

			TriangleVertexData();
			TriangleVertexData(const Math::Vec4& _Position, const Math::Vec4& _Color, const Math::Vec3& _Normal, const Math::Vec3& _Tangent, const Math::Vec3& _TextureCoords);
			TriangleVertexData(const TriangleVertexData& _Other) = default;
			TriangleVertexData(TriangleVertexData&& _Other) noexcept;
			TriangleVertexData& operator= (const TriangleVertexData& _Other) = default;
			TriangleVertexData& operator= (TriangleVertexData&& _Other) noexcept;

		};

		struct BFW_API TriangleIndexData
		{

			uint32_t IndexA;
			uint32_t IndexB;
			uint32_t IndexC;

			TriangleIndexData();
			TriangleIndexData(const uint32_t _IndexA, const uint32_t _IndexB, const uint32_t _IndexC);
			TriangleIndexData(const TriangleIndexData& _Other) = default;
			TriangleIndexData(TriangleIndexData&& _Other) noexcept;
			TriangleIndexData& operator= (const TriangleIndexData& _Other) = default;
			TriangleIndexData& operator= (TriangleIndexData&& _Other) noexcept;

		};

		struct BFW_API LineVertexData
		{

			Math::Vec4 Position;
			Math::Vec4 Color;
			Math::Vec3 TextureCoords;

			LineVertexData();
			LineVertexData(const Math::Vec4& _Position, const Math::Vec4& _Color, const Math::Vec3& _TextureCoords);
			LineVertexData(const LineVertexData& _Other) = default;
			LineVertexData(LineVertexData&& _Other) noexcept;
			LineVertexData& operator= (const LineVertexData& _Other) = default;
			LineVertexData& operator= (LineVertexData&& _Other) noexcept;

		};

		struct BFW_API LineIndexData
		{

			uint32_t IndexA;
			uint32_t IndexB;

			LineIndexData();
			LineIndexData(const uint32_t _IndexA, const uint32_t _IndexB);
			LineIndexData(const LineIndexData& _Other) = default;
			LineIndexData(LineIndexData&& _Other) noexcept;
			LineIndexData& operator= (const LineIndexData& _Other) = default;
			LineIndexData& operator= (LineIndexData&& _Other) noexcept;

		};

		class BFW_API Mesh
		{

		public:

			BFW_STRING_TYPE MaterialName;
			Vector<TriangleVertexData> TriangleVBO;
			Vector<TriangleIndexData> TriangleIBO;
			Vector<LineVertexData> LineVBO;
			Vector<LineIndexData> LineIBO;
			Graphics::VertexBuffer GPUTriangleVBO;
			Graphics::IndexBuffer GPUTriangleIBO;
			Graphics::VertexBuffer GPULineVBO;
			Graphics::IndexBuffer GPULineIBO;

			Mesh();
			Mesh(const Mesh& _Other);
			Mesh(Mesh&& _Other) noexcept;
			~Mesh();

			void GenerateUnitQuad();
			void GenerateUnitCube();
			const bool CreateMesh(const Graphics::Context& _Context, std::mutex* _ContextMutex);
			void Destroy();

			Mesh& operator= (const Mesh& _Other);
			Mesh& operator= (Mesh&& _Other) noexcept;

		private:

			const Graphics::Context* Context;
			std::mutex* ContextMutex;

		};

		class BFW_API WaveFrontObj
		{

		public:

			WaveFrontObj();
			WaveFrontObj(const WaveFrontObj& _Other);
			WaveFrontObj(WaveFrontObj&& _Other) noexcept;
			~WaveFrontObj();

			const bool Load(const FileContent& _FileContent, const BFW_CHAR_TYPE* _Path = nullptr, const BFW_CHAR_TYPE* _CurrentPath = nullptr);
			const bool CreateMeshes(const Graphics::Context& _Context, std::mutex* _ContextMutex);

			Mesh& Push(const BFW_CHAR_TYPE* _Name, const Mesh& _Data);
			Mesh& Emplace(const BFW_CHAR_TYPE* _Name, Mesh&& _Data);

			void Erase(const BFW_CHAR_TYPE* _Name);
			void Clear();

			const FileContent Save(const bool _SaveColors = false, const bool _SaveNormals = true, const bool _SaveTextureCoords = true, const bool _SaveMaterials = true) const;

			const Vector<BFW_STRING_TYPE>& GetMeshNames() const;

			Mesh* GetData(const BFW_CHAR_TYPE* _Name);
			const Mesh* GetData(const BFW_CHAR_TYPE* _Name) const;

			const Vector<BFW_STRING_TYPE> GetMaterialLibs() const;
			Vector<BFW_STRING_TYPE>& GetMaterialLibsRef();
			const Vector<BFW_STRING_TYPE>& GetMaterialLibsRef() const;

			Mesh& operator[] (const BFW_CHAR_TYPE* _Name);
			const Mesh& operator[] (const BFW_CHAR_TYPE* _Name) const;

			WaveFrontObj& operator= (const WaveFrontObj& _Other);
			WaveFrontObj& operator= (WaveFrontObj&& _Other) noexcept;

		private:

			Vector<BFW_STRING_TYPE> MeshNames;
			Trie<Mesh> Meshes;
			Vector<BFW_STRING_TYPE> MaterialLibs;

		};

		class BFW_API TextureSettings
		{

		public:

			bool BlendU;
			bool BlendV;
			bool Clamp;
			BFW_CHAR_TYPE_A Channel;
			float Boost;
			float Base;
			float Gain;
			Math::Vec3 Offset;
			Math::Vec3 Scale;
			Math::Vec3 Turbulence;
			size_t Resolution;
			float BumpMultiplier;
			BFW_STRING_TYPE ReflectionType;

			TextureSettings();
			TextureSettings(const TextureSettings& _Other);
			TextureSettings(TextureSettings&& _Other) noexcept;
			~TextureSettings();

			const bool IsValid() const;

			TextureSettings& operator= (const TextureSettings& _Other);
			TextureSettings& operator= (TextureSettings&& _Other) noexcept;

		};

		class BFW_API Material
		{

		public:

			Math::Vec3 Albedo;
			Math::Vec3 SpecularColor;
			float SpecularExponent;
			Math::Vec3 EmissionColor;
			float Roughness;
			float Metalness;
			float AmbientOcclusion;
			Math::Vec3 AmbientColor;
			float ThinFilm;
			float ThinFilmIOR;
			float Sheen;
			Math::Vec3 SheenColor;
			float ClearCoat;
			Math::Vec3 ClearCoatColor;
			float ClearCoatRoughness;
			float Anisotropy;
			float AnisotropyRotation;
			float Alpha;
			bool Halo;
			Math::Vec3 TransmissionFilter;
			float IndexOfRefraction;
			float Displacement;
			uint8_t IlluminationModel;
			Math::Vec3 Normal;
			Math::Vec3 Tangent;
			Math::Vec3 ClearCoatNormal;

			BFW_STRING_TYPE AlbedoTexture;
			BFW_STRING_TYPE SpecularColorTexture;
			BFW_STRING_TYPE SpecularExponentTexture;
			BFW_STRING_TYPE EmissionColorTexture;
			BFW_STRING_TYPE RoughnessTexture;
			BFW_STRING_TYPE MetalnessTexture;
			BFW_STRING_TYPE AmbientOcclusionTexture;
			BFW_STRING_TYPE AmbientColorTexture;
			BFW_STRING_TYPE ThinFilmTexture;
			BFW_STRING_TYPE SheenTexture;
			BFW_STRING_TYPE SheenColorTexture;
			BFW_STRING_TYPE ClearCoatTexture;
			BFW_STRING_TYPE ClearCoatColorTexture;
			BFW_STRING_TYPE ClearCoatRoughnessTexture;
			BFW_STRING_TYPE AnisotropyTexture;
			BFW_STRING_TYPE AnisotropyRotationTexture;
			BFW_STRING_TYPE AlphaTexture;
			BFW_STRING_TYPE TransmissionFilterTexture;
			BFW_STRING_TYPE DisplacementTexture;
			BFW_STRING_TYPE NormalTexture;
			BFW_STRING_TYPE TangentTexture;
			BFW_STRING_TYPE ClearCoatNormalTexture;
			BFW_STRING_TYPE DecalTexture;
			BFW_STRING_TYPE BumpTexture;
			Vector<BFW_STRING_TYPE> ReflectionTextures;

			TextureSettings AlbedoTextureSettings;
			TextureSettings SpecularColorTextureSettings;
			TextureSettings SpecularExponentTextureSettings;
			TextureSettings EmissionColorTextureSettings;
			TextureSettings RoughnessTextureSettings;
			TextureSettings MetalnessTextureSettings;
			TextureSettings AmbientOcclusionTextureSettings;
			TextureSettings AmbientColorTextureSettings;
			TextureSettings ThinFilmTextureSettings;
			TextureSettings SheenTextureSettings;
			TextureSettings SheenColorTextureSettings;
			TextureSettings ClearCoatTextureSettings;
			TextureSettings ClearCoatColorTextureSettings;
			TextureSettings ClearCoatRoughnessTextureSettings;
			TextureSettings AnisotropyTextureSettings;
			TextureSettings AnisotropyRotationTextureSettings;
			TextureSettings AlphaTextureSettings;
			TextureSettings TransmissionFilterTextureSettings;
			TextureSettings DisplacementTextureSettings;
			TextureSettings NormalTextureSettings;
			TextureSettings TangentTextureSettings;
			TextureSettings ClearCoatNormalTextureSettings;
			TextureSettings DecalTextureSettings;
			TextureSettings BumpTextureSettings;
			Vector<TextureSettings> ReflectionTexturesSettings;

			Material();
			Material(const Material& _Other);
			Material(Material&& _Other) noexcept;
			~Material();

			const bool IsValid() const;

			Material& operator= (const Material& _Other);
			Material& operator= (Material&& _Other) noexcept;

		};

		struct BFW_API MaterialStorage
		{

			SharedPointer<BitMap> AlbedoTexture;
			SharedPointer<BitMap> SpecularColorTexture;
			SharedPointer<Hdr> SpecularExponentTexture;
			SharedPointer<Hdr> EmissionColorTexture;
			SharedPointer<BitMap> RoughnessTexture;
			SharedPointer<BitMap> MetalnessTexture;
			SharedPointer<BitMap> AmbientOcclusionTexture;
			SharedPointer<BitMap> AmbientColorTexture;
			SharedPointer<Hdr> ThinFilmTexture;
			SharedPointer<BitMap> SheenTexture;
			SharedPointer<BitMap> SheenColorTexture;
			SharedPointer<BitMap> ClearCoatTexture;
			SharedPointer<BitMap> ClearCoatColorTexture;
			SharedPointer<BitMap> ClearCoatRoughnessTexture;
			SharedPointer<BitMap> AnisotropyTexture;
			SharedPointer<BitMap> AnisotropyRotationTexture;
			SharedPointer<BitMap> AlphaTexture;
			SharedPointer<Hdr> TransmissionFilterTexture;
			SharedPointer<Hdr> DisplacementTexture;
			SharedPointer<BitMap> NormalTexture;
			SharedPointer<BitMap> TangentTexture;
			SharedPointer<BitMap> ClearCoatNormalTexture;
			SharedPointer<BitMap> DecalTexture;
			SharedPointer<BitMap> BumpTexture;

			MaterialStorage();
			MaterialStorage(const Material& _Material, const Manager& _Manager, const Graphics::Context& _Context, std::mutex* _ContextMutex);
			MaterialStorage(const MaterialStorage& _Other) = default;
			MaterialStorage(MaterialStorage&& _Other) noexcept;
			MaterialStorage& operator= (const MaterialStorage& _Other) = default;
			MaterialStorage& operator= (MaterialStorage&& _Other) noexcept;

		};

		class BFW_API MaterialLib
		{

		public:

			MaterialLib();
			MaterialLib(const MaterialLib& _Other);
			MaterialLib(MaterialLib&& _Other) noexcept;
			~MaterialLib();

			const bool Load(const FileContent& _FileContent, const BFW_CHAR_TYPE* _Path = nullptr, const BFW_CHAR_TYPE* _CurrentPath = nullptr);

			Material& Push(const BFW_CHAR_TYPE* _Name, const Material& _Data);
			Material& Emplace(const BFW_CHAR_TYPE* _Name, Material&& _Data);

			void Erase(const BFW_CHAR_TYPE* _Name);
			void Clear();

			const FileContent Save() const;

			const Vector<BFW_STRING_TYPE>& GetMaterialNames() const;

			Material* GetData(const BFW_CHAR_TYPE* _Name);
			const Material* GetData(const BFW_CHAR_TYPE* _Name) const;

			const Vector<BFW_STRING_TYPE> GetBitMaps() const;
			const Vector<BFW_STRING_TYPE> GetHdrs() const;

			Material& operator[] (const BFW_CHAR_TYPE* _Name);
			const Material& operator[] (const BFW_CHAR_TYPE* _Name) const;

			MaterialLib& operator= (const MaterialLib& _Other);
			MaterialLib& operator= (MaterialLib&& _Other) noexcept;

		private:

			Vector<BFW_STRING_TYPE> MaterialNames;
			Trie<Material> Materials;

		};

		class BFW_API ShaderProgram
		{

		public:

#if defined BFW_WINDOWS_PLATFORM || defined BFW_LINUX_PLATFORM

			BFW_STRING_TYPE VertexGLSL;
			BFW_STRING_TYPE FragmentGLSL;
			BFW_STRING_TYPE GeometryGLSL;
			Vector<BFW_STRING_TYPE_A> UniformBlocks;
			Vector<size_t> UniformBlockBindings;

#endif

#ifdef BFW_ESP32_PLATFORM

			BFW_STRING_TYPE Lib;
			BFW_STRING_TYPE NameSpace;

#endif

			Graphics::Program Program;

			ShaderProgram();
			ShaderProgram(const ShaderProgram& _Other);
			ShaderProgram(ShaderProgram&& _Other) noexcept;
			~ShaderProgram();

			const bool Load(const FileContent& _FileContent, const BFW_CHAR_TYPE* _Path = nullptr, const BFW_CHAR_TYPE* _CurrentPath = nullptr);
			void Destroy();
			const bool CreateProgram(const Manager& _Manager, const Graphics::Context& _Context, std::mutex* _ContextMutex);

			const FileContent Save() const;

			const Vector<BFW_STRING_TYPE> GetGLSLs() const;

			ShaderProgram& operator= (const ShaderProgram& _Other);
			ShaderProgram& operator= (ShaderProgram&& _Other) noexcept;

		private:

#if defined BFW_WINDOWS_PLATFORM || defined BFW_LINUX_PLATFORM

			const Manager* ManagerPtr;

#endif

			const Graphics::Context* Context;
			std::mutex* ContextMutex;

		};

		enum BFW_API XMLNodeTypes : const uint8_t
		{
			_NodeXMLNodeType = 0,
			_TextXMLNodeType = 1
		};

		class BFW_API XMLNode
		{

		public:

			XMLNode();
			XMLNode(const XMLNode& _Other);
			XMLNode(XMLNode&& _Other) noexcept;
			~XMLNode();

			void SetTag(const BFW_STRING_VIEW_TYPE_A& _Tag);
			void SetText(const BFW_STRING_VIEW_TYPE_A& _Text);

			const uint8_t GetType() const;
			const BFW_STRING_TYPE_A GetTag() const;
			Vector<BFW_STRING_TYPE_A>& GetAttributes();
			const Vector<BFW_STRING_TYPE_A>& GetAttributes() const;
			Vector<BFW_STRING_TYPE_A>& GetAttributeValues();
			const Vector<BFW_STRING_TYPE_A>& GetAttributeValues() const;
			Vector<XMLNode>& GetChildren();
			const Vector<XMLNode>& GetChildren() const;
			const BFW_STRING_TYPE_A& GetText() const;

			XMLNode& operator= (const XMLNode& _Other);
			XMLNode& operator= (XMLNode&& _Other) noexcept;

		private:

			uint8_t Type;

			BFW_STRING_TYPE_A Tag;
			Vector<BFW_STRING_TYPE_A> Attributes;
			Vector<BFW_STRING_TYPE_A> AttributeValues;
			Vector<XMLNode> Children;
			BFW_STRING_TYPE_A Text;

		};

		class BFW_API XML
		{

		public:

			XML();
			XML(const XML& _Other);
			XML(XML&& _Other) noexcept;
			~XML();

			const bool Load(const FileContent& _FileContent);

			const FileContent Save() const;

			const bool IsValid() const;

			const bool ResolveNameSpace(const XMLNode& _Node, BFW_STRING_TYPE_A& _TagNameSpace, Vector<BFW_STRING_TYPE_A>& _AttributesNameSpaces) const;

			Vector<XMLNode>& GetExclamationMarks();
			const Vector<XMLNode>& GetExclamationMarks() const;
			Vector<XMLNode>& GetQuestionMarks();
			const Vector<XMLNode>& GetQuestionMarks() const;
			XMLNode& GetRoot();
			const XMLNode& GetRoot() const;

			XML& operator= (const XML& _Other);
			XML& operator= (XML&& _Other) noexcept;

		private:

			Vector<XMLNode> ExclamationMarks;
			Vector<XMLNode> QuestionMarks;
			XMLNode Root;

		};

		enum BFW_API JsonTypes : const uint8_t
		{
			_NullJsonType = 0,
			_BoolJsonType = 1,
			_NumberJsonType = 2,
			_StringJsonType = 3,
			_ArrayJsonType = 4,
			_ObjectJsonType = 5
		};

		class BFW_API JsonObjectData
		{

		public:

			Vector<Json> Object;
			Vector<BFW_STRING_TYPE_A> Tags;

			JsonObjectData();
			JsonObjectData(const JsonObjectData& _Other);
			JsonObjectData(JsonObjectData&& _Other) noexcept;
			~JsonObjectData();

			Json& operator[] (const BFW_CHAR_TYPE_A* _Tag);
			const Json& operator[] (const BFW_CHAR_TYPE_A* _Tag) const;

			JsonObjectData& operator= (const JsonObjectData& _Other);
			JsonObjectData& operator= (JsonObjectData&& _Other) noexcept;

		};

		class BFW_API Json
		{

		public:

			Json();
			Json(const Json& _Other);
			Json(Json&& _Other) noexcept;
			~Json();

			const bool Load(const FileContent& _FileContent);

			void SetNull();
			void SetBool(const bool _BoolValue);
			void SetNumber(const float _NumberValue);
			void SetString(const BFW_STRING_VIEW_TYPE_A& _StringValue);
			void SetArray();
			void SetObject();

			const FileContent Save() const;

			const uint8_t GetType() const;
			const bool GetBool() const;
			const float GetNumber() const;
			const BFW_STRING_TYPE_A& GetString() const;
			Vector<Json>& GetArray();
			const Vector<Json>& GetArray() const;
			JsonObjectData& GetObjectData();
			const JsonObjectData& GetObjectData() const;

			Json& operator= (const Json& _Other);
			Json& operator= (Json&& _Other) noexcept;

		private:

			uint8_t Type;

			bool BoolValue;
			float NumberValue;
			BFW_STRING_TYPE_A StringValue;
			Vector<Json> ArrayValue;
			JsonObjectData ObjectDataValue;

		};

		struct BFW_API Script
		{

			void* OnSetup;
			void* OnUpdate;
			void* OnLateUpdate;
			void* OnFixedUpdate;
			void* OnRender;
			void* OnStop;

			Script();
			Script(void* _OnSetup, void* _OnUpdate, void* _OnLateUpdate, void* _OnFixedUpdate, void* _OnRender, void* _OnStop);
			Script(const Script& _Other) = default;
			Script(Script&& _Other) noexcept;
			Script& operator= (const Script& _Other) = default;
			Script& operator= (Script&& _Other) noexcept;

		};

		class BFW_API ScriptLib
		{

		public:

			ScriptLib();
			ScriptLib(const ScriptLib& _Other);
			ScriptLib(ScriptLib&& _Other) noexcept;
			~ScriptLib();

			const bool Load(const FileContent& _FileContent, const BFW_CHAR_TYPE* _Path = nullptr, const BFW_CHAR_TYPE* _CurrentPath = nullptr);

			const bool Start();
			void Stop();

			const bool SetLib(const BFW_STRING_VIEW_TYPE& _Lib);
			const bool SetNameSpaces(const Vector<BFW_STRING_TYPE>& _NameSpaces);

			const FileContent Save() const;

			const BFW_STRING_TYPE& GetLib() const;
			const Vector<BFW_STRING_TYPE>& GetNameSpaces() const;
			const void* GetSymbol(const BFW_STRING_VIEW_TYPE& _NameSpace, const BFW_STRING_VIEW_TYPE& _Symbol) const;

			ScriptLib& operator= (const ScriptLib& _Other);
			ScriptLib& operator= (ScriptLib&& _Other) noexcept;

		private:

			BFW_STRING_TYPE Lib;
			Vector<BFW_STRING_TYPE> NameSpaces;
			Trie<Trie<void*>> Cache;

#ifdef BFW_WINDOWS_PLATFORM

			HMODULE Handle;

#endif

#ifdef BFW_LINUX_PLATFORM

			void* Handle;

#endif

#ifdef BFW_ESP32_PLATFORM

			bool Started;
			Trie<void*> Handle;

#endif

		};

		class BFW_API Manager
		{

		public:

			Manager();
			Manager(const Manager& _Other) = delete;
			Manager(Manager&& _Other) noexcept;
			~Manager();

			void QueueRawFile(const BFW_CHAR_TYPE* _Name);
			void QueueBitMap(const BFW_CHAR_TYPE* _Name);
			void QueueHdr(const BFW_CHAR_TYPE* _Name);
			void QueueCubeBitMap(const BFW_CHAR_TYPE* _Name);
			void QueueCubeHdr(const BFW_CHAR_TYPE* _Name);
			void QueueWave(const BFW_CHAR_TYPE* _Name);
			void QueueTextureAtlas(const BFW_CHAR_TYPE* _Name);
			void QueueWaveFrontObj(const BFW_CHAR_TYPE* _Name);
			void QueueMaterialLib(const BFW_CHAR_TYPE* _Name);
			void QueueGLSL(const BFW_CHAR_TYPE* _Name);
			void QueueShaderProgram(const BFW_CHAR_TYPE* _Name);
			void QueueXML(const BFW_CHAR_TYPE* _Name);
			void QueueCSS(const BFW_CHAR_TYPE* _Name);
			void QueueJavaScript(const BFW_CHAR_TYPE* _Name);
			void QueueJson(const BFW_CHAR_TYPE* _Name);
			void QueueScriptLib(const BFW_CHAR_TYPE* _Name);

#ifdef BFW_WINDOWS_PLATFORM

			void QueueResourceRawFile(const size_t _Id);
			void QueueResourceBitMap(const size_t _Id);
			void QueueResourceHdr(const size_t _Id);
			void QueueResourceCubeBitMap(const size_t _Id);
			void QueueResourceCubeHdr(const size_t _Id);
			void QueueResourceWave(const size_t _Id);
			void QueueResourceTextureAtlas(const size_t _Id);
			void QueueResourceWaveFrontObj(const size_t _Id);
			void QueueResourceMaterialLib(const size_t _Id);
			void QueueResourceGLSL(const size_t _Id);
			void QueueResourceShaderProgram(const size_t _Id);
			void QueueResourceXML(const size_t _Id);
			void QueueResourceCSS(const size_t _Id);
			void QueueResourceJavaScript(const size_t _Id);
			void QueueResourceJson(const size_t _Id);
			void QueueResourceScriptLib(const size_t _Id);

#endif

			const bool Flush(const Graphics::Context& _Context, std::mutex* _ContextMutex);

			void AddDynamicRawFile(const BFW_CHAR_TYPE* _Name, SharedPointer<FileContent> _Asset);
			void AddDynamicBitMap(const BFW_CHAR_TYPE* _Name, SharedPointer<BitMap> _Asset);
			void AddDynamicHdr(const BFW_CHAR_TYPE* _Name, SharedPointer<Hdr> _Asset);
			void AddDynamicCubeBitMap(const BFW_CHAR_TYPE* _Name, SharedPointer<CubeBitMap> _Asset);
			void AddDynamicCubeHdr(const BFW_CHAR_TYPE* _Name, SharedPointer<CubeHdr> _Asset);
			void AddDynamicWave(const BFW_CHAR_TYPE* _Name, SharedPointer<Wave> _Asset);
			void AddDynamicTextureAtlas(const BFW_CHAR_TYPE* _Name, SharedPointer<TextureAtlas> _Asset);
			void AddDynamicWaveFrontObj(const BFW_CHAR_TYPE* _Name, SharedPointer<WaveFrontObj> _Asset);
			void AddDynamicMaterialLib(const BFW_CHAR_TYPE* _Name, SharedPointer<MaterialLib> _Asset);
			void AddDynamicGLSL(const BFW_CHAR_TYPE* _Name, SharedPointer<FileContent> _Asset);
			void AddDynamicShaderProgram(const BFW_CHAR_TYPE* _Name, SharedPointer<ShaderProgram> _Asset);
			void AddDynamicXML(const BFW_CHAR_TYPE* _Name, SharedPointer<XML> _Asset);
			void AddDynamicCSS(const BFW_CHAR_TYPE* _Name, SharedPointer<FileContent> _Asset);
			void AddDynamicJavaScript(const BFW_CHAR_TYPE* _Name, SharedPointer<FileContent> _Asset);
			void AddDynamicJson(const BFW_CHAR_TYPE* _Name, SharedPointer<Json> _Asset);
			void AddDynamicScriptLib(const BFW_CHAR_TYPE* _Name, SharedPointer<ScriptLib> _Asset);

			void AddDynamicRawFileRef(const BFW_CHAR_TYPE* _Name, SharedPointer<FileContent>& _Asset);
			void AddDynamicBitMapRef(const BFW_CHAR_TYPE* _Name, SharedPointer<BitMap>& _Asset);
			void AddDynamicHdrRef(const BFW_CHAR_TYPE* _Name, SharedPointer<Hdr>& _Asset);
			void AddDynamicCubeBitMapRef(const BFW_CHAR_TYPE* _Name, SharedPointer<CubeBitMap>& _Asset);
			void AddDynamicCubeHdrRef(const BFW_CHAR_TYPE* _Name, SharedPointer<CubeHdr>& _Asset);
			void AddDynamicWaveRef(const BFW_CHAR_TYPE* _Name, SharedPointer<Wave>& _Asset);
			void AddDynamicTextureAtlasRef(const BFW_CHAR_TYPE* _Name, SharedPointer<TextureAtlas>& _Asset);
			void AddDynamicWaveFrontObjRef(const BFW_CHAR_TYPE* _Name, SharedPointer<WaveFrontObj>& _Asset);
			void AddDynamicMaterialLibRef(const BFW_CHAR_TYPE* _Name, SharedPointer<MaterialLib>& _Asset);
			void AddDynamicGLSLRef(const BFW_CHAR_TYPE* _Name, SharedPointer<FileContent>& _Asset);
			void AddDynamicShaderProgramRef(const BFW_CHAR_TYPE* _Name, SharedPointer<ShaderProgram>& _Asset);
			void AddDynamicXMLRef(const BFW_CHAR_TYPE* _Name, SharedPointer<XML>& _Asset);
			void AddDynamicCSSRef(const BFW_CHAR_TYPE* _Name, SharedPointer<FileContent>& _Asset);
			void AddDynamicJavaScriptRef(const BFW_CHAR_TYPE* _Name, SharedPointer<FileContent>& _Asset);
			void AddDynamicJsonRef(const BFW_CHAR_TYPE* _Name, SharedPointer<Json>& _Asset);
			void AddDynamicScriptLibRef(const BFW_CHAR_TYPE* _Name, SharedPointer<ScriptLib>& _Asset);

			const bool Update(const Graphics::Context& _Context, std::mutex* _ContextMutex);

			void ReleaseRawFile(const BFW_CHAR_TYPE* _Name);
			void ReleaseBitMap(const BFW_CHAR_TYPE* _Name);
			void ReleaseHdr(const BFW_CHAR_TYPE* _Name);
			void ReleaseCubeBitMap(const BFW_CHAR_TYPE* _Name);
			void ReleaseCubeHdr(const BFW_CHAR_TYPE* _Name);
			void ReleaseWave(const BFW_CHAR_TYPE* _Name);
			void ReleaseTextureAtlas(const BFW_CHAR_TYPE* _Name);
			void ReleaseWaveFrontObj(const BFW_CHAR_TYPE* _Name);
			void ReleaseMaterialLib(const BFW_CHAR_TYPE* _Name);
			void ReleaseGLSL(const BFW_CHAR_TYPE* _Name);
			void ReleaseShaderProgram(const BFW_CHAR_TYPE* _Name);
			void ReleaseXML(const BFW_CHAR_TYPE* _Name);
			void ReleaseCSS(const BFW_CHAR_TYPE* _Name);
			void ReleaseJavaScript(const BFW_CHAR_TYPE* _Name);
			void ReleaseJson(const BFW_CHAR_TYPE* _Name);
			void ReleaseScriptLib(const BFW_CHAR_TYPE* _Name);

#ifdef BFW_WINDOWS_PLATFORM

			void ReleaseResourceRawFile(const size_t _Id);
			void ReleaseResourceBitMap(const size_t _Id);
			void ReleaseResourceHdr(const size_t _Id);
			void ReleaseResourceCubeBitMap(const size_t _Id);
			void ReleaseResourceCubeHdr(const size_t _Id);
			void ReleaseResourceWave(const size_t _Id);
			void ReleaseResourceTextureAtlas(const size_t _Id);
			void ReleaseResourceWaveFrontObj(const size_t _Id);
			void ReleaseResourceMaterialLib(const size_t _Id);
			void ReleaseResourceGLSL(const size_t _Id);
			void ReleaseResourceShaderProgram(const size_t _Id);
			void ReleaseResourceXML(const size_t _Id);
			void ReleaseResourceCSS(const size_t _Id);
			void ReleaseResourceJavaScript(const size_t _Id);
			void ReleaseResourceJson(const size_t _Id);
			void ReleaseResourceScriptLib(const size_t _Id);

#endif

			const bool WasRawFileUpdated(const BFW_CHAR_TYPE* _Name) const;
			const bool WasBitMapUpdated(const BFW_CHAR_TYPE* _Name) const;
			const bool WasHdrUpdated(const BFW_CHAR_TYPE* _Name) const;
			const bool WasCubeBitMapUpdated(const BFW_CHAR_TYPE* _Name) const;
			const bool WasCubeHdrUpdated(const BFW_CHAR_TYPE* _Name) const;
			const bool WasWaveUpdated(const BFW_CHAR_TYPE* _Name) const;
			const bool WasTextureAtlasUpdated(const BFW_CHAR_TYPE* _Name) const;
			const bool WasWaveFrontObjUpdated(const BFW_CHAR_TYPE* _Name) const;
			const bool WasMaterialLibUpdated(const BFW_CHAR_TYPE* _Name) const;
			const bool WasGLSLUpdated(const BFW_CHAR_TYPE* _Name) const;
			const bool WasShaderProgramUpdated(const BFW_CHAR_TYPE* _Name) const;
			const bool WasXMLUpdated(const BFW_CHAR_TYPE* _Name) const;
			const bool WasCSSUpdated(const BFW_CHAR_TYPE* _Name) const;
			const bool WasJavaScriptUpdated(const BFW_CHAR_TYPE* _Name) const;
			const bool WasJsonUpdated(const BFW_CHAR_TYPE* _Name) const;
			const bool WasScriptLibUpdated(const BFW_CHAR_TYPE* _Name) const;

			SharedPointer<FileContent> GetRawFile(const BFW_CHAR_TYPE* _Name);
			const SharedPointer<FileContent> GetRawFile(const BFW_CHAR_TYPE* _Name) const;
			SharedPointer<BitMap> GetBitMap(const BFW_CHAR_TYPE* _Name, const Graphics::Context& _Context, std::mutex* _ContextMutex);
			const SharedPointer<BitMap> GetBitMap(const BFW_CHAR_TYPE* _Name, const Graphics::Context& _Context, std::mutex* _ContextMutex) const;
			SharedPointer<Hdr> GetHdr(const BFW_CHAR_TYPE* _Name, const Graphics::Context& _Context, std::mutex* _ContextMutex);
			const SharedPointer<Hdr> GetHdr(const BFW_CHAR_TYPE* _Name, const Graphics::Context& _Context, std::mutex* _ContextMutex) const;
			SharedPointer<CubeBitMap> GetCubeBitMap(const BFW_CHAR_TYPE* _Name, const Graphics::Context& _Context, std::mutex* _ContextMutex);
			const SharedPointer<CubeBitMap> GetCubeBitMap(const BFW_CHAR_TYPE* _Name, const Graphics::Context& _Context, std::mutex* _ContextMutex) const;
			SharedPointer<CubeHdr> GetCubeHdr(const BFW_CHAR_TYPE* _Name, const Graphics::Context& _Context, std::mutex* _ContextMutex);
			const SharedPointer<CubeHdr> GetCubeHdr(const BFW_CHAR_TYPE* _Name, const Graphics::Context& _Context, std::mutex* _ContextMutex) const;
			SharedPointer<Wave> GetWave(const BFW_CHAR_TYPE* _Name);
			const SharedPointer<Wave> GetWave(const BFW_CHAR_TYPE* _Name) const;
			SharedPointer<TextureAtlas> GetTextureAtlas(const BFW_CHAR_TYPE* _Name);
			const SharedPointer<TextureAtlas> GetTextureAtlas(const BFW_CHAR_TYPE* _Name) const;
			SharedPointer<WaveFrontObj> GetWaveFrontObj(const BFW_CHAR_TYPE* _Name, const Graphics::Context& _Context, std::mutex* _ContextMutex);
			const SharedPointer<WaveFrontObj> GetWaveFrontObj(const BFW_CHAR_TYPE* _Name, const Graphics::Context& _Context, std::mutex* _ContextMutex) const;
			SharedPointer<MaterialLib> GetMaterialLib(const BFW_CHAR_TYPE* _Name);
			const SharedPointer<MaterialLib> GetMaterialLib(const BFW_CHAR_TYPE* _Name) const;
			SharedPointer<FileContent> GetGLSL(const BFW_CHAR_TYPE* _Name);
			const SharedPointer<FileContent> GetGLSL(const BFW_CHAR_TYPE* _Name) const;
			SharedPointer<ShaderProgram> GetShaderProgram(const BFW_CHAR_TYPE* _Name, const Graphics::Context& _Context, std::mutex* _ContextMutex);
			const SharedPointer<ShaderProgram> GetShaderProgram(const BFW_CHAR_TYPE* _Name, const Graphics::Context& _Context, std::mutex* _ContextMutex) const;
			SharedPointer<XML> GetXML(const BFW_CHAR_TYPE* _Name);
			const SharedPointer<XML> GetXML(const BFW_CHAR_TYPE* _Name) const;
			SharedPointer<FileContent> GetCSS(const BFW_CHAR_TYPE* _Name);
			const SharedPointer<FileContent> GetCSS(const BFW_CHAR_TYPE* _Name) const;
			SharedPointer<FileContent> GetJavaScript(const BFW_CHAR_TYPE* _Name);
			const SharedPointer<FileContent> GetJavaScript(const BFW_CHAR_TYPE* _Name) const;
			SharedPointer<Json> GetJson(const BFW_CHAR_TYPE* _Name);
			const SharedPointer<Json> GetJson(const BFW_CHAR_TYPE* _Name) const;
			SharedPointer<ScriptLib> GetScriptLib(const BFW_CHAR_TYPE* _Name);
			const SharedPointer<ScriptLib> GetScriptLib(const BFW_CHAR_TYPE* _Name) const;

#ifdef BFW_WINDOWS_PLATFORM

			SharedPointer<FileContent> GetResourceRawFile(const size_t _Id);
			const SharedPointer<FileContent> GetResourceRawFile(const size_t _Id) const;
			SharedPointer<BitMap> GetResourceBitMap(const size_t _Id, const Graphics::Context& _Context, std::mutex* _ContextMutex);
			const SharedPointer<BitMap> GetResourceBitMap(const size_t _Id, const Graphics::Context& _Context, std::mutex* _ContextMutex) const;
			SharedPointer<Hdr> GetResourceHdr(const size_t _Id, const Graphics::Context& _Context, std::mutex* _ContextMutex);
			const SharedPointer<Hdr> GetResourceHdr(const size_t _Id, const Graphics::Context& _Context, std::mutex* _ContextMutex) const;
			SharedPointer<CubeBitMap> GetResourceCubeBitMap(const size_t _Id, const Graphics::Context& _Context, std::mutex* _ContextMutex);
			const SharedPointer<CubeBitMap> GetResourceCubeBitMap(const size_t _Id, const Graphics::Context& _Context, std::mutex* _ContextMutex) const;
			SharedPointer<CubeHdr> GetResourceCubeHdr(const size_t _Id, const Graphics::Context& _Context, std::mutex* _ContextMutex);
			const SharedPointer<CubeHdr> GetResourceCubeHdr(const size_t _Id, const Graphics::Context& _Context, std::mutex* _ContextMutex) const;
			SharedPointer<Wave> GetResourceWave(const size_t _Id);
			const SharedPointer<Wave> GetResourceWave(const size_t _Id) const;
			SharedPointer<TextureAtlas> GetResourceTextureAtlas(const size_t _Id);
			const SharedPointer<TextureAtlas> GetResourceTextureAtlas(const size_t _Id) const;
			SharedPointer<WaveFrontObj> GetResourceWaveFrontObj(const size_t _Id, const Graphics::Context& _Context, std::mutex* _ContextMutex);
			const SharedPointer<WaveFrontObj> GetResourceWaveFrontObj(const size_t _Id, const Graphics::Context& _Context, std::mutex* _ContextMutex) const;
			SharedPointer<MaterialLib> GetResourceMaterialLib(const size_t _Id);
			const SharedPointer<MaterialLib> GetResourceMaterialLib(const size_t _Id) const;
			SharedPointer<FileContent> GetResourceGLSL(const size_t _Id);
			const SharedPointer<FileContent> GetResourceGLSL(const size_t _Id) const;
			SharedPointer<ShaderProgram> GetResourceShaderProgram(const size_t _Id, const Graphics::Context& _Context, std::mutex* _ContextMutex);
			const SharedPointer<ShaderProgram> GetResourceShaderProgram(const size_t _Id, const Graphics::Context& _Context, std::mutex* _ContextMutex) const;
			SharedPointer<XML> GetResourceXML(const size_t _Id);
			const SharedPointer<XML> GetResourceXML(const size_t _Id) const;
			SharedPointer<FileContent> GetResourceCSS(const size_t _Id);
			const SharedPointer<FileContent> GetResourceCSS(const size_t _Id) const;
			SharedPointer<FileContent> GetResourceJavaScript(const size_t _Id);
			const SharedPointer<FileContent> GetResourceJavaScript(const size_t _Id) const;
			SharedPointer<Json> GetResourceJson(const size_t _Id);
			const SharedPointer<Json> GetResourceJson(const size_t _Id) const;
			SharedPointer<ScriptLib> GetResourceScriptLib(const size_t _Id);
			const SharedPointer<ScriptLib> GetResourceScriptLib(const size_t _Id) const;

#endif

			Mesh* ResolveMesh(const BFW_CHAR_TYPE* _MeshName, const Vector<BFW_STRING_TYPE>& _Files = Vector<BFW_STRING_TYPE>());
			const Mesh* ResolveMesh(const BFW_CHAR_TYPE* _MeshName, const Vector<BFW_STRING_TYPE>& _Files = Vector<BFW_STRING_TYPE>()) const;
			const BFW_STRING_TYPE ResolveMeshFile(const BFW_CHAR_TYPE* _MeshName, const Vector<BFW_STRING_TYPE>& _Files = Vector<BFW_STRING_TYPE>()) const;

			Material* ResolveMaterial(const BFW_CHAR_TYPE* _MaterialName, const Vector<BFW_STRING_TYPE>& _Files = Vector<BFW_STRING_TYPE>());
			const Material* ResolveMaterial(const BFW_CHAR_TYPE* _MaterialName, const Vector<BFW_STRING_TYPE>& _Files = Vector<BFW_STRING_TYPE>()) const;
			const BFW_STRING_TYPE ResolveMaterialFile(const BFW_CHAR_TYPE* _MaterialName, const Vector<BFW_STRING_TYPE>& _Files = Vector<BFW_STRING_TYPE>()) const;

			const bool SaveWaveFrontObj(const BFW_CHAR_TYPE* _Name, const BFW_STRING_VIEW_TYPE& _FileName, Vector<BFW_STRING_TYPE>& _Paths, Vector<FileContent>& _FileContents, const Graphics::Context& _Context, std::mutex* _ContextMutex) const;
			const bool SaveMaterialLib(const BFW_CHAR_TYPE* _Name, const BFW_STRING_VIEW_TYPE& _FileName, Vector<BFW_STRING_TYPE>& _Paths, Vector<FileContent>& _FileContents, const Graphics::Context& _Context, std::mutex* _ContextMutex) const;

			const CubeBitMap CompileCubeBitMap(const Vector<BFW_STRING_TYPE>& _Names, const Graphics::Context& _Context, std::mutex* _ContextMutex) const;
			const CubeHdr CompileCubeHdr(const Vector<BFW_STRING_TYPE>& _Names, const Graphics::Context& _Context, std::mutex* _ContextMutex) const;

			const bool StartAllScripts();
			void StopAllScripts();

			Manager& operator= (const Manager& _Other) = delete;
			Manager& operator= (Manager&& _Other) noexcept;

		private:

			void RefreshCache();

			Vector<BFW_STRING_TYPE> QueuedRawFiles;
			Vector<BFW_STRING_TYPE> QueuedBitMaps;
			Vector<BFW_STRING_TYPE> QueuedHdrs;
			Vector<BFW_STRING_TYPE> QueuedCubeBitMaps;
			Vector<BFW_STRING_TYPE> QueuedCubeHdrs;
			Vector<BFW_STRING_TYPE> QueuedWaves;
			Vector<BFW_STRING_TYPE> QueuedTextureAtlass;
			Vector<BFW_STRING_TYPE> QueuedWaveFrontObjs;
			Vector<BFW_STRING_TYPE> QueuedMaterialLibs;
			Vector<BFW_STRING_TYPE> QueuedGLSLs;
			Vector<BFW_STRING_TYPE> QueuedShaderPrograms;
			Vector<BFW_STRING_TYPE> QueuedXMLs;
			Vector<BFW_STRING_TYPE> QueuedCSSs;
			Vector<BFW_STRING_TYPE> QueuedJavaScripts;
			Vector<BFW_STRING_TYPE> QueuedJsons;
			Vector<BFW_STRING_TYPE> QueuedScriptLibs;

#ifdef BFW_WINDOWS_PLATFORM

			Vector<size_t> QueuedResourceRawFiles;
			Vector<size_t> QueuedResourceBitMaps;
			Vector<size_t> QueuedResourceHdrs;
			Vector<size_t> QueuedResourceCubeBitMaps;
			Vector<size_t> QueuedResourceCubeHdrs;
			Vector<size_t> QueuedResourceWaves;
			Vector<size_t> QueuedResourceTextureAtlass;
			Vector<size_t> QueuedResourceWaveFrontObjs;
			Vector<size_t> QueuedResourceMaterialLibs;
			Vector<size_t> QueuedResourceGLSLs;
			Vector<size_t> QueuedResourceShaderPrograms;
			Vector<size_t> QueuedResourceXMLs;
			Vector<size_t> QueuedResourceCSSs;
			Vector<size_t> QueuedResourceJavaScripts;
			Vector<size_t> QueuedResourceJsons;
			Vector<size_t> QueuedResourceScriptLibs;

#endif

			Trie<SharedPointer<FileContent>> LoadedRawFiles;
			Trie<SharedPointer<BitMap>> LoadedBitMaps;
			Trie<SharedPointer<Hdr>> LoadedHdrs;
			Trie<SharedPointer<CubeBitMap>> LoadedCubeBitMaps;
			Trie<SharedPointer<CubeHdr>> LoadedCubeHdrs;
			Trie<SharedPointer<Wave>> LoadedWaves;
			Trie<SharedPointer<TextureAtlas>> LoadedTextureAtlass;
			Trie<SharedPointer<WaveFrontObj>> LoadedWaveFrontObjs;
			Trie<SharedPointer<MaterialLib>> LoadedMaterialLibs;
			Trie<SharedPointer<FileContent>> LoadedGLSLs;
			Trie<SharedPointer<ShaderProgram>> LoadedShaderPrograms;
			Trie<SharedPointer<XML>> LoadedXMLs;
			Trie<SharedPointer<FileContent>> LoadedCSSs;
			Trie<SharedPointer<FileContent>> LoadedJavaScripts;
			Trie<SharedPointer<Json>> LoadedJsons;
			Trie<SharedPointer<ScriptLib>> LoadedScriptLibs;

#ifdef BFW_WINDOWS_PLATFORM

			Trie<SharedPointer<FileContent>> LoadedResourceRawFiles;
			Trie<SharedPointer<BitMap>> LoadedResourceBitMaps;
			Trie<SharedPointer<Hdr>> LoadedResourceHdrs;
			Trie<SharedPointer<CubeBitMap>> LoadedResourceCubeBitMaps;
			Trie<SharedPointer<CubeHdr>> LoadedResourceCubeHdrs;
			Trie<SharedPointer<Wave>> LoadedResourceWaves;
			Trie<SharedPointer<TextureAtlas>> LoadedResourceTextureAtlass;
			Trie<SharedPointer<WaveFrontObj>> LoadedResourceWaveFrontObjs;
			Trie<SharedPointer<MaterialLib>> LoadedResourceMaterialLibs;
			Trie<SharedPointer<FileContent>> LoadedResourceGLSLs;
			Trie<SharedPointer<ShaderProgram>> LoadedResourceShaderPrograms;
			Trie<SharedPointer<XML>> LoadedResourceXMLs;
			Trie<SharedPointer<FileContent>> LoadedResourceCSSs;
			Trie<SharedPointer<FileContent>> LoadedResourceJavaScripts;
			Trie<SharedPointer<Json>> LoadedResourceJsons;
			Trie<SharedPointer<ScriptLib>> LoadedResourceScriptLibs;

#endif

			mutable Vector<BFW_STRING_TYPE> CachedRawFileNames;
			mutable Vector<BFW_STRING_TYPE> CachedBitMapNames;
			mutable Vector<BFW_STRING_TYPE> CachedHdrNames;
			mutable Vector<BFW_STRING_TYPE> CachedCubeBitMapNames;
			mutable Vector<BFW_STRING_TYPE> CachedCubeHdrNames;
			mutable Vector<BFW_STRING_TYPE> CachedWaveNames;
			mutable Vector<BFW_STRING_TYPE> CachedTextureAtlasNames;
			mutable Vector<BFW_STRING_TYPE> CachedWaveFrontObjNames;
			mutable Vector<BFW_STRING_TYPE> CachedMaterialLibNames;
			mutable Vector<BFW_STRING_TYPE> CachedGLSLNames;
			mutable Vector<BFW_STRING_TYPE> CachedShaderProgramNames;
			mutable Vector<BFW_STRING_TYPE> CachedXMLNames;
			mutable Vector<BFW_STRING_TYPE> CachedCSSNames;
			mutable Vector<BFW_STRING_TYPE> CachedJavaScriptNames;
			mutable Vector<BFW_STRING_TYPE> CachedJsonNames;
			mutable Vector<BFW_STRING_TYPE> CachedScriptLibNames;

			mutable Trie<WeakPointer<FileContent>> CachedRawFiles;
			mutable Trie<WeakPointer<BitMap>> CachedBitMaps;
			mutable Trie<WeakPointer<Hdr>> CachedHdrs;
			mutable Trie<WeakPointer<CubeBitMap>> CachedCubeBitMaps;
			mutable Trie<WeakPointer<CubeHdr>> CachedCubeHdrs;
			mutable Trie<WeakPointer<Wave>> CachedWaves;
			mutable Trie<WeakPointer<TextureAtlas>> CachedTextureAtlass;
			mutable Trie<WeakPointer<WaveFrontObj>> CachedWaveFrontObjs;
			mutable Trie<WeakPointer<MaterialLib>> CachedMaterialLibs;
			mutable Trie<WeakPointer<FileContent>> CachedGLSLs;
			mutable Trie<WeakPointer<ShaderProgram>> CachedShaderPrograms;
			mutable Trie<WeakPointer<XML>> CachedXMLs;
			mutable Trie<WeakPointer<FileContent>> CachedCSSs;
			mutable Trie<WeakPointer<FileContent>> CachedJavaScripts;
			mutable Trie<WeakPointer<Json>> CachedJsons;
			mutable Trie<WeakPointer<ScriptLib>> CachedScriptLibs;

			mutable Trie<uint64_t> LastWriteRawFiles;
			mutable Trie<uint64_t> LastWriteBitMaps;
			mutable Trie<uint64_t> LastWriteHdrs;
			mutable Trie<uint64_t> LastWriteCubeBitMaps;
			mutable Trie<uint64_t> LastWriteCubeHdrs;
			mutable Trie<uint64_t> LastWriteWaves;
			mutable Trie<uint64_t> LastWriteTextureAtlass;
			mutable Trie<uint64_t> LastWriteWaveFrontObjs;
			mutable Trie<uint64_t> LastWriteMaterialLibs;
			mutable Trie<uint64_t> LastWriteGLSLs;
			mutable Trie<uint64_t> LastWriteShaderPrograms;
			mutable Trie<uint64_t> LastWriteXMLs;
			mutable Trie<uint64_t> LastWriteCSSs;
			mutable Trie<uint64_t> LastWriteJavaScripts;
			mutable Trie<uint64_t> LastWriteJsons;
			mutable Trie<uint64_t> LastWriteScriptLibs;

			mutable Trie<uint64_t> OldLastWriteRawFiles;
			mutable Trie<uint64_t> OldLastWriteBitMaps;
			mutable Trie<uint64_t> OldLastWriteHdrs;
			mutable Trie<uint64_t> OldLastWriteCubeBitMaps;
			mutable Trie<uint64_t> OldLastWriteCubeHdrs;
			mutable Trie<uint64_t> OldLastWriteWaves;
			mutable Trie<uint64_t> OldLastWriteTextureAtlass;
			mutable Trie<uint64_t> OldLastWriteWaveFrontObjs;
			mutable Trie<uint64_t> OldLastWriteMaterialLibs;
			mutable Trie<uint64_t> OldLastWriteGLSLs;
			mutable Trie<uint64_t> OldLastWriteShaderPrograms;
			mutable Trie<uint64_t> OldLastWriteXMLs;
			mutable Trie<uint64_t> OldLastWriteCSSs;
			mutable Trie<uint64_t> OldLastWriteJavaScripts;
			mutable Trie<uint64_t> OldLastWriteJsons;
			mutable Trie<uint64_t> OldLastWriteScriptLibs;

#ifdef BFW_WINDOWS_PLATFORM

			mutable Vector<BFW_STRING_TYPE> CachedResourceRawFileNames;
			mutable Vector<BFW_STRING_TYPE> CachedResourceBitMapNames;
			mutable Vector<BFW_STRING_TYPE> CachedResourceHdrNames;
			mutable Vector<BFW_STRING_TYPE> CachedResourceCubeBitMapNames;
			mutable Vector<BFW_STRING_TYPE> CachedResourceCubeHdrNames;
			mutable Vector<BFW_STRING_TYPE> CachedResourceWaveNames;
			mutable Vector<BFW_STRING_TYPE> CachedResourceTextureAtlasNames;
			mutable Vector<BFW_STRING_TYPE> CachedResourceWaveFrontObjNames;
			mutable Vector<BFW_STRING_TYPE> CachedResourceMaterialLibNames;
			mutable Vector<BFW_STRING_TYPE> CachedResourceGLSLNames;
			mutable Vector<BFW_STRING_TYPE> CachedResourceShaderProgramNames;
			mutable Vector<BFW_STRING_TYPE> CachedResourceXMLNames;
			mutable Vector<BFW_STRING_TYPE> CachedResourceCSSNames;
			mutable Vector<BFW_STRING_TYPE> CachedResourceJavaScriptNames;
			mutable Vector<BFW_STRING_TYPE> CachedResourceJsonNames;
			mutable Vector<BFW_STRING_TYPE> CachedResourceScriptLibNames;

			mutable Trie<WeakPointer<FileContent>> CachedResourceRawFiles;
			mutable Trie<WeakPointer<BitMap>> CachedResourceBitMaps;
			mutable Trie<WeakPointer<Hdr>> CachedResourceHdrs;
			mutable Trie<WeakPointer<CubeBitMap>> CachedResourceCubeBitMaps;
			mutable Trie<WeakPointer<CubeHdr>> CachedResourceCubeHdrs;
			mutable Trie<WeakPointer<Wave>> CachedResourceWaves;
			mutable Trie<WeakPointer<TextureAtlas>> CachedResourceTextureAtlass;
			mutable Trie<WeakPointer<WaveFrontObj>> CachedResourceWaveFrontObjs;
			mutable Trie<WeakPointer<MaterialLib>> CachedResourceMaterialLibs;
			mutable Trie<WeakPointer<FileContent>> CachedResourceGLSLs;
			mutable Trie<WeakPointer<ShaderProgram>> CachedResourceShaderPrograms;
			mutable Trie<WeakPointer<XML>> CachedResourceXMLs;
			mutable Trie<WeakPointer<FileContent>> CachedResourceCSSs;
			mutable Trie<WeakPointer<FileContent>> CachedResourceJavaScripts;
			mutable Trie<WeakPointer<Json>> CachedResourceJsons;
			mutable Trie<WeakPointer<ScriptLib>> CachedResourceScriptLibs;

#endif

		};

	}

}



#endif
