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

	}

}



#endif
