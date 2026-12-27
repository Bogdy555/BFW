#ifndef BFW_Renderer_hpp

#define BFW_Renderer_hpp



#include "BFW.hpp"



namespace BFW
{

	namespace Renderer
	{

		class BFW_API Settings
		{

		public:

			float Exposure;

			bool Bloom;

			Vector<float> DistancesLOD;

			Settings();
			Settings(const Settings& _Other);
			Settings(Settings&& _Other) noexcept;
			~Settings();

			const bool Deserialize(const Assets::Json& _Json);

			const Assets::Json Serialize() const;

			const Vector<float> GetProecessedDistancesLOD(const float _FarPlane) const;

			const bool operator== (const Settings& _Other) const;
			const bool operator!= (const Settings& _Other) const;

			Settings& operator= (const Settings& _Other);
			Settings& operator= (Settings&& _Other) noexcept;

		};

		class BFW_API SpriteSettings
		{

		public:

			bool Transparent;

			bool FaceCamera;

			SpriteSettings();
			SpriteSettings(const SpriteSettings& _Other);
			SpriteSettings(SpriteSettings&& _Other) noexcept;
			~SpriteSettings();

			const bool Deserialize(const Assets::Json& _Json);

			const Assets::Json Serialize() const;

			const bool operator== (const SpriteSettings& _Other) const;
			const bool operator!= (const SpriteSettings& _Other) const;

			SpriteSettings& operator= (const SpriteSettings& _Other);
			SpriteSettings& operator= (SpriteSettings&& _Other) noexcept;

		};

		class BFW_API MeshSettings
		{

		public:

			bool Transparent;

			bool WireFrame;
			Math::Vec4 WireFrameColor;

			bool RecieveLights;
			bool RecieveShadows;
			bool CastShadows;

			MeshSettings();
			MeshSettings(const MeshSettings& _Other);
			MeshSettings(MeshSettings&& _Other) noexcept;
			~MeshSettings();

			const bool Deserialize(const Assets::Json& _Json);

			const Assets::Json Serialize() const;

			const bool operator== (const MeshSettings& _Other) const;
			const bool operator!= (const MeshSettings& _Other) const;

			MeshSettings& operator= (const MeshSettings& _Other);
			MeshSettings& operator= (MeshSettings&& _Other) noexcept;

		};

		struct BFW_API DefaultsStorage
		{

			SharedPointer<Assets::BitMap> WhiteSDR;
			SharedPointer<Assets::Hdr> WhiteHDR;
			SharedPointer<Assets::CubeBitMap> CubeWhiteSDR;
			SharedPointer<Assets::CubeHdr> CubeWhiteHDR;

			SharedPointer<Assets::BitMap> MissingSDR;
			SharedPointer<Assets::Hdr> MissingHDR;
			SharedPointer<Assets::CubeBitMap> CubeMissingSDR;
			SharedPointer<Assets::CubeHdr> CubeMissingHDR;

			SharedPointer<Assets::WaveFrontObj> UnitMeshes;

			DefaultsStorage();
			DefaultsStorage(const DefaultsStorage& _Other) = default;
			DefaultsStorage(DefaultsStorage&& _Other) noexcept;
			DefaultsStorage& operator= (const DefaultsStorage& _Other) = default;
			DefaultsStorage& operator= (DefaultsStorage&& _Other) noexcept;

		};

		class BFW_API Frame
		{

		public:

			Frame();
			Frame(const Frame& _Other);
			Frame(Frame&& _Other) noexcept;
			~Frame();

			const bool Create(const size_t _Width, const size_t _Height, const Graphics::Context& _Context, std::mutex* _ContextMutex);
			void Destroy();

			const Assets::BitMap& GetColor() const;
			const Assets::Hdr& GetDepth() const;
			const Assets::BitMap& GetAlbedo() const;
			const Assets::BitMap& GetSpecularColor() const;
			const Assets::Hdr& GetSpecularExponent() const;
			const Assets::Hdr& GetEmissionColor() const;
			const Assets::BitMap& GetRoughness() const;
			const Assets::BitMap& GetMetalness() const;
			const Assets::BitMap& GetAmbientOcclusion() const;
			const Assets::BitMap& GetAmbientColor() const;
			const Assets::Hdr& GetThinFilm() const;
			const Assets::Hdr& GetThinFilmIOR() const;
			const Assets::BitMap& GetSheen() const;
			const Assets::BitMap& GetSheenColor() const;
			const Assets::BitMap& GetClearCoat() const;
			const Assets::BitMap& GetClearCoatColor() const;
			const Assets::BitMap& GetClearCoatRoughness() const;
			const Assets::BitMap& GetAnisotropy() const;
			const Assets::BitMap& GetAnisotropyRotation() const;
			const Assets::Hdr& GetDisplacement() const;
			const Assets::BitMap& GetNormal() const;
			const Assets::BitMap& GetTangent() const;
			const Assets::BitMap& GetClearCoatNormal() const;
			const Assets::BitMap& GetDecal() const;
			const Assets::BitMap& GetBump() const;

			Frame& operator= (const Frame& _Other);
			Frame& operator= (Frame&& _Other) noexcept;

		private:

			Assets::BitMap Color;
			Assets::Hdr Depth;
			Assets::BitMap Albedo;
			Assets::BitMap SpecularColor;
			Assets::Hdr SpecularExponent;
			Assets::Hdr EmissionColor;
			Assets::BitMap Roughness;
			Assets::BitMap Metalness;
			Assets::BitMap AmbientOcclusion;
			Assets::BitMap AmbientColor;
			Assets::Hdr ThinFilm;
			Assets::Hdr ThinFilmIOR;
			Assets::BitMap Sheen;
			Assets::BitMap SheenColor;
			Assets::BitMap ClearCoat;
			Assets::BitMap ClearCoatColor;
			Assets::BitMap ClearCoatRoughness;
			Assets::BitMap Anisotropy;
			Assets::BitMap AnisotropyRotation;
			Assets::Hdr Displacement;
			Assets::Hdr Position;
			Assets::BitMap Normal;
			Assets::BitMap Tangent;
			Assets::BitMap ClearCoatNormal;
			Assets::BitMap Decal;
			Assets::BitMap Bump;

		};

		class BFW_API Queue
		{

		public:

			Queue();
			Queue(const Queue& _Other);
			Queue(Queue&& _Other) noexcept;
			~Queue();

			void SubmitDefaults(const DefaultsStorage& _Defaults);
			void SubmitCamera(const ECS::CameraComponent& _Camera);
			void SubmitSprite(const Math::Mat4& _ParentModel, const ECS::TransformComponent& _TransformComponent, const ECS::SpriteComponent& _SpriteComponent, const uint64_t _GUID);
			void SubmitMesh(const Math::Mat4& _ParentModel, const ECS::TransformComponent& _TransformComponent, const ECS::MeshComponent& _MeshComponent, const uint64_t _GUID);
			void SubmitLight(const ECS::TransformComponent& _TransformComponent, const ECS::LightComponent& _LightComponent);

			Queue& operator= (const Queue& _Other);
			Queue& operator= (Queue&& _Other) noexcept;

		private:

			std::mutex* Mutex;

			DefaultsStorage Defaults;

			UniquePointer<ECS::CameraComponent> Camera;

			Vector<Math::Mat4> InstancedSpritesParentModels;
			Vector<ECS::TransformComponent> InstancedSpritesTransforms;
			Vector<ECS::SpriteComponent> InstancedSpritesComponents;
			Vector<uint64_t> InstancedSpritesGUIDs;

			Vector<Math::Mat4> ForwardSpritesParentModels;
			Vector<ECS::TransformComponent> ForwardSpritesTransforms;
			Vector<ECS::SpriteComponent> ForwardSpritesComponents;
			Vector<uint64_t> ForwardSpritesGUIDs;

			Vector<Math::Mat4> CompositMeshesParentModels;
			Vector<ECS::TransformComponent> CompositMeshesTransforms;
			Vector<ECS::MeshComponent> CompositMeshesComponents;
			Vector<uint64_t> CompositMeshesGUIDs;

			Vector<Math::Mat4> ForwardMeshesParentModels;
			Vector<ECS::TransformComponent> ForwardMeshesTransforms;
			Vector<ECS::MeshComponent> ForwardMeshesComponents;
			Vector<uint64_t> ForwardMeshesGUIDs;

			Vector<ECS::TransformComponent> LightsTransforms;
			Vector<ECS::LightComponent> LightsComponents;

		};

	}

}



#endif
