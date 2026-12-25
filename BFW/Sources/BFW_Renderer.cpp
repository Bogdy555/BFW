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
