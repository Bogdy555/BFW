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

			ECS::CameraComponent Camera;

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
