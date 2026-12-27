#ifdef _MSVC_LANG

#pragma warning(disable : 4297)

#endif

#ifdef __GNUC__

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wterminate"

#endif

#include "../Headers/BFW.hpp"



BFW::Renderer::Settings::Settings() : Exposure(1.0f), Bloom(true), DistancesLOD()
{

}

BFW::Renderer::Settings::Settings(const Settings& _Other) : Exposure(_Other.Exposure), Bloom(_Other.Bloom), DistancesLOD(_Other.DistancesLOD)
{

}

BFW::Renderer::Settings::Settings(Settings&& _Other) noexcept : Exposure(_Other.Exposure), Bloom(_Other.Bloom), DistancesLOD((Vector<float>&&)(_Other.DistancesLOD))
{
	_Other.Exposure = 1.0f;
	_Other.Bloom = true;
}

BFW::Renderer::Settings::~Settings()
{

}

const bool BFW::Renderer::Settings::Deserialize(const Assets::Json& _Json)
{
	*this = Settings();

	if (_Json.GetType() != Assets::_ObjectJsonType)
	{
		return false;
	}

	const Assets::JsonObjectData& _ObjectData = _Json.GetObjectData();

	if (_ObjectData.Tags.GetSize() != 3 ||
		_ObjectData.Tags[0] != "Exposure" ||
		_ObjectData.Tags[1] != "Bloom" ||
		_ObjectData.Tags[2] != "DistancesLOD" ||
		_ObjectData.Object.GetSize() != 3 ||
		_ObjectData.Object[0].GetType() != Assets::_NumberJsonType ||
		_ObjectData.Object[1].GetType() != Assets::_BoolJsonType ||
		_ObjectData.Object[2].GetType() != Assets::_ArrayJsonType)
	{
		return false;
	}

	Exposure = _ObjectData.Object[0].GetNumber();

	Bloom = _ObjectData.Object[1].GetBool();

	const Vector<Assets::Json>& _DistancesLODJson = _ObjectData.Object[2].GetArray();

	for (size_t _Index = 0; _Index < _DistancesLODJson.GetSize(); _Index++)
	{
		if (_DistancesLODJson[_Index].GetType() != Assets::_NumberJsonType)
		{
			*this = Settings();
			return false;
		}

		DistancesLOD.PushBack(_DistancesLODJson[_Index].GetNumber());
	}

	return true;
}

const BFW::Assets::Json BFW::Renderer::Settings::Serialize() const
{
	Assets::Json _Result;

	_Result.SetObject();

	Assets::JsonObjectData& _ObjectData = _Result.GetObjectData();

	_ObjectData.Tags.PushBack("Exposure");
	_ObjectData.Object.PushBack(Assets::Json()).SetNumber(Exposure);

	_ObjectData.Tags.PushBack("Bloom");
	_ObjectData.Object.PushBack(Assets::Json()).SetBool(Bloom);

	_ObjectData.Tags.PushBack("DistancesLOD");
	_ObjectData.Object.PushBack(Assets::Json()).SetArray();

	for (size_t _Index = 0; _Index < DistancesLOD.GetSize(); _Index++)
	{
		_ObjectData.Object[2].GetArray().EmplaceBack(Assets::Json()).SetNumber(DistancesLOD[_Index]);
	}

	return _Result;
}

const BFW::Vector<float> BFW::Renderer::Settings::GetProecessedDistancesLOD(const float _FarPlane) const
{
	BFW::Heap<float> _Heap;

	_Heap.Push(_FarPlane, _FarPlane);

	for (size_t _Index = 0; _Index < DistancesLOD.GetSize(); _Index++)
	{
		if (std::isfinite(DistancesLOD[_Index]) && DistancesLOD[_Index] > 0.0f && DistancesLOD[_Index] < _FarPlane)
		{
			_Heap.Push(DistancesLOD[_Index], DistancesLOD[_Index]);
		}
	}

	Vector<float> _Result;

	while (_Heap.GetSize())
	{
		float _Value = _Heap.Pop();

		if (!_Result.GetSize() || _Result[_Result.GetSize() - 1] != _Value)
		{
			_Result.PushBack(_Value);
		}
	}

	return _Result;
}

const bool BFW::Renderer::Settings::operator== (const Settings& _Other) const
{
	if (Exposure != _Other.Exposure)
	{
		return false;
	}

	if (Bloom != _Other.Bloom)
	{
		return false;
	}

	if (DistancesLOD.GetSize() != _Other.DistancesLOD.GetSize())
	{
		return false;
	}

	for (size_t _Index = 0; _Index < DistancesLOD.GetSize(); _Index++)
	{
		if (DistancesLOD[_Index] != _Other.DistancesLOD[_Index])
		{
			return false;
		}
	}

	return true;
}

const bool BFW::Renderer::Settings::operator!= (const Settings& _Other) const
{
	return !operator==(_Other);
}

BFW::Renderer::Settings& BFW::Renderer::Settings::operator= (const Settings& _Other)
{
	if (this == &_Other)
	{
		return *this;
	}

	Exposure = _Other.Exposure;
	Bloom = _Other.Bloom;
	DistancesLOD = _Other.DistancesLOD;

	return *this;
}

BFW::Renderer::Settings& BFW::Renderer::Settings::operator= (Settings&& _Other) noexcept
{
	if (this == &_Other)
	{
		return *this;
	}

	Exposure = _Other.Exposure;
	Bloom = _Other.Bloom;
	DistancesLOD = (Vector<float>&&)(_Other.DistancesLOD);

	_Other.Exposure = 1.0f;
	_Other.Bloom = true;

	return *this;
}



BFW::Renderer::SpriteSettings::SpriteSettings() : Transparent(false), FaceCamera(false)
{

}

BFW::Renderer::SpriteSettings::SpriteSettings(const SpriteSettings& _Other) : Transparent(_Other.Transparent), FaceCamera(_Other.FaceCamera)
{

}

BFW::Renderer::SpriteSettings::SpriteSettings(SpriteSettings&& _Other) noexcept : Transparent(_Other.Transparent), FaceCamera(_Other.FaceCamera)
{
	_Other.Transparent = false;
	_Other.FaceCamera = false;
}

BFW::Renderer::SpriteSettings::~SpriteSettings()
{

}

const bool BFW::Renderer::SpriteSettings::Deserialize(const Assets::Json& _Json)
{
	*this = SpriteSettings();

	if (_Json.GetType() != Assets::_ObjectJsonType)
	{
		return false;
	}

	const Assets::JsonObjectData& _ObjectData = _Json.GetObjectData();

	if (_ObjectData.Tags.GetSize() != 2 ||
		_ObjectData.Tags[0] != "Transparent" ||
		_ObjectData.Tags[1] != "FaceCamera" ||
		_ObjectData.Object.GetSize() != 2 ||
		_ObjectData.Object[0].GetType() != Assets::_BoolJsonType ||
		_ObjectData.Object[1].GetType() != Assets::_BoolJsonType)
	{
		return false;
	}

	Transparent = _ObjectData.Object[0].GetBool();

	FaceCamera = _ObjectData.Object[1].GetBool();

	return true;
}

const BFW::Assets::Json BFW::Renderer::SpriteSettings::Serialize() const
{
	Assets::Json _Result;

	_Result.SetObject();

	Assets::JsonObjectData& _ObjectData = _Result.GetObjectData();

	_ObjectData.Tags.PushBack("Transparent");
	_ObjectData.Object.PushBack(Assets::Json()).SetBool(Transparent);

	_ObjectData.Tags.PushBack("FaceCamera");
	_ObjectData.Object.PushBack(Assets::Json()).SetBool(FaceCamera);

	return _Result;
}

const bool BFW::Renderer::SpriteSettings::operator== (const SpriteSettings& _Other) const
{
	return Transparent == _Other.Transparent && FaceCamera == _Other.FaceCamera;
}

const bool BFW::Renderer::SpriteSettings::operator!= (const SpriteSettings& _Other) const
{
	return Transparent != _Other.Transparent || FaceCamera != _Other.FaceCamera;
}

BFW::Renderer::SpriteSettings& BFW::Renderer::SpriteSettings::operator= (const SpriteSettings& _Other)
{
	if (this == &_Other)
	{
		return *this;
	}

	Transparent = _Other.Transparent;
	FaceCamera = _Other.FaceCamera;

	return *this;
}

BFW::Renderer::SpriteSettings& BFW::Renderer::SpriteSettings::operator= (SpriteSettings&& _Other) noexcept
{
	if (this == &_Other)
	{
		return *this;
	}

	Transparent = _Other.Transparent;
	FaceCamera = _Other.FaceCamera;

	_Other.Transparent = false;
	_Other.FaceCamera = false;

	return *this;
}



BFW::Renderer::MeshSettings::MeshSettings() : Transparent(false), WireFrame(false), WireFrameColor(1.0f, 1.0f, 1.0f, 1.0f), RecieveLights(true), RecieveShadows(true), CastShadows(true)
{

}

BFW::Renderer::MeshSettings::MeshSettings(const MeshSettings& _Other) : Transparent(_Other.Transparent), WireFrame(_Other.WireFrame), WireFrameColor(_Other.WireFrameColor), RecieveLights(_Other.RecieveLights), RecieveShadows(_Other.RecieveShadows), CastShadows(_Other.CastShadows)
{

}

BFW::Renderer::MeshSettings::MeshSettings(MeshSettings&& _Other) noexcept : Transparent(_Other.Transparent), WireFrame(_Other.WireFrame), WireFrameColor((Math::Vec4&&)(_Other.WireFrameColor)), RecieveLights(_Other.RecieveLights), RecieveShadows(_Other.RecieveShadows), CastShadows(_Other.CastShadows)
{
	_Other.Transparent = false;
	_Other.WireFrame = false;
	_Other.RecieveLights = true;
	_Other.RecieveShadows = true;
	_Other.CastShadows = true;
}

BFW::Renderer::MeshSettings::~MeshSettings()
{

}

const bool BFW::Renderer::MeshSettings::Deserialize(const Assets::Json& _Json)
{
	*this = MeshSettings();

	if (_Json.GetType() != Assets::_ObjectJsonType)
	{
		return false;
	}

	const Assets::JsonObjectData& _ObjectData = _Json.GetObjectData();

	if (_ObjectData.Tags.GetSize() != 9 ||
		_ObjectData.Tags[0] != "Transparent" ||
		_ObjectData.Tags[1] != "WireFrame" ||
		_ObjectData.Tags[2] != "WireFrameColor.x" ||
		_ObjectData.Tags[3] != "WireFrameColor.y" ||
		_ObjectData.Tags[4] != "WireFrameColor.z" ||
		_ObjectData.Tags[5] != "WireFrameColor.w" ||
		_ObjectData.Tags[6] != "RecieveLights" ||
		_ObjectData.Tags[7] != "RecieveShadows" ||
		_ObjectData.Tags[8] != "CastShadows" ||
		_ObjectData.Object.GetSize() != 9 ||
		_ObjectData.Object[0].GetType() != Assets::_BoolJsonType ||
		_ObjectData.Object[1].GetType() != Assets::_BoolJsonType ||
		_ObjectData.Object[2].GetType() != Assets::_NumberJsonType ||
		_ObjectData.Object[3].GetType() != Assets::_NumberJsonType ||
		_ObjectData.Object[4].GetType() != Assets::_NumberJsonType ||
		_ObjectData.Object[5].GetType() != Assets::_NumberJsonType ||
		_ObjectData.Object[6].GetType() != Assets::_BoolJsonType ||
		_ObjectData.Object[7].GetType() != Assets::_BoolJsonType ||
		_ObjectData.Object[8].GetType() != Assets::_BoolJsonType)
	{
		return false;
	}

	Transparent = _ObjectData.Object[0].GetBool();

	WireFrame = _ObjectData.Object[1].GetBool();

	WireFrameColor.x = _ObjectData.Object[2].GetNumber();
	WireFrameColor.y = _ObjectData.Object[3].GetNumber();
	WireFrameColor.z = _ObjectData.Object[4].GetNumber();
	WireFrameColor.w = _ObjectData.Object[5].GetNumber();

	RecieveLights = _ObjectData.Object[6].GetBool();

	RecieveShadows = _ObjectData.Object[7].GetBool();

	CastShadows = _ObjectData.Object[8].GetBool();

	return true;
}

const BFW::Assets::Json BFW::Renderer::MeshSettings::Serialize() const
{
	Assets::Json _Result;

	_Result.SetObject();

	Assets::JsonObjectData& _ObjectData = _Result.GetObjectData();

	_ObjectData.Tags.PushBack("Transparent");
	_ObjectData.Object.PushBack(Assets::Json()).SetBool(Transparent);

	_ObjectData.Tags.PushBack("WireFrame");
	_ObjectData.Object.PushBack(Assets::Json()).SetBool(WireFrame);

	_ObjectData.Tags.PushBack("WireFrameColor.x");
	_ObjectData.Object.PushBack(Assets::Json()).SetNumber(WireFrameColor.x);

	_ObjectData.Tags.PushBack("WireFrameColor.y");
	_ObjectData.Object.PushBack(Assets::Json()).SetNumber(WireFrameColor.y);

	_ObjectData.Tags.PushBack("WireFrameColor.z");
	_ObjectData.Object.PushBack(Assets::Json()).SetNumber(WireFrameColor.z);

	_ObjectData.Tags.PushBack("WireFrameColor.w");
	_ObjectData.Object.PushBack(Assets::Json()).SetNumber(WireFrameColor.w);

	_ObjectData.Tags.PushBack("RecieveLights");
	_ObjectData.Object.PushBack(Assets::Json()).SetBool(RecieveLights);

	_ObjectData.Tags.PushBack("RecieveShadows");
	_ObjectData.Object.PushBack(Assets::Json()).SetBool(RecieveShadows);

	_ObjectData.Tags.PushBack("CastShadows");
	_ObjectData.Object.PushBack(Assets::Json()).SetBool(CastShadows);

	return _Result;
}

const bool BFW::Renderer::MeshSettings::operator== (const MeshSettings& _Other) const
{
	return
		Transparent == _Other.Transparent &&
		WireFrame == _Other.WireFrame &&
		WireFrameColor == _Other.WireFrameColor &&
		RecieveLights == _Other.RecieveLights &&
		RecieveShadows == _Other.RecieveShadows &&
		CastShadows == _Other.CastShadows;
}

const bool BFW::Renderer::MeshSettings::operator!= (const MeshSettings& _Other) const
{
	return
		Transparent != _Other.Transparent ||
		WireFrame != _Other.WireFrame ||
		WireFrameColor != _Other.WireFrameColor ||
		RecieveLights != _Other.RecieveLights ||
		RecieveShadows != _Other.RecieveShadows ||
		CastShadows != _Other.CastShadows;
}

BFW::Renderer::MeshSettings& BFW::Renderer::MeshSettings::operator= (const MeshSettings& _Other)
{
	if (this == &_Other)
	{
		return *this;
	}

	Transparent = _Other.Transparent;
	WireFrame = _Other.WireFrame;
	WireFrameColor = _Other.WireFrameColor;
	RecieveLights = _Other.RecieveLights;
	RecieveShadows = _Other.RecieveShadows;
	CastShadows = _Other.CastShadows;

	return *this;
}

BFW::Renderer::MeshSettings& BFW::Renderer::MeshSettings::operator= (MeshSettings&& _Other) noexcept
{
	if (this == &_Other)
	{
		return *this;
	}

	Transparent = _Other.Transparent;
	WireFrame = _Other.WireFrame;
	WireFrameColor = (Math::Vec4&&)(_Other.WireFrameColor);
	RecieveLights = _Other.RecieveLights;
	RecieveShadows = _Other.RecieveShadows;
	CastShadows = _Other.CastShadows;

	_Other.Transparent = false;
	_Other.WireFrame = false;
	_Other.RecieveLights = true;
	_Other.RecieveShadows = true;
	_Other.CastShadows = true;

	return *this;
}



BFW::Renderer::DefaultsStorage::DefaultsStorage() :
	WhiteSDR(), WhiteHDR(), CubeWhiteSDR(), CubeWhiteHDR(),
	MissingSDR(), MissingHDR(), CubeMissingSDR(), CubeMissingHDR(),
	UnitMeshes()
{

}

BFW::Renderer::DefaultsStorage::DefaultsStorage(DefaultsStorage&& _Other) noexcept :
	WhiteSDR((SharedPointer<Assets::BitMap>&&)(_Other.WhiteSDR)), WhiteHDR((SharedPointer<Assets::Hdr>&&)(_Other.WhiteHDR)), CubeWhiteSDR((SharedPointer<Assets::CubeBitMap>&&)(_Other.CubeWhiteSDR)), CubeWhiteHDR((SharedPointer<Assets::CubeHdr>&&)(_Other.CubeWhiteHDR)),
	MissingSDR((SharedPointer<Assets::BitMap>&&)(_Other.MissingSDR)), MissingHDR((SharedPointer<Assets::Hdr>&&)(_Other.MissingHDR)), CubeMissingSDR((SharedPointer<Assets::CubeBitMap>&&)(_Other.CubeMissingSDR)), CubeMissingHDR((SharedPointer<Assets::CubeHdr>&&)(_Other.CubeMissingHDR)),
	UnitMeshes((SharedPointer<Assets::WaveFrontObj>&&)(_Other.UnitMeshes))
{

}

BFW::Renderer::DefaultsStorage& BFW::Renderer::DefaultsStorage::operator= (DefaultsStorage&& _Other) noexcept
{
	if (this == &_Other)
	{
		return *this;
	}

	WhiteSDR = (SharedPointer<Assets::BitMap>&&)(_Other.WhiteSDR);
	WhiteHDR = (SharedPointer<Assets::Hdr>&&)(_Other.WhiteHDR);
	CubeWhiteSDR = (SharedPointer<Assets::CubeBitMap>&&)(_Other.CubeWhiteSDR);
	CubeWhiteHDR = (SharedPointer<Assets::CubeHdr>&&)(_Other.CubeWhiteHDR);
	MissingSDR = (SharedPointer<Assets::BitMap>&&)(_Other.MissingSDR);
	MissingHDR = (SharedPointer<Assets::Hdr>&&)(_Other.MissingHDR);
	CubeMissingSDR = (SharedPointer<Assets::CubeBitMap>&&)(_Other.CubeMissingSDR);
	CubeMissingHDR = (SharedPointer<Assets::CubeHdr>&&)(_Other.CubeMissingHDR);
	UnitMeshes = (SharedPointer<Assets::WaveFrontObj>&&)(_Other.UnitMeshes);

	return *this;
}



BFW::Renderer::Frame::Frame() : Color(), Depth(), Albedo(), SpecularColor(), SpecularExponent(), EmissionColor(), Roughness(), Metalness(), AmbientOcclusion(), AmbientColor(), ThinFilm(), ThinFilmIOR(), Sheen(), SheenColor(), ClearCoat(), ClearCoatColor(), ClearCoatRoughness(), Anisotropy(), AnisotropyRotation(), Displacement(), Position(), Normal(), Tangent(), ClearCoatNormal(), Decal(), Bump()
{

}

BFW::Renderer::Frame::Frame(const Frame& _Other) : Color(_Other.Color), Depth(_Other.Depth), Albedo(_Other.Albedo), SpecularColor(_Other.SpecularColor), SpecularExponent(_Other.SpecularExponent), EmissionColor(_Other.EmissionColor), Roughness(_Other.Roughness), Metalness(_Other.Metalness), AmbientOcclusion(_Other.AmbientOcclusion), AmbientColor(_Other.AmbientColor), ThinFilm(_Other.ThinFilm), ThinFilmIOR(_Other.ThinFilmIOR), Sheen(_Other.Sheen), SheenColor(_Other.SheenColor), ClearCoat(_Other.ClearCoat), ClearCoatColor(_Other.ClearCoatColor), ClearCoatRoughness(_Other.ClearCoatRoughness), Anisotropy(_Other.Anisotropy), AnisotropyRotation(_Other.AnisotropyRotation), Displacement(_Other.Displacement), Position(_Other.Position), Normal(_Other.Normal), Tangent(_Other.Tangent), ClearCoatNormal(_Other.ClearCoatNormal), Decal(_Other.Decal), Bump(_Other.Bump)
{

}

BFW::Renderer::Frame::Frame(Frame&& _Other) noexcept : Color((Assets::BitMap&&)(_Other.Color)), Depth((Assets::Hdr&&)(_Other.Depth)), Albedo((Assets::BitMap&&)(_Other.Albedo)), SpecularColor((Assets::BitMap&&)(_Other.SpecularColor)), SpecularExponent((Assets::Hdr&&)(_Other.SpecularExponent)), EmissionColor((Assets::Hdr&&)(_Other.EmissionColor)), Roughness((Assets::BitMap&&)(_Other.Roughness)), Metalness((Assets::BitMap&&)(_Other.Metalness)), AmbientOcclusion((Assets::BitMap&&)(_Other.AmbientOcclusion)), AmbientColor((Assets::BitMap&&)(_Other.AmbientColor)), ThinFilm((Assets::Hdr&&)(_Other.ThinFilm)), ThinFilmIOR((Assets::Hdr&&)(_Other.ThinFilmIOR)), Sheen((Assets::BitMap&&)(_Other.Sheen)), SheenColor((Assets::BitMap&&)(_Other.SheenColor)), ClearCoat((Assets::BitMap&&)(_Other.ClearCoat)), ClearCoatColor((Assets::BitMap&&)(_Other.ClearCoatColor)), ClearCoatRoughness((Assets::BitMap&&)(_Other.ClearCoatRoughness)), Anisotropy((Assets::BitMap&&)(_Other.Anisotropy)), AnisotropyRotation((Assets::BitMap&&)(_Other.AnisotropyRotation)), Displacement((Assets::Hdr&&)(_Other.Displacement)), Position((Assets::Hdr&&)(_Other.Position)), Normal((Assets::BitMap&&)(_Other.Normal)), Tangent((Assets::BitMap&&)(_Other.Tangent)), ClearCoatNormal((Assets::BitMap&&)(_Other.ClearCoatNormal)), Decal((Assets::BitMap&&)(_Other.Decal)), Bump((Assets::BitMap&&)(_Other.Bump))
{

}

BFW::Renderer::Frame::~Frame()
{
	Destroy();
}

const bool BFW::Renderer::Frame::Create(const size_t _Width, const size_t _Height, const Graphics::Context& _Context, std::mutex* _ContextMutex)
{
	if (!Color.Create(_Width, _Height, 3) || !Color.CreateTexture(_Context, _ContextMutex))
	{
		Destroy();
		return false;
	}

	if (!Depth.Create(_Width, _Height, 1) || !Depth.CreateTexture(_Context, _ContextMutex))
	{
		Destroy();
		return false;
	}

	if (!Albedo.Create(_Width, _Height, 3) || !Albedo.CreateTexture(_Context, _ContextMutex))
	{
		Destroy();
		return false;
	}

	if (!SpecularColor.Create(_Width, _Height, 3) || !SpecularColor.CreateTexture(_Context, _ContextMutex))
	{
		Destroy();
		return false;
	}

	if (!SpecularExponent.Create(_Width, _Height, 1) || !SpecularExponent.CreateTexture(_Context, _ContextMutex))
	{
		Destroy();
		return false;
	}

	if (!EmissionColor.Create(_Width, _Height, 3) || !EmissionColor.CreateTexture(_Context, _ContextMutex))
	{
		Destroy();
		return false;
	}

	if (!Roughness.Create(_Width, _Height, 1) || !Roughness.CreateTexture(_Context, _ContextMutex))
	{
		Destroy();
		return false;
	}

	if (!Metalness.Create(_Width, _Height, 1) || !Metalness.CreateTexture(_Context, _ContextMutex))
	{
		Destroy();
		return false;
	}

	if (!AmbientOcclusion.Create(_Width, _Height, 1) || !AmbientOcclusion.CreateTexture(_Context, _ContextMutex))
	{
		Destroy();
		return false;
	}

	if (!AmbientColor.Create(_Width, _Height, 3) || !AmbientColor.CreateTexture(_Context, _ContextMutex))
	{
		Destroy();
		return false;
	}

	if (!ThinFilm.Create(_Width, _Height, 1) || !ThinFilm.CreateTexture(_Context, _ContextMutex))
	{
		Destroy();
		return false;
	}

	if (!ThinFilmIOR.Create(_Width, _Height, 1) || !ThinFilmIOR.CreateTexture(_Context, _ContextMutex))
	{
		Destroy();
		return false;
	}

	if (!Sheen.Create(_Width, _Height, 1) || !Sheen.CreateTexture(_Context, _ContextMutex))
	{
		Destroy();
		return false;
	}

	if (!SheenColor.Create(_Width, _Height, 3) || !SheenColor.CreateTexture(_Context, _ContextMutex))
	{
		Destroy();
		return false;
	}

	if (!ClearCoat.Create(_Width, _Height, 1) || !ClearCoat.CreateTexture(_Context, _ContextMutex))
	{
		Destroy();
		return false;
	}

	if (!ClearCoatColor.Create(_Width, _Height, 3) || !ClearCoatColor.CreateTexture(_Context, _ContextMutex))
	{
		Destroy();
		return false;
	}

	if (!ClearCoatRoughness.Create(_Width, _Height, 1) || !ClearCoatRoughness.CreateTexture(_Context, _ContextMutex))
	{
		Destroy();
		return false;
	}

	if (!Anisotropy.Create(_Width, _Height, 1) || !Anisotropy.CreateTexture(_Context, _ContextMutex))
	{
		Destroy();
		return false;
	}

	if (!AnisotropyRotation.Create(_Width, _Height, 1) || !AnisotropyRotation.CreateTexture(_Context, _ContextMutex))
	{
		Destroy();
		return false;
	}

	if (!Displacement.Create(_Width, _Height, 1) || !Displacement.CreateTexture(_Context, _ContextMutex))
	{
		Destroy();
		return false;
	}

	if (!Position.Create(_Width, _Height, 3) || !Position.CreateTexture(_Context, _ContextMutex))
	{
		Destroy();
		return false;
	}

	if (!Normal.Create(_Width, _Height, 3) || !Normal.CreateTexture(_Context, _ContextMutex))
	{
		Destroy();
		return false;
	}

	if (!Tangent.Create(_Width, _Height, 3) || !Tangent.CreateTexture(_Context, _ContextMutex))
	{
		Destroy();
		return false;
	}

	if (!ClearCoatNormal.Create(_Width, _Height, 3) || !ClearCoatNormal.CreateTexture(_Context, _ContextMutex))
	{
		Destroy();
		return false;
	}

	if (!Decal.Create(_Width, _Height, 1) || !Decal.CreateTexture(_Context, _ContextMutex))
	{
		Destroy();
		return false;
	}

	if (!Bump.Create(_Width, _Height, 1) || !Bump.CreateTexture(_Context, _ContextMutex))
	{
		Destroy();
		return false;
	}

	return true;
}

void BFW::Renderer::Frame::Destroy()
{
	Color.Destroy();
	Depth.Destroy();
	Albedo.Destroy();
	SpecularColor.Destroy();
	SpecularExponent.Destroy();
	EmissionColor.Destroy();
	Roughness.Destroy();
	Metalness.Destroy();
	AmbientOcclusion.Destroy();
	AmbientColor.Destroy();
	ThinFilm.Destroy();
	ThinFilmIOR.Destroy();
	Sheen.Destroy();
	SheenColor.Destroy();
	ClearCoat.Destroy();
	ClearCoatColor.Destroy();
	ClearCoatRoughness.Destroy();
	Anisotropy.Destroy();
	AnisotropyRotation.Destroy();
	Displacement.Destroy();
	Position.Destroy();
	Normal.Destroy();
	Tangent.Destroy();
	ClearCoatNormal.Destroy();
	Decal.Destroy();
	Bump.Destroy();
}

const BFW::Assets::BitMap& BFW::Renderer::Frame::GetColor() const
{
	return Color;
}

const BFW::Assets::Hdr& BFW::Renderer::Frame::GetDepth() const
{
	return Depth;
}

const BFW::Assets::BitMap& BFW::Renderer::Frame::GetAlbedo() const
{
	return Albedo;
}

const BFW::Assets::BitMap& BFW::Renderer::Frame::GetSpecularColor() const
{
	return SpecularColor;
}

const BFW::Assets::Hdr& BFW::Renderer::Frame::GetSpecularExponent() const
{
	return SpecularExponent;
}

const BFW::Assets::Hdr& BFW::Renderer::Frame::GetEmissionColor() const
{
	return EmissionColor;
}

const BFW::Assets::BitMap& BFW::Renderer::Frame::GetRoughness() const
{
	return Roughness;
}

const BFW::Assets::BitMap& BFW::Renderer::Frame::GetMetalness() const
{
	return Metalness;
}

const BFW::Assets::BitMap& BFW::Renderer::Frame::GetAmbientOcclusion() const
{
	return AmbientOcclusion;
}

const BFW::Assets::BitMap& BFW::Renderer::Frame::GetAmbientColor() const
{
	return AmbientColor;
}

const BFW::Assets::Hdr& BFW::Renderer::Frame::GetThinFilm() const
{
	return ThinFilm;
}

const BFW::Assets::Hdr& BFW::Renderer::Frame::GetThinFilmIOR() const
{
	return ThinFilmIOR;
}

const BFW::Assets::BitMap& BFW::Renderer::Frame::GetSheen() const
{
	return Sheen;
}

const BFW::Assets::BitMap& BFW::Renderer::Frame::GetSheenColor() const
{
	return SheenColor;
}

const BFW::Assets::BitMap& BFW::Renderer::Frame::GetClearCoat() const
{
	return ClearCoat;
}

const BFW::Assets::BitMap& BFW::Renderer::Frame::GetClearCoatColor() const
{
	return ClearCoatColor;
}

const BFW::Assets::BitMap& BFW::Renderer::Frame::GetClearCoatRoughness() const
{
	return ClearCoatRoughness;
}

const BFW::Assets::BitMap& BFW::Renderer::Frame::GetAnisotropy() const
{
	return Anisotropy;
}

const BFW::Assets::BitMap& BFW::Renderer::Frame::GetAnisotropyRotation() const
{
	return AnisotropyRotation;
}

const BFW::Assets::Hdr& BFW::Renderer::Frame::GetDisplacement() const
{
	return Displacement;
}

const BFW::Assets::BitMap& BFW::Renderer::Frame::GetNormal() const
{
	return Normal;
}

const BFW::Assets::BitMap& BFW::Renderer::Frame::GetTangent() const
{
	return Tangent;
}

const BFW::Assets::BitMap& BFW::Renderer::Frame::GetClearCoatNormal() const
{
	return ClearCoatNormal;
}

const BFW::Assets::BitMap& BFW::Renderer::Frame::GetDecal() const
{
	return Decal;
}

const BFW::Assets::BitMap& BFW::Renderer::Frame::GetBump() const
{
	return Bump;
}

BFW::Renderer::Frame& BFW::Renderer::Frame::operator= (const Frame& _Other)
{
	if (this == &_Other)
	{
		return *this;
	}

	Destroy();

	Color = _Other.Color;
	Depth = _Other.Depth;
	Albedo = _Other.Albedo;
	SpecularColor = _Other.SpecularColor;
	SpecularExponent = _Other.SpecularExponent;
	EmissionColor = _Other.EmissionColor;
	Roughness = _Other.Roughness;
	Metalness = _Other.Metalness;
	AmbientOcclusion = _Other.AmbientOcclusion;
	AmbientColor = _Other.AmbientColor;
	ThinFilm = _Other.ThinFilm;
	ThinFilmIOR = _Other.ThinFilmIOR;
	Sheen = _Other.Sheen;
	SheenColor = _Other.SheenColor;
	ClearCoat = _Other.ClearCoat;
	ClearCoatColor = _Other.ClearCoatColor;
	ClearCoatRoughness = _Other.ClearCoatRoughness;
	Anisotropy = _Other.Anisotropy;
	AnisotropyRotation = _Other.AnisotropyRotation;
	Displacement = _Other.Displacement;
	Position = _Other.Position;
	Normal = _Other.Normal;
	Tangent = _Other.Tangent;
	ClearCoatNormal = _Other.ClearCoatNormal;
	Decal = _Other.Decal;
	Bump = _Other.Bump;

	return *this;
}

BFW::Renderer::Frame& BFW::Renderer::Frame::operator= (Frame&& _Other) noexcept
{
	if (this == &_Other)
	{
		return *this;
	}

	Destroy();

	Color = (Assets::BitMap&&)(_Other.Color);
	Depth = (Assets::Hdr&&)(_Other.Depth);
	Albedo = (Assets::BitMap&&)(_Other.Albedo);
	SpecularColor = (Assets::BitMap&&)(_Other.SpecularColor);
	SpecularExponent = (Assets::Hdr&&)(_Other.SpecularExponent);
	EmissionColor = (Assets::Hdr&&)(_Other.EmissionColor);
	Roughness = (Assets::BitMap&&)(_Other.Roughness);
	Metalness = (Assets::BitMap&&)(_Other.Metalness);
	AmbientOcclusion = (Assets::BitMap&&)(_Other.AmbientOcclusion);
	AmbientColor = (Assets::BitMap&&)(_Other.AmbientColor);
	ThinFilm = (Assets::Hdr&&)(_Other.ThinFilm);
	ThinFilmIOR = (Assets::Hdr&&)(_Other.ThinFilmIOR);
	Sheen = (Assets::BitMap&&)(_Other.Sheen);
	SheenColor = (Assets::BitMap&&)(_Other.SheenColor);
	ClearCoat = (Assets::BitMap&&)(_Other.ClearCoat);
	ClearCoatColor = (Assets::BitMap&&)(_Other.ClearCoatColor);
	ClearCoatRoughness = (Assets::BitMap&&)(_Other.ClearCoatRoughness);
	Anisotropy = (Assets::BitMap&&)(_Other.Anisotropy);
	AnisotropyRotation = (Assets::BitMap&&)(_Other.AnisotropyRotation);
	Displacement = (Assets::Hdr&&)(_Other.Displacement);
	Position = (Assets::Hdr&&)(_Other.Position);
	Normal = (Assets::BitMap&&)(_Other.Normal);
	Tangent = (Assets::BitMap&&)(_Other.Tangent);
	ClearCoatNormal = (Assets::BitMap&&)(_Other.ClearCoatNormal);
	Decal = (Assets::BitMap&&)(_Other.Decal);
	Bump = (Assets::BitMap&&)(_Other.Bump);

	return *this;
}



BFW::Renderer::Queue::Queue() :
	Mutex(new std::mutex()),
	Defaults(),
	Camera(UniquePointer<ECS::CameraComponent>::MakeUnique(ECS::CameraComponent())),
	InstancedSpritesParentModels(), InstancedSpritesTransforms(), InstancedSpritesComponents(), InstancedSpritesGUIDs(),
	ForwardSpritesParentModels(), ForwardSpritesTransforms(), ForwardSpritesComponents(), ForwardSpritesGUIDs(),
	CompositMeshesParentModels(), CompositMeshesTransforms(), CompositMeshesComponents(), CompositMeshesGUIDs(),
	ForwardMeshesParentModels(), ForwardMeshesTransforms(), ForwardMeshesComponents(), ForwardMeshesGUIDs(),
	LightsTransforms(), LightsComponents()
{
	if (!Mutex)
	{
		throw nullptr;
	}
}

BFW::Renderer::Queue::Queue(const Queue& _Other) :
	Mutex(new std::mutex()),
	Defaults(),
	Camera(UniquePointer<ECS::CameraComponent>::MakeUnique(ECS::CameraComponent())),
	InstancedSpritesParentModels(), InstancedSpritesTransforms(), InstancedSpritesComponents(), InstancedSpritesGUIDs(),
	ForwardSpritesParentModels(), ForwardSpritesTransforms(), ForwardSpritesComponents(), ForwardSpritesGUIDs(),
	CompositMeshesParentModels(), CompositMeshesTransforms(), CompositMeshesComponents(), CompositMeshesGUIDs(),
	ForwardMeshesParentModels(), ForwardMeshesTransforms(), ForwardMeshesComponents(), ForwardMeshesGUIDs(),
	LightsTransforms(), LightsComponents()
{
	if (!Mutex)
	{
		throw nullptr;
	}

	_Other.Mutex->lock();

	Defaults = _Other.Defaults;
	*Camera = *_Other.Camera;
	InstancedSpritesParentModels = _Other.InstancedSpritesParentModels;
	InstancedSpritesTransforms = _Other.InstancedSpritesTransforms;
	InstancedSpritesComponents = _Other.InstancedSpritesComponents;
	InstancedSpritesGUIDs = _Other.InstancedSpritesGUIDs;
	ForwardSpritesParentModels = _Other.ForwardSpritesParentModels;
	ForwardSpritesTransforms = _Other.ForwardSpritesTransforms;
	ForwardSpritesComponents = _Other.ForwardSpritesComponents;
	ForwardSpritesGUIDs = _Other.ForwardSpritesGUIDs;
	CompositMeshesParentModels = _Other.CompositMeshesParentModels;
	CompositMeshesTransforms = _Other.CompositMeshesTransforms;
	CompositMeshesComponents = _Other.CompositMeshesComponents;
	CompositMeshesGUIDs = _Other.CompositMeshesGUIDs;
	ForwardMeshesParentModels = _Other.ForwardMeshesParentModels;
	ForwardMeshesTransforms = _Other.ForwardMeshesTransforms;
	ForwardMeshesComponents = _Other.ForwardMeshesComponents;
	ForwardMeshesGUIDs = _Other.ForwardMeshesGUIDs;
	LightsTransforms = _Other.LightsTransforms;
	LightsComponents = _Other.LightsComponents;

	_Other.Mutex->unlock();
}

BFW::Renderer::Queue::Queue(Queue&& _Other) noexcept :
	Mutex(new std::mutex()),
	Defaults(),
	Camera(UniquePointer<ECS::CameraComponent>::MakeUnique(ECS::CameraComponent())),
	InstancedSpritesParentModels(), InstancedSpritesTransforms(), InstancedSpritesComponents(), InstancedSpritesGUIDs(),
	ForwardSpritesParentModels(), ForwardSpritesTransforms(), ForwardSpritesComponents(), ForwardSpritesGUIDs(),
	CompositMeshesParentModels(), CompositMeshesTransforms(), CompositMeshesComponents(), CompositMeshesGUIDs(),
	ForwardMeshesParentModels(), ForwardMeshesTransforms(), ForwardMeshesComponents(), ForwardMeshesGUIDs(),
	LightsTransforms(), LightsComponents()
{
	if (!Mutex)
	{
		throw nullptr;
	}

	_Other.Mutex->lock();

	Defaults = (DefaultsStorage&&)(_Other.Defaults);
	*Camera = (ECS::CameraComponent&&)(_Other.Camera);
	InstancedSpritesParentModels = (Vector<Math::Mat4>&&)(_Other.InstancedSpritesParentModels);
	InstancedSpritesTransforms = (Vector<ECS::TransformComponent>&&)(_Other.InstancedSpritesTransforms);
	InstancedSpritesComponents = (Vector<ECS::SpriteComponent>&&)(_Other.InstancedSpritesComponents);
	InstancedSpritesGUIDs = (Vector<uint64_t>&&)(_Other.InstancedSpritesGUIDs);
	ForwardSpritesParentModels = (Vector<Math::Mat4>&&)(_Other.ForwardSpritesParentModels);
	ForwardSpritesTransforms = (Vector<ECS::TransformComponent>&&)(_Other.ForwardSpritesTransforms);
	ForwardSpritesComponents = (Vector<ECS::SpriteComponent>&&)(_Other.ForwardSpritesComponents);
	ForwardSpritesGUIDs = (Vector<uint64_t>&&)(_Other.ForwardSpritesGUIDs);
	CompositMeshesParentModels = (Vector<Math::Mat4>&&)(_Other.CompositMeshesParentModels);
	CompositMeshesTransforms = (Vector<ECS::TransformComponent>&&)(_Other.CompositMeshesTransforms);
	CompositMeshesComponents = (Vector<ECS::MeshComponent>&&)(_Other.CompositMeshesComponents);
	CompositMeshesGUIDs = (Vector<uint64_t>&&)(_Other.CompositMeshesGUIDs);
	ForwardMeshesParentModels = (Vector<Math::Mat4>&&)(_Other.ForwardMeshesParentModels);
	ForwardMeshesTransforms = (Vector<ECS::TransformComponent>&&)(_Other.ForwardMeshesTransforms);
	ForwardMeshesComponents = (Vector<ECS::MeshComponent>&&)(_Other.ForwardMeshesComponents);
	ForwardMeshesGUIDs = (Vector<uint64_t>&&)(_Other.ForwardMeshesGUIDs);
	LightsTransforms = (Vector<ECS::TransformComponent>&&)(_Other.LightsTransforms);
	LightsComponents = (Vector<ECS::LightComponent>&&)(_Other.LightsComponents);

	_Other.Mutex->unlock();
}

BFW::Renderer::Queue::~Queue()
{
	delete Mutex;
}

void BFW::Renderer::Queue::SubmitDefaults(const DefaultsStorage& _Defaults)
{
	Mutex->lock();
	Defaults = _Defaults;
	Mutex->unlock();
}

void BFW::Renderer::Queue::SubmitCamera(const ECS::CameraComponent& _Camera)
{
	Mutex->lock();
	*Camera = _Camera;
	Mutex->unlock();
}

void BFW::Renderer::Queue::SubmitSprite(const Math::Mat4& _ParentModel, const ECS::TransformComponent& _TransformComponent, const ECS::SpriteComponent& _SpriteComponent, const uint64_t _GUID)
{
	Mutex->lock();

	if (_SpriteComponent.GetSettings().Transparent || _SpriteComponent.GetShaderProgramName().size())
	{
		ForwardSpritesParentModels.PushBack(_ParentModel);
		ForwardSpritesTransforms.PushBack(_TransformComponent);
		ForwardSpritesComponents.PushBack(_SpriteComponent);
		ForwardSpritesGUIDs.PushBack(_GUID);
	}
	else
	{
		InstancedSpritesParentModels.PushBack(_ParentModel);
		InstancedSpritesTransforms.PushBack(_TransformComponent);
		InstancedSpritesComponents.PushBack(_SpriteComponent);
		InstancedSpritesGUIDs.PushBack(_GUID);
	}

	Mutex->unlock();
}

void BFW::Renderer::Queue::SubmitMesh(const Math::Mat4& _ParentModel, const ECS::TransformComponent& _TransformComponent, const ECS::MeshComponent& _MeshComponent, const uint64_t _GUID)
{
	Mutex->lock();

	if (_MeshComponent.GetSettings().Transparent || _MeshComponent.GetShaderProgramName().size())
	{
		ForwardMeshesParentModels.PushBack(_ParentModel);
		ForwardMeshesTransforms.PushBack(_TransformComponent);
		ForwardMeshesComponents.PushBack(_MeshComponent);
		ForwardMeshesGUIDs.PushBack(_GUID);
	}
	else
	{
		CompositMeshesParentModels.PushBack(_ParentModel);
		CompositMeshesTransforms.PushBack(_TransformComponent);
		CompositMeshesComponents.PushBack(_MeshComponent);
		CompositMeshesGUIDs.PushBack(_GUID);
	}

	Mutex->unlock();
}

void BFW::Renderer::Queue::SubmitLight(const ECS::TransformComponent& _TransformComponent, const ECS::LightComponent& _LightComponent)
{
	Mutex->lock();
	LightsTransforms.PushBack(_TransformComponent);
	LightsComponents.PushBack(_LightComponent);
	Mutex->unlock();
}

BFW::Renderer::Queue& BFW::Renderer::Queue::operator= (const Queue& _Other)
{
	if (this == &_Other)
	{
		return *this;
	}

	if (Mutex < _Other.Mutex)
	{
		Mutex->lock();
		_Other.Mutex->lock();
	}
	else
	{
		_Other.Mutex->lock();
		Mutex->lock();
	}

	Defaults = _Other.Defaults;
	*Camera = *_Other.Camera;
	InstancedSpritesParentModels = _Other.InstancedSpritesParentModels;
	InstancedSpritesTransforms = _Other.InstancedSpritesTransforms;
	InstancedSpritesComponents = _Other.InstancedSpritesComponents;
	InstancedSpritesGUIDs = _Other.InstancedSpritesGUIDs;
	ForwardSpritesParentModels = _Other.ForwardSpritesParentModels;
	ForwardSpritesTransforms = _Other.ForwardSpritesTransforms;
	ForwardSpritesComponents = _Other.ForwardSpritesComponents;
	ForwardSpritesGUIDs = _Other.ForwardSpritesGUIDs;
	CompositMeshesParentModels = _Other.CompositMeshesParentModels;
	CompositMeshesTransforms = _Other.CompositMeshesTransforms;
	CompositMeshesComponents = _Other.CompositMeshesComponents;
	CompositMeshesGUIDs = _Other.CompositMeshesGUIDs;
	ForwardMeshesParentModels = _Other.ForwardMeshesParentModels;
	ForwardMeshesTransforms = _Other.ForwardMeshesTransforms;
	ForwardMeshesComponents = _Other.ForwardMeshesComponents;
	ForwardMeshesGUIDs = _Other.ForwardMeshesGUIDs;
	LightsTransforms = _Other.LightsTransforms;
	LightsComponents = _Other.LightsComponents;

	Mutex->unlock();
	_Other.Mutex->unlock();

	return *this;
}

BFW::Renderer::Queue& BFW::Renderer::Queue::operator= (Queue&& _Other) noexcept
{
	if (this == &_Other)
	{
		return *this;
	}

	if (Mutex < _Other.Mutex)
	{
		Mutex->lock();
		_Other.Mutex->lock();
	}
	else
	{
		_Other.Mutex->lock();
		Mutex->lock();
	}

	Defaults = (DefaultsStorage&&)(_Other.Defaults);
	*Camera = (ECS::CameraComponent&&)(_Other.Camera);
	InstancedSpritesParentModels = (Vector<Math::Mat4>&&)(_Other.InstancedSpritesParentModels);
	InstancedSpritesTransforms = (Vector<ECS::TransformComponent>&&)(_Other.InstancedSpritesTransforms);
	InstancedSpritesComponents = (Vector<ECS::SpriteComponent>&&)(_Other.InstancedSpritesComponents);
	InstancedSpritesGUIDs = (Vector<uint64_t>&&)(_Other.InstancedSpritesGUIDs);
	ForwardSpritesParentModels = (Vector<Math::Mat4>&&)(_Other.ForwardSpritesParentModels);
	ForwardSpritesTransforms = (Vector<ECS::TransformComponent>&&)(_Other.ForwardSpritesTransforms);
	ForwardSpritesComponents = (Vector<ECS::SpriteComponent>&&)(_Other.ForwardSpritesComponents);
	ForwardSpritesGUIDs = (Vector<uint64_t>&&)(_Other.ForwardSpritesGUIDs);
	CompositMeshesParentModels = (Vector<Math::Mat4>&&)(_Other.CompositMeshesParentModels);
	CompositMeshesTransforms = (Vector<ECS::TransformComponent>&&)(_Other.CompositMeshesTransforms);
	CompositMeshesComponents = (Vector<ECS::MeshComponent>&&)(_Other.CompositMeshesComponents);
	CompositMeshesGUIDs = (Vector<uint64_t>&&)(_Other.CompositMeshesGUIDs);
	ForwardMeshesParentModels = (Vector<Math::Mat4>&&)(_Other.ForwardMeshesParentModels);
	ForwardMeshesTransforms = (Vector<ECS::TransformComponent>&&)(_Other.ForwardMeshesTransforms);
	ForwardMeshesComponents = (Vector<ECS::MeshComponent>&&)(_Other.ForwardMeshesComponents);
	ForwardMeshesGUIDs = (Vector<uint64_t>&&)(_Other.ForwardMeshesGUIDs);
	LightsTransforms = (Vector<ECS::TransformComponent>&&)(_Other.LightsTransforms);
	LightsComponents = (Vector<ECS::LightComponent>&&)(_Other.LightsComponents);

	Mutex->unlock();
	_Other.Mutex->unlock();

	return *this;
}

#ifdef __GNUC__

#pragma GCC diagnostic pop

#endif
