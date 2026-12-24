#include "../Headers/BFW.hpp"



static const bool TextureAtlasLoadPath(const BFW_CHAR_TYPE* _Path, const BFW_CHAR_TYPE* _CurrentPath, BFW_STRING_TYPE& _Name)
{
	bool _IsAbsolute = std::filesystem::path(_Name).is_absolute();

	if (_Path != nullptr && _CurrentPath != nullptr && !_IsAbsolute)
	{
		try
		{
			_Name =
				std::filesystem::relative
				(
					std::filesystem::weakly_canonical((std::filesystem::absolute(_Path).parent_path() / _Name).lexically_normal()),
					std::filesystem::weakly_canonical(std::filesystem::absolute(_CurrentPath).lexically_normal())
				);
		}
		catch (...)
		{
			return false;
		}
	}

	for (size_t _Index = 0; _Index < _Name.size(); _Index++)
	{
		if (_Name[_Index] == BFW_STRING_PREFIX('\\'))
		{
			_Name[_Index] = BFW_STRING_PREFIX('/');
		}
	}

	if (!_IsAbsolute && !_Name.starts_with(BFW_STRING_PREFIX("./")) && !_Name.starts_with(BFW_STRING_PREFIX("../")))
	{
		if (_Name == BFW_STRING_PREFIX("."))
		{
			_Name = BFW_STRING_PREFIX("./");
		}
		else if (_Name == BFW_STRING_PREFIX(".."))
		{
			_Name = BFW_STRING_PREFIX("../");
		}
		else if (_Name.starts_with(BFW_STRING_PREFIX("/")))
		{
			_Name = BFW_STRING_PREFIX('.') + _Name;
		}
		else
		{
			_Name = BFW_STRING_PREFIX("./") + _Name;
		}
	}

	if (_Path != nullptr && _CurrentPath != nullptr && !_IsAbsolute)
	{
		try
		{
			BFW_STRING_TYPE _TruePath = std::filesystem::weakly_canonical((std::filesystem::absolute(_CurrentPath) / _Name).lexically_normal());

			if (std::filesystem::exists(_TruePath) && !std::filesystem::is_regular_file(_TruePath))
			{
				return false;
			}
		}
		catch (...)
		{
			return false;
		}
	}
	else
	{
		try
		{
			if (std::filesystem::exists(_Name) && !std::filesystem::is_regular_file(_Name))
			{
				return false;
			}
		}
		catch (...)
		{
			return false;
		}
	}

	return true;
}



BFW::Assets::Sprite::Sprite() : UnitsX(0), UnitsY(0), OffsetX(0), OffsetY(0), FlipX(false), FlipY(false)
{

}

BFW::Assets::Sprite::Sprite(const size_t _UnitsX, const size_t _UnitsY, const size_t _OffsetX, const size_t _OffsetY, const bool _FlipX, const bool _FlipY) : UnitsX(_UnitsX), UnitsY(_UnitsY), OffsetX(_OffsetX), OffsetY(_OffsetY), FlipX(_FlipX), FlipY(_FlipY)
{

}

BFW::Assets::Sprite::Sprite(Sprite&& _Other) noexcept : UnitsX(_Other.UnitsX), UnitsY(_Other.UnitsY), OffsetX(_Other.OffsetX), OffsetY(_Other.OffsetY), FlipX(_Other.FlipX), FlipY(_Other.FlipY)
{
	_Other.UnitsX = 0;
	_Other.UnitsY = 0;
	_Other.OffsetX = 0;
	_Other.OffsetY = 0;
	_Other.FlipX = false;
	_Other.FlipY = false;
}

BFW::Assets::Sprite& BFW::Assets::Sprite::operator= (Sprite&& _Other) noexcept
{
	if (this == &_Other)
	{
		return *this;
	}

	UnitsX = _Other.UnitsX;
	UnitsY = _Other.UnitsY;
	OffsetX = _Other.OffsetX;
	OffsetY = _Other.OffsetY;
	FlipX = _Other.FlipX;
	FlipY = _Other.FlipY;

	_Other.UnitsX = 0;
	_Other.UnitsY = 0;
	_Other.OffsetX = 0;
	_Other.OffsetY = 0;
	_Other.FlipX = false;
	_Other.FlipY = false;

	return *this;
}



BFW::Assets::TextureAtlas::TextureAtlas() : SpriteNames(), Sprites(), Texture(BFW_STRING_PREFIX("")), TextureIsHDR(false), UnitsX(0), UnitsY(0)
{

}

BFW::Assets::TextureAtlas::TextureAtlas(const TextureAtlas& _Other) : SpriteNames(_Other.SpriteNames), Sprites(_Other.Sprites), Texture(_Other.Texture), TextureIsHDR(_Other.TextureIsHDR), UnitsX(_Other.UnitsX), UnitsY(_Other.UnitsY)
{

}

BFW::Assets::TextureAtlas::TextureAtlas(TextureAtlas&& _Other) noexcept : SpriteNames((Vector<BFW_STRING_TYPE>&&)(_Other.SpriteNames)), Sprites((Trie<Sprite>&&)(_Other.Sprites)), Texture(_Other.Texture), TextureIsHDR(_Other.TextureIsHDR), UnitsX(_Other.UnitsX), UnitsY(_Other.UnitsY)
{
	_Other.Texture = BFW_STRING_PREFIX("");
	_Other.TextureIsHDR = false;
	_Other.UnitsX = 0;
	_Other.UnitsY = 0;
}

BFW::Assets::TextureAtlas::~TextureAtlas()
{

}

const bool BFW::Assets::TextureAtlas::Create(const BFW_STRING_VIEW_TYPE& _Texture, const bool _TextureIsHDR, const size_t _UnitsX, const size_t _UnitsY)
{
	Destroy();

	if (!_Texture.size() || !_UnitsX || !_UnitsY)
	{
		return false;
	}

	Texture = _Texture;
	TextureIsHDR = _TextureIsHDR;
	UnitsX = _UnitsX;
	UnitsY = _UnitsY;

	return true;
}

const bool BFW::Assets::TextureAtlas::Load(const FileContent& _FileContent, const BFW_CHAR_TYPE* _Path, const BFW_CHAR_TYPE* _CurrentPath)
{
	Destroy();

	if (_Path != nullptr && _CurrentPath != nullptr && ((std::filesystem::exists(_Path) && !std::filesystem::is_regular_file(_Path)) || !std::filesystem::is_directory(_CurrentPath)))
	{
		return false;
	}

	Json _Config;

	if (!_Config.Load(_FileContent) || _Config.GetType() != _ArrayJsonType)
	{
		return false;
	}

	Vector<Json>& _Array = _Config.GetArray();

	if (!_Array.GetSize() ||
		_Array[0].GetType() != _ObjectJsonType ||
		_Array[0].GetObjectData().Tags.GetSize() != 4 ||
		_Array[0].GetObjectData().Tags[0] != "Texture" ||
		_Array[0].GetObjectData().Tags[1] != "TextureIsHDR" ||
		_Array[0].GetObjectData().Tags[2] != "UnitsX" ||
		_Array[0].GetObjectData().Tags[3] != "UnitsY" ||
		_Array[0].GetObjectData().Object.GetSize() != 4 ||
		_Array[0].GetObjectData().Object[0].GetType() != _StringJsonType ||
		_Array[0].GetObjectData().Object[1].GetType() != _BoolJsonType ||
		_Array[0].GetObjectData().Object[2].GetType() != _NumberJsonType ||
		_Array[0].GetObjectData().Object[3].GetType() != _NumberJsonType)
	{
		return false;
	}

	bool _Error = false;

	Texture = BFW_UTF8_TO_MACHINE(_Array[0].GetObjectData().Object[0].GetString(), &_Error);

	if (_Error || !Texture.size())
	{
		Destroy();
		return false;
	}

	if (!TextureAtlasLoadPath(_Path, _CurrentPath, Texture))
	{
		Destroy();
		return false;
	}

	TextureIsHDR = _Array[0].GetObjectData().Object[1].GetBool();

	float _UnitsX = _Array[0].GetObjectData().Object[2].GetNumber();
	float _UnitsY = _Array[0].GetObjectData().Object[3].GetNumber();

	if (_UnitsX <= 0.0f || _UnitsX > std::numeric_limits<size_t>::max() || _UnitsX != floorf(_UnitsX) ||
		_UnitsY <= 0.0f || _UnitsY > std::numeric_limits<size_t>::max() || _UnitsY != floorf(_UnitsY))
	{
		Destroy();
		return false;
	}

	UnitsX = (size_t)(_UnitsX);
	UnitsY = (size_t)(_UnitsY);

	for (size_t _Index = 1; _Index < _Array.GetSize(); _Index++)
	{
		if (_Array[_Index].GetType() != _ObjectJsonType ||
			_Array[_Index].GetObjectData().Tags.GetSize() != 7 ||
			_Array[_Index].GetObjectData().Tags[0] != "Name" ||
			_Array[_Index].GetObjectData().Tags[1] != "UnitsX" ||
			_Array[_Index].GetObjectData().Tags[2] != "UnitsY" ||
			_Array[_Index].GetObjectData().Tags[3] != "OffsetX" ||
			_Array[_Index].GetObjectData().Tags[4] != "OffsetY" ||
			_Array[_Index].GetObjectData().Tags[5] != "FlipX" ||
			_Array[_Index].GetObjectData().Tags[6] != "FlipY" ||
			_Array[_Index].GetObjectData().Object.GetSize() != 7 ||
			_Array[_Index].GetObjectData().Object[0].GetType() != _StringJsonType ||
			_Array[_Index].GetObjectData().Object[1].GetType() != _NumberJsonType ||
			_Array[_Index].GetObjectData().Object[2].GetType() != _NumberJsonType ||
			_Array[_Index].GetObjectData().Object[3].GetType() != _NumberJsonType ||
			_Array[_Index].GetObjectData().Object[4].GetType() != _NumberJsonType ||
			_Array[_Index].GetObjectData().Object[5].GetType() != _BoolJsonType ||
			_Array[_Index].GetObjectData().Object[6].GetType() != _BoolJsonType)
		{
			Destroy();
			return false;
		}

		BFW_STRING_TYPE _Name;
		Sprite _Sprite;

		_Name = BFW_UTF8_TO_MACHINE(_Array[_Index].GetObjectData().Object[0].GetString(), &_Error);

		if (_Error || !_Name.size())
		{
			Destroy();
			return false;
		}

		float _UnitsX = _Array[_Index].GetObjectData().Object[1].GetNumber();
		float _UnitsY = _Array[_Index].GetObjectData().Object[2].GetNumber();
		float _OffsetX = _Array[_Index].GetObjectData().Object[3].GetNumber();
		float _OffsetY = _Array[_Index].GetObjectData().Object[4].GetNumber();

		if (_UnitsX < 0.0f || _UnitsX > std::numeric_limits<size_t>::max() || _UnitsX != floorf(_UnitsX) ||
			_UnitsY < 0.0f || _UnitsY > std::numeric_limits<size_t>::max() || _UnitsY != floorf(_UnitsY) ||
			_OffsetX < 0.0f || _OffsetX > std::numeric_limits<size_t>::max() || _OffsetX != floorf(_OffsetX) ||
			_OffsetY < 0.0f || _OffsetY > std::numeric_limits<size_t>::max() || _OffsetY != floorf(_OffsetY))
		{
			Destroy();
			return false;
		}

		_Sprite.UnitsX = (size_t)(_UnitsX);
		_Sprite.UnitsY = (size_t)(_UnitsY);
		_Sprite.OffsetX = (size_t)(_OffsetX);
		_Sprite.OffsetY = (size_t)(_OffsetY);

		_Sprite.FlipX = _Array[_Index].GetObjectData().Object[5].GetBool();
		_Sprite.FlipY = _Array[_Index].GetObjectData().Object[6].GetBool();

		Emplace(_Name.c_str(), (Sprite&&)(_Sprite));
	}

	return true;
}

void BFW::Assets::TextureAtlas::Destroy()
{
	Clear();
	Texture = BFW_STRING_PREFIX("");
	TextureIsHDR = false;
	UnitsX = 0;
	UnitsY = 0;
}

BFW::Assets::Sprite& BFW::Assets::TextureAtlas::Push(const BFW_CHAR_TYPE* _Name, const Sprite& _Data)
{
	if (!_Name || _Name[0] == '\0')
	{
		throw nullptr;
	}

	bool _Found = false;

	for (size_t _Index = 0; _Index < SpriteNames.GetSize(); _Index++)
	{
		if (SpriteNames[_Index] == _Name)
		{
			_Found = true;
			break;
		}
	}

	if (!_Found)
	{
		SpriteNames.EmplaceBack(_Name);
	}

	return Sprites.Push(_Name, _Data);
}

BFW::Assets::Sprite& BFW::Assets::TextureAtlas::Emplace(const BFW_CHAR_TYPE* _Name, Sprite&& _Data)
{
	if (!_Name || _Name[0] == '\0')
	{
		throw nullptr;
	}

	bool _Found = false;

	for (size_t _Index = 0; _Index < SpriteNames.GetSize(); _Index++)
	{
		if (SpriteNames[_Index] == _Name)
		{
			_Found = true;
			break;
		}
	}

	if (!_Found)
	{
		SpriteNames.EmplaceBack(_Name);
	}

	return Sprites.Emplace(_Name, (Sprite&&)(_Data));
}

void BFW::Assets::TextureAtlas::Erase(const BFW_CHAR_TYPE* _Name)
{
	if (!_Name || _Name[0] == '\0')
	{
		throw nullptr;
	}

	for (size_t _Index = 0; _Index < SpriteNames.GetSize(); _Index++)
	{
		if (SpriteNames[_Index] == _Name)
		{
			SpriteNames.Erase(_Index);
			break;
		}
	}

	Sprites.Erase(_Name);
}

void BFW::Assets::TextureAtlas::Clear()
{
	SpriteNames.Clear();
	Sprites.Clear();
}

const BFW::Assets::FileContent BFW::Assets::TextureAtlas::Save() const
{
	Json _Config;

	_Config.SetArray();

	Vector<Json>& _Array = _Config.GetArray();

	_Array.EmplaceBack(Json()).SetObject();

	bool _Error = false;

	_Array[0].GetObjectData().Tags.PushBack("Texture");
	_Array[0].GetObjectData().Object.EmplaceBack(Json()).SetString(BFW_MACHINE_TO_UTF8(Texture, &_Error));

	if (_Error || !Texture.size())
	{
		return FileContent();
	}

	_Array[0].GetObjectData().Tags.PushBack("TextureIsHDR");
	_Array[0].GetObjectData().Object.EmplaceBack(Json()).SetBool(TextureIsHDR);

	_Array[0].GetObjectData().Tags.PushBack("UnitsX");
	_Array[0].GetObjectData().Object.EmplaceBack(Json()).SetNumber((float)(UnitsX));

	_Array[0].GetObjectData().Tags.PushBack("UnitsY");
	_Array[0].GetObjectData().Object.EmplaceBack(Json()).SetNumber((float)(UnitsY));

	for (size_t _Index = 0; _Index < SpriteNames.GetSize(); _Index++)
	{
		_Array.EmplaceBack(Json()).SetObject();

		JsonObjectData& _Object = _Array[_Index + 1].GetObjectData();

		_Object.Tags.PushBack("Name");
		_Object.Object.EmplaceBack(Json()).SetString(BFW_MACHINE_TO_UTF8(SpriteNames[_Index], &_Error));

		if (_Error || !SpriteNames[_Index].size())
		{
			return FileContent();
		}

		_Object.Tags.PushBack("UnitsX");
		_Object.Object.EmplaceBack(Json()).SetNumber((float)(Sprites[SpriteNames[_Index].c_str()].UnitsX));

		_Object.Tags.PushBack("UnitsY");
		_Object.Object.EmplaceBack(Json()).SetNumber((float)(Sprites[SpriteNames[_Index].c_str()].UnitsY));

		_Object.Tags.PushBack("OffsetX");
		_Object.Object.EmplaceBack(Json()).SetNumber((float)(Sprites[SpriteNames[_Index].c_str()].OffsetX));

		_Object.Tags.PushBack("OffsetY");
		_Object.Object.EmplaceBack(Json()).SetNumber((float)(Sprites[SpriteNames[_Index].c_str()].OffsetY));

		_Object.Tags.PushBack("FlipX");
		_Object.Object.EmplaceBack(Json()).SetBool(Sprites[SpriteNames[_Index].c_str()].FlipX);

		_Object.Tags.PushBack("FlipY");
		_Object.Object.EmplaceBack(Json()).SetBool(Sprites[SpriteNames[_Index].c_str()].FlipY);
	}

	return _Config.Save();
}

const BFW::Vector<BFW_STRING_TYPE>& BFW::Assets::TextureAtlas::GetSpriteNames() const
{
	return SpriteNames;
}

BFW::Assets::Sprite* BFW::Assets::TextureAtlas::GetData(const BFW_CHAR_TYPE* _Name)
{
	if (!_Name || _Name[0] == '\0')
	{
		throw nullptr;
	}

	return Sprites.GetData(_Name);
}

const BFW::Assets::Sprite* BFW::Assets::TextureAtlas::GetData(const BFW_CHAR_TYPE* _Name) const
{
	if (!_Name || _Name[0] == '\0')
	{
		throw nullptr;
	}

	return Sprites.GetData(_Name);
}

const BFW_STRING_TYPE& BFW::Assets::TextureAtlas::GetTexture() const
{
	return Texture;
}

const bool BFW::Assets::TextureAtlas::GetTextureIsHdr() const
{
	return TextureIsHDR;
}

const size_t BFW::Assets::TextureAtlas::GetUnitsX() const
{
	return UnitsX;
}

const size_t BFW::Assets::TextureAtlas::GetUnitsY() const
{
	return UnitsY;
}

const BFW::Vector<BFW_STRING_TYPE> BFW::Assets::TextureAtlas::GetBitMaps() const
{
	if (!TextureIsHDR && Texture.size())
	{
		return { Texture };
	}

	return Vector<BFW_STRING_TYPE>();
}

const BFW::Vector<BFW_STRING_TYPE> BFW::Assets::TextureAtlas::GetHdrs() const
{
	if (TextureIsHDR && Texture.size())
	{
		return { Texture };
	}

	return Vector<BFW_STRING_TYPE>();
}

BFW::Assets::Sprite& BFW::Assets::TextureAtlas::operator[] (const BFW_CHAR_TYPE* _Name)
{
	if (!_Name || _Name[0] == '\0')
	{
		throw nullptr;
	}

	return Sprites[_Name];
}

const BFW::Assets::Sprite& BFW::Assets::TextureAtlas::operator[] (const BFW_CHAR_TYPE* _Name) const
{
	if (!_Name || _Name[0] == '\0')
	{
		throw nullptr;
	}

	return Sprites[_Name];
}

BFW::Assets::TextureAtlas& BFW::Assets::TextureAtlas::operator= (const TextureAtlas& _Other)
{
	if (this == &_Other)
	{
		return *this;
	}

	SpriteNames = _Other.SpriteNames;
	Sprites = _Other.Sprites;
	Texture = _Other.Texture;
	TextureIsHDR = _Other.TextureIsHDR;
	UnitsX = _Other.UnitsX;
	UnitsY = _Other.UnitsY;

	return *this;
}

BFW::Assets::TextureAtlas& BFW::Assets::TextureAtlas::operator= (TextureAtlas&& _Other) noexcept
{
	if (this == &_Other)
	{
		return *this;
	}

	SpriteNames = (Vector<BFW_STRING_TYPE>&&)(_Other.SpriteNames);
	Sprites = (Trie<Sprite>&&)(_Other.Sprites);
	Texture = _Other.Texture;
	TextureIsHDR = _Other.TextureIsHDR;
	UnitsX = _Other.UnitsX;
	UnitsY = _Other.UnitsY;

	_Other.Texture = BFW_STRING_PREFIX("");
	_Other.TextureIsHDR = false;
	_Other.UnitsX = 0;
	_Other.UnitsY = 0;

	return *this;
}
