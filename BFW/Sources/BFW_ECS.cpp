#include "../Headers/BFW.hpp"



template <typename T> static const bool EntityAddComponent(BFW::Vector<T>& _Components, BFW::SafePointer<T>& _Component, const T& _NewComponent)
{
	if ((T*)(_Component))
	{
		*_Component = _NewComponent;
		return true;
	}

	_Component = &_Components.PushBack(_NewComponent);

	return true;
}

template <typename T> static const bool EntityRemoveComponent(BFW::Vector<T>& _Components, BFW::SafePointer<T>& _Component)
{
	for (size_t _Index = 0; _Index < _Components.GetSize(); _Index++)
	{
		if (&_Components[_Index] == (T*)(_Component))
		{
			_Components.Erase(_Index);
			return true;
		}
	}

	_Component = nullptr;

	return false;
}

static const bool JsonTheSame(const BFW::Assets::Json& _Json1, const BFW::Assets::Json& _Json2, const bool _IgnoreGUID = false)
{
	if (_Json1.GetType() != _Json2.GetType())
	{
		return false;
	}

	switch (_Json1.GetType())
	{
	case BFW::Assets::_BoolJsonType:
	{
		if (_Json1.GetBool() != _Json2.GetBool())
		{
			return false;
		}

		break;
	}
	case BFW::Assets::_NumberJsonType:
	{
		if (_Json1.GetNumber() != _Json2.GetNumber())
		{
			return false;
		}

		break;
	}
	case BFW::Assets::_StringJsonType:
	{
		if (_Json1.GetString() != _Json2.GetString())
		{
			return false;
		}

		break;
	}
	case BFW::Assets::_ArrayJsonType:
	{
		const BFW::Vector<BFW::Assets::Json>& _Array1 = _Json1.GetArray();
		const BFW::Vector<BFW::Assets::Json>& _Array2 = _Json2.GetArray();

		if (_Array1.GetSize() != _Array2.GetSize())
		{
			return false;
		}

		for (size_t _Index = 0; _Index < _Array1.GetSize(); _Index++)
		{
			if (!JsonTheSame(_Array1[_Index], _Array2[_Index], _IgnoreGUID))
			{
				return false;
			}
		}

		break;
	}
	case BFW::Assets::_ObjectJsonType:
	{
		const BFW::Assets::JsonObjectData& _ObjectData1 = _Json1.GetObjectData();
		const BFW::Assets::JsonObjectData& _ObjectData2 = _Json2.GetObjectData();

		if (_ObjectData1.Tags.GetSize() != _ObjectData2.Tags.GetSize())
		{
			return false;
		}

		for (size_t _Index = 0; _Index < _ObjectData1.Tags.GetSize(); _Index++)
		{
			if (_ObjectData1.Tags[_Index] != _ObjectData2.Tags[_Index])
			{
				return false;
			}
		}

		if (_ObjectData1.Object.GetSize() != _ObjectData2.Object.GetSize())
		{
			return false;
		}

		for (size_t _Index = 0; _Index < _ObjectData1.Object.GetSize(); _Index++)
		{
			if (_IgnoreGUID && _Index < _ObjectData1.Tags.GetSize() && _ObjectData1.Tags[_Index] == "GUID")
			{
				continue;
			}

			if (!JsonTheSame(_ObjectData1.Object[_Index], _ObjectData2.Object[_Index], _IgnoreGUID))
			{
				return false;
			}
		}

		break;
	}
	default:
	{
		break;
	}
	}

	return true;
}



BFW::ECS::TransformComponent::TransformComponent() : Position(), Rotation(), ScaleByX(Math::Vec3(1.0f, 0.0f, 0.0f)), ScaleByY(Math::Vec3(0.0f, 1.0f, 0.0f)), ScaleByZ(Math::Vec3(0.0f, 0.0f, 1.0f)), FlipAxis()
{

}

BFW::ECS::TransformComponent::TransformComponent(const TransformComponent& _Other) : Position(_Other.Position), Rotation(_Other.Rotation), ScaleByX(_Other.ScaleByX), ScaleByY(_Other.ScaleByY), ScaleByZ(_Other.ScaleByZ), FlipAxis(_Other.FlipAxis)
{

}

BFW::ECS::TransformComponent::TransformComponent(TransformComponent&& _Other) noexcept : Position((Math::Vec3&&)(_Other.Position)), Rotation((Math::Vec3&&)(_Other.Rotation)), ScaleByX((Math::Vec3&&)(_Other.ScaleByX)), ScaleByY((Math::Vec3&&)(_Other.ScaleByY)), ScaleByZ((Math::Vec3&&)(_Other.ScaleByZ)), FlipAxis((Math::Vec3&&)(_Other.FlipAxis))
{

}

BFW::ECS::TransformComponent::~TransformComponent()
{

}

const bool BFW::ECS::TransformComponent::Deserialize(const Assets::Json& _Json)
{
	*this = TransformComponent();

	if (_Json.GetType() != Assets::_ObjectJsonType)
	{
		return false;
	}

	const Assets::JsonObjectData& _ObjectData = _Json.GetObjectData();

	if (_ObjectData.Tags.GetSize() != _ObjectData.Object.GetSize())
	{
		return false;
	}

	for (size_t _Index = 0; _Index < _ObjectData.Tags.GetSize(); _Index++)
	{
		if (_ObjectData.Tags[_Index] == "Position.x")
		{
			if (_ObjectData.Object[_Index].GetType() != Assets::_NumberJsonType)
			{
				*this = TransformComponent();
				return false;
			}

			Position.x = _ObjectData.Object[_Index].GetNumber();
			continue;
		}

		if (_ObjectData.Tags[_Index] == "Position.y")
		{
			if (_ObjectData.Object[_Index].GetType() != Assets::_NumberJsonType)
			{
				*this = TransformComponent();
				return false;
			}

			Position.y = _ObjectData.Object[_Index].GetNumber();
			continue;
		}

		if (_ObjectData.Tags[_Index] == "Position.z")
		{
			if (_ObjectData.Object[_Index].GetType() != Assets::_NumberJsonType)
			{
				*this = TransformComponent();
				return false;
			}

			Position.z = _ObjectData.Object[_Index].GetNumber();
			continue;
		}

		if (_ObjectData.Tags[_Index] == "Rotation.x")
		{
			if (_ObjectData.Object[_Index].GetType() != Assets::_NumberJsonType)
			{
				*this = TransformComponent();
				return false;
			}

			Rotation.x = _ObjectData.Object[_Index].GetNumber();
			continue;
		}

		if (_ObjectData.Tags[_Index] == "Rotation.y")
		{
			if (_ObjectData.Object[_Index].GetType() != Assets::_NumberJsonType)
			{
				*this = TransformComponent();
				return false;
			}

			Rotation.y = _ObjectData.Object[_Index].GetNumber();
			continue;
		}

		if (_ObjectData.Tags[_Index] == "Rotation.z")
		{
			if (_ObjectData.Object[_Index].GetType() != Assets::_NumberJsonType)
			{
				*this = TransformComponent();
				return false;
			}

			Rotation.z = _ObjectData.Object[_Index].GetNumber();
			continue;
		}

		if (_ObjectData.Tags[_Index] == "ScaleByX.x")
		{
			if (_ObjectData.Object[_Index].GetType() != Assets::_NumberJsonType)
			{
				*this = TransformComponent();
				return false;
			}

			ScaleByX.x = _ObjectData.Object[_Index].GetNumber();
			continue;
		}

		if (_ObjectData.Tags[_Index] == "ScaleByX.y")
		{
			if (_ObjectData.Object[_Index].GetType() != Assets::_NumberJsonType)
			{
				*this = TransformComponent();
				return false;
			}

			ScaleByX.y = _ObjectData.Object[_Index].GetNumber();
			continue;
		}

		if (_ObjectData.Tags[_Index] == "ScaleByX.z")
		{
			if (_ObjectData.Object[_Index].GetType() != Assets::_NumberJsonType)
			{
				*this = TransformComponent();
				return false;
			}

			ScaleByX.z = _ObjectData.Object[_Index].GetNumber();
			continue;
		}

		if (_ObjectData.Tags[_Index] == "ScaleByY.x")
		{
			if (_ObjectData.Object[_Index].GetType() != Assets::_NumberJsonType)
			{
				*this = TransformComponent();
				return false;
			}

			ScaleByY.x = _ObjectData.Object[_Index].GetNumber();
			continue;
		}

		if (_ObjectData.Tags[_Index] == "ScaleByY.y")
		{
			if (_ObjectData.Object[_Index].GetType() != Assets::_NumberJsonType)
			{
				*this = TransformComponent();
				return false;
			}

			ScaleByY.y = _ObjectData.Object[_Index].GetNumber();
			continue;
		}

		if (_ObjectData.Tags[_Index] == "ScaleByY.z")
		{
			if (_ObjectData.Object[_Index].GetType() != Assets::_NumberJsonType)
			{
				*this = TransformComponent();
				return false;
			}

			ScaleByY.z = _ObjectData.Object[_Index].GetNumber();
			continue;
		}

		if (_ObjectData.Tags[_Index] == "ScaleByZ.x")
		{
			if (_ObjectData.Object[_Index].GetType() != Assets::_NumberJsonType)
			{
				*this = TransformComponent();
				return false;
			}

			ScaleByZ.x = _ObjectData.Object[_Index].GetNumber();
			continue;
		}

		if (_ObjectData.Tags[_Index] == "ScaleByZ.y")
		{
			if (_ObjectData.Object[_Index].GetType() != Assets::_NumberJsonType)
			{
				*this = TransformComponent();
				return false;
			}

			ScaleByZ.y = _ObjectData.Object[_Index].GetNumber();
			continue;
		}

		if (_ObjectData.Tags[_Index] == "ScaleByZ.z")
		{
			if (_ObjectData.Object[_Index].GetType() != Assets::_NumberJsonType)
			{
				*this = TransformComponent();
				return false;
			}

			ScaleByZ.z = _ObjectData.Object[_Index].GetNumber();
			continue;
		}

		if (_ObjectData.Tags[_Index] == "FlipAxis.x")
		{
			if (_ObjectData.Object[_Index].GetType() != Assets::_NumberJsonType)
			{
				*this = TransformComponent();
				return false;
			}

			FlipAxis.x = _ObjectData.Object[_Index].GetNumber();
			continue;
		}

		if (_ObjectData.Tags[_Index] == "FlipAxis.y")
		{
			if (_ObjectData.Object[_Index].GetType() != Assets::_NumberJsonType)
			{
				*this = TransformComponent();
				return false;
			}

			FlipAxis.y = _ObjectData.Object[_Index].GetNumber();
			continue;
		}

		if (_ObjectData.Tags[_Index] == "FlipAxis.z")
		{
			if (_ObjectData.Object[_Index].GetType() != Assets::_NumberJsonType)
			{
				*this = TransformComponent();
				return false;
			}

			FlipAxis.z = _ObjectData.Object[_Index].GetNumber();
			continue;
		}

		*this = TransformComponent();
		return false;
	}

	return true;
}

const BFW::Assets::Json BFW::ECS::TransformComponent::Serialize() const
{
	Assets::Json _Result;

	_Result.SetObject();

	Assets::JsonObjectData& _ObjectData = _Result.GetObjectData();

	_ObjectData.Tags.PushBack("Position.x");
	_ObjectData.Object.PushBack(Assets::Json()).SetNumber(Position.x);

	_ObjectData.Tags.PushBack("Position.y");
	_ObjectData.Object.PushBack(Assets::Json()).SetNumber(Position.y);

	_ObjectData.Tags.PushBack("Position.z");
	_ObjectData.Object.PushBack(Assets::Json()).SetNumber(Position.z);

	_ObjectData.Tags.PushBack("Rotation.x");
	_ObjectData.Object.PushBack(Assets::Json()).SetNumber(Rotation.x);

	_ObjectData.Tags.PushBack("Rotation.y");
	_ObjectData.Object.PushBack(Assets::Json()).SetNumber(Rotation.y);

	_ObjectData.Tags.PushBack("Rotation.z");
	_ObjectData.Object.PushBack(Assets::Json()).SetNumber(Rotation.z);

	_ObjectData.Tags.PushBack("ScaleByX.x");
	_ObjectData.Object.PushBack(Assets::Json()).SetNumber(ScaleByX.x);

	_ObjectData.Tags.PushBack("ScaleByX.y");
	_ObjectData.Object.PushBack(Assets::Json()).SetNumber(ScaleByX.y);

	_ObjectData.Tags.PushBack("ScaleByX.z");
	_ObjectData.Object.PushBack(Assets::Json()).SetNumber(ScaleByX.z);

	_ObjectData.Tags.PushBack("ScaleByY.x");
	_ObjectData.Object.PushBack(Assets::Json()).SetNumber(ScaleByY.x);

	_ObjectData.Tags.PushBack("ScaleByY.y");
	_ObjectData.Object.PushBack(Assets::Json()).SetNumber(ScaleByY.y);

	_ObjectData.Tags.PushBack("ScaleByY.z");
	_ObjectData.Object.PushBack(Assets::Json()).SetNumber(ScaleByY.z);

	_ObjectData.Tags.PushBack("ScaleByZ.x");
	_ObjectData.Object.PushBack(Assets::Json()).SetNumber(ScaleByZ.x);

	_ObjectData.Tags.PushBack("ScaleByZ.y");
	_ObjectData.Object.PushBack(Assets::Json()).SetNumber(ScaleByZ.y);

	_ObjectData.Tags.PushBack("ScaleByZ.z");
	_ObjectData.Object.PushBack(Assets::Json()).SetNumber(ScaleByZ.z);

	_ObjectData.Tags.PushBack("FlipAxis.x");
	_ObjectData.Object.PushBack(Assets::Json()).SetNumber(FlipAxis.x);

	_ObjectData.Tags.PushBack("FlipAxis.y");
	_ObjectData.Object.PushBack(Assets::Json()).SetNumber(FlipAxis.y);

	_ObjectData.Tags.PushBack("FlipAxis.z");
	_ObjectData.Object.PushBack(Assets::Json()).SetNumber(FlipAxis.z);

	return _Result;
}

const BFW::Math::Mat4 BFW::ECS::TransformComponent::Model(const Entity* _Parent) const
{
	if (_Parent)
	{
		return
			_Parent->Transform.Model(_Parent->GetParent()) *
			Math::Mat4::GetTranslation(Position) *
			Math::Mat4::GetRotation(Rotation.y, Math::Vec3(0.0f, 1.0f, 0.0f)) *
			Math::Mat4::GetRotation(Rotation.x, Math::Vec3(1.0f, 0.0f, 0.0f)) *
			Math::Mat4::GetRotation(Rotation.z, Math::Vec3(0.0f, 0.0f, 1.0f)) *
			Math::Mat4(ScaleByX, ScaleByY, ScaleByZ) *
			Math::Mat4::GetFlip(FlipAxis);
	}

	return
		Math::Mat4::GetTranslation(Position) *
		Math::Mat4::GetRotation(Rotation.y, Math::Vec3(0.0f, 1.0f, 0.0f)) *
		Math::Mat4::GetRotation(Rotation.x, Math::Vec3(1.0f, 0.0f, 0.0f)) *
		Math::Mat4::GetRotation(Rotation.z, Math::Vec3(0.0f, 0.0f, 1.0f)) *
		Math::Mat4(ScaleByX, ScaleByY, ScaleByZ) *
		Math::Mat4::GetFlip(FlipAxis);
}

BFW::ECS::TransformComponent& BFW::ECS::TransformComponent::operator= (const TransformComponent& _Other)
{
	if (this == &_Other)
	{
		return *this;
	}

	Position = _Other.Position;
	Rotation = _Other.Rotation;
	ScaleByX = _Other.ScaleByX;
	ScaleByY = _Other.ScaleByY;
	ScaleByZ = _Other.ScaleByZ;
	FlipAxis = _Other.FlipAxis;

	return *this;
}

BFW::ECS::TransformComponent& BFW::ECS::TransformComponent::operator= (TransformComponent&& _Other) noexcept
{
	if (this == &_Other)
	{
		return *this;
	}

	Position = (Math::Vec3&&)(_Other.Position);
	Rotation = (Math::Vec3&&)(_Other.Rotation);
	ScaleByX = (Math::Vec3&&)(_Other.ScaleByX);
	ScaleByY = (Math::Vec3&&)(_Other.ScaleByY);
	ScaleByZ = (Math::Vec3&&)(_Other.ScaleByZ);
	FlipAxis = (Math::Vec3&&)(_Other.FlipAxis);

	return *this;
}



BFW::ECS::SpriteComponent::SpriteComponent() : SafePointers(), TextureAtlasName(BFW_STRING_PREFIX("")), TextureAtlas(), SpriteName(BFW_STRING_PREFIX("")), TextureBitMap(), TextureHdr(), Settings(), ShaderProgramName(BFW_STRING_PREFIX("")), ShaderProgram(), CustomUniformNames(), CustomUniformTypes(), CustomUniforms(), CustomUniformBindingSlots(), CustomUniformBindings(), CustomUniformBindingOffsets(), CustomUniformBindingSizes()
{

}

BFW::ECS::SpriteComponent::SpriteComponent(const SpriteComponent& _Other) : SafePointers(), TextureAtlasName(_Other.TextureAtlasName), TextureAtlas(_Other.TextureAtlas), SpriteName(_Other.SpriteName), TextureBitMap(_Other.TextureBitMap), TextureHdr(_Other.TextureHdr), Settings(_Other.Settings), ShaderProgramName(_Other.ShaderProgramName), ShaderProgram(_Other.ShaderProgram), CustomUniformNames(_Other.CustomUniformNames), CustomUniformTypes(_Other.CustomUniformTypes), CustomUniforms(_Other.CustomUniforms), CustomUniformBindingSlots(_Other.CustomUniformBindingSlots), CustomUniformBindings(_Other.CustomUniformBindings), CustomUniformBindingOffsets(_Other.CustomUniformBindingOffsets), CustomUniformBindingSizes(_Other.CustomUniformBindingSizes)
{

}

BFW::ECS::SpriteComponent::SpriteComponent(SpriteComponent&& _Other) noexcept : SafePointers(), TextureAtlasName(_Other.TextureAtlasName), TextureAtlas((SharedPointer<Assets::TextureAtlas>&&)(_Other.TextureAtlas)), SpriteName(_Other.SpriteName), TextureBitMap((SharedPointer<Assets::BitMap>&&)(_Other.TextureBitMap)), TextureHdr((SharedPointer<Assets::Hdr>&&)(_Other.TextureHdr)), Settings((Renderer::SpriteSettings&&)(_Other.Settings)), ShaderProgramName(_Other.ShaderProgramName), ShaderProgram((SharedPointer<Assets::ShaderProgram>&&)(_Other.ShaderProgram)), CustomUniformNames((Vector<BFW_STRING_TYPE_A>&&)(_Other.CustomUniformNames)), CustomUniformTypes((Vector<uint8_t>&&)(_Other.CustomUniformTypes)), CustomUniforms((Vector<Rasterizer::Uniform>&&)(_Other.CustomUniforms)), CustomUniformBindingSlots((Vector<size_t>&&)(_Other.CustomUniformBindingSlots)), CustomUniformBindings((Vector<SharedPointer<Graphics::UniformBuffer, false>>&&)(_Other.CustomUniformBindings)), CustomUniformBindingOffsets((Vector<size_t>&&)(_Other.CustomUniformBindingOffsets)), CustomUniformBindingSizes((Vector<size_t>&&)(_Other.CustomUniformBindingSizes))
{
	SafePointer<SpriteComponent>::MoveAll(this, &_Other);

	_Other.TextureAtlasName = BFW_STRING_PREFIX("");
	_Other.SpriteName = BFW_STRING_PREFIX("");
	_Other.ShaderProgramName = BFW_STRING_PREFIX("");
}

BFW::ECS::SpriteComponent::~SpriteComponent()
{
	SafePointer<SpriteComponent>::ReleaseAll(this);
}

const bool BFW::ECS::SpriteComponent::Deserialize(const Assets::Json& _Json)
{
	*this = SpriteComponent();

	if (_Json.GetType() != Assets::_ObjectJsonType)
	{
		return false;
	}

	const Assets::JsonObjectData& _ObjectData = _Json.GetObjectData();

	if (_ObjectData.Tags.GetSize() != 4 ||
		_ObjectData.Tags[0] != "TextureAtlasName" ||
		_ObjectData.Tags[1] != "SpriteName" ||
		_ObjectData.Tags[2] != "Settings" ||
		_ObjectData.Tags[3] != "ShaderProgramName" ||
		_ObjectData.Object.GetSize() != 4 ||
		_ObjectData.Object[0].GetType() != Assets::_StringJsonType ||
		_ObjectData.Object[1].GetType() != Assets::_StringJsonType ||
		_ObjectData.Object[2].GetType() != Assets::_ObjectJsonType ||
		_ObjectData.Object[3].GetType() != Assets::_StringJsonType)
	{
		return false;
	}

	bool _Error = false;

	TextureAtlasName = BFW_UTF8_TO_MACHINE(_ObjectData.Object[0].GetString(), &_Error);

	if (_Error)
	{
		*this = SpriteComponent();
		return false;
	}

	SpriteName = BFW_UTF8_TO_MACHINE(_ObjectData.Object[1].GetString(), &_Error);

	if (_Error)
	{
		*this = SpriteComponent();
		return false;
	}

	if (!Settings.Deserialize(_ObjectData.Object[2]))
	{
		*this = SpriteComponent();
		return false;
	}

	ShaderProgramName = BFW_UTF8_TO_MACHINE(_ObjectData.Object[3].GetString(), &_Error);

	if (_Error)
	{
		*this = SpriteComponent();
		return false;
	}

	return true;
}

void BFW::ECS::SpriteComponent::SetSprite(const BFW_STRING_VIEW_TYPE& _TextureAtlasName, const SharedPointer<Assets::TextureAtlas> _TextureAtlas, const BFW_STRING_VIEW_TYPE& _SpriteName, const SharedPointer<Assets::BitMap> _TextureBitMap, const SharedPointer<Assets::Hdr> _TextureHdr)
{
	TextureAtlasName = _TextureAtlasName;
	TextureAtlas = _TextureAtlas;
	SpriteName = _SpriteName;
	TextureBitMap = _TextureBitMap;
	TextureHdr = _TextureHdr;
}

void BFW::ECS::SpriteComponent::SetSettings(const Renderer::SpriteSettings& _Settings)
{
	Settings = _Settings;
}

void BFW::ECS::SpriteComponent::SetShaderProgram(const BFW_STRING_VIEW_TYPE& _ShaderProgramName, const SharedPointer<Assets::ShaderProgram> _ShaderProgram)
{
	ShaderProgramName = _ShaderProgramName;
	ShaderProgram = _ShaderProgram;
	CustomUniformNames = Vector<BFW_STRING_TYPE_A>();
	CustomUniformTypes = Vector<uint8_t>();
	CustomUniforms = Vector<Rasterizer::Uniform>();
	CustomUniformBindingSlots = Vector<size_t>();
	CustomUniformBindings = Vector<SharedPointer<Graphics::UniformBuffer, false>>();
	CustomUniformBindingOffsets = Vector<size_t>();
	CustomUniformBindingSizes = Vector<size_t>();
}

void BFW::ECS::SpriteComponent::SetCustomUniforms(const Vector<BFW_STRING_TYPE_A>& _CustomUniformNames, const Vector<uint8_t>& _CustomUniformTypes, const Vector<Rasterizer::Uniform>& _CustomUniforms, const Vector<size_t>& _CustomUniformBindingSlots, const Vector<SharedPointer<Graphics::UniformBuffer, false>>& _CustomUniformBindings, const Vector<size_t>& _CustomUniformBindingOffsets, const Vector<size_t>& _CustomUniformBindingSizes)
{
	if (_CustomUniformNames.GetSize() != _CustomUniformTypes.GetSize() || _CustomUniformNames.GetSize() != _CustomUniforms.GetSize() || _CustomUniformBindingSlots.GetSize() != _CustomUniformBindings.GetSize() || _CustomUniformBindingSlots.GetSize() != _CustomUniformBindingOffsets.GetSize() || _CustomUniformBindingSlots.GetSize() != _CustomUniformBindingSizes.GetSize())
	{
		Log::Warning(BFW_STRING_PREFIX("Custom uniforms are invalid, they will be ignored!"));
		return;
	}

	for (size_t _Index = 0; _Index < _CustomUniformNames.GetSize(); _Index++)
	{
		if (!_CustomUniformNames[_Index].size() || _CustomUniformTypes[_Index] > Rasterizer::_ui64UniformType)
		{
			Log::Warning(BFW_STRING_PREFIX("Custom uniforms are invalid, they will be ignored!"));
			return;
		}
	}

	for (size_t _Index = 0; _Index < _CustomUniformBindings.GetSize(); _Index++)
	{
		if (!(const Graphics::UniformBuffer*)(_CustomUniformBindings[_Index]) || !_CustomUniformBindings[_Index]->CheckCreated())
		{
			Log::Warning(BFW_STRING_PREFIX("Custom uniforms are invalid, they will be ignored!"));
			return;
		}
	}

	CustomUniformNames = _CustomUniformNames;
	CustomUniformTypes = _CustomUniformTypes;
	CustomUniforms = _CustomUniforms;
	CustomUniformBindingSlots = _CustomUniformBindingSlots;
	CustomUniformBindings = _CustomUniformBindings;
	CustomUniformBindingOffsets = _CustomUniformBindingOffsets;
	CustomUniformBindingSizes = _CustomUniformBindingSizes;
}

const BFW::Assets::Json BFW::ECS::SpriteComponent::Serialize() const
{
	Assets::Json _Result;

	_Result.SetObject();

	Assets::JsonObjectData& _ObjectData = _Result.GetObjectData();

	bool _Error = false;

	_ObjectData.Tags.PushBack("TextureAtlasName");
	_ObjectData.Object.PushBack(Assets::Json()).SetString(BFW_MACHINE_TO_UTF8(TextureAtlasName, &_Error).c_str());

	if (_Error)
	{
		return Assets::Json();
	}

	_ObjectData.Tags.PushBack("SpriteName");
	_ObjectData.Object.PushBack(Assets::Json()).SetString(BFW_MACHINE_TO_UTF8(SpriteName, &_Error).c_str());

	if (_Error)
	{
		return Assets::Json();
	}

	_ObjectData.Tags.PushBack("Settings");
	if (_ObjectData.Object.PushBack(Settings.Serialize()).GetType() == Assets::_NullJsonType)
	{
		return Assets::Json();
	}

	_ObjectData.Tags.PushBack("ShaderProgramName");
	_ObjectData.Object.PushBack(Assets::Json()).SetString(BFW_MACHINE_TO_UTF8(ShaderProgramName, &_Error).c_str());

	if (_Error)
	{
		return Assets::Json();
	}

	return _Result;
}

const BFW_STRING_TYPE& BFW::ECS::SpriteComponent::GetTextureAtlasName() const
{
	return TextureAtlasName;
}

const BFW_STRING_TYPE& BFW::ECS::SpriteComponent::GetSpriteName() const
{
	return SpriteName;
}

const BFW::Renderer::SpriteSettings& BFW::ECS::SpriteComponent::GetSettings() const
{
	return Settings;
}

const BFW_STRING_TYPE& BFW::ECS::SpriteComponent::GetShaderProgramName() const
{
	return ShaderProgramName;
}

const BFW::Vector<BFW_STRING_TYPE_A>& BFW::ECS::SpriteComponent::GetCustomUniformNames() const
{
	return CustomUniformNames;
}

const BFW::Vector<uint8_t>& BFW::ECS::SpriteComponent::GetCustomUniformTypes() const
{
	return CustomUniformTypes;
}

const BFW::Vector<BFW::Rasterizer::Uniform>& BFW::ECS::SpriteComponent::GetCustomUniforms() const
{
	return CustomUniforms;
}

const BFW::Vector<size_t>& BFW::ECS::SpriteComponent::GetCustomUniformBindingSlots() const
{
	return CustomUniformBindingSlots;
}

const BFW::Vector<BFW::SharedPointer<BFW::Graphics::UniformBuffer, false>>& BFW::ECS::SpriteComponent::GetCustomUniformBindings() const
{
	return CustomUniformBindings;
}

const BFW::Vector<size_t>& BFW::ECS::SpriteComponent::GetCustomUniformBindingOffsets() const
{
	return CustomUniformBindingOffsets;
}

const BFW::Vector<size_t>& BFW::ECS::SpriteComponent::GetCustomUniformBindingSizes() const
{
	return CustomUniformBindingSizes;
}

BFW::ECS::SpriteComponent& BFW::ECS::SpriteComponent::operator= (const SpriteComponent& _Other)
{
	if (this == &_Other)
	{
		return *this;
	}

	TextureAtlasName = _Other.TextureAtlasName;
	TextureAtlas = _Other.TextureAtlas;
	SpriteName = _Other.SpriteName;
	TextureBitMap = _Other.TextureBitMap;
	TextureHdr = _Other.TextureHdr;
	Settings = _Other.Settings;
	ShaderProgramName = _Other.ShaderProgramName;
	ShaderProgram = _Other.ShaderProgram;
	CustomUniformNames = _Other.CustomUniformNames;
	CustomUniformTypes = _Other.CustomUniformTypes;
	CustomUniforms = _Other.CustomUniforms;
	CustomUniformBindingSlots = _Other.CustomUniformBindingSlots;
	CustomUniformBindings = _Other.CustomUniformBindings;
	CustomUniformBindingOffsets = _Other.CustomUniformBindingOffsets;
	CustomUniformBindingSizes = _Other.CustomUniformBindingSizes;

	return *this;
}

BFW::ECS::SpriteComponent& BFW::ECS::SpriteComponent::operator= (SpriteComponent&& _Other) noexcept
{
	if (this == &_Other)
	{
		return *this;
	}

	SafePointer<SpriteComponent>::MoveAll(this, &_Other);

	TextureAtlasName = _Other.TextureAtlasName;
	TextureAtlas = (SharedPointer<Assets::TextureAtlas>&&)(_Other.TextureAtlas);
	SpriteName = _Other.SpriteName;
	TextureBitMap = (SharedPointer<Assets::BitMap>&&)(_Other.TextureBitMap);
	TextureHdr = (SharedPointer<Assets::Hdr>&&)(_Other.TextureHdr);
	Settings = (Renderer::SpriteSettings&&)(_Other.Settings);
	ShaderProgramName = _Other.ShaderProgramName;
	ShaderProgram = (SharedPointer<Assets::ShaderProgram>&&)(_Other.ShaderProgram);
	CustomUniformNames = (Vector<BFW_STRING_TYPE_A>&&)(_Other.CustomUniformNames);
	CustomUniformTypes = (Vector<uint8_t>&&)(_Other.CustomUniformTypes);
	CustomUniforms = (Vector<Rasterizer::Uniform>&&)(_Other.CustomUniforms);
	CustomUniformBindingSlots = (Vector<size_t>&&)(_Other.CustomUniformBindingSlots);
	CustomUniformBindings = (Vector<SharedPointer<Graphics::UniformBuffer, false>>&&)(_Other.CustomUniformBindings);
	CustomUniformBindingOffsets = (Vector<size_t>&&)(_Other.CustomUniformBindingOffsets);
	CustomUniformBindingSizes = (Vector<size_t>&&)(_Other.CustomUniformBindingSizes);

	_Other.TextureAtlasName = BFW_STRING_PREFIX("");
	_Other.SpriteName = BFW_STRING_PREFIX("");
	_Other.ShaderProgramName = BFW_STRING_PREFIX("");

	return *this;
}



BFW::ECS::MeshComponent::MeshComponent() : SafePointers(), WaveFrontObjName(BFW_STRING_PREFIX("")), WaveFrontObj(), MeshName(BFW_STRING_PREFIX("")), Settings(), MaterialLibName(BFW_STRING_PREFIX("")), MaterialLib(), MaterialName(BFW_STRING_PREFIX("")), MaterialStorage(), ShaderProgramName(BFW_STRING_PREFIX("")), ShaderProgram(), CustomUniformNames(), CustomUniformTypes(), CustomUniforms(), CustomUniformBindingSlots(), CustomUniformBindings(), CustomUniformBindingOffsets(), CustomUniformBindingSizes()
{

}

BFW::ECS::MeshComponent::MeshComponent(const MeshComponent& _Other) : SafePointers(), WaveFrontObjName(_Other.WaveFrontObjName), WaveFrontObj(_Other.WaveFrontObj), MeshName(_Other.MeshName), Settings(_Other.Settings), MaterialLibName(_Other.MaterialLibName), MaterialLib(_Other.MaterialLib), MaterialName(_Other.MaterialName), MaterialStorage(_Other.MaterialStorage), ShaderProgramName(_Other.ShaderProgramName), ShaderProgram(_Other.ShaderProgram), CustomUniformNames(_Other.CustomUniformNames), CustomUniformTypes(_Other.CustomUniformTypes), CustomUniforms(_Other.CustomUniforms), CustomUniformBindingSlots(_Other.CustomUniformBindingSlots), CustomUniformBindings(_Other.CustomUniformBindings), CustomUniformBindingOffsets(_Other.CustomUniformBindingOffsets), CustomUniformBindingSizes(_Other.CustomUniformBindingSizes)
{

}

BFW::ECS::MeshComponent::MeshComponent(MeshComponent&& _Other) noexcept : SafePointers(), WaveFrontObjName(_Other.WaveFrontObjName), WaveFrontObj((SharedPointer<Assets::WaveFrontObj>&&)(_Other.WaveFrontObj)), MeshName(_Other.MeshName), Settings((Renderer::MeshSettings&&)(_Other.Settings)), MaterialLibName(_Other.MaterialLibName), MaterialLib((SharedPointer<Assets::MaterialLib>&&)(_Other.MaterialLib)), MaterialName(_Other.MaterialName), MaterialStorage((Assets::MaterialStorage&&)(_Other.MaterialStorage)), ShaderProgramName(_Other.ShaderProgramName), ShaderProgram((SharedPointer<Assets::ShaderProgram>&&)(_Other.ShaderProgram)), CustomUniformNames((Vector<BFW_STRING_TYPE_A>&&)(_Other.CustomUniformNames)), CustomUniformTypes((Vector<uint8_t>&&)(_Other.CustomUniformTypes)), CustomUniforms((Vector<Rasterizer::Uniform>&&)(_Other.CustomUniforms)), CustomUniformBindingSlots((Vector<size_t>&&)(_Other.CustomUniformBindingSlots)), CustomUniformBindings((Vector<SharedPointer<Graphics::UniformBuffer, false>>&&)(_Other.CustomUniformBindings)), CustomUniformBindingOffsets((Vector<size_t>&&)(_Other.CustomUniformBindingOffsets)), CustomUniformBindingSizes((Vector<size_t>&&)(_Other.CustomUniformBindingSizes))
{
	SafePointer<MeshComponent>::MoveAll(this, &_Other);

	_Other.WaveFrontObjName = BFW_STRING_PREFIX("");
	_Other.MeshName = BFW_STRING_PREFIX("");
	_Other.MaterialLibName = BFW_STRING_PREFIX("");
	_Other.MaterialName = BFW_STRING_PREFIX("");
	_Other.ShaderProgramName = BFW_STRING_PREFIX("");
}

BFW::ECS::MeshComponent::~MeshComponent()
{
	SafePointer<MeshComponent>::ReleaseAll(this);
}

const bool BFW::ECS::MeshComponent::Deserialize(const Assets::Json& _Json)
{
	*this = MeshComponent();

	if (_Json.GetType() != Assets::_ObjectJsonType)
	{
		return false;
	}

	const Assets::JsonObjectData& _ObjectData = _Json.GetObjectData();

	if (_ObjectData.Tags.GetSize() != 6 ||
		_ObjectData.Tags[0] != "WaveFrontObjName" ||
		_ObjectData.Tags[1] != "MeshName" ||
		_ObjectData.Tags[2] != "Settings" ||
		_ObjectData.Tags[3] != "MaterialLibName" ||
		_ObjectData.Tags[4] != "MaterialName" ||
		_ObjectData.Tags[5] != "ShaderProgramName" ||
		_ObjectData.Object.GetSize() != 6 ||
		_ObjectData.Object[0].GetType() != Assets::_StringJsonType ||
		_ObjectData.Object[1].GetType() != Assets::_StringJsonType ||
		_ObjectData.Object[2].GetType() != Assets::_ObjectJsonType ||
		_ObjectData.Object[3].GetType() != Assets::_StringJsonType ||
		_ObjectData.Object[4].GetType() != Assets::_StringJsonType ||
		_ObjectData.Object[5].GetType() != Assets::_StringJsonType)
	{
		return false;
	}

	bool _Error = false;

	WaveFrontObjName = BFW_UTF8_TO_MACHINE(_ObjectData.Object[0].GetString(), &_Error);

	if (_Error)
	{
		*this = MeshComponent();
		return false;
	}

	MeshName = BFW_UTF8_TO_MACHINE(_ObjectData.Object[1].GetString(), &_Error);

	if (_Error)
	{
		*this = MeshComponent();
		return false;
	}

	if (!Settings.Deserialize(_ObjectData.Object[2]))
	{
		*this = MeshComponent();
		return false;
	}

	MaterialLibName = BFW_UTF8_TO_MACHINE(_ObjectData.Object[3].GetString(), &_Error);

	if (_Error)
	{
		*this = MeshComponent();
		return false;
	}

	MaterialName = BFW_UTF8_TO_MACHINE(_ObjectData.Object[4].GetString(), &_Error);

	if (_Error)
	{
		*this = MeshComponent();
		return false;
	}

	ShaderProgramName = BFW_UTF8_TO_MACHINE(_ObjectData.Object[5].GetString(), &_Error);

	if (_Error)
	{
		*this = MeshComponent();
		return false;
	}

	return true;
}

void BFW::ECS::MeshComponent::SetMesh(const BFW_STRING_VIEW_TYPE& _WaveFrontObjName, const SharedPointer<Assets::WaveFrontObj> _WaveFrontObj, const BFW_STRING_VIEW_TYPE& _MeshName)
{
	WaveFrontObjName = _WaveFrontObjName;
	WaveFrontObj = _WaveFrontObj;
	MeshName = _MeshName;
}

void BFW::ECS::MeshComponent::SetSettings(const Renderer::MeshSettings& _Settings)
{
	Settings = _Settings;
}

void BFW::ECS::MeshComponent::SetMaterial(const BFW_STRING_VIEW_TYPE& _MaterialLibName, const SharedPointer<Assets::MaterialLib> _MaterialLib, const BFW_STRING_VIEW_TYPE& _MaterialName, const Assets::MaterialStorage& _MaterialStorage)
{
	MaterialLibName = _MaterialLibName;
	MaterialLib = _MaterialLib;
	MaterialName = _MaterialName;
	MaterialStorage = _MaterialStorage;
}

void BFW::ECS::MeshComponent::SetShaderProgram(const BFW_STRING_VIEW_TYPE& _ShaderProgramName, const SharedPointer<Assets::ShaderProgram> _ShaderProgram)
{
	ShaderProgramName = _ShaderProgramName;
	ShaderProgram = _ShaderProgram;
	CustomUniformNames = Vector<BFW_STRING_TYPE_A>();
	CustomUniformTypes = Vector<uint8_t>();
	CustomUniforms = Vector<Rasterizer::Uniform>();
	CustomUniformBindingSlots = Vector<size_t>();
	CustomUniformBindings = Vector<SharedPointer<Graphics::UniformBuffer, false>>();
	CustomUniformBindingOffsets = Vector<size_t>();
	CustomUniformBindingSizes = Vector<size_t>();
}

void BFW::ECS::MeshComponent::SetCustomUniforms(const Vector<BFW_STRING_TYPE_A>& _CustomUniformNames, const Vector<uint8_t>& _CustomUniformTypes, const Vector<Rasterizer::Uniform>& _CustomUniforms, const Vector<size_t>& _CustomUniformBindingSlots, const Vector<SharedPointer<Graphics::UniformBuffer, false>>& _CustomUniformBindings, const Vector<size_t>& _CustomUniformBindingOffsets, const Vector<size_t>& _CustomUniformBindingSizes)
{
	if (_CustomUniformNames.GetSize() != _CustomUniformTypes.GetSize() || _CustomUniformNames.GetSize() != _CustomUniforms.GetSize() || _CustomUniformBindingSlots.GetSize() != _CustomUniformBindings.GetSize() || _CustomUniformBindingSlots.GetSize() != _CustomUniformBindingOffsets.GetSize() || _CustomUniformBindingSlots.GetSize() != _CustomUniformBindingSizes.GetSize())
	{
		Log::Warning(BFW_STRING_PREFIX("Custom uniforms are invalid, they will be ignored!"));
		return;
	}

	for (size_t _Index = 0; _Index < _CustomUniformNames.GetSize(); _Index++)
	{
		if (!_CustomUniformNames[_Index].size() || _CustomUniformTypes[_Index] > Rasterizer::_ui64UniformType)
		{
			Log::Warning(BFW_STRING_PREFIX("Custom uniforms are invalid, they will be ignored!"));
			return;
		}
	}

	for (size_t _Index = 0; _Index < _CustomUniformBindings.GetSize(); _Index++)
	{
		if (!(const Graphics::UniformBuffer*)(_CustomUniformBindings[_Index]) || !_CustomUniformBindings[_Index]->CheckCreated())
		{
			Log::Warning(BFW_STRING_PREFIX("Custom uniforms are invalid, they will be ignored!"));
			return;
		}
	}

	CustomUniformNames = _CustomUniformNames;
	CustomUniformTypes = _CustomUniformTypes;
	CustomUniforms = _CustomUniforms;
	CustomUniformBindingSlots = _CustomUniformBindingSlots;
	CustomUniformBindings = _CustomUniformBindings;
	CustomUniformBindingOffsets = _CustomUniformBindingOffsets;
	CustomUniformBindingSizes = _CustomUniformBindingSizes;
}

const BFW::Assets::Json BFW::ECS::MeshComponent::Serialize() const
{
	Assets::Json _Result;

	_Result.SetObject();

	Assets::JsonObjectData& _ObjectData = _Result.GetObjectData();

	bool _Error = false;

	_ObjectData.Tags.PushBack("WaveFrontObjName");
	_ObjectData.Object.PushBack(Assets::Json()).SetString(BFW_MACHINE_TO_UTF8(WaveFrontObjName, &_Error).c_str());

	if (_Error)
	{
		return Assets::Json();
	}

	_ObjectData.Tags.PushBack("MeshName");
	_ObjectData.Object.PushBack(Assets::Json()).SetString(BFW_MACHINE_TO_UTF8(MeshName, &_Error).c_str());

	if (_Error)
	{
		return Assets::Json();
	}

	_ObjectData.Tags.PushBack("Settings");
	if (_ObjectData.Object.PushBack(Settings.Serialize()).GetType() == Assets::_NullJsonType)
	{
		return Assets::Json();
	}

	_ObjectData.Tags.PushBack("MaterialLibName");
	_ObjectData.Object.PushBack(Assets::Json()).SetString(BFW_MACHINE_TO_UTF8(MaterialLibName, &_Error).c_str());

	if (_Error)
	{
		return Assets::Json();
	}

	_ObjectData.Tags.PushBack("MaterialName");
	_ObjectData.Object.PushBack(Assets::Json()).SetString(BFW_MACHINE_TO_UTF8(MaterialName, &_Error).c_str());

	if (_Error)
	{
		return Assets::Json();
	}

	_ObjectData.Tags.PushBack("ShaderProgramName");
	_ObjectData.Object.PushBack(Assets::Json()).SetString(BFW_MACHINE_TO_UTF8(ShaderProgramName, &_Error).c_str());

	if (_Error)
	{
		return Assets::Json();
	}

	return _Result;
}

const BFW_STRING_TYPE& BFW::ECS::MeshComponent::GetWaveFrontObjName() const
{
	return WaveFrontObjName;
}

const BFW_STRING_TYPE& BFW::ECS::MeshComponent::GetMeshName() const
{
	return MeshName;
}

const BFW::Renderer::MeshSettings& BFW::ECS::MeshComponent::GetSettings() const
{
	return Settings;
}

const BFW_STRING_TYPE& BFW::ECS::MeshComponent::GetMaterialLibName() const
{
	return MaterialLibName;
}

const BFW_STRING_TYPE& BFW::ECS::MeshComponent::GetMaterialName() const
{
	return MaterialName;
}

const BFW_STRING_TYPE& BFW::ECS::MeshComponent::GetShaderProgramName() const
{
	return ShaderProgramName;
}

const BFW::Vector<BFW_STRING_TYPE_A>& BFW::ECS::MeshComponent::GetCustomUniformNames() const
{
	return CustomUniformNames;
}

const BFW::Vector<uint8_t>& BFW::ECS::MeshComponent::GetCustomUniformTypes() const
{
	return CustomUniformTypes;
}

const BFW::Vector<BFW::Rasterizer::Uniform>& BFW::ECS::MeshComponent::GetCustomUniforms() const
{
	return CustomUniforms;
}

const BFW::Vector<size_t>& BFW::ECS::MeshComponent::GetCustomUniformBindingSlots() const
{
	return CustomUniformBindingSlots;
}

const BFW::Vector<BFW::SharedPointer<BFW::Graphics::UniformBuffer, false>>& BFW::ECS::MeshComponent::GetCustomUniformBindings() const
{
	return CustomUniformBindings;
}

const BFW::Vector<size_t>& BFW::ECS::MeshComponent::GetCustomUniformBindingOffsets() const
{
	return CustomUniformBindingOffsets;
}

const BFW::Vector<size_t>& BFW::ECS::MeshComponent::GetCustomUniformBindingSizes() const
{
	return CustomUniformBindingSizes;
}

BFW::ECS::MeshComponent& BFW::ECS::MeshComponent::operator= (const MeshComponent& _Other)
{
	if (this == &_Other)
	{
		return *this;
	}

	WaveFrontObjName = _Other.WaveFrontObjName;
	WaveFrontObj = _Other.WaveFrontObj;
	MeshName = _Other.MeshName;
	Settings = _Other.Settings;
	MaterialLibName = _Other.MaterialLibName;
	MaterialLib = _Other.MaterialLib;
	MaterialName = _Other.MaterialName;
	MaterialStorage = _Other.MaterialStorage;
	ShaderProgramName = _Other.ShaderProgramName;
	ShaderProgram = _Other.ShaderProgram;
	CustomUniformNames = _Other.CustomUniformNames;
	CustomUniformTypes = _Other.CustomUniformTypes;
	CustomUniforms = _Other.CustomUniforms;
	CustomUniformBindingSlots = _Other.CustomUniformBindingSlots;
	CustomUniformBindings = _Other.CustomUniformBindings;
	CustomUniformBindingOffsets = _Other.CustomUniformBindingOffsets;
	CustomUniformBindingSizes = _Other.CustomUniformBindingSizes;

	return *this;
}

BFW::ECS::MeshComponent& BFW::ECS::MeshComponent::operator= (MeshComponent&& _Other) noexcept
{
	if (this == &_Other)
	{
		return *this;
	}

	SafePointer<MeshComponent>::MoveAll(this, &_Other);

	WaveFrontObjName = _Other.WaveFrontObjName;
	WaveFrontObj = (SharedPointer<Assets::WaveFrontObj>&&)(_Other.WaveFrontObj);
	MeshName = _Other.MeshName;
	Settings = (Renderer::MeshSettings&&)(_Other.Settings);
	MaterialLibName = _Other.MaterialLibName;
	MaterialLib = (SharedPointer<Assets::MaterialLib>&&)(_Other.MaterialLib);
	MaterialName = _Other.MaterialName;
	MaterialStorage = (Assets::MaterialStorage&&)(_Other.MaterialStorage);
	ShaderProgramName = _Other.ShaderProgramName;
	ShaderProgram = (SharedPointer<Assets::ShaderProgram>&&)(_Other.ShaderProgram);
	CustomUniformNames = (Vector<BFW_STRING_TYPE_A>&&)(_Other.CustomUniformNames);
	CustomUniformTypes = (Vector<uint8_t>&&)(_Other.CustomUniformTypes);
	CustomUniforms = (Vector<Rasterizer::Uniform>&&)(_Other.CustomUniforms);
	CustomUniformBindingSlots = (Vector<size_t>&&)(_Other.CustomUniformBindingSlots);
	CustomUniformBindings = (Vector<SharedPointer<Graphics::UniformBuffer, false>>&&)(_Other.CustomUniformBindings);
	CustomUniformBindingOffsets = (Vector<size_t>&&)(_Other.CustomUniformBindingOffsets);
	CustomUniformBindingSizes = (Vector<size_t>&&)(_Other.CustomUniformBindingSizes);

	_Other.WaveFrontObjName = BFW_STRING_PREFIX("");
	_Other.MeshName = BFW_STRING_PREFIX("");
	_Other.MaterialLibName = BFW_STRING_PREFIX("");
	_Other.MaterialName = BFW_STRING_PREFIX("");
	_Other.ShaderProgramName = BFW_STRING_PREFIX("");

	return *this;
}



BFW::ECS::CameraComponent::CameraComponent() : Position(), Rotation(), FieldOfView(90.0f), NearPlane(0.001f), FarPlane(1000.0f), Perspective(true), XRatioFOV(false), SafePointers()
{

}

BFW::ECS::CameraComponent::CameraComponent(const CameraComponent& _Other) : Position(_Other.Position), Rotation(_Other.Rotation), FieldOfView(_Other.FieldOfView), NearPlane(_Other.NearPlane), FarPlane(_Other.FarPlane), Perspective(_Other.Perspective), XRatioFOV(_Other.XRatioFOV), SafePointers()
{

}

BFW::ECS::CameraComponent::CameraComponent(CameraComponent&& _Other) noexcept : Position((Math::Vec3&&)(_Other.Position)), Rotation((Math::Vec3&&)(_Other.Rotation)), FieldOfView(_Other.FieldOfView), NearPlane(_Other.NearPlane), FarPlane(_Other.FarPlane), Perspective(_Other.Perspective), XRatioFOV(_Other.XRatioFOV), SafePointers()
{
	SafePointer<CameraComponent>::MoveAll(this, &_Other);

	_Other.FieldOfView = 90.0f;
	_Other.NearPlane = 0.001f;
	_Other.FarPlane = 1000.0f;
	_Other.Perspective = true;
	_Other.XRatioFOV = false;
}

BFW::ECS::CameraComponent::~CameraComponent()
{
	SafePointer<CameraComponent>::ReleaseAll(this);
}

const bool BFW::ECS::CameraComponent::Deserialize(const Assets::Json& _Json)
{
	*this = CameraComponent();

	if (_Json.GetType() != Assets::_ObjectJsonType)
	{
		return false;
	}

	const Assets::JsonObjectData& _ObjectData = _Json.GetObjectData();

	if (_ObjectData.Tags.GetSize() != _ObjectData.Object.GetSize())
	{
		return false;
	}

	for (size_t _Index = 0; _Index < _ObjectData.Tags.GetSize(); _Index++)
	{
		if (_ObjectData.Tags[_Index] == "Position.x")
		{
			if (_ObjectData.Object[_Index].GetType() != Assets::_NumberJsonType)
			{
				*this = CameraComponent();
				return false;
			}

			Position.x = _ObjectData.Object[_Index].GetNumber();
			continue;
		}

		if (_ObjectData.Tags[_Index] == "Position.y")
		{
			if (_ObjectData.Object[_Index].GetType() != Assets::_NumberJsonType)
			{
				*this = CameraComponent();
				return false;
			}

			Position.y = _ObjectData.Object[_Index].GetNumber();
			continue;
		}

		if (_ObjectData.Tags[_Index] == "Position.z")
		{
			if (_ObjectData.Object[_Index].GetType() != Assets::_NumberJsonType)
			{
				*this = CameraComponent();
				return false;
			}

			Position.z = _ObjectData.Object[_Index].GetNumber();
			continue;
		}

		if (_ObjectData.Tags[_Index] == "Rotation.x")
		{
			if (_ObjectData.Object[_Index].GetType() != Assets::_NumberJsonType)
			{
				*this = CameraComponent();
				return false;
			}

			Rotation.x = _ObjectData.Object[_Index].GetNumber();
			continue;
		}

		if (_ObjectData.Tags[_Index] == "Rotation.y")
		{
			if (_ObjectData.Object[_Index].GetType() != Assets::_NumberJsonType)
			{
				*this = CameraComponent();
				return false;
			}

			Rotation.y = _ObjectData.Object[_Index].GetNumber();
			continue;
		}

		if (_ObjectData.Tags[_Index] == "Rotation.z")
		{
			if (_ObjectData.Object[_Index].GetType() != Assets::_NumberJsonType)
			{
				*this = CameraComponent();
				return false;
			}

			Rotation.z = _ObjectData.Object[_Index].GetNumber();
			continue;
		}

		if (_ObjectData.Tags[_Index] == "FieldOfView")
		{
			if (_ObjectData.Object[_Index].GetType() != Assets::_NumberJsonType)
			{
				*this = CameraComponent();
				return false;
			}

			FieldOfView = _ObjectData.Object[_Index].GetNumber();
			continue;
		}

		if (_ObjectData.Tags[_Index] == "NearPlane")
		{
			if (_ObjectData.Object[_Index].GetType() != Assets::_NumberJsonType)
			{
				*this = CameraComponent();
				return false;
			}

			NearPlane = _ObjectData.Object[_Index].GetNumber();
			continue;
		}

		if (_ObjectData.Tags[_Index] == "FarPlane")
		{
			if (_ObjectData.Object[_Index].GetType() != Assets::_NumberJsonType)
			{
				*this = CameraComponent();
				return false;
			}

			FarPlane = _ObjectData.Object[_Index].GetNumber();
			continue;
		}

		if (_ObjectData.Tags[_Index] == "Perspective")
		{
			if (_ObjectData.Object[_Index].GetType() != Assets::_BoolJsonType)
			{
				*this = CameraComponent();
				return false;
			}

			Perspective = _ObjectData.Object[_Index].GetBool();
			continue;
		}

		if (_ObjectData.Tags[_Index] == "XRatioFOV")
		{
			if (_ObjectData.Object[_Index].GetType() != Assets::_BoolJsonType)
			{
				*this = CameraComponent();
				return false;
			}

			XRatioFOV = _ObjectData.Object[_Index].GetBool();
			continue;
		}

		*this = CameraComponent();
		return false;
	}

	return true;
}

void BFW::ECS::CameraComponent::FromOrbit(const Math::Vec3& _Center, const Math::Vec3& _Direction)
{
	Position = _Center + _Direction;
	Rotation = Math::Vec3(-asinf(Math::Clamp(_Direction.y, -1.0f, 1.0f)), atan2f(-_Direction.x, _Direction.z), 0.0f);
}

const BFW::Assets::Json BFW::ECS::CameraComponent::Serialize() const
{
	Assets::Json _Result;

	_Result.SetObject();

	Assets::JsonObjectData& _ObjectData = _Result.GetObjectData();

	_ObjectData.Tags.PushBack("Position.x");
	_ObjectData.Object.PushBack(Assets::Json()).SetNumber(Position.x);

	_ObjectData.Tags.PushBack("Position.y");
	_ObjectData.Object.PushBack(Assets::Json()).SetNumber(Position.y);

	_ObjectData.Tags.PushBack("Position.z");
	_ObjectData.Object.PushBack(Assets::Json()).SetNumber(Position.z);

	_ObjectData.Tags.PushBack("Rotation.x");
	_ObjectData.Object.PushBack(Assets::Json()).SetNumber(Rotation.x);

	_ObjectData.Tags.PushBack("Rotation.y");
	_ObjectData.Object.PushBack(Assets::Json()).SetNumber(Rotation.y);

	_ObjectData.Tags.PushBack("Rotation.z");
	_ObjectData.Object.PushBack(Assets::Json()).SetNumber(Rotation.z);

	_ObjectData.Tags.PushBack("FieldOfView");
	_ObjectData.Object.PushBack(Assets::Json()).SetNumber(FieldOfView);

	_ObjectData.Tags.PushBack("NearPlane");
	_ObjectData.Object.PushBack(Assets::Json()).SetNumber(NearPlane);

	_ObjectData.Tags.PushBack("FarPlane");
	_ObjectData.Object.PushBack(Assets::Json()).SetNumber(FarPlane);

	_ObjectData.Tags.PushBack("Perspective");
	_ObjectData.Object.PushBack(Assets::Json()).SetBool(Perspective);

	_ObjectData.Tags.PushBack("XRatioFOV");
	_ObjectData.Object.PushBack(Assets::Json()).SetBool(XRatioFOV);

	return _Result;
}

const BFW::Math::Mat4 BFW::ECS::CameraComponent::View() const
{
	return
		Math::Mat4::GetRotation(-Rotation.z, Math::Vec3(0.0f, 0.0f, 1.0f)) *
		Math::Mat4::GetRotation(-Rotation.x, Math::Vec3(1.0f, 0.0f, 0.0f)) *
		Math::Mat4::GetRotation(-Rotation.y, Math::Vec3(0.0f, 1.0f, 0.0f)) *
		Math::Mat4::GetTranslation(-Position);
}

const BFW::Math::Mat4 BFW::ECS::CameraComponent::Projection(const float _AspectRatio) const
{
	if (Perspective)
	{
		if (XRatioFOV)
		{
			return Math::Mat4::GetPerspectiveOxRightHand(FieldOfView, _AspectRatio, NearPlane, FarPlane);
		}

		return Math::Mat4::GetPerspectiveOyRightHand(FieldOfView, _AspectRatio, NearPlane, FarPlane);
	}

	if (XRatioFOV)
	{
		return Math::Mat4::GetOrthoRightHand(-FieldOfView / 2.0f, FieldOfView / 2.0f, -FieldOfView / 2.0f / _AspectRatio, FieldOfView / 2.0f / _AspectRatio, NearPlane, FarPlane);
	}

	return Math::Mat4::GetOrthoRightHand(-FieldOfView / 2.0f * _AspectRatio, FieldOfView / 2.0f * _AspectRatio, -FieldOfView / 2.0f, FieldOfView / 2.0f, NearPlane, FarPlane);
}

BFW::ECS::CameraComponent& BFW::ECS::CameraComponent::operator= (const CameraComponent& _Other)
{
	if (this == &_Other)
	{
		return *this;
	}

	Position = _Other.Position;
	Rotation = _Other.Rotation;
	FieldOfView = _Other.FieldOfView;
	NearPlane = _Other.NearPlane;
	FarPlane = _Other.FarPlane;
	Perspective = _Other.Perspective;
	XRatioFOV = _Other.XRatioFOV;

	return *this;
}

BFW::ECS::CameraComponent& BFW::ECS::CameraComponent::operator= (CameraComponent&& _Other) noexcept
{
	if (this == &_Other)
	{
		return *this;
	}

	SafePointer<CameraComponent>::MoveAll(this, &_Other);

	Position = (Math::Vec3&&)(_Other.Position);
	Rotation = (Math::Vec3&&)(_Other.Rotation);
	FieldOfView = _Other.FieldOfView;
	NearPlane = _Other.NearPlane;
	FarPlane = _Other.FarPlane;
	Perspective = _Other.Perspective;
	XRatioFOV = _Other.XRatioFOV;

	_Other.FieldOfView = 90.0f;
	_Other.NearPlane = 0.001f;
	_Other.FarPlane = 1000.0f;
	_Other.Perspective = true;
	_Other.XRatioFOV = false;

	return *this;
}



BFW::ECS::LightComponent::LightComponent() : Color(Math::Vec3(1.0f, 1.0f, 1.0f)), Intensity(1.0f), Direction(), ThetaCone(0.0f), ThetaFade(0.0f), Radius(1000.0f), CastShadows(false), SafePointers(), Type(_PointLightType)
{

}

BFW::ECS::LightComponent::LightComponent(const LightComponent& _Other) : Color(_Other.Color), Intensity(_Other.Intensity), Direction(_Other.Direction), ThetaCone(_Other.ThetaCone), ThetaFade(_Other.ThetaFade), Radius(_Other.Radius), CastShadows(_Other.CastShadows), SafePointers(), Type(_Other.Type)
{

}

BFW::ECS::LightComponent::LightComponent(LightComponent&& _Other) noexcept : Color(_Other.Color), Intensity(_Other.Intensity), Direction((Math::Vec3&&)(_Other.Direction)), ThetaCone(_Other.ThetaCone), ThetaFade(_Other.ThetaFade), Radius(_Other.Radius), CastShadows(_Other.CastShadows), SafePointers(), Type(_Other.Type)
{
	SafePointer<LightComponent>::MoveAll(this, &_Other);

	_Other.Color = Math::Vec3(1.0f, 1.0f, 1.0f);
	_Other.Intensity = 1.0f;
	_Other.ThetaCone = 0.0f;
	_Other.ThetaFade = 0.0f;
	_Other.Radius = 1000.0f;
	_Other.CastShadows = false;
	_Other.Type = _PointLightType;
}

BFW::ECS::LightComponent::~LightComponent()
{
	SafePointer<LightComponent>::ReleaseAll(this);
}

const bool BFW::ECS::LightComponent::Deserialize(const Assets::Json& _Json)
{
	*this = LightComponent();

	if (_Json.GetType() != Assets::_ObjectJsonType)
	{
		return false;
	}

	const Assets::JsonObjectData& _ObjectData = _Json.GetObjectData();

	if (_ObjectData.Tags.GetSize() != _ObjectData.Object.GetSize())
	{
		return false;
	}

	for (size_t _Index = 0; _Index < _ObjectData.Tags.GetSize(); _Index++)
	{
		if (_ObjectData.Tags[_Index] == "Type")
		{
			if (_ObjectData.Object[_Index].GetType() != Assets::_NumberJsonType)
			{
				*this = LightComponent();
				return false;
			}

			float _Type = _ObjectData.Object[_Index].GetNumber();

			if (_Type < 0.0f || _Type > 2.0f || _Type != floorf(_Type))
			{
				*this = LightComponent();
				return false;
			}

			Type = (uint8_t)(_Type);

			continue;
		}

		if (_ObjectData.Tags[_Index] == "Color.x")
		{
			if (_ObjectData.Object[_Index].GetType() != Assets::_NumberJsonType)
			{
				*this = LightComponent();
				return false;
			}

			Color.x = _ObjectData.Object[_Index].GetNumber();
			continue;
		}

		if (_ObjectData.Tags[_Index] == "Color.y")
		{
			if (_ObjectData.Object[_Index].GetType() != Assets::_NumberJsonType)
			{
				*this = LightComponent();
				return false;
			}

			Color.y = _ObjectData.Object[_Index].GetNumber();
			continue;
		}

		if (_ObjectData.Tags[_Index] == "Color.z")
		{
			if (_ObjectData.Object[_Index].GetType() != Assets::_NumberJsonType)
			{
				*this = LightComponent();
				return false;
			}

			Color.z = _ObjectData.Object[_Index].GetNumber();
			continue;
		}

		if (_ObjectData.Tags[_Index] == "Intensity")
		{
			if (_ObjectData.Object[_Index].GetType() != Assets::_NumberJsonType)
			{
				*this = LightComponent();
				return false;
			}

			Intensity = _ObjectData.Object[_Index].GetNumber();
			continue;
		}

		if (_ObjectData.Tags[_Index] == "Direction.x")
		{
			if (_ObjectData.Object[_Index].GetType() != Assets::_NumberJsonType)
			{
				*this = LightComponent();
				return false;
			}

			Direction.x = _ObjectData.Object[_Index].GetNumber();
			continue;
		}

		if (_ObjectData.Tags[_Index] == "Direction.y")
		{
			if (_ObjectData.Object[_Index].GetType() != Assets::_NumberJsonType)
			{
				*this = LightComponent();
				return false;
			}

			Direction.y = _ObjectData.Object[_Index].GetNumber();
			continue;
		}

		if (_ObjectData.Tags[_Index] == "Direction.z")
		{
			if (_ObjectData.Object[_Index].GetType() != Assets::_NumberJsonType)
			{
				*this = LightComponent();
				return false;
			}

			Direction.z = _ObjectData.Object[_Index].GetNumber();
			continue;
		}

		if (_ObjectData.Tags[_Index] == "ThetaCone")
		{
			if (_ObjectData.Object[_Index].GetType() != Assets::_NumberJsonType)
			{
				*this = LightComponent();
				return false;
			}

			ThetaCone = _ObjectData.Object[_Index].GetNumber();
			continue;
		}

		if (_ObjectData.Tags[_Index] == "ThetaFade")
		{
			if (_ObjectData.Object[_Index].GetType() != Assets::_NumberJsonType)
			{
				*this = LightComponent();
				return false;
			}

			ThetaFade = _ObjectData.Object[_Index].GetNumber();
			continue;
		}

		if (_ObjectData.Tags[_Index] == "Radius")
		{
			if (_ObjectData.Object[_Index].GetType() != Assets::_NumberJsonType)
			{
				*this = LightComponent();
				return false;
			}

			Radius = _ObjectData.Object[_Index].GetNumber();
			continue;
		}

		if (_ObjectData.Tags[_Index] == "CastShadows")
		{
			if (_ObjectData.Object[_Index].GetType() != Assets::_BoolJsonType)
			{
				*this = LightComponent();
				return false;
			}

			CastShadows = _ObjectData.Object[_Index].GetBool();
			continue;
		}

		*this = LightComponent();
		return false;
	}

	return true;
}

void BFW::ECS::LightComponent::SetType(const uint8_t _Type)
{
	if (_Type > 2)
	{
		throw nullptr;
	}

	Type = _Type;
}

const BFW::Assets::Json BFW::ECS::LightComponent::Serialize() const
{
	Assets::Json _Result;

	_Result.SetObject();

	Assets::JsonObjectData& _ObjectData = _Result.GetObjectData();

	_ObjectData.Tags.PushBack("Type");
	_ObjectData.Object.PushBack(Assets::Json()).SetNumber(Type);

	_ObjectData.Tags.PushBack("Color.x");
	_ObjectData.Object.PushBack(Assets::Json()).SetNumber(Color.x);

	_ObjectData.Tags.PushBack("Color.y");
	_ObjectData.Object.PushBack(Assets::Json()).SetNumber(Color.y);

	_ObjectData.Tags.PushBack("Color.z");
	_ObjectData.Object.PushBack(Assets::Json()).SetNumber(Color.z);

	_ObjectData.Tags.PushBack("Intensity");
	_ObjectData.Object.PushBack(Assets::Json()).SetNumber(Intensity);

	_ObjectData.Tags.PushBack("Direction.x");
	_ObjectData.Object.PushBack(Assets::Json()).SetNumber(Direction.x);

	_ObjectData.Tags.PushBack("Direction.y");
	_ObjectData.Object.PushBack(Assets::Json()).SetNumber(Direction.y);

	_ObjectData.Tags.PushBack("Direction.z");
	_ObjectData.Object.PushBack(Assets::Json()).SetNumber(Direction.z);

	_ObjectData.Tags.PushBack("ThetaCone");
	_ObjectData.Object.PushBack(Assets::Json()).SetNumber(ThetaCone);

	_ObjectData.Tags.PushBack("ThetaFade");
	_ObjectData.Object.PushBack(Assets::Json()).SetNumber(ThetaFade);

	_ObjectData.Tags.PushBack("Radius");
	_ObjectData.Object.PushBack(Assets::Json()).SetNumber(Radius);

	_ObjectData.Tags.PushBack("CastShadows");
	_ObjectData.Object.PushBack(Assets::Json()).SetBool(CastShadows);

	return _Result;
}

const uint8_t BFW::ECS::LightComponent::GetType() const
{
	return Type;
}

BFW::ECS::LightComponent& BFW::ECS::LightComponent::operator= (const LightComponent& _Other)
{
	if (this == &_Other)
	{
		return *this;
	}

	Color = _Other.Color;
	Intensity = _Other.Intensity;
	Direction = _Other.Direction;
	ThetaCone = _Other.ThetaCone;
	ThetaFade = _Other.ThetaFade;
	Radius = _Other.Radius;
	CastShadows = _Other.CastShadows;
	Type = _Other.Type;

	return *this;
}

BFW::ECS::LightComponent& BFW::ECS::LightComponent::operator= (LightComponent&& _Other) noexcept
{
	if (this == &_Other)
	{
		return *this;
	}

	SafePointer<LightComponent>::MoveAll(this, &_Other);

	Color = _Other.Color;
	Intensity = _Other.Intensity;
	Direction = (Math::Vec3&&)(_Other.Direction);
	ThetaCone = _Other.ThetaCone;
	ThetaFade = _Other.ThetaFade;
	Radius = _Other.Radius;
	CastShadows = _Other.CastShadows;
	Type = _Other.Type;

	_Other.Color = Math::Vec3(1.0f, 1.0f, 1.0f);
	_Other.Intensity = 1.0f;
	_Other.ThetaCone = 0.0f;
	_Other.ThetaFade = 0.0f;
	_Other.Radius = 1000.0f;
	_Other.CastShadows = false;
	_Other.Type = _PointLightType;

	return *this;
}



BFW::ECS::ScriptComponent::ScriptComponent() : SafePointers(), ScriptLibName(BFW_STRING_PREFIX("")), ScriptLib(), NameSpace(BFW_STRING_PREFIX("")), Object(), SerializedData()
{

}

BFW::ECS::ScriptComponent::ScriptComponent(const ScriptComponent& _Other) : SafePointers(), ScriptLibName(_Other.ScriptLibName), ScriptLib(_Other.ScriptLib), NameSpace(_Other.NameSpace), Object(_Other.Object), SerializedData(_Other.SerializedData)
{

}

BFW::ECS::ScriptComponent::ScriptComponent(ScriptComponent&& _Other) noexcept : SafePointers(), ScriptLibName(_Other.ScriptLibName), ScriptLib((SharedPointer<Assets::ScriptLib>&&)(_Other.ScriptLib)), NameSpace(_Other.NameSpace), Object((Assets::Json&&)(_Other.Object)), SerializedData((Assets::Json&&)(_Other.SerializedData))
{
	SafePointer<ScriptComponent>::MoveAll(this, &_Other);

	_Other.ScriptLibName = BFW_STRING_PREFIX("");
	_Other.NameSpace = BFW_STRING_PREFIX("");
}

BFW::ECS::ScriptComponent::~ScriptComponent()
{
	SafePointer<ScriptComponent>::ReleaseAll(this);
}

const bool BFW::ECS::ScriptComponent::Deserialize(const Assets::Json& _Json)
{
	*this = ScriptComponent();

	if (_Json.GetType() != Assets::_ObjectJsonType)
	{
		return false;
	}

	const Assets::JsonObjectData& _ObjectData = _Json.GetObjectData();

	if (_ObjectData.Tags.GetSize() != 3 ||
		_ObjectData.Tags[0] != "ScriptLibName" ||
		_ObjectData.Tags[1] != "NameSpace" ||
		_ObjectData.Tags[2] != "SerializedData" ||
		_ObjectData.Object.GetSize() != 3 ||
		_ObjectData.Object[0].GetType() != Assets::_StringJsonType ||
		_ObjectData.Object[1].GetType() != Assets::_StringJsonType)
	{
		return false;
	}

	bool _Error = false;

	ScriptLibName = BFW_UTF8_TO_MACHINE(_ObjectData.Object[0].GetString(), &_Error);

	if (_Error)
	{
		*this = ScriptComponent();
		return false;
	}

	NameSpace = BFW_UTF8_TO_MACHINE(_ObjectData.Object[1].GetString(), &_Error);

	if (_Error)
	{
		*this = ScriptComponent();
		return false;
	}

	if ((_ObjectData.Object[2].GetType() == Assets::_ArrayJsonType || _ObjectData.Object[2].GetType() == Assets::_ObjectJsonType) && !_ObjectData.Object[2].Save().GetLength())
	{
		*this = ScriptComponent();
		return false;
	}

	SerializedData = _ObjectData.Object[2];

	return true;
}

void BFW::ECS::ScriptComponent::SetScript(const BFW_STRING_VIEW_TYPE& _ScriptLibName, const SharedPointer<Assets::ScriptLib> _ScriptLib, const BFW_STRING_VIEW_TYPE& _NameSpace)
{
	if (ScriptLibName != _ScriptLibName || NameSpace != _NameSpace)
	{
		SerializedData = Assets::Json();
	}

	ScriptLibName = _ScriptLibName;
	ScriptLib = _ScriptLib;
	NameSpace = _NameSpace;
	Object = Assets::Json();
}

void BFW::ECS::ScriptComponent::OnSetup(Entity& _Entity, RunTime::Application& _Application, RunTime::Menu& _Menu, Assets::Manager& _Manager, Scene& _Scene)
{
	if (!(Assets::ScriptLib*)(ScriptLib))
	{
		return;
	}

	void (*_Symbol)(Entity& _Entity, Assets::Json& _Object, Assets::Json& _SerializedData, RunTime::Application& _Application, RunTime::Menu& _Menu, Assets::Manager& _Manager, Scene& _Scene) =
		(void (*)(Entity& _Entity, Assets::Json& _Object, Assets::Json& _SerializedData, RunTime::Application& _Application, RunTime::Menu& _Menu, Assets::Manager& _Manager, Scene& _Scene))
		(ScriptLib->GetSymbol(NameSpace, BFW_STRING_PREFIX("OnSetup")));

	if (!_Symbol)
	{
		return;
	}

	_Symbol(_Entity, Object, SerializedData, _Application, _Menu, _Manager, _Scene);
}

void BFW::ECS::ScriptComponent::OnUpdate(Entity& _Entity, RunTime::Application& _Application, RunTime::Menu& _Menu, Assets::Manager& _Manager, Scene& _Scene)
{
	if (!(Assets::ScriptLib*)(ScriptLib))
	{
		return;
	}

	void (*_Symbol)(Entity& _Entity, Assets::Json& _Object, Assets::Json& _SerializedData, RunTime::Application& _Application, RunTime::Menu& _Menu, Assets::Manager& _Manager, Scene& _Scene) =
		(void (*)(Entity& _Entity, Assets::Json& _Object, Assets::Json& _SerializedData, RunTime::Application& _Application, RunTime::Menu& _Menu, Assets::Manager& _Manager, Scene& _Scene))
		(ScriptLib->GetSymbol(NameSpace, BFW_STRING_PREFIX("OnUpdate")));

	if (!_Symbol)
	{
		return;
	}

	_Symbol(_Entity, Object, SerializedData, _Application, _Menu, _Manager, _Scene);
}

void BFW::ECS::ScriptComponent::OnLateUpdate(Entity& _Entity, RunTime::Application& _Application, RunTime::Menu& _Menu, Assets::Manager& _Manager, Scene& _Scene)
{
	if (!(Assets::ScriptLib*)(ScriptLib))
	{
		return;
	}

	void (*_Symbol)(Entity& _Entity, Assets::Json& _Object, Assets::Json& _SerializedData, RunTime::Application& _Application, RunTime::Menu& _Menu, Assets::Manager& _Manager, Scene& _Scene) =
		(void (*)(Entity& _Entity, Assets::Json& _Object, Assets::Json& _SerializedData, RunTime::Application& _Application, RunTime::Menu& _Menu, Assets::Manager& _Manager, Scene& _Scene))
		(ScriptLib->GetSymbol(NameSpace, BFW_STRING_PREFIX("OnLateUpdate")));

	if (!_Symbol)
	{
		return;
	}

	_Symbol(_Entity, Object, SerializedData, _Application, _Menu, _Manager, _Scene);
}

void BFW::ECS::ScriptComponent::OnFixedUpdate(Entity& _Entity, RunTime::Application& _Application, RunTime::Menu& _Menu, Assets::Manager& _Manager, Scene& _Scene)
{
	if (!(Assets::ScriptLib*)(ScriptLib))
	{
		return;
	}

	void (*_Symbol)(Entity& _Entity, Assets::Json& _Object, Assets::Json& _SerializedData, RunTime::Application& _Application, RunTime::Menu& _Menu, Assets::Manager& _Manager, Scene& _Scene) =
		(void (*)(Entity& _Entity, Assets::Json& _Object, Assets::Json& _SerializedData, RunTime::Application& _Application, RunTime::Menu& _Menu, Assets::Manager& _Manager, Scene& _Scene))
		(ScriptLib->GetSymbol(NameSpace, BFW_STRING_PREFIX("OnFixedUpdate")));

	if (!_Symbol)
	{
		return;
	}

	_Symbol(_Entity, Object, SerializedData, _Application, _Menu, _Manager, _Scene);
}

void BFW::ECS::ScriptComponent::OnRender(Entity& _Entity, RunTime::Application& _Application, RunTime::Menu& _Menu, Assets::Manager& _Manager, Scene& _Scene)
{
	if (!(Assets::ScriptLib*)(ScriptLib))
	{
		return;
	}

	void (*_Symbol)(Entity& _Entity, Assets::Json& _Object, Assets::Json& _SerializedData, RunTime::Application& _Application, RunTime::Menu& _Menu, Assets::Manager& _Manager, Scene& _Scene) =
		(void (*)(Entity& _Entity, Assets::Json& _Object, Assets::Json& _SerializedData, RunTime::Application& _Application, RunTime::Menu& _Menu, Assets::Manager& _Manager, Scene& _Scene))
		(ScriptLib->GetSymbol(NameSpace, BFW_STRING_PREFIX("OnRender")));

	if (!_Symbol)
	{
		return;
	}

	_Symbol(_Entity, Object, SerializedData, _Application, _Menu, _Manager, _Scene);
}

void BFW::ECS::ScriptComponent::OnStop(Entity& _Entity, RunTime::Application& _Application, RunTime::Menu& _Menu, Assets::Manager& _Manager, Scene& _Scene)
{
	if (!(Assets::ScriptLib*)(ScriptLib))
	{
		Object = Assets::Json();
		return;
	}

	void (*_Symbol)(Entity& _Entity, Assets::Json& _Object, Assets::Json& _SerializedData, RunTime::Application& _Application, RunTime::Menu& _Menu, Assets::Manager& _Manager, Scene& _Scene) =
		(void (*)(Entity& _Entity, Assets::Json& _Object, Assets::Json& _SerializedData, RunTime::Application& _Application, RunTime::Menu& _Menu, Assets::Manager& _Manager, Scene& _Scene))
		(ScriptLib->GetSymbol(NameSpace, BFW_STRING_PREFIX("OnStop")));

	if (!_Symbol)
	{
		Object = Assets::Json();
		return;
	}

	_Symbol(_Entity, Object, SerializedData, _Application, _Menu, _Manager, _Scene);
	Object = Assets::Json();
}

const BFW::Assets::Json BFW::ECS::ScriptComponent::Serialize() const
{
	Assets::Json _Result;

	_Result.SetObject();

	Assets::JsonObjectData& _ObjectData = _Result.GetObjectData();

	bool _Error = false;

	_ObjectData.Tags.PushBack("ScriptLibName");
	_ObjectData.Object.PushBack(Assets::Json()).SetString(BFW_MACHINE_TO_UTF8(ScriptLibName, &_Error).c_str());

	if (_Error)
	{
		return Assets::Json();
	}

	_ObjectData.Tags.PushBack("NameSpace");
	_ObjectData.Object.PushBack(Assets::Json()).SetString(BFW_MACHINE_TO_UTF8(NameSpace, &_Error).c_str());

	if (_Error)
	{
		return Assets::Json();
	}

	if ((SerializedData.GetType() == Assets::_ArrayJsonType || SerializedData.GetType() == Assets::_ObjectJsonType) && !SerializedData.Save().GetLength())
	{
		return Assets::Json();
	}

	_ObjectData.Tags.PushBack("SerializedData");
	_ObjectData.Object.PushBack(SerializedData);

	return _Result;
}

const BFW_STRING_TYPE& BFW::ECS::ScriptComponent::GetScriptLibName() const
{
	return ScriptLibName;
}

const BFW_STRING_TYPE& BFW::ECS::ScriptComponent::GetNameSpace() const
{
	return NameSpace;
}

BFW::Assets::Json& BFW::ECS::ScriptComponent::GetSerializedData()
{
	return SerializedData;
}

const BFW::Assets::Json& BFW::ECS::ScriptComponent::GetSerializedData() const
{
	return SerializedData;
}

BFW::ECS::ScriptComponent& BFW::ECS::ScriptComponent::operator= (const ScriptComponent& _Other)
{
	if (this == &_Other)
	{
		return *this;
	}

	ScriptLibName = _Other.ScriptLibName;
	ScriptLib = _Other.ScriptLib;
	NameSpace = _Other.NameSpace;
	Object = _Other.Object;
	SerializedData = _Other.SerializedData;

	return *this;
}

BFW::ECS::ScriptComponent& BFW::ECS::ScriptComponent::operator= (ScriptComponent&& _Other) noexcept
{
	if (this == &_Other)
	{
		return *this;
	}

	SafePointer<ScriptComponent>::MoveAll(this, &_Other);

	ScriptLibName = _Other.ScriptLibName;
	ScriptLib = (SharedPointer<Assets::ScriptLib>&&)(_Other.ScriptLib);
	NameSpace = _Other.NameSpace;
	Object = (Assets::Json&&)(_Other.Object);
	SerializedData = (Assets::Json&&)(_Other.SerializedData);

	_Other.ScriptLibName = BFW_STRING_PREFIX("");
	_Other.NameSpace = BFW_STRING_PREFIX("");

	return *this;
}



BFW::ECS::Entity::Entity() : Transform(), SafePointers(), CurrentScene(nullptr), GUID(GUID::GetString()), Name(BFW_STRING_PREFIX("Name")), Prefab(BFW_STRING_PREFIX("")), PrefabJson(), TagsList(), Tags(), Parent(nullptr), Children(), Sprite(), Mesh(), Camera(), Light(), Script()
{

}

BFW::ECS::Entity::Entity(const Entity& _Other) : Transform(_Other.Transform), SafePointers(), CurrentScene(_Other.CurrentScene), GUID(GUID::GetString()), Name(_Other.Name), Prefab(_Other.Prefab), PrefabJson(_Other.PrefabJson), TagsList(_Other.TagsList), Tags(_Other.Tags), Parent(nullptr), Children(_Other.Children), Sprite(), Mesh(), Camera(), Light(), Script()
{
	for (size_t _Index = 0; _Index < Children.GetSize(); _Index++)
	{
		Children[_Index].Parent = this;
	}

	if (!CurrentScene)
	{
		return;
	}

	if ((const SpriteComponent*)(_Other.Sprite))
	{
		AddSpriteComponent(*_Other.Sprite);
	}

	if ((const MeshComponent*)(_Other.Mesh))
	{
		AddMeshComponent(*_Other.Mesh);
	}

	if ((const CameraComponent*)(_Other.Camera))
	{
		AddCameraComponent(*_Other.Camera);
	}

	if ((const LightComponent*)(_Other.Light))
	{
		AddLightComponent(*_Other.Light);
	}

	if ((const ScriptComponent*)(_Other.Script))
	{
		AddScriptComponent(*_Other.Script);
	}
}

BFW::ECS::Entity::Entity(Entity&& _Other) noexcept : Transform((TransformComponent&&)(_Other.Transform)), SafePointers(), CurrentScene(_Other.CurrentScene), GUID(_Other.GUID), Name(_Other.Name), Prefab(_Other.Prefab), PrefabJson((Assets::Json&&)(_Other.PrefabJson)), TagsList((Vector<BFW_STRING_TYPE>&&)(_Other.TagsList)), Tags((Trie<bool>&&)(_Other.Tags)), Parent((SafePointer<Entity>&&)(_Other.Parent)), Children((Vector<Entity>&&)(_Other.Children)), Sprite((SafePointer<SpriteComponent>&&)(_Other.Sprite)), Mesh((SafePointer<MeshComponent>&&)(_Other.Mesh)), Camera((SafePointer<CameraComponent>&&)(_Other.Camera)), Light((SafePointer<LightComponent>&&)(_Other.Light)), Script((SafePointer<ScriptComponent>&&)(_Other.Script))
{
	SafePointer<Entity>::MoveAll(this, &_Other);

	_Other.CurrentScene = nullptr;
	_Other.GUID = GUID::GetString();
	_Other.Name = BFW_STRING_PREFIX("Name");
	_Other.Prefab = BFW_STRING_PREFIX("");
}

BFW::ECS::Entity::~Entity()
{
	SafePointer<Entity>::ReleaseAll(this);

	RemoveSpriteComponent();
	RemoveMeshComponent();
	RemoveCameraComponent();
	RemoveLightComponent();
	RemoveScriptComponent();
	GUID::ReleaseString(GUID);
}

const bool BFW::ECS::Entity::Deserialize(const Assets::Json& _Json)
{
	SafePointer<Entity> _Parent = Parent;
	Scene* _CurrentScene = CurrentScene;
	*this = Entity();
	CurrentScene = _CurrentScene;
	Parent = _Parent;

	if (_Json.GetType() != Assets::_ObjectJsonType)
	{
		return false;
	}

	const Assets::JsonObjectData& _ObjectData = _Json.GetObjectData();

	if (_ObjectData.Tags.GetSize() != _ObjectData.Object.GetSize())
	{
		return false;
	}

	for (size_t _Index = 0; _Index < _ObjectData.Tags.GetSize(); _Index++)
	{
		if (_ObjectData.Tags[_Index] == "GUID")
		{
			if (_ObjectData.Object[_Index].GetType() != Assets::_StringJsonType)
			{
				SafePointer<Entity> _Parent = Parent;
				Scene* _CurrentScene = CurrentScene;
				*this = Entity();
				CurrentScene = _CurrentScene;
				Parent = _Parent;
				return false;
			}

			bool _Error = false;

			GUID::ReleaseString(GUID);
			GUID = BFW_UTF8_TO_MACHINE(_ObjectData.Object[_Index].GetString(), &_Error);

			if (_Error || !GUID.size())
			{
				SafePointer<Entity> _Parent = Parent;
				Scene* _CurrentScene = CurrentScene;
				*this = Entity();
				CurrentScene = _CurrentScene;
				Parent = _Parent;
				return false;
			}

			uint64_t _GUID = 0;
			BFW_STRING_STREAM_TYPE _Stream(GUID);
			_Stream.imbue(std::locale::classic());

			if (!(_Stream >> _GUID) || !_Stream.eof())
			{
				SafePointer<Entity> _Parent = Parent;
				Scene* _CurrentScene = CurrentScene;
				*this = Entity();
				CurrentScene = _CurrentScene;
				Parent = _Parent;
				return false;
			}

			if (GUID::Reserve(_GUID))
			{
				continue;
			}

			BFW_STRING_TYPE _NewGUID = GUID::GetString();

			GUID = _NewGUID;

			continue;
		}

		if (_ObjectData.Tags[_Index] == "Name")
		{
			if (_ObjectData.Object[_Index].GetType() != Assets::_StringJsonType)
			{
				SafePointer<Entity> _Parent = Parent;
				Scene* _CurrentScene = CurrentScene;
				*this = Entity();
				CurrentScene = _CurrentScene;
				Parent = _Parent;
				return false;
			}

			bool _Error = false;

			Name = BFW_UTF8_TO_MACHINE(_ObjectData.Object[_Index].GetString(), &_Error);

			if (_Error || !Name.size())
			{
				SafePointer<Entity> _Parent = Parent;
				Scene* _CurrentScene = CurrentScene;
				*this = Entity();
				CurrentScene = _CurrentScene;
				Parent = _Parent;
				return false;
			}

			continue;
		}

		if (_ObjectData.Tags[_Index] == "Prefab")
		{
			if (_ObjectData.Object[_Index].GetType() != Assets::_StringJsonType)
			{
				SafePointer<Entity> _Parent = Parent;
				Scene* _CurrentScene = CurrentScene;
				*this = Entity();
				CurrentScene = _CurrentScene;
				Parent = _Parent;
				return false;
			}

			bool _Error = false;

			Prefab = BFW_UTF8_TO_MACHINE(_ObjectData.Object[_Index].GetString(), &_Error);

			if (_Error)
			{
				SafePointer<Entity> _Parent = Parent;
				Scene* _CurrentScene = CurrentScene;
				*this = Entity();
				CurrentScene = _CurrentScene;
				Parent = _Parent;
				return false;
			}

			continue;
		}

		if (_ObjectData.Tags[_Index] == "PrefabJson")
		{
			if ((_ObjectData.Object[_Index].GetType() != Assets::_NullJsonType && _ObjectData.Object[_Index].GetType() != Assets::_ObjectJsonType) || (_ObjectData.Object[_Index].GetType() == Assets::_ObjectJsonType && !_ObjectData.Object[_Index].Save().GetLength()))
			{
				SafePointer<Entity> _Parent = Parent;
				Scene* _CurrentScene = CurrentScene;
				*this = Entity();
				CurrentScene = _CurrentScene;
				Parent = _Parent;
				return false;
			}

			Entity _TempEntity;
			_TempEntity.SetCurrentScene(CurrentScene);

			if (!_TempEntity.Deserialize(_ObjectData.Object[_Index]))
			{
				SafePointer<Entity> _Parent = Parent;
				Scene* _CurrentScene = CurrentScene;
				*this = Entity();
				CurrentScene = _CurrentScene;
				Parent = _Parent;
				return false;
			}

			PrefabJson = _ObjectData.Object[_Index];

			continue;
		}

		if (_ObjectData.Tags[_Index] == "TagsList")
		{
			if (_ObjectData.Object[_Index].GetType() != Assets::_ArrayJsonType)
			{
				SafePointer<Entity> _Parent = Parent;
				Scene* _CurrentScene = CurrentScene;
				*this = Entity();
				CurrentScene = _CurrentScene;
				Parent = _Parent;
				return false;
			}

			const Vector<Assets::Json>& _TagsList = _ObjectData.Object[_Index].GetArray();

			for (size_t _TagIndex = 0; _TagIndex < _TagsList.GetSize(); _TagIndex++)
			{
				if (_TagsList[_TagIndex].GetType() != Assets::_StringJsonType)
				{
					SafePointer<Entity> _Parent = Parent;
					Scene* _CurrentScene = CurrentScene;
					*this = Entity();
					CurrentScene = _CurrentScene;
					Parent = _Parent;
					return false;
				}

				bool _Error = false;

				AddTag(BFW_UTF8_TO_MACHINE(_TagsList[_TagIndex].GetString(), &_Error));

				if (_Error)
				{
					SafePointer<Entity> _Parent = Parent;
					Scene* _CurrentScene = CurrentScene;
					*this = Entity();
					CurrentScene = _CurrentScene;
					Parent = _Parent;
					return false;
				}
			}

			continue;
		}

		if (_ObjectData.Tags[_Index] == "Transform")
		{
			if (!Transform.Deserialize(_ObjectData.Object[_Index]))
			{
				SafePointer<Entity> _Parent = Parent;
				Scene* _CurrentScene = CurrentScene;
				*this = Entity();
				CurrentScene = _CurrentScene;
				Parent = _Parent;
				return false;
			}

			continue;
		}

		if (_ObjectData.Tags[_Index] == "Sprite")
		{
			if (!CurrentScene || !AddSpriteComponent().Deserialize(_ObjectData.Object[_Index]))
			{
				SafePointer<Entity> _Parent = Parent;
				Scene* _CurrentScene = CurrentScene;
				*this = Entity();
				CurrentScene = _CurrentScene;
				Parent = _Parent;
				return false;
			}

			continue;
		}

		if (_ObjectData.Tags[_Index] == "Mesh")
		{
			if (!CurrentScene || !AddMeshComponent().Deserialize(_ObjectData.Object[_Index]))
			{
				SafePointer<Entity> _Parent = Parent;
				Scene* _CurrentScene = CurrentScene;
				*this = Entity();
				CurrentScene = _CurrentScene;
				Parent = _Parent;
				return false;
			}

			continue;
		}

		if (_ObjectData.Tags[_Index] == "Camera")
		{
			if (!CurrentScene || !AddCameraComponent().Deserialize(_ObjectData.Object[_Index]))
			{
				SafePointer<Entity> _Parent = Parent;
				Scene* _CurrentScene = CurrentScene;
				*this = Entity();
				CurrentScene = _CurrentScene;
				Parent = _Parent;
				return false;
			}

			continue;
		}

		if (_ObjectData.Tags[_Index] == "Light")
		{
			if (!CurrentScene || !AddLightComponent().Deserialize(_ObjectData.Object[_Index]))
			{
				SafePointer<Entity> _Parent = Parent;
				Scene* _CurrentScene = CurrentScene;
				*this = Entity();
				CurrentScene = _CurrentScene;
				Parent = _Parent;
				return false;
			}

			continue;
		}

		if (_ObjectData.Tags[_Index] == "Script")
		{
			if (!CurrentScene || !AddScriptComponent().Deserialize(_ObjectData.Object[_Index]))
			{
				SafePointer<Entity> _Parent = Parent;
				Scene* _CurrentScene = CurrentScene;
				*this = Entity();
				CurrentScene = _CurrentScene;
				Parent = _Parent;
				return false;
			}

			continue;
		}

		if (_ObjectData.Tags[_Index] == "Children")
		{
			if (_ObjectData.Object[_Index].GetType() != Assets::_ArrayJsonType)
			{
				SafePointer<Entity> _Parent = Parent;
				Scene* _CurrentScene = CurrentScene;
				*this = Entity();
				CurrentScene = _CurrentScene;
				Parent = _Parent;
				return false;
			}

			const Vector<Assets::Json>& _Children = _ObjectData.Object[_Index].GetArray();

			for (size_t _ChildIndex = 0; _ChildIndex < _Children.GetSize(); _ChildIndex++)
			{
				if (!EmplaceChild(Entity()).Deserialize(_Children[_ChildIndex]))
				{
					SafePointer<Entity> _Parent = Parent;
					Scene* _CurrentScene = CurrentScene;
					*this = Entity();
					CurrentScene = _CurrentScene;
					Parent = _Parent;
					return false;
				}
			}

			continue;
		}

		SafePointer<Entity> _Parent = Parent;
		Scene* _CurrentScene = CurrentScene;
		*this = Entity();
		CurrentScene = _CurrentScene;
		Parent = _Parent;
		return false;
	}

	if (Prefab == BFW_STRING_PREFIX(""))
	{
		PrefabJson = Assets::Json();
		return true;
	}

	if (PrefabJson.GetType() != Assets::_ObjectJsonType)
	{
		SafePointer<Entity> _Parent = Parent;
		Scene* _CurrentScene = CurrentScene;
		*this = Entity();
		CurrentScene = _CurrentScene;
		Parent = _Parent;
		return false;
	}

	return true;
}

void BFW::ECS::Entity::SetCurrentScene(Scene* _CurrentScene)
{
	if (CurrentScene == _CurrentScene)
	{
		return;
	}

	bool _HasSpriteComponent = (SpriteComponent*)(Sprite) != nullptr;
	SpriteComponent _Sprite;
	bool _HasMeshComponent = (MeshComponent*)(Mesh) != nullptr;
	MeshComponent _Mesh;
	bool _HasCameraComponent = (CameraComponent*)(Camera) != nullptr;
	CameraComponent _Camera;
	bool _HasLightComponent = (LightComponent*)(Light) != nullptr;
	LightComponent _Light;
	bool _HasScriptComponent = (ScriptComponent*)(Script) != nullptr;
	ScriptComponent _Script;

	if (_HasSpriteComponent)
	{
		_Sprite = *Sprite;
	}

	if (_HasMeshComponent)
	{
		_Mesh = *Mesh;
	}

	if (_HasCameraComponent)
	{
		_Camera = *Camera;
	}

	if (_HasLightComponent)
	{
		_Light = *Light;
	}

	if (_HasScriptComponent)
	{
		_Script = *Script;
	}

	RemoveSpriteComponent();
	RemoveMeshComponent();
	RemoveCameraComponent();
	RemoveLightComponent();
	RemoveScriptComponent();

	CurrentScene = _CurrentScene;

	if (_HasSpriteComponent)
	{
		AddSpriteComponent(_Sprite);
	}

	if (_HasMeshComponent)
	{
		AddMeshComponent(_Mesh);
	}

	if (_HasCameraComponent)
	{
		AddCameraComponent(_Camera);
	}

	if (_HasLightComponent)
	{
		AddLightComponent(_Light);
	}

	if (_HasScriptComponent)
	{
		AddScriptComponent(_Script);
	}

	Parent = nullptr;

	for (size_t _Index = 0; _Index < Children.GetSize(); _Index++)
	{
		Children[_Index].SetCurrentScene(_CurrentScene);
		Children[_Index].Parent = this;
	}
}

const bool BFW::ECS::Entity::SetName(const BFW_STRING_VIEW_TYPE& _Name)
{
	if (!_Name.size())
	{
		return false;
	}

	Name = _Name;

	return true;
}

void BFW::ECS::Entity::AddTag(const BFW_STRING_VIEW_TYPE& _Tag)
{
	if (_Tag.size() == 0)
	{
		return;
	}

	for (size_t _Index = 0; _Index < TagsList.GetSize(); _Index++)
	{
		if (TagsList[_Index] == _Tag)
		{
			return;
		}
	}

	TagsList.EmplaceBack(BFW_STRING_TYPE(_Tag));
	Tags.Push(BFW_STRING_TYPE(_Tag).c_str(), true);
}

void BFW::ECS::Entity::RemoveTag(const BFW_STRING_VIEW_TYPE& _Tag)
{
	if (_Tag.size() == 0)
	{
		return;
	}

	Tags.Erase(BFW_STRING_TYPE(_Tag).c_str());

	for (size_t _Index = 0; _Index < TagsList.GetSize(); _Index++)
	{
		if (TagsList[_Index] == _Tag)
		{
			TagsList.Erase(_Index);
			return;
		}
	}
}

void BFW::ECS::Entity::ClearTags()
{
	TagsList.Clear();
	Tags = Trie<bool>();
}

void BFW::ECS::Entity::SetParent(Entity* _Parent)
{
	if (_Parent != nullptr && CurrentScene != _Parent->CurrentScene)
	{
		throw nullptr;
	}

	Entity* _Current = _Parent;

	while (_Current)
	{
		if (_Current == this)
		{
			throw nullptr;
		}

		_Current = (Entity*)(_Current->Parent);
	}

	Parent = _Parent;
}

BFW::ECS::Entity& BFW::ECS::Entity::PushChild(const Entity& _Child)
{
	Children.PushBack(_Child).SetCurrentScene(CurrentScene);
	Children[Children.GetSize() - 1].Parent = this;
	return Children[Children.GetSize() - 1];
}

BFW::ECS::Entity& BFW::ECS::Entity::EmplaceChild(Entity&& _Child)
{
	Children.EmplaceBack((Entity&&)(_Child)).SetCurrentScene(CurrentScene);
	Children[Children.GetSize() - 1].Parent = this;
	return Children[Children.GetSize() - 1];
}

void BFW::ECS::Entity::EraseChild(const size_t _Index)
{
	Children.Erase(_Index);
}

void BFW::ECS::Entity::ClearChildren()
{
	Children.Clear();
}

BFW::ECS::SpriteComponent& BFW::ECS::Entity::AddSpriteComponent(const SpriteComponent& _Component)
{
	if (!CurrentScene || !EntityAddComponent<SpriteComponent>(CurrentScene->SpriteComponents, Sprite, _Component))
	{
		throw nullptr;
	}

	return *Sprite;
}

BFW::ECS::MeshComponent& BFW::ECS::Entity::AddMeshComponent(const MeshComponent& _Component)
{
	if (!CurrentScene || !EntityAddComponent<MeshComponent>(CurrentScene->MeshComponents, Mesh, _Component))
	{
		throw nullptr;
	}

	return *Mesh;
}

BFW::ECS::CameraComponent& BFW::ECS::Entity::AddCameraComponent(const CameraComponent& _Component)
{
	if (!CurrentScene || !EntityAddComponent<CameraComponent>(CurrentScene->CameraComponents, Camera, _Component))
	{
		throw nullptr;
	}

	return *Camera;
}

BFW::ECS::LightComponent& BFW::ECS::Entity::AddLightComponent(const LightComponent& _Component)
{
	if (!CurrentScene || !EntityAddComponent<LightComponent>(CurrentScene->LightComponents, Light, _Component))
	{
		throw nullptr;
	}

	return *Light;
}

BFW::ECS::ScriptComponent& BFW::ECS::Entity::AddScriptComponent(const ScriptComponent& _Component)
{
	if (!CurrentScene || !EntityAddComponent<ScriptComponent>(CurrentScene->ScriptComponents, Script, _Component))
	{
		throw nullptr;
	}

	return *Script;
}

void BFW::ECS::Entity::RemoveSpriteComponent()
{
	bool _Removed = !CurrentScene || !(SpriteComponent*)(Sprite) || EntityRemoveComponent<SpriteComponent>(CurrentScene->SpriteComponents, Sprite);
}

void BFW::ECS::Entity::RemoveMeshComponent()
{
	bool _Removed = !CurrentScene || !(MeshComponent*)(Mesh) || EntityRemoveComponent<MeshComponent>(CurrentScene->MeshComponents, Mesh);
}

void BFW::ECS::Entity::RemoveCameraComponent()
{
	bool _Removed = !CurrentScene || !(CameraComponent*)(Camera) || EntityRemoveComponent<CameraComponent>(CurrentScene->CameraComponents, Camera);
}

void BFW::ECS::Entity::RemoveLightComponent()
{
	bool _Removed = !CurrentScene || !(LightComponent*)(Light) || EntityRemoveComponent<LightComponent>(CurrentScene->LightComponents, Light);
}

void BFW::ECS::Entity::RemoveScriptComponent()
{
	bool _Removed = !CurrentScene || !(ScriptComponent*)(Script) || EntityRemoveComponent<ScriptComponent>(CurrentScene->ScriptComponents, Script);
}

const BFW::Assets::Json BFW::ECS::Entity::Serialize() const
{
	Assets::Json _Result;

	_Result.SetObject();

	Assets::JsonObjectData& _ObjectData = _Result.GetObjectData();

	bool _Error = false;

	_ObjectData.Tags.PushBack("GUID");
	_ObjectData.Object.PushBack(Assets::Json()).SetString(BFW_MACHINE_TO_UTF8(GUID, &_Error));

	if (_Error)
	{
		return Assets::Json();
	}

	_ObjectData.Tags.PushBack("Name");
	_ObjectData.Object.PushBack(Assets::Json()).SetString(BFW_MACHINE_TO_UTF8(Name, &_Error));

	if (_Error)
	{
		return Assets::Json();
	}

	_ObjectData.Tags.PushBack("Prefab");
	_ObjectData.Object.PushBack(Assets::Json()).SetString(BFW_MACHINE_TO_UTF8(Prefab, &_Error));

	if (_Error)
	{
		return Assets::Json();
	}

	_ObjectData.Tags.PushBack("PrefabJson");
	_ObjectData.Object.PushBack(PrefabJson);

	_ObjectData.Tags.PushBack("TagsList");
	_ObjectData.Object.PushBack(Assets::Json()).SetArray();
	Vector<Assets::Json>& _TagsList = _ObjectData.Object[_ObjectData.Object.GetSize() - 1].GetArray();

	for (size_t _Index = 0; _Index < TagsList.GetSize(); _Index++)
	{
		_TagsList.PushBack(Assets::Json()).SetString(BFW_MACHINE_TO_UTF8(TagsList[_Index], &_Error));

		if (_Error)
		{
			return Assets::Json();
		}
	}

	_ObjectData.Tags.PushBack("Transform");
	if (_ObjectData.Object.PushBack(Transform.Serialize()).GetType() == Assets::_NullJsonType)
	{
		return Assets::Json();
	}

	if ((const SpriteComponent*)(Sprite))
	{
		_ObjectData.Tags.PushBack("Sprite");
		if (_ObjectData.Object.PushBack(Sprite->Serialize()).GetType() == Assets::_NullJsonType)
		{
			return Assets::Json();
		}
	}

	if ((const MeshComponent*)(Mesh))
	{
		_ObjectData.Tags.PushBack("Mesh");
		if (_ObjectData.Object.PushBack(Mesh->Serialize()).GetType() == Assets::_NullJsonType)
		{
			return Assets::Json();
		}
	}

	if ((const CameraComponent*)(Camera))
	{
		_ObjectData.Tags.PushBack("Camera");
		if (_ObjectData.Object.PushBack(Camera->Serialize()).GetType() == Assets::_NullJsonType)
		{
			return Assets::Json();
		}
	}

	if ((const LightComponent*)(Light))
	{
		_ObjectData.Tags.PushBack("Light");
		if (_ObjectData.Object.PushBack(Light->Serialize()).GetType() == Assets::_NullJsonType)
		{
			return Assets::Json();
		}
	}

	if ((const ScriptComponent*)(Script))
	{
		_ObjectData.Tags.PushBack("Script");
		if (_ObjectData.Object.PushBack(Script->Serialize()).GetType() == Assets::_NullJsonType)
		{
			return Assets::Json();
		}
	}

	_ObjectData.Tags.PushBack("Children");
	_ObjectData.Object.PushBack(Assets::Json()).SetArray();
	Vector<Assets::Json>& _Children = _ObjectData.Object[_ObjectData.Object.GetSize() - 1].GetArray();

	for (size_t _Index = 0; _Index < Children.GetSize(); _Index++)
	{
		if (_Children.PushBack(Children[_Index].Serialize()).GetType() == Assets::_NullJsonType)
		{
			return Assets::Json();
		}
	}

	return _Result;
}

const bool BFW::ECS::Entity::HasTag(const BFW_STRING_VIEW_TYPE& _Tag) const
{
	return Tags.GetData(BFW_STRING_TYPE(_Tag).c_str()) != nullptr;
}

BFW::ECS::Scene* BFW::ECS::Entity::GetCurrentScene()
{
	return CurrentScene;
}

const BFW::ECS::Scene* BFW::ECS::Entity::GetCurrentScene() const
{
	return CurrentScene;
}

const BFW_STRING_TYPE& BFW::ECS::Entity::GetGUID() const
{
	return GUID;
}

const BFW_STRING_TYPE& BFW::ECS::Entity::GetName() const
{
	return Name;
}

const BFW_STRING_TYPE& BFW::ECS::Entity::GetPrefab() const
{
	return Prefab;
}

const BFW::Vector<BFW_STRING_TYPE>& BFW::ECS::Entity::GetTagsList() const
{
	return TagsList;
}

BFW::ECS::Entity* BFW::ECS::Entity::GetParent()
{
	return (Entity*)(Parent);
}

const BFW::ECS::Entity* BFW::ECS::Entity::GetParent() const
{
	return (const Entity*)(Parent);
}

const size_t BFW::ECS::Entity::GetChildrenSize() const
{
	return Children.GetSize();
}

BFW::ECS::Entity& BFW::ECS::Entity::GetChild(const size_t _Index)
{
	return Children[_Index];
}

const BFW::ECS::Entity& BFW::ECS::Entity::GetChild(const size_t _Index) const
{
	return Children[_Index];
}

BFW::SafePointer<BFW::ECS::SpriteComponent> BFW::ECS::Entity::GetSprite()
{
	return Sprite;
}

const BFW::SafePointer<BFW::ECS::SpriteComponent> BFW::ECS::Entity::GetSprite() const
{
	return Sprite;
}

BFW::SafePointer<BFW::ECS::MeshComponent> BFW::ECS::Entity::GetMesh()
{
	return Mesh;
}

const BFW::SafePointer<BFW::ECS::MeshComponent> BFW::ECS::Entity::GetMesh() const
{
	return Mesh;
}

BFW::SafePointer<BFW::ECS::CameraComponent> BFW::ECS::Entity::GetCamera()
{
	return Camera;
}

const BFW::SafePointer<BFW::ECS::CameraComponent> BFW::ECS::Entity::GetCamera() const
{
	return Camera;
}

BFW::SafePointer<BFW::ECS::LightComponent> BFW::ECS::Entity::GetLight()
{
	return Light;
}

const BFW::SafePointer<BFW::ECS::LightComponent> BFW::ECS::Entity::GetLight() const
{
	return Light;
}

BFW::SafePointer<BFW::ECS::ScriptComponent> BFW::ECS::Entity::GetScript()
{
	return Script;
}

const BFW::SafePointer<BFW::ECS::ScriptComponent> BFW::ECS::Entity::GetScript() const
{
	return Script;
}

BFW::ECS::Entity& BFW::ECS::Entity::operator= (const Entity& _Other)
{
	if (this == &_Other)
	{
		return *this;
	}

	RemoveSpriteComponent();
	RemoveMeshComponent();
	RemoveCameraComponent();
	RemoveLightComponent();
	RemoveScriptComponent();
	GUID::ReleaseString(GUID);

	Transform = _Other.Transform;
	CurrentScene = _Other.CurrentScene;
	GUID = GUID::GetString();
	Name = _Other.Name;
	Prefab = _Other.Prefab;
	PrefabJson = _Other.PrefabJson;
	TagsList = _Other.TagsList;
	Tags = _Other.Tags;
	Parent = nullptr;
	Children = _Other.Children;

	for (size_t _Index = 0; _Index < Children.GetSize(); _Index++)
	{
		Children[_Index].Parent = this;
	}

	if (!CurrentScene)
	{
		return *this;
	}

	if ((const SpriteComponent*)(_Other.Sprite))
	{
		AddSpriteComponent(*_Other.Sprite);
	}

	if ((const MeshComponent*)(_Other.Mesh))
	{
		AddMeshComponent(*_Other.Mesh);
	}

	if ((const CameraComponent*)(_Other.Camera))
	{
		AddCameraComponent(*_Other.Camera);
	}

	if ((const LightComponent*)(_Other.Light))
	{
		AddLightComponent(*_Other.Light);
	}

	if ((const ScriptComponent*)(_Other.Script))
	{
		AddScriptComponent(*_Other.Script);
	}

	return *this;
}

BFW::ECS::Entity& BFW::ECS::Entity::operator= (Entity&& _Other) noexcept
{
	if (this == &_Other)
	{
		return *this;
	}

	RemoveSpriteComponent();
	RemoveMeshComponent();
	RemoveCameraComponent();
	RemoveLightComponent();
	RemoveScriptComponent();
	GUID::ReleaseString(GUID);

	SafePointer<Entity>::MoveAll(this, &_Other);

	Transform = (TransformComponent&&)(_Other.Transform);
	CurrentScene = _Other.CurrentScene;
	GUID = _Other.GUID;
	Name = _Other.Name;
	Prefab = _Other.Prefab;
	PrefabJson = (Assets::Json&&)(_Other.PrefabJson);
	TagsList = (Vector<BFW_STRING_TYPE>&&)(_Other.TagsList);
	Tags = (Trie<bool>&&)(_Other.Tags);
	Parent = (SafePointer<Entity>&&)(_Other.Parent);
	Children = (Vector<Entity>&&)(_Other.Children);
	Sprite = (SafePointer<SpriteComponent>&&)(_Other.Sprite);
	Mesh = (SafePointer<MeshComponent>&&)(_Other.Mesh);
	Camera = (SafePointer<CameraComponent>&&)(_Other.Camera);
	Light = (SafePointer<LightComponent>&&)(_Other.Light);
	Script = (SafePointer<ScriptComponent>&&)(_Other.Script);

	_Other.CurrentScene = nullptr;
	_Other.GUID = GUID::GetString();
	_Other.Name = BFW_STRING_PREFIX("Name");
	_Other.Prefab = BFW_STRING_PREFIX("");

	return *this;
}

const bool BFW::ECS::Entity::ApplyDiff(const Assets::Json& _OldJson, const Assets::Json& _NewJson)
{
	Entity _Old;

	_Old.SetCurrentScene(CurrentScene);

	if (!_Old.Deserialize(_OldJson))
	{
		return false;
	}

	Entity _New;

	_New.SetCurrentScene(CurrentScene);

	if (!_New.Deserialize(_NewJson))
	{
		return false;
	}

	if (Name == _Old.Name)
	{
		Name = _New.Name;
	}

	for (size_t _Index = 0; _Index < TagsList.GetSize(); _Index++)
	{
		if (_Old.HasTag(TagsList[_Index]) && !_New.HasTag(TagsList[_Index]))
		{
			RemoveTag(TagsList[_Index]);
			_Index--;
		}
	}

	for (size_t _Index = 0; _Index < _New.TagsList.GetSize(); _Index++)
	{
		if (!HasTag(_New.TagsList[_Index]) && !_Old.HasTag(_New.TagsList[_Index]))
		{
			AddTag(_New.TagsList[_Index]);
		}
	}

	if (Transform.Position == _Old.Transform.Position)
	{
		Transform.Position = _New.Transform.Position;
	}

	if (Transform.Rotation == _Old.Transform.Rotation)
	{
		Transform.Rotation = _New.Transform.Rotation;
	}

	if (Transform.ScaleByX == _Old.Transform.ScaleByX)
	{
		Transform.ScaleByX = _New.Transform.ScaleByX;
	}

	if (Transform.ScaleByY == _Old.Transform.ScaleByY)
	{
		Transform.ScaleByY = _New.Transform.ScaleByY;
	}

	if (Transform.ScaleByZ == _Old.Transform.ScaleByZ)
	{
		Transform.ScaleByZ = _New.Transform.ScaleByZ;
	}

	if (Transform.FlipAxis == _Old.Transform.FlipAxis)
	{
		Transform.FlipAxis = _New.Transform.FlipAxis;
	}

	if (!(SpriteComponent*)(Sprite) && !(SpriteComponent*)(_Old.Sprite) && (SpriteComponent*)(_New.Sprite))
	{
		AddSpriteComponent(*_New.Sprite);
	}

	if ((SpriteComponent*)(Sprite) && (SpriteComponent*)(_Old.Sprite) && !(SpriteComponent*)(_New.Sprite))
	{
		if (Sprite->GetTextureAtlasName() == _Old.Sprite->GetTextureAtlasName() && Sprite->GetSpriteName() == _Old.Sprite->GetSpriteName() && Sprite->GetSettings() == _Old.Sprite->GetSettings() && Sprite->GetShaderProgramName() == _Old.Sprite->GetShaderProgramName())
		{
			RemoveSpriteComponent();
		}
	}

	if ((SpriteComponent*)(Sprite) && (SpriteComponent*)(_Old.Sprite) && (SpriteComponent*)(_New.Sprite))
	{
		if (Sprite->GetTextureAtlasName() == _Old.Sprite->GetTextureAtlasName() && Sprite->GetSpriteName() == _Old.Sprite->GetSpriteName())
		{
			Sprite->SetSprite(_New.Sprite->GetTextureAtlasName(), SharedPointer<Assets::TextureAtlas>(), _New.Sprite->GetSpriteName(), SharedPointer<Assets::BitMap>(), SharedPointer<Assets::Hdr>());
		}

		if (Sprite->GetSettings() == _Old.Sprite->GetSettings())
		{
			Sprite->SetSettings(_New.Sprite->GetSettings());
		}

		if (Sprite->GetShaderProgramName() == _Old.Sprite->GetShaderProgramName())
		{
			Sprite->SetShaderProgram(_New.Sprite->GetShaderProgramName(), SharedPointer<Assets::ShaderProgram>());
		}
	}

	if (!(MeshComponent*)(Mesh) && !(MeshComponent*)(_Old.Mesh) && (MeshComponent*)(_New.Mesh))
	{
		AddMeshComponent(*_New.Mesh);
	}

	if ((MeshComponent*)(Mesh) && (MeshComponent*)(_Old.Mesh) && !(MeshComponent*)(_New.Mesh))
	{
		if (Mesh->GetWaveFrontObjName() == _Old.Mesh->GetWaveFrontObjName() && Mesh->GetMeshName() == _Old.Mesh->GetMeshName() && Mesh->GetSettings() == _Old.Mesh->GetSettings() && Mesh->GetMaterialLibName() == _Old.Mesh->GetMaterialLibName() && Mesh->GetMaterialName() == _Old.Mesh->GetMaterialName() && Mesh->GetShaderProgramName() == _Old.Mesh->GetShaderProgramName())
		{
			RemoveMeshComponent();
		}
	}

	if ((MeshComponent*)(Mesh) && (MeshComponent*)(_Old.Mesh) && (MeshComponent*)(_New.Mesh))
	{
		if (Mesh->GetWaveFrontObjName() == _Old.Mesh->GetWaveFrontObjName() && Mesh->GetMeshName() == _Old.Mesh->GetMeshName())
		{
			Mesh->SetMesh(_New.Mesh->GetWaveFrontObjName(), SharedPointer<Assets::WaveFrontObj>(), _New.Mesh->GetMeshName());
		}

		if (Mesh->GetSettings() == _Old.Mesh->GetSettings())
		{
			Mesh->SetSettings(_New.Mesh->GetSettings());
		}

		if (Mesh->GetMaterialLibName() == _Old.Mesh->GetMaterialLibName() && Mesh->GetMaterialName() == _Old.Mesh->GetMaterialName())
		{
			Mesh->SetMaterial(_New.Mesh->GetMaterialLibName(), SharedPointer<Assets::MaterialLib>(), _New.Mesh->GetMaterialName(), Assets::MaterialStorage());
		}

		if (Mesh->GetShaderProgramName() == _Old.Mesh->GetShaderProgramName())
		{
			Mesh->SetShaderProgram(_New.Mesh->GetShaderProgramName(), SharedPointer<Assets::ShaderProgram>());
		}
	}

	if (!(CameraComponent*)(Camera) && !(CameraComponent*)(_Old.Camera) && (CameraComponent*)(_New.Camera))
	{
		AddCameraComponent(*_New.Camera);
	}

	if ((CameraComponent*)(Camera) && (CameraComponent*)(_Old.Camera) && !(CameraComponent*)(_New.Camera))
	{
		if (Camera->Position == _Old.Camera->Position && Camera->Rotation == _Old.Camera->Rotation && Camera->FieldOfView == _Old.Camera->FieldOfView && Camera->NearPlane == _Old.Camera->NearPlane && Camera->FarPlane == _Old.Camera->FarPlane && Camera->Perspective == _Old.Camera->Perspective && Camera->XRatioFOV == _Old.Camera->XRatioFOV)
		{
			RemoveCameraComponent();
		}
	}

	if ((CameraComponent*)(Camera) && (CameraComponent*)(_Old.Camera) && (CameraComponent*)(_New.Camera))
	{
		if (Camera->Position == _Old.Camera->Position)
		{
			Camera->Position = _New.Camera->Position;
		}

		if (Camera->Rotation == _Old.Camera->Rotation)
		{
			Camera->Rotation = _New.Camera->Rotation;
		}

		if (Camera->FieldOfView == _Old.Camera->FieldOfView)
		{
			Camera->FieldOfView = _New.Camera->FieldOfView;
		}

		if (Camera->NearPlane == _Old.Camera->NearPlane)
		{
			Camera->NearPlane = _New.Camera->NearPlane;
		}

		if (Camera->FarPlane == _Old.Camera->FarPlane)
		{
			Camera->FarPlane = _New.Camera->FarPlane;
		}

		if (Camera->Perspective == _Old.Camera->Perspective)
		{
			Camera->Perspective = _New.Camera->Perspective;
		}

		if (Camera->XRatioFOV == _Old.Camera->XRatioFOV)
		{
			Camera->XRatioFOV = _New.Camera->XRatioFOV;
		}
	}

	if (!(LightComponent*)(Light) && !(LightComponent*)(_Old.Light) && (LightComponent*)(_New.Light))
	{
		AddLightComponent(*_New.Light);
	}

	if ((LightComponent*)(Light) && (LightComponent*)(_Old.Light) && !(LightComponent*)(_New.Light))
	{
		if (Light->Color == _Old.Light->Color && Light->Intensity == _Old.Light->Intensity && Light->Direction == _Old.Light->Direction && Light->ThetaCone == _Old.Light->ThetaCone && Light->ThetaFade == _Old.Light->ThetaFade && Light->Radius == _Old.Light->Radius && Light->CastShadows == _Old.Light->CastShadows && Light->GetType() == _Old.Light->GetType())
		{
			RemoveLightComponent();
		}
	}

	if ((LightComponent*)(Light) && (LightComponent*)(_Old.Light) && (LightComponent*)(_New.Light))
	{
		if (Light->Color == _Old.Light->Color)
		{
			Light->Color = _New.Light->Color;
		}

		if (Light->Intensity == _Old.Light->Intensity)
		{
			Light->Intensity = _New.Light->Intensity;
		}

		if (Light->Direction == _Old.Light->Direction)
		{
			Light->Direction = _New.Light->Direction;
		}

		if (Light->ThetaCone == _Old.Light->ThetaCone)
		{
			Light->ThetaCone = _New.Light->ThetaCone;
		}

		if (Light->ThetaFade == _Old.Light->ThetaFade)
		{
			Light->ThetaFade = _New.Light->ThetaFade;
		}

		if (Light->Radius == _Old.Light->Radius)
		{
			Light->Radius = _New.Light->Radius;
		}

		if (Light->CastShadows == _Old.Light->CastShadows)
		{
			Light->CastShadows = _New.Light->CastShadows;
		}

		if (Light->GetType() == _Old.Light->GetType())
		{
			Light->SetType(_New.Light->GetType());
		}
	}

	if (!(ScriptComponent*)(Script) && !(ScriptComponent*)(_Old.Script) && (ScriptComponent*)(_New.Script))
	{
		AddScriptComponent(*_New.Script);
	}

	if ((ScriptComponent*)(Script) && (ScriptComponent*)(_Old.Script) && !(ScriptComponent*)(_New.Script))
	{
		if (Script->GetScriptLibName() == _Old.Script->GetScriptLibName() && Script->GetNameSpace() == _Old.Script->GetNameSpace() && JsonTheSame(Script->GetSerializedData(), _Old.Script->GetSerializedData()))
		{
			RemoveScriptComponent();
		}
	}

	if ((ScriptComponent*)(Script) && (ScriptComponent*)(_Old.Script) && (ScriptComponent*)(_New.Script))
	{
		if (Script->GetScriptLibName() == _Old.Script->GetScriptLibName() && Script->GetNameSpace() == _Old.Script->GetNameSpace() && JsonTheSame(Script->GetSerializedData(), _Old.Script->GetSerializedData()))
		{
			Script->SetScript(_New.Script->GetScriptLibName(), SharedPointer<Assets::ScriptLib>(), _New.Script->GetNameSpace());
			Script->GetSerializedData() = _New.Script->GetSerializedData();
		}
	}

	Vector<BFW_STRING_TYPE> _UniqueNamesList;
	Trie<bool> _UniqueNames;

	for (size_t _Index = 0; _Index < Children.GetSize(); _Index++)
	{
		if (!_UniqueNames.GetData(Children[_Index].Name.c_str()))
		{
			_UniqueNamesList.PushBack(Children[_Index].Name);
			_UniqueNames.Push(Children[_Index].Name.c_str(), true);
		}
	}

	for (size_t _Index = 0; _Index < _Old.Children.GetSize(); _Index++)
	{
		if (!_UniqueNames.GetData(_Old.Children[_Index].Name.c_str()))
		{
			_UniqueNamesList.PushBack(_Old.Children[_Index].Name);
			_UniqueNames.Push(_Old.Children[_Index].Name.c_str(), true);
		}
	}

	for (size_t _Index = 0; _Index < _New.Children.GetSize(); _Index++)
	{
		if (!_UniqueNames.GetData(_New.Children[_Index].Name.c_str()))
		{
			_UniqueNamesList.PushBack(_New.Children[_Index].Name);
			_UniqueNames.Push(_New.Children[_Index].Name.c_str(), true);
		}
	}

	const bool (*_Find)(const Vector<Entity>& _Vector, const BFW_STRING_VIEW_TYPE& _Name, size_t& _CurrentIndex) =
		[](const Vector<Entity>& _Vector, const BFW_STRING_VIEW_TYPE& _Name, size_t& _CurrentIndex) -> const bool
		{
			for (size_t _Index = _CurrentIndex; _Index < _Vector.GetSize(); _Index++)
			{
				if (_Vector[_Index].GetName() == _Name)
				{
					_CurrentIndex = _Index;
					return true;
				}
			}

			return false;
		};

	Heap<size_t, size_t> _Pushes;
	Heap<size_t, size_t, [](const size_t _Parent, const size_t _Child) -> const bool { return _Parent >= _Child; }> _Erases;

	for (size_t _IndexUniqueName = 0; _IndexUniqueName < _UniqueNamesList.GetSize(); _IndexUniqueName++)
	{
		size_t _IndexEnt = 0;
		size_t _IndexOld = 0;
		size_t _IndexNew = 0;

		bool _FoundEnt = _Find(Children, _UniqueNamesList[_IndexUniqueName], _IndexEnt);
		bool _FoundOld = _Find(_Old.Children, _UniqueNamesList[_IndexUniqueName], _IndexOld);
		bool _FoundNew = _Find(_New.Children, _UniqueNamesList[_IndexUniqueName], _IndexNew);

		while (_FoundEnt || _FoundOld || _FoundNew)
		{
			if (_FoundEnt && _FoundOld && _FoundNew)
			{
				if (!Children[_IndexEnt].ApplyDiff(_Old.Children[_IndexOld].Serialize(), _New.Children[_IndexNew].Serialize()))
				{
					return false;
				}

				Children[_IndexEnt].PrefabJson = _New.Children[_IndexNew].Serialize();
			}

			if (!_FoundEnt && !_FoundOld && _FoundNew)
			{
				_Pushes.Push(_IndexNew, _IndexNew);
			}

			if (_FoundEnt && _FoundOld && !_FoundNew && JsonTheSame(Children[_IndexEnt].Serialize(), _Old.Children[_IndexOld].Serialize(), true))
			{
				_Erases.Push(_IndexEnt, _IndexEnt);
			}

			if (_FoundEnt)
			{
				_IndexEnt++;
			}

			if (_FoundOld)
			{
				_IndexOld++;
			}

			if (_FoundNew)
			{
				_IndexNew++;
			}

			_FoundEnt = _Find(Children, _UniqueNamesList[_IndexUniqueName], _IndexEnt);
			_FoundOld = _Find(_Old.Children, _UniqueNamesList[_IndexUniqueName], _IndexOld);
			_FoundNew = _Find(_New.Children, _UniqueNamesList[_IndexUniqueName], _IndexNew);
		}
	}

	while (_Erases.GetSize())
	{
		Children.Erase(_Erases.Pop());
	}

	while (_Pushes.GetSize())
	{
		PushChild(_New.Children[_Pushes.Pop()]);
	}

	return true;
}



BFW::ECS::Scene::Scene() : GUID(GUID::GetString()), Name(BFW_STRING_PREFIX("Name")), LoadingScreen(false), RendererSettings(), Entities(), SpriteComponents(), MeshComponents(), CameraComponents(), LightComponents(), ScriptComponents(), SpawnQueue(), DespawnQueue(), ActiveCamera(nullptr), SimulationSpeed(1.0f), QueuedScene(BFW_STRING_PREFIX(""))
{

}

BFW::ECS::Scene::Scene(const Scene& _Other) : GUID(GUID::GetString()), Name(_Other.Name), LoadingScreen(_Other.LoadingScreen), RendererSettings(_Other.RendererSettings), Entities(_Other.Entities), SpriteComponents(), MeshComponents(), CameraComponents(), LightComponents(), ScriptComponents(), SpawnQueue(_Other.SpawnQueue), DespawnQueue(), ActiveCamera(nullptr), SimulationSpeed(_Other.SimulationSpeed), QueuedScene(_Other.QueuedScene)
{
	for (size_t _Index = 0; _Index < Entities.GetSize(); _Index++)
	{
		Entities[_Index].SetCurrentScene(this);
	}

	for (size_t _Index = 0; _Index < SpawnQueue.GetSize(); _Index++)
	{
		SpawnQueue[_Index].SetCurrentScene(this);
	}

	Vector<Entity*> _Queue;
	Vector<const Entity*> _OldQueue;

	for (size_t _Index = 0; _Index < Entities.GetSize(); _Index++)
	{
		_Queue.PushBack(&Entities[_Index]);
		_OldQueue.PushBack(&_Other.Entities[_Index]);

		while (_Queue.GetSize())
		{
			Entity* _Current = _Queue[_Queue.GetSize() - 1];
			_Queue.Erase(_Queue.GetSize() - 1);

			const Entity* _OldCurrent = _OldQueue[_OldQueue.GetSize() - 1];
			_OldQueue.Erase(_OldQueue.GetSize() - 1);

			for (size_t _SpawnIndex = 0; _SpawnIndex < _Other.SpawnQueue.GetSize(); _SpawnIndex++)
			{
				if (_OldCurrent == _Other.SpawnQueue[_SpawnIndex].GetParent())
				{
					SpawnQueue[_SpawnIndex].SetParent(_Current);
				}
			}

			for (size_t _DespawnIndex = 0; _DespawnIndex < _Other.DespawnQueue.GetSize(); _DespawnIndex++)
			{
				if (_OldCurrent == (const Entity*)(_Other.DespawnQueue[_DespawnIndex]))
				{
					DespawnQueue.PushBack(_Current);
					break;
				}
			}

			if ((const CameraComponent*)(_Other.ActiveCamera) != nullptr && (const CameraComponent*)(_Other.ActiveCamera) == (const CameraComponent*)(_OldCurrent->GetCamera()))
			{
				ActiveCamera = _Current->GetCamera();
			}

			for (size_t _Child = 0; _Child < _Current->GetChildrenSize(); _Child++)
			{
				_Queue.PushBack(&_Current->GetChild(_Child));
				_OldQueue.PushBack(&_OldCurrent->GetChild(_Child));
			}
		}
	}
}

BFW::ECS::Scene::Scene(Scene&& _Other) noexcept : GUID(_Other.GUID), Name(_Other.Name), LoadingScreen(_Other.LoadingScreen), RendererSettings((Renderer::Settings&&)(_Other.RendererSettings)), Entities((Vector<Entity>&&)(_Other.Entities)), SpriteComponents(), MeshComponents(), CameraComponents(), LightComponents(), ScriptComponents(), SpawnQueue((Vector<Entity>&&)(_Other.SpawnQueue)), DespawnQueue((Vector<SafePointer<Entity>>&&)(_Other.DespawnQueue)), ActiveCamera((SafePointer<CameraComponent>)(_Other.ActiveCamera)), SimulationSpeed(_Other.SimulationSpeed), QueuedScene(_Other.QueuedScene)
{
	for (size_t _Index = 0; _Index < Entities.GetSize(); _Index++)
	{
		Entities[_Index].SetCurrentScene(this);
	}

	for (size_t _Index = 0; _Index < SpawnQueue.GetSize(); _Index++)
	{
		SpawnQueue[_Index].SetCurrentScene(this);
	}

	_Other.GUID = GUID::GetString();
	_Other.Name = BFW_STRING_PREFIX("Name");
	_Other.LoadingScreen = false;
	_Other.SimulationSpeed = 1.0f;
	_Other.QueuedScene = BFW_STRING_PREFIX("");
}

BFW::ECS::Scene::~Scene()
{
	Clear();
	GUID::ReleaseString(GUID);
}

const bool BFW::ECS::Scene::Deserialize(const Assets::Json& _Json)
{
	*this = Scene();

	if (_Json.GetType() != Assets::_ArrayJsonType || !_Json.GetArray().GetSize() || _Json.GetArray()[0].GetType() != Assets::_ObjectJsonType)
	{
		return false;
	}

	const Assets::JsonObjectData& _SceneData = _Json.GetArray()[0].GetObjectData();

	if (_SceneData.Tags.GetSize() != _SceneData.Object.GetSize())
	{
		return false;
	}

	for (size_t _Index = 0; _Index < _SceneData.Tags.GetSize(); _Index++)
	{
		if (_SceneData.Tags[_Index] == "GUID")
		{
			if (_SceneData.Object[_Index].GetType() != Assets::_StringJsonType)
			{
				*this = Scene();
				return false;
			}

			bool _Error = false;

			GUID::ReleaseString(GUID);
			GUID = BFW_UTF8_TO_MACHINE(_SceneData.Object[_Index].GetString(), &_Error);

			if (_Error || !GUID.size())
			{
				*this = Scene();
				return false;
			}

			uint64_t _GUID = 0;
			BFW_STRING_STREAM_TYPE _Stream(GUID);
			_Stream.imbue(std::locale::classic());

			if (!(_Stream >> _GUID) || !_Stream.eof())
			{
				*this = Scene();
				return false;
			}

			if (GUID::Reserve(_GUID))
			{
				continue;
			}

			BFW_STRING_TYPE _NewGUID = GUID::GetString();

			GUID = _NewGUID;

			continue;
		}

		if (_SceneData.Tags[_Index] == "Name")
		{
			if (_SceneData.Object[_Index].GetType() != Assets::_StringJsonType)
			{
				*this = Scene();
				return false;
			}

			bool _Error = false;

			Name = BFW_UTF8_TO_MACHINE(_SceneData.Object[_Index].GetString(), &_Error);

			if (_Error || !Name.size())
			{
				*this = Scene();
				return false;
			}

			continue;
		}

		if (_SceneData.Tags[_Index] == "LoadingScreen")
		{
			if (_SceneData.Object[_Index].GetType() != Assets::_BoolJsonType)
			{
				*this = Scene();
				return false;
			}

			LoadingScreen = _SceneData.Object[_Index].GetBool();

			continue;
		}

		if (_SceneData.Tags[_Index] == "RendererSettings")
		{
			if (RendererSettings.Deserialize(_SceneData.Object[_Index]))
			{
				*this = Scene();
				return false;
			}

			continue;
		}

		*this = Scene();
		return false;
	}

	const Vector<Assets::Json>& _Entities = _Json.GetArray();

	for (size_t _Index = 1; _Index < _Entities.GetSize(); _Index++)
	{
		Entity& _Entity = Entities.EmplaceBack(Entity());
		_Entity.SetCurrentScene(this);

		if (!_Entity.Deserialize(_Entities[_Index]))
		{
			*this = Scene();
			return false;
		}
	}

	return true;
}

const bool BFW::ECS::Scene::Setup(RunTime::Application& _Application, RunTime::Menu& _Menu, Assets::Manager& _Manager, const bool _InEditor, Graphics::Context& _Context, std::mutex* _ContextMutex)
{
	Vector<Entity*> _Queue;

	for (size_t _Index = 0; _Index < Entities.GetSize(); _Index++)
	{
		_Queue.PushBack(&Entities[_Index]);

		while (_Queue.GetSize())
		{
			Entity* _Current = _Queue[_Queue.GetSize() - 1];
			_Queue.Erase(_Queue.GetSize() - 1);

			if ((SpriteComponent*)(_Current->GetSprite()) != nullptr && _Current->GetSprite()->GetTextureAtlasName().size() != 0)
			{
#ifdef BFW_WINDOWS_PLATFORM

				size_t _Id = 0;
				BFW_STRING_STREAM_TYPE _Stream(_Current->GetSprite()->GetTextureAtlasName());
				_Stream.imbue(std::locale::classic());

				if ((_Stream >> _Id) && _Stream.eof())
				{
					_Manager.QueueResourceTextureAtlas(_Id);
				}
				else
				{
					_Manager.QueueTextureAtlas(_Current->GetSprite()->GetTextureAtlasName().c_str());
				}

#endif

#if defined BFW_LINUX_PLATFORM || defined BFW_ESP32_PLATFORM

				_Manager.QueueTextureAtlas(_Current->GetSprite()->GetTextureAtlasName().c_str());

#endif
			}

			if ((SpriteComponent*)(_Current->GetSprite()) != nullptr && _Current->GetSprite()->GetShaderProgramName().size() != 0)
			{
#ifdef BFW_WINDOWS_PLATFORM

				size_t _Id = 0;
				BFW_STRING_STREAM_TYPE _Stream(_Current->GetSprite()->GetShaderProgramName());
				_Stream.imbue(std::locale::classic());

				if ((_Stream >> _Id) && _Stream.eof())
				{
					_Manager.QueueResourceShaderProgram(_Id);
				}
				else
				{
					_Manager.QueueShaderProgram(_Current->GetSprite()->GetShaderProgramName().c_str());
				}

#endif

#if defined BFW_LINUX_PLATFORM || defined BFW_ESP32_PLATFORM

				_Manager.QueueShaderProgram(_Current->GetSprite()->GetShaderProgramName().c_str());

#endif
			}

			if ((MeshComponent*)(_Current->GetMesh()) != nullptr && _Current->GetMesh()->GetWaveFrontObjName().size() != 0)
			{
#ifdef BFW_WINDOWS_PLATFORM

				size_t _Id = 0;
				BFW_STRING_STREAM_TYPE _Stream(_Current->GetMesh()->GetWaveFrontObjName());
				_Stream.imbue(std::locale::classic());

				if ((_Stream >> _Id) && _Stream.eof())
				{
					_Manager.QueueResourceWaveFrontObj(_Id);
				}
				else
				{
					_Manager.QueueWaveFrontObj(_Current->GetMesh()->GetWaveFrontObjName().c_str());
				}

#endif

#if defined BFW_LINUX_PLATFORM || defined BFW_ESP32_PLATFORM

				_Manager.QueueWaveFrontObj(_Current->GetMesh()->GetWaveFrontObjName().c_str());

#endif
			}

			if ((MeshComponent*)(_Current->GetMesh()) != nullptr && _Current->GetMesh()->GetMaterialLibName().size() != 0)
			{
#ifdef BFW_WINDOWS_PLATFORM

				size_t _Id = 0;
				BFW_STRING_STREAM_TYPE _Stream(_Current->GetMesh()->GetMaterialLibName());
				_Stream.imbue(std::locale::classic());

				if ((_Stream >> _Id) && _Stream.eof())
				{
					_Manager.QueueResourceMaterialLib(_Id);
				}
				else
				{
					_Manager.QueueMaterialLib(_Current->GetMesh()->GetMaterialLibName().c_str());
				}

#endif

#if defined BFW_LINUX_PLATFORM || defined BFW_ESP32_PLATFORM

				_Manager.QueueMaterialLib(_Current->GetMesh()->GetMaterialLibName().c_str());

#endif
			}

			if ((MeshComponent*)(_Current->GetMesh()) != nullptr && _Current->GetMesh()->GetShaderProgramName().size() != 0)
			{
#ifdef BFW_WINDOWS_PLATFORM

				size_t _Id = 0;
				BFW_STRING_STREAM_TYPE _Stream(_Current->GetMesh()->GetShaderProgramName());
				_Stream.imbue(std::locale::classic());

				if ((_Stream >> _Id) && _Stream.eof())
				{
					_Manager.QueueResourceShaderProgram(_Id);
				}
				else
				{
					_Manager.QueueShaderProgram(_Current->GetMesh()->GetShaderProgramName().c_str());
				}

#endif

#if defined BFW_LINUX_PLATFORM || defined BFW_ESP32_PLATFORM

				_Manager.QueueShaderProgram(_Current->GetMesh()->GetShaderProgramName().c_str());

#endif
			}

			if ((ScriptComponent*)(_Current->GetScript()) != nullptr && _Current->GetScript()->GetScriptLibName().size() != 0)
			{
#ifdef BFW_WINDOWS_PLATFORM

				size_t _Id = 0;
				BFW_STRING_STREAM_TYPE _Stream(_Current->GetScript()->GetScriptLibName());
				_Stream.imbue(std::locale::classic());

				if ((_Stream >> _Id) && _Stream.eof())
				{
					_Manager.QueueResourceScriptLib(_Id);
				}
				else
				{
					_Manager.QueueScriptLib(_Current->GetScript()->GetScriptLibName().c_str());
				}

#endif

#if defined BFW_LINUX_PLATFORM || defined BFW_ESP32_PLATFORM

				_Manager.QueueScriptLib(_Current->GetScript()->GetScriptLibName().c_str());

#endif
			}

			for (size_t _Child = 0; _Child < _Current->GetChildrenSize(); _Child++)
			{
				_Queue.PushBack(&_Current->GetChild(_Current->GetChildrenSize() - 1 - _Child));
			}
		}
	}

	if (!_Manager.Flush(_Context, _ContextMutex))
	{
		for (size_t _Index = 0; _Index < Entities.GetSize(); _Index++)
		{
			_Queue.PushBack(&Entities[_Index]);

			while (_Queue.GetSize())
			{
				Entity* _Current = _Queue[_Queue.GetSize() - 1];
				_Queue.Erase(_Queue.GetSize() - 1);

				if ((SpriteComponent*)(_Current->GetSprite()) != nullptr && _Current->GetSprite()->GetTextureAtlasName().size() != 0)
				{
#ifdef BFW_WINDOWS_PLATFORM

					size_t _Id = 0;
					BFW_STRING_STREAM_TYPE _Stream(_Current->GetSprite()->GetTextureAtlasName());
					_Stream.imbue(std::locale::classic());

					if ((_Stream >> _Id) && _Stream.eof())
					{
						_Manager.ReleaseResourceTextureAtlas(_Id);
					}
					else
					{
						_Manager.ReleaseTextureAtlas(_Current->GetSprite()->GetTextureAtlasName().c_str());
					}

#endif

#if defined BFW_LINUX_PLATFORM || defined BFW_ESP32_PLATFORM

					_Manager.ReleaseTextureAtlas(_Current->GetSprite()->GetTextureAtlasName().c_str());

#endif
				}

				if ((SpriteComponent*)(_Current->GetSprite()) != nullptr && _Current->GetSprite()->GetShaderProgramName().size() != 0)
				{
#ifdef BFW_WINDOWS_PLATFORM

					size_t _Id = 0;
					BFW_STRING_STREAM_TYPE _Stream(_Current->GetSprite()->GetShaderProgramName());
					_Stream.imbue(std::locale::classic());

					if ((_Stream >> _Id) && _Stream.eof())
					{
						_Manager.ReleaseResourceShaderProgram(_Id);
					}
					else
					{
						_Manager.ReleaseShaderProgram(_Current->GetSprite()->GetShaderProgramName().c_str());
					}

#endif

#if defined BFW_LINUX_PLATFORM || defined BFW_ESP32_PLATFORM

					_Manager.ReleaseShaderProgram(_Current->GetSprite()->GetShaderProgramName().c_str());

#endif
				}

				if ((MeshComponent*)(_Current->GetMesh()) != nullptr && _Current->GetMesh()->GetWaveFrontObjName().size() != 0)
				{
#ifdef BFW_WINDOWS_PLATFORM

					size_t _Id = 0;
					BFW_STRING_STREAM_TYPE _Stream(_Current->GetMesh()->GetWaveFrontObjName());
					_Stream.imbue(std::locale::classic());

					if ((_Stream >> _Id) && _Stream.eof())
					{
						_Manager.ReleaseResourceWaveFrontObj(_Id);
					}
					else
					{
						_Manager.ReleaseWaveFrontObj(_Current->GetMesh()->GetWaveFrontObjName().c_str());
					}

#endif

#if defined BFW_LINUX_PLATFORM || defined BFW_ESP32_PLATFORM

					_Manager.ReleaseWaveFrontObj(_Current->GetMesh()->GetWaveFrontObjName().c_str());

#endif
				}

				if ((MeshComponent*)(_Current->GetMesh()) != nullptr && _Current->GetMesh()->GetMaterialLibName().size() != 0)
				{
#ifdef BFW_WINDOWS_PLATFORM

					size_t _Id = 0;
					BFW_STRING_STREAM_TYPE _Stream(_Current->GetMesh()->GetMaterialLibName());
					_Stream.imbue(std::locale::classic());

					if ((_Stream >> _Id) && _Stream.eof())
					{
						_Manager.ReleaseResourceMaterialLib(_Id);
					}
					else
					{
						_Manager.ReleaseMaterialLib(_Current->GetMesh()->GetMaterialLibName().c_str());
					}

#endif

#if defined BFW_LINUX_PLATFORM || defined BFW_ESP32_PLATFORM

					_Manager.ReleaseMaterialLib(_Current->GetMesh()->GetMaterialLibName().c_str());

#endif
				}

				if ((MeshComponent*)(_Current->GetMesh()) != nullptr && _Current->GetMesh()->GetShaderProgramName().size() != 0)
				{
#ifdef BFW_WINDOWS_PLATFORM

					size_t _Id = 0;
					BFW_STRING_STREAM_TYPE _Stream(_Current->GetMesh()->GetShaderProgramName());
					_Stream.imbue(std::locale::classic());

					if ((_Stream >> _Id) && _Stream.eof())
					{
						_Manager.ReleaseResourceShaderProgram(_Id);
					}
					else
					{
						_Manager.ReleaseShaderProgram(_Current->GetMesh()->GetShaderProgramName().c_str());
					}

#endif

#if defined BFW_LINUX_PLATFORM || defined BFW_ESP32_PLATFORM

					_Manager.ReleaseShaderProgram(_Current->GetMesh()->GetShaderProgramName().c_str());

#endif
				}

				if ((ScriptComponent*)(_Current->GetScript()) != nullptr && _Current->GetScript()->GetScriptLibName().size() != 0)
				{
#ifdef BFW_WINDOWS_PLATFORM

					size_t _Id = 0;
					BFW_STRING_STREAM_TYPE _Stream(_Current->GetScript()->GetScriptLibName());
					_Stream.imbue(std::locale::classic());

					if ((_Stream >> _Id) && _Stream.eof())
					{
						_Manager.ReleaseResourceScriptLib(_Id);
					}
					else
					{
						_Manager.ReleaseScriptLib(_Current->GetScript()->GetScriptLibName().c_str());
					}

#endif

#if defined BFW_LINUX_PLATFORM || defined BFW_ESP32_PLATFORM

					_Manager.ReleaseScriptLib(_Current->GetScript()->GetScriptLibName().c_str());

#endif
				}

				for (size_t _Child = 0; _Child < _Current->GetChildrenSize(); _Child++)
				{
					_Queue.PushBack(&_Current->GetChild(_Current->GetChildrenSize() - 1 - _Child));
				}
			}
		}

		return false;
	}

	Vector<SafePointer<Entity>> _Order;

	for (size_t _Index = 0; _Index < Entities.GetSize(); _Index++)
	{
		_Queue.PushBack(&Entities[_Index]);

		while (_Queue.GetSize())
		{
			Entity* _Current = _Queue[_Queue.GetSize() - 1];
			_Queue.Erase(_Queue.GetSize() - 1);

			_Order.PushBack(_Current);

			if ((SpriteComponent*)(_Current->GetSprite()) != nullptr && _Current->GetSprite()->GetTextureAtlasName().size() != 0)
			{
				SharedPointer<Assets::TextureAtlas> _TextureAtlas = _Manager.GetTextureAtlas(_Current->GetSprite()->GetTextureAtlasName().c_str(), _Context, _ContextMutex);

#ifdef BFW_WINDOWS_PLATFORM

				if ((Assets::TextureAtlas*)(_TextureAtlas) == nullptr)
				{
					size_t _Id = 0;
					BFW_STRING_STREAM_TYPE _Stream(_Current->GetSprite()->GetTextureAtlasName().c_str());

					if ((_Stream >> _Id) && _Stream.eof())
					{
						_TextureAtlas = _Manager.GetResourceTextureAtlas(_Id, _Context, _ContextMutex);
					}
				}

#endif

				SharedPointer<Assets::BitMap> _TextureBitMap;
				SharedPointer<Assets::Hdr> _TextureHdr;

				if (_TextureAtlas->GetTextureIsHdr())
				{
					_TextureHdr = _Manager.GetHdr(_TextureAtlas->GetTexture().c_str(), _Context, _ContextMutex);

#ifdef BFW_WINDOWS_PLATFORM

					if ((Assets::Hdr*)(_TextureHdr) == nullptr)
					{
						size_t _Id = 0;
						BFW_STRING_STREAM_TYPE _Stream(_TextureAtlas->GetTexture().c_str());

						if ((_Stream >> _Id) && _Stream.eof())
						{
							_TextureHdr = _Manager.GetResourceHdr(_Id, _Context, _ContextMutex);
						}
					}

#endif
				}
				else
				{
					_TextureBitMap = _Manager.GetBitMap(_TextureAtlas->GetTexture().c_str(), _Context, _ContextMutex);

#ifdef BFW_WINDOWS_PLATFORM

					if ((Assets::BitMap*)(_TextureBitMap) == nullptr)
					{
						size_t _Id = 0;
						BFW_STRING_STREAM_TYPE _Stream(_TextureAtlas->GetTexture().c_str());

						if ((_Stream >> _Id) && _Stream.eof())
						{
							_TextureBitMap = _Manager.GetResourceBitMap(_Id, _Context, _ContextMutex);
						}
					}

#endif
				}

				_Current->GetSprite()->SetSprite(_Current->GetSprite()->GetTextureAtlasName(), _TextureAtlas, _Current->GetSprite()->GetSpriteName(), _TextureBitMap, _TextureHdr);
			}

			if ((SpriteComponent*)(_Current->GetSprite()) != nullptr && _Current->GetSprite()->GetShaderProgramName().size() != 0)
			{
				SharedPointer<Assets::ShaderProgram> _ShaderProgram = _Manager.GetShaderProgram(_Current->GetSprite()->GetShaderProgramName().c_str(), _Context, _ContextMutex);

#ifdef BFW_WINDOWS_PLATFORM

				if ((Assets::ShaderProgram*)(_ShaderProgram) == nullptr)
				{
					size_t _Id = 0;
					BFW_STRING_STREAM_TYPE _Stream(_Current->GetSprite()->GetShaderProgramName().c_str());

					if ((_Stream >> _Id) && _Stream.eof())
					{
						_ShaderProgram = _Manager.GetResourceShaderProgram(_Id, _Context, _ContextMutex);
					}
				}

#endif

				_Current->GetSprite()->SetShaderProgram(_Current->GetSprite()->GetShaderProgramName(), _ShaderProgram);
			}

			if ((MeshComponent*)(_Current->GetMesh()) != nullptr && _Current->GetMesh()->GetWaveFrontObjName().size() != 0)
			{
				SharedPointer<Assets::WaveFrontObj> _WaveFrontObj = _Manager.GetWaveFrontObj(_Current->GetMesh()->GetWaveFrontObjName().c_str(), _Context, _ContextMutex);

#ifdef BFW_WINDOWS_PLATFORM

				if ((Assets::WaveFrontObj*)(_WaveFrontObj) == nullptr)
				{
					size_t _Id = 0;
					BFW_STRING_STREAM_TYPE _Stream(_Current->GetMesh()->GetWaveFrontObjName().c_str());

					if ((_Stream >> _Id) && _Stream.eof())
					{
						_WaveFrontObj = _Manager.GetResourceWaveFrontObj(_Id, _Context, _ContextMutex);
					}
				}

#endif

				_Current->GetMesh()->SetMesh(_Current->GetMesh()->GetWaveFrontObjName(), _WaveFrontObj, _Current->GetMesh()->GetMeshName());
			}

			if ((MeshComponent*)(_Current->GetMesh()) != nullptr && _Current->GetMesh()->GetMaterialLibName().size() != 0)
			{
				SharedPointer<Assets::MaterialLib> _MaterialLib = _Manager.GetMaterialLib(_Current->GetMesh()->GetMaterialLibName().c_str());

#ifdef BFW_WINDOWS_PLATFORM

				if ((Assets::MaterialLib*)(_MaterialLib) == nullptr)
				{
					size_t _Id = 0;
					BFW_STRING_STREAM_TYPE _Stream(_Current->GetMesh()->GetMaterialLibName().c_str());

					if ((_Stream >> _Id) && _Stream.eof())
					{
						_MaterialLib = _Manager.GetResourceMaterialLib(_Id);
					}
				}

#endif

				Assets::Material* _Material = _MaterialLib->GetData(_Current->GetMesh()->GetMaterialName().c_str());

				_Current->GetMesh()->SetMaterial(_Current->GetMesh()->GetMaterialLibName(), _MaterialLib, _Current->GetMesh()->GetMaterialName(), Assets::MaterialStorage(_Material != nullptr ? *_Material : Assets::Material(), _Manager, _Context, _ContextMutex));
			}

			if ((MeshComponent*)(_Current->GetMesh()) != nullptr && _Current->GetMesh()->GetShaderProgramName().size() != 0)
			{
				SharedPointer<Assets::ShaderProgram> _ShaderProgram = _Manager.GetShaderProgram(_Current->GetMesh()->GetShaderProgramName().c_str(), _Context, _ContextMutex);

#ifdef BFW_WINDOWS_PLATFORM

				if ((Assets::ShaderProgram*)(_ShaderProgram) == nullptr)
				{
					size_t _Id = 0;
					BFW_STRING_STREAM_TYPE _Stream(_Current->GetMesh()->GetShaderProgramName().c_str());

					if ((_Stream >> _Id) && _Stream.eof())
					{
						_ShaderProgram = _Manager.GetResourceShaderProgram(_Id, _Context, _ContextMutex);
					}
				}

#endif

				_Current->GetMesh()->SetShaderProgram(_Current->GetMesh()->GetShaderProgramName(), _ShaderProgram);
			}

			if ((ScriptComponent*)(_Current->GetScript()) != nullptr && _Current->GetScript()->GetScriptLibName().size() != 0)
			{
				SharedPointer<Assets::ScriptLib> _ScriptLib = _Manager.GetScriptLib(_Current->GetScript()->GetScriptLibName().c_str());

#ifdef BFW_WINDOWS_PLATFORM

				if ((Assets::ScriptLib*)(_ScriptLib) == nullptr)
				{
					size_t _Id = 0;
					BFW_STRING_STREAM_TYPE _Stream(_Current->GetScript()->GetScriptLibName().c_str());

					if ((_Stream >> _Id) && _Stream.eof())
					{
						_ScriptLib = _Manager.GetResourceScriptLib(_Id);
					}
				}

#endif

				_Current->GetScript()->SetScript(_Current->GetScript()->GetScriptLibName(), _ScriptLib, _Current->GetScript()->GetNameSpace());
			}

			for (size_t _Child = 0; _Child < _Current->GetChildrenSize(); _Child++)
			{
				_Queue.PushBack(&_Current->GetChild(_Current->GetChildrenSize() - 1 - _Child));
			}
		}
	}

	for (size_t _CurrentIndex = 0; _CurrentIndex < _Order.GetSize(); _CurrentIndex++)
	{
		if (!(Entity*)(_Order[_Order.GetSize() - 1 - _CurrentIndex]))
		{
			continue;
		}

		if ((ScriptComponent*)(_Order[_Order.GetSize() - 1 - _CurrentIndex]->GetScript()) != nullptr)
		{
			try
			{
				_Order[_Order.GetSize() - 1 - _CurrentIndex]->GetScript()->OnSetup(*_Order[_Order.GetSize() - 1 - _CurrentIndex], _Application, _Menu, _Manager, *this);
			}
			catch (...)
			{
				if (_InEditor)
				{
					Log::Error(_Order[_Order.GetSize() - 1 - _CurrentIndex]->GetName() + BFW_STRING_PREFIX(" (") + _Order[_Order.GetSize() - 1 - _CurrentIndex]->GetGUID() + BFW_STRING_PREFIX(") crashed on setup!"));
				}
				else
				{
					throw nullptr;
				}
			}
		}
	}

	return true;
}

void BFW::ECS::Scene::Update(RunTime::Application& _Application, RunTime::Menu& _Menu, Assets::Manager& _Manager, const bool _InEditor)
{
	Vector<Entity*> _Queue;

	for (size_t _Index = 0; _Index < Entities.GetSize(); _Index++)
	{
		_Queue.PushBack(&Entities[_Index]);

		while (_Queue.GetSize())
		{
			Entity* _Current = _Queue[_Queue.GetSize() - 1];
			_Queue.Erase(_Queue.GetSize() - 1);

			if ((ScriptComponent*)(_Current->GetScript()) != nullptr)
			{
				try
				{
					_Current->GetScript()->OnUpdate(*_Current, _Application, _Menu, _Manager, *this);
				}
				catch (...)
				{
					if (_InEditor)
					{
						Log::Error(_Current->GetName() + BFW_STRING_PREFIX(" (") + _Current->GetGUID() + BFW_STRING_PREFIX(") crashed on update!"));
					}
					else
					{
						throw nullptr;
					}
				}
			}

			for (size_t _Child = 0; _Child < _Current->GetChildrenSize(); _Child++)
			{
				_Queue.PushBack(&_Current->GetChild(_Current->GetChildrenSize() - 1 - _Child));
			}
		}
	}
}

void BFW::ECS::Scene::LateUpdate(RunTime::Application& _Application, RunTime::Menu& _Menu, Assets::Manager& _Manager, const bool _InEditor)
{
	Vector<Entity*> _Queue;

	for (size_t _Index = 0; _Index < Entities.GetSize(); _Index++)
	{
		_Queue.PushBack(&Entities[_Index]);

		while (_Queue.GetSize())
		{
			Entity* _Current = _Queue[_Queue.GetSize() - 1];
			_Queue.Erase(_Queue.GetSize() - 1);

			if ((ScriptComponent*)(_Current->GetScript()) != nullptr)
			{
				try
				{
					_Current->GetScript()->OnLateUpdate(*_Current, _Application, _Menu, _Manager, *this);
				}
				catch (...)
				{
					if (_InEditor)
					{
						Log::Error(_Current->GetName() + BFW_STRING_PREFIX(" (") + _Current->GetGUID() + BFW_STRING_PREFIX(") crashed on late update!"));
					}
					else
					{
						throw nullptr;
					}
				}
			}

			for (size_t _Child = 0; _Child < _Current->GetChildrenSize(); _Child++)
			{
				_Queue.PushBack(&_Current->GetChild(_Current->GetChildrenSize() - 1 - _Child));
			}
		}
	}

	while (DespawnQueue.GetSize())
	{
		size_t _DespawnIndex = 0;

		if ((Entity*)(DespawnQueue[_DespawnIndex]) == nullptr)
		{
			DespawnQueue.Erase(_DespawnIndex);
			continue;
		}

		if (!DespawnQueue[_DespawnIndex]->GetParent())
		{
			for (size_t _Index = 0; _Index < Entities.GetSize(); _Index++)
			{
				if ((Entity*)(DespawnQueue[_DespawnIndex]) != &Entities[_Index])
				{
					continue;
				}

				_Queue.PushBack(&Entities[_Index]);

				while (_Queue.GetSize())
				{
					Entity* _Current = _Queue[_Queue.GetSize() - 1];
					_Queue.Erase(_Queue.GetSize() - 1);

					if ((ScriptComponent*)(_Current->GetScript()) != nullptr)
					{
						try
						{
							_Current->GetScript()->OnStop(*_Current, _Application, _Menu, _Manager, *this);
						}
						catch (...)
						{
							if (_InEditor)
							{
								Log::Error(_Current->GetName() + BFW_STRING_PREFIX(" (") + _Current->GetGUID() + BFW_STRING_PREFIX(") crashed on stop!"));
							}
							else
							{
								throw nullptr;
							}
						}
					}

					for (size_t _Child = 0; _Child < _Current->GetChildrenSize(); _Child++)
					{
						_Queue.PushBack(&_Current->GetChild(_Current->GetChildrenSize() - 1 - _Child));
					}
				}

				Entities.Erase(_Index);
				break;
			}

			DespawnQueue.Erase(_DespawnIndex);
			continue;
		}

		Entity* _Parent = DespawnQueue[_DespawnIndex]->GetParent();

		for (size_t _Index = 0; _Index < _Parent->GetChildrenSize(); _Index++)
		{
			if ((Entity*)(DespawnQueue[_DespawnIndex]) != &_Parent->GetChild(_Index))
			{
				continue;
			}

			_Queue.PushBack((Entity*)(DespawnQueue[_DespawnIndex]));

			while (_Queue.GetSize())
			{
				Entity* _Current = _Queue[_Queue.GetSize() - 1];
				_Queue.Erase(_Queue.GetSize() - 1);

				if ((ScriptComponent*)(_Current->GetScript()) != nullptr)
				{
					try
					{
						_Current->GetScript()->OnStop(*_Current, _Application, _Menu, _Manager, *this);
					}
					catch (...)
					{
						if (_InEditor)
						{
							Log::Error(_Current->GetName() + BFW_STRING_PREFIX(" (") + _Current->GetGUID() + BFW_STRING_PREFIX(") crashed on stop!"));
						}
						else
						{
							throw nullptr;
						}
					}
				}

				for (size_t _Child = 0; _Child < _Current->GetChildrenSize(); _Child++)
				{
					_Queue.PushBack(&_Current->GetChild(_Current->GetChildrenSize() - 1 - _Child));
				}
			}

			_Parent->EraseChild(_Index);
			break;
		}

		DespawnQueue.Erase(_DespawnIndex);
	}

	while (SpawnQueue.GetSize())
	{
		size_t _SpawnIndex = 0;

		Entity* _Entity = nullptr;

		if (!SpawnQueue[_SpawnIndex].GetParent())
		{
			_Entity = &Entities.EmplaceBack((Entity&&)(SpawnQueue[_SpawnIndex]));
		}
		else
		{
			Entity* _Parent = SpawnQueue[_SpawnIndex].GetParent();
			_Entity = &_Parent->EmplaceChild((Entity&&)(SpawnQueue[_SpawnIndex]));
		}

		Vector<SafePointer<Entity>> _Order;

		_Queue.PushBack(_Entity);

		while (_Queue.GetSize())
		{
			Entity* _Current = _Queue[_Queue.GetSize() - 1];
			_Queue.Erase(_Queue.GetSize() - 1);

			_Order.PushBack(_Current);

			for (size_t _Child = 0; _Child < _Current->GetChildrenSize(); _Child++)
			{
				_Queue.PushBack(&_Current->GetChild(_Current->GetChildrenSize() - 1 - _Child));
			}
		}

		for (size_t _CurrentIndex = 0; _CurrentIndex < _Order.GetSize(); _CurrentIndex++)
		{
			if (!(Entity*)(_Order[_Order.GetSize() - 1 - _CurrentIndex]))
			{
				continue;
			}

			if ((ScriptComponent*)(_Order[_Order.GetSize() - 1 - _CurrentIndex]->GetScript()) != nullptr)
			{
				try
				{
					_Order[_Order.GetSize() - 1 - _CurrentIndex]->GetScript()->OnSetup(*_Order[_Order.GetSize() - 1 - _CurrentIndex], _Application, _Menu, _Manager, *this);
				}
				catch (...)
				{
					if (_InEditor)
					{
						Log::Error(_Order[_Order.GetSize() - 1 - _CurrentIndex]->GetName() + BFW_STRING_PREFIX(" (") + _Order[_Order.GetSize() - 1 - _CurrentIndex]->GetGUID() + BFW_STRING_PREFIX(") crashed on setup!"));
					}
					else
					{
						throw nullptr;
					}
				}
			}
		}

		SpawnQueue.Erase(_SpawnIndex);
	}
}

void BFW::ECS::Scene::FixedUpdate(RunTime::Application& _Application, RunTime::Menu& _Menu, Assets::Manager& _Manager, const bool _InEditor)
{
	Vector<Entity*> _Queue;

	for (size_t _Index = 0; _Index < Entities.GetSize(); _Index++)
	{
		_Queue.PushBack(&Entities[_Index]);

		while (_Queue.GetSize())
		{
			Entity* _Current = _Queue[_Queue.GetSize() - 1];
			_Queue.Erase(_Queue.GetSize() - 1);

			if ((ScriptComponent*)(_Current->GetScript()) != nullptr)
			{
				try
				{
					_Current->GetScript()->OnFixedUpdate(*_Current, _Application, _Menu, _Manager, *this);
				}
				catch (...)
				{
					if (_InEditor)
					{
						Log::Error(_Current->GetName() + BFW_STRING_PREFIX(" (") + _Current->GetGUID() + BFW_STRING_PREFIX(") crashed on fixed update!"));
					}
					else
					{
						throw nullptr;
					}
				}
			}

			for (size_t _Child = 0; _Child < _Current->GetChildrenSize(); _Child++)
			{
				_Queue.PushBack(&_Current->GetChild(_Current->GetChildrenSize() - 1 - _Child));
			}
		}
	}
}

void BFW::ECS::Scene::Render(RunTime::Application& _Application, RunTime::Menu& _Menu, Assets::Manager& _Manager, const bool _InEditor)
{
	Vector<Entity*> _Queue;

	for (size_t _Index = 0; _Index < Entities.GetSize(); _Index++)
	{
		_Queue.PushBack(&Entities[_Index]);

		while (_Queue.GetSize())
		{
			Entity* _Current = _Queue[_Queue.GetSize() - 1];
			_Queue.Erase(_Queue.GetSize() - 1);

			if ((ScriptComponent*)(_Current->GetScript()) != nullptr)
			{
				try
				{
					_Current->GetScript()->OnRender(*_Current, _Application, _Menu, _Manager, *this);
				}
				catch (...)
				{
					if (_InEditor)
					{
						Log::Error(_Current->GetName() + BFW_STRING_PREFIX(" (") + _Current->GetGUID() + BFW_STRING_PREFIX(") crashed on render!"));
					}
					else
					{
						throw nullptr;
					}
				}
			}

			for (size_t _Child = 0; _Child < _Current->GetChildrenSize(); _Child++)
			{
				_Queue.PushBack(&_Current->GetChild(_Current->GetChildrenSize() - 1 - _Child));
			}
		}
	}
}

void BFW::ECS::Scene::Stop(RunTime::Application& _Application, RunTime::Menu& _Menu, Assets::Manager& _Manager, const bool _InEditor)
{
	SpawnQueue.Clear();
	DespawnQueue.Clear();

	Vector<Entity*> _Queue;

	for (size_t _Index = 0; _Index < Entities.GetSize(); _Index++)
	{
		_Queue.PushBack(&Entities[_Index]);

		while (_Queue.GetSize())
		{
			Entity* _Current = _Queue[_Queue.GetSize() - 1];
			_Queue.Erase(_Queue.GetSize() - 1);

			if ((ScriptComponent*)(_Current->GetScript()) != nullptr)
			{
				try
				{
					_Current->GetScript()->OnStop(*_Current, _Application, _Menu, _Manager, *this);
				}
				catch (...)
				{
					if (_InEditor)
					{
						Log::Error(_Current->GetName() + BFW_STRING_PREFIX(" (") + _Current->GetGUID() + BFW_STRING_PREFIX(") crashed on stop!"));
					}
					else
					{
						throw nullptr;
					}
				}

				_Current->GetScript()->SetScript(_Current->GetScript()->GetScriptLibName(), SharedPointer<Assets::ScriptLib>(), _Current->GetScript()->GetNameSpace());
			}

			if ((MeshComponent*)(_Current->GetMesh()) != nullptr)
			{
				_Current->GetMesh()->SetMesh(_Current->GetMesh()->GetWaveFrontObjName(), SharedPointer<Assets::WaveFrontObj>(), _Current->GetMesh()->GetMeshName());
				_Current->GetMesh()->SetMaterial(_Current->GetMesh()->GetMaterialLibName(), SharedPointer<Assets::MaterialLib>(), _Current->GetMesh()->GetMaterialName(), Assets::MaterialStorage());
				_Current->GetMesh()->SetShaderProgram(_Current->GetMesh()->GetShaderProgramName(), SharedPointer<Assets::ShaderProgram>());
				_Current->GetMesh()->SetCustomUniforms(Vector<BFW_STRING_TYPE_A>(), Vector<uint8_t>(), Vector<Rasterizer::Uniform>(), Vector<size_t>(), Vector<SharedPointer<Graphics::UniformBuffer, false>>(), Vector<size_t>(), Vector<size_t>());
			}

			if ((SpriteComponent*)(_Current->GetSprite()) != nullptr)
			{
				_Current->GetSprite()->SetSprite(_Current->GetSprite()->GetTextureAtlasName(), SharedPointer<Assets::TextureAtlas>(), _Current->GetSprite()->GetSpriteName(), SharedPointer<Assets::BitMap>(), SharedPointer<Assets::Hdr>());
				_Current->GetSprite()->SetShaderProgram(_Current->GetSprite()->GetShaderProgramName(), SharedPointer<Assets::ShaderProgram>());
				_Current->GetSprite()->SetCustomUniforms(Vector<BFW_STRING_TYPE_A>(), Vector<uint8_t>(), Vector<Rasterizer::Uniform>(), Vector<size_t>(), Vector<SharedPointer<Graphics::UniformBuffer, false>>(), Vector<size_t>(), Vector<size_t>());
			}

			for (size_t _Child = 0; _Child < _Current->GetChildrenSize(); _Child++)
			{
				_Queue.PushBack(&_Current->GetChild(_Current->GetChildrenSize() - 1 - _Child));
			}
		}
	}

	for (size_t _Index = 0; _Index < Entities.GetSize(); _Index++)
	{
		_Queue.PushBack(&Entities[_Index]);

		while (_Queue.GetSize())
		{
			Entity* _Current = _Queue[_Queue.GetSize() - 1];
			_Queue.Erase(_Queue.GetSize() - 1);

			if ((SpriteComponent*)(_Current->GetSprite()) != nullptr && _Current->GetSprite()->GetTextureAtlasName().size() != 0)
			{
#ifdef BFW_WINDOWS_PLATFORM

				size_t _Id = 0;
				BFW_STRING_STREAM_TYPE _Stream(_Current->GetSprite()->GetTextureAtlasName());
				_Stream.imbue(std::locale::classic());

				if ((_Stream >> _Id) && _Stream.eof())
				{
					_Manager.ReleaseResourceTextureAtlas(_Id);
				}
				else
				{
					_Manager.ReleaseTextureAtlas(_Current->GetSprite()->GetTextureAtlasName().c_str());
				}

#endif

#if defined BFW_LINUX_PLATFORM || defined BFW_ESP32_PLATFORM

				_Manager.ReleaseTextureAtlas(_Current->GetSprite()->GetTextureAtlasName().c_str());

#endif
			}

			if ((SpriteComponent*)(_Current->GetSprite()) != nullptr && _Current->GetSprite()->GetShaderProgramName().size() != 0)
			{
#ifdef BFW_WINDOWS_PLATFORM

				size_t _Id = 0;
				BFW_STRING_STREAM_TYPE _Stream(_Current->GetSprite()->GetShaderProgramName());
				_Stream.imbue(std::locale::classic());

				if ((_Stream >> _Id) && _Stream.eof())
				{
					_Manager.ReleaseResourceShaderProgram(_Id);
				}
				else
				{
					_Manager.ReleaseShaderProgram(_Current->GetSprite()->GetShaderProgramName().c_str());
				}

#endif

#if defined BFW_LINUX_PLATFORM || defined BFW_ESP32_PLATFORM

				_Manager.ReleaseShaderProgram(_Current->GetSprite()->GetShaderProgramName().c_str());

#endif
			}

			if ((MeshComponent*)(_Current->GetMesh()) != nullptr && _Current->GetMesh()->GetWaveFrontObjName().size() != 0)
			{
#ifdef BFW_WINDOWS_PLATFORM

				size_t _Id = 0;
				BFW_STRING_STREAM_TYPE _Stream(_Current->GetMesh()->GetWaveFrontObjName());
				_Stream.imbue(std::locale::classic());

				if ((_Stream >> _Id) && _Stream.eof())
				{
					_Manager.ReleaseResourceWaveFrontObj(_Id);
				}
				else
				{
					_Manager.ReleaseWaveFrontObj(_Current->GetMesh()->GetWaveFrontObjName().c_str());
				}

#endif

#if defined BFW_LINUX_PLATFORM || defined BFW_ESP32_PLATFORM

				_Manager.ReleaseWaveFrontObj(_Current->GetMesh()->GetWaveFrontObjName().c_str());

#endif
			}

			if ((MeshComponent*)(_Current->GetMesh()) != nullptr && _Current->GetMesh()->GetMaterialLibName().size() != 0)
			{
#ifdef BFW_WINDOWS_PLATFORM

				size_t _Id = 0;
				BFW_STRING_STREAM_TYPE _Stream(_Current->GetMesh()->GetMaterialLibName());
				_Stream.imbue(std::locale::classic());

				if ((_Stream >> _Id) && _Stream.eof())
				{
					_Manager.ReleaseResourceMaterialLib(_Id);
				}
				else
				{
					_Manager.ReleaseMaterialLib(_Current->GetMesh()->GetMaterialLibName().c_str());
				}

#endif

#if defined BFW_LINUX_PLATFORM || defined BFW_ESP32_PLATFORM

				_Manager.ReleaseMaterialLib(_Current->GetMesh()->GetMaterialLibName().c_str());

#endif
			}

			if ((MeshComponent*)(_Current->GetMesh()) != nullptr && _Current->GetMesh()->GetShaderProgramName().size() != 0)
			{
#ifdef BFW_WINDOWS_PLATFORM

				size_t _Id = 0;
				BFW_STRING_STREAM_TYPE _Stream(_Current->GetMesh()->GetShaderProgramName());
				_Stream.imbue(std::locale::classic());

				if ((_Stream >> _Id) && _Stream.eof())
				{
					_Manager.ReleaseResourceShaderProgram(_Id);
				}
				else
				{
					_Manager.ReleaseShaderProgram(_Current->GetMesh()->GetShaderProgramName().c_str());
				}

#endif

#if defined BFW_LINUX_PLATFORM || defined BFW_ESP32_PLATFORM

				_Manager.ReleaseShaderProgram(_Current->GetMesh()->GetShaderProgramName().c_str());

#endif
			}

			if ((ScriptComponent*)(_Current->GetScript()) != nullptr && _Current->GetScript()->GetScriptLibName().size() != 0)
			{
#ifdef BFW_WINDOWS_PLATFORM

				size_t _Id = 0;
				BFW_STRING_STREAM_TYPE _Stream(_Current->GetScript()->GetScriptLibName());
				_Stream.imbue(std::locale::classic());

				if ((_Stream >> _Id) && _Stream.eof())
				{
					_Manager.ReleaseResourceScriptLib(_Id);
				}
				else
				{
					_Manager.ReleaseScriptLib(_Current->GetScript()->GetScriptLibName().c_str());
				}

#endif

#if defined BFW_LINUX_PLATFORM || defined BFW_ESP32_PLATFORM

				_Manager.ReleaseScriptLib(_Current->GetScript()->GetScriptLibName().c_str());

#endif
			}

			for (size_t _Child = 0; _Child < _Current->GetChildrenSize(); _Child++)
			{
				_Queue.PushBack(&_Current->GetChild(_Current->GetChildrenSize() - 1 - _Child));
			}
		}
	}
}

void BFW::ECS::Scene::UpdatePrefabs(const Assets::Manager& _Manager)
{
	Vector<Entity*> _Queue;

	for (size_t _Index = 0; _Index < Entities.GetSize(); _Index++)
	{
		_Queue.PushBack(&Entities[_Index]);

		while (_Queue.GetSize())
		{
			Entity* _Current = _Queue[_Queue.GetSize() - 1];
			_Queue.Erase(_Queue.GetSize() - 1);

			if (_Current->GetPrefab() != BFW_STRING_PREFIX("") && _Manager.WasJsonUpdated(_Current->GetPrefab().c_str()))
			{
				SharedPointer<Assets::Json> _NewJson = _Manager.GetJson(_Current->GetPrefab().c_str());

				Entity _TempEntity;
				_TempEntity = *_Current;

				if ((Assets::Json*)(_NewJson) && _TempEntity.ApplyDiff(_TempEntity.PrefabJson, *_NewJson))
				{
					Entity* _Parent = _Current->GetParent();
					*_Current = (Entity&&)(_TempEntity);
					_Current->SetParent(_Parent);
					_Current->PrefabJson = *_NewJson;
				}
			}

			for (size_t _Child = 0; _Child < _Current->GetChildrenSize(); _Child++)
			{
				_Queue.PushBack(&_Current->GetChild(_Child));
			}
		}
	}
}

BFW::ECS::Entity& BFW::ECS::Scene::Add(Entity* _Parent)
{
	if (_Parent && _Parent->GetCurrentScene() != this)
	{
		throw nullptr;
	}

	Entity& _NewEntity = SpawnQueue.EmplaceBack(Entity());

	_NewEntity.SetCurrentScene(this);
	_NewEntity.SetParent(_Parent);

	return _NewEntity;
}

BFW::ECS::Entity& BFW::ECS::Scene::Add(const Entity& _Entity, Entity* _Parent)
{
	if (_Parent && _Parent->GetCurrentScene() != this)
	{
		throw nullptr;
	}

	Entity& _NewEntity = SpawnQueue.EmplaceBack(Entity());

	_NewEntity = _Entity;
	_NewEntity.SetCurrentScene(this);
	_NewEntity.SetParent(_Parent);
	_NewEntity.Prefab = BFW_STRING_PREFIX("");
	_NewEntity.PrefabJson = Assets::Json();

	return _NewEntity;
}

BFW::ECS::Entity& BFW::ECS::Scene::Add(Entity&& _Entity, Entity* _Parent)
{
	if (_Parent && _Parent->GetCurrentScene() != this)
	{
		throw nullptr;
	}

	Entity& _NewEntity = SpawnQueue.EmplaceBack(Entity());

	_NewEntity = (Entity&&)(_Entity);
	_NewEntity.SetCurrentScene(this);
	_NewEntity.SetParent(_Parent);
	_NewEntity.Prefab = BFW_STRING_PREFIX("");
	_NewEntity.PrefabJson = Assets::Json();

	return _NewEntity;
}

BFW::ECS::Entity* BFW::ECS::Scene::AddPrefab(const Assets::Manager& _Manager, const BFW_STRING_VIEW_TYPE& _Prefab, Entity* _Parent)
{
	if (_Parent && _Parent->GetCurrentScene() != this)
	{
		throw nullptr;
	}

	Entity& _NewEntity = SpawnQueue.EmplaceBack(Entity());

	_NewEntity.SetCurrentScene(this);
	_NewEntity.SetParent(_Parent);

	SharedPointer<Assets::Json> _Json = _Manager.GetJson(BFW_STRING_TYPE(_Prefab).c_str());

#ifdef BFW_WINDOWS_PLATFORM

	if (!(Assets::Json*)(_Json))
	{
		size_t _Id = 0;
		BFW_STRING_STREAM_TYPE _Stream(BFW_STRING_TYPE(_Prefab).c_str());

		if ((_Stream >> _Id) && _Stream.eof())
		{
			_Json = _Manager.GetResourceJson(_Id);
		}
	}

#endif

	if (!(Assets::Json*)(_Json))
	{
		SpawnQueue.Erase(SpawnQueue.GetSize() - 1);
		return nullptr;
	}

	if (!_NewEntity.Deserialize(*_Json))
	{
		SpawnQueue.Erase(SpawnQueue.GetSize() - 1);
		return nullptr;
	}

	_NewEntity.Prefab = _Prefab;
	_NewEntity.PrefabJson = *_Json;

	return &SpawnQueue[SpawnQueue.GetSize() - 1];
}

void BFW::ECS::Scene::Remove(const size_t _Index)
{
	DespawnQueue.EmplaceBack(SafePointer<Entity>(&Entities[_Index]));
}

void BFW::ECS::Scene::Remove(const BFW_STRING_VIEW_TYPE& _GUID)
{
	DespawnQueue.EmplaceBack(SafePointer<Entity>(Find(_GUID)));
}

void BFW::ECS::Scene::Remove(const Entity* _Entity)
{
	DespawnQueue.EmplaceBack(SafePointer<Entity>((Entity*)(_Entity)));
}

void BFW::ECS::Scene::Clear()
{
	Entities.Clear();
	SpriteComponents.Clear();
	MeshComponents.Clear();
	CameraComponents.Clear();
	LightComponents.Clear();
	ScriptComponents.Clear();
	SpawnQueue.Clear();
	DespawnQueue.Clear();
}

const bool BFW::ECS::Scene::SetName(const BFW_STRING_VIEW_TYPE& _Name)
{
	if (!_Name.size())
	{
		return false;
	}

	Name = _Name;

	return true;
}

void BFW::ECS::Scene::SetLoadingScreen(const bool _LoadingScreen)
{
	LoadingScreen = _LoadingScreen;
}

void BFW::ECS::Scene::SetRendererSettings(const Renderer::Settings& _RendererSettings)
{
	RendererSettings = _RendererSettings;
}

void BFW::ECS::Scene::SetActiveCamera(const CameraComponent* _ActiveCamera)
{
	if (!_ActiveCamera)
	{
		ActiveCamera = nullptr;
		return;
	}

	for (size_t _Index = 0; _Index < CameraComponents.GetSize(); _Index++)
	{
		if (_ActiveCamera == &CameraComponents[_Index])
		{
			ActiveCamera = (CameraComponent*)(_ActiveCamera);
			return;
		}
	}

	throw nullptr;
}

void BFW::ECS::Scene::SetSimulationSpeed(const float _SimulationSpeed)
{
	SimulationSpeed = Math::Max(_SimulationSpeed, 0.0f);
}

void BFW::ECS::Scene::SetQueuedScene(const BFW_STRING_VIEW_TYPE& _QueuedScene)
{
	QueuedScene = _QueuedScene;
}

const BFW::Assets::Json BFW::ECS::Scene::Serialize() const
{
	Assets::Json _Result;

	_Result.SetArray();

	Vector<Assets::Json>& _Array = _Result.GetArray();

	_Array.EmplaceBack(Assets::Json()).SetObject();
	Assets::JsonObjectData& _SceneData = _Array[0].GetObjectData();

	bool _Error = false;

	_SceneData.Tags.PushBack("GUID");
	_SceneData.Object.PushBack(Assets::Json()).SetString(BFW_MACHINE_TO_UTF8(GUID, &_Error));

	if (_Error)
	{
		return Assets::Json();
	}

	_SceneData.Tags.PushBack("Name");
	_SceneData.Object.PushBack(Assets::Json()).SetString(BFW_MACHINE_TO_UTF8(Name, &_Error));

	if (_Error)
	{
		return Assets::Json();
	}

	_SceneData.Tags.PushBack("LoadingScreen");
	_SceneData.Object.PushBack(Assets::Json()).SetBool(LoadingScreen);

	_SceneData.Tags.PushBack("RendererSettings");
	if (_SceneData.Object.PushBack(RendererSettings.Serialize()).GetType() == Assets::_NullJsonType)
	{
		return Assets::Json();
	}

	for (size_t _Index = 0; _Index < Entities.GetSize(); _Index++)
	{
		if (_Array.PushBack(Entities[_Index].Serialize()).GetType() == Assets::_NullJsonType)
		{
			return Assets::Json();
		}
	}

	return _Result;
}

BFW::ECS::Entity* BFW::ECS::Scene::Find(const BFW_STRING_VIEW_TYPE& _GUID)
{
	if (!_GUID.size())
	{
		return nullptr;
	}

	Vector<Entity*> _Queue;

	for (size_t _Index = 0; _Index < Entities.GetSize(); _Index++)
	{
		_Queue.PushBack(&Entities[_Index]);

		while (_Queue.GetSize())
		{
			Entity* _Current = _Queue[_Queue.GetSize() - 1];
			_Queue.Erase(_Queue.GetSize() - 1);

			if (_Current->GetGUID() == _GUID)
			{
				return _Current;
			}

			for (size_t _Child = 0; _Child < _Current->GetChildrenSize(); _Child++)
			{
				_Queue.PushBack(&_Current->GetChild(_Child));
			}
		}
	}

	return nullptr;
}

const BFW::ECS::Entity* BFW::ECS::Scene::Find(const BFW_STRING_VIEW_TYPE& _GUID) const
{
	if (!_GUID.size())
	{
		return nullptr;
	}

	Vector<const Entity*> _Queue;

	for (size_t _Index = 0; _Index < Entities.GetSize(); _Index++)
	{
		_Queue.PushBack(&Entities[_Index]);

		while (_Queue.GetSize())
		{
			const Entity* _Current = _Queue[_Queue.GetSize() - 1];
			_Queue.Erase(_Queue.GetSize() - 1);

			if (_Current->GetGUID() == _GUID)
			{
				return _Current;
			}

			for (size_t _Child = 0; _Child < _Current->GetChildrenSize(); _Child++)
			{
				_Queue.PushBack(&_Current->GetChild(_Child));
			}
		}
	}

	return nullptr;
}

BFW::ECS::Entity* BFW::ECS::Scene::FindByName(const BFW_STRING_VIEW_TYPE& _Name)
{
	if (!_Name.size())
	{
		return nullptr;
	}

	Vector<Entity*> _Queue;

	for (size_t _Index = 0; _Index < Entities.GetSize(); _Index++)
	{
		_Queue.PushBack(&Entities[_Index]);

		while (_Queue.GetSize())
		{
			Entity* _Current = _Queue[_Queue.GetSize() - 1];
			_Queue.Erase(_Queue.GetSize() - 1);

			if (_Current->GetName() == _Name)
			{
				return _Current;
			}

			for (size_t _Child = 0; _Child < _Current->GetChildrenSize(); _Child++)
			{
				_Queue.PushBack(&_Current->GetChild(_Child));
			}
		}
	}

	return nullptr;
}

const BFW::ECS::Entity* BFW::ECS::Scene::FindByName(const BFW_STRING_VIEW_TYPE& _Name) const
{
	if (!_Name.size())
	{
		return nullptr;
	}

	Vector<const Entity*> _Queue;

	for (size_t _Index = 0; _Index < Entities.GetSize(); _Index++)
	{
		_Queue.PushBack(&Entities[_Index]);

		while (_Queue.GetSize())
		{
			const Entity* _Current = _Queue[_Queue.GetSize() - 1];
			_Queue.Erase(_Queue.GetSize() - 1);

			if (_Current->GetName() == _Name)
			{
				return _Current;
			}

			for (size_t _Child = 0; _Child < _Current->GetChildrenSize(); _Child++)
			{
				_Queue.PushBack(&_Current->GetChild(_Child));
			}
		}
	}

	return nullptr;
}

const BFW::Vector<BFW::ECS::Entity*> BFW::ECS::Scene::FindByTag(const BFW_STRING_VIEW_TYPE& _Tag)
{
	if (!_Tag.size())
	{
		return Vector<Entity*>();
	}

	Vector<Entity*> _Result;

	Vector<Entity*> _Queue;

	for (size_t _Index = 0; _Index < Entities.GetSize(); _Index++)
	{
		_Queue.PushBack(&Entities[_Index]);

		while (_Queue.GetSize())
		{
			Entity* _Current = _Queue[_Queue.GetSize() - 1];
			_Queue.Erase(_Queue.GetSize() - 1);

			if (_Current->HasTag(_Tag))
			{
				_Result.PushBack(_Current);
			}

			for (size_t _Child = 0; _Child < _Current->GetChildrenSize(); _Child++)
			{
				_Queue.PushBack(&_Current->GetChild(_Child));
			}
		}
	}

	return _Result;
}

const BFW::Vector<const BFW::ECS::Entity*> BFW::ECS::Scene::FindByTag(const BFW_STRING_VIEW_TYPE& _Tag) const
{
	if (!_Tag.size())
	{
		return Vector<const Entity*>();
	}

	Vector<const Entity*> _Result;

	Vector<const Entity*> _Queue;

	for (size_t _Index = 0; _Index < Entities.GetSize(); _Index++)
	{
		_Queue.PushBack(&Entities[_Index]);

		while (_Queue.GetSize())
		{
			const Entity* _Current = _Queue[_Queue.GetSize() - 1];
			_Queue.Erase(_Queue.GetSize() - 1);

			if (_Current->HasTag(_Tag))
			{
				_Result.PushBack(_Current);
			}

			for (size_t _Child = 0; _Child < _Current->GetChildrenSize(); _Child++)
			{
				_Queue.PushBack(&_Current->GetChild(_Child));
			}
		}
	}

	return _Result;
}

const bool BFW::ECS::Scene::Contains(const Entity* _Entity) const
{
	if (!_Entity)
	{
		return false;
	}

	Vector<const Entity*> _Queue;

	for (size_t _Index = 0; _Index < Entities.GetSize(); _Index++)
	{
		_Queue.PushBack(&Entities[_Index]);

		while (_Queue.GetSize())
		{
			const Entity* _Current = _Queue[_Queue.GetSize() - 1];
			_Queue.Erase(_Queue.GetSize() - 1);

			if (_Current == _Entity)
			{
				return true;
			}

			for (size_t _Child = 0; _Child < _Current->GetChildrenSize(); _Child++)
			{
				_Queue.PushBack(&_Current->GetChild(_Child));
			}
		}
	}

	return false;
}

const bool BFW::ECS::Scene::Contains(const BFW_STRING_VIEW_TYPE& _GUID) const
{
	if (!_GUID.size())
	{
		return false;
	}

	Vector<const Entity*> _Queue;

	for (size_t _Index = 0; _Index < Entities.GetSize(); _Index++)
	{
		_Queue.PushBack(&Entities[_Index]);

		while (_Queue.GetSize())
		{
			const Entity* _Current = _Queue[_Queue.GetSize() - 1];
			_Queue.Erase(_Queue.GetSize() - 1);

			if (_Current->GetGUID() == _GUID)
			{
				return true;
			}

			for (size_t _Child = 0; _Child < _Current->GetChildrenSize(); _Child++)
			{
				_Queue.PushBack(&_Current->GetChild(_Child));
			}
		}
	}

	return false;
}

const BFW_STRING_TYPE& BFW::ECS::Scene::GetGUID() const
{
	return GUID;
}

const BFW_STRING_TYPE& BFW::ECS::Scene::GetName() const
{
	return Name;
}

const bool BFW::ECS::Scene::GetLoadingScreen() const
{
	return LoadingScreen;
}

const BFW::Renderer::Settings& BFW::ECS::Scene::GetRendererSettings() const
{
	return RendererSettings;
}

BFW::ECS::CameraComponent* BFW::ECS::Scene::GetActiveCamera()
{
	return (CameraComponent*)(ActiveCamera);
}

const BFW::ECS::CameraComponent* BFW::ECS::Scene::GetActiveCamera() const
{
	return (const CameraComponent*)(ActiveCamera);
}

const float BFW::ECS::Scene::GetSimulationSpeed() const
{
	return SimulationSpeed;
}

const BFW_STRING_TYPE& BFW::ECS::Scene::GetQueuedScene() const
{
	return QueuedScene;
}

const size_t BFW::ECS::Scene::GetTotalCount() const
{
	size_t _Size = 0;

	Vector<const Entity*> _Queue;

	for (size_t _Index = 0; _Index < Entities.GetSize(); _Index++)
	{
		_Queue.PushBack(&Entities[_Index]);

		while (_Queue.GetSize())
		{
			const Entity* _Current = _Queue[_Queue.GetSize() - 1];
			_Queue.Erase(_Queue.GetSize() - 1);

			_Size++;

			for (size_t _Child = 0; _Child < _Current->GetChildrenSize(); _Child++)
			{
				_Queue.PushBack(&_Current->GetChild(_Current->GetChildrenSize() - 1 - _Child));
			}
		}
	}

	return _Size;
}

const size_t BFW::ECS::Scene::GetRootCount() const
{
	return Entities.GetSize();
}

const BFW::Vector<BFW::ECS::Entity>& BFW::ECS::Scene::GetEntities() const
{
	return Entities;
}

BFW::ECS::Entity& BFW::ECS::Scene::GetEntity(const size_t _Index)
{
	return Entities[_Index];
}

const BFW::ECS::Entity& BFW::ECS::Scene::GetEntity(const size_t _Index) const
{
	return Entities[_Index];
}

BFW::ECS::Scene& BFW::ECS::Scene::operator= (const Scene& _Other)
{
	if (this == &_Other)
	{
		return *this;
	}

	Clear();
	GUID::ReleaseString(GUID);

	GUID = GUID::GetString();
	Name = _Other.Name;
	LoadingScreen = _Other.LoadingScreen;
	RendererSettings = _Other.RendererSettings;
	Entities = _Other.Entities;
	SpawnQueue = _Other.SpawnQueue;
	ActiveCamera = nullptr;
	SimulationSpeed = _Other.SimulationSpeed;
	QueuedScene = _Other.QueuedScene;

	for (size_t _Index = 0; _Index < Entities.GetSize(); _Index++)
	{
		Entities[_Index].SetCurrentScene(this);
	}

	for (size_t _Index = 0; _Index < SpawnQueue.GetSize(); _Index++)
	{
		SpawnQueue[_Index].SetCurrentScene(this);
	}

	Vector<Entity*> _Queue;
	Vector<const Entity*> _OldQueue;

	for (size_t _Index = 0; _Index < Entities.GetSize(); _Index++)
	{
		_Queue.PushBack(&Entities[_Index]);
		_OldQueue.PushBack(&_Other.Entities[_Index]);

		while (_Queue.GetSize())
		{
			Entity* _Current = _Queue[_Queue.GetSize() - 1];
			_Queue.Erase(_Queue.GetSize() - 1);

			const Entity* _OldCurrent = _OldQueue[_OldQueue.GetSize() - 1];
			_OldQueue.Erase(_OldQueue.GetSize() - 1);

			for (size_t _SpawnIndex = 0; _SpawnIndex < _Other.SpawnQueue.GetSize(); _SpawnIndex++)
			{
				if (_OldCurrent == _Other.SpawnQueue[_SpawnIndex].GetParent())
				{
					SpawnQueue[_SpawnIndex].SetParent(_Current);
				}
			}

			for (size_t _DespawnIndex = 0; _DespawnIndex < _Other.DespawnQueue.GetSize(); _DespawnIndex++)
			{
				if (_OldCurrent == (const Entity*)(_Other.DespawnQueue[_DespawnIndex]))
				{
					DespawnQueue.PushBack(_Current);
					break;
				}
			}

			if ((const CameraComponent*)(_Other.ActiveCamera) != nullptr && (const CameraComponent*)(_Other.ActiveCamera) == (const CameraComponent*)(_OldCurrent->GetCamera()))
			{
				ActiveCamera = _Current->GetCamera();
			}

			for (size_t _Child = 0; _Child < _Current->GetChildrenSize(); _Child++)
			{
				_Queue.PushBack(&_Current->GetChild(_Child));
				_OldQueue.PushBack(&_OldCurrent->GetChild(_Child));
			}
		}
	}

	return *this;
}

BFW::ECS::Scene& BFW::ECS::Scene::operator= (Scene&& _Other) noexcept
{
	if (this == &_Other)
	{
		return *this;
	}

	Clear();
	GUID::ReleaseString(GUID);

	GUID = _Other.GUID;
	Name = _Other.Name;
	LoadingScreen = _Other.LoadingScreen;
	RendererSettings = (Renderer::Settings&&)(_Other.RendererSettings);
	Entities = (Vector<Entity>&&)(_Other.Entities);
	SpawnQueue = (Vector<Entity>&&)(_Other.SpawnQueue);
	DespawnQueue = (Vector<SafePointer<Entity>>&&)(_Other.DespawnQueue);
	ActiveCamera = (SafePointer<CameraComponent>)(_Other.ActiveCamera);
	SimulationSpeed = _Other.SimulationSpeed;
	QueuedScene = _Other.QueuedScene;

	for (size_t _Index = 0; _Index < Entities.GetSize(); _Index++)
	{
		Entities[_Index].SetCurrentScene(this);
	}

	for (size_t _Index = 0; _Index < SpawnQueue.GetSize(); _Index++)
	{
		SpawnQueue[_Index].SetCurrentScene(this);
	}

	_Other.GUID = GUID::GetString();
	_Other.Name = BFW_STRING_PREFIX("Name");
	_Other.LoadingScreen = false;
	_Other.SimulationSpeed = 1.0f;
	_Other.QueuedScene = BFW_STRING_PREFIX("");

	return *this;
}
