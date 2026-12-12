#ifdef _MSVC_LANG

#pragma warning(disable : 4297)

#endif

#ifdef __GNUC__

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wterminate"

#endif

#include "../Headers/BFW.hpp"



static thread_local bool LastError = false;
static thread_local BFW::SharedPointer<BFW::Rasterizer::VBOStorage> BoundVBO;
static thread_local BFW::SharedPointer<BFW::Rasterizer::UBOStorage> BoundUBO;
static thread_local BFW::SharedPointer<BFW::Rasterizer::VAOStorage> BoundVAO;
static thread_local BFW::SharedPointer<BFW::Rasterizer::ProgramStorage> BoundProgram;
static thread_local BFW::SharedPointer<BFW::Rasterizer::TextureSDRStorage> BoundTextureSDR;
static thread_local BFW::SharedPointer<BFW::Rasterizer::TextureHDRStorage> BoundTextureHDR;
static thread_local BFW::SharedPointer<BFW::Rasterizer::CubeTextureSDRStorage> BoundCubeTextureSDR;
static thread_local BFW::SharedPointer<BFW::Rasterizer::CubeTextureHDRStorage> BoundCubeTextureHDR;
static thread_local BFW::SharedPointer<BFW::Rasterizer::FBOStorage> BoundFBO;
static thread_local BFW::SharedPointer<BFW::Rasterizer::ContextStorage> BoundContext;



static const BFW::Math::Vec2 WrapTextureCoords(const BFW::Math::Vec2& _TextureCoords, const uint8_t _XWrappingType, const uint8_t _YWrappingType)
{
	BFW::Math::Vec2 _NewTextureCoords = _TextureCoords;

	if (_XWrappingType == BFW::Rasterizer::_RepeatWrappingType)
	{
		_NewTextureCoords.x = _NewTextureCoords.x - floorf(_NewTextureCoords.x);
	}
	else if (_XWrappingType == BFW::Rasterizer::_MirrorWrappingType)
	{
		float _Period = _NewTextureCoords.x - floorf(_NewTextureCoords.x);
		int32_t _Mod = (int32_t)(fabs(floorf(_NewTextureCoords.x))) % 2;

		_NewTextureCoords.x = _Period * (float)(_Mod == 0) + (1.0f - _Period) * (float)(_Mod == 1);
	}
	else
	{
		_NewTextureCoords.x = BFW::Math::Clamp(_NewTextureCoords.x, 0.0f, 1.0f);
	}

	if (_YWrappingType == BFW::Rasterizer::_RepeatWrappingType)
	{
		_NewTextureCoords.y = _NewTextureCoords.y - floorf(_NewTextureCoords.y);
	}
	else if (_YWrappingType == BFW::Rasterizer::_MirrorWrappingType)
	{
		float _Period = _NewTextureCoords.y - floorf(_NewTextureCoords.y);
		int32_t _Mod = (int32_t)(fabs(floorf(_NewTextureCoords.y))) % 2;

		_NewTextureCoords.y = _Period * (float)(_Mod == 0) + (1.0f - _Period) * (float)(_Mod == 1);
	}
	else
	{
		_NewTextureCoords.y = BFW::Math::Clamp(_NewTextureCoords.y, 0.0f, 1.0f);
	}

	return _NewTextureCoords;
}

static const BFW::Math::Vec4 SampleNearestSDR(const BFW::Vector<BFW::Assets::BitMap>& _TextureChain, const BFW::Math::Vec2& _TextureCoords, const float _MipLevel)
{
	size_t _PositionX = (size_t)(BFW::Math::Clamp(_TextureCoords.x * (float)(_TextureChain[(size_t)(floorf(_MipLevel + 0.5f))].GetWidth()), 0.0f, (float)(_TextureChain[(size_t)(floorf(_MipLevel + 0.5f))].GetWidth() - 1)));
	size_t _PositionY = (size_t)(BFW::Math::Clamp(_TextureCoords.y * (float)(_TextureChain[(size_t)(floorf(_MipLevel + 0.5f))].GetHeight()), 0.0f, (float)(_TextureChain[(size_t)(floorf(_MipLevel + 0.5f))].GetHeight() - 1)));

	BFW::Math::Vec4 _Result = BFW::Math::Vec4(0.0f, 0.0f, 0.0f, 1.0f);

	for (size_t _Channel = 0; _Channel < _TextureChain[(size_t)(floorf(_MipLevel + 0.5f))].GetChannelsCount(); _Channel++)
	{
		_Result[_Channel] = (float)(_TextureChain[(size_t)(floorf(_MipLevel + 0.5f))][_PositionY][_PositionX * _TextureChain[(size_t)(floorf(_MipLevel + 0.5f))].GetChannelsCount() + _Channel]) / 255.0f;
	}

	return _Result;
}

static const BFW::Math::Vec4 SampleNearestHDR(const BFW::Vector<BFW::Assets::Hdr>& _TextureChain, const BFW::Math::Vec2& _TextureCoords, const float _MipLevel)
{
	size_t _PositionX = (size_t)(BFW::Math::Clamp(_TextureCoords.x * (float)(_TextureChain[(size_t)(floorf(_MipLevel + 0.5f))].GetWidth()), 0.0f, (float)(_TextureChain[(size_t)(floorf(_MipLevel + 0.5f))].GetWidth() - 1)));
	size_t _PositionY = (size_t)(BFW::Math::Clamp(_TextureCoords.y * (float)(_TextureChain[(size_t)(floorf(_MipLevel + 0.5f))].GetHeight()), 0.0f, (float)(_TextureChain[(size_t)(floorf(_MipLevel + 0.5f))].GetHeight() - 1)));

	BFW::Math::Vec4 _Result = BFW::Math::Vec4(0.0f, 0.0f, 0.0f, 1.0f);

	for (size_t _Channel = 0; _Channel < _TextureChain[(size_t)(floorf(_MipLevel + 0.5f))].GetChannelsCount(); _Channel++)
	{
		_Result[_Channel] = _TextureChain[(size_t)(floorf(_MipLevel + 0.5f))][_PositionY][_PositionX * _TextureChain[(size_t)(floorf(_MipLevel + 0.5f))].GetChannelsCount() + _Channel];
	}

	return _Result;
}

static const float TriangleGetT1(const BFW::Math::Vec2& _P0, const BFW::Math::Vec2& _P1, const BFW::Math::Vec2& _P2, const BFW::Math::Vec2& _P3)
{
	if (_P1.x == _P2.x)
	{
		BFW::Math::Vec3 _P3P0((_P0.y - _P3.y) / (_P0.x - _P3.x), -1.0f, _P3.y - _P3.x * (_P0.y - _P3.y) / (_P0.x - _P3.x));

		float _YIntersect = _P1.x * _P3P0.x + _P3P0.z;

		return BFW::Math::Clamp((_YIntersect - _P1.y) / (_P2.y - _P1.y), 0.0f, 1.0f);
	}
	else
	{
		if (_P3.x == _P0.x)
		{
			float _XIntersect = _P3.x;

			return BFW::Math::Clamp((_XIntersect - _P1.x) / (_P2.x - _P1.x), 0.0f, 1.0f);
		}
		else
		{
			BFW::Math::Vec3 _P1P2((_P2.y - _P1.y) / (_P2.x - _P1.x), -1.0f, _P1.y - _P1.x * (_P2.y - _P1.y) / (_P2.x - _P1.x));
			BFW::Math::Vec3 _P3P0((_P0.y - _P3.y) / (_P0.x - _P3.x), -1.0f, _P3.y - _P3.x * (_P0.y - _P3.y) / (_P0.x - _P3.x));

			float _XIntersect = (_P3P0.z - _P1P2.z) / (_P1P2.x - _P3P0.x);

			return BFW::Math::Clamp((_XIntersect - _P1.x) / (_P2.x - _P1.x), 0.0f, 1.0f);
		}
	}

	return 0.0f;
}

static const float TriangleGetT2(const BFW::Math::Vec2& _P0, const BFW::Math::Vec2& _P1, const BFW::Math::Vec2& _P2, const BFW::Math::Vec2& _P3, const float _T1)
{
	BFW::Math::Vec2 _IntersectPoint = BFW::Math::Vec2::Mix(_P1, _P2, _T1);

	return BFW::Math::Clamp((_IntersectPoint - _P0).Magnitude() / (_P3 - _IntersectPoint).Magnitude(), 0.0f, 1.0f);
}

static void PlacePixel(BFW::Math::Vec4& _Color, float& _Depth, const size_t _XPos, const size_t _YPos, const uint8_t _DepthTestingType, const uint8_t _BlendingType, BFW::Assets::BitMap* _FBOColorSDR, BFW::Assets::Hdr* _FBOColorHDR, BFW::Assets::Hdr * _FBODepth)
{
	if (_FBODepth)
	{
		switch (_DepthTestingType)
		{
		case BFW::Rasterizer::_LowerDepthTestingType:
		{
			if (_Depth >= (*_FBODepth)[_YPos][_XPos])
			{
				return;
			}

			break;
		}
		case BFW::Rasterizer::_LowerOrEqualDepthTestingType:
		{
			if (_Depth > (*_FBODepth)[_YPos][_XPos])
			{
				return;
			}

			break;
		}
		case BFW::Rasterizer::_HigherDepthTestingType:
		{
			if (_Depth <= (*_FBODepth)[_YPos][_XPos])
			{
				return;
			}

			break;
		}
		case BFW::Rasterizer::_HigherOrEqualDepthTestingType:
		{
			if (_Depth < (*_FBODepth)[_YPos][_XPos])
			{
				return;
			}

			break;
		}
		default:
		{
			break;
		}
		}

		(*_FBODepth)[_YPos][_XPos] = _Depth;
	}

	if (_FBOColorSDR)
	{
		BFW::Math::Vec4 _OldColor = BFW::Math::Vec4(0.0f, 0.0f, 0.0f, 1.0f);

		for (size_t _Channel = 0; _Channel < (*_FBOColorSDR).GetChannelsCount(); _Channel++)
		{
			_OldColor[_Channel] = (float)((*_FBOColorSDR)[_YPos][_XPos * (*_FBOColorSDR).GetChannelsCount() + _Channel]) / 255.0f;
		}

		switch (_BlendingType)
		{
		case BFW::Rasterizer::_AlphaBlendingType:
		{
			_Color = BFW::Math::Vec4(BFW::Math::Vec3::Mix(_OldColor, _Color, _Color.w), _Color.w + _OldColor.w * (1.0f - _Color.w));
			break;
		}
		case BFW::Rasterizer::_AdditiveBlendingType:
		{
			_Color = BFW::Math::Vec4(_OldColor + _Color * _Color.w, _OldColor.w + _Color.w * _Color.w);
			break;
		}
		default:
		{
			break;
		}
		}

		for (size_t _Channel = 0; _Channel < (*_FBOColorSDR).GetChannelsCount(); _Channel++)
		{
			(*_FBOColorSDR)[_YPos][_XPos * (*_FBOColorSDR).GetChannelsCount() + _Channel] = (uint8_t)(BFW::Math::Clamp(_Color[_Channel], 0.0f, 1.0f) * 255.0f);
		}
	}

	if (_FBOColorHDR)
	{
		BFW::Math::Vec4 _OldColor = BFW::Math::Vec4(0.0f, 0.0f, 0.0f, 1.0f);

		for (size_t _Channel = 0; _Channel < (*_FBOColorHDR).GetChannelsCount(); _Channel++)
		{
			_OldColor[_Channel] = (*_FBOColorHDR)[_YPos][_XPos * (*_FBOColorHDR).GetChannelsCount() + _Channel];
		}

		switch (_BlendingType)
		{
		case BFW::Rasterizer::_AlphaBlendingType:
		{
			_Color = BFW::Math::Vec4(BFW::Math::Vec3::Mix(_OldColor, _Color, _Color.w), _Color.w + _OldColor.w * (1.0f - _Color.w));
			break;
		}
		case BFW::Rasterizer::_AdditiveBlendingType:
		{
			_Color = BFW::Math::Vec4(_OldColor + _Color * _Color.w, _OldColor.w + _Color.w * _Color.w);
			break;
		}
		default:
		{
			break;
		}
		}

		for (size_t _Channel = 0; _Channel < (*_FBOColorHDR).GetChannelsCount(); _Channel++)
		{
			(*_FBOColorHDR)[_YPos][_XPos * (*_FBOColorHDR).GetChannelsCount() + _Channel] = _Color[_Channel];
		}
	}
}

template <typename Base, typename T> requires std::derived_from<T, BFW::Rasterizer::Storage<Base>> static void DriverDeleteAllFromContext(BFW::Trie<BFW::SharedPointer<T>>& _Objects, BFW::Vector<uint64_t>& _ObjectsGUIDs, BFW::SharedPointer<BFW::Rasterizer::ContextStorage>* _Context)
{
	for (size_t _Index = 0; _Index < _ObjectsGUIDs.GetSize(); _Index++)
	{
		_Objects[BFW_TO_STRING(_ObjectsGUIDs[_Index]).c_str()]->Mutex->lock();
		if (_Objects[BFW_TO_STRING(_ObjectsGUIDs[_Index]).c_str()]->Owner == (BFW::Rasterizer::ContextStorage*)(*_Context))
		{
			_Objects[BFW_TO_STRING(_ObjectsGUIDs[_Index]).c_str()]->Mutex->unlock();
			BFW::GUID::Release(_ObjectsGUIDs[_Index]);
			_Objects.Erase(BFW_TO_STRING(_ObjectsGUIDs[_Index]).c_str());
			_ObjectsGUIDs.Erase(_Index);
			_Index--;
			continue;
		}
		_Objects[BFW_TO_STRING(_ObjectsGUIDs[_Index]).c_str()]->Mutex->unlock();
	}
}

template <typename Base, typename T> requires std::derived_from<T, BFW::Rasterizer::Storage<Base>> static void DriverMoveAllFromContext(BFW::Trie<BFW::SharedPointer<T>>& _Objects, BFW::Vector<uint64_t>& _ObjectsGUIDs, BFW::SharedPointer<BFW::Rasterizer::ContextStorage>* _Context, BFW::Rasterizer::Storage<BFW::Rasterizer::Context>* _NewOwner)
{
	for (size_t _Index = 0; _Index < _ObjectsGUIDs.GetSize(); _Index++)
	{
		_Objects[BFW_TO_STRING(_ObjectsGUIDs[_Index]).c_str()]->Mutex->lock();
		if (_Objects[BFW_TO_STRING(_ObjectsGUIDs[_Index]).c_str()]->Owner == (BFW::Rasterizer::ContextStorage*)(*_Context))
		{
			_Objects[BFW_TO_STRING(_ObjectsGUIDs[_Index]).c_str()]->Owner = _NewOwner;
		}
		_Objects[BFW_TO_STRING(_ObjectsGUIDs[_Index]).c_str()]->Mutex->unlock();
	}
}

template <> void DriverMoveAllFromContext<BFW::Rasterizer::Context, BFW::Rasterizer::ContextStorage>(BFW::Trie<BFW::SharedPointer<BFW::Rasterizer::ContextStorage>>& _Objects, BFW::Vector<uint64_t>& _ObjectsGUIDs, BFW::SharedPointer<BFW::Rasterizer::ContextStorage>* _Context, BFW::Rasterizer::Storage<BFW::Rasterizer::Context>* _NewOwner)
{
	for (size_t _Index = 0; _Index < _ObjectsGUIDs.GetSize(); _Index++)
	{
		if (_Context == &_Objects[BFW_TO_STRING(_ObjectsGUIDs[_Index]).c_str()])
		{
			continue;
		}

		_Objects[BFW_TO_STRING(_ObjectsGUIDs[_Index]).c_str()]->Mutex->lock();
		if (_Objects[BFW_TO_STRING(_ObjectsGUIDs[_Index]).c_str()]->Owner == (BFW::Rasterizer::ContextStorage*)(*_Context))
		{
			_Objects[BFW_TO_STRING(_ObjectsGUIDs[_Index]).c_str()]->Owner = _NewOwner;
		}
		_Objects[BFW_TO_STRING(_ObjectsGUIDs[_Index]).c_str()]->Mutex->unlock();
	}
}



BFW::Rasterizer::VertexBuffer::VertexBuffer() : DataVector()
{

}

BFW::Rasterizer::VertexBuffer::VertexBuffer(const VertexBuffer& _Other) : DataVector(_Other.DataVector)
{

}

BFW::Rasterizer::VertexBuffer::VertexBuffer(VertexBuffer&& _Other) noexcept : DataVector((Vector<uint8_t>&&)(_Other.DataVector))
{

}

BFW::Rasterizer::VertexBuffer::~VertexBuffer()
{

}

void BFW::Rasterizer::VertexBuffer::Data(const size_t _Size, const uint8_t* _Data)
{
	DataVector = Vector<uint8_t>(_Size);

	if (!_Data)
	{
		return;
	}

	for (size_t _Index = 0; _Index < _Size; _Index++)
	{
		DataVector[_Index] = _Data[_Index];
	}
}

void BFW::Rasterizer::VertexBuffer::SubData(const size_t _Offset, const size_t _Size, const uint8_t* _Data)
{
	if (_Offset + _Size > DataVector.GetSize() || !_Data)
	{
		LastError = true;
		return;
	}

	for (size_t _Index = 0; _Index < _Size; _Index++)
	{
		DataVector[_Index + _Offset] = _Data[_Index];
	}
}

BFW::Rasterizer::VertexBuffer& BFW::Rasterizer::VertexBuffer::operator= (const VertexBuffer& _Other)
{
	if (this == &_Other)
	{
		return *this;
	}

	DataVector = _Other.DataVector;

	return *this;
}

BFW::Rasterizer::VertexBuffer& BFW::Rasterizer::VertexBuffer::operator= (VertexBuffer&& _Other) noexcept
{
	if (this == &_Other)
	{
		return *this;
	}

	DataVector = (Vector<uint8_t>&&)(_Other.DataVector);

	return *this;
}



BFW::Rasterizer::IndexBuffer::IndexBuffer() : DataVector()
{

}

BFW::Rasterizer::IndexBuffer::IndexBuffer(const IndexBuffer& _Other) : DataVector(_Other.DataVector)
{

}

BFW::Rasterizer::IndexBuffer::IndexBuffer(IndexBuffer&& _Other) noexcept : DataVector((Vector<uint32_t>&&)(_Other.DataVector))
{

}

BFW::Rasterizer::IndexBuffer::~IndexBuffer()
{

}

void BFW::Rasterizer::IndexBuffer::Data(const size_t _Size, const uint32_t* _Data)
{
	DataVector = Vector<uint32_t>(_Size);

	if (!_Data)
	{
		return;
	}

	for (size_t _Index = 0; _Index < _Size; _Index++)
	{
		DataVector[_Index] = _Data[_Index];
	}
}

void BFW::Rasterizer::IndexBuffer::SubData(const size_t _Offset, const size_t _Size, const uint32_t* _Data)
{
	if (_Offset + _Size > DataVector.GetSize() || !_Data)
	{
		LastError = true;
		return;
	}

	for (size_t _Index = 0; _Index < _Size; _Index++)
	{
		DataVector[_Index + _Offset] = _Data[_Index];
	}
}

BFW::Rasterizer::IndexBuffer& BFW::Rasterizer::IndexBuffer::operator= (const IndexBuffer& _Other)
{
	if (this == &_Other)
	{
		return *this;
	}

	DataVector = _Other.DataVector;

	return *this;
}

BFW::Rasterizer::IndexBuffer& BFW::Rasterizer::IndexBuffer::operator= (IndexBuffer&& _Other) noexcept
{
	if (this == &_Other)
	{
		return *this;
	}

	DataVector = (Vector<uint32_t>&&)(_Other.DataVector);

	return *this;
}



BFW::Rasterizer::UniformBuffer::UniformBuffer() : DataVector()
{

}

BFW::Rasterizer::UniformBuffer::UniformBuffer(const UniformBuffer& _Other) : DataVector(_Other.DataVector)
{

}

BFW::Rasterizer::UniformBuffer::UniformBuffer(UniformBuffer&& _Other) noexcept : DataVector((Vector<uint8_t>&&)(_Other.DataVector))
{

}

BFW::Rasterizer::UniformBuffer::~UniformBuffer()
{

}

void BFW::Rasterizer::UniformBuffer::Data(const size_t _Size, const uint8_t* _Data)
{
	DataVector = Vector<uint8_t>(_Size);

	if (!_Data)
	{
		return;
	}

	for (size_t _Index = 0; _Index < _Size; _Index++)
	{
		DataVector[_Index] = _Data[_Index];
	}
}

void BFW::Rasterizer::UniformBuffer::SubData(const size_t _Offset, const size_t _Size, const uint8_t* _Data)
{
	if (_Offset + _Size > DataVector.GetSize() || !_Data)
	{
		LastError = true;
		return;
	}

	for (size_t _Index = 0; _Index < _Size; _Index++)
	{
		DataVector[_Index + _Offset] = _Data[_Index];
	}
}

const uint8_t* BFW::Rasterizer::UniformBuffer::GetData() const
{
	return DataVector.GetData();
}

BFW::Rasterizer::UniformBuffer& BFW::Rasterizer::UniformBuffer::operator= (const UniformBuffer& _Other)
{
	if (this == &_Other)
	{
		return *this;
	}

	DataVector = _Other.DataVector;

	return *this;
}

BFW::Rasterizer::UniformBuffer& BFW::Rasterizer::UniformBuffer::operator= (UniformBuffer&& _Other) noexcept
{
	if (this == &_Other)
	{
		return *this;
	}

	DataVector = (Vector<uint8_t>&&)(_Other.DataVector);

	return *this;
}



BFW::Rasterizer::VertexArrayEntry::VertexArrayEntry() : VBO(nullptr), Count(0), DataType(_FloatDataType), Normalize(false), Stride(0), Offset(0)
{

}

BFW::Rasterizer::VertexArrayEntry::VertexArrayEntry(const VertexBuffer* _VBO, const size_t _Count, const uint8_t _DataType, const bool _Normalize, const size_t _Stride, const size_t _Offset) : VBO(_VBO), Count(_Count), DataType(_DataType), Normalize(_Normalize), Stride(_Stride), Offset(_Offset)
{

}

BFW::Rasterizer::VertexArrayEntry::VertexArrayEntry(VertexArrayEntry&& _Other) noexcept : VBO(_Other.VBO), Count(_Other.Count), DataType(_Other.DataType), Normalize(_Other.Normalize), Stride(_Other.Stride), Offset(_Other.Offset)
{
	_Other.VBO = nullptr;
	_Other.Count = 0;
	_Other.DataType = _FloatDataType;
	_Other.Normalize = false;
	_Other.Stride = 0;
	_Other.Offset = 0;
}

BFW::Rasterizer::VertexArrayEntry& BFW::Rasterizer::VertexArrayEntry::operator= (VertexArrayEntry&& _Other) noexcept
{
	if (this == &_Other)
	{
		return *this;
	}

	VBO = _Other.VBO;
	Count = _Other.Count;
	DataType = _Other.DataType;
	Normalize = _Other.Normalize;
	Stride = _Other.Stride;
	Offset = _Other.Offset;

	_Other.VBO = nullptr;
	_Other.Count = 0;
	_Other.DataType = _FloatDataType;
	_Other.Normalize = false;
	_Other.Stride = 0;
	_Other.Offset = 0;

	return *this;
}



BFW::Rasterizer::VertexArray::VertexArray() : IBO(nullptr), EnabledEntries(), Entries()
{

}

BFW::Rasterizer::VertexArray::VertexArray(const VertexArray& _Other) : IBO(_Other.IBO), EnabledEntries(_Other.EnabledEntries), Entries(_Other.Entries)
{

}

BFW::Rasterizer::VertexArray::VertexArray(VertexArray&& _Other) noexcept : IBO(_Other.IBO), EnabledEntries((Vector<bool>&&)(_Other.EnabledEntries)), Entries((Vector<VertexArrayEntry>&&)(_Other.Entries))
{
	_Other.IBO = nullptr;
}

BFW::Rasterizer::VertexArray::~VertexArray()
{

}

void BFW::Rasterizer::VertexArray::EnableAttribute(const size_t _Index)
{
	size_t _CurrentSize = EnabledEntries.GetSize();

	EnabledEntries.Reserve(_Index + 1);
	Entries.Reserve(_Index + 1);

	for (size_t _ForIndex = _CurrentSize; _ForIndex < _Index + 1; _ForIndex++)
	{
		EnabledEntries.PushBack(false);
		Entries.EmplaceBack(VertexArrayEntry());
	}

	EnabledEntries[_Index] = true;
}

void BFW::Rasterizer::VertexArray::DisableAttribute(const size_t _Index)
{
	if (_Index >= EnabledEntries.GetSize())
	{
		return;
	}

	EnabledEntries[_Index] = false;
}

void BFW::Rasterizer::VertexArray::AttributePointer(const size_t _Index, const VertexArrayEntry& _Entry)
{
	Vector<size_t> _Sizes = { 4, 1, 1, 2, 2, 4, 4, 8, 8 };

	if (!_Entry.VBO || !_Entry.Count || _Entry.Count > 4 || _Entry.DataType > _64BitUnsignedIntDataType || _Entry.Stride < _Entry.Offset + _Entry.Count * _Sizes[_Entry.DataType])
	{
		LastError = true;
		return;
	}

	size_t _CurrentSize = EnabledEntries.GetSize();

	EnabledEntries.Reserve(_Index + 1);
	Entries.Reserve(_Index + 1);

	for (size_t _ForIndex = _CurrentSize; _ForIndex < _Index + 1; _ForIndex++)
	{
		EnabledEntries.PushBack(false);
		Entries.EmplaceBack(VertexArrayEntry());
	}

	Entries[_Index] = _Entry;
}

void BFW::Rasterizer::VertexArray::BindIBO(const IndexBuffer* _IBO)
{
	IBO = _IBO;
}

BFW::Rasterizer::VertexArray& BFW::Rasterizer::VertexArray::operator= (const VertexArray& _Other)
{
	if (this == &_Other)
	{
		return *this;
	}

	IBO = _Other.IBO;
	EnabledEntries = _Other.EnabledEntries;
	Entries = _Other.Entries;

	return *this;
}

BFW::Rasterizer::VertexArray& BFW::Rasterizer::VertexArray::operator= (VertexArray&& _Other) noexcept
{
	if (this == &_Other)
	{
		return *this;
	}

	IBO = _Other.IBO;
	EnabledEntries = (Vector<bool>&&)(_Other.EnabledEntries);
	Entries = (Vector<VertexArrayEntry>&&)(_Other.Entries);

	_Other.IBO = nullptr;

	return *this;
}



BFW::Rasterizer::Vertex::Vertex() : Position(), Varyings(), Flats()
{

}

BFW::Rasterizer::Vertex::Vertex(const Vertex& _Other) : Position(_Other.Position), Varyings(_Other.Varyings), Flats(_Other.Flats)
{

}

BFW::Rasterizer::Vertex::Vertex(Vertex&& _Other) noexcept : Position((Math::Vec4&&)(_Other.Position)), Varyings((UniquePointer<float>&&)(_Other.Varyings)), Flats((UniquePointer<uint8_t>&&)(_Other.Flats))
{

}

BFW::Rasterizer::Vertex::~Vertex()
{

}

BFW::Rasterizer::Vertex& BFW::Rasterizer::Vertex::MixThis(const Vertex& _AVertex, const Vertex& _BVertex, const float _Percentage)
{
	if (_AVertex.Varyings.GetSize() != _BVertex.Varyings.GetSize() || _AVertex.Flats.GetSize() != _BVertex.Flats.GetSize() || Varyings.GetSize() != _AVertex.Varyings.GetSize() || Flats.GetSize() != _AVertex.Flats.GetSize())
	{
		throw nullptr;
	}

	for (size_t _Index = 0; _Index < 4; _Index++)
	{
		Position[_Index] = _AVertex.Position[_Index] * (1.0f - _Percentage) + _BVertex.Position[_Index] * _Percentage;
	}

	for (size_t _Index = 0; _Index < _AVertex.Varyings.GetSize(); _Index++)
	{
		Varyings[_Index] = _AVertex.Varyings[_Index] * (1.0f - _Percentage) + _BVertex.Varyings[_Index] * _Percentage;
	}

	return *this;
}

const BFW::Rasterizer::Vertex BFW::Rasterizer::Vertex::operator* (const float _Value) const
{
	Vertex _Result = *this;

	for (size_t _Chanel = 0; _Chanel < 4; _Chanel++)
	{
		_Result.Position[_Chanel] *= _Value;
	}

	for (size_t _Index = 0; _Index < _Result.Varyings.GetSize(); _Index++)
	{
		_Result.Varyings[_Index] *= _Value;
	}

	return _Result;
}

BFW::Rasterizer::Vertex& BFW::Rasterizer::Vertex::operator*= (const float _Value)
{
	for (size_t _Chanel = 0; _Chanel < 4; _Chanel++)
	{
		Position[_Chanel] *= _Value;
	}

	for (size_t _Index = 0; _Index < Varyings.GetSize(); _Index++)
	{
		Varyings[_Index] *= _Value;
	}

	return *this;
}

const BFW::Rasterizer::Vertex BFW::Rasterizer::Vertex::operator/ (const float _Value) const
{
	Vertex _Result = *this;

	for (size_t _Chanel = 0; _Chanel < 4; _Chanel++)
	{
		_Result.Position[_Chanel] /= _Value;
	}

	for (size_t _Index = 0; _Index < _Result.Varyings.GetSize(); _Index++)
	{
		_Result.Varyings[_Index] /= _Value;
	}

	return _Result;
}

BFW::Rasterizer::Vertex& BFW::Rasterizer::Vertex::operator/= (const float _Value)
{
	for (size_t _Chanel = 0; _Chanel < 4; _Chanel++)
	{
		Position[_Chanel] /= _Value;
	}

	for (size_t _Index = 0; _Index < Varyings.GetSize(); _Index++)
	{
		Varyings[_Index] /= _Value;
	}

	return *this;
}

BFW::Rasterizer::Vertex& BFW::Rasterizer::Vertex::operator= (const Vertex& _Other)
{
	if (this == &_Other)
	{
		return *this;
	}

	Position = _Other.Position;
	Varyings = _Other.Varyings;
	Flats = _Other.Flats;

	return *this;
}

BFW::Rasterizer::Vertex& BFW::Rasterizer::Vertex::operator= (Vertex&& _Other) noexcept
{
	if (this == &_Other)
	{
		return *this;
	}

	Position = (Math::Vec4&&)(_Other.Position);
	Varyings = (UniquePointer<float>&&)(_Other.Varyings);
	Flats = (UniquePointer<uint8_t>&&)(_Other.Flats);

	return *this;
}

const BFW::Rasterizer::Vertex BFW::Rasterizer::Vertex::Mix(const Vertex& _AVertex, const Vertex& _BVertex, const float _Percentage)
{
	if (_AVertex.Varyings.GetSize() != _BVertex.Varyings.GetSize() || _AVertex.Flats.GetSize() != _BVertex.Flats.GetSize())
	{
		throw nullptr;
	}

	Vertex _Result = _AVertex;

	for (size_t _Index = 0; _Index < 4; _Index++)
	{
		_Result.Position[_Index] = _AVertex.Position[_Index] * (1.0f - _Percentage) + _BVertex.Position[_Index] * _Percentage;
	}

	for (size_t _Index = 0; _Index < _AVertex.Varyings.GetSize(); _Index++)
	{
		_Result.Varyings[_Index] = _AVertex.Varyings[_Index] * (1.0f - _Percentage) + _BVertex.Varyings[_Index] * _Percentage;
	}

	return _Result;
}



BFW::Rasterizer::GeometryShaderOutput::GeometryShaderOutput() : EmittedVertices(), EmittedPrimitives()
{

}

BFW::Rasterizer::GeometryShaderOutput::GeometryShaderOutput(const GeometryShaderOutput& _Other) : EmittedVertices(_Other.EmittedVertices), EmittedPrimitives(_Other.EmittedPrimitives)
{

}

BFW::Rasterizer::GeometryShaderOutput::GeometryShaderOutput(GeometryShaderOutput&& _Other) noexcept : EmittedVertices((Vector<Vertex>&&)(_Other.EmittedVertices)), EmittedPrimitives((Vector<size_t>&&)(_Other.EmittedPrimitives))
{

}

BFW::Rasterizer::GeometryShaderOutput::~GeometryShaderOutput()
{

}

void BFW::Rasterizer::GeometryShaderOutput::EmitVertex(const Vertex& _Vertex)
{
	EmittedVertices.PushBack(_Vertex);
}

void BFW::Rasterizer::GeometryShaderOutput::EndPrimitive()
{
	EmittedPrimitives.PushBack(EmittedVertices.GetSize());
}

BFW::Rasterizer::GeometryShaderOutput& BFW::Rasterizer::GeometryShaderOutput::operator= (const GeometryShaderOutput& _Other)
{
	if (this == &_Other)
	{
		return *this;
	}

	EmittedVertices = _Other.EmittedVertices;
	EmittedPrimitives = _Other.EmittedPrimitives;

	return *this;
}

BFW::Rasterizer::GeometryShaderOutput& BFW::Rasterizer::GeometryShaderOutput::operator= (GeometryShaderOutput&& _Other) noexcept
{
	if (this == &_Other)
	{
		return *this;
	}

	EmittedVertices = (Vector<Vertex>&&)(_Other.EmittedVertices);
	EmittedPrimitives = (Vector<size_t>&&)(_Other.EmittedPrimitives);

	return *this;
}



BFW::Rasterizer::Uniform::Uniform() : Floats(), Ints(), UInts(), UInt64(0)
{
	for (size_t _Index = 0; _Index < 16; _Index++)
	{
		Floats[_Index] = 0.0f;
	}

	for (size_t _Index = 0; _Index < 4; _Index++)
	{
		Ints[_Index] = 0;
	}

	for (size_t _Index = 0; _Index < 4; _Index++)
	{
		UInts[_Index] = 0;
	}
}

BFW::Rasterizer::Uniform::Uniform(const Uniform& _Other) : Floats(), Ints(), UInts(), UInt64(_Other.UInt64)
{
	for (size_t _Index = 0; _Index < 16; _Index++)
	{
		Floats[_Index] = _Other.Floats[_Index];
	}

	for (size_t _Index = 0; _Index < 4; _Index++)
	{
		Ints[_Index] = _Other.Ints[_Index];
	}

	for (size_t _Index = 0; _Index < 4; _Index++)
	{
		UInts[_Index] = _Other.UInts[_Index];
	}
}

BFW::Rasterizer::Uniform::Uniform(Uniform&& _Other) noexcept : Floats(), Ints(), UInts(), UInt64(_Other.UInt64)
{
	for (size_t _Index = 0; _Index < 16; _Index++)
	{
		Floats[_Index] = _Other.Floats[_Index];
		_Other.Floats[_Index] = 0.0f;
	}

	for (size_t _Index = 0; _Index < 4; _Index++)
	{
		Ints[_Index] = _Other.Ints[_Index];
		_Other.Ints[_Index] = 0;
	}

	for (size_t _Index = 0; _Index < 4; _Index++)
	{
		UInts[_Index] = _Other.UInts[_Index];
		_Other.UInts[_Index] = 0;
	}

	_Other.UInt64 = 0;
}

BFW::Rasterizer::Uniform::~Uniform()
{

}

void BFW::Rasterizer::Uniform::Set1f(const float _XVal)
{
	Floats[0] = _XVal;
}

void BFW::Rasterizer::Uniform::Set2f(const float _XVal, const float _YVal)
{
	Floats[0] = _XVal;
	Floats[1] = _YVal;
}

void BFW::Rasterizer::Uniform::Set3f(const float _XVal, const float _YVal, const float _ZVal)
{
	Floats[0] = _XVal;
	Floats[1] = _YVal;
	Floats[2] = _ZVal;
}

void BFW::Rasterizer::Uniform::Set4f(const float _XVal, const float _YVal, const float _ZVal, const float _WVal)
{
	Floats[0] = _XVal;
	Floats[1] = _YVal;
	Floats[2] = _ZVal;
	Floats[3] = _WVal;
}

void BFW::Rasterizer::Uniform::Set1i(const int32_t _XVal)
{
	Ints[0] = _XVal;
}

void BFW::Rasterizer::Uniform::Set2i(const int32_t _XVal, const int32_t _YVal)
{
	Ints[0] = _XVal;
	Ints[1] = _YVal;
}

void BFW::Rasterizer::Uniform::Set3i(const int32_t _XVal, const int32_t _YVal, const int32_t _ZVal)
{
	Ints[0] = _XVal;
	Ints[1] = _YVal;
	Ints[2] = _ZVal;
}

void BFW::Rasterizer::Uniform::Set4i(const int32_t _XVal, const int32_t _YVal, const int32_t _ZVal, const int32_t _WVal)
{
	Ints[0] = _XVal;
	Ints[1] = _YVal;
	Ints[2] = _ZVal;
	Ints[3] = _WVal;
}

void BFW::Rasterizer::Uniform::Set1ui(const uint32_t _XVal)
{
	UInts[0] = _XVal;
}

void BFW::Rasterizer::Uniform::Set2ui(const uint32_t _XVal, const uint32_t _YVal)
{
	UInts[0] = _XVal;
	UInts[1] = _YVal;
}

void BFW::Rasterizer::Uniform::Set3ui(const uint32_t _XVal, const uint32_t _YVal, const uint32_t _ZVal)
{
	UInts[0] = _XVal;
	UInts[1] = _YVal;
	UInts[2] = _ZVal;
}

void BFW::Rasterizer::Uniform::Set4ui(const uint32_t _XVal, const uint32_t _YVal, const uint32_t _ZVal, const uint32_t _WVal)
{
	UInts[0] = _XVal;
	UInts[1] = _YVal;
	UInts[2] = _ZVal;
	UInts[3] = _WVal;
}

void BFW::Rasterizer::Uniform::Set2m(const float* _Data)
{
	for (size_t _Index = 0; _Index < 4; _Index++)
	{
		Floats[_Index] = _Data[_Index];
	}
}

void BFW::Rasterizer::Uniform::Set3m(const float* _Data)
{
	for (size_t _Index = 0; _Index < 9; _Index++)
	{
		Floats[_Index] = _Data[_Index];
	}
}

void BFW::Rasterizer::Uniform::Set4m(const float* _Data)
{
	for (size_t _Index = 0; _Index < 16; _Index++)
	{
		Floats[_Index] = _Data[_Index];
	}
}

void BFW::Rasterizer::Uniform::Setui64(const uint64_t _UInt64)
{
	UInt64 = _UInt64;
}

const float& BFW::Rasterizer::Uniform::Get1f() const
{
	return *Floats;
}

const BFW::Math::Vec2& BFW::Rasterizer::Uniform::Get2f() const
{
	return *(Math::Vec2*)(Floats);
}

const BFW::Math::Vec3& BFW::Rasterizer::Uniform::Get3f() const
{
	return *(Math::Vec3*)(Floats);
}

const BFW::Math::Vec4& BFW::Rasterizer::Uniform::Get4f() const
{
	return *(Math::Vec4*)(Floats);
}

const int32_t& BFW::Rasterizer::Uniform::Get1i() const
{
	return *Ints;
}

const int32_t* BFW::Rasterizer::Uniform::Get2i() const
{
	return Ints;
}

const int32_t* BFW::Rasterizer::Uniform::Get3i() const
{
	return Ints;
}

const int32_t* BFW::Rasterizer::Uniform::Get4i() const
{
	return Ints;
}

const uint32_t& BFW::Rasterizer::Uniform::Get1ui() const
{
	return *UInts;
}

const uint32_t* BFW::Rasterizer::Uniform::Get2ui() const
{
	return UInts;
}

const uint32_t* BFW::Rasterizer::Uniform::Get3ui() const
{
	return UInts;
}

const uint32_t* BFW::Rasterizer::Uniform::Get4ui() const
{
	return UInts;
}

const BFW::Math::Mat2& BFW::Rasterizer::Uniform::Get2m() const
{
	return *(Math::Mat2*)(Floats);
}

const BFW::Math::Mat3& BFW::Rasterizer::Uniform::Get3m() const
{
	return *(Math::Mat3*)(Floats);
}

const BFW::Math::Mat4& BFW::Rasterizer::Uniform::Get4m() const
{
	return *(Math::Mat4*)(Floats);
}

const uint64_t& BFW::Rasterizer::Uniform::Getui64() const
{
	return UInt64;
}

BFW::Rasterizer::Uniform& BFW::Rasterizer::Uniform::operator= (const Uniform& _Other)
{
	if (this == &_Other)
	{
		return *this;
	}

	for (size_t _Index = 0; _Index < 16; _Index++)
	{
		Floats[_Index] = _Other.Floats[_Index];
	}

	for (size_t _Index = 0; _Index < 4; _Index++)
	{
		Ints[_Index] = _Other.Ints[_Index];
	}

	for (size_t _Index = 0; _Index < 4; _Index++)
	{
		UInts[_Index] = _Other.UInts[_Index];
	}

	UInt64 = _Other.UInt64;

	return *this;
}

BFW::Rasterizer::Uniform& BFW::Rasterizer::Uniform::operator= (Uniform&& _Other) noexcept
{
	if (this == &_Other)
	{
		return *this;
	}

	for (size_t _Index = 0; _Index < 16; _Index++)
	{
		Floats[_Index] = _Other.Floats[_Index];
		_Other.Floats[_Index] = 0.0f;
	}

	for (size_t _Index = 0; _Index < 4; _Index++)
	{
		Ints[_Index] = _Other.Ints[_Index];
		_Other.Ints[_Index] = 0;
	}

	for (size_t _Index = 0; _Index < 4; _Index++)
	{
		UInts[_Index] = _Other.UInts[_Index];
		_Other.UInts[_Index] = 0;
	}

	UInt64 = _Other.UInt64;
	_Other.UInt64 = 0;

	return *this;
}



BFW::Rasterizer::Program::Program() :
	VertexShader(nullptr), GeometryShader(nullptr), FragmentShader(nullptr),
	ThreadsCountVertexShader(0), ThreadsCountGeometryShader(0), ThreadsCountFragmentShader(0),
	GeometryShaderInShapeType(_TriangleShapeType), GeometryShaderOutShapeType(_TriangleShapeType),
	VaryingsVertexToGeometry(0), FlatsVertexToGeometry(0),
	VaryingsGeometryToFragment(0), FlatsGeometryToFragment(0),
	UniformBlocks(), Uniforms(), UniformBlockBindings()
{

}

BFW::Rasterizer::Program::Program(const VertexShaderFnc _VertexShader, const GeometryShaderFnc _GeometryShader, const FragmentShaderFnc _FragmentShader, const size_t _ThreadsCountVertexShader, const size_t _ThreadsCountGeometryShader, const size_t _ThreadsCountFragmentShader, const uint8_t _GeometryShaderInShapeType, const uint8_t _GeometryShaderOutShapeType, const size_t _VaryingsVertexToGeometry, const size_t _FlatsVertexToGeometry, const size_t _VaryingsGeometryToFragment, const size_t _FlatsGeometryToFragment, const Vector<BFW_STRING_TYPE_A>& _UniformBlocks) :
	VertexShader(_VertexShader), GeometryShader(_GeometryShader), FragmentShader(_FragmentShader),
	ThreadsCountVertexShader(_ThreadsCountVertexShader), ThreadsCountGeometryShader(_ThreadsCountGeometryShader), ThreadsCountFragmentShader(_ThreadsCountFragmentShader),
	GeometryShaderInShapeType(_GeometryShaderInShapeType), GeometryShaderOutShapeType(_GeometryShaderOutShapeType),
	VaryingsVertexToGeometry(_VaryingsVertexToGeometry), FlatsVertexToGeometry(_FlatsVertexToGeometry),
	VaryingsGeometryToFragment(_VaryingsGeometryToFragment), FlatsGeometryToFragment(_FlatsGeometryToFragment),
	UniformBlocks(_UniformBlocks), Uniforms(), UniformBlockBindings()
{

}

BFW::Rasterizer::Program::Program(const Program& _Other) :
	VertexShader(_Other.VertexShader), GeometryShader(_Other.GeometryShader), FragmentShader(_Other.FragmentShader),
	ThreadsCountVertexShader(_Other.ThreadsCountVertexShader), ThreadsCountGeometryShader(_Other.ThreadsCountGeometryShader), ThreadsCountFragmentShader(_Other.ThreadsCountFragmentShader),
	GeometryShaderInShapeType(_Other.GeometryShaderInShapeType), GeometryShaderOutShapeType(_Other.GeometryShaderOutShapeType),
	VaryingsVertexToGeometry(_Other.VaryingsVertexToGeometry), FlatsVertexToGeometry(_Other.FlatsVertexToGeometry),
	VaryingsGeometryToFragment(_Other.VaryingsGeometryToFragment), FlatsGeometryToFragment(_Other.FlatsGeometryToFragment),
	UniformBlocks(_Other.UniformBlocks), Uniforms(_Other.Uniforms), UniformBlockBindings(_Other.UniformBlockBindings)
{

}

BFW::Rasterizer::Program::Program(Program&& _Other) noexcept :
	VertexShader(_Other.VertexShader), GeometryShader(_Other.GeometryShader), FragmentShader(_Other.FragmentShader),
	ThreadsCountVertexShader(_Other.ThreadsCountVertexShader), ThreadsCountGeometryShader(_Other.ThreadsCountGeometryShader), ThreadsCountFragmentShader(_Other.ThreadsCountFragmentShader),
	GeometryShaderInShapeType(_Other.GeometryShaderInShapeType), GeometryShaderOutShapeType(_Other.GeometryShaderOutShapeType),
	VaryingsVertexToGeometry(_Other.VaryingsVertexToGeometry), FlatsVertexToGeometry(_Other.FlatsVertexToGeometry),
	VaryingsGeometryToFragment(_Other.VaryingsGeometryToFragment), FlatsGeometryToFragment(_Other.FlatsGeometryToFragment),
	UniformBlocks((Vector<BFW_STRING_TYPE_A>&&)(_Other.UniformBlocks)), Uniforms((Trie<Uniform, BFW_CHAR_TYPE_A>&&)(_Other.Uniforms)), UniformBlockBindings((Trie<size_t, BFW_CHAR_TYPE_A>&&)(_Other.UniformBlockBindings))
{
	_Other.VertexShader = nullptr;
	_Other.GeometryShader = nullptr;
	_Other.FragmentShader = nullptr;
	_Other.ThreadsCountVertexShader = 0;
	_Other.ThreadsCountGeometryShader = 0;
	_Other.ThreadsCountFragmentShader = 0;
	_Other.GeometryShaderInShapeType = _TriangleShapeType;
	_Other.GeometryShaderOutShapeType = _TriangleShapeType;
	_Other.VaryingsVertexToGeometry = 0;
	_Other.FlatsVertexToGeometry = 0;
	_Other.VaryingsGeometryToFragment = 0;
	_Other.FlatsGeometryToFragment = 0;
}

BFW::Rasterizer::Program::~Program()
{

}

const bool BFW::Rasterizer::Program::IsValid() const
{
	if (!VertexShader || !FragmentShader || !ThreadsCountVertexShader || !ThreadsCountFragmentShader)
	{
		return false;
	}

	if (GeometryShader && (!ThreadsCountGeometryShader || (GeometryShaderInShapeType != _PointShapeType && GeometryShaderInShapeType != _LineShapeType && GeometryShaderInShapeType != _TriangleShapeType) || (GeometryShaderInShapeType == _PointShapeType && GeometryShaderOutShapeType != _PointShapeType) || (GeometryShaderInShapeType == _LineShapeType && GeometryShaderOutShapeType != _LineStripShapeType) || (GeometryShaderInShapeType == _TriangleShapeType && GeometryShaderOutShapeType != _TriangleStripShapeType)))
	{
		return false;
	}

	if (!GeometryShader && (VaryingsVertexToGeometry != VaryingsGeometryToFragment || FlatsVertexToGeometry != FlatsGeometryToFragment))
	{
		return false;
	}

	for (size_t _Index = 0; _Index < UniformBlocks.GetSize(); _Index++)
	{
		if (!UniformBlocks[_Index].size())
		{
			return false;
		}

		size_t _CharIndex = 0;

		while (UniformBlocks[_Index][_CharIndex] != '\0')
		{
			if (std::isspace((const unsigned BFW_CHAR_TYPE_A)(UniformBlocks[_Index][_CharIndex])))
			{
				return false;
			}

			_CharIndex++;
		}

		for (size_t _Index2 = 0; _Index2 < _Index; _Index2++)
		{
			if (UniformBlocks[_Index] == UniformBlocks[_Index2])
			{
				return false;
			}
		}
	}

	return true;
}

BFW::Rasterizer::Program& BFW::Rasterizer::Program::operator= (const Program& _Other)
{
	if (this == &_Other)
	{
		return *this;
	}

	VertexShader = _Other.VertexShader;
	GeometryShader = _Other.GeometryShader;
	FragmentShader = _Other.FragmentShader;
	ThreadsCountVertexShader = _Other.ThreadsCountVertexShader;
	ThreadsCountGeometryShader = _Other.ThreadsCountGeometryShader;
	ThreadsCountFragmentShader = _Other.ThreadsCountFragmentShader;
	GeometryShaderInShapeType = _Other.GeometryShaderInShapeType;
	GeometryShaderOutShapeType = _Other.GeometryShaderOutShapeType;
	VaryingsVertexToGeometry = _Other.VaryingsVertexToGeometry;
	FlatsVertexToGeometry = _Other.FlatsVertexToGeometry;
	VaryingsGeometryToFragment = _Other.VaryingsGeometryToFragment;
	FlatsGeometryToFragment = _Other.FlatsGeometryToFragment;
	UniformBlocks = _Other.UniformBlocks;
	Uniforms = _Other.Uniforms;
	UniformBlockBindings = _Other.UniformBlockBindings;

	return *this;
}

BFW::Rasterizer::Program& BFW::Rasterizer::Program::operator= (Program&& _Other) noexcept
{
	if (this == &_Other)
	{
		return *this;
	}

	VertexShader = _Other.VertexShader;
	GeometryShader = _Other.GeometryShader;
	FragmentShader = _Other.FragmentShader;
	ThreadsCountVertexShader = _Other.ThreadsCountVertexShader;
	ThreadsCountGeometryShader = _Other.ThreadsCountGeometryShader;
	ThreadsCountFragmentShader = _Other.ThreadsCountFragmentShader;
	GeometryShaderInShapeType = _Other.GeometryShaderInShapeType;
	GeometryShaderOutShapeType = _Other.GeometryShaderOutShapeType;
	VaryingsVertexToGeometry = _Other.VaryingsVertexToGeometry;
	FlatsVertexToGeometry = _Other.FlatsVertexToGeometry;
	VaryingsGeometryToFragment = _Other.VaryingsGeometryToFragment;
	FlatsGeometryToFragment = _Other.FlatsGeometryToFragment;
	UniformBlocks = (Vector<BFW_STRING_TYPE_A>&&)(_Other.UniformBlocks);
	Uniforms = (Trie<Uniform, BFW_CHAR_TYPE_A>&&)(_Other.Uniforms);
	UniformBlockBindings = (Trie<size_t, BFW_CHAR_TYPE_A>&&)(_Other.UniformBlockBindings);

	_Other.VertexShader = nullptr;
	_Other.GeometryShader = nullptr;
	_Other.FragmentShader = nullptr;
	_Other.ThreadsCountVertexShader = 0;
	_Other.ThreadsCountGeometryShader = 0;
	_Other.ThreadsCountFragmentShader = 0;
	_Other.GeometryShaderInShapeType = _TriangleShapeType;
	_Other.GeometryShaderOutShapeType = _TriangleShapeType;
	_Other.VaryingsVertexToGeometry = 0;
	_Other.FlatsVertexToGeometry = 0;
	_Other.VaryingsGeometryToFragment = 0;
	_Other.FlatsGeometryToFragment = 0;

	return *this;
}



BFW::Rasterizer::Texture::Texture()
{

}

BFW::Rasterizer::Texture::Texture(const Texture& _Other)
{

}

BFW::Rasterizer::Texture::Texture(Texture&& _Other) noexcept
{

}

BFW::Rasterizer::Texture::~Texture()
{

}

BFW::Rasterizer::Texture& BFW::Rasterizer::Texture::operator= (const Texture& _Other)
{
	if (this == &_Other)
	{
		return *this;
	}



	return *this;
}

BFW::Rasterizer::Texture& BFW::Rasterizer::Texture::operator= (Texture&& _Other) noexcept
{
	if (this == &_Other)
	{
		return *this;
	}



	return *this;
}



BFW::Rasterizer::TextureSDR::TextureSDR() : Texture(), TextureChain(), XFilteringType(_NearestFilteringType), YFilteringType(_NearestFilteringType), ZFilteringType(_NearestFilteringType), XWrappingType(_BlackWrappingType), YWrappingType(_BlackWrappingType), FilteringTypeSet(false), WrappingTypeSet(false)
{

}

BFW::Rasterizer::TextureSDR::TextureSDR(const TextureSDR& _Other) : Texture((const Texture&)(_Other)), TextureChain(_Other.TextureChain), XFilteringType(_Other.XFilteringType), YFilteringType(_Other.YFilteringType), ZFilteringType(_Other.ZFilteringType), XWrappingType(_Other.XWrappingType), YWrappingType(_Other.YWrappingType), FilteringTypeSet(_Other.FilteringTypeSet), WrappingTypeSet(_Other.WrappingTypeSet)
{

}

BFW::Rasterizer::TextureSDR::TextureSDR(TextureSDR&& _Other) noexcept : Texture((Texture&&)(_Other)), TextureChain((Vector<Assets::BitMap>&&)(_Other.TextureChain)), XFilteringType(_Other.XFilteringType), YFilteringType(_Other.YFilteringType), ZFilteringType(_Other.ZFilteringType), XWrappingType(_Other.XWrappingType), YWrappingType(_Other.YWrappingType), FilteringTypeSet(_Other.FilteringTypeSet), WrappingTypeSet(_Other.WrappingTypeSet)
{
	_Other.XFilteringType = _NearestFilteringType;
	_Other.YFilteringType = _NearestFilteringType;
	_Other.ZFilteringType = _NearestFilteringType;
	_Other.XWrappingType = _BlackWrappingType;
	_Other.YWrappingType = _BlackWrappingType;
	_Other.FilteringTypeSet = false;
	_Other.WrappingTypeSet = false;
}

BFW::Rasterizer::TextureSDR::~TextureSDR()
{

}

void BFW::Rasterizer::TextureSDR::Data(const size_t _Level, const size_t _Width, const size_t _Height, const size_t _ChannelsCount, const uint8_t* _Data)
{
	if (_Level > TextureChain.GetSize() || !_Width || !_Height || !_ChannelsCount || _ChannelsCount > 4 || (_Level > 0 && (TextureChain[_Level - 1].GetWidth() <= _Width || TextureChain[_Level - 1].GetHeight() <= _Height)) || (_Level + 1 < TextureChain.GetSize() && (TextureChain[_Level + 1].GetWidth() >= _Width || TextureChain[_Level + 1].GetHeight() >= _Height)))
	{
		LastError = true;
		return;
	}

	if (_Level == TextureChain.GetSize())
	{
		TextureChain.EmplaceBack(Assets::BitMap());
	}

	if (!TextureChain[_Level].Create(_Width, _Height, _ChannelsCount))
	{
		TextureChain.Clear();
		LastError = true;
		return;
	}

	if (!_Data)
	{
		return;
	}

	for (size_t _PositionY = 0; _PositionY < _Height; _PositionY++)
	{
		for (size_t _PositionX = 0; _PositionX < _Width; _PositionX++)
		{
			for (size_t _Channel = 0; _Channel < _ChannelsCount; _Channel++)
			{
				TextureChain[_Level][_PositionY][_PositionX * _ChannelsCount + _Channel] = _Data[(_PositionX + _PositionY * _Width) * _ChannelsCount + _Channel];
			}
		}
	}
}

void BFW::Rasterizer::TextureSDR::FilteringTypes(const uint8_t _XFilteringType, const uint8_t _YFilteringType, const uint8_t _ZFilteringType)
{
	if (_XFilteringType > _LinearFilteringType || _YFilteringType > _LinearFilteringType || _ZFilteringType > _LinearFilteringType)
	{
		LastError = true;
		return;
	}

	XFilteringType = _XFilteringType;
	YFilteringType = _YFilteringType;
	ZFilteringType = _ZFilteringType;
	FilteringTypeSet = true;
}

void BFW::Rasterizer::TextureSDR::WrappingTypes(const uint8_t _XWrappingType, const uint8_t _YWrappingType)
{
	if (_XWrappingType > _MirrorWrappingType || _YWrappingType > _MirrorWrappingType)
	{
		LastError = true;
		return;
	}

	XWrappingType = _XWrappingType;
	YWrappingType = _YWrappingType;
	WrappingTypeSet = true;
}

const BFW::Math::Vec4 BFW::Rasterizer::TextureSDR::Sample(const Math::Vec2& _TextureCoords, const float _MipLevel) const
{
	if (!TextureChain.GetSize() || !FilteringTypeSet || !WrappingTypeSet ||
		((_TextureCoords.x < 0.0f || _TextureCoords.x > 1.0f) && XWrappingType == _BlackWrappingType) ||
		((_TextureCoords.y < 0.0f || _TextureCoords.y > 1.0f) && YWrappingType == _BlackWrappingType))
	{
		return Math::Vec4(0.0f, 0.0f, 0.0f, 1.0f);
	}

	float _MipLevels[2] =
	{
		Math::Clamp(floorf(_MipLevel), 0.0f, (float)(TextureChain.GetSize() - 1)),
		Math::Clamp(floorf(_MipLevel) + 1.0f, 0.0f, (float)(TextureChain.GetSize() - 1))
	};

	Math::Vec2 _MipSizes[2] =
	{
		Math::Vec2((float)(TextureChain[(size_t)(floorf(_MipLevels[0] + 0.5f))].GetWidth()), (float)(TextureChain[(size_t)(floorf(_MipLevels[0] + 0.5f))].GetHeight())),
		Math::Vec2((float)(TextureChain[(size_t)(floorf(_MipLevels[1] + 0.5f))].GetWidth()), (float)(TextureChain[(size_t)(floorf(_MipLevels[1] + 0.5f))].GetHeight()))
	};

	Math::Vec2 _TexelSizes[2] =
	{
		Math::Vec2(1.0f / _MipSizes[0].x, 1.0f / _MipSizes[0].y),
		Math::Vec2(1.0f / _MipSizes[1].x, 1.0f / _MipSizes[1].y)
	};

	Math::Vec2 _LowTexelCoords[2] =
	{
		Math::Vec2((floorf(_TextureCoords.x * _MipSizes[0].x - 0.5f) + 0.5f) * _TexelSizes[0].x, (floorf(_TextureCoords.y * _MipSizes[0].y - 0.5f) + 0.5f) * _TexelSizes[0].y),
		Math::Vec2((floorf(_TextureCoords.x * _MipSizes[1].x - 0.5f) + 0.5f) * _TexelSizes[1].x, (floorf(_TextureCoords.y * _MipSizes[1].y - 0.5f) + 0.5f) * _TexelSizes[1].y)
	};

	Math::Vec4 _ColorXYZ[2][2][2];

	for (size_t _PositionZ = 0; _PositionZ < 2; _PositionZ++)
	{
		for (size_t _PositionY = 0; _PositionY < 2; _PositionY++)
		{
			for (size_t _PositionX = 0; _PositionX < 2; _PositionX++)
			{
				_ColorXYZ[_PositionX][_PositionY][_PositionZ] = SampleNearestSDR(TextureChain, WrapTextureCoords(Math::Vec2(_LowTexelCoords[_PositionZ].x + _TexelSizes[_PositionZ].x * (float)(_PositionX), _LowTexelCoords[_PositionZ].y + _TexelSizes[_PositionZ].y * (float)(_PositionY)), XWrappingType, YWrappingType), _MipLevels[_PositionZ]);
			}
		}
	}

	Math::Vec4 _ColorYZ[2][2];

	if (XFilteringType == _LinearFilteringType)
	{
		for (size_t _PositionZ = 0; _PositionZ < 2; _PositionZ++)
		{
			for (size_t _PositionY = 0; _PositionY < 2; _PositionY++)
			{
				_ColorYZ[_PositionY][_PositionZ] = Math::Vec4::Mix(_ColorXYZ[0][_PositionY][_PositionZ], _ColorXYZ[1][_PositionY][_PositionZ], (_TextureCoords.x - _LowTexelCoords[_PositionZ].x) / _TexelSizes[_PositionZ].x);
			}
		}
	}
	else
	{
		for (size_t _PositionZ = 0; _PositionZ < 2; _PositionZ++)
		{
			for (size_t _PositionY = 0; _PositionY < 2; _PositionY++)
			{
				_ColorYZ[_PositionY][_PositionZ] = (_TextureCoords.x - _LowTexelCoords[_PositionZ].x) / _TexelSizes[_PositionZ].x < 0.5f ? _ColorXYZ[0][_PositionY][_PositionZ] : _ColorXYZ[1][_PositionY][_PositionZ];
			}
		}
	}

	Math::Vec4 _ColorZ[2];

	if (YFilteringType == _LinearFilteringType)
	{
		for (size_t _PositionZ = 0; _PositionZ < 2; _PositionZ++)
		{
			_ColorZ[_PositionZ] = Math::Vec4::Mix(_ColorYZ[0][_PositionZ], _ColorYZ[1][_PositionZ], (_TextureCoords.y - _LowTexelCoords[_PositionZ].y) / _TexelSizes[_PositionZ].y);
		}
	}
	else
	{
		for (size_t _PositionZ = 0; _PositionZ < 2; _PositionZ++)
		{
			_ColorZ[_PositionZ] = (_TextureCoords.y - _LowTexelCoords[_PositionZ].y) / _TexelSizes[_PositionZ].y < 0.5f ? _ColorYZ[0][_PositionZ] : _ColorYZ[1][_PositionZ];
		}
	}

	Math::Vec4 _Color;

	if (ZFilteringType == _LinearFilteringType)
	{
		_Color = Math::Vec4::Mix(_ColorZ[0], _ColorZ[1], _MipLevel - floorf(_MipLevel));
	}
	else
	{
		_Color = _MipLevel - floorf(_MipLevel) < 0.5f ? _ColorZ[0] : _ColorZ[1];
	}

	return _Color;
}

BFW::Rasterizer::TextureSDR& BFW::Rasterizer::TextureSDR::operator= (const TextureSDR& _Other)
{
	if (this == &_Other)
	{
		return *this;
	}

	Texture::operator=((const Texture&)(_Other));
	TextureChain = _Other.TextureChain;
	XFilteringType = _Other.XFilteringType;
	YFilteringType = _Other.YFilteringType;
	ZFilteringType = _Other.ZFilteringType;
	XWrappingType = _Other.XWrappingType;
	YWrappingType = _Other.YWrappingType;
	FilteringTypeSet = _Other.FilteringTypeSet;
	WrappingTypeSet = _Other.WrappingTypeSet;

	return *this;
}

BFW::Rasterizer::TextureSDR& BFW::Rasterizer::TextureSDR::operator= (TextureSDR&& _Other) noexcept
{
	if (this == &_Other)
	{
		return *this;
	}

	Texture::operator=((Texture&&)(_Other));
	TextureChain = (Vector<Assets::BitMap>&&)(_Other.TextureChain);
	XFilteringType = _Other.XFilteringType;
	YFilteringType = _Other.YFilteringType;
	ZFilteringType = _Other.ZFilteringType;
	XWrappingType = _Other.XWrappingType;
	YWrappingType = _Other.YWrappingType;
	FilteringTypeSet = _Other.FilteringTypeSet;
	WrappingTypeSet = _Other.WrappingTypeSet;

	_Other.XFilteringType = _NearestFilteringType;
	_Other.YFilteringType = _NearestFilteringType;
	_Other.ZFilteringType = _NearestFilteringType;
	_Other.XWrappingType = _BlackWrappingType;
	_Other.YWrappingType = _BlackWrappingType;
	_Other.FilteringTypeSet = false;
	_Other.WrappingTypeSet = false;

	return *this;
}



BFW::Rasterizer::TextureHDR::TextureHDR() : Texture(), TextureChain(), XFilteringType(_NearestFilteringType), YFilteringType(_NearestFilteringType), ZFilteringType(_NearestFilteringType), XWrappingType(_BlackWrappingType), YWrappingType(_BlackWrappingType), FilteringTypeSet(false), WrappingTypeSet(false)
{

}

BFW::Rasterizer::TextureHDR::TextureHDR(const TextureHDR& _Other) : Texture((const Texture&)(_Other)), TextureChain(_Other.TextureChain), XFilteringType(_Other.XFilteringType), YFilteringType(_Other.YFilteringType), ZFilteringType(_Other.ZFilteringType), XWrappingType(_Other.XWrappingType), YWrappingType(_Other.YWrappingType), FilteringTypeSet(_Other.FilteringTypeSet), WrappingTypeSet(_Other.WrappingTypeSet)
{

}

BFW::Rasterizer::TextureHDR::TextureHDR(TextureHDR&& _Other) noexcept : Texture((Texture&&)(_Other)), TextureChain((Vector<Assets::Hdr>&&)(_Other.TextureChain)), XFilteringType(_Other.XFilteringType), YFilteringType(_Other.YFilteringType), ZFilteringType(_Other.ZFilteringType), XWrappingType(_Other.XWrappingType), YWrappingType(_Other.YWrappingType), FilteringTypeSet(_Other.FilteringTypeSet), WrappingTypeSet(_Other.WrappingTypeSet)
{
	_Other.XFilteringType = _NearestFilteringType;
	_Other.YFilteringType = _NearestFilteringType;
	_Other.ZFilteringType = _NearestFilteringType;
	_Other.XWrappingType = _BlackWrappingType;
	_Other.YWrappingType = _BlackWrappingType;
	_Other.FilteringTypeSet = false;
	_Other.WrappingTypeSet = false;
}

BFW::Rasterizer::TextureHDR::~TextureHDR()
{

}

void BFW::Rasterizer::TextureHDR::Data(const size_t _Level, const size_t _Width, const size_t _Height, const size_t _ChannelsCount, const float* _Data)
{
	if (_Level > TextureChain.GetSize() || !_Width || !_Height || !_ChannelsCount || _ChannelsCount > 4 || (_Level > 0 && (TextureChain[_Level - 1].GetWidth() <= _Width || TextureChain[_Level - 1].GetHeight() <= _Height)) || (_Level + 1 < TextureChain.GetSize() && (TextureChain[_Level + 1].GetWidth() >= _Width || TextureChain[_Level + 1].GetHeight() >= _Height)))
	{
		LastError = true;
		return;
	}

	if (_Level == TextureChain.GetSize())
	{
		TextureChain.EmplaceBack(Assets::Hdr());
	}

	if (!TextureChain[_Level].Create(_Width, _Height, _ChannelsCount))
	{
		TextureChain.Clear();
		LastError = true;
		return;
	}

	if (!_Data)
	{
		return;
	}

	for (size_t _PositionY = 0; _PositionY < _Height; _PositionY++)
	{
		for (size_t _PositionX = 0; _PositionX < _Width; _PositionX++)
		{
			for (size_t _Channel = 0; _Channel < _ChannelsCount; _Channel++)
			{
				TextureChain[_Level][_PositionY][_PositionX * _ChannelsCount + _Channel] = _Data[(_PositionX + _PositionY * _Width) * _ChannelsCount + _Channel];
			}
		}
	}
}

void BFW::Rasterizer::TextureHDR::FilteringTypes(const uint8_t _XFilteringType, const uint8_t _YFilteringType, const uint8_t _ZFilteringType)
{
	if (_XFilteringType > _LinearFilteringType || _YFilteringType > _LinearFilteringType || _ZFilteringType > _LinearFilteringType)
	{
		LastError = true;
		return;
	}

	XFilteringType = _XFilteringType;
	YFilteringType = _YFilteringType;
	ZFilteringType = _ZFilteringType;
	FilteringTypeSet = true;
}

void BFW::Rasterizer::TextureHDR::WrappingTypes(const uint8_t _XWrappingType, const uint8_t _YWrappingType)
{
	if (_XWrappingType > _MirrorWrappingType || _YWrappingType > _MirrorWrappingType)
	{
		LastError = true;
		return;
	}

	XWrappingType = _XWrappingType;
	YWrappingType = _YWrappingType;
	WrappingTypeSet = true;
}

const BFW::Math::Vec4 BFW::Rasterizer::TextureHDR::Sample(const Math::Vec2& _TextureCoords, const float _MipLevel) const
{
	if (!TextureChain.GetSize() || !FilteringTypeSet || !WrappingTypeSet ||
		((_TextureCoords.x < 0.0f || _TextureCoords.x > 1.0f) && XWrappingType == _BlackWrappingType) ||
		((_TextureCoords.y < 0.0f || _TextureCoords.y > 1.0f) && YWrappingType == _BlackWrappingType))
	{
		return Math::Vec4(0.0f, 0.0f, 0.0f, 1.0f);
	}

	float _MipLevels[2] =
	{
		Math::Clamp(floorf(_MipLevel), 0.0f, (float)(TextureChain.GetSize() - 1)),
		Math::Clamp(floorf(_MipLevel) + 1.0f, 0.0f, (float)(TextureChain.GetSize() - 1))
	};

	Math::Vec2 _MipSizes[2] =
	{
		Math::Vec2((float)(TextureChain[(size_t)(floorf(_MipLevels[0] + 0.5f))].GetWidth()), (float)(TextureChain[(size_t)(floorf(_MipLevels[0] + 0.5f))].GetHeight())),
		Math::Vec2((float)(TextureChain[(size_t)(floorf(_MipLevels[1] + 0.5f))].GetWidth()), (float)(TextureChain[(size_t)(floorf(_MipLevels[1] + 0.5f))].GetHeight()))
	};

	Math::Vec2 _TexelSizes[2] =
	{
		Math::Vec2(1.0f / _MipSizes[0].x, 1.0f / _MipSizes[0].y),
		Math::Vec2(1.0f / _MipSizes[1].x, 1.0f / _MipSizes[1].y)
	};

	Math::Vec2 _LowTexelCoords[2] =
	{
		Math::Vec2((floorf(_TextureCoords.x * _MipSizes[0].x - 0.5f) + 0.5f) * _TexelSizes[0].x, (floorf(_TextureCoords.y * _MipSizes[0].y - 0.5f) + 0.5f) * _TexelSizes[0].y),
		Math::Vec2((floorf(_TextureCoords.x * _MipSizes[1].x - 0.5f) + 0.5f) * _TexelSizes[1].x, (floorf(_TextureCoords.y * _MipSizes[1].y - 0.5f) + 0.5f) * _TexelSizes[1].y)
	};

	Math::Vec4 _ColorXYZ[2][2][2];

	for (size_t _PositionZ = 0; _PositionZ < 2; _PositionZ++)
	{
		for (size_t _PositionY = 0; _PositionY < 2; _PositionY++)
		{
			for (size_t _PositionX = 0; _PositionX < 2; _PositionX++)
			{
				_ColorXYZ[_PositionX][_PositionY][_PositionZ] = SampleNearestHDR(TextureChain, WrapTextureCoords(Math::Vec2(_LowTexelCoords[_PositionZ].x + _TexelSizes[_PositionZ].x * (float)(_PositionX), _LowTexelCoords[_PositionZ].y + _TexelSizes[_PositionZ].y * (float)(_PositionY)), XWrappingType, YWrappingType), _MipLevels[_PositionZ]);
			}
		}
	}

	Math::Vec4 _ColorYZ[2][2];

	if (XFilteringType == _LinearFilteringType)
	{
		for (size_t _PositionZ = 0; _PositionZ < 2; _PositionZ++)
		{
			for (size_t _PositionY = 0; _PositionY < 2; _PositionY++)
			{
				_ColorYZ[_PositionY][_PositionZ] = Math::Vec4::Mix(_ColorXYZ[0][_PositionY][_PositionZ], _ColorXYZ[1][_PositionY][_PositionZ], (_TextureCoords.x - _LowTexelCoords[_PositionZ].x) / _TexelSizes[_PositionZ].x);
			}
		}
	}
	else
	{
		for (size_t _PositionZ = 0; _PositionZ < 2; _PositionZ++)
		{
			for (size_t _PositionY = 0; _PositionY < 2; _PositionY++)
			{
				_ColorYZ[_PositionY][_PositionZ] = (_TextureCoords.x - _LowTexelCoords[_PositionZ].x) / _TexelSizes[_PositionZ].x < 0.5f ? _ColorXYZ[0][_PositionY][_PositionZ] : _ColorXYZ[1][_PositionY][_PositionZ];
			}
		}
	}

	Math::Vec4 _ColorZ[2];

	if (YFilteringType == _LinearFilteringType)
	{
		for (size_t _PositionZ = 0; _PositionZ < 2; _PositionZ++)
		{
			_ColorZ[_PositionZ] = Math::Vec4::Mix(_ColorYZ[0][_PositionZ], _ColorYZ[1][_PositionZ], (_TextureCoords.y - _LowTexelCoords[_PositionZ].y) / _TexelSizes[_PositionZ].y);
		}
	}
	else
	{
		for (size_t _PositionZ = 0; _PositionZ < 2; _PositionZ++)
		{
			_ColorZ[_PositionZ] = (_TextureCoords.y - _LowTexelCoords[_PositionZ].y) / _TexelSizes[_PositionZ].y < 0.5f ? _ColorYZ[0][_PositionZ] : _ColorYZ[1][_PositionZ];
		}
	}

	Math::Vec4 _Color;

	if (ZFilteringType == _LinearFilteringType)
	{
		_Color = Math::Vec4::Mix(_ColorZ[0], _ColorZ[1], _MipLevel - floorf(_MipLevel));
	}
	else
	{
		_Color = _MipLevel - floorf(_MipLevel) < 0.5f ? _ColorZ[0] : _ColorZ[1];
	}

	return _Color;
}

BFW::Rasterizer::TextureHDR& BFW::Rasterizer::TextureHDR::operator= (const TextureHDR& _Other)
{
	if (this == &_Other)
	{
		return *this;
	}

	Texture::operator=((const Texture&)(_Other));
	TextureChain = _Other.TextureChain;
	XFilteringType = _Other.XFilteringType;
	YFilteringType = _Other.YFilteringType;
	ZFilteringType = _Other.ZFilteringType;
	XWrappingType = _Other.XWrappingType;
	YWrappingType = _Other.YWrappingType;
	FilteringTypeSet = _Other.FilteringTypeSet;
	WrappingTypeSet = _Other.WrappingTypeSet;

	return *this;
}

BFW::Rasterizer::TextureHDR& BFW::Rasterizer::TextureHDR::operator= (TextureHDR&& _Other) noexcept
{
	if (this == &_Other)
	{
		return *this;
	}

	Texture::operator=((Texture&&)(_Other));
	TextureChain = (Vector<Assets::Hdr>&&)(_Other.TextureChain);
	XFilteringType = _Other.XFilteringType;
	YFilteringType = _Other.YFilteringType;
	ZFilteringType = _Other.ZFilteringType;
	XWrappingType = _Other.XWrappingType;
	YWrappingType = _Other.YWrappingType;
	FilteringTypeSet = _Other.FilteringTypeSet;
	WrappingTypeSet = _Other.WrappingTypeSet;

	_Other.XFilteringType = _NearestFilteringType;
	_Other.YFilteringType = _NearestFilteringType;
	_Other.ZFilteringType = _NearestFilteringType;
	_Other.XWrappingType = _BlackWrappingType;
	_Other.YWrappingType = _BlackWrappingType;
	_Other.FilteringTypeSet = false;
	_Other.WrappingTypeSet = false;

	return *this;
}



BFW::Rasterizer::CubeTexture::CubeTexture()
{

}

BFW::Rasterizer::CubeTexture::CubeTexture(const CubeTexture& _Other)
{

}

BFW::Rasterizer::CubeTexture::CubeTexture(CubeTexture&& _Other) noexcept
{

}

BFW::Rasterizer::CubeTexture::~CubeTexture()
{

}

BFW::Rasterizer::CubeTexture& BFW::Rasterizer::CubeTexture::operator= (const CubeTexture& _Other)
{
	if (this == &_Other)
	{
		return *this;
	}



	return *this;
}

BFW::Rasterizer::CubeTexture& BFW::Rasterizer::CubeTexture::operator= (CubeTexture&& _Other) noexcept
{
	if (this == &_Other)
	{
		return *this;
	}



	return *this;
}



BFW::Rasterizer::CubeTextureSDR::CubeTextureSDR() : CubeTexture(), Textures(6)
{

}

BFW::Rasterizer::CubeTextureSDR::CubeTextureSDR(const CubeTextureSDR& _Other) : CubeTexture((const CubeTexture&)(_Other)), Textures(6)
{
	for (size_t _Index = 0; _Index < 6; _Index++)
	{
		Textures[_Index] = _Other.Textures[_Index];
	}
}

BFW::Rasterizer::CubeTextureSDR::CubeTextureSDR(CubeTextureSDR&& _Other) noexcept : CubeTexture((CubeTexture&&)(_Other)), Textures(6)
{
	for (size_t _Index = 0; _Index < 6; _Index++)
	{
		Textures[_Index] = (TextureSDR&&)(_Other.Textures[_Index]);
	}
}

BFW::Rasterizer::CubeTextureSDR::~CubeTextureSDR()
{

}

void BFW::Rasterizer::CubeTextureSDR::Data(const size_t _Face, const size_t _Level, const size_t _Width, const size_t _Height, const size_t _ChannelsCount, const uint8_t* _Data)
{
	if (_Face > _BackCubeMapFace)
	{
		LastError = true;
		return;
	}

	Textures[_Face].Data(_Level, _Width, _Height, _ChannelsCount, _Data);
}

void BFW::Rasterizer::CubeTextureSDR::FilteringTypes(const uint8_t _XFilteringType, const uint8_t _YFilteringType, const uint8_t _ZFilteringType)
{
	for (size_t _Index = 0; _Index < 6; _Index++)
	{
		Textures[_Index].FilteringTypes(_XFilteringType, _YFilteringType, _ZFilteringType);
		Textures[_Index].WrappingTypes(_ClampWrappingType, _ClampWrappingType);
	}
}

const BFW::Math::Vec4 BFW::Rasterizer::CubeTextureSDR::Sample(const Math::Vec3& _Direction, const float _MipLevel) const
{
	if (_Direction == Math::Vec3(0.0f, 0.0f, 0.0f))
	{
		return Math::Vec4(0.0f, 0.0f, 0.0f, 1.0f);
	}

	for (size_t _Index = 0; _Index < 6; _Index++)
	{
		if (!Textures[_Index].TextureChain.GetSize() || !Textures[_Index].FilteringTypeSet)
		{
			return Math::Vec4(0.0f, 0.0f, 0.0f, 1.0f);
		}
	}

	size_t _Face = _RightCubeMapFace;
	Math::Vec2 _UV;

	Math::Vec3 _AbsVec = Math::Vec3(fabs(_Direction.x), fabs(_Direction.y), fabs(_Direction.z));

	if (_AbsVec.x >= _AbsVec.y && _AbsVec.x >= _AbsVec.z)
	{
		if (_Direction.x > 0.0f)
		{
			_Face = _RightCubeMapFace;
			_UV = Math::Vec2(-_Direction.z / _AbsVec.x, -_Direction.y / _AbsVec.x);
		}
		else
		{
			_Face = _LeftCubeMapFace;
			_UV = Math::Vec2(_Direction.z / _AbsVec.x, -_Direction.y / _AbsVec.x);
		}
	}
	else if (_AbsVec.y >= _AbsVec.x && _AbsVec.y >= _AbsVec.z)
	{
		if (_Direction.y > 0.0f)
		{
			_Face = _TopCubeMapFace;
			_UV = Math::Vec2(_Direction.x / _AbsVec.y, _Direction.z / _AbsVec.y);
		}
		else
		{
			_Face = _BottomCubeMapFace;
			_UV = Math::Vec2(_Direction.x / _AbsVec.y, -_Direction.z / _AbsVec.y);
		}
	}
	else
	{
		if (_Direction.z > 0.0f)
		{
			_Face = _FrontCubeMapFace;
			_UV = Math::Vec2(_Direction.x / _AbsVec.z, -_Direction.y / _AbsVec.z);
		}
		else
		{
			_Face = _BackCubeMapFace;
			_UV = Math::Vec2(-_Direction.x / _AbsVec.z, -_Direction.y / _AbsVec.z);
		}
	}

	_UV *= 0.5f;
	_UV += 0.5f;

	return Textures[_Face].Sample(_UV, _MipLevel);
}

BFW::Rasterizer::CubeTextureSDR& BFW::Rasterizer::CubeTextureSDR::operator= (const CubeTextureSDR& _Other)
{
	if (this == &_Other)
	{
		return *this;
	}

	CubeTexture::operator=((const CubeTexture&)(_Other));

	for (size_t _Index = 0; _Index < 6; _Index++)
	{
		Textures[_Index] = _Other.Textures[_Index];
	}

	return *this;
}

BFW::Rasterizer::CubeTextureSDR& BFW::Rasterizer::CubeTextureSDR::operator= (CubeTextureSDR&& _Other) noexcept
{
	if (this == &_Other)
	{
		return *this;
	}

	CubeTexture::operator=((CubeTexture&&)(_Other));

	for (size_t _Index = 0; _Index < 6; _Index++)
	{
		Textures[_Index] = (TextureSDR&&)(_Other.Textures[_Index]);
	}

	return *this;
}



BFW::Rasterizer::CubeTextureHDR::CubeTextureHDR() : CubeTexture(), Textures(6)
{

}

BFW::Rasterizer::CubeTextureHDR::CubeTextureHDR(const CubeTextureHDR& _Other) : CubeTexture((const CubeTexture&)(_Other)), Textures(6)
{
	for (size_t _Index = 0; _Index < 6; _Index++)
	{
		Textures[_Index] = _Other.Textures[_Index];
	}
}

BFW::Rasterizer::CubeTextureHDR::CubeTextureHDR(CubeTextureHDR&& _Other) noexcept : CubeTexture((CubeTexture&&)(_Other)), Textures(6)
{
	for (size_t _Index = 0; _Index < 6; _Index++)
	{
		Textures[_Index] = (TextureHDR&&)(_Other.Textures[_Index]);
	}
}

BFW::Rasterizer::CubeTextureHDR::~CubeTextureHDR()
{

}

void BFW::Rasterizer::CubeTextureHDR::Data(const size_t _Face, const size_t _Level, const size_t _Width, const size_t _Height, const size_t _ChannelsCount, const float* _Data)
{
	if (_Face > _BackCubeMapFace)
	{
		LastError = true;
		return;
	}

	Textures[_Face].Data(_Level, _Width, _Height, _ChannelsCount, _Data);
}

void BFW::Rasterizer::CubeTextureHDR::FilteringTypes(const uint8_t _XFilteringType, const uint8_t _YFilteringType, const uint8_t _ZFilteringType)
{
	for (size_t _Index = 0; _Index < 6; _Index++)
	{
		Textures[_Index].FilteringTypes(_XFilteringType, _YFilteringType, _ZFilteringType);
		Textures[_Index].WrappingTypes(_ClampWrappingType, _ClampWrappingType);
	}
}

const BFW::Math::Vec4 BFW::Rasterizer::CubeTextureHDR::Sample(const Math::Vec3& _Direction, const float _MipLevel) const
{
	if (_Direction == Math::Vec3(0.0f, 0.0f, 0.0f))
	{
		return Math::Vec4(0.0f, 0.0f, 0.0f, 1.0f);
	}

	for (size_t _Index = 0; _Index < 6; _Index++)
	{
		if (!Textures[_Index].TextureChain.GetSize() || !Textures[_Index].FilteringTypeSet)
		{
			return Math::Vec4(0.0f, 0.0f, 0.0f, 1.0f);
		}
	}

	size_t _Face = _RightCubeMapFace;
	Math::Vec2 _UV;

	Math::Vec3 _AbsVec = Math::Vec3(fabs(_Direction.x), fabs(_Direction.y), fabs(_Direction.z));

	if (_AbsVec.x >= _AbsVec.y && _AbsVec.x >= _AbsVec.z)
	{
		if (_Direction.x > 0.0f)
		{
			_Face = _RightCubeMapFace;
			_UV = Math::Vec2(-_Direction.z / _AbsVec.x, -_Direction.y / _AbsVec.x);
		}
		else
		{
			_Face = _LeftCubeMapFace;
			_UV = Math::Vec2(_Direction.z / _AbsVec.x, -_Direction.y / _AbsVec.x);
		}
	}
	else if (_AbsVec.y >= _AbsVec.x && _AbsVec.y >= _AbsVec.z)
	{
		if (_Direction.y > 0.0f)
		{
			_Face = _TopCubeMapFace;
			_UV = Math::Vec2(_Direction.x / _AbsVec.y, _Direction.z / _AbsVec.y);
		}
		else
		{
			_Face = _BottomCubeMapFace;
			_UV = Math::Vec2(_Direction.x / _AbsVec.y, -_Direction.z / _AbsVec.y);
		}
	}
	else
	{
		if (_Direction.z > 0.0f)
		{
			_Face = _FrontCubeMapFace;
			_UV = Math::Vec2(_Direction.x / _AbsVec.z, -_Direction.y / _AbsVec.z);
		}
		else
		{
			_Face = _BackCubeMapFace;
			_UV = Math::Vec2(-_Direction.x / _AbsVec.z, -_Direction.y / _AbsVec.z);
		}
	}

	_UV *= 0.5f;
	_UV += 0.5f;

	return Textures[_Face].Sample(_UV, _MipLevel);
}

BFW::Rasterizer::CubeTextureHDR& BFW::Rasterizer::CubeTextureHDR::operator= (const CubeTextureHDR& _Other)
{
	if (this == &_Other)
	{
		return *this;
	}

	CubeTexture::operator=((const CubeTexture&)(_Other));

	for (size_t _Index = 0; _Index < 6; _Index++)
	{
		Textures[_Index] = _Other.Textures[_Index];
	}

	return *this;
}

BFW::Rasterizer::CubeTextureHDR& BFW::Rasterizer::CubeTextureHDR::operator= (CubeTextureHDR&& _Other) noexcept
{
	if (this == &_Other)
	{
		return *this;
	}

	CubeTexture::operator=((CubeTexture&&)(_Other));

	for (size_t _Index = 0; _Index < 6; _Index++)
	{
		Textures[_Index] = (TextureHDR&&)(_Other.Textures[_Index]);
	}

	return *this;
}



BFW::Rasterizer::FrameBuffer::FrameBuffer() : ColorSDR(nullptr), ColorHDR(nullptr), Depth(nullptr), ColorMip(0), DepthMip(0)
{

}

BFW::Rasterizer::FrameBuffer::FrameBuffer(const FrameBuffer& _Other) : ColorSDR(_Other.ColorSDR), ColorHDR(_Other.ColorHDR), Depth(_Other.Depth), ColorMip(_Other.ColorMip), DepthMip(_Other.DepthMip)
{

}

BFW::Rasterizer::FrameBuffer::FrameBuffer(FrameBuffer&& _Other) noexcept : ColorSDR(_Other.ColorSDR), ColorHDR(_Other.ColorHDR), Depth(_Other.Depth), ColorMip(_Other.ColorMip), DepthMip(_Other.DepthMip)
{
	_Other.ColorSDR = nullptr;
	_Other.ColorHDR = nullptr;
	_Other.Depth = nullptr;
	_Other.ColorMip = 0;
	_Other.DepthMip = 0;
}

BFW::Rasterizer::FrameBuffer::~FrameBuffer()
{

}

void BFW::Rasterizer::FrameBuffer::AttachColorSDR(TextureSDR& _Texture, const size_t _Level)
{
	if (_Level >= _Texture.TextureChain.GetSize())
	{
		LastError = true;
		return;
	}

	ColorSDR = &_Texture;
	ColorHDR = nullptr;
	ColorMip = _Level;
}

void BFW::Rasterizer::FrameBuffer::AttachColorHDR(TextureHDR& _Texture, const size_t _Level)
{
	if (_Level >= _Texture.TextureChain.GetSize())
	{
		LastError = true;
		return;
	}

	ColorSDR = nullptr;
	ColorHDR = &_Texture;
	ColorMip = _Level;
}

void BFW::Rasterizer::FrameBuffer::AttachColorCubeSDR(CubeTextureSDR& _Texture, const size_t _Face, const size_t _Level)
{
	if (_Face > _BackCubeMapFace || _Level >= _Texture.Textures[_Face].TextureChain.GetSize())
	{
		LastError = true;
		return;
	}

	ColorSDR = &_Texture.Textures[_Face];
	ColorHDR = nullptr;
	ColorMip = _Level;
}

void BFW::Rasterizer::FrameBuffer::AttachColorCubeHDR(CubeTextureHDR& _Texture, const size_t _Face, const size_t _Level)
{
	if (_Face > _BackCubeMapFace || _Level >= _Texture.Textures[_Face].TextureChain.GetSize())
	{
		LastError = true;
		return;
	}

	ColorSDR = nullptr;
	ColorHDR = &_Texture.Textures[_Face];
	ColorMip = _Level;
}

void BFW::Rasterizer::FrameBuffer::AttachDepth(TextureHDR& _Texture, const size_t _Level)
{
	if (_Level >= _Texture.TextureChain.GetSize() || _Texture.TextureChain[_Level].GetChannelsCount() != 1)
	{
		LastError = true;
		return;
	}

	Depth = &_Texture;
	DepthMip = _Level;
}

void BFW::Rasterizer::FrameBuffer::DetachColor()
{
	ColorSDR = nullptr;
	ColorHDR = nullptr;
	ColorMip = 0;
}

void BFW::Rasterizer::FrameBuffer::DetachDepth()
{
	Depth = nullptr;
	DepthMip = 0;
}

const bool BFW::Rasterizer::FrameBuffer::IsValid() const
{
	if (ColorSDR && Depth && (ColorSDR->TextureChain[ColorMip].GetWidth() != Depth->TextureChain[DepthMip].GetWidth() || ColorSDR->TextureChain[ColorMip].GetHeight() != Depth->TextureChain[DepthMip].GetHeight()))
	{
		return false;
	}

	if (ColorHDR && Depth && (ColorHDR->TextureChain[ColorMip].GetWidth() != Depth->TextureChain[DepthMip].GetWidth() || ColorHDR->TextureChain[ColorMip].GetHeight() != Depth->TextureChain[DepthMip].GetHeight()))
	{
		return false;
	}

	return ColorSDR != nullptr || ColorHDR != nullptr || Depth != nullptr;
}

void BFW::Rasterizer::FrameBuffer::ReadSDR(const intptr_t _PositionX, const intptr_t _PositionY, const size_t _Width, const size_t _Height, const size_t _ChannelsCount, uint8_t* _Data)
{
	if (!_Width || !_Height || !_ChannelsCount || _ChannelsCount > 4 || !_Data || (!ColorSDR && !ColorHDR))
	{
		LastError = true;
		return;
	}

	for (size_t _ForPositionY = 0; _ForPositionY < _Height; _ForPositionY++)
	{
		for (size_t _ForPositionX = 0; _ForPositionX < _Width; _ForPositionX++)
		{
			for (size_t _Channel = 0; _Channel < _ChannelsCount; _Channel++)
			{
				_Data[(_ForPositionX + _ForPositionY * _Width) * _ChannelsCount + _Channel] = 0;
			}

			if (_ChannelsCount == 4)
			{
				_Data[(_ForPositionX + _ForPositionY * _Width) * _ChannelsCount + 3] = 255;
			}
		}
	}

	if (ColorSDR)
	{
		for (size_t _ForPositionY = _PositionY * (_PositionY >= 0); (intptr_t)(_ForPositionY) < ((intptr_t)(_Height) + _PositionY < (intptr_t)(ColorSDR->TextureChain[ColorMip].GetHeight()) ? (intptr_t)(_Height + _PositionY) : (intptr_t)(ColorSDR->TextureChain[ColorMip].GetHeight())); _ForPositionY++)
		{
			for (size_t _ForPositionX = _PositionX * (_PositionX >= 0); (intptr_t)(_ForPositionX) < ((intptr_t)(_Width) + _PositionX < (intptr_t)(ColorSDR->TextureChain[ColorMip].GetWidth()) ? (intptr_t)(_Width + _PositionX) : (intptr_t)(ColorSDR->TextureChain[ColorMip].GetWidth())); _ForPositionX++)
			{
				for (size_t _Channel = 0; _Channel < (_ChannelsCount < ColorSDR->TextureChain[ColorMip].GetChannelsCount() ? _ChannelsCount : ColorSDR->TextureChain[ColorMip].GetChannelsCount()); _Channel++)
				{
					_Data[((_ForPositionX - _PositionX) + (_ForPositionY - _PositionY) * _Width) * _ChannelsCount + _Channel] = ColorSDR->TextureChain[ColorMip][_ForPositionY][_ForPositionX * ColorSDR->TextureChain[ColorMip].GetChannelsCount() + _Channel];
				}
			}
		}

		return;
	}

	for (size_t _ForPositionY = _PositionY * (_PositionY >= 0); (intptr_t)(_ForPositionY) < ((intptr_t)(_Height) + _PositionY < (intptr_t)(ColorHDR->TextureChain[ColorMip].GetHeight()) ? (intptr_t)(_Height + _PositionY) : (intptr_t)(ColorHDR->TextureChain[ColorMip].GetHeight())); _ForPositionY++)
	{
		for (size_t _ForPositionX = _PositionX * (_PositionX >= 0); (intptr_t)(_ForPositionX) < ((intptr_t)(_Width) + _PositionX < (intptr_t)(ColorHDR->TextureChain[ColorMip].GetWidth()) ? (intptr_t)(_Width + _PositionX) : (intptr_t)(ColorHDR->TextureChain[ColorMip].GetWidth())); _ForPositionX++)
		{
			for (size_t _Channel = 0; _Channel < (_ChannelsCount < ColorHDR->TextureChain[ColorMip].GetChannelsCount() ? _ChannelsCount : ColorHDR->TextureChain[ColorMip].GetChannelsCount()); _Channel++)
			{
				_Data[((_ForPositionX - _PositionX) + (_ForPositionY - _PositionY) * _Width) * _ChannelsCount + _Channel] =
					(uint8_t)
					(
						Math::Clamp
						(
							ColorHDR->TextureChain[ColorMip][_ForPositionY][_ForPositionX * ColorHDR->TextureChain[ColorMip].GetChannelsCount() + _Channel],
							0.0f,
							1.0f
						) *
						255.0f
					);
			}
		}
	}
}

void BFW::Rasterizer::FrameBuffer::ReadHDR(const intptr_t _PositionX, const intptr_t _PositionY, const size_t _Width, const size_t _Height, const size_t _ChannelsCount, float* _Data)
{
	if (!_Width || !_Height || !_ChannelsCount || _ChannelsCount > 4 || !_Data || (!ColorSDR && !ColorHDR))
	{
		LastError = true;
		return;
	}

	for (size_t _ForPositionY = 0; _ForPositionY < _Height; _ForPositionY++)
	{
		for (size_t _ForPositionX = 0; _ForPositionX < _Width; _ForPositionX++)
		{
			for (size_t _Channel = 0; _Channel < _ChannelsCount; _Channel++)
			{
				_Data[(_ForPositionX + _ForPositionY * _Width) * _ChannelsCount + _Channel] = 0.0f;
			}

			if (_ChannelsCount == 4)
			{
				_Data[(_ForPositionX + _ForPositionY * _Width) * _ChannelsCount + 3] = 1.0f;
			}
		}
	}

	if (ColorSDR)
	{
		for (size_t _ForPositionY = _PositionY * (_PositionY >= 0); (intptr_t)(_ForPositionY) < ((intptr_t)(_Height) + _PositionY < (intptr_t)(ColorSDR->TextureChain[ColorMip].GetHeight()) ? (intptr_t)(_Height + _PositionY) : (intptr_t)(ColorSDR->TextureChain[ColorMip].GetHeight())); _ForPositionY++)
		{
			for (size_t _ForPositionX = _PositionX * (_PositionX >= 0); (intptr_t)(_ForPositionX) < ((intptr_t)(_Width) + _PositionX < (intptr_t)(ColorSDR->TextureChain[ColorMip].GetWidth()) ? (intptr_t)(_Width + _PositionX) : (intptr_t)(ColorSDR->TextureChain[ColorMip].GetWidth())); _ForPositionX++)
			{
				for (size_t _Channel = 0; _Channel < (_ChannelsCount < ColorSDR->TextureChain[ColorMip].GetChannelsCount() ? _ChannelsCount : ColorSDR->TextureChain[ColorMip].GetChannelsCount()); _Channel++)
				{
					_Data[((_ForPositionX - _PositionX) + (_ForPositionY - _PositionY) * _Width) * _ChannelsCount + _Channel] = (float)(ColorSDR->TextureChain[ColorMip][_ForPositionY][_ForPositionX * ColorSDR->TextureChain[ColorMip].GetChannelsCount() + _Channel]) / 255.0f;
				}
			}
		}

		return;
	}

	for (size_t _ForPositionY = _PositionY * (_PositionY >= 0); (intptr_t)(_ForPositionY) < ((intptr_t)(_Height) + _PositionY < (intptr_t)(ColorHDR->TextureChain[ColorMip].GetHeight()) ? (intptr_t)(_Height + _PositionY) : (intptr_t)(ColorHDR->TextureChain[ColorMip].GetHeight())); _ForPositionY++)
	{
		for (size_t _ForPositionX = _PositionX * (_PositionX >= 0); (intptr_t)(_ForPositionX) < ((intptr_t)(_Width) + _PositionX < (intptr_t)(ColorHDR->TextureChain[ColorMip].GetWidth()) ? (intptr_t)(_Width + _PositionX) : (intptr_t)(ColorHDR->TextureChain[ColorMip].GetWidth())); _ForPositionX++)
		{
			for (size_t _Channel = 0; _Channel < (_ChannelsCount < ColorHDR->TextureChain[ColorMip].GetChannelsCount() ? _ChannelsCount : ColorHDR->TextureChain[ColorMip].GetChannelsCount()); _Channel++)
			{
				_Data[((_ForPositionX - _PositionX) + (_ForPositionY - _PositionY) * _Width) * _ChannelsCount + _Channel] = ColorHDR->TextureChain[ColorMip][_ForPositionY][_ForPositionX * ColorHDR->TextureChain[ColorMip].GetChannelsCount() + _Channel];
			}
		}
	}
}

void BFW::Rasterizer::FrameBuffer::ReadDepth(const intptr_t _PositionX, const intptr_t _PositionY, const size_t _Width, const size_t _Height, float* _Data)
{
	if (!_Width || !_Height || !_Data || !Depth)
	{
		LastError = true;
		return;
	}

	for (size_t _ForPositionY = 0; _ForPositionY < _Height; _ForPositionY++)
	{
		for (size_t _ForPositionX = 0; _ForPositionX < _Width; _ForPositionX++)
		{
			_Data[_ForPositionX + _ForPositionY * _Width] = 0.0f;
		}
	}

	for (size_t _ForPositionY = _PositionY * (_PositionY >= 0); (intptr_t)(_ForPositionY) < ((intptr_t)(_Height) + _PositionY < (intptr_t)(Depth->TextureChain[DepthMip].GetHeight()) ? (intptr_t)(_Height + _PositionY) : (intptr_t)(Depth->TextureChain[DepthMip].GetHeight())); _ForPositionY++)
	{
		for (size_t _ForPositionX = _PositionX * (_PositionX >= 0); (intptr_t)(_ForPositionX) < ((intptr_t)(_Width) + _PositionX < (intptr_t)(Depth->TextureChain[DepthMip].GetWidth()) ? (intptr_t)(_Width + _PositionX) : (intptr_t)(Depth->TextureChain[DepthMip].GetWidth())); _ForPositionX++)
		{
			_Data[(_ForPositionX - _PositionX) + (_ForPositionY - _PositionY) * _Width] = Depth->TextureChain[DepthMip][_ForPositionY][_ForPositionX];
		}
	}
}

BFW::Rasterizer::FrameBuffer& BFW::Rasterizer::FrameBuffer::operator= (const FrameBuffer& _Other)
{
	if (this == &_Other)
	{
		return *this;
	}

	ColorSDR = _Other.ColorSDR;
	ColorHDR = _Other.ColorHDR;
	Depth = _Other.Depth;
	ColorMip = _Other.ColorMip;
	DepthMip = _Other.DepthMip;

	return *this;
}

BFW::Rasterizer::FrameBuffer& BFW::Rasterizer::FrameBuffer::operator= (FrameBuffer&& _Other) noexcept
{
	if (this == &_Other)
	{
		return *this;
	}

	ColorSDR = _Other.ColorSDR;
	ColorHDR = _Other.ColorHDR;
	Depth = _Other.Depth;
	ColorMip = _Other.ColorMip;
	DepthMip = _Other.DepthMip;

	_Other.ColorSDR = nullptr;
	_Other.ColorHDR = nullptr;
	_Other.Depth = nullptr;
	_Other.ColorMip = 0;
	_Other.DepthMip = 0;

	return *this;
}



BFW::Rasterizer::Context::Context() : ClearColorValue(), ClearDepthValue(1.0f), ViewPortX(0), ViewPortY(0), ViewPortWidth(0), ViewPortHeight(0), CullingType(_NoCullingType), DepthTestingType(_NoDepthTestingType), BlendingType(_NoBlendingType), PointSize(1.0f), LineWidth(1.0f), TextureGUIDs(), Textures(), CubeTextureGUIDs(), CubeTextures(), UniformBufferBindings(), UniformBufferBindingOffsets()
{

}

BFW::Rasterizer::Context::Context(const Context& _Other) : ClearColorValue(_Other.ClearColorValue), ClearDepthValue(_Other.ClearDepthValue), ViewPortX(_Other.ViewPortX), ViewPortY(_Other.ViewPortY), ViewPortWidth(_Other.ViewPortWidth), ViewPortHeight(_Other.ViewPortHeight), CullingType(_Other.CullingType), DepthTestingType(_Other.DepthTestingType), BlendingType(_Other.BlendingType), PointSize(_Other.PointSize), LineWidth(_Other.LineWidth), TextureGUIDs(), Textures(), CubeTextureGUIDs(), CubeTextures(), UniformBufferBindings(_Other.UniformBufferBindings), UniformBufferBindingOffsets(_Other.UniformBufferBindingOffsets)
{

}

BFW::Rasterizer::Context::Context(Context&& _Other) noexcept : ClearColorValue((Math::Vec4&&)(_Other.ClearColorValue)), ClearDepthValue(_Other.ClearDepthValue), ViewPortX(_Other.ViewPortX), ViewPortY(_Other.ViewPortY), ViewPortWidth(_Other.ViewPortWidth), ViewPortHeight(_Other.ViewPortHeight), CullingType(_Other.CullingType), DepthTestingType(_Other.DepthTestingType), BlendingType(_Other.BlendingType), PointSize(_Other.PointSize), LineWidth(_Other.LineWidth), TextureGUIDs((Vector<uint64_t>&&)(_Other.TextureGUIDs)), Textures((Trie<const Texture*>&&)(_Other.Textures)), CubeTextureGUIDs((Vector<uint64_t>&&)(_Other.CubeTextureGUIDs)), CubeTextures((Trie<const CubeTexture*>&&)(_Other.CubeTextures)), UniformBufferBindings((Vector<const UniformBuffer*>&&)(_Other.UniformBufferBindings)), UniformBufferBindingOffsets((Vector<size_t>&&)(_Other.UniformBufferBindingOffsets))
{
	_Other.ClearDepthValue = 1.0f;
	_Other.ViewPortX = 0;
	_Other.ViewPortY = 0;
	_Other.ViewPortWidth = 0;
	_Other.ViewPortHeight = 0;
	_Other.CullingType = _NoCullingType;
	_Other.DepthTestingType = _NoDepthTestingType;
	_Other.BlendingType = _NoBlendingType;
	_Other.PointSize = 1.0f;
	_Other.LineWidth = 1.0f;
}

BFW::Rasterizer::Context::~Context()
{
	for (size_t _Index = 0; _Index < TextureGUIDs.GetSize(); _Index++)
	{
		GUID::Release(TextureGUIDs[_Index]);
	}

	for (size_t _Index = 0; _Index < CubeTextureGUIDs.GetSize(); _Index++)
	{
		GUID::Release(CubeTextureGUIDs[_Index]);
	}
}

void BFW::Rasterizer::Context::Clear(FrameBuffer& _FBO)
{
	if (_FBO.Depth)
	{
		for (size_t _PositionY = 0; _PositionY < _FBO.Depth->TextureChain[_FBO.DepthMip].GetHeight(); _PositionY++)
		{
			for (size_t _PositionX = 0; _PositionX < _FBO.Depth->TextureChain[_FBO.DepthMip].GetWidth(); _PositionX++)
			{
				_FBO.Depth->TextureChain[_FBO.DepthMip][_PositionY][_PositionX] = Math::Clamp(ClearDepthValue, 0.0f, 1.0f);
			}
		}
	}

	if (_FBO.ColorHDR)
	{
		for (size_t _PositionY = 0; _PositionY < _FBO.ColorHDR->TextureChain[_FBO.ColorMip].GetHeight(); _PositionY++)
		{
			for (size_t _PositionX = 0; _PositionX < _FBO.ColorHDR->TextureChain[_FBO.ColorMip].GetWidth(); _PositionX++)
			{
				for (size_t _Channel = 0; _Channel < _FBO.ColorHDR->TextureChain[_FBO.ColorMip].GetChannelsCount(); _Channel++)
				{
					_FBO.ColorHDR->TextureChain[_FBO.ColorMip][_PositionY][_PositionX * _FBO.ColorHDR->TextureChain[_FBO.ColorMip].GetChannelsCount() + _Channel] = ClearColorValue[_Channel];
				}
			}
		}

		return;
	}

	if (_FBO.ColorSDR)
	{
		for (size_t _PositionY = 0; _PositionY < _FBO.ColorSDR->TextureChain[_FBO.ColorMip].GetHeight(); _PositionY++)
		{
			for (size_t _PositionX = 0; _PositionX < _FBO.ColorSDR->TextureChain[_FBO.ColorMip].GetWidth(); _PositionX++)
			{
				for (size_t _Channel = 0; _Channel < _FBO.ColorSDR->TextureChain[_FBO.ColorMip].GetChannelsCount(); _Channel++)
				{
					_FBO.ColorSDR->TextureChain[_FBO.ColorMip][_PositionY][_PositionX * _FBO.ColorSDR->TextureChain[_FBO.ColorMip].GetChannelsCount() + _Channel] = (uint8_t)(Math::Clamp(ClearColorValue[_Channel], 0.0f, 1.0f) * 255.0f);
				}
			}
		}
	}
}

void BFW::Rasterizer::Context::ClearColor(FrameBuffer& _FBO)
{
	if (_FBO.ColorHDR)
	{
		for (size_t _PositionY = 0; _PositionY < _FBO.ColorHDR->TextureChain[_FBO.ColorMip].GetHeight(); _PositionY++)
		{
			for (size_t _PositionX = 0; _PositionX < _FBO.ColorHDR->TextureChain[_FBO.ColorMip].GetWidth(); _PositionX++)
			{
				for (size_t _Channel = 0; _Channel < _FBO.ColorHDR->TextureChain[_FBO.ColorMip].GetChannelsCount(); _Channel++)
				{
					_FBO.ColorHDR->TextureChain[_FBO.ColorMip][_PositionY][_PositionX * _FBO.ColorHDR->TextureChain[_FBO.ColorMip].GetChannelsCount() + _Channel] = ClearColorValue[_Channel];
				}
			}
		}

		return;
	}

	if (_FBO.ColorSDR)
	{
		for (size_t _PositionY = 0; _PositionY < _FBO.ColorSDR->TextureChain[_FBO.ColorMip].GetHeight(); _PositionY++)
		{
			for (size_t _PositionX = 0; _PositionX < _FBO.ColorSDR->TextureChain[_FBO.ColorMip].GetWidth(); _PositionX++)
			{
				for (size_t _Channel = 0; _Channel < _FBO.ColorSDR->TextureChain[_FBO.ColorMip].GetChannelsCount(); _Channel++)
				{
					_FBO.ColorSDR->TextureChain[_FBO.ColorMip][_PositionY][_PositionX * _FBO.ColorSDR->TextureChain[_FBO.ColorMip].GetChannelsCount() + _Channel] = (uint8_t)(Math::Clamp(ClearColorValue[_Channel], 0.0f, 1.0f) * 255.0f);
				}
			}
		}
	}
}

void BFW::Rasterizer::Context::ClearDepth(FrameBuffer& _FBO)
{
	if (_FBO.Depth)
	{
		for (size_t _PositionY = 0; _PositionY < _FBO.Depth->TextureChain[_FBO.DepthMip].GetHeight(); _PositionY++)
		{
			for (size_t _PositionX = 0; _PositionX < _FBO.Depth->TextureChain[_FBO.DepthMip].GetWidth(); _PositionX++)
			{
				_FBO.Depth->TextureChain[_FBO.DepthMip][_PositionY][_PositionX] = Math::Clamp(ClearDepthValue, 0.0f, 1.0f);
			}
		}
	}
}

void BFW::Rasterizer::Context::DrawArrays(const uint8_t _ShapeType, const uint32_t _First, const size_t _Count, const size_t _InstanceCount, const VertexArray& _VAO, const Program& _Program, FrameBuffer& _FBO, const Vector<ShareGroup>& _ShareGroups)
{
	if (_ShapeType > _TriangleFanShapeType || _InstanceCount < 1 || !_Program.IsValid() || !_FBO.IsValid())
	{
		LastError = true;
		return;
	}

	IndexBuffer _IBO;

	_IBO.Data(_Count, nullptr);

	for (uint32_t _Index = 0; _Index < _Count; _Index++)
	{
		_IBO.DataVector[_Index] = _Index + _First;
	}

	Vector<const void*> _UniformBuffers;

	for (size_t _Index = 0; _Index < _Program.UniformBlocks.GetSize(); _Index++)
	{
		const size_t* _Binding = _Program.UniformBlockBindings.GetData(_Program.UniformBlocks[_Index].c_str());

		if (!_Binding || *_Binding >= UniformBufferBindings.GetSize() || UniformBufferBindings[*_Binding] == nullptr)
		{
			_UniformBuffers.PushBack(nullptr);
			continue;
		}

		_UniformBuffers.PushBack(UniformBufferBindings[*_Binding]->DataVector.GetData() + UniformBufferBindingOffsets[*_Binding]);
	}

	for (size_t _Instance = 0; _Instance < _InstanceCount; _Instance++)
	{
		Trie<Vertex> _Vertices = VertexPass(_VAO, _IBO, _First, _Program, _UniformBuffers, _Instance, _ShareGroups);

		uint8_t _NewShapeType = _ShapeType;
		Vector<Shape> _Shapes = GeometryPass(_ShapeType, _NewShapeType, _Vertices, _IBO, _Program, _UniformBuffers, _Instance, _ShareGroups);

		if (LastError)
		{
			return;
		}

		_Shapes = (Vector<Shape>&&)(ClippingPass(_NewShapeType, _Shapes));

		Vector<bool> _ValidShapes = CullingPass(_NewShapeType, _Shapes);

		RasterizingPass(_NewShapeType, _Shapes, _ValidShapes, _Program, _UniformBuffers, _FBO, _Instance, _ShareGroups);
	}
}

void BFW::Rasterizer::Context::DrawElements(const uint8_t _ShapeType, const size_t _Count, const void* _Indices, const size_t _InstanceCount, const VertexArray& _VAO, const Program& _Program, FrameBuffer& _FBO, const Vector<ShareGroup>& _ShareGroups)
{
	if (_ShapeType > _TriangleFanShapeType ||
		(size_t)(_Indices) % 4 != 0 ||
		_InstanceCount < 1 ||
		(!_VAO.IBO && !_Indices) ||
		(_VAO.IBO && _VAO.IBO->DataVector.GetSize() * 4 < (size_t)(_Indices) + _Count * 4) ||
		!_Program.IsValid() ||
		!_FBO.IsValid())
	{
		LastError = true;
		return;
	}

	IndexBuffer _IBO;

	_IBO.Data(_Count, nullptr);

	if (_VAO.IBO)
	{
		for (size_t _Index = 0; _Index < _Count; _Index++)
		{
			_IBO.DataVector[_Index] = ((uint32_t*)((uint8_t*)(_VAO.IBO->DataVector.GetData()) + (size_t)(_Indices)))[_Index];
		}
	}
	else
	{
		for (size_t _Index = 0; _Index < _Count; _Index++)
		{
			_IBO.DataVector[_Index] = ((uint32_t*)(_Indices))[_Index];
		}
	}

	Vector<const void*> _UniformBuffers;

	for (size_t _Index = 0; _Index < _Program.UniformBlocks.GetSize(); _Index++)
	{
		const size_t* _Binding = _Program.UniformBlockBindings.GetData(_Program.UniformBlocks[_Index].c_str());

		if (!_Binding || *_Binding >= UniformBufferBindings.GetSize() || UniformBufferBindings[*_Binding] == nullptr)
		{
			_UniformBuffers.PushBack(nullptr);
			continue;
		}

		_UniformBuffers.PushBack(UniformBufferBindings[*_Binding]->DataVector.GetData() + UniformBufferBindingOffsets[*_Binding]);
	}

	for (size_t _Instance = 0; _Instance < _InstanceCount; _Instance++)
	{
		Trie<Vertex> _Vertices = VertexPass(_VAO, _IBO, 0, _Program, _UniformBuffers, _Instance, _ShareGroups);

		uint8_t _NewShapeType = _ShapeType;
		Vector<Shape> _Shapes = GeometryPass(_ShapeType, _NewShapeType, _Vertices, _IBO, _Program, _UniformBuffers, _Instance, _ShareGroups);

		if (LastError)
		{
			return;
		}

		_Shapes = (Vector<Shape>&&)(ClippingPass(_NewShapeType, _Shapes));

		Vector<bool> _ValidShapes = CullingPass(_NewShapeType, _Shapes);

		RasterizingPass(_NewShapeType, _Shapes, _ValidShapes, _Program, _UniformBuffers, _FBO, _Instance, _ShareGroups);
	}
}

const BFW::Math::Vec4 BFW::Rasterizer::Context::Sample(const uint64_t _GUID, const Vector<ShareGroup>& _ShareGroups, const Math::Vec2& _TextureCoords, const float _MipLevel) const
{
	for (size_t _Group = 0; _Group < _ShareGroups.GetSize(); _Group++)
	{
		bool _Found = false;

		for (size_t _Index = 0; _Index < _ShareGroups[_Group].GetSize(); _Index++)
		{
			if (this == _ShareGroups[_Group][_Index])
			{
				_Found = true;
				break;
			}
		}

		if (!_Found)
		{
			continue;
		}

		for (size_t _Index = 0; _Index < _ShareGroups[_Group].GetSize(); _Index++)
		{
			const Texture** _Texture = _ShareGroups[_Group][_Index]->Textures.GetData(BFW_TO_STRING(_GUID).c_str());

			if (!_Texture)
			{
				continue;
			}

			return (*_Texture)->Sample(_TextureCoords, _MipLevel);
		}

		break;
	}

	return Math::Vec4(0.0f, 0.0f, 0.0f, 1.0f);
}

const BFW::Math::Vec4 BFW::Rasterizer::Context::Sample(const uint64_t _GUID, const Vector<ShareGroup>& _ShareGroups, const Math::Vec3& _Direction, const float _MipLevel) const
{
	for (size_t _Group = 0; _Group < _ShareGroups.GetSize(); _Group++)
	{
		bool _Found = false;

		for (size_t _Index = 0; _Index < _ShareGroups[_Group].GetSize(); _Index++)
		{
			if (this == _ShareGroups[_Group][_Index])
			{
				_Found = true;
				break;
			}
		}

		if (!_Found)
		{
			continue;
		}

		for (size_t _Index = 0; _Index < _ShareGroups[_Group].GetSize(); _Index++)
		{
			const CubeTexture** _Texture = _ShareGroups[_Group][_Index]->CubeTextures.GetData(BFW_TO_STRING(_GUID).c_str());

			if (!_Texture)
			{
				continue;
			}

			return (*_Texture)->Sample(_Direction, _MipLevel);
		}

		break;
	}

	return Math::Vec4(0.0f, 0.0f, 0.0f, 1.0f);
}

void BFW::Rasterizer::Context::SetClearColorValue(const float _XVal, const float _YVal, const float _ZVal, const float _WVal)
{
	ClearColorValue = Math::Vec4(_XVal, _YVal, _ZVal, _WVal);
}

void BFW::Rasterizer::Context::SetClearDepthValue(const float _ClearDepthValue)
{
	ClearDepthValue = _ClearDepthValue;
}

void BFW::Rasterizer::Context::SetViewPort(const intptr_t _ViewPortX, const intptr_t _ViewPortY, const size_t _ViewPortWidth, const size_t _ViewPortHeight)
{
	ViewPortX = _ViewPortX;
	ViewPortY = _ViewPortY;
	ViewPortWidth = _ViewPortWidth;
	ViewPortHeight = _ViewPortHeight;
}

const bool BFW::Rasterizer::Context::SetCullingType(const uint8_t _CullingType)
{
	if (_CullingType > _CounterClockWiseCullingType)
	{
		return false;
	}

	CullingType = _CullingType;

	return true;
}

const bool BFW::Rasterizer::Context::SetDepthTestingType(const uint8_t _DepthTestingType)
{
	if (_DepthTestingType > _HigherOrEqualDepthTestingType)
	{
		return false;
	}

	DepthTestingType = _DepthTestingType;

	return true;
}

const bool BFW::Rasterizer::Context::SetBlendingType(const uint8_t _BlendingType)
{
	if (_BlendingType > _AdditiveBlendingType)
	{
		return false;
	}

	BlendingType = _BlendingType;

	return true;
}

void BFW::Rasterizer::Context::SetPointSize(const float _PointSize)
{
	PointSize = _PointSize;
}

void BFW::Rasterizer::Context::SetLineWidth(const float _LineWidth)
{
	LineWidth = _LineWidth;
}

void BFW::Rasterizer::Context::SetTextureGUID(const Texture* _Texture, const uint64_t _GUID)
{
	if (!_GUID)
	{
		LastError = true;
		return;
	}

	if (!_Texture)
	{
		Textures.Erase(BFW_TO_STRING(_GUID).c_str());

		for (size_t _Index = 0; _Index < TextureGUIDs.GetSize(); _Index++)
		{
			if (TextureGUIDs[_Index] == _GUID)
			{
				TextureGUIDs.Erase(_Index);
				break;
			}
		}

		return;
	}

	Textures.Push(BFW_TO_STRING(_GUID).c_str(), _Texture);

	for (size_t _Index = 0; _Index < TextureGUIDs.GetSize(); _Index++)
	{
		if (TextureGUIDs[_Index] == _GUID)
		{
			return;
		}
	}

	TextureGUIDs.PushBack(_GUID);
}

void BFW::Rasterizer::Context::SetCubeTextureGUID(const CubeTexture* _Texture, const uint64_t _GUID)
{
	if (!_GUID)
	{
		LastError = true;
		return;
	}

	if (!_Texture)
	{
		CubeTextures.Erase(BFW_TO_STRING(_GUID).c_str());

		for (size_t _Index = 0; _Index < CubeTextureGUIDs.GetSize(); _Index++)
		{
			if (CubeTextureGUIDs[_Index] == _GUID)
			{
				CubeTextureGUIDs.Erase(_Index);
				break;
			}
		}

		return;
	}

	CubeTextures.Push(BFW_TO_STRING(_GUID).c_str(), _Texture);

	for (size_t _Index = 0; _Index < CubeTextureGUIDs.GetSize(); _Index++)
	{
		if (CubeTextureGUIDs[_Index] == _GUID)
		{
			return;
		}
	}

	CubeTextureGUIDs.PushBack(_GUID);
}

void BFW::Rasterizer::Context::SetUniformBufferBinding(const size_t _Slot, const UniformBuffer* _UniformBufferBinding, const size_t _UniformBufferBindingOffset, const size_t _UniformBufferBindingSize)
{
	if ((_UniformBufferBinding != nullptr && !_UniformBufferBindingSize) || (_UniformBufferBinding != nullptr && (_UniformBufferBindingOffset >= _UniformBufferBinding->DataVector.GetSize() || _UniformBufferBindingOffset + _UniformBufferBindingSize > _UniformBufferBinding->DataVector.GetSize())))
	{
		LastError = true;
		return;
	}

	size_t _CurrentSize = UniformBufferBindings.GetSize();

	UniformBufferBindings.Reserve(_Slot + 1);
	UniformBufferBindingOffsets.Reserve(_Slot + 1);

	for (size_t _Index = _CurrentSize; _Index < _Slot + 1; _Index++)
	{
		UniformBufferBindings.PushBack(nullptr);
		UniformBufferBindingOffsets.PushBack(0);
	}

	UniformBufferBindings[_Slot] = _UniformBufferBinding;
	UniformBufferBindingOffsets[_Slot] = _UniformBufferBindingOffset;

	while (UniformBufferBindings.GetSize() && UniformBufferBindings[UniformBufferBindings.GetSize() - 1] == nullptr)
	{
		UniformBufferBindings.Erase(UniformBufferBindings.GetSize() - 1);
		UniformBufferBindingOffsets.Erase(UniformBufferBindingOffsets.GetSize() - 1);
	}
}

BFW::Rasterizer::Context& BFW::Rasterizer::Context::operator= (const Context& _Other)
{
	if (this == &_Other)
	{
		return *this;
	}

	for (size_t _Index = 0; _Index < TextureGUIDs.GetSize(); _Index++)
	{
		GUID::Release(TextureGUIDs[_Index]);
	}

	for (size_t _Index = 0; _Index < CubeTextureGUIDs.GetSize(); _Index++)
	{
		GUID::Release(CubeTextureGUIDs[_Index]);
	}

	ClearColorValue = _Other.ClearColorValue;
	ClearDepthValue = _Other.ClearDepthValue;
	ViewPortX = _Other.ViewPortX;
	ViewPortY = _Other.ViewPortY;
	ViewPortWidth = _Other.ViewPortWidth;
	ViewPortHeight = _Other.ViewPortHeight;
	CullingType = _Other.CullingType;
	DepthTestingType = _Other.DepthTestingType;
	BlendingType = _Other.BlendingType;
	PointSize = _Other.PointSize;
	LineWidth = _Other.LineWidth;
	TextureGUIDs.Clear();
	Textures.Clear();
	CubeTextureGUIDs.Clear();
	CubeTextures.Clear();
	UniformBufferBindings = _Other.UniformBufferBindings;
	UniformBufferBindingOffsets = _Other.UniformBufferBindingOffsets;

	return *this;
}

BFW::Rasterizer::Context& BFW::Rasterizer::Context::operator= (Context&& _Other) noexcept
{
	if (this == &_Other)
	{
		return *this;
	}

	for (size_t _Index = 0; _Index < TextureGUIDs.GetSize(); _Index++)
	{
		GUID::Release(TextureGUIDs[_Index]);
	}

	for (size_t _Index = 0; _Index < CubeTextureGUIDs.GetSize(); _Index++)
	{
		GUID::Release(CubeTextureGUIDs[_Index]);
	}

	ClearColorValue = (Math::Vec4&&)(_Other.ClearColorValue);
	ClearDepthValue = _Other.ClearDepthValue;
	ViewPortX = _Other.ViewPortX;
	ViewPortY = _Other.ViewPortY;
	ViewPortWidth = _Other.ViewPortWidth;
	ViewPortHeight = _Other.ViewPortHeight;
	CullingType = _Other.CullingType;
	DepthTestingType = _Other.DepthTestingType;
	BlendingType = _Other.BlendingType;
	PointSize = _Other.PointSize;
	LineWidth = _Other.LineWidth;
	TextureGUIDs = (Vector<uint64_t>&&)(_Other.TextureGUIDs);
	Textures = (Trie<const Texture*>&&)(_Other.Textures);
	CubeTextureGUIDs = (Vector<uint64_t>&&)(_Other.CubeTextureGUIDs);
	CubeTextures = (Trie<const CubeTexture*>&&)(_Other.CubeTextures);
	UniformBufferBindings = (Vector<const UniformBuffer*>&&)(_Other.UniformBufferBindings);
	UniformBufferBindingOffsets = (Vector<size_t>&&)(_Other.UniformBufferBindingOffsets);

	_Other.ClearDepthValue = 1.0f;
	_Other.ViewPortX = 0;
	_Other.ViewPortY = 0;
	_Other.ViewPortWidth = 0;
	_Other.ViewPortHeight = 0;
	_Other.CullingType = _NoCullingType;
	_Other.DepthTestingType = _NoDepthTestingType;
	_Other.BlendingType = _NoBlendingType;
	_Other.PointSize = 1.0f;
	_Other.LineWidth = 1.0f;

	return *this;
}

const BFW::Trie<BFW::Rasterizer::Vertex> BFW::Rasterizer::Context::VertexPass(const VertexArray& _VAO, const IndexBuffer& _IBO, const uint32_t _First, const Program& _Program, const Vector<const void*>& _UniformBuffers, const size_t _Instance, const Vector<ShareGroup>& _ShareGroups)
{
	Vector<uint32_t> _IBOEntries;

	for (size_t _IBOEntry = 0; _IBOEntry < _IBO.DataVector.GetSize(); _IBOEntry++)
	{
		bool _Found = false;

		for (size_t _IBOEntry2 = 0; _IBOEntry2 < _IBOEntry; _IBOEntry2++)
		{
			if (_IBO.DataVector[_IBOEntry] == _IBO.DataVector[_IBOEntry2])
			{
				_Found = true;
				break;
			}
		}

		if (_Found)
		{
			continue;
		}

		_IBOEntries.PushBack(_IBO.DataVector[_IBOEntry]);
	}

	Trie<Vertex> _Result;

	for (size_t _IBOEntry = 0; _IBOEntry < _IBOEntries.GetSize(); _IBOEntry++)
	{
		_Result.Emplace(BFW_TO_STRING(_IBOEntries[_IBOEntry]).c_str(), Vertex());
	}

	Vector<size_t> _Sizes = { 4, 1, 1, 2, 2, 4, 4, 8, 8 };

	Vector<std::thread> _Threads;
	_Threads.Reserve(_Program.ThreadsCountVertexShader);

	for (size_t _ThreadIndex = 0; _ThreadIndex < _Program.ThreadsCountVertexShader; _ThreadIndex++)
	{
		_Threads.EmplaceBack
		(
			std::thread
			(
				[](const size_t _ThreadIndex, const size_t _ThreadsCount, Trie<Vertex>& _Result, const VertexArray& _VAO, const Vector<size_t>& _Sizes, const Vector<uint32_t>& _IBOEntries, const uint32_t _First, const Program& _Program, const Vector<const void*>& _UniformBuffers, const Context& _Context, const size_t _Instance, const Vector<ShareGroup>& _ShareGroups)
				{
					for (size_t _IBOEntry = _IBOEntries.GetSize() * _ThreadIndex / _ThreadsCount; _IBOEntry < _IBOEntries.GetSize() * (_ThreadIndex + 1) / _ThreadsCount; _IBOEntry++)
					{
						Vertex& _Vertex = _Result[BFW_TO_STRING(_IBOEntries[_IBOEntry]).c_str()];

						if (_Program.VaryingsVertexToGeometry)
						{
							_Vertex.Varyings = UniquePointer<float>::MakeUniqueArray(_Program.VaryingsVertexToGeometry);
						}

						if (_Program.FlatsVertexToGeometry)
						{
							_Vertex.Flats = UniquePointer<uint8_t>::MakeUniqueArray(_Program.FlatsVertexToGeometry);
						}

						Vector<uint8_t> _VertexData;

						for (size_t _VAOEntry = 0; _VAOEntry < _VAO.EnabledEntries.GetSize(); _VAOEntry++)
						{
							if (!_VAO.EnabledEntries[_VAOEntry])
							{
								continue;
							}

							uint8_t _DataType = _VAO.Entries[_VAOEntry].DataType;

							if (_VAO.Entries[_VAOEntry].Normalize && _VAO.Entries[_VAOEntry].DataType != _FloatDataType)
							{
								_DataType = _FloatDataType;
							}

							for (size_t _Index = 0; _Index < _VAO.Entries[_VAOEntry].Count * _Sizes[_DataType]; _Index++)
							{
								_VertexData.PushBack(0);
							}

							if (_IBOEntries[_IBOEntry] >= _VAO.Entries[_VAOEntry].VBO->DataVector.GetSize() / _VAO.Entries[_VAOEntry].Stride)
							{
								continue;
							}

							if (!_VAO.Entries[_VAOEntry].Normalize || _VAO.Entries[_VAOEntry].DataType == _FloatDataType)
							{
								for (size_t _Index = 0; _Index < _VAO.Entries[_VAOEntry].Count * _Sizes[_VAO.Entries[_VAOEntry].DataType]; _Index++)
								{
									_VertexData[_VertexData.GetSize() - _VAO.Entries[_VAOEntry].Count * _Sizes[_DataType] + _Index] = _VAO.Entries[_VAOEntry].VBO->DataVector[_IBOEntries[_IBOEntry] * _VAO.Entries[_VAOEntry].Stride + _VAO.Entries[_VAOEntry].Offset + _Index];
								}

								continue;
							}

							Vector<uint8_t> _AuxVertexData;

							for (size_t _Index = 0; _Index < _VAO.Entries[_VAOEntry].Count * _Sizes[_VAO.Entries[_VAOEntry].DataType]; _Index++)
							{
								_AuxVertexData.PushBack(_VAO.Entries[_VAOEntry].VBO->DataVector[_IBOEntries[_IBOEntry] * _VAO.Entries[_VAOEntry].Stride + _VAO.Entries[_VAOEntry].Offset + _Index]);
							}

							if (_VAO.Entries[_VAOEntry].DataType == _8BitIntDataType)
							{
								for (size_t _Index = 0; _Index < _VAO.Entries[_VAOEntry].Count; _Index++)
								{
									float* _Dest = (float*)(_VertexData.GetData() + _VertexData.GetSize()) - _VAO.Entries[_VAOEntry].Count;
									int8_t* _Src = (int8_t*)(_AuxVertexData.GetData() + _AuxVertexData.GetSize()) - _VAO.Entries[_VAOEntry].Count;
									_Dest[_Index] = Math::Max((float)(_Src[_Index]) / std::numeric_limits<int8_t>::max(), -1.0f);
								}
							}

							if (_VAO.Entries[_VAOEntry].DataType == _8BitUnsignedIntDataType)
							{
								for (size_t _Index = 0; _Index < _VAO.Entries[_VAOEntry].Count; _Index++)
								{
									float* _Dest = (float*)(_VertexData.GetData() + _VertexData.GetSize()) - _VAO.Entries[_VAOEntry].Count;
									uint8_t* _Src = (uint8_t*)(_AuxVertexData.GetData() + _AuxVertexData.GetSize()) - _VAO.Entries[_VAOEntry].Count;
									_Dest[_Index] = (float)(_Src[_Index]) / std::numeric_limits<uint8_t>::max();
								}
							}

							if (_VAO.Entries[_VAOEntry].DataType == _16BitIntDataType)
							{
								for (size_t _Index = 0; _Index < _VAO.Entries[_VAOEntry].Count; _Index++)
								{
									float* _Dest = (float*)(_VertexData.GetData() + _VertexData.GetSize()) - _VAO.Entries[_VAOEntry].Count;
									int16_t* _Src = (int16_t*)(_AuxVertexData.GetData() + _AuxVertexData.GetSize()) - _VAO.Entries[_VAOEntry].Count;
									_Dest[_Index] = Math::Max((float)(_Src[_Index]) / std::numeric_limits<int16_t>::max(), -1.0f);
								}
							}

							if (_VAO.Entries[_VAOEntry].DataType == _16BitUnsignedIntDataType)
							{
								for (size_t _Index = 0; _Index < _VAO.Entries[_VAOEntry].Count; _Index++)
								{
									float* _Dest = (float*)(_VertexData.GetData() + _VertexData.GetSize()) - _VAO.Entries[_VAOEntry].Count;
									uint16_t* _Src = (uint16_t*)(_AuxVertexData.GetData() + _AuxVertexData.GetSize()) - _VAO.Entries[_VAOEntry].Count;
									_Dest[_Index] = (float)(_Src[_Index]) / std::numeric_limits<uint16_t>::max();
								}
							}

							if (_VAO.Entries[_VAOEntry].DataType == _32BitIntDataType)
							{
								for (size_t _Index = 0; _Index < _VAO.Entries[_VAOEntry].Count; _Index++)
								{
									float* _Dest = (float*)(_VertexData.GetData() + _VertexData.GetSize()) - _VAO.Entries[_VAOEntry].Count;
									int32_t* _Src = (int32_t*)(_AuxVertexData.GetData() + _AuxVertexData.GetSize()) - _VAO.Entries[_VAOEntry].Count;
									_Dest[_Index] = Math::Max((float)(_Src[_Index]) / std::numeric_limits<int32_t>::max(), -1.0f);
								}
							}

							if (_VAO.Entries[_VAOEntry].DataType == _32BitUnsignedIntDataType)
							{
								for (size_t _Index = 0; _Index < _VAO.Entries[_VAOEntry].Count; _Index++)
								{
									float* _Dest = (float*)(_VertexData.GetData() + _VertexData.GetSize()) - _VAO.Entries[_VAOEntry].Count;
									uint32_t* _Src = (uint32_t*)(_AuxVertexData.GetData() + _AuxVertexData.GetSize()) - _VAO.Entries[_VAOEntry].Count;
									_Dest[_Index] = (float)(_Src[_Index]) / std::numeric_limits<uint32_t>::max();
								}
							}

							if (_VAO.Entries[_VAOEntry].DataType == _64BitIntDataType)
							{
								for (size_t _Index = 0; _Index < _VAO.Entries[_VAOEntry].Count; _Index++)
								{
									float* _Dest = (float*)(_VertexData.GetData() + _VertexData.GetSize()) - _VAO.Entries[_VAOEntry].Count;
									int64_t* _Src = (int64_t*)(_AuxVertexData.GetData() + _AuxVertexData.GetSize()) - _VAO.Entries[_VAOEntry].Count;
									_Dest[_Index] = Math::Max((float)(_Src[_Index]) / std::numeric_limits<int64_t>::max(), -1.0f);
								}
							}

							if (_VAO.Entries[_VAOEntry].DataType == _64BitUnsignedIntDataType)
							{
								for (size_t _Index = 0; _Index < _VAO.Entries[_VAOEntry].Count; _Index++)
								{
									float* _Dest = (float*)(_VertexData.GetData() + _VertexData.GetSize()) - _VAO.Entries[_VAOEntry].Count;
									uint64_t* _Src = (uint64_t*)(_AuxVertexData.GetData() + _AuxVertexData.GetSize()) - _VAO.Entries[_VAOEntry].Count;
									_Dest[_Index] = (float)(_Src[_Index]) / std::numeric_limits<uint64_t>::max();
								}
							}
						}

						try
						{
							_Vertex.Position = _Program.VertexShader(_VertexData.GetData(), _IBOEntries[_IBOEntry] - _First, _Vertex.Varyings.GetData(), _Vertex.Flats.GetData(), _Program.Uniforms, _UniformBuffers, _Context, _ShareGroups, _Instance);
						}
						catch (...)
						{
							continue;
						}
					}
				},
				_ThreadIndex, _Program.ThreadsCountVertexShader, std::ref(_Result), std::ref(_VAO), std::ref(_Sizes), std::ref(_IBOEntries), _First, std::ref(_Program), std::ref(_UniformBuffers), std::ref(*this), _Instance, std::ref(_ShareGroups)
			)
		);
	}

	for (size_t _ThreadIndex = 0; _ThreadIndex < _Threads.GetSize(); _ThreadIndex++)
	{
		_Threads[_ThreadIndex].join();
	}

	return _Result;
}

const BFW::Vector<BFW::Rasterizer::Shape> BFW::Rasterizer::Context::GeometryPass(const uint8_t _ShapeType, uint8_t& _NewShapeType, const Trie<Vertex>& _Vertices, const IndexBuffer& _IBO, const Program& _Program, const Vector<const void*>& _UniformBuffers, const size_t _Instance, const Vector<ShareGroup>& _ShareGroups)
{
	uint8_t _GeometryShaderInShapeType = _PointShapeType;
	Vector<Shape> _Shapes;

	switch (_ShapeType)
	{
	case _PointShapeType:
	{
		_GeometryShaderInShapeType = _PointShapeType;

		for (size_t _Index = 0; _Index < _IBO.DataVector.GetSize(); _Index++)
		{
			_Shapes.EmplaceBack({ _Vertices[BFW_TO_STRING(_IBO.DataVector[_Index]).c_str()] });
		}

		break;
	}
	case _LineShapeType:
	{
		_GeometryShaderInShapeType = _LineShapeType;

		for (size_t _Index = 0; _Index < _IBO.DataVector.GetSize() / 2; _Index++)
		{
			_Shapes.EmplaceBack({ _Vertices[BFW_TO_STRING(_IBO.DataVector[_Index * 2]).c_str()], _Vertices[BFW_TO_STRING(_IBO.DataVector[_Index * 2 + 1]).c_str()] });
		}

		break;
	}
	case _LineStripShapeType:
	{
		_GeometryShaderInShapeType = _LineShapeType;

		for (size_t _Index = 0; _IBO.DataVector.GetSize() > 1 && _Index < _IBO.DataVector.GetSize() - 1; _Index++)
		{
			_Shapes.EmplaceBack({ _Vertices[BFW_TO_STRING(_IBO.DataVector[_Index]).c_str()], _Vertices[BFW_TO_STRING(_IBO.DataVector[_Index + 1]).c_str()] });
		}

		break;
	}
	case _LineLoopShapeType:
	{
		_GeometryShaderInShapeType = _LineShapeType;

		for (size_t _Index = 0; _Index < _IBO.DataVector.GetSize(); _Index++)
		{
			_Shapes.EmplaceBack({ _Vertices[BFW_TO_STRING(_IBO.DataVector[_Index]).c_str()], _Vertices[BFW_TO_STRING(_IBO.DataVector[(_Index + 1) % _IBO.DataVector.GetSize()]).c_str()] });
		}

		break;
	}
	case _TriangleShapeType:
	{
		_GeometryShaderInShapeType = _TriangleShapeType;

		for (size_t _Index = 0; _Index < _IBO.DataVector.GetSize() / 3; _Index++)
		{
			_Shapes.EmplaceBack({ _Vertices[BFW_TO_STRING(_IBO.DataVector[_Index * 3]).c_str()], _Vertices[BFW_TO_STRING(_IBO.DataVector[_Index * 3 + 1]).c_str()], _Vertices[BFW_TO_STRING(_IBO.DataVector[_Index * 3 + 2]).c_str()] });
		}

		break;
	}
	case _TriangleStripShapeType:
	{
		_GeometryShaderInShapeType = _TriangleShapeType;

		bool _Order = false;

		for (size_t _Index = 0; _IBO.DataVector.GetSize() > 2 && _Index < _IBO.DataVector.GetSize() - 2; _Index++)
		{
			if (!_Order)
			{
				_Shapes.EmplaceBack({ _Vertices[BFW_TO_STRING(_IBO.DataVector[_Index]).c_str()], _Vertices[BFW_TO_STRING(_IBO.DataVector[_Index + 1]).c_str()], _Vertices[BFW_TO_STRING(_IBO.DataVector[_Index + 2]).c_str()] });
			}
			else
			{
				_Shapes.EmplaceBack({ _Vertices[BFW_TO_STRING(_IBO.DataVector[_Index + 1]).c_str()], _Vertices[BFW_TO_STRING(_IBO.DataVector[_Index]).c_str()], _Vertices[BFW_TO_STRING(_IBO.DataVector[_Index + 2]).c_str()] });
			}

			_Order = !_Order;
		}

		break;
	}
	case _TriangleFanShapeType:
	{
		_GeometryShaderInShapeType = _TriangleShapeType;

		for (size_t _Index = 1; _IBO.DataVector.GetSize() > 2 && _Index < _IBO.DataVector.GetSize() - 1; _Index++)
		{
			_Shapes.EmplaceBack({ _Vertices[BFW_TO_STRING(_IBO.DataVector[0]).c_str()], _Vertices[BFW_TO_STRING(_IBO.DataVector[_Index]).c_str()], _Vertices[BFW_TO_STRING(_IBO.DataVector[_Index + 1]).c_str()] });
		}

		break;
	}
	default:
	{
		LastError = true;
		return Vector<Shape>();
	}
	}

	if (!_Program.GeometryShader)
	{
		_NewShapeType = _GeometryShaderInShapeType;
		return _Shapes;
	}

	if (_Program.GeometryShaderInShapeType != _GeometryShaderInShapeType)
	{
		LastError = true;
		return Vector<Shape>();
	}

	Vector<Vector<Shape>> _Results(_Program.ThreadsCountGeometryShader);

	Vector<std::thread> _Threads;
	_Threads.Reserve(_Program.ThreadsCountGeometryShader);
	bool _Error = false;

	for (size_t _ThreadIndex = 0; _ThreadIndex < _Program.ThreadsCountGeometryShader; _ThreadIndex++)
	{
		_Threads.EmplaceBack
		(
			std::thread
			(
				[](const size_t _ThreadIndex, const size_t _ThreadsCount, bool& _Error, Vector<Shape>& _Result, const Vector<Shape>& _Shapes, const Program& _Program, const Vector<const void*>& _UniformBuffers, const Context& _Context, const size_t _Instance, const Vector<ShareGroup>& _ShareGroups)
				{
					for (size_t _ShapeIndex = _Shapes.GetSize() * _ThreadIndex / _ThreadsCount; _ShapeIndex < _Shapes.GetSize() * (_ThreadIndex + 1) / _ThreadsCount; _ShapeIndex++)
					{
						if (_Error)
						{
							return;
						}

						GeometryShaderOutput _GeometryShaderOutput;

						try
						{
							_Program.GeometryShader(_Shapes[_ShapeIndex], _GeometryShaderOutput, _Program.Uniforms, _UniformBuffers, _Context, _ShareGroups, _Instance);
						}
						catch (...)
						{
							continue;
						}

						for (size_t _Index = 0; _Index < _GeometryShaderOutput.EmittedVertices.GetSize(); _Index++)
						{
							if (_GeometryShaderOutput.EmittedVertices[_Index].Varyings.GetSize() != _Program.VaryingsGeometryToFragment || _GeometryShaderOutput.EmittedVertices[_Index].Flats.GetSize() != _Program.FlatsGeometryToFragment)
							{
								_Error = true;
								return;
							}
						}

						if (_Program.GeometryShaderOutShapeType == _PointShapeType)
						{
							for (size_t _Primitive = 0; _Primitive < _GeometryShaderOutput.EmittedVertices.GetSize(); _Primitive++)
							{
								_Result.EmplaceBack({ _GeometryShaderOutput.EmittedVertices[_Primitive] });
							}
						}

						if (_Program.GeometryShaderOutShapeType == _LineStripShapeType)
						{
							size_t _Last = 0;

							for (size_t _Primitive = 0; _Primitive < _GeometryShaderOutput.EmittedPrimitives.GetSize() + 1; _Primitive++)
							{
								size_t _Current = _GeometryShaderOutput.EmittedVertices.GetSize();

								if (_Primitive < _GeometryShaderOutput.EmittedPrimitives.GetSize())
								{
									_Current = _GeometryShaderOutput.EmittedPrimitives[_Primitive];
								}

								for (size_t _Index = 0; _Index + 1 < _Current - _Last; _Index++)
								{
									_Result.EmplaceBack({ _GeometryShaderOutput.EmittedVertices[_Last + _Index], _GeometryShaderOutput.EmittedVertices[_Last + _Index + 1] });
								}

								_Last = _Current;
							}
						}

						if (_Program.GeometryShaderOutShapeType == _TriangleStripShapeType)
						{
							size_t _Last = 0;

							for (size_t _Primitive = 0; _Primitive < _GeometryShaderOutput.EmittedPrimitives.GetSize() + 1; _Primitive++)
							{
								size_t _Current = _GeometryShaderOutput.EmittedVertices.GetSize();

								if (_Primitive < _GeometryShaderOutput.EmittedPrimitives.GetSize())
								{
									_Current = _GeometryShaderOutput.EmittedPrimitives[_Primitive];
								}

								for (size_t _Index = 0; _Index + 2 < _Current - _Last; _Index++)
								{
									if (_Index % 2 == 0)
									{
										_Result.EmplaceBack({ _GeometryShaderOutput.EmittedVertices[_Last + _Index], _GeometryShaderOutput.EmittedVertices[_Last + _Index + 1], _GeometryShaderOutput.EmittedVertices[_Last + _Index + 2] });
									}
									else
									{
										_Result.EmplaceBack({ _GeometryShaderOutput.EmittedVertices[_Last + _Index + 1], _GeometryShaderOutput.EmittedVertices[_Last + _Index + 0], _GeometryShaderOutput.EmittedVertices[_Last + _Index + 2] });
									}
								}

								_Last = _Current;
							}
						}
					}
				},
				_ThreadIndex, _Program.ThreadsCountGeometryShader, std::ref(_Error), std::ref(_Results[_ThreadIndex]), std::ref(_Shapes), std::ref(_Program), std::ref(_UniformBuffers), std::ref(*this), _Instance, std::ref(_ShareGroups)
			)
		);
	}

	for (size_t _ThreadIndex = 0; _ThreadIndex < _Threads.GetSize(); _ThreadIndex++)
	{
		_Threads[_ThreadIndex].join();
	}

	if (_Program.GeometryShaderOutShapeType == _PointShapeType)
	{
		_NewShapeType = _PointShapeType;
	}

	if (_Program.GeometryShaderOutShapeType == _LineStripShapeType)
	{
		_NewShapeType = _LineShapeType;
	}

	if (_Program.GeometryShaderOutShapeType == _TriangleStripShapeType)
	{
		_NewShapeType = _TriangleShapeType;
	}

	_Shapes.Clear();

	if (_Error)
	{
		LastError = true;
		return _Shapes;
	}

	for (size_t _ThreadIndex = 0; _ThreadIndex < _Results.GetSize(); _ThreadIndex++)
	{
		for (size_t _ShapeIndex = 0; _ShapeIndex < _Results[_ThreadIndex].GetSize(); _ShapeIndex++)
		{
			_Shapes.EmplaceBack((Shape&&)(_Results[_ThreadIndex][_ShapeIndex]));
		}
	}

	return _Shapes;
}

const BFW::Vector<BFW::Rasterizer::Shape> BFW::Rasterizer::Context::ClippingPass(const uint8_t _ShapeType, Vector<Shape>& _Shapes)
{
	Vector<Shape> _Result;

	if (_ShapeType == _PointShapeType)
	{
		Vector<Shape> _NearResult;

		for (size_t _Shape = 0; _Shape < _Shapes.GetSize(); _Shape++)
		{
			bool _Inside0 = _Shapes[_Shape][0].Position.z >= -_Shapes[_Shape][0].Position.w;

			uint8_t _CountInside = (uint8_t)(_Inside0);

			if (_CountInside == 0)
			{
				continue;
			}

			_NearResult.PushBack(_Shapes[_Shape]);
		}

		for (size_t _Shape = 0; _Shape < _NearResult.GetSize(); _Shape++)
		{
			bool _Inside0 = _NearResult[_Shape][0].Position.z <= _NearResult[_Shape][0].Position.w;

			uint8_t _CountInside = (uint8_t)(_Inside0);

			if (_CountInside == 0)
			{
				continue;
			}

			_Result.PushBack(_NearResult[_Shape]);
		}
	}

	if (_ShapeType == _LineShapeType)
	{
		Vector<Shape> _NearResult;

		for (size_t _Shape = 0; _Shape < _Shapes.GetSize(); _Shape++)
		{
			bool _Inside0 = _Shapes[_Shape][0].Position.z >= -_Shapes[_Shape][0].Position.w;
			bool _Inside1 = _Shapes[_Shape][1].Position.z >= -_Shapes[_Shape][1].Position.w;

			uint8_t _CountInside = (uint8_t)(_Inside0) + (uint8_t)(_Inside1);

			if (_CountInside == 0)
			{
				continue;
			}

			if (_CountInside == 2)
			{
				_NearResult.PushBack(_Shapes[_Shape]);
				continue;
			}

			if (_Inside0 && !_Inside1)
			{
				float _T1 = (_Shapes[_Shape][1].Position.z + _Shapes[_Shape][1].Position.w) / (_Shapes[_Shape][1].Position.z - _Shapes[_Shape][0].Position.z + _Shapes[_Shape][1].Position.w - _Shapes[_Shape][0].Position.w);
				_NearResult.PushBack({ _Shapes[_Shape][0], Vertex::Mix(_Shapes[_Shape][1], _Shapes[_Shape][0], _T1) });
				continue;
			}

			float _T0 = (_Shapes[_Shape][0].Position.z + _Shapes[_Shape][0].Position.w) / (_Shapes[_Shape][0].Position.z - _Shapes[_Shape][1].Position.z + _Shapes[_Shape][0].Position.w - _Shapes[_Shape][1].Position.w);
			_NearResult.PushBack({ Vertex::Mix(_Shapes[_Shape][0], _Shapes[_Shape][1], _T0), _Shapes[_Shape][1] });
		}

		for (size_t _Shape = 0; _Shape < _NearResult.GetSize(); _Shape++)
		{
			bool _Inside0 = _NearResult[_Shape][0].Position.z <= _NearResult[_Shape][0].Position.w;
			bool _Inside1 = _NearResult[_Shape][1].Position.z <= _NearResult[_Shape][1].Position.w;

			uint8_t _CountInside = (uint8_t)(_Inside0) + (uint8_t)(_Inside1);

			if (_CountInside == 0)
			{
				continue;
			}

			if (_CountInside == 2)
			{
				_Result.PushBack(_NearResult[_Shape]);
				continue;
			}

			if (_Inside0 && !_Inside1)
			{
				float _T1 = (_NearResult[_Shape][1].Position.z - _NearResult[_Shape][1].Position.w) / (_NearResult[_Shape][1].Position.z - _NearResult[_Shape][0].Position.z - _NearResult[_Shape][1].Position.w + _NearResult[_Shape][0].Position.w);
				_Result.PushBack({ _NearResult[_Shape][0], Vertex::Mix(_NearResult[_Shape][1], _NearResult[_Shape][0], _T1) });
				continue;
			}

			float _T0 = (_NearResult[_Shape][0].Position.z - _NearResult[_Shape][0].Position.w) / (_NearResult[_Shape][0].Position.z - _NearResult[_Shape][1].Position.z - _NearResult[_Shape][0].Position.w + _NearResult[_Shape][1].Position.w);
			_Result.PushBack({ Vertex::Mix(_NearResult[_Shape][0], _NearResult[_Shape][1], _T0), _NearResult[_Shape][1] });
		}
	}

	if (_ShapeType == _TriangleShapeType)
	{
		Vector<Shape> _NearResult;

		for (size_t _Shape = 0; _Shape < _Shapes.GetSize(); _Shape++)
		{
			bool _Inside0 = _Shapes[_Shape][0].Position.z >= -_Shapes[_Shape][0].Position.w;
			bool _Inside1 = _Shapes[_Shape][1].Position.z >= -_Shapes[_Shape][1].Position.w;
			bool _Inside2 = _Shapes[_Shape][2].Position.z >= -_Shapes[_Shape][2].Position.w;

			uint8_t _CountInside = (uint8_t)(_Inside0) + (uint8_t)(_Inside1) + (uint8_t)(_Inside2);

			if (_CountInside == 0)
			{
				continue;
			}

			if (_CountInside == 3)
			{
				_NearResult.PushBack(_Shapes[_Shape]);
				continue;
			}

			if (_CountInside == 1)
			{
				if (_Inside0)
				{
					float _T1 = (_Shapes[_Shape][1].Position.z + _Shapes[_Shape][1].Position.w) / (_Shapes[_Shape][1].Position.z - _Shapes[_Shape][0].Position.z + _Shapes[_Shape][1].Position.w - _Shapes[_Shape][0].Position.w);
					float _T2 = (_Shapes[_Shape][2].Position.z + _Shapes[_Shape][2].Position.w) / (_Shapes[_Shape][2].Position.z - _Shapes[_Shape][0].Position.z + _Shapes[_Shape][2].Position.w - _Shapes[_Shape][0].Position.w);
					_NearResult.PushBack({ _Shapes[_Shape][0], Vertex::Mix(_Shapes[_Shape][1], _Shapes[_Shape][0], _T1), Vertex::Mix(_Shapes[_Shape][2], _Shapes[_Shape][0], _T2) });
				}

				if (_Inside1)
				{
					float _T0 = (_Shapes[_Shape][0].Position.z + _Shapes[_Shape][0].Position.w) / (_Shapes[_Shape][0].Position.z - _Shapes[_Shape][1].Position.z + _Shapes[_Shape][0].Position.w - _Shapes[_Shape][1].Position.w);
					float _T2 = (_Shapes[_Shape][2].Position.z + _Shapes[_Shape][2].Position.w) / (_Shapes[_Shape][2].Position.z - _Shapes[_Shape][1].Position.z + _Shapes[_Shape][2].Position.w - _Shapes[_Shape][1].Position.w);
					_NearResult.PushBack({ Vertex::Mix(_Shapes[_Shape][0], _Shapes[_Shape][1], _T0), _Shapes[_Shape][1], Vertex::Mix(_Shapes[_Shape][2], _Shapes[_Shape][1], _T2) });
				}

				if (_Inside2)
				{
					float _T0 = (_Shapes[_Shape][0].Position.z + _Shapes[_Shape][0].Position.w) / (_Shapes[_Shape][0].Position.z - _Shapes[_Shape][2].Position.z + _Shapes[_Shape][0].Position.w - _Shapes[_Shape][2].Position.w);
					float _T1 = (_Shapes[_Shape][1].Position.z + _Shapes[_Shape][1].Position.w) / (_Shapes[_Shape][1].Position.z - _Shapes[_Shape][2].Position.z + _Shapes[_Shape][1].Position.w - _Shapes[_Shape][2].Position.w);
					_NearResult.PushBack({ Vertex::Mix(_Shapes[_Shape][0], _Shapes[_Shape][2], _T0), Vertex::Mix(_Shapes[_Shape][1], _Shapes[_Shape][2], _T1), _Shapes[_Shape][2] });
				}

				continue;
			}

			if (_CountInside == 2)
			{
				if (!_Inside0)
				{
					float _T1 = (_Shapes[_Shape][0].Position.z + _Shapes[_Shape][0].Position.w) / (_Shapes[_Shape][0].Position.z - _Shapes[_Shape][1].Position.z + _Shapes[_Shape][0].Position.w - _Shapes[_Shape][1].Position.w);
					float _T2 = (_Shapes[_Shape][0].Position.z + _Shapes[_Shape][0].Position.w) / (_Shapes[_Shape][0].Position.z - _Shapes[_Shape][2].Position.z + _Shapes[_Shape][0].Position.w - _Shapes[_Shape][2].Position.w);

					Vertex _Mix1 = Vertex::Mix(_Shapes[_Shape][0], _Shapes[_Shape][1], _T1);
					Vertex _Mix2 = Vertex::Mix(_Shapes[_Shape][0], _Shapes[_Shape][2], _T2);

					_NearResult.PushBack({ _Mix1, _Shapes[_Shape][1], _Shapes[_Shape][2] });
					_NearResult.PushBack({ _Mix2, _Mix1, _Shapes[_Shape][2] });
				}

				if (!_Inside1)
				{
					float _T0 = (_Shapes[_Shape][1].Position.z + _Shapes[_Shape][1].Position.w) / (_Shapes[_Shape][1].Position.z - _Shapes[_Shape][0].Position.z + _Shapes[_Shape][1].Position.w - _Shapes[_Shape][0].Position.w);
					float _T2 = (_Shapes[_Shape][1].Position.z + _Shapes[_Shape][1].Position.w) / (_Shapes[_Shape][1].Position.z - _Shapes[_Shape][2].Position.z + _Shapes[_Shape][1].Position.w - _Shapes[_Shape][2].Position.w);

					Vertex _Mix0 = Vertex::Mix(_Shapes[_Shape][1], _Shapes[_Shape][0], _T0);
					Vertex _Mix2 = Vertex::Mix(_Shapes[_Shape][1], _Shapes[_Shape][2], _T2);

					_NearResult.PushBack({ _Shapes[_Shape][0], _Mix0, _Shapes[_Shape][2] });
					_NearResult.PushBack({ _Mix0, _Mix2, _Shapes[_Shape][2] });
				}

				if (!_Inside2)
				{
					float _T0 = (_Shapes[_Shape][2].Position.z + _Shapes[_Shape][2].Position.w) / (_Shapes[_Shape][2].Position.z - _Shapes[_Shape][0].Position.z + _Shapes[_Shape][2].Position.w - _Shapes[_Shape][0].Position.w);
					float _T1 = (_Shapes[_Shape][2].Position.z + _Shapes[_Shape][2].Position.w) / (_Shapes[_Shape][2].Position.z - _Shapes[_Shape][1].Position.z + _Shapes[_Shape][2].Position.w - _Shapes[_Shape][1].Position.w);

					Vertex _Mix0 = Vertex::Mix(_Shapes[_Shape][2], _Shapes[_Shape][0], _T0);
					Vertex _Mix1 = Vertex::Mix(_Shapes[_Shape][2], _Shapes[_Shape][1], _T1);

					_NearResult.PushBack({ _Shapes[_Shape][0], _Shapes[_Shape][1], _Mix0 });
					_NearResult.PushBack({ _Mix0, _Shapes[_Shape][1], _Mix1 });
				}

				continue;
			}
		}

		for (size_t _Shape = 0; _Shape < _NearResult.GetSize(); _Shape++)
		{
			bool _Inside0 = _NearResult[_Shape][0].Position.z <= _NearResult[_Shape][0].Position.w;
			bool _Inside1 = _NearResult[_Shape][1].Position.z <= _NearResult[_Shape][1].Position.w;
			bool _Inside2 = _NearResult[_Shape][2].Position.z <= _NearResult[_Shape][2].Position.w;

			uint8_t _CountInside = (uint8_t)(_Inside0) + (uint8_t)(_Inside1) + (uint8_t)(_Inside2);

			if (_CountInside == 0)
			{
				continue;
			}

			if (_CountInside == 3)
			{
				_Result.PushBack(_NearResult[_Shape]);
				continue;
			}

			if (_CountInside == 1)
			{
				if (_Inside0)
				{
					float _T1 = (_NearResult[_Shape][1].Position.z - _NearResult[_Shape][1].Position.w) / (_NearResult[_Shape][1].Position.z - _NearResult[_Shape][0].Position.z - _NearResult[_Shape][1].Position.w + _NearResult[_Shape][0].Position.w);
					float _T2 = (_NearResult[_Shape][2].Position.z - _NearResult[_Shape][2].Position.w) / (_NearResult[_Shape][2].Position.z - _NearResult[_Shape][0].Position.z - _NearResult[_Shape][2].Position.w + _NearResult[_Shape][0].Position.w);
					_Result.PushBack({ _NearResult[_Shape][0], Vertex::Mix(_NearResult[_Shape][1], _NearResult[_Shape][0], _T1), Vertex::Mix(_NearResult[_Shape][2], _NearResult[_Shape][0], _T2) });
				}

				if (_Inside1)
				{
					float _T0 = (_NearResult[_Shape][0].Position.z - _NearResult[_Shape][0].Position.w) / (_NearResult[_Shape][0].Position.z - _NearResult[_Shape][1].Position.z - _NearResult[_Shape][0].Position.w + _NearResult[_Shape][1].Position.w);
					float _T2 = (_NearResult[_Shape][2].Position.z - _NearResult[_Shape][2].Position.w) / (_NearResult[_Shape][2].Position.z - _NearResult[_Shape][1].Position.z - _NearResult[_Shape][2].Position.w + _NearResult[_Shape][1].Position.w);
					_Result.PushBack({ Vertex::Mix(_NearResult[_Shape][0], _NearResult[_Shape][1], _T0), _NearResult[_Shape][1], Vertex::Mix(_NearResult[_Shape][2], _NearResult[_Shape][1], _T2) });
				}

				if (_Inside2)
				{
					float _T0 = (_NearResult[_Shape][0].Position.z - _NearResult[_Shape][0].Position.w) / (_NearResult[_Shape][0].Position.z - _NearResult[_Shape][2].Position.z - _NearResult[_Shape][0].Position.w + _NearResult[_Shape][2].Position.w);
					float _T1 = (_NearResult[_Shape][1].Position.z - _NearResult[_Shape][1].Position.w) / (_NearResult[_Shape][1].Position.z - _NearResult[_Shape][2].Position.z - _NearResult[_Shape][1].Position.w + _NearResult[_Shape][2].Position.w);
					_Result.PushBack({ Vertex::Mix(_NearResult[_Shape][0], _NearResult[_Shape][2], _T0), Vertex::Mix(_NearResult[_Shape][1], _NearResult[_Shape][2], _T1), _NearResult[_Shape][2] });
				}

				continue;
			}

			if (_CountInside == 2)
			{
				if (!_Inside0)
				{
					float _T1 = (_NearResult[_Shape][0].Position.z - _NearResult[_Shape][0].Position.w) / (_NearResult[_Shape][0].Position.z - _NearResult[_Shape][1].Position.z - _NearResult[_Shape][0].Position.w + _NearResult[_Shape][1].Position.w);
					float _T2 = (_NearResult[_Shape][0].Position.z - _NearResult[_Shape][0].Position.w) / (_NearResult[_Shape][0].Position.z - _NearResult[_Shape][2].Position.z - _NearResult[_Shape][0].Position.w + _NearResult[_Shape][2].Position.w);

					Vertex _Mix1 = Vertex::Mix(_NearResult[_Shape][0], _NearResult[_Shape][1], _T1);
					Vertex _Mix2 = Vertex::Mix(_NearResult[_Shape][0], _NearResult[_Shape][2], _T2);

					_Result.PushBack({ _Mix1, _NearResult[_Shape][1], _NearResult[_Shape][2] });
					_Result.PushBack({ _Mix2, _Mix1, _NearResult[_Shape][2] });
				}

				if (!_Inside1)
				{
					float _T0 = (_NearResult[_Shape][1].Position.z - _NearResult[_Shape][1].Position.w) / (_NearResult[_Shape][1].Position.z - _NearResult[_Shape][0].Position.z - _NearResult[_Shape][1].Position.w + _NearResult[_Shape][0].Position.w);
					float _T2 = (_NearResult[_Shape][1].Position.z - _NearResult[_Shape][1].Position.w) / (_NearResult[_Shape][1].Position.z - _NearResult[_Shape][2].Position.z - _NearResult[_Shape][1].Position.w + _NearResult[_Shape][2].Position.w);

					Vertex _Mix0 = Vertex::Mix(_NearResult[_Shape][1], _NearResult[_Shape][0], _T0);
					Vertex _Mix2 = Vertex::Mix(_NearResult[_Shape][1], _NearResult[_Shape][2], _T2);

					_Result.PushBack({ _NearResult[_Shape][0], _Mix0, _NearResult[_Shape][2] });
					_Result.PushBack({ _Mix0, _Mix2, _NearResult[_Shape][2] });
				}

				if (!_Inside2)
				{
					float _T0 = (_NearResult[_Shape][2].Position.z - _NearResult[_Shape][2].Position.w) / (_NearResult[_Shape][2].Position.z - _NearResult[_Shape][0].Position.z - _NearResult[_Shape][2].Position.w + _NearResult[_Shape][0].Position.w);
					float _T1 = (_NearResult[_Shape][2].Position.z - _NearResult[_Shape][2].Position.w) / (_NearResult[_Shape][2].Position.z - _NearResult[_Shape][1].Position.z - _NearResult[_Shape][2].Position.w + _NearResult[_Shape][1].Position.w);

					Vertex _Mix0 = Vertex::Mix(_NearResult[_Shape][2], _NearResult[_Shape][0], _T0);
					Vertex _Mix1 = Vertex::Mix(_NearResult[_Shape][2], _NearResult[_Shape][1], _T1);

					_Result.PushBack({ _NearResult[_Shape][0], _NearResult[_Shape][1], _Mix0 });
					_Result.PushBack({ _Mix0, _NearResult[_Shape][1], _Mix1 });
				}

				continue;
			}
		}
	}

	return _Result;
}

const BFW::Vector<bool> BFW::Rasterizer::Context::CullingPass(const uint8_t _ShapeType, const Vector<Shape>& _Shapes)
{
	Vector<bool> _Result(_Shapes.GetSize());

	for (size_t _Index = 0; _Index < _Result.GetSize(); _Index++)
	{
		_Result[_Index] = true;
	}

	if (_ShapeType != _TriangleShapeType)
	{
		return _Result;
	}

	switch (CullingType)
	{
	case _ClockWiseCullingType:
	{
		for (size_t _Index = 0; _Index < _Shapes.GetSize(); _Index++)
		{
			Vector<Math::Vec3> _Positions =
			{
				Math::Vec3(_Shapes[_Index][0].Position) / _Shapes[_Index][0].Position.w,
				Math::Vec3(_Shapes[_Index][1].Position) / _Shapes[_Index][1].Position.w,
				Math::Vec3(_Shapes[_Index][2].Position) / _Shapes[_Index][2].Position.w
			};

			_Result[_Index] = Math::Vec3::Cross(_Positions[1] - _Positions[0], _Positions[2] - _Positions[0]).z > 0.0f;
		}

		break;
	}
	case _CounterClockWiseCullingType:
	{
		for (size_t _Index = 0; _Index < _Shapes.GetSize(); _Index++)
		{
			Vector<Math::Vec3> _Positions =
			{
				Math::Vec3(_Shapes[_Index][0].Position) / _Shapes[_Index][0].Position.w,
				Math::Vec3(_Shapes[_Index][1].Position) / _Shapes[_Index][1].Position.w,
				Math::Vec3(_Shapes[_Index][2].Position) / _Shapes[_Index][2].Position.w
			};

			_Result[_Index] = Math::Vec3::Cross(_Positions[1] - _Positions[0], _Positions[2] - _Positions[0]).z < 0.0f;
		}

		break;
	}
	default:
	{
		for (size_t _Index = 0; _Index < _Shapes.GetSize(); _Index++)
		{
			Vector<Math::Vec3> _Positions =
			{
				Math::Vec3(_Shapes[_Index][0].Position) / _Shapes[_Index][0].Position.w,
				Math::Vec3(_Shapes[_Index][1].Position) / _Shapes[_Index][1].Position.w,
				Math::Vec3(_Shapes[_Index][2].Position) / _Shapes[_Index][2].Position.w
			};

			_Result[_Index] = Math::Vec3::Cross(_Positions[1] - _Positions[0], _Positions[2] - _Positions[0]).z != 0.0f;
		}

		break;
	}
	}

	return _Result;
}

void BFW::Rasterizer::Context::RasterizingPass(const uint8_t _ShapeType, const Vector<Shape>& _Shapes, const Vector<bool>& _ValidShapes, const Program& _Program, const Vector<const void*>& _UniformBuffers, FrameBuffer& _FBO, const size_t _Instance, const Vector<ShareGroup>& _ShareGroups)
{
	if (_ShapeType == _PointShapeType)
	{
		Vector<std::thread> _Threads;
		_Threads.Reserve(_Program.ThreadsCountFragmentShader);

		Vector<bool> _HasWork(_Program.ThreadsCountFragmentShader);

		intptr_t _StartX = 0;
		intptr_t _StartY = 0;

		intptr_t _EndX = 0;
		intptr_t _EndY = 0;

		Vertex _Point0;

		size_t _ShapeIndexRef = 0;

		bool _ThreadsRun = true;

		for (size_t _ThreadIndex = 0; _ThreadIndex < _Program.ThreadsCountFragmentShader; _ThreadIndex++)
		{
			_HasWork[_ThreadIndex] = false;

			_Threads.EmplaceBack
			(
				std::thread
				(
					[](const size_t _ThreadIndex, const size_t _ThreadsCount, const Vector<Shape>& _Shapes, const size_t& _ShapeIndex, const Vertex& _Point0, const intptr_t& _StartX, const intptr_t& _StartY, const intptr_t& _EndX, const intptr_t& _EndY, const intptr_t _ViewPortX, const intptr_t _ViewPortY, const size_t _ViewPortWidth, const size_t _ViewPortHeight, const uint8_t _DepthTestingType, const uint8_t _BlendingType, const Program& _Program, const Vector<const void*>& _UniformBuffers, const Context& _Context, const Vector<ShareGroup>& _ShareGroups, const size_t _Instance, Assets::BitMap* _FBOColorSDR, Assets::Hdr* _FBOColorHDR, Assets::Hdr* _FBODepth, bool& _HasWork, bool& _ThreadsRun)
					{
						while (_ThreadsRun)
						{
							while (!_HasWork)
							{
								if (!_ThreadsRun)
								{
									return;
								}
							}

							Vertex _Vertex = _Point0;

							for (size_t _Fragment = (_EndX - _StartX) * (_EndY - _StartY) * _ThreadIndex / _ThreadsCount; _Fragment < (_EndX - _StartX) * (_EndY - _StartY) * (_ThreadIndex + 1) / _ThreadsCount; _Fragment++)
							{
								size_t _XPos = _Fragment % (_EndX - _StartX) + _StartX;
								size_t _YPos = _Fragment / (_EndX - _StartX) + _StartY;

								float _PerspectiveCorrection = 1.0f / _Shapes[_ShapeIndex][0].Position.w;

								_Vertex = _Point0 / _PerspectiveCorrection;

								Math::Vec4 _FragCoord((float)(_XPos) + 0.5f, (float)(_YPos) + 0.5f, _Point0.Position.z, _PerspectiveCorrection);
								_FragCoord.z = (_FragCoord.z + 1.0f) / 2.0f;

								Math::Vec4 _Color(0.0f, 0.0f, 0.0f, 1.0f);
								float _Depth = _FragCoord.z;

								try
								{
									if (!_Program.FragmentShader(_Vertex.Varyings.GetData(), _Vertex.Flats.GetData(), _FragCoord, true, _Color, _Depth, _Program.Uniforms, _UniformBuffers, _Context, _ShareGroups, _Instance))
									{
										continue;
									}
								}
								catch (...)
								{
									continue;
								}

								PlacePixel(_Color, _Depth, _XPos, _YPos, _DepthTestingType, _BlendingType, _FBOColorSDR, _FBOColorHDR, _FBODepth);
							}

							_HasWork = false;
						}
					},
					_ThreadIndex, _Program.ThreadsCountFragmentShader, std::ref(_Shapes), std::ref(_ShapeIndexRef), std::ref(_Point0), std::ref(_StartX), std::ref(_StartY), std::ref(_EndX), std::ref(_EndY), ViewPortX, ViewPortY, ViewPortWidth, ViewPortHeight, DepthTestingType, BlendingType, std::ref(_Program), std::ref(_UniformBuffers), std::ref(*this), std::ref(_ShareGroups), _Instance, _FBO.ColorSDR != nullptr ? &_FBO.ColorSDR->TextureChain[_FBO.ColorMip] : nullptr, _FBO.ColorHDR != nullptr ? &_FBO.ColorHDR->TextureChain[_FBO.ColorMip] : nullptr, _FBO.Depth != nullptr ? &_FBO.Depth->TextureChain[_FBO.DepthMip] : nullptr, std::ref(_HasWork[_ThreadIndex]), std::ref(_ThreadsRun)
				)
			);
		}

		for (size_t _ShapeIndex = 0; _ShapeIndex < _Shapes.GetSize(); _ShapeIndex++)
		{
			if (!_ValidShapes[_ShapeIndex])
			{
				continue;
			}

			_Point0 = _Shapes[_ShapeIndex][0] / _Shapes[_ShapeIndex][0].Position.w;

			float _MinX = floorf((_Point0.Position.x + 1.0f) / 2.0f * (float)(ViewPortWidth) - (PointSize - 1.0f) / 2.0f);
			float _MinY = floorf((_Point0.Position.y + 1.0f) / 2.0f * (float)(ViewPortHeight) - (PointSize - 1.0f) / 2.0f);

			float _MaxX = ceilf((_Point0.Position.x + 1.0f) / 2.0f * (float)(ViewPortWidth) + (PointSize - 1.0f) / 2.0f);
			float _MaxY = ceilf((_Point0.Position.y + 1.0f) / 2.0f * (float)(ViewPortHeight) + (PointSize - 1.0f) / 2.0f);

			_StartX = ViewPortX + (intptr_t)(Math::Clamp(_MinX, 0.0f, (float)(ViewPortWidth)));
			_StartY = ViewPortY + (intptr_t)(Math::Clamp(_MinY, 0.0f, (float)(ViewPortHeight)));

			_StartX = _StartX >= 0 ? _StartX : 0;
			_StartY = _StartY >= 0 ? _StartY : 0;

			_EndX = ViewPortX + (intptr_t)(Math::Clamp(_MaxX, 0.0f, (float)(ViewPortWidth)));
			_EndY = ViewPortY + (intptr_t)(Math::Clamp(_MaxY, 0.0f, (float)(ViewPortHeight)));

			_EndX = _EndX >= 0 ? _EndX : 0;
			_EndY = _EndY >= 0 ? _EndY : 0;

			_ShapeIndexRef = _ShapeIndex;

			for (size_t _ThreadIndex = 0; _ThreadIndex < _Program.ThreadsCountFragmentShader; _ThreadIndex++)
			{
				_HasWork[_ThreadIndex] = true;
			}

			for (size_t _ThreadIndex = 0; _ThreadIndex < _Program.ThreadsCountFragmentShader; _ThreadIndex++)
			{
				while (_HasWork[_ThreadIndex])
				{

				}
			}
		}

		for (size_t _ThreadIndex = 0; _ThreadIndex < _Threads.GetSize(); _ThreadIndex++)
		{
			_ThreadsRun = false;
			_Threads[_ThreadIndex].join();
		}
	}

	if (_ShapeType == _LineShapeType)
	{
		Vector<std::thread> _Threads;
		_Threads.Reserve(_Program.ThreadsCountFragmentShader);

		Vector<bool> _HasWork(_Program.ThreadsCountFragmentShader);

		intptr_t _StartX = 0;
		intptr_t _StartY = 0;

		intptr_t _EndX = 0;
		intptr_t _EndY = 0;

		Vertex _Point0;
		Vertex _Point1;

		size_t _ShapeIndexRef = 0;

		bool _ThreadsRun = true;

		for (size_t _ThreadIndex = 0; _ThreadIndex < _Program.ThreadsCountFragmentShader; _ThreadIndex++)
		{
			_HasWork[_ThreadIndex] = false;

			_Threads.EmplaceBack
			(
				std::thread
				(
					[](const size_t _ThreadIndex, const size_t _ThreadsCount, const Vector<Shape>& _Shapes, const size_t& _ShapeIndex, const Vertex& _Point0, const Vertex& _Point1, const intptr_t& _StartX, const intptr_t& _StartY, const intptr_t& _EndX, const intptr_t& _EndY, const intptr_t _ViewPortX, const intptr_t _ViewPortY, const size_t _ViewPortWidth, const size_t _ViewPortHeight, const uint8_t _DepthTestingType, const uint8_t _BlendingType, const Program& _Program, const Vector<const void*>& _UniformBuffers, const Context& _Context, const Vector<ShareGroup>& _ShareGroups, const size_t _Instance, Assets::BitMap* _FBOColorSDR, Assets::Hdr* _FBOColorHDR, Assets::Hdr* _FBODepth, const float _LineWidth, bool& _HasWork, bool& _ThreadsRun)
					{
						while (_ThreadsRun)
						{
							while (!_HasWork)
							{
								if (!_ThreadsRun)
								{
									return;
								}
							}

							Vertex _Vertex = _Point1;

							for (size_t _Fragment = (_EndX - _StartX) * (_EndY - _StartY) * _ThreadIndex / _ThreadsCount; _Fragment < (_EndX - _StartX) * (_EndY - _StartY) * (_ThreadIndex + 1) / _ThreadsCount; _Fragment++)
							{
								size_t _XPos = _Fragment % (_EndX - _StartX) + _StartX;
								size_t _YPos = _Fragment / (_EndX - _StartX) + _StartY;

								Math::Vec2 _ScreenPos(((float)(_XPos - _ViewPortX) + 0.5f) / (float)(_ViewPortWidth) * 2.0f - 1.0f, ((float)(_YPos - _ViewPortY) + 0.5f) / (float)(_ViewPortHeight) * 2.0f - 1.0f);

								float _T1 = Math::Vec2::Dot(_ScreenPos - _Point0.Position, _Point1.Position - _Point0.Position) / Math::Vec2::Dot(_Point1.Position - _Point0.Position, _Point1.Position - _Point0.Position);

								if (_T1 < 0.0f || _T1 > 1.0f || ((_ScreenPos - Math::Vec2::Mix(_Point0.Position, _Point1.Position, _T1)) * Math::Vec2((float)(_ViewPortWidth), (float)(_ViewPortHeight)) / 2.0f).Magnitude() > _LineWidth / 2.0f)
								{
									continue;
								}

								float _PerspectiveCorrection = Math::Mix(1.0f / _Shapes[_ShapeIndex][0].Position.w, 1.0f / _Shapes[_ShapeIndex][1].Position.w, _T1);

								_Vertex.MixThis(_Point0, _Point1, _T1) /= _PerspectiveCorrection;

								Math::Vec4 _FragCoord((float)(_XPos) + 0.5f, (float)(_YPos) + 0.5f, Math::Mix(_Point0.Position.z, _Point1.Position.z, _T1), _PerspectiveCorrection);
								_FragCoord.z = (_FragCoord.z + 1.0f) / 2.0f;

								Math::Vec4 _Color(0.0f, 0.0f, 0.0f, 1.0f);
								float _Depth = _FragCoord.z;

								try
								{
									if (!_Program.FragmentShader(_Vertex.Varyings.GetData(), _Vertex.Flats.GetData(), _FragCoord, true, _Color, _Depth, _Program.Uniforms, _UniformBuffers, _Context, _ShareGroups, _Instance))
									{
										continue;
									}
								}
								catch (...)
								{
									continue;
								}

								PlacePixel(_Color, _Depth, _XPos, _YPos, _DepthTestingType, _BlendingType, _FBOColorSDR, _FBOColorHDR, _FBODepth);
							}

							_HasWork = false;
						}
					},
					_ThreadIndex, _Program.ThreadsCountFragmentShader, std::ref(_Shapes), std::ref(_ShapeIndexRef), std::ref(_Point0), std::ref(_Point1), std::ref(_StartX), std::ref(_StartY), std::ref(_EndX), std::ref(_EndY), ViewPortX, ViewPortY, ViewPortWidth, ViewPortHeight, DepthTestingType, BlendingType, std::ref(_Program), std::ref(_UniformBuffers), std::ref(*this), std::ref(_ShareGroups), _Instance, _FBO.ColorSDR != nullptr ? &_FBO.ColorSDR->TextureChain[_FBO.ColorMip] : nullptr, _FBO.ColorHDR != nullptr ? &_FBO.ColorHDR->TextureChain[_FBO.ColorMip] : nullptr, _FBO.Depth != nullptr ? &_FBO.Depth->TextureChain[_FBO.DepthMip] : nullptr, LineWidth, std::ref(_HasWork[_ThreadIndex]), std::ref(_ThreadsRun)
				)
			);
		}

		for (size_t _ShapeIndex = 0; _ShapeIndex < _Shapes.GetSize(); _ShapeIndex++)
		{
			if (!_ValidShapes[_ShapeIndex])
			{
				continue;
			}

			_Point0 = _Shapes[_ShapeIndex][0] / _Shapes[_ShapeIndex][0].Position.w;
			_Point1 = _Shapes[_ShapeIndex][1] / _Shapes[_ShapeIndex][1].Position.w;

			float _MinX = floorf((Math::Min(_Point0.Position.x, _Point1.Position.x) + 1.0f) / 2.0f * (float)(ViewPortWidth) - LineWidth / 2.0f);
			float _MinY = floorf((Math::Min(_Point0.Position.y, _Point1.Position.y) + 1.0f) / 2.0f * (float)(ViewPortHeight) - LineWidth / 2.0f);

			float _MaxX = ceilf((Math::Max(_Point0.Position.x, _Point1.Position.x) + 1.0f) / 2.0f * (float)(ViewPortWidth) + LineWidth / 2.0f);
			float _MaxY = ceilf((Math::Max(_Point0.Position.y, _Point1.Position.y) + 1.0f) / 2.0f * (float)(ViewPortHeight) + LineWidth / 2.0f);

			_StartX = ViewPortX + (intptr_t)(Math::Clamp(_MinX, 0.0f, (float)(ViewPortWidth)));
			_StartY = ViewPortY + (intptr_t)(Math::Clamp(_MinY, 0.0f, (float)(ViewPortHeight)));

			_StartX = _StartX >= 0 ? _StartX : 0;
			_StartY = _StartY >= 0 ? _StartY : 0;

			_EndX = ViewPortX + (intptr_t)(Math::Clamp(_MaxX, 0.0f, (float)(ViewPortWidth)));
			_EndY = ViewPortY + (intptr_t)(Math::Clamp(_MaxY, 0.0f, (float)(ViewPortHeight)));

			_EndX = _EndX >= 0 ? _EndX : 0;
			_EndY = _EndY >= 0 ? _EndY : 0;

			_ShapeIndexRef = _ShapeIndex;

			for (size_t _ThreadIndex = 0; _ThreadIndex < _Program.ThreadsCountFragmentShader; _ThreadIndex++)
			{
				_HasWork[_ThreadIndex] = true;
			}

			for (size_t _ThreadIndex = 0; _ThreadIndex < _Program.ThreadsCountFragmentShader; _ThreadIndex++)
			{
				while (_HasWork[_ThreadIndex])
				{

				}
			}
		}

		for (size_t _ThreadIndex = 0; _ThreadIndex < _Threads.GetSize(); _ThreadIndex++)
		{
			_ThreadsRun = false;
			_Threads[_ThreadIndex].join();
		}
	}

	if (_ShapeType == _TriangleShapeType)
	{
		Vector<std::thread> _Threads;
		_Threads.Reserve(_Program.ThreadsCountFragmentShader);

		Vector<bool> _HasWork(_Program.ThreadsCountFragmentShader);

		intptr_t _StartX = 0;
		intptr_t _StartY = 0;

		intptr_t _EndX = 0;
		intptr_t _EndY = 0;

		Vertex _Point0;
		Vertex _Point1;
		Vertex _Point2;

		size_t _ShapeIndexRef = 0;

		bool _FrontFacing = false;

		bool _ThreadsRun = true;

		for (size_t _ThreadIndex = 0; _ThreadIndex < _Program.ThreadsCountFragmentShader; _ThreadIndex++)
		{
			_HasWork[_ThreadIndex] = false;

			_Threads.EmplaceBack
			(
				std::thread
				(
					[](const size_t _ThreadIndex, const size_t _ThreadsCount, const Vector<Shape>& _Shapes, const size_t& _ShapeIndex, const Vertex& _Point0, const Vertex& _Point1, const Vertex& _Point2, const bool& _FrontFacing, const intptr_t& _StartX, const intptr_t& _StartY, const intptr_t& _EndX, const intptr_t& _EndY, const intptr_t _ViewPortX, const intptr_t _ViewPortY, const size_t _ViewPortWidth, const size_t _ViewPortHeight, const uint8_t _DepthTestingType, const uint8_t _BlendingType, const Program& _Program, const Vector<const void*>& _UniformBuffers, const Context& _Context, const Vector<ShareGroup>& _ShareGroups, const size_t _Instance, Assets::BitMap* _FBOColorSDR, Assets::Hdr* _FBOColorHDR, Assets::Hdr* _FBODepth, bool& _HasWork, bool& _ThreadsRun)
					{
						while (_ThreadsRun)
						{
							while (!_HasWork)
							{
								if (!_ThreadsRun)
								{
									return;
								}
							}

							Vertex _Vertex = _Point2;

							for (size_t _Fragment = (_EndX - _StartX) * (_EndY - _StartY) * _ThreadIndex / _ThreadsCount; _Fragment < (_EndX - _StartX) * (_EndY - _StartY) * (_ThreadIndex + 1) / _ThreadsCount; _Fragment++)
							{
								size_t _XPos = _Fragment % (_EndX - _StartX) + _StartX;
								size_t _YPos = _Fragment / (_EndX - _StartX) + _StartY;

								Math::Vec2 _ScreenPos(((float)(_XPos - _ViewPortX) + 0.5f) / (float)(_ViewPortWidth) * 2.0f - 1.0f, ((float)(_YPos - _ViewPortY) + 0.5f) / (float)(_ViewPortHeight) * 2.0f - 1.0f);

								if (fabs
									(
										fabs(BFW::Math::Mat3(BFW::Math::Vec3(_Point0.Position, 1.0f), BFW::Math::Vec3(_Point1.Position, 1.0f), BFW::Math::Vec3(_Point2.Position, 1.0f)).Determinant()) -
										fabs(BFW::Math::Mat3(BFW::Math::Vec3(_Point0.Position, 1.0f), BFW::Math::Vec3(_Point1.Position, 1.0f), BFW::Math::Vec3(_ScreenPos, 1.0f)).Determinant()) -
										fabs(BFW::Math::Mat3(BFW::Math::Vec3(_Point1.Position, 1.0f), BFW::Math::Vec3(_Point2.Position, 1.0f), BFW::Math::Vec3(_ScreenPos, 1.0f)).Determinant()) -
										fabs(BFW::Math::Mat3(BFW::Math::Vec3(_Point2.Position, 1.0f), BFW::Math::Vec3(_Point0.Position, 1.0f), BFW::Math::Vec3(_ScreenPos, 1.0f)).Determinant())
									) > 0.0001f)
								{
									continue;
								}

								float _T1 = TriangleGetT1(_ScreenPos, _Point0.Position, _Point1.Position, _Point2.Position);
								float _T2 = TriangleGetT2(_ScreenPos, _Point0.Position, _Point1.Position, _Point2.Position, _T1);

								float _PerspectiveCorrection = Math::Mix(Math::Mix(1.0f / _Shapes[_ShapeIndex][0].Position.w, 1.0f / _Shapes[_ShapeIndex][1].Position.w, _T1), 1.0f / _Shapes[_ShapeIndex][2].Position.w, _T2);

								_Vertex.MixThis(_Point0, _Point1, _T1).MixThis(_Vertex, _Point2, _T2) /= _PerspectiveCorrection;

								Math::Vec4 _FragCoord((float)(_XPos) + 0.5f, (float)(_YPos) + 0.5f, Math::Mix(Math::Mix(_Point0.Position.z, _Point1.Position.z, _T1), _Point2.Position.z, _T2), _PerspectiveCorrection);
								_FragCoord.z = (_FragCoord.z + 1.0f) / 2.0f;

								Math::Vec4 _Color(0.0f, 0.0f, 0.0f, 1.0f);
								float _Depth = _FragCoord.z;

								try
								{
									if (!_Program.FragmentShader(_Vertex.Varyings.GetData(), _Vertex.Flats.GetData(), _FragCoord, _FrontFacing, _Color, _Depth, _Program.Uniforms, _UniformBuffers, _Context, _ShareGroups, _Instance))
									{
										continue;
									}
								}
								catch (...)
								{
									continue;
								}

								PlacePixel(_Color, _Depth, _XPos, _YPos, _DepthTestingType, _BlendingType, _FBOColorSDR, _FBOColorHDR, _FBODepth);
							}

							_HasWork = false;
						}
					},
					_ThreadIndex, _Program.ThreadsCountFragmentShader, std::ref(_Shapes), std::ref(_ShapeIndexRef), std::ref(_Point0), std::ref(_Point1), std::ref(_Point2), std::ref(_FrontFacing), std::ref(_StartX), std::ref(_StartY), std::ref(_EndX), std::ref(_EndY), ViewPortX, ViewPortY, ViewPortWidth, ViewPortHeight, DepthTestingType, BlendingType, std::ref(_Program), std::ref(_UniformBuffers), std::ref(*this), std::ref(_ShareGroups), _Instance, _FBO.ColorSDR != nullptr ? &_FBO.ColorSDR->TextureChain[_FBO.ColorMip] : nullptr, _FBO.ColorHDR != nullptr ? &_FBO.ColorHDR->TextureChain[_FBO.ColorMip] : nullptr, _FBO.Depth != nullptr ? &_FBO.Depth->TextureChain[_FBO.DepthMip] : nullptr, std::ref(_HasWork[_ThreadIndex]), std::ref(_ThreadsRun)
				)
			);
		}

		for (size_t _ShapeIndex = 0; _ShapeIndex < _Shapes.GetSize(); _ShapeIndex++)
		{
			if (!_ValidShapes[_ShapeIndex])
			{
				continue;
			}

			_Point0 = _Shapes[_ShapeIndex][0] / _Shapes[_ShapeIndex][0].Position.w;
			_Point1 = _Shapes[_ShapeIndex][1] / _Shapes[_ShapeIndex][1].Position.w;
			_Point2 = _Shapes[_ShapeIndex][2] / _Shapes[_ShapeIndex][2].Position.w;

			float _MinX = floorf((Math::Min(Math::Min(_Point0.Position.x, _Point1.Position.x), _Point2.Position.x) + 1.0f) / 2.0f * (float)(ViewPortWidth));
			float _MinY = floorf((Math::Min(Math::Min(_Point0.Position.y, _Point1.Position.y), _Point2.Position.y) + 1.0f) / 2.0f * (float)(ViewPortHeight));

			float _MaxX = ceilf((Math::Max(Math::Max(_Point0.Position.x, _Point1.Position.x), _Point2.Position.x) + 1.0f) / 2.0f * (float)(ViewPortWidth));
			float _MaxY = ceilf((Math::Max(Math::Max(_Point0.Position.y, _Point1.Position.y), _Point2.Position.y) + 1.0f) / 2.0f * (float)(ViewPortHeight));

			_StartX = ViewPortX + (intptr_t)(Math::Clamp(_MinX, 0.0f, (float)(ViewPortWidth)));
			_StartY = ViewPortY + (intptr_t)(Math::Clamp(_MinY, 0.0f, (float)(ViewPortHeight)));

			_StartX = _StartX >= 0 ? _StartX : 0;
			_StartY = _StartY >= 0 ? _StartY : 0;

			_EndX = ViewPortX + (intptr_t)(Math::Clamp(_MaxX, 0.0f, (float)(ViewPortWidth)));
			_EndY = ViewPortY + (intptr_t)(Math::Clamp(_MaxY, 0.0f, (float)(ViewPortHeight)));

			_EndX = _EndX >= 0 ? _EndX : 0;
			_EndY = _EndY >= 0 ? _EndY : 0;

			_ShapeIndexRef = _ShapeIndex;

			_FrontFacing = Math::Vec3::Cross(_Point1.Position - _Point0.Position, _Point2.Position - _Point0.Position).z > 0.0f;

			for (size_t _ThreadIndex = 0; _ThreadIndex < _Program.ThreadsCountFragmentShader; _ThreadIndex++)
			{
				_HasWork[_ThreadIndex] = true;
			}

			for (size_t _ThreadIndex = 0; _ThreadIndex < _Program.ThreadsCountFragmentShader; _ThreadIndex++)
			{
				while (_HasWork[_ThreadIndex])
				{

				}
			}
		}

		for (size_t _ThreadIndex = 0; _ThreadIndex < _Threads.GetSize(); _ThreadIndex++)
		{
			_ThreadsRun = false;
			_Threads[_ThreadIndex].join();
		}
	}
}



BFW::Rasterizer::VAOStorage::VAOStorage(ContextStorage* _Owner) : Storage<VertexArray>(_Owner), VBOs(), IBO()
{

}

BFW::Rasterizer::VAOStorage::VAOStorage(const VAOStorage& _Other) : Storage<VertexArray>(_Other), VBOs(), IBO()
{

}

BFW::Rasterizer::VAOStorage::VAOStorage(VAOStorage&& _Other) noexcept : Storage<VertexArray>((Storage&&)(_Other)), VBOs((Vector<SharedPointer<VBOStorage>>&&)(_Other.VBOs)), IBO((SharedPointer<IBOStorage>&&)(_Other.IBO))
{

}

BFW::Rasterizer::VAOStorage::~VAOStorage()
{

}

BFW::Rasterizer::VAOStorage& BFW::Rasterizer::VAOStorage::operator= (const VAOStorage& _Other)
{
	throw nullptr;
}

BFW::Rasterizer::VAOStorage& BFW::Rasterizer::VAOStorage::operator= (VAOStorage&& _Other) noexcept
{
	if (this == &_Other)
	{
		return *this;
	}

	Storage<VertexArray>::operator=((Storage&&)(_Other));
	VBOs = (Vector<SharedPointer<VBOStorage>>&&)(_Other.VBOs);
	IBO = (SharedPointer<IBOStorage>&&)(_Other.IBO);

	return *this;
}



#ifdef BFW_WINDOWS_PLATFORM

BFW::Rasterizer::ProgramStorage::ProgramStorage(ContextStorage* _Owner) : Storage<Program>(_Owner), Handle(NULL)
{

}

#endif

#ifdef BFW_LINUX_PLATFORM

BFW::Rasterizer::ProgramStorage::ProgramStorage(ContextStorage* _Owner) : Storage<Program>(_Owner), Handle(nullptr)
{

}

#endif

#ifdef BFW_ESP32_PLATFORM

BFW::Rasterizer::ProgramStorage::ProgramStorage(ContextStorage* _Owner) : Storage<Program>(_Owner), Handle()
{

}

#endif

#ifdef BFW_WINDOWS_PLATFORM

BFW::Rasterizer::ProgramStorage::ProgramStorage(const ProgramStorage& _Other) : Storage<Program>(_Other), Handle(NULL)
{

}

#endif

#ifdef BFW_LINUX_PLATFORM

BFW::Rasterizer::ProgramStorage::ProgramStorage(const ProgramStorage& _Other) : Storage<Program>(_Other), Handle(nullptr)
{

}

#endif

#ifdef BFW_ESP32_PLATFORM

BFW::Rasterizer::ProgramStorage::ProgramStorage(const ProgramStorage& _Other) : Storage<Program>(_Other), Handle()
{

}

#endif

#ifdef BFW_WINDOWS_PLATFORM

BFW::Rasterizer::ProgramStorage::ProgramStorage(ProgramStorage&& _Other) noexcept : Storage<Program>((Storage&&)(_Other)), Handle(_Other.Handle)
{
	_Other.Handle = NULL;
}

#endif

#ifdef BFW_LINUX_PLATFORM

BFW::Rasterizer::ProgramStorage::ProgramStorage(ProgramStorage&& _Other) noexcept : Storage<Program>((Storage&&)(_Other)), Handle(_Other.Handle)
{
	_Other.Handle = nullptr;
}

#endif

#ifdef BFW_ESP32_PLATFORM

BFW::Rasterizer::ProgramStorage::ProgramStorage(ProgramStorage&& _Other) noexcept : Storage<Program>((Storage&&)(_Other)), Handle((Trie<void*>&&)(_Other.Handle))
{

}

#endif

BFW::Rasterizer::ProgramStorage::~ProgramStorage()
{
	Unload();
}

BFW::Rasterizer::ProgramStorage& BFW::Rasterizer::ProgramStorage::operator= (const ProgramStorage& _Other)
{
	throw nullptr;
}

#ifdef BFW_WINDOWS_PLATFORM

BFW::Rasterizer::ProgramStorage& BFW::Rasterizer::ProgramStorage::operator= (ProgramStorage&& _Other) noexcept
{
	if (this == &_Other)
	{
		return *this;
	}

	Storage<Program>::operator=((Storage&&)(_Other));
	Handle = _Other.Handle;

	_Other.Handle = NULL;

	return *this;
}

#endif

#ifdef BFW_LINUX_PLATFORM

BFW::Rasterizer::ProgramStorage& BFW::Rasterizer::ProgramStorage::operator= (ProgramStorage&& _Other) noexcept
{
	if (this == &_Other)
	{
		return *this;
	}

	Storage<Program>::operator=((Storage&&)(_Other));
	Handle = _Other.Handle;

	_Other.Handle = nullptr;

	return *this;
}

#endif

#ifdef BFW_ESP32_PLATFORM

BFW::Rasterizer::ProgramStorage& BFW::Rasterizer::ProgramStorage::operator= (ProgramStorage&& _Other) noexcept
{
	if (this == &_Other)
	{
		return *this;
	}

	Storage<Program>::operator=((Storage&&)(_Other));
	Handle = (Trie<void*>&&)(_Other.Handle);

	return *this;
}

#endif

#ifdef BFW_WINDOWS_PLATFORM

const bool BFW::Rasterizer::ProgramStorage::Load(const BFW_CHAR_TYPE* _Lib)
{
	Unload();

	if (!_Lib || _Lib[0] == BFW_STRING_PREFIX('\0'))
	{
		return false;
	}

	Handle = LoadLibrary(_Lib);

	if (!Handle)
	{
		return false;
	}

	return true;
}

#endif

#ifdef BFW_LINUX_PLATFORM

const bool BFW::Rasterizer::ProgramStorage::Load(const BFW_CHAR_TYPE* _Lib)
{
	Unload();

	if (!_Lib || _Lib[0] == BFW_STRING_PREFIX('\0'))
	{
		return false;
	}

	BFW_CHAR_TYPE_A _Path[PATH_MAX];

	size_t _Length = readlink("/proc/self/exe", _Path, PATH_MAX - 1);

	if (_Length == std::numeric_limits<size_t>::max())
	{
		return false;
	}

	_Path[_Length] = '\0';

	try
	{
		if (std::filesystem::weakly_canonical(std::filesystem::absolute(_Lib)).lexically_normal() == std::filesystem::weakly_canonical(std::filesystem::absolute(_Path)).lexically_normal())
		{
			Handle = dlopen(nullptr, RTLD_LAZY);
		}
		else
		{
			bool _Error = false;

			Handle = dlopen(BFW_MACHINE_TO_UTF8(_Lib, &_Error).c_str(), RTLD_LAZY);

			if (_Error)
			{
				Handle = nullptr;
			}
		}
	}
	catch (...)
	{
		return false;
	}

	if (!Handle)
	{
		return false;
	}

	return true;
}

#endif

#ifdef BFW_ESP32_PLATFORM

const bool BFW::Rasterizer::ProgramStorage::Load(const BFW_CHAR_TYPE* _Lib)
{
	Unload();

	if (!_Lib || _Lib[0] == BFW_STRING_PREFIX('\0'))
	{
		return false;
	}

	Handle = BFW::MultiProcessing::LoadLibrary(_Lib);

	return true;
}

#endif

#ifdef BFW_WINDOWS_PLATFORM

const BFW::Rasterizer::Program* BFW::Rasterizer::ProgramStorage::GetProgramData(const BFW_CHAR_TYPE* _NameSpace)
{
	if (!_NameSpace || _NameSpace[0] == BFW_STRING_PREFIX('\0') || !Handle)
	{
		return nullptr;
	}

	bool _Error = false;

	const Program* _Result = (const Program*)(GetProcAddress(Handle, BFW_MACHINE_TO_UTF8(_NameSpace, &_Error).c_str()));

	if (_Error)
	{
		return nullptr;
	}

	return _Result;
}

#endif

#ifdef BFW_LINUX_PLATFORM

const BFW::Rasterizer::Program* BFW::Rasterizer::ProgramStorage::GetProgramData(const BFW_CHAR_TYPE* _NameSpace)
{
	if (!_NameSpace || _NameSpace[0] == BFW_STRING_PREFIX('\0') || !Handle)
	{
		return nullptr;
	}

	bool _Error = false;

	const Program* _Result = (const Program*)(dlsym(Handle, BFW_MACHINE_TO_UTF8(_NameSpace, &_Error).c_str()));

	if (_Error)
	{
		return nullptr;
	}

	return _Result;
}

#endif

#ifdef BFW_ESP32_PLATFORM

const BFW::Rasterizer::Program* BFW::Rasterizer::ProgramStorage::GetProgramData(const BFW_CHAR_TYPE* _NameSpace)
{
	if (!_NameSpace || _NameSpace[0] == BFW_STRING_PREFIX('\0'))
	{
		return nullptr;
	}

	const Program** _Result = (const Program**)(Handle.GetData(_NameSpace));

	if (!_Result)
	{
		return nullptr;
	}

	return *_Result;
}

#endif

#ifdef BFW_WINDOWS_PLATFORM

void BFW::Rasterizer::ProgramStorage::Unload()
{
	if (Handle)
	{
		*Data = Program();
		FreeLibrary(Handle);
		Handle = NULL;
	}
}

#endif

#ifdef BFW_LINUX_PLATFORM

void BFW::Rasterizer::ProgramStorage::Unload()
{
	if (Handle)
	{
		*Data = Program();
		dlclose(Handle);
		Handle = nullptr;
	}
}

#endif

#ifdef BFW_ESP32_PLATFORM

void BFW::Rasterizer::ProgramStorage::Unload()
{
	*Data = Program();
	Handle = Trie<void*>();
}

#endif



BFW::Rasterizer::FBOStorage::FBOStorage(ContextStorage* _Owner) : Storage<FrameBuffer>(_Owner), ColorSDR(), ColorHDR(), CubeColorSDR(), CubeColorHDR(), Depth()
{

}

BFW::Rasterizer::FBOStorage::FBOStorage(const FBOStorage& _Other) : Storage<FrameBuffer>(_Other), ColorSDR(), ColorHDR(), CubeColorSDR(), CubeColorHDR(), Depth()
{

}

BFW::Rasterizer::FBOStorage::FBOStorage(FBOStorage&& _Other) noexcept : Storage<FrameBuffer>((Storage&&)(_Other)), ColorSDR((SharedPointer<TextureSDRStorage>&&)(_Other.ColorSDR)), ColorHDR((SharedPointer<TextureHDRStorage>&&)(_Other.ColorHDR)), CubeColorSDR((SharedPointer<CubeTextureSDRStorage>&&)(_Other.CubeColorSDR)), CubeColorHDR((SharedPointer<CubeTextureHDRStorage>&&)(_Other.CubeColorHDR)), Depth((SharedPointer<TextureHDRStorage>&&)(_Other.Depth))
{

}

BFW::Rasterizer::FBOStorage::~FBOStorage()
{

}

BFW::Rasterizer::FBOStorage& BFW::Rasterizer::FBOStorage::operator= (const FBOStorage& _Other)
{
	throw nullptr;
}

BFW::Rasterizer::FBOStorage& BFW::Rasterizer::FBOStorage::operator= (FBOStorage&& _Other) noexcept
{
	if (this == &_Other)
	{
		return *this;
	}

	Storage<FrameBuffer>::operator=((Storage&&)(_Other));
	ColorSDR = (SharedPointer<TextureSDRStorage>&&)(_Other.ColorSDR);
	ColorHDR = (SharedPointer<TextureHDRStorage>&&)(_Other.ColorHDR);
	CubeColorSDR = (SharedPointer<CubeTextureSDRStorage>&&)(_Other.CubeColorSDR);
	CubeColorHDR = (SharedPointer<CubeTextureHDRStorage>&&)(_Other.CubeColorHDR);
	Depth = (SharedPointer<TextureHDRStorage>&&)(_Other.Depth);

	return *this;
}



BFW::Rasterizer::ContextStorage::ContextStorage(ContextStorage* _Owner) : Storage<Context>(_Owner), TextureSDRsGUIDs(), TextureSDRs(), TextureHDRsGUIDs(), TextureHDRs(), CubeTextureSDRsGUIDs(), CubeTextureSDRs(), CubeTextureHDRsGUIDs(), CubeTextureHDRs(), UniformBufferBindings()
{

}

BFW::Rasterizer::ContextStorage::ContextStorage(const ContextStorage& _Other) : Storage<Context>(_Other), TextureSDRsGUIDs(), TextureSDRs(), TextureHDRsGUIDs(), TextureHDRs(), CubeTextureSDRsGUIDs(), CubeTextureSDRs(), CubeTextureHDRsGUIDs(), CubeTextureHDRs(), UniformBufferBindings()
{

}

BFW::Rasterizer::ContextStorage::ContextStorage(ContextStorage&& _Other) noexcept : Storage<Context>((Storage&&)(_Other)), TextureSDRsGUIDs((Vector<uint64_t>&&)(_Other.TextureSDRsGUIDs)), TextureSDRs((Trie<SharedPointer<TextureSDRStorage>>&&)(_Other.TextureSDRs)), TextureHDRsGUIDs((Vector<uint64_t>&&)(_Other.TextureHDRsGUIDs)), TextureHDRs((Trie<SharedPointer<TextureHDRStorage>>&&)(_Other.TextureHDRs)), CubeTextureSDRsGUIDs((Vector<uint64_t>&&)(_Other.CubeTextureSDRsGUIDs)), CubeTextureSDRs((Trie<SharedPointer<CubeTextureSDRStorage>>&&)(_Other.CubeTextureSDRs)), CubeTextureHDRsGUIDs((Vector<uint64_t>&&)(_Other.CubeTextureHDRsGUIDs)), CubeTextureHDRs((Trie<SharedPointer<CubeTextureHDRStorage>>&&)(_Other.CubeTextureHDRs)), UniformBufferBindings((Vector<SharedPointer<UBOStorage>>&&)(_Other.UniformBufferBindings))
{

}

BFW::Rasterizer::ContextStorage::~ContextStorage()
{

}

BFW::Rasterizer::ContextStorage& BFW::Rasterizer::ContextStorage::operator= (const ContextStorage& _Other)
{
	throw nullptr;
}

BFW::Rasterizer::ContextStorage& BFW::Rasterizer::ContextStorage::operator= (ContextStorage&& _Other) noexcept
{
	if (this == &_Other)
	{
		return *this;
	}

	Storage<Context>::operator=((Storage&&)(_Other));
	TextureSDRsGUIDs = (Vector<uint64_t>&&)(_Other.TextureSDRsGUIDs);
	TextureSDRs = (Trie<SharedPointer<TextureSDRStorage>>&&)(_Other.TextureSDRs);
	TextureHDRsGUIDs = (Vector<uint64_t>&&)(_Other.TextureHDRsGUIDs);
	TextureHDRs = (Trie<SharedPointer<TextureHDRStorage>>&&)(_Other.TextureHDRs);
	CubeTextureSDRsGUIDs = (Vector<uint64_t>&&)(_Other.CubeTextureSDRsGUIDs);
	CubeTextureSDRs = (Trie<SharedPointer<CubeTextureSDRStorage>>&&)(_Other.CubeTextureSDRs);
	CubeTextureHDRsGUIDs = (Vector<uint64_t>&&)(_Other.CubeTextureHDRsGUIDs);
	CubeTextureHDRs = (Trie<SharedPointer<CubeTextureHDRStorage>>&&)(_Other.CubeTextureHDRs);
	UniformBufferBindings = (Vector<SharedPointer<UBOStorage>>&&)(_Other.UniformBufferBindings);

	return *this;
}



const uint64_t BFW::Rasterizer::Driver::GenerateVertexBuffer()
{
	if (!(ContextStorage*)(BoundContext))
	{
		LastError = true;
		return 0;
	}

	VBOsMutex->lock();
	uint64_t _GUID = VBOsGUIDs.PushBack(GUID::Get());
	VBOs.Emplace(BFW_TO_STRING(_GUID).c_str(), SharedPointer<VBOStorage>::MakeShared(VBOStorage((ContextStorage*)(BoundContext))));
	VBOsMutex->unlock();
	return _GUID;
}

void BFW::Rasterizer::Driver::DeleteVertexBuffer(const uint64_t _GUID)
{
	if (!(ContextStorage*)(BoundContext))
	{
		LastError = true;
		return;
	}

	VBOsMutex->lock();

	SharedPointer<VBOStorage>* _VBO = VBOs.GetData(BFW_TO_STRING(_GUID).c_str());

	ShareGroupsMutex->lock();

	if (_VBO && (*_VBO)->CheckContextOwnership((ContextStorage*)(BoundContext), ShareGroups))
	{
		GUID::Release(_GUID);
		VBOs.Erase(BFW_TO_STRING(_GUID).c_str());
		for (size_t _Index = 0; _Index < VBOsGUIDs.GetSize(); _Index++)
		{
			if (VBOsGUIDs[_Index] == _GUID)
			{
				VBOsGUIDs.Erase(_Index);
				break;
			}
		}
	}
	else
	{
		LastError = true;
	}

	ShareGroupsMutex->unlock();

	VBOsMutex->unlock();
}

void BFW::Rasterizer::Driver::BindVertexBuffer(const uint64_t _GUID)
{
	if (!(ContextStorage*)(BoundContext))
	{
		LastError = true;
		return;
	}

	if (!_GUID)
	{
		BoundVBO.Release();
		return;
	}

	VBOsMutex->lock();

	SharedPointer<VBOStorage>* _VBO = VBOs.GetData(BFW_TO_STRING(_GUID).c_str());

	ShareGroupsMutex->lock();

	if (_VBO && (*_VBO)->CheckContextOwnership((ContextStorage*)(BoundContext), ShareGroups))
	{
		BoundVBO = *_VBO;
	}
	else
	{
		LastError = true;
	}

	ShareGroupsMutex->unlock();

	VBOsMutex->unlock();
}

void BFW::Rasterizer::Driver::VertexBufferData(const size_t _Size, const uint8_t* _Data)
{
	if (!(ContextStorage*)(BoundContext))
	{
		LastError = true;
		return;
	}

	if (!(VBOStorage*)(BoundVBO))
	{
		LastError = true;
		return;
	}

	BoundVBO->Mutex->lock();
	BoundVBO->Data->Data(_Size, _Data);
	BoundVBO->Mutex->unlock();
}

void BFW::Rasterizer::Driver::VertexBufferSubData(const size_t _Offset, const size_t _Size, const uint8_t* _Data)
{
	if (!(ContextStorage*)(BoundContext))
	{
		LastError = true;
		return;
	}

	if (!(VBOStorage*)(BoundVBO))
	{
		LastError = true;
		return;
	}

	BoundVBO->Mutex->lock();
	BoundVBO->Data->SubData(_Offset, _Size, _Data);
	BoundVBO->Mutex->unlock();
}

const uint64_t BFW::Rasterizer::Driver::GenerateIndexBuffer()
{
	if (!(ContextStorage*)(BoundContext))
	{
		LastError = true;
		return 0;
	}

	IBOsMutex->lock();
	uint64_t _GUID = IBOsGUIDs.PushBack(GUID::Get());
	IBOs.Emplace(BFW_TO_STRING(_GUID).c_str(), SharedPointer<IBOStorage>::MakeShared(IBOStorage((ContextStorage*)(BoundContext))));
	IBOsMutex->unlock();
	return _GUID;
}

void BFW::Rasterizer::Driver::DeleteIndexBuffer(const uint64_t _GUID)
{
	if (!(ContextStorage*)(BoundContext))
	{
		LastError = true;
		return;
	}

	IBOsMutex->lock();

	SharedPointer<IBOStorage>* _IBO = IBOs.GetData(BFW_TO_STRING(_GUID).c_str());

	ShareGroupsMutex->lock();

	if (_IBO && (*_IBO)->CheckContextOwnership((ContextStorage*)(BoundContext), ShareGroups))
	{
		GUID::Release(_GUID);
		IBOs.Erase(BFW_TO_STRING(_GUID).c_str());
		for (size_t _Index = 0; _Index < IBOsGUIDs.GetSize(); _Index++)
		{
			if (IBOsGUIDs[_Index] == _GUID)
			{
				IBOsGUIDs.Erase(_Index);
				break;
			}
		}
	}
	else
	{
		LastError = true;
	}

	ShareGroupsMutex->unlock();

	IBOsMutex->unlock();
}

void BFW::Rasterizer::Driver::BindIndexBuffer(const uint64_t _GUID)
{
	if (!(ContextStorage*)(BoundContext))
	{
		LastError = true;
		return;
	}

	if (!_GUID)
	{
		if ((VAOStorage*)(BoundVAO))
		{
			BoundVAO->Mutex->lock();
			BoundVAO->IBO.Release();
			BoundVAO->Data->BindIBO(nullptr);
			BoundVAO->Mutex->unlock();
		}
		else
		{
			LastError = true;
			return;
		}
		return;
	}

	IBOsMutex->lock();

	SharedPointer<IBOStorage>* _IBO = IBOs.GetData(BFW_TO_STRING(_GUID).c_str());

	ShareGroupsMutex->lock();

	if (_IBO && (*_IBO)->CheckContextOwnership((ContextStorage*)(BoundContext), ShareGroups))
	{
		if ((VAOStorage*)(BoundVAO))
		{
			BoundVAO->Mutex->lock();
			BoundVAO->IBO = *_IBO;
			BoundVAO->Data->BindIBO((const IndexBuffer*)((IBOStorage*)(*_IBO)->Data));
			BoundVAO->Mutex->unlock();
		}
		else
		{
			LastError = true;
		}
	}
	else
	{
		LastError = true;
	}

	ShareGroupsMutex->unlock();

	IBOsMutex->unlock();
}

void BFW::Rasterizer::Driver::IndexBufferData(const size_t _Size, const uint32_t* _Data)
{
	if (!(ContextStorage*)(BoundContext))
	{
		LastError = true;
		return;
	}

	if (!(VAOStorage*)(BoundVAO))
	{
		LastError = true;
		return;
	}

	BoundVAO->Mutex->lock();

	if (!(IBOStorage*)(BoundVAO->IBO))
	{
		BoundVAO->Mutex->unlock();
		LastError = true;
		return;
	}

	BoundVAO->IBO->Mutex->lock();
	BoundVAO->IBO->Data->Data(_Size, _Data);
	BoundVAO->IBO->Mutex->unlock();

	BoundVAO->Mutex->unlock();
}

void BFW::Rasterizer::Driver::IndexBufferSubData(const size_t _Offset, const size_t _Size, const uint32_t* _Data)
{
	if (!(ContextStorage*)(BoundContext))
	{
		LastError = true;
		return;
	}

	if (!(VAOStorage*)(BoundVAO))
	{
		LastError = true;
		return;
	}

	BoundVAO->Mutex->lock();

	if (!(IBOStorage*)(BoundVAO->IBO))
	{
		BoundVAO->Mutex->unlock();
		LastError = true;
		return;
	}

	BoundVAO->IBO->Mutex->lock();
	BoundVAO->IBO->Data->SubData(_Offset, _Size, _Data);
	BoundVAO->IBO->Mutex->unlock();

	BoundVAO->Mutex->unlock();
}

const uint64_t BFW::Rasterizer::Driver::GenerateUniformBuffer()
{
	if (!(ContextStorage*)(BoundContext))
	{
		LastError = true;
		return 0;
	}

	UBOsMutex->lock();
	uint64_t _GUID = UBOsGUIDs.PushBack(GUID::Get());
	UBOs.Emplace(BFW_TO_STRING(_GUID).c_str(), SharedPointer<UBOStorage>::MakeShared(UBOStorage((ContextStorage*)(BoundContext))));
	UBOsMutex->unlock();
	return _GUID;
}

void BFW::Rasterizer::Driver::DeleteUniformBuffer(const uint64_t _GUID)
{
	if (!(ContextStorage*)(BoundContext))
	{
		LastError = true;
		return;
	}

	UBOsMutex->lock();

	SharedPointer<UBOStorage>* _UBO = UBOs.GetData(BFW_TO_STRING(_GUID).c_str());

	ShareGroupsMutex->lock();

	if (_UBO && (*_UBO)->CheckContextOwnership((ContextStorage*)(BoundContext), ShareGroups))
	{
		GUID::Release(_GUID);
		UBOs.Erase(BFW_TO_STRING(_GUID).c_str());
		for (size_t _Index = 0; _Index < UBOsGUIDs.GetSize(); _Index++)
		{
			if (UBOsGUIDs[_Index] == _GUID)
			{
				UBOsGUIDs.Erase(_Index);
				break;
			}
		}
	}
	else
	{
		LastError = true;
	}

	ShareGroupsMutex->unlock();

	UBOsMutex->unlock();
}

void BFW::Rasterizer::Driver::BindUniformBuffer(const uint64_t _GUID)
{
	if (!(ContextStorage*)(BoundContext))
	{
		LastError = true;
		return;
	}

	if (!_GUID)
	{
		BoundUBO.Release();
		return;
	}

	UBOsMutex->lock();

	SharedPointer<UBOStorage>* _UBO = UBOs.GetData(BFW_TO_STRING(_GUID).c_str());

	ShareGroupsMutex->lock();

	if (_UBO && (*_UBO)->CheckContextOwnership((ContextStorage*)(BoundContext), ShareGroups))
	{
		BoundUBO = *_UBO;
	}
	else
	{
		LastError = true;
	}

	ShareGroupsMutex->unlock();

	UBOsMutex->unlock();
}

void BFW::Rasterizer::Driver::UniformBufferData(const size_t _Size, const uint8_t* _Data)
{
	if (!(ContextStorage*)(BoundContext))
	{
		LastError = true;
		return;
	}

	if (!(UBOStorage*)(BoundUBO))
	{
		LastError = true;
		return;
	}

	BoundUBO->Mutex->lock();
	BoundUBO->Data->Data(_Size, _Data);
	BoundUBO->Mutex->unlock();
}

void BFW::Rasterizer::Driver::UniformBufferSubData(const size_t _Offset, const size_t _Size, const uint8_t* _Data)
{
	if (!(ContextStorage*)(BoundContext))
	{
		LastError = true;
		return;
	}

	if (!(UBOStorage*)(BoundUBO))
	{
		LastError = true;
		return;
	}

	BoundUBO->Mutex->lock();
	BoundUBO->Data->SubData(_Offset, _Size, _Data);
	BoundUBO->Mutex->unlock();
}

const uint64_t BFW::Rasterizer::Driver::GenerateVertexArray()
{
	if (!(ContextStorage*)(BoundContext))
	{
		LastError = true;
		return 0;
	}

	VAOsMutex->lock();
	uint64_t _GUID = VAOsGUIDs.PushBack(GUID::Get());
	VAOs.Emplace(BFW_TO_STRING(_GUID).c_str(), SharedPointer<VAOStorage>::MakeShared(VAOStorage((ContextStorage*)(BoundContext))));
	VAOsMutex->unlock();
	return _GUID;
}

void BFW::Rasterizer::Driver::DeleteVertexArray(const uint64_t _GUID)
{
	if (!(ContextStorage*)(BoundContext))
	{
		LastError = true;
		return;
	}

	VAOsMutex->lock();

	SharedPointer<VAOStorage>* _VAO = VAOs.GetData(BFW_TO_STRING(_GUID).c_str());

	if (_VAO && (*_VAO)->Owner == (ContextStorage*)(BoundContext))
	{
		GUID::Release(_GUID);
		VAOs.Erase(BFW_TO_STRING(_GUID).c_str());
		for (size_t _Index = 0; _Index < VAOsGUIDs.GetSize(); _Index++)
		{
			if (VAOsGUIDs[_Index] == _GUID)
			{
				VAOsGUIDs.Erase(_Index);
				break;
			}
		}
	}
	else
	{
		LastError = true;
	}

	VAOsMutex->unlock();
}

void BFW::Rasterizer::Driver::BindVertexArray(const uint64_t _GUID)
{
	if (!(ContextStorage*)(BoundContext))
	{
		LastError = true;
		return;
	}

	if (!_GUID)
	{
		BoundVAO.Release();
		return;
	}

	VAOsMutex->lock();

	SharedPointer<VAOStorage>* _VAO = VAOs.GetData(BFW_TO_STRING(_GUID).c_str());

	if (_VAO && (*_VAO)->Owner == (ContextStorage*)(BoundContext))
	{
		BoundVAO = *_VAO;
	}
	else
	{
		LastError = true;
	}

	VAOsMutex->unlock();
}

void BFW::Rasterizer::Driver::EnableVertexAttributeArray(const size_t _Index)
{
	if (!(ContextStorage*)(BoundContext))
	{
		LastError = true;
		return;
	}

	if (!(VAOStorage*)(BoundVAO))
	{
		LastError = true;
		return;
	}

	BoundVAO->Mutex->lock();
	BoundVAO->Data->EnableAttribute(_Index);
	BoundVAO->Mutex->unlock();
}

void BFW::Rasterizer::Driver::DisableVertexAttributeArray(const size_t _Index)
{
	if (!(ContextStorage*)(BoundContext))
	{
		LastError = true;
		return;
	}

	if (!(VAOStorage*)(BoundVAO))
	{
		LastError = true;
		return;
	}

	BoundVAO->Mutex->lock();
	BoundVAO->Data->DisableAttribute(_Index);
	BoundVAO->Mutex->unlock();
}

void BFW::Rasterizer::Driver::VertexAttributePointer(const size_t _Index, const size_t _Count, const uint8_t _DataType, const bool _Normalize, const size_t _Stride, const size_t _Offset)
{
	if (!(ContextStorage*)(BoundContext))
	{
		LastError = true;
		return;
	}

	if (!(VAOStorage*)(BoundVAO))
	{
		LastError = true;
		return;
	}

	BoundVAO->Mutex->lock();

	if (_Index < BoundVAO->Data->Entries.GetSize())
	{
		for (size_t _VBOsIndex = 0; _VBOsIndex < BoundVAO->VBOs.GetSize(); _VBOsIndex++)
		{
			if (BoundVAO->Data->Entries[_Index].VBO == (const VertexBuffer*)((VBOStorage*)(BoundVAO->VBOs[_VBOsIndex])->Data))
			{
				BoundVAO->VBOs.Erase(_VBOsIndex);
				break;
			}
		}
	}

	if (!(VBOStorage*)(BoundVBO))
	{
		BoundVAO->Data->AttributePointer(_Index, VertexArrayEntry(nullptr, _Count, _DataType, _Normalize, _Stride, _Offset));
		BoundVAO->Mutex->unlock();
		return;
	}

	BoundVAO->VBOs.PushBack(BoundVBO);
	BoundVAO->Data->AttributePointer(_Index, VertexArrayEntry((const VertexBuffer*)((VBOStorage*)(BoundVBO)->Data), _Count, _DataType, _Normalize, _Stride, _Offset));

	if (LastError)
	{
		BoundVAO->VBOs.Erase(BoundVAO->VBOs.GetSize() - 1);
	}

	BoundVAO->Mutex->unlock();
}

const uint64_t BFW::Rasterizer::Driver::GenerateProgram()
{
	if (!(ContextStorage*)(BoundContext))
	{
		LastError = true;
		return 0;
	}

	ProgramsMutex->lock();
	uint64_t _GUID = ProgramsGUIDs.PushBack(GUID::Get());
	Programs.Emplace(BFW_TO_STRING(_GUID).c_str(), SharedPointer<ProgramStorage>::MakeShared(ProgramStorage((ContextStorage*)(BoundContext))));
	ProgramsMutex->unlock();
	return _GUID;
}

void BFW::Rasterizer::Driver::DeleteProgram(const uint64_t _GUID)
{
	if (!(ContextStorage*)(BoundContext))
	{
		LastError = true;
		return;
	}

	ProgramsMutex->lock();

	SharedPointer<ProgramStorage>* _Program = Programs.GetData(BFW_TO_STRING(_GUID).c_str());

	ShareGroupsMutex->lock();

	if (_Program && (*_Program)->CheckContextOwnership((ContextStorage*)(BoundContext), ShareGroups))
	{
		GUID::Release(_GUID);
		Programs.Erase(BFW_TO_STRING(_GUID).c_str());
		for (size_t _Index = 0; _Index < ProgramsGUIDs.GetSize(); _Index++)
		{
			if (ProgramsGUIDs[_Index] == _GUID)
			{
				ProgramsGUIDs.Erase(_Index);
				break;
			}
		}
	}
	else
	{
		LastError = true;
	}

	ShareGroupsMutex->unlock();

	ProgramsMutex->unlock();
}

void BFW::Rasterizer::Driver::BindProgram(const uint64_t _GUID)
{
	if (!(ContextStorage*)(BoundContext))
	{
		LastError = true;
		return;
	}

	if (!_GUID)
	{
		BoundProgram.Release();
		return;
	}

	ProgramsMutex->lock();

	SharedPointer<ProgramStorage>* _Program = Programs.GetData(BFW_TO_STRING(_GUID).c_str());

	ShareGroupsMutex->lock();

	if (_Program && (*_Program)->CheckContextOwnership((ContextStorage*)(BoundContext), ShareGroups))
	{
		BoundProgram = *_Program;
	}
	else
	{
		LastError = true;
	}

	ShareGroupsMutex->unlock();

	ProgramsMutex->unlock();
}

void BFW::Rasterizer::Driver::LinkProgram(const Program& _ProgramData, const uint64_t _GUID)
{
	if (!(ContextStorage*)(BoundContext))
	{
		LastError = true;
		return;
	}

	ProgramsMutex->lock();

	SharedPointer<ProgramStorage>* _Program = Programs.GetData(BFW_TO_STRING(_GUID).c_str());

	ShareGroupsMutex->lock();

	if (!_Program || !(*_Program)->CheckContextOwnership((ContextStorage*)(BoundContext), ShareGroups))
	{
		ShareGroupsMutex->unlock();
		ProgramsMutex->unlock();
		LastError = true;
		return;
	}

	(*_Program)->Mutex->lock();
	(*_Program)->Unload();
	*(*_Program)->Data = _ProgramData;
	(*_Program)->Mutex->unlock();

	ShareGroupsMutex->unlock();

	ProgramsMutex->unlock();
}

void BFW::Rasterizer::Driver::LinkProgram(const BFW_CHAR_TYPE* _Lib, const BFW_CHAR_TYPE* _NameSpace, const uint64_t _GUID)
{
	if (!(ContextStorage*)(BoundContext))
	{
		LastError = true;
		return;
	}

	ProgramsMutex->lock();

	SharedPointer<ProgramStorage>* _Program = Programs.GetData(BFW_TO_STRING(_GUID).c_str());

	ShareGroupsMutex->lock();

	if (!_Program || !(*_Program)->CheckContextOwnership((ContextStorage*)(BoundContext), ShareGroups))
	{
		ShareGroupsMutex->unlock();
		ProgramsMutex->unlock();
		LastError = true;
		return;
	}

	(*_Program)->Mutex->lock();

	if (!(*_Program)->Load(_Lib))
	{
		(*_Program)->Mutex->unlock();
		ShareGroupsMutex->unlock();
		ProgramsMutex->unlock();
		LastError = true;
		return;
	}

	const Program* _ProgramData = (*_Program)->GetProgramData(_NameSpace);

	if (!_ProgramData)
	{
		(*_Program)->Unload();
		(*_Program)->Mutex->unlock();
		ShareGroupsMutex->unlock();
		ProgramsMutex->unlock();
		LastError = true;
		return;
	}

	*(*_Program)->Data = *_ProgramData;

	(*_Program)->Mutex->unlock();

	ShareGroupsMutex->unlock();

	ProgramsMutex->unlock();
}

const bool BFW::Rasterizer::Driver::ValidateProgram(const uint64_t _GUID)
{
	if (!(ContextStorage*)(BoundContext))
	{
		LastError = true;
		return false;
	}

	ProgramsMutex->lock();

	SharedPointer<ProgramStorage>* _Program = Programs.GetData(BFW_TO_STRING(_GUID).c_str());

	ShareGroupsMutex->lock();

	if (!_Program || !(*_Program)->CheckContextOwnership((ContextStorage*)(BoundContext), ShareGroups))
	{
		ShareGroupsMutex->unlock();
		ProgramsMutex->unlock();
		LastError = true;
		return false;
	}

	(*_Program)->Mutex->lock();
	bool _Result = (*_Program)->Data->IsValid();
	(*_Program)->Mutex->unlock();

	ShareGroupsMutex->unlock();

	ProgramsMutex->unlock();

	return _Result;
}

void BFW::Rasterizer::Driver::Uniform1f(const BFW_CHAR_TYPE_A* _Name, const float _XVal)
{
	if (!(ContextStorage*)(BoundContext))
	{
		LastError = true;
		return;
	}

	if (!(ProgramStorage*)(BoundProgram))
	{
		LastError = true;
		return;
	}

	if (!_Name || _Name[0] == '\0')
	{
		LastError = true;
		return;
	}

	BoundProgram->Mutex->lock();
	BoundProgram->Data->Uniforms.Emplace(_Name, Uniform()).Set1f(_XVal);
	BoundProgram->Mutex->unlock();
}

void BFW::Rasterizer::Driver::Uniform2f(const BFW_CHAR_TYPE_A* _Name, const float _XVal, const float _YVal)
{
	if (!(ContextStorage*)(BoundContext))
	{
		LastError = true;
		return;
	}

	if (!(ProgramStorage*)(BoundProgram))
	{
		LastError = true;
		return;
	}

	if (!_Name || _Name[0] == '\0')
	{
		LastError = true;
		return;
	}

	BoundProgram->Mutex->lock();
	BoundProgram->Data->Uniforms.Emplace(_Name, Uniform()).Set2f(_XVal, _YVal);
	BoundProgram->Mutex->unlock();
}

void BFW::Rasterizer::Driver::Uniform3f(const BFW_CHAR_TYPE_A* _Name, const float _XVal, const float _YVal, const float _ZVal)
{
	if (!(ContextStorage*)(BoundContext))
	{
		LastError = true;
		return;
	}

	if (!(ProgramStorage*)(BoundProgram))
	{
		LastError = true;
		return;
	}

	if (!_Name || _Name[0] == '\0')
	{
		LastError = true;
		return;
	}

	BoundProgram->Mutex->lock();
	BoundProgram->Data->Uniforms.Emplace(_Name, Uniform()).Set3f(_XVal, _YVal, _ZVal);
	BoundProgram->Mutex->unlock();
}

void BFW::Rasterizer::Driver::Uniform4f(const BFW_CHAR_TYPE_A* _Name, const float _XVal, const float _YVal, const float _ZVal, const float _WVal)
{
	if (!(ContextStorage*)(BoundContext))
	{
		LastError = true;
		return;
	}

	if (!(ProgramStorage*)(BoundProgram))
	{
		LastError = true;
		return;
	}

	if (!_Name || _Name[0] == '\0')
	{
		LastError = true;
		return;
	}

	BoundProgram->Mutex->lock();
	BoundProgram->Data->Uniforms.Emplace(_Name, Uniform()).Set4f(_XVal, _YVal, _ZVal, _WVal);
	BoundProgram->Mutex->unlock();
}

void BFW::Rasterizer::Driver::Uniform1i(const BFW_CHAR_TYPE_A* _Name, const int32_t _XVal)
{
	if (!(ContextStorage*)(BoundContext))
	{
		LastError = true;
		return;
	}

	if (!(ProgramStorage*)(BoundProgram))
	{
		LastError = true;
		return;
	}

	if (!_Name || _Name[0] == '\0')
	{
		LastError = true;
		return;
	}

	BoundProgram->Mutex->lock();
	BoundProgram->Data->Uniforms.Emplace(_Name, Uniform()).Set1i(_XVal);
	BoundProgram->Mutex->unlock();
}

void BFW::Rasterizer::Driver::Uniform2i(const BFW_CHAR_TYPE_A* _Name, const int32_t _XVal, const int32_t _YVal)
{
	if (!(ContextStorage*)(BoundContext))
	{
		LastError = true;
		return;
	}

	if (!(ProgramStorage*)(BoundProgram))
	{
		LastError = true;
		return;
	}

	if (!_Name || _Name[0] == '\0')
	{
		LastError = true;
		return;
	}

	BoundProgram->Mutex->lock();
	BoundProgram->Data->Uniforms.Emplace(_Name, Uniform()).Set2i(_XVal, _YVal);
	BoundProgram->Mutex->unlock();
}

void BFW::Rasterizer::Driver::Uniform3i(const BFW_CHAR_TYPE_A* _Name, const int32_t _XVal, const int32_t _YVal, const int32_t _ZVal)
{
	if (!(ContextStorage*)(BoundContext))
	{
		LastError = true;
		return;
	}

	if (!(ProgramStorage*)(BoundProgram))
	{
		LastError = true;
		return;
	}

	if (!_Name || _Name[0] == '\0')
	{
		LastError = true;
		return;
	}

	BoundProgram->Mutex->lock();
	BoundProgram->Data->Uniforms.Emplace(_Name, Uniform()).Set3i(_XVal, _YVal, _ZVal);
	BoundProgram->Mutex->unlock();
}

void BFW::Rasterizer::Driver::Uniform4i(const BFW_CHAR_TYPE_A* _Name, const int32_t _XVal, const int32_t _YVal, const int32_t _ZVal, const int32_t _WVal)
{
	if (!(ContextStorage*)(BoundContext))
	{
		LastError = true;
		return;
	}

	if (!(ProgramStorage*)(BoundProgram))
	{
		LastError = true;
		return;
	}

	if (!_Name || _Name[0] == '\0')
	{
		LastError = true;
		return;
	}

	BoundProgram->Mutex->lock();
	BoundProgram->Data->Uniforms.Emplace(_Name, Uniform()).Set4i(_XVal, _YVal, _ZVal, _WVal);
	BoundProgram->Mutex->unlock();
}

void BFW::Rasterizer::Driver::Uniform1ui(const BFW_CHAR_TYPE_A* _Name, const uint32_t _XVal)
{
	if (!(ContextStorage*)(BoundContext))
	{
		LastError = true;
		return;
	}

	if (!(ProgramStorage*)(BoundProgram))
	{
		LastError = true;
		return;
	}

	if (!_Name || _Name[0] == '\0')
	{
		LastError = true;
		return;
	}

	BoundProgram->Mutex->lock();
	BoundProgram->Data->Uniforms.Emplace(_Name, Uniform()).Set1ui(_XVal);
	BoundProgram->Mutex->unlock();
}

void BFW::Rasterizer::Driver::Uniform2ui(const BFW_CHAR_TYPE_A* _Name, const uint32_t _XVal, const uint32_t _YVal)
{
	if (!(ContextStorage*)(BoundContext))
	{
		LastError = true;
		return;
	}

	if (!(ProgramStorage*)(BoundProgram))
	{
		LastError = true;
		return;
	}

	if (!_Name || _Name[0] == '\0')
	{
		LastError = true;
		return;
	}

	BoundProgram->Mutex->lock();
	BoundProgram->Data->Uniforms.Emplace(_Name, Uniform()).Set2ui(_XVal, _YVal);
	BoundProgram->Mutex->unlock();
}

void BFW::Rasterizer::Driver::Uniform3ui(const BFW_CHAR_TYPE_A* _Name, const uint32_t _XVal, const uint32_t _YVal, const uint32_t _ZVal)
{
	if (!(ContextStorage*)(BoundContext))
	{
		LastError = true;
		return;
	}

	if (!(ProgramStorage*)(BoundProgram))
	{
		LastError = true;
		return;
	}

	if (!_Name || _Name[0] == '\0')
	{
		LastError = true;
		return;
	}

	BoundProgram->Mutex->lock();
	BoundProgram->Data->Uniforms.Emplace(_Name, Uniform()).Set3ui(_XVal, _YVal, _ZVal);
	BoundProgram->Mutex->unlock();
}

void BFW::Rasterizer::Driver::Uniform4ui(const BFW_CHAR_TYPE_A* _Name, const uint32_t _XVal, const uint32_t _YVal, const uint32_t _ZVal, const uint32_t _WVal)
{
	if (!(ContextStorage*)(BoundContext))
	{
		LastError = true;
		return;
	}

	if (!(ProgramStorage*)(BoundProgram))
	{
		LastError = true;
		return;
	}

	if (!_Name || _Name[0] == '\0')
	{
		LastError = true;
		return;
	}

	BoundProgram->Mutex->lock();
	BoundProgram->Data->Uniforms.Emplace(_Name, Uniform()).Set4ui(_XVal, _YVal, _ZVal, _WVal);
	BoundProgram->Mutex->unlock();
}

void BFW::Rasterizer::Driver::Uniform2m(const BFW_CHAR_TYPE_A* _Name, const float* _Data)
{
	if (!(ContextStorage*)(BoundContext))
	{
		LastError = true;
		return;
	}

	if (!(ProgramStorage*)(BoundProgram))
	{
		LastError = true;
		return;
	}

	if (!_Name || _Name[0] == '\0')
	{
		LastError = true;
		return;
	}

	BoundProgram->Mutex->lock();
	BoundProgram->Data->Uniforms.Emplace(_Name, Uniform()).Set2m(_Data);
	BoundProgram->Mutex->unlock();
}

void BFW::Rasterizer::Driver::Uniform3m(const BFW_CHAR_TYPE_A* _Name, const float* _Data)
{
	if (!(ContextStorage*)(BoundContext))
	{
		LastError = true;
		return;
	}

	if (!(ProgramStorage*)(BoundProgram))
	{
		LastError = true;
		return;
	}

	if (!_Name || _Name[0] == '\0')
	{
		LastError = true;
		return;
	}

	BoundProgram->Mutex->lock();
	BoundProgram->Data->Uniforms.Emplace(_Name, Uniform()).Set3m(_Data);
	BoundProgram->Mutex->unlock();
}

void BFW::Rasterizer::Driver::Uniform4m(const BFW_CHAR_TYPE_A* _Name, const float* _Data)
{
	if (!(ContextStorage*)(BoundContext))
	{
		LastError = true;
		return;
	}

	if (!(ProgramStorage*)(BoundProgram))
	{
		LastError = true;
		return;
	}

	if (!_Name || _Name[0] == '\0')
	{
		LastError = true;
		return;
	}

	BoundProgram->Mutex->lock();
	BoundProgram->Data->Uniforms.Emplace(_Name, Uniform()).Set4m(_Data);
	BoundProgram->Mutex->unlock();
}

void BFW::Rasterizer::Driver::Uniformui64(const BFW_CHAR_TYPE_A* _Name, const uint64_t _UInt64)
{
	if (!(ContextStorage*)(BoundContext))
	{
		LastError = true;
		return;
	}

	if (!(ProgramStorage*)(BoundProgram))
	{
		LastError = true;
		return;
	}

	if (!_Name || _Name[0] == '\0')
	{
		LastError = true;
		return;
	}

	BoundProgram->Mutex->lock();
	BoundProgram->Data->Uniforms.Emplace(_Name, Uniform()).Setui64(_UInt64);
	BoundProgram->Mutex->unlock();
}

const uint64_t BFW::Rasterizer::Driver::GenerateTextureSDR()
{
	if (!(ContextStorage*)(BoundContext))
	{
		LastError = true;
		return 0;
	}

	TextureSDRsMutex->lock();
	uint64_t _GUID = TextureSDRsGUIDs.PushBack(GUID::Get());
	TextureSDRs.Emplace(BFW_TO_STRING(_GUID).c_str(), SharedPointer<TextureSDRStorage>::MakeShared(TextureSDRStorage((ContextStorage*)(BoundContext))));
	TextureSDRsMutex->unlock();
	return _GUID;
}

void BFW::Rasterizer::Driver::DeleteTextureSDR(const uint64_t _GUID)
{
	if (!(ContextStorage*)(BoundContext))
	{
		LastError = true;
		return;
	}

	TextureSDRsMutex->lock();

	SharedPointer<TextureSDRStorage>* _TextureSDR = TextureSDRs.GetData(BFW_TO_STRING(_GUID).c_str());

	ShareGroupsMutex->lock();

	if (_TextureSDR && (*_TextureSDR)->CheckContextOwnership((ContextStorage*)(BoundContext), ShareGroups))
	{
		GUID::Release(_GUID);
		TextureSDRs.Erase(BFW_TO_STRING(_GUID).c_str());
		for (size_t _Index = 0; _Index < TextureSDRsGUIDs.GetSize(); _Index++)
		{
			if (TextureSDRsGUIDs[_Index] == _GUID)
			{
				TextureSDRsGUIDs.Erase(_Index);
				break;
			}
		}
	}
	else
	{
		LastError = true;
	}

	ShareGroupsMutex->unlock();

	TextureSDRsMutex->unlock();
}

void BFW::Rasterizer::Driver::BindTextureSDR(const uint64_t _GUID)
{
	if (!(ContextStorage*)(BoundContext))
	{
		LastError = true;
		return;
	}

	if (!_GUID)
	{
		BoundTextureSDR.Release();
		return;
	}

	TextureSDRsMutex->lock();

	SharedPointer<TextureSDRStorage>* _TextureSDR = TextureSDRs.GetData(BFW_TO_STRING(_GUID).c_str());

	ShareGroupsMutex->lock();

	if (_TextureSDR && (*_TextureSDR)->CheckContextOwnership((ContextStorage*)(BoundContext), ShareGroups))
	{
		BoundTextureSDR = *_TextureSDR;
	}
	else
	{
		LastError = true;
	}

	ShareGroupsMutex->unlock();

	TextureSDRsMutex->unlock();
}

void BFW::Rasterizer::Driver::TextureSDRData(const size_t _Level, const size_t _Width, const size_t _Height, const size_t _ChannelsCount, const uint8_t* _Data)
{
	if (!(ContextStorage*)(BoundContext))
	{
		LastError = true;
		return;
	}

	if (!(TextureSDRStorage*)(BoundTextureSDR))
	{
		LastError = true;
		return;
	}

	BoundTextureSDR->Mutex->lock();
	BoundTextureSDR->Data->Data(_Level, _Width, _Height, _ChannelsCount, _Data);
	BoundTextureSDR->Mutex->unlock();
}

void BFW::Rasterizer::Driver::TextureSDRFilteringTypes(const uint8_t _XFilteringType, const uint8_t _YFilteringType, const uint8_t _ZFilteringType)
{
	if (!(ContextStorage*)(BoundContext))
	{
		LastError = true;
		return;
	}

	if (!(TextureSDRStorage*)(BoundTextureSDR))
	{
		LastError = true;
		return;
	}

	BoundTextureSDR->Mutex->lock();
	BoundTextureSDR->Data->FilteringTypes(_XFilteringType, _YFilteringType, _ZFilteringType);
	BoundTextureSDR->Mutex->unlock();
}

void BFW::Rasterizer::Driver::TextureSDRWrappingTypes(const uint8_t _XWrappingType, const uint8_t _YWrappingType)
{
	if (!(ContextStorage*)(BoundContext))
	{
		LastError = true;
		return;
	}

	if (!(TextureSDRStorage*)(BoundTextureSDR))
	{
		LastError = true;
		return;
	}

	BoundTextureSDR->Mutex->lock();
	BoundTextureSDR->Data->WrappingTypes(_XWrappingType, _YWrappingType);
	BoundTextureSDR->Mutex->unlock();
}

const uint64_t BFW::Rasterizer::Driver::GenerateTextureHDR()
{
	if (!(ContextStorage*)(BoundContext))
	{
		LastError = true;
		return 0;
	}

	TextureHDRsMutex->lock();
	uint64_t _GUID = TextureHDRsGUIDs.PushBack(GUID::Get());
	TextureHDRs.Emplace(BFW_TO_STRING(_GUID).c_str(), SharedPointer<TextureHDRStorage>::MakeShared(TextureHDRStorage((ContextStorage*)(BoundContext))));
	TextureHDRsMutex->unlock();
	return _GUID;
}

void BFW::Rasterizer::Driver::DeleteTextureHDR(const uint64_t _GUID)
{
	if (!(ContextStorage*)(BoundContext))
	{
		LastError = true;
		return;
	}

	TextureHDRsMutex->lock();

	SharedPointer<TextureHDRStorage>* _TextureHDR = TextureHDRs.GetData(BFW_TO_STRING(_GUID).c_str());

	ShareGroupsMutex->lock();

	if (_TextureHDR && (*_TextureHDR)->CheckContextOwnership((ContextStorage*)(BoundContext), ShareGroups))
	{
		GUID::Release(_GUID);
		TextureHDRs.Erase(BFW_TO_STRING(_GUID).c_str());
		for (size_t _Index = 0; _Index < TextureHDRsGUIDs.GetSize(); _Index++)
		{
			if (TextureHDRsGUIDs[_Index] == _GUID)
			{
				TextureHDRsGUIDs.Erase(_Index);
				break;
			}
		}
	}
	else
	{
		LastError = true;
	}

	ShareGroupsMutex->unlock();

	TextureHDRsMutex->unlock();
}

void BFW::Rasterizer::Driver::BindTextureHDR(const uint64_t _GUID)
{
	if (!(ContextStorage*)(BoundContext))
	{
		LastError = true;
		return;
	}

	if (!_GUID)
	{
		BoundTextureHDR.Release();
		return;
	}

	TextureHDRsMutex->lock();

	SharedPointer<TextureHDRStorage>* _TextureHDR = TextureHDRs.GetData(BFW_TO_STRING(_GUID).c_str());

	ShareGroupsMutex->lock();

	if (_TextureHDR && (*_TextureHDR)->CheckContextOwnership((ContextStorage*)(BoundContext), ShareGroups))
	{
		BoundTextureHDR = *_TextureHDR;
	}
	else
	{
		LastError = true;
	}

	ShareGroupsMutex->unlock();

	TextureHDRsMutex->unlock();
}

void BFW::Rasterizer::Driver::TextureHDRData(const size_t _Level, const size_t _Width, const size_t _Height, const size_t _ChannelsCount, const float* _Data)
{
	if (!(ContextStorage*)(BoundContext))
	{
		LastError = true;
		return;
	}

	if (!(TextureHDRStorage*)(BoundTextureHDR))
	{
		LastError = true;
		return;
	}

	BoundTextureHDR->Mutex->lock();
	BoundTextureHDR->Data->Data(_Level, _Width, _Height, _ChannelsCount, _Data);
	BoundTextureHDR->Mutex->unlock();
}

void BFW::Rasterizer::Driver::TextureHDRFilteringTypes(const uint8_t _XFilteringType, const uint8_t _YFilteringType, const uint8_t _ZFilteringType)
{
	if (!(ContextStorage*)(BoundContext))
	{
		LastError = true;
		return;
	}

	if (!(TextureHDRStorage*)(BoundTextureHDR))
	{
		LastError = true;
		return;
	}

	BoundTextureHDR->Mutex->lock();
	BoundTextureHDR->Data->FilteringTypes(_XFilteringType, _YFilteringType, _ZFilteringType);
	BoundTextureHDR->Mutex->unlock();
}

void BFW::Rasterizer::Driver::TextureHDRWrappingTypes(const uint8_t _XWrappingType, const uint8_t _YWrappingType)
{
	if (!(ContextStorage*)(BoundContext))
	{
		LastError = true;
		return;
	}

	if (!(TextureHDRStorage*)(BoundTextureHDR))
	{
		LastError = true;
		return;
	}

	BoundTextureHDR->Mutex->lock();
	BoundTextureHDR->Data->WrappingTypes(_XWrappingType, _YWrappingType);
	BoundTextureHDR->Mutex->unlock();
}

const uint64_t BFW::Rasterizer::Driver::GenerateCubeTextureSDR()
{
	if (!(ContextStorage*)(BoundContext))
	{
		LastError = true;
		return 0;
	}

	CubeTextureSDRsMutex->lock();
	uint64_t _GUID = CubeTextureSDRsGUIDs.PushBack(GUID::Get());
	CubeTextureSDRs.Emplace(BFW_TO_STRING(_GUID).c_str(), SharedPointer<CubeTextureSDRStorage>::MakeShared(CubeTextureSDRStorage((ContextStorage*)(BoundContext))));
	CubeTextureSDRsMutex->unlock();
	return _GUID;
}

void BFW::Rasterizer::Driver::DeleteCubeTextureSDR(const uint64_t _GUID)
{
	if (!(ContextStorage*)(BoundContext))
	{
		LastError = true;
		return;
	}

	CubeTextureSDRsMutex->lock();

	SharedPointer<CubeTextureSDRStorage>* _CubeTextureSDR = CubeTextureSDRs.GetData(BFW_TO_STRING(_GUID).c_str());

	ShareGroupsMutex->lock();

	if (_CubeTextureSDR && (*_CubeTextureSDR)->CheckContextOwnership((ContextStorage*)(BoundContext), ShareGroups))
	{
		GUID::Release(_GUID);
		CubeTextureSDRs.Erase(BFW_TO_STRING(_GUID).c_str());
		for (size_t _Index = 0; _Index < CubeTextureSDRsGUIDs.GetSize(); _Index++)
		{
			if (CubeTextureSDRsGUIDs[_Index] == _GUID)
			{
				CubeTextureSDRsGUIDs.Erase(_Index);
				break;
			}
		}
	}
	else
	{
		LastError = true;
	}

	ShareGroupsMutex->unlock();

	CubeTextureSDRsMutex->unlock();
}

void BFW::Rasterizer::Driver::BindCubeTextureSDR(const uint64_t _GUID)
{
	if (!(ContextStorage*)(BoundContext))
	{
		LastError = true;
		return;
	}

	if (!_GUID)
	{
		BoundCubeTextureSDR.Release();
		return;
	}

	CubeTextureSDRsMutex->lock();

	SharedPointer<CubeTextureSDRStorage>* _CubeTextureSDR = CubeTextureSDRs.GetData(BFW_TO_STRING(_GUID).c_str());

	ShareGroupsMutex->lock();

	if (_CubeTextureSDR && (*_CubeTextureSDR)->CheckContextOwnership((ContextStorage*)(BoundContext), ShareGroups))
	{
		BoundCubeTextureSDR = *_CubeTextureSDR;
	}
	else
	{
		LastError = true;
	}

	ShareGroupsMutex->unlock();

	CubeTextureSDRsMutex->unlock();
}

void BFW::Rasterizer::Driver::CubeTextureSDRData(const size_t _Face, const size_t _Level, const size_t _Width, const size_t _Height, const size_t _ChannelsCount, const uint8_t* _Data)
{
	if (!(ContextStorage*)(BoundContext))
	{
		LastError = true;
		return;
	}

	if (!(CubeTextureSDRStorage*)(BoundCubeTextureSDR))
	{
		LastError = true;
		return;
	}

	BoundCubeTextureSDR->Mutex->lock();
	BoundCubeTextureSDR->Data->Data(_Face, _Level, _Width, _Height, _ChannelsCount, _Data);
	BoundCubeTextureSDR->Mutex->unlock();
}

void BFW::Rasterizer::Driver::CubeTextureSDRFilteringTypes(const uint8_t _XFilteringType, const uint8_t _YFilteringType, const uint8_t _ZFilteringType)
{
	if (!(ContextStorage*)(BoundContext))
	{
		LastError = true;
		return;
	}

	if (!(CubeTextureSDRStorage*)(BoundCubeTextureSDR))
	{
		LastError = true;
		return;
	}

	BoundCubeTextureSDR->Mutex->lock();
	BoundCubeTextureSDR->Data->FilteringTypes(_XFilteringType, _YFilteringType, _ZFilteringType);
	BoundCubeTextureSDR->Mutex->unlock();
}

const uint64_t BFW::Rasterizer::Driver::GenerateCubeTextureHDR()
{
	if (!(ContextStorage*)(BoundContext))
	{
		LastError = true;
		return 0;
	}

	CubeTextureHDRsMutex->lock();
	uint64_t _GUID = CubeTextureHDRsGUIDs.PushBack(GUID::Get());
	CubeTextureHDRs.Emplace(BFW_TO_STRING(_GUID).c_str(), SharedPointer<CubeTextureHDRStorage>::MakeShared(CubeTextureHDRStorage((ContextStorage*)(BoundContext))));
	CubeTextureHDRsMutex->unlock();
	return _GUID;
}

void BFW::Rasterizer::Driver::DeleteCubeTextureHDR(const uint64_t _GUID)
{
	if (!(ContextStorage*)(BoundContext))
	{
		LastError = true;
		return;
	}

	CubeTextureHDRsMutex->lock();

	SharedPointer<CubeTextureHDRStorage>* _CubeTextureHDR = CubeTextureHDRs.GetData(BFW_TO_STRING(_GUID).c_str());

	ShareGroupsMutex->lock();

	if (_CubeTextureHDR && (*_CubeTextureHDR)->CheckContextOwnership((ContextStorage*)(BoundContext), ShareGroups))
	{
		GUID::Release(_GUID);
		CubeTextureHDRs.Erase(BFW_TO_STRING(_GUID).c_str());
		for (size_t _Index = 0; _Index < CubeTextureHDRsGUIDs.GetSize(); _Index++)
		{
			if (CubeTextureHDRsGUIDs[_Index] == _GUID)
			{
				CubeTextureHDRsGUIDs.Erase(_Index);
				break;
			}
		}
	}
	else
	{
		LastError = true;
	}

	ShareGroupsMutex->unlock();

	CubeTextureHDRsMutex->unlock();
}

void BFW::Rasterizer::Driver::BindCubeTextureHDR(const uint64_t _GUID)
{
	if (!(ContextStorage*)(BoundContext))
	{
		LastError = true;
		return;
	}

	if (!_GUID)
	{
		BoundCubeTextureHDR.Release();
		return;
	}

	CubeTextureHDRsMutex->lock();

	SharedPointer<CubeTextureHDRStorage>* _CubeTextureHDR = CubeTextureHDRs.GetData(BFW_TO_STRING(_GUID).c_str());

	ShareGroupsMutex->lock();

	if (_CubeTextureHDR && (*_CubeTextureHDR)->CheckContextOwnership((ContextStorage*)(BoundContext), ShareGroups))
	{
		BoundCubeTextureHDR = *_CubeTextureHDR;
	}
	else
	{
		LastError = true;
	}

	ShareGroupsMutex->unlock();

	CubeTextureHDRsMutex->unlock();
}

void BFW::Rasterizer::Driver::CubeTextureHDRData(const size_t _Face, const size_t _Level, const size_t _Width, const size_t _Height, const size_t _ChannelsCount, const float* _Data)
{
	if (!(ContextStorage*)(BoundContext))
	{
		LastError = true;
		return;
	}

	if (!(CubeTextureHDRStorage*)(BoundCubeTextureHDR))
	{
		LastError = true;
		return;
	}

	BoundCubeTextureHDR->Mutex->lock();
	BoundCubeTextureHDR->Data->Data(_Face, _Level, _Width, _Height, _ChannelsCount, _Data);
	BoundCubeTextureHDR->Mutex->unlock();
}

void BFW::Rasterizer::Driver::CubeTextureHDRFilteringTypes(const uint8_t _XFilteringType, const uint8_t _YFilteringType, const uint8_t _ZFilteringType)
{
	if (!(ContextStorage*)(BoundContext))
	{
		LastError = true;
		return;
	}

	if (!(CubeTextureHDRStorage*)(BoundCubeTextureHDR))
	{
		LastError = true;
		return;
	}

	BoundCubeTextureHDR->Mutex->lock();
	BoundCubeTextureHDR->Data->FilteringTypes(_XFilteringType, _YFilteringType, _ZFilteringType);
	BoundCubeTextureHDR->Mutex->unlock();
}

const uint64_t BFW::Rasterizer::Driver::GenerateFrameBuffer()
{
	if (!(ContextStorage*)(BoundContext))
	{
		LastError = true;
		return 0;
	}

	FBOsMutex->lock();
	uint64_t _GUID = FBOsGUIDs.PushBack(GUID::Get());
	FBOs.Emplace(BFW_TO_STRING(_GUID).c_str(), SharedPointer<FBOStorage>::MakeShared(FBOStorage((ContextStorage*)(BoundContext))));
	FBOsMutex->unlock();
	return _GUID;
}

void BFW::Rasterizer::Driver::DeleteFrameBuffer(const uint64_t _GUID)
{
	if (!(ContextStorage*)(BoundContext))
	{
		LastError = true;
		return;
	}

	FBOsMutex->lock();

	SharedPointer<FBOStorage>* _FBO = FBOs.GetData(BFW_TO_STRING(_GUID).c_str());

	if (_FBO && (*_FBO)->Owner == (ContextStorage*)(BoundContext))
	{
		GUID::Release(_GUID);
		FBOs.Erase(BFW_TO_STRING(_GUID).c_str());
		for (size_t _Index = 0; _Index < FBOsGUIDs.GetSize(); _Index++)
		{
			if (FBOsGUIDs[_Index] == _GUID)
			{
				FBOsGUIDs.Erase(_Index);
				break;
			}
		}
	}
	else
	{
		LastError = true;
	}

	FBOsMutex->unlock();
}

void BFW::Rasterizer::Driver::BindFrameBuffer(const uint64_t _GUID)
{
	if (!(ContextStorage*)(BoundContext))
	{
		LastError = true;
		return;
	}

	if (!_GUID)
	{
		BoundFBO.Release();
		return;
	}

	FBOsMutex->lock();

	SharedPointer<FBOStorage>* _FBO = FBOs.GetData(BFW_TO_STRING(_GUID).c_str());

	if (_FBO && (*_FBO)->Owner == (ContextStorage*)(BoundContext))
	{
		BoundFBO = *_FBO;
	}
	else
	{
		LastError = true;
	}

	FBOsMutex->unlock();
}

void BFW::Rasterizer::Driver::FrameBufferAttachColorSDR(const uint64_t _Texture, const size_t _Level)
{
	if (!(ContextStorage*)(BoundContext))
	{
		LastError = true;
		return;
	}

	if (!(FBOStorage*)(BoundFBO))
	{
		LastError = true;
		return;
	}

	TextureSDRsMutex->lock();

	SharedPointer<TextureSDRStorage>* _TextureStorage = TextureSDRs.GetData(BFW_TO_STRING(_Texture).c_str());

	ShareGroupsMutex->lock();

	if (!_TextureStorage || !(*_TextureStorage)->CheckContextOwnership((ContextStorage*)(BoundContext), ShareGroups))
	{
		ShareGroupsMutex->unlock();
		TextureSDRsMutex->unlock();
		LastError = true;
		return;
	}

	BoundFBO->Mutex->lock();
	BoundFBO->ColorSDR = *_TextureStorage;
	BoundFBO->ColorHDR.Release();
	BoundFBO->CubeColorSDR.Release();
	BoundFBO->CubeColorHDR.Release();
	BoundFBO->Data->AttachColorSDR(*(*_TextureStorage)->Data, _Level);
	BoundFBO->Mutex->unlock();

	ShareGroupsMutex->unlock();

	TextureSDRsMutex->unlock();
}

void BFW::Rasterizer::Driver::FrameBufferAttachColorHDR(const uint64_t _Texture, const size_t _Level)
{
	if (!(ContextStorage*)(BoundContext))
	{
		LastError = true;
		return;
	}

	if (!(FBOStorage*)(BoundFBO))
	{
		LastError = true;
		return;
	}

	TextureHDRsMutex->lock();

	SharedPointer<TextureHDRStorage>* _TextureStorage = TextureHDRs.GetData(BFW_TO_STRING(_Texture).c_str());

	ShareGroupsMutex->lock();

	if (!_TextureStorage || !(*_TextureStorage)->CheckContextOwnership((ContextStorage*)(BoundContext), ShareGroups))
	{
		ShareGroupsMutex->unlock();
		TextureHDRsMutex->unlock();
		LastError = true;
		return;
	}

	BoundFBO->Mutex->lock();
	BoundFBO->ColorSDR.Release();
	BoundFBO->ColorHDR = *_TextureStorage;
	BoundFBO->CubeColorSDR.Release();
	BoundFBO->CubeColorHDR.Release();
	BoundFBO->Data->AttachColorHDR(*(*_TextureStorage)->Data, _Level);
	BoundFBO->Mutex->unlock();

	ShareGroupsMutex->unlock();

	TextureHDRsMutex->unlock();
}

void BFW::Rasterizer::Driver::FrameBufferAttachColorCubeSDR(const uint64_t _Texture, const size_t _Face, const size_t _Level)
{
	if (!(ContextStorage*)(BoundContext))
	{
		LastError = true;
		return;
	}

	if (!(FBOStorage*)(BoundFBO))
	{
		LastError = true;
		return;
	}

	CubeTextureSDRsMutex->lock();

	SharedPointer<CubeTextureSDRStorage>* _TextureStorage = CubeTextureSDRs.GetData(BFW_TO_STRING(_Texture).c_str());

	ShareGroupsMutex->lock();

	if (!_TextureStorage || !(*_TextureStorage)->CheckContextOwnership((ContextStorage*)(BoundContext), ShareGroups))
	{
		ShareGroupsMutex->unlock();
		CubeTextureSDRsMutex->unlock();
		LastError = true;
		return;
	}

	BoundFBO->Mutex->lock();
	BoundFBO->ColorSDR.Release();
	BoundFBO->ColorHDR.Release();
	BoundFBO->CubeColorSDR = *_TextureStorage;
	BoundFBO->CubeColorHDR.Release();
	BoundFBO->Data->AttachColorCubeSDR(*(*_TextureStorage)->Data, _Face, _Level);
	BoundFBO->Mutex->unlock();

	ShareGroupsMutex->unlock();

	CubeTextureSDRsMutex->unlock();
}

void BFW::Rasterizer::Driver::FrameBufferAttachColorCubeHDR(const uint64_t _Texture, const size_t _Face, const size_t _Level)
{
	if (!(ContextStorage*)(BoundContext))
	{
		LastError = true;
		return;
	}

	if (!(FBOStorage*)(BoundFBO))
	{
		LastError = true;
		return;
	}

	CubeTextureHDRsMutex->lock();

	SharedPointer<CubeTextureHDRStorage>* _TextureStorage = CubeTextureHDRs.GetData(BFW_TO_STRING(_Texture).c_str());

	ShareGroupsMutex->lock();

	if (!_TextureStorage || !(*_TextureStorage)->CheckContextOwnership((ContextStorage*)(BoundContext), ShareGroups))
	{
		ShareGroupsMutex->unlock();
		CubeTextureHDRsMutex->unlock();
		LastError = true;
		return;
	}

	BoundFBO->Mutex->lock();
	BoundFBO->ColorSDR.Release();
	BoundFBO->ColorHDR.Release();
	BoundFBO->CubeColorSDR.Release();
	BoundFBO->CubeColorHDR = *_TextureStorage;
	BoundFBO->Data->AttachColorCubeHDR(*(*_TextureStorage)->Data, _Face, _Level);
	BoundFBO->Mutex->unlock();

	ShareGroupsMutex->unlock();

	CubeTextureHDRsMutex->unlock();
}

void BFW::Rasterizer::Driver::FrameBufferAttachDepth(const uint64_t _Texture, const size_t _Level)
{
	if (!(ContextStorage*)(BoundContext))
	{
		LastError = true;
		return;
	}

	if (!(FBOStorage*)(BoundFBO))
	{
		LastError = true;
		return;
	}

	TextureHDRsMutex->lock();

	SharedPointer<TextureHDRStorage>* _TextureStorage = TextureHDRs.GetData(BFW_TO_STRING(_Texture).c_str());

	ShareGroupsMutex->lock();

	if (!_TextureStorage || !(*_TextureStorage)->CheckContextOwnership((ContextStorage*)(BoundContext), ShareGroups))
	{
		ShareGroupsMutex->unlock();
		TextureHDRsMutex->unlock();
		LastError = true;
		return;
	}

	BoundFBO->Mutex->lock();
	BoundFBO->Depth = *_TextureStorage;
	BoundFBO->Data->AttachDepth(*(*_TextureStorage)->Data, _Level);
	BoundFBO->Mutex->unlock();

	ShareGroupsMutex->unlock();

	TextureHDRsMutex->unlock();
}

void BFW::Rasterizer::Driver::FrameBufferDetachColor()
{
	if (!(ContextStorage*)(BoundContext))
	{
		LastError = true;
		return;
	}

	if (!(FBOStorage*)(BoundFBO))
	{
		LastError = true;
		return;
	}

	BoundFBO->Mutex->lock();
	BoundFBO->ColorSDR.Release();
	BoundFBO->ColorHDR.Release();
	BoundFBO->CubeColorSDR.Release();
	BoundFBO->CubeColorHDR.Release();
	BoundFBO->Data->DetachColor();
	BoundFBO->Mutex->unlock();
}

void BFW::Rasterizer::Driver::FrameBufferDetachDepth()
{
	if (!(ContextStorage*)(BoundContext))
	{
		LastError = true;
		return;
	}

	if (!(FBOStorage*)(BoundFBO))
	{
		LastError = true;
		return;
	}

	BoundFBO->Mutex->lock();
	BoundFBO->Depth.Release();
	BoundFBO->Data->DetachDepth();
	BoundFBO->Mutex->unlock();
}

const bool BFW::Rasterizer::Driver::FrameBufferIsValid()
{
	if (!(ContextStorage*)(BoundContext))
	{
		LastError = true;
		return false;
	}

	if (!(FBOStorage*)(BoundFBO))
	{
		LastError = true;
		return false;
	}

	BoundFBO->Mutex->lock();
	bool _Result = BoundFBO->Data->IsValid();
	BoundFBO->Mutex->unlock();

	return _Result;
}

void BFW::Rasterizer::Driver::FrameBufferReadSDR(const intptr_t _PositionX, const intptr_t _PositionY, const size_t _Width, const size_t _Height, const size_t _ChannelsCount, uint8_t* _Data)
{
	if (!(ContextStorage*)(BoundContext))
	{
		LastError = true;
		return;
	}

	if (!(FBOStorage*)(BoundFBO))
	{
		LastError = true;
		return;
	}

	BoundFBO->Mutex->lock();
	BoundFBO->Data->ReadSDR(_PositionX, _PositionY, _Width, _Height, _ChannelsCount, _Data);
	BoundFBO->Mutex->unlock();
}

void BFW::Rasterizer::Driver::FrameBufferReadHDR(const intptr_t _PositionX, const intptr_t _PositionY, const size_t _Width, const size_t _Height, const size_t _ChannelsCount, float* _Data)
{
	if (!(ContextStorage*)(BoundContext))
	{
		LastError = true;
		return;
	}

	if (!(FBOStorage*)(BoundFBO))
	{
		LastError = true;
		return;
	}

	BoundFBO->Mutex->lock();
	BoundFBO->Data->ReadHDR(_PositionX, _PositionY, _Width, _Height, _ChannelsCount, _Data);
	BoundFBO->Mutex->unlock();
}

void BFW::Rasterizer::Driver::FrameBufferReadDepth(const intptr_t _PositionX, const intptr_t _PositionY, const size_t _Width, const size_t _Height, float* _Data)
{
	if (!(ContextStorage*)(BoundContext))
	{
		LastError = true;
		return;
	}

	if (!(FBOStorage*)(BoundFBO))
	{
		LastError = true;
		return;
	}

	BoundFBO->Mutex->lock();
	BoundFBO->Data->ReadDepth(_PositionX, _PositionY, _Width, _Height, _Data);
	BoundFBO->Mutex->unlock();
}

const uint64_t BFW::Rasterizer::Driver::GenerateContext(const uint64_t _Parent)
{
	if (!_Parent)
	{
		ContextsMutex->lock();
		ShareGroupsMutex->lock();
		uint64_t _GUID = ContextsGUIDs.PushBack(GUID::Get());
		ShareGroups.EmplaceBack({ Contexts.Emplace(BFW_TO_STRING(_GUID).c_str(), SharedPointer<ContextStorage>::MakeShared(ContextStorage(nullptr)))->Data });
		ShareGroupsMutex->unlock();
		ContextsMutex->unlock();
		return _GUID;
	}

	ContextsMutex->lock();

	SharedPointer<ContextStorage>* _ParentContext = Contexts.GetData(BFW_TO_STRING(_Parent).c_str());

	if (!_ParentContext)
	{
		ContextsMutex->unlock();
		LastError = true;
		return 0;
	}

	ShareGroupsMutex->lock();

	ShareGroup* _Group = nullptr;

	for (size_t _GroupId = 0; _GroupId < ShareGroups.GetSize(); _GroupId++)
	{
		bool _Found = false;

		for (size_t _Index = 0; _Index < ShareGroups[_GroupId].GetSize(); _Index++)
		{
			(*_ParentContext)->Mutex->lock();
			if (ShareGroups[_GroupId][_Index] == (*_ParentContext)->Data)
			{
				(*_ParentContext)->Mutex->unlock();
				_Found = true;
				_Group = &ShareGroups[_GroupId];
				break;
			}
			(*_ParentContext)->Mutex->unlock();
		}

		if (_Found)
		{
			break;
		}
	}

	uint64_t _GUID = ContextsGUIDs.PushBack(GUID::Get());
	_Group->PushBack(Contexts.Emplace(BFW_TO_STRING(_GUID).c_str(), SharedPointer<ContextStorage>::MakeShared(ContextStorage((ContextStorage*)(*_ParentContext))))->Data);

	ShareGroupsMutex->unlock();

	ContextsMutex->unlock();

	return _GUID;
}

void BFW::Rasterizer::Driver::DeleteContext(const uint64_t _GUID)
{
	ContextsMutex->lock();

	SharedPointer<ContextStorage>* _Context = Contexts.GetData(BFW_TO_STRING(_GUID).c_str());

	if (!_Context)
	{
		ContextsMutex->unlock();
		LastError = true;
		return;
	}

	VBOsMutex->lock();
	IBOsMutex->lock();
	UBOsMutex->lock();
	VAOsMutex->lock();
	ProgramsMutex->lock();
	TextureSDRsMutex->lock();
	TextureHDRsMutex->lock();
	CubeTextureSDRsMutex->lock();
	CubeTextureHDRsMutex->lock();
	FBOsMutex->lock();

	ShareGroupsMutex->lock();

	size_t _GroupId = 0;

	for (size_t _Group = 0; _Group < ShareGroups.GetSize(); _Group++)
	{
		bool _Found = false;

		for (size_t _Index = 0; _Index < ShareGroups[_Group].GetSize(); _Index++)
		{
			(*_Context)->Mutex->lock();
			if (ShareGroups[_Group][_Index] == (*_Context)->Data)
			{
				(*_Context)->Mutex->unlock();
				ShareGroups[_Group].Erase(_Index);
				_GroupId = _Group;
				_Found = true;
				break;
			}
			(*_Context)->Mutex->unlock();
		}

		if (_Found)
		{
			break;
		}
	}

	DriverDeleteAllFromContext<VertexArray, VAOStorage>(VAOs, VAOsGUIDs, _Context);
	DriverDeleteAllFromContext<FrameBuffer, FBOStorage>(FBOs, FBOsGUIDs, _Context);

	if (ShareGroups[_GroupId].GetSize())
	{
		(*_Context)->Mutex->lock();

		if ((*_Context)->Owner)
		{
			DriverMoveAllFromContext<VertexBuffer, VBOStorage>(VBOs, VBOsGUIDs, _Context, (*_Context)->Owner);
			DriverMoveAllFromContext<IndexBuffer, IBOStorage>(IBOs, IBOsGUIDs, _Context, (*_Context)->Owner);
			DriverMoveAllFromContext<UniformBuffer, UBOStorage>(UBOs, UBOsGUIDs, _Context, (*_Context)->Owner);
			DriverMoveAllFromContext<Program, ProgramStorage>(Programs, ProgramsGUIDs, _Context, (*_Context)->Owner);
			DriverMoveAllFromContext<TextureSDR, TextureSDRStorage>(TextureSDRs, TextureSDRsGUIDs, _Context, (*_Context)->Owner);
			DriverMoveAllFromContext<TextureHDR, TextureHDRStorage>(TextureHDRs, TextureHDRsGUIDs, _Context, (*_Context)->Owner);
			DriverMoveAllFromContext<CubeTextureSDR, CubeTextureSDRStorage>(CubeTextureSDRs, CubeTextureSDRsGUIDs, _Context, (*_Context)->Owner);
			DriverMoveAllFromContext<CubeTextureHDR, CubeTextureHDRStorage>(CubeTextureHDRs, CubeTextureHDRsGUIDs, _Context, (*_Context)->Owner);
			DriverMoveAllFromContext<Context, ContextStorage>(Contexts, ContextsGUIDs, _Context, (*_Context)->Owner);

			(*_Context)->Mutex->unlock();
		}
		else
		{
			(*_Context)->Mutex->unlock();

			for (size_t _Index = 0; _Index < ContextsGUIDs.GetSize(); _Index++)
			{
				Contexts[BFW_TO_STRING(ContextsGUIDs[_Index]).c_str()]->Mutex->lock();
				if (ShareGroups[_GroupId][0] == Contexts[BFW_TO_STRING(ContextsGUIDs[_Index]).c_str()]->Data)
				{
					Contexts[BFW_TO_STRING(ContextsGUIDs[_Index]).c_str()]->Mutex->unlock();
					DriverMoveAllFromContext<VertexBuffer, VBOStorage>(VBOs, VBOsGUIDs, _Context, (Storage<Context>*)((ContextStorage*)(Contexts[BFW_TO_STRING(ContextsGUIDs[_Index]).c_str()])));
					DriverMoveAllFromContext<IndexBuffer, IBOStorage>(IBOs, IBOsGUIDs, _Context, (Storage<Context>*)((ContextStorage*)(Contexts[BFW_TO_STRING(ContextsGUIDs[_Index]).c_str()])));
					DriverMoveAllFromContext<UniformBuffer, UBOStorage>(UBOs, UBOsGUIDs, _Context, (Storage<Context>*)((ContextStorage*)(Contexts[BFW_TO_STRING(ContextsGUIDs[_Index]).c_str()])));
					DriverMoveAllFromContext<Program, ProgramStorage>(Programs, ProgramsGUIDs, _Context, (Storage<Context>*)((ContextStorage*)(Contexts[BFW_TO_STRING(ContextsGUIDs[_Index]).c_str()])));
					DriverMoveAllFromContext<TextureSDR, TextureSDRStorage>(TextureSDRs, TextureSDRsGUIDs, _Context, (Storage<Context>*)((ContextStorage*)(Contexts[BFW_TO_STRING(ContextsGUIDs[_Index]).c_str()])));
					DriverMoveAllFromContext<TextureHDR, TextureHDRStorage>(TextureHDRs, TextureHDRsGUIDs, _Context, (Storage<Context>*)((ContextStorage*)(Contexts[BFW_TO_STRING(ContextsGUIDs[_Index]).c_str()])));
					DriverMoveAllFromContext<CubeTextureSDR, CubeTextureSDRStorage>(CubeTextureSDRs, CubeTextureSDRsGUIDs, _Context, (Storage<Context>*)((ContextStorage*)(Contexts[BFW_TO_STRING(ContextsGUIDs[_Index]).c_str()])));
					DriverMoveAllFromContext<CubeTextureHDR, CubeTextureHDRStorage>(CubeTextureHDRs, CubeTextureHDRsGUIDs, _Context, (Storage<Context>*)((ContextStorage*)(Contexts[BFW_TO_STRING(ContextsGUIDs[_Index]).c_str()])));
					DriverMoveAllFromContext<Context, ContextStorage>(Contexts, ContextsGUIDs, _Context, (Storage<Context>*)((ContextStorage*)(Contexts[BFW_TO_STRING(ContextsGUIDs[_Index]).c_str()])));
					break;
				}
			}
		}
	}
	else
	{
		ShareGroups.Erase(_GroupId);

		DriverDeleteAllFromContext<VertexBuffer, VBOStorage>(VBOs, VBOsGUIDs, _Context);
		DriverDeleteAllFromContext<IndexBuffer, IBOStorage>(IBOs, IBOsGUIDs, _Context);
		DriverDeleteAllFromContext<UniformBuffer, UBOStorage>(UBOs, UBOsGUIDs, _Context);
		DriverDeleteAllFromContext<Program, ProgramStorage>(Programs, ProgramsGUIDs, _Context);
		DriverDeleteAllFromContext<TextureSDR, TextureSDRStorage>(TextureSDRs, TextureSDRsGUIDs, _Context);
		DriverDeleteAllFromContext<TextureHDR, TextureHDRStorage>(TextureHDRs, TextureHDRsGUIDs, _Context);
		DriverDeleteAllFromContext<CubeTextureSDR, CubeTextureSDRStorage>(CubeTextureSDRs, CubeTextureSDRsGUIDs, _Context);
		DriverDeleteAllFromContext<CubeTextureHDR, CubeTextureHDRStorage>(CubeTextureHDRs, CubeTextureHDRsGUIDs, _Context);
	}

	ShareGroupsMutex->unlock();

	FBOsMutex->unlock();
	CubeTextureHDRsMutex->unlock();
	CubeTextureSDRsMutex->unlock();
	TextureHDRsMutex->unlock();
	TextureSDRsMutex->unlock();
	ProgramsMutex->unlock();
	VAOsMutex->unlock();
	UBOsMutex->unlock();
	IBOsMutex->unlock();
	VBOsMutex->unlock();

	GUID::Release(_GUID);
	Contexts.Erase(BFW_TO_STRING(_GUID).c_str());
	for (size_t _Index = 0; _Index < ContextsGUIDs.GetSize(); _Index++)
	{
		if (ContextsGUIDs[_Index] == _GUID)
		{
			ContextsGUIDs.Erase(_Index);
			break;
		}
	}

	ContextsMutex->unlock();
}

const bool BFW::Rasterizer::Driver::BindContext(const uint64_t _GUID)
{
	BoundVBO.Release();
	BoundUBO.Release();
	BoundVAO.Release();
	BoundProgram.Release();
	BoundTextureSDR.Release();
	BoundTextureHDR.Release();
	BoundCubeTextureSDR.Release();
	BoundCubeTextureHDR.Release();
	BoundFBO.Release();

	if (!_GUID)
	{
		BoundContext.Release();
		return true;
	}

	ContextsMutex->lock();

	SharedPointer<ContextStorage>* _Context = Contexts.GetData(BFW_TO_STRING(_GUID).c_str());

	if (_Context)
	{
		BoundContext = *_Context;
		ContextsMutex->unlock();
		return true;
	}

	ContextsMutex->unlock();

	return false;
}

const uint64_t BFW::Rasterizer::Driver::GetBoundContext()
{
	if (!(ContextStorage*)(BoundContext))
	{
		return 0;
	}

	ContextsMutex->lock();

	for (size_t _Index = 0; _Index < ContextsGUIDs.GetSize(); _Index++)
	{
		if ((ContextStorage*)(Contexts[BFW_TO_STRING(ContextsGUIDs[_Index]).c_str()]) == (ContextStorage*)(BoundContext))
		{
			uint64_t _GUIDValue = ContextsGUIDs[_Index];
			ContextsMutex->unlock();
			return _GUIDValue;
		}
	}

	ContextsMutex->unlock();

	return 0;
}

void BFW::Rasterizer::Driver::Clear()
{
	if (!(ContextStorage*)(BoundContext))
	{
		LastError = true;
		return;
	}

	if (!(FBOStorage*)(BoundFBO))
	{
		LastError = true;
		return;
	}

	BoundContext->Mutex->lock();
	BoundFBO->Mutex->lock();
	BoundContext->Data->Clear(*BoundFBO->Data);
	BoundFBO->Mutex->unlock();
	BoundContext->Mutex->unlock();
}

void BFW::Rasterizer::Driver::ClearColor()
{
	if (!(ContextStorage*)(BoundContext))
	{
		LastError = true;
		return;
	}

	if (!(FBOStorage*)(BoundFBO))
	{
		LastError = true;
		return;
	}

	BoundContext->Mutex->lock();
	BoundFBO->Mutex->lock();
	BoundContext->Data->ClearColor(*BoundFBO->Data);
	BoundFBO->Mutex->unlock();
	BoundContext->Mutex->unlock();
}

void BFW::Rasterizer::Driver::ClearDepth()
{
	if (!(ContextStorage*)(BoundContext))
	{
		LastError = true;
		return;
	}

	if (!(FBOStorage*)(BoundFBO))
	{
		LastError = true;
		return;
	}

	BoundContext->Mutex->lock();
	BoundFBO->Mutex->lock();
	BoundContext->Data->ClearDepth(*BoundFBO->Data);
	BoundFBO->Mutex->unlock();
	BoundContext->Mutex->unlock();
}

void BFW::Rasterizer::Driver::DrawArrays(const uint8_t _ShapeType, const uint32_t _First, const size_t _Count, const size_t _InstanceCount)
{
	if (!(ContextStorage*)(BoundContext))
	{
		LastError = true;
		return;
	}

	if (!(VAOStorage*)(BoundVAO))
	{
		LastError = true;
		return;
	}

	if (!(ProgramStorage*)(BoundProgram))
	{
		LastError = true;
		return;
	}

	if (!(FBOStorage*)(BoundFBO))
	{
		LastError = true;
		return;
	}

	ShareGroupsMutex->lock();

	BoundContext->Mutex->lock();

	BoundVAO->Mutex->lock();

	for (size_t _Index = 0; _Index < BoundVAO->VBOs.GetSize(); _Index++)
	{
		bool _Found = false;

		for (size_t _Index2 = 0; _Index2 < _Index; _Index2++)
		{
			if (BoundVAO->VBOs[_Index]->Mutex == BoundVAO->VBOs[_Index2]->Mutex)
			{
				_Found = true;
				break;
			}
		}

		if (_Found)
		{
			continue;
		}

		BoundVAO->VBOs[_Index]->Mutex->lock();
	}

	if ((IBOStorage*)(BoundVAO->IBO))
	{
		BoundVAO->IBO->Mutex->lock();
	}

	for (size_t _Index = 0; _Index < BoundContext->UniformBufferBindings.GetSize(); _Index++)
	{
		bool _Found = false;

		for (size_t _Index2 = 0; _Index2 < _Index; _Index2++)
		{
			if (BoundContext->UniformBufferBindings[_Index]->Mutex == BoundContext->UniformBufferBindings[_Index2]->Mutex)
			{
				_Found = true;
				break;
			}
		}

		if (_Found)
		{
			continue;
		}

		BoundContext->UniformBufferBindings[_Index]->Mutex->lock();
	}

	BoundProgram->Mutex->lock();

	BoundFBO->Mutex->lock();

	for (size_t _Index = 0; _Index < BoundContext->TextureSDRsGUIDs.GetSize(); _Index++)
	{
		bool _Found = false;

		for (size_t _Index2 = 0; _Index2 < _Index; _Index2++)
		{
			if (BoundContext->TextureSDRs[BFW_TO_STRING(BoundContext->TextureSDRsGUIDs[_Index]).c_str()]->Mutex == BoundContext->TextureSDRs[BFW_TO_STRING(BoundContext->TextureSDRsGUIDs[_Index2]).c_str()]->Mutex)
			{
				_Found = true;
				break;
			}
		}

		if (_Found)
		{
			continue;
		}

		BoundContext->TextureSDRs[BFW_TO_STRING(BoundContext->TextureSDRsGUIDs[_Index]).c_str()]->Mutex->lock();
	}

	for (size_t _Index = 0; _Index < BoundContext->TextureHDRsGUIDs.GetSize(); _Index++)
	{
		bool _Found = false;

		for (size_t _Index2 = 0; _Index2 < _Index; _Index2++)
		{
			if (BoundContext->TextureHDRs[BFW_TO_STRING(BoundContext->TextureHDRsGUIDs[_Index]).c_str()]->Mutex == BoundContext->TextureHDRs[BFW_TO_STRING(BoundContext->TextureHDRsGUIDs[_Index2]).c_str()]->Mutex)
			{
				_Found = true;
				break;
			}
		}

		if (_Found)
		{
			continue;
		}

		BoundContext->TextureHDRs[BFW_TO_STRING(BoundContext->TextureHDRsGUIDs[_Index]).c_str()]->Mutex->lock();
	}

	for (size_t _Index = 0; _Index < BoundContext->CubeTextureSDRsGUIDs.GetSize(); _Index++)
	{
		bool _Found = false;

		for (size_t _Index2 = 0; _Index2 < _Index; _Index2++)
		{
			if (BoundContext->CubeTextureSDRs[BFW_TO_STRING(BoundContext->CubeTextureSDRsGUIDs[_Index]).c_str()]->Mutex == BoundContext->CubeTextureSDRs[BFW_TO_STRING(BoundContext->CubeTextureSDRsGUIDs[_Index2]).c_str()]->Mutex)
			{
				_Found = true;
				break;
			}
		}

		if (_Found)
		{
			continue;
		}

		BoundContext->CubeTextureSDRs[BFW_TO_STRING(BoundContext->CubeTextureSDRsGUIDs[_Index]).c_str()]->Mutex->lock();
	}

	for (size_t _Index = 0; _Index < BoundContext->CubeTextureHDRsGUIDs.GetSize(); _Index++)
	{
		bool _Found = false;

		for (size_t _Index2 = 0; _Index2 < _Index; _Index2++)
		{
			if (BoundContext->CubeTextureHDRs[BFW_TO_STRING(BoundContext->CubeTextureHDRsGUIDs[_Index]).c_str()]->Mutex == BoundContext->CubeTextureHDRs[BFW_TO_STRING(BoundContext->CubeTextureHDRsGUIDs[_Index2]).c_str()]->Mutex)
			{
				_Found = true;
				break;
			}
		}

		if (_Found)
		{
			continue;
		}

		BoundContext->CubeTextureHDRs[BFW_TO_STRING(BoundContext->CubeTextureHDRsGUIDs[_Index]).c_str()]->Mutex->lock();
	}

	BoundContext->Data->DrawArrays(_ShapeType, _First, _Count, _InstanceCount, *BoundVAO->Data, *BoundProgram->Data, *BoundFBO->Data, ShareGroups);

	for (size_t _Index = 0; _Index < BoundContext->CubeTextureHDRsGUIDs.GetSize(); _Index++)
	{
		bool _Found = false;

		for (size_t _Index2 = 0; _Index2 < _Index; _Index2++)
		{
			if (BoundContext->CubeTextureHDRs[BFW_TO_STRING(BoundContext->CubeTextureHDRsGUIDs[_Index]).c_str()]->Mutex == BoundContext->CubeTextureHDRs[BFW_TO_STRING(BoundContext->CubeTextureHDRsGUIDs[_Index2]).c_str()]->Mutex)
			{
				_Found = true;
				break;
			}
		}

		if (_Found)
		{
			continue;
		}

		BoundContext->CubeTextureHDRs[BFW_TO_STRING(BoundContext->CubeTextureHDRsGUIDs[_Index]).c_str()]->Mutex->unlock();
	}

	for (size_t _Index = 0; _Index < BoundContext->CubeTextureSDRsGUIDs.GetSize(); _Index++)
	{
		bool _Found = false;

		for (size_t _Index2 = 0; _Index2 < _Index; _Index2++)
		{
			if (BoundContext->CubeTextureSDRs[BFW_TO_STRING(BoundContext->CubeTextureSDRsGUIDs[_Index]).c_str()]->Mutex == BoundContext->CubeTextureSDRs[BFW_TO_STRING(BoundContext->CubeTextureSDRsGUIDs[_Index2]).c_str()]->Mutex)
			{
				_Found = true;
				break;
			}
		}

		if (_Found)
		{
			continue;
		}

		BoundContext->CubeTextureSDRs[BFW_TO_STRING(BoundContext->CubeTextureSDRsGUIDs[_Index]).c_str()]->Mutex->unlock();
	}

	for (size_t _Index = 0; _Index < BoundContext->TextureHDRsGUIDs.GetSize(); _Index++)
	{
		bool _Found = false;

		for (size_t _Index2 = 0; _Index2 < _Index; _Index2++)
		{
			if (BoundContext->TextureHDRs[BFW_TO_STRING(BoundContext->TextureHDRsGUIDs[_Index]).c_str()]->Mutex == BoundContext->TextureHDRs[BFW_TO_STRING(BoundContext->TextureHDRsGUIDs[_Index2]).c_str()]->Mutex)
			{
				_Found = true;
				break;
			}
		}

		if (_Found)
		{
			continue;
		}

		BoundContext->TextureHDRs[BFW_TO_STRING(BoundContext->TextureHDRsGUIDs[_Index]).c_str()]->Mutex->unlock();
	}

	for (size_t _Index = 0; _Index < BoundContext->TextureSDRsGUIDs.GetSize(); _Index++)
	{
		bool _Found = false;

		for (size_t _Index2 = 0; _Index2 < _Index; _Index2++)
		{
			if (BoundContext->TextureSDRs[BFW_TO_STRING(BoundContext->TextureSDRsGUIDs[_Index]).c_str()]->Mutex == BoundContext->TextureSDRs[BFW_TO_STRING(BoundContext->TextureSDRsGUIDs[_Index2]).c_str()]->Mutex)
			{
				_Found = true;
				break;
			}
		}

		if (_Found)
		{
			continue;
		}

		BoundContext->TextureSDRs[BFW_TO_STRING(BoundContext->TextureSDRsGUIDs[_Index]).c_str()]->Mutex->unlock();
	}

	BoundFBO->Mutex->unlock();

	BoundProgram->Mutex->unlock();

	for (size_t _Index = 0; _Index < BoundContext->UniformBufferBindings.GetSize(); _Index++)
	{
		bool _Found = false;

		for (size_t _Index2 = 0; _Index2 < _Index; _Index2++)
		{
			if (BoundContext->UniformBufferBindings[_Index]->Mutex == BoundContext->UniformBufferBindings[_Index2]->Mutex)
			{
				_Found = true;
				break;
			}
		}

		if (_Found)
		{
			continue;
		}

		BoundContext->UniformBufferBindings[_Index]->Mutex->unlock();
	}

	if ((IBOStorage*)(BoundVAO->IBO))
	{
		BoundVAO->IBO->Mutex->unlock();
	}

	for (size_t _Index = 0; _Index < BoundVAO->VBOs.GetSize(); _Index++)
	{
		bool _Found = false;

		for (size_t _Index2 = 0; _Index2 < _Index; _Index2++)
		{
			if (BoundVAO->VBOs[_Index]->Mutex == BoundVAO->VBOs[_Index2]->Mutex)
			{
				_Found = true;
				break;
			}
		}

		if (_Found)
		{
			continue;
		}

		BoundVAO->VBOs[_Index]->Mutex->unlock();
	}

	BoundVAO->Mutex->unlock();

	BoundContext->Mutex->unlock();

	ShareGroupsMutex->unlock();
}

void BFW::Rasterizer::Driver::DrawElements(const uint8_t _ShapeType, const size_t _Count, const void* _Indices, const size_t _InstanceCount)
{
	if (!(ContextStorage*)(BoundContext))
	{
		LastError = true;
		return;
	}

	if (!(VAOStorage*)(BoundVAO))
	{
		LastError = true;
		return;
	}

	if (!(ProgramStorage*)(BoundProgram))
	{
		LastError = true;
		return;
	}

	if (!(FBOStorage*)(BoundFBO))
	{
		LastError = true;
		return;
	}

	ShareGroupsMutex->lock();

	BoundContext->Mutex->lock();

	BoundVAO->Mutex->lock();

	for (size_t _Index = 0; _Index < BoundVAO->VBOs.GetSize(); _Index++)
	{
		bool _Found = false;

		for (size_t _Index2 = 0; _Index2 < _Index; _Index2++)
		{
			if (BoundVAO->VBOs[_Index]->Mutex == BoundVAO->VBOs[_Index2]->Mutex)
			{
				_Found = true;
				break;
			}
		}

		if (_Found)
		{
			continue;
		}

		BoundVAO->VBOs[_Index]->Mutex->lock();
	}

	if ((IBOStorage*)(BoundVAO->IBO))
	{
		BoundVAO->IBO->Mutex->lock();
	}

	for (size_t _Index = 0; _Index < BoundContext->UniformBufferBindings.GetSize(); _Index++)
	{
		bool _Found = false;

		for (size_t _Index2 = 0; _Index2 < _Index; _Index2++)
		{
			if (BoundContext->UniformBufferBindings[_Index]->Mutex == BoundContext->UniformBufferBindings[_Index2]->Mutex)
			{
				_Found = true;
				break;
			}
		}

		if (_Found)
		{
			continue;
		}

		BoundContext->UniformBufferBindings[_Index]->Mutex->lock();
	}

	BoundProgram->Mutex->lock();

	BoundFBO->Mutex->lock();

	for (size_t _Index = 0; _Index < BoundContext->TextureSDRsGUIDs.GetSize(); _Index++)
	{
		bool _Found = false;

		for (size_t _Index2 = 0; _Index2 < _Index; _Index2++)
		{
			if (BoundContext->TextureSDRs[BFW_TO_STRING(BoundContext->TextureSDRsGUIDs[_Index]).c_str()]->Mutex == BoundContext->TextureSDRs[BFW_TO_STRING(BoundContext->TextureSDRsGUIDs[_Index2]).c_str()]->Mutex)
			{
				_Found = true;
				break;
			}
		}

		if (_Found)
		{
			continue;
		}

		BoundContext->TextureSDRs[BFW_TO_STRING(BoundContext->TextureSDRsGUIDs[_Index]).c_str()]->Mutex->lock();
	}

	for (size_t _Index = 0; _Index < BoundContext->TextureHDRsGUIDs.GetSize(); _Index++)
	{
		bool _Found = false;

		for (size_t _Index2 = 0; _Index2 < _Index; _Index2++)
		{
			if (BoundContext->TextureHDRs[BFW_TO_STRING(BoundContext->TextureHDRsGUIDs[_Index]).c_str()]->Mutex == BoundContext->TextureHDRs[BFW_TO_STRING(BoundContext->TextureHDRsGUIDs[_Index2]).c_str()]->Mutex)
			{
				_Found = true;
				break;
			}
		}

		if (_Found)
		{
			continue;
		}

		BoundContext->TextureHDRs[BFW_TO_STRING(BoundContext->TextureHDRsGUIDs[_Index]).c_str()]->Mutex->lock();
	}

	for (size_t _Index = 0; _Index < BoundContext->CubeTextureSDRsGUIDs.GetSize(); _Index++)
	{
		bool _Found = false;

		for (size_t _Index2 = 0; _Index2 < _Index; _Index2++)
		{
			if (BoundContext->CubeTextureSDRs[BFW_TO_STRING(BoundContext->CubeTextureSDRsGUIDs[_Index]).c_str()]->Mutex == BoundContext->CubeTextureSDRs[BFW_TO_STRING(BoundContext->CubeTextureSDRsGUIDs[_Index2]).c_str()]->Mutex)
			{
				_Found = true;
				break;
			}
		}

		if (_Found)
		{
			continue;
		}

		BoundContext->CubeTextureSDRs[BFW_TO_STRING(BoundContext->CubeTextureSDRsGUIDs[_Index]).c_str()]->Mutex->lock();
	}

	for (size_t _Index = 0; _Index < BoundContext->CubeTextureHDRsGUIDs.GetSize(); _Index++)
	{
		bool _Found = false;

		for (size_t _Index2 = 0; _Index2 < _Index; _Index2++)
		{
			if (BoundContext->CubeTextureHDRs[BFW_TO_STRING(BoundContext->CubeTextureHDRsGUIDs[_Index]).c_str()]->Mutex == BoundContext->CubeTextureHDRs[BFW_TO_STRING(BoundContext->CubeTextureHDRsGUIDs[_Index2]).c_str()]->Mutex)
			{
				_Found = true;
				break;
			}
		}

		if (_Found)
		{
			continue;
		}

		BoundContext->CubeTextureHDRs[BFW_TO_STRING(BoundContext->CubeTextureHDRsGUIDs[_Index]).c_str()]->Mutex->lock();
	}

	BoundContext->Data->DrawElements(_ShapeType, _Count, _Indices, _InstanceCount, *BoundVAO->Data, *BoundProgram->Data, *BoundFBO->Data, ShareGroups);

	for (size_t _Index = 0; _Index < BoundContext->CubeTextureHDRsGUIDs.GetSize(); _Index++)
	{
		bool _Found = false;

		for (size_t _Index2 = 0; _Index2 < _Index; _Index2++)
		{
			if (BoundContext->CubeTextureHDRs[BFW_TO_STRING(BoundContext->CubeTextureHDRsGUIDs[_Index]).c_str()]->Mutex == BoundContext->CubeTextureHDRs[BFW_TO_STRING(BoundContext->CubeTextureHDRsGUIDs[_Index2]).c_str()]->Mutex)
			{
				_Found = true;
				break;
			}
		}

		if (_Found)
		{
			continue;
		}

		BoundContext->CubeTextureHDRs[BFW_TO_STRING(BoundContext->CubeTextureHDRsGUIDs[_Index]).c_str()]->Mutex->unlock();
	}

	for (size_t _Index = 0; _Index < BoundContext->CubeTextureSDRsGUIDs.GetSize(); _Index++)
	{
		bool _Found = false;

		for (size_t _Index2 = 0; _Index2 < _Index; _Index2++)
		{
			if (BoundContext->CubeTextureSDRs[BFW_TO_STRING(BoundContext->CubeTextureSDRsGUIDs[_Index]).c_str()]->Mutex == BoundContext->CubeTextureSDRs[BFW_TO_STRING(BoundContext->CubeTextureSDRsGUIDs[_Index2]).c_str()]->Mutex)
			{
				_Found = true;
				break;
			}
		}

		if (_Found)
		{
			continue;
		}

		BoundContext->CubeTextureSDRs[BFW_TO_STRING(BoundContext->CubeTextureSDRsGUIDs[_Index]).c_str()]->Mutex->unlock();
	}

	for (size_t _Index = 0; _Index < BoundContext->TextureHDRsGUIDs.GetSize(); _Index++)
	{
		bool _Found = false;

		for (size_t _Index2 = 0; _Index2 < _Index; _Index2++)
		{
			if (BoundContext->TextureHDRs[BFW_TO_STRING(BoundContext->TextureHDRsGUIDs[_Index]).c_str()]->Mutex == BoundContext->TextureHDRs[BFW_TO_STRING(BoundContext->TextureHDRsGUIDs[_Index2]).c_str()]->Mutex)
			{
				_Found = true;
				break;
			}
		}

		if (_Found)
		{
			continue;
		}

		BoundContext->TextureHDRs[BFW_TO_STRING(BoundContext->TextureHDRsGUIDs[_Index]).c_str()]->Mutex->unlock();
	}

	for (size_t _Index = 0; _Index < BoundContext->TextureSDRsGUIDs.GetSize(); _Index++)
	{
		bool _Found = false;

		for (size_t _Index2 = 0; _Index2 < _Index; _Index2++)
		{
			if (BoundContext->TextureSDRs[BFW_TO_STRING(BoundContext->TextureSDRsGUIDs[_Index]).c_str()]->Mutex == BoundContext->TextureSDRs[BFW_TO_STRING(BoundContext->TextureSDRsGUIDs[_Index2]).c_str()]->Mutex)
			{
				_Found = true;
				break;
			}
		}

		if (_Found)
		{
			continue;
		}

		BoundContext->TextureSDRs[BFW_TO_STRING(BoundContext->TextureSDRsGUIDs[_Index]).c_str()]->Mutex->unlock();
	}

	BoundFBO->Mutex->unlock();

	BoundProgram->Mutex->unlock();

	for (size_t _Index = 0; _Index < BoundContext->UniformBufferBindings.GetSize(); _Index++)
	{
		bool _Found = false;

		for (size_t _Index2 = 0; _Index2 < _Index; _Index2++)
		{
			if (BoundContext->UniformBufferBindings[_Index]->Mutex == BoundContext->UniformBufferBindings[_Index2]->Mutex)
			{
				_Found = true;
				break;
			}
		}

		if (_Found)
		{
			continue;
		}

		BoundContext->UniformBufferBindings[_Index]->Mutex->unlock();
	}

	if ((IBOStorage*)(BoundVAO->IBO))
	{
		BoundVAO->IBO->Mutex->unlock();
	}

	for (size_t _Index = 0; _Index < BoundVAO->VBOs.GetSize(); _Index++)
	{
		bool _Found = false;

		for (size_t _Index2 = 0; _Index2 < _Index; _Index2++)
		{
			if (BoundVAO->VBOs[_Index]->Mutex == BoundVAO->VBOs[_Index2]->Mutex)
			{
				_Found = true;
				break;
			}
		}

		if (_Found)
		{
			continue;
		}

		BoundVAO->VBOs[_Index]->Mutex->unlock();
	}

	BoundVAO->Mutex->unlock();

	BoundContext->Mutex->unlock();

	ShareGroupsMutex->unlock();
}

void BFW::Rasterizer::Driver::SetClearColorValue(const float _XVal, const float _YVal, const float _ZVal, const float _WVal)
{
	if (!(ContextStorage*)(BoundContext))
	{
		LastError = true;
		return;
	}

	BoundContext->Mutex->lock();
	BoundContext->Data->SetClearColorValue(_XVal, _YVal, _ZVal, _WVal);
	BoundContext->Mutex->unlock();
}

void BFW::Rasterizer::Driver::SetClearDepthValue(const float _ClearDepthValue)
{
	if (!(ContextStorage*)(BoundContext))
	{
		LastError = true;
		return;
	}

	BoundContext->Mutex->lock();
	BoundContext->Data->SetClearDepthValue(_ClearDepthValue);
	BoundContext->Mutex->unlock();
}

void BFW::Rasterizer::Driver::SetViewPort(const intptr_t _ViewPortX, const intptr_t _ViewPortY, const size_t _ViewPortWidth, const size_t _ViewPortHeight)
{
	if (!(ContextStorage*)(BoundContext))
	{
		LastError = true;
		return;
	}

	BoundContext->Mutex->lock();
	BoundContext->Data->SetViewPort(_ViewPortX, _ViewPortY, _ViewPortWidth, _ViewPortHeight);
	BoundContext->Mutex->unlock();
}

const bool BFW::Rasterizer::Driver::SetCullingType(const uint8_t _CullingType)
{
	if (!(ContextStorage*)(BoundContext))
	{
		LastError = true;
		return false;
	}

	BoundContext->Mutex->lock();
	bool _Result = BoundContext->Data->SetCullingType(_CullingType);
	BoundContext->Mutex->unlock();

	return _Result;
}

const bool BFW::Rasterizer::Driver::SetDepthTestingType(const uint8_t _DepthTestingType)
{
	if (!(ContextStorage*)(BoundContext))
	{
		LastError = true;
		return false;
	}

	BoundContext->Mutex->lock();
	bool _Result = BoundContext->Data->SetDepthTestingType(_DepthTestingType);
	BoundContext->Mutex->unlock();

	return _Result;
}

const bool BFW::Rasterizer::Driver::SetBlendingType(const uint8_t _BlendingType)
{
	if (!(ContextStorage*)(BoundContext))
	{
		LastError = true;
		return false;
	}

	BoundContext->Mutex->lock();
	bool _Result = BoundContext->Data->SetBlendingType(_BlendingType);
	BoundContext->Mutex->unlock();

	return _Result;
}

void BFW::Rasterizer::Driver::SetPointSize(const float _PointSize)
{
	if (!(ContextStorage*)(BoundContext))
	{
		LastError = true;
		return;
	}

	BoundContext->Mutex->lock();
	BoundContext->Data->SetPointSize(_PointSize);
	BoundContext->Mutex->unlock();
}

void BFW::Rasterizer::Driver::SetLineWidth(const float _LineWidth)
{
	if (!(ContextStorage*)(BoundContext))
	{
		LastError = true;
		return;
	}

	BoundContext->Mutex->lock();
	BoundContext->Data->SetLineWidth(_LineWidth);
	BoundContext->Mutex->unlock();
}

void BFW::Rasterizer::Driver::SetTextureSDRGUID(const uint64_t _Texture, const uint64_t _GUID)
{
	if (!(ContextStorage*)(BoundContext) || !_GUID)
	{
		LastError = true;
		return;
	}

	if (!_Texture)
	{
		BoundContext->Mutex->lock();

		BoundContext->TextureSDRs.Erase(BFW_TO_STRING(_GUID).c_str());
		for (size_t _Index = 0; _Index < BoundContext->TextureSDRsGUIDs.GetSize(); _Index++)
		{
			if (BoundContext->TextureSDRsGUIDs[_Index] == _GUID)
			{
				BoundContext->TextureSDRsGUIDs.Erase(_Index);
				break;
			}
		}

		BoundContext->Data->SetTextureGUID(nullptr, _GUID);

		BoundContext->Mutex->unlock();

		return;
	}

	TextureSDRsMutex->lock();

	SharedPointer<TextureSDRStorage>* _TextureSDR = TextureSDRs.GetData(BFW_TO_STRING(_Texture).c_str());

	if (!_TextureSDR || !(*_TextureSDR)->CheckContextOwnership((ContextStorage*)(BoundContext), ShareGroups))
	{
		TextureSDRsMutex->unlock();
		LastError = true;
		return;
	}

	BoundContext->Mutex->lock();

	BoundContext->TextureSDRs.Push(BFW_TO_STRING(_GUID).c_str(), *_TextureSDR);

	bool _Found = false;

	for (size_t _Index = 0; _Index < BoundContext->TextureSDRsGUIDs.GetSize(); _Index++)
	{
		if (BoundContext->TextureSDRsGUIDs[_Index] == _GUID)
		{
			_Found = true;
			break;
		}
	}

	if (!_Found)
	{
		BoundContext->TextureSDRsGUIDs.PushBack(_GUID);
	}

	BoundContext->Data->SetTextureGUID((*_TextureSDR)->Data, _GUID);

	BoundContext->Mutex->unlock();

	TextureSDRsMutex->unlock();
}

void BFW::Rasterizer::Driver::SetTextureHDRGUID(const uint64_t _Texture, const uint64_t _GUID)
{
	if (!(ContextStorage*)(BoundContext) || !_GUID)
	{
		LastError = true;
		return;
	}

	if (!_Texture)
	{
		BoundContext->Mutex->lock();

		BoundContext->TextureHDRs.Erase(BFW_TO_STRING(_GUID).c_str());
		for (size_t _Index = 0; _Index < BoundContext->TextureHDRsGUIDs.GetSize(); _Index++)
		{
			if (BoundContext->TextureHDRsGUIDs[_Index] == _GUID)
			{
				BoundContext->TextureHDRsGUIDs.Erase(_Index);
				break;
			}
		}

		BoundContext->Data->SetTextureGUID(nullptr, _GUID);

		BoundContext->Mutex->unlock();

		return;
	}

	TextureHDRsMutex->lock();

	SharedPointer<TextureHDRStorage>* _TextureHDR = TextureHDRs.GetData(BFW_TO_STRING(_Texture).c_str());

	if (!_TextureHDR || !(*_TextureHDR)->CheckContextOwnership((ContextStorage*)(BoundContext), ShareGroups))
	{
		TextureHDRsMutex->unlock();
		LastError = true;
		return;
	}

	BoundContext->Mutex->lock();

	BoundContext->TextureHDRs.Push(BFW_TO_STRING(_GUID).c_str(), *_TextureHDR);

	bool _Found = false;

	for (size_t _Index = 0; _Index < BoundContext->TextureHDRsGUIDs.GetSize(); _Index++)
	{
		if (BoundContext->TextureHDRsGUIDs[_Index] == _GUID)
		{
			_Found = true;
			break;
		}
	}

	if (!_Found)
	{
		BoundContext->TextureHDRsGUIDs.PushBack(_GUID);
	}

	BoundContext->Data->SetTextureGUID((*_TextureHDR)->Data, _GUID);

	BoundContext->Mutex->unlock();

	TextureHDRsMutex->unlock();
}

void BFW::Rasterizer::Driver::SetCubeTextureSDRGUID(const uint64_t _Texture, const uint64_t _GUID)
{
	if (!(ContextStorage*)(BoundContext) || !_GUID)
	{
		LastError = true;
		return;
	}

	if (!_Texture)
	{
		BoundContext->Mutex->lock();

		BoundContext->CubeTextureSDRs.Erase(BFW_TO_STRING(_GUID).c_str());
		for (size_t _Index = 0; _Index < BoundContext->CubeTextureSDRsGUIDs.GetSize(); _Index++)
		{
			if (BoundContext->CubeTextureSDRsGUIDs[_Index] == _GUID)
			{
				BoundContext->CubeTextureSDRsGUIDs.Erase(_Index);
				break;
			}
		}

		BoundContext->Data->SetCubeTextureGUID(nullptr, _GUID);

		BoundContext->Mutex->unlock();

		return;
	}

	CubeTextureSDRsMutex->lock();

	SharedPointer<CubeTextureSDRStorage>* _CubeTextureSDR = CubeTextureSDRs.GetData(BFW_TO_STRING(_Texture).c_str());

	if (!_CubeTextureSDR || !(*_CubeTextureSDR)->CheckContextOwnership((ContextStorage*)(BoundContext), ShareGroups))
	{
		CubeTextureSDRsMutex->unlock();
		LastError = true;
		return;
	}

	BoundContext->Mutex->lock();

	BoundContext->CubeTextureSDRs.Push(BFW_TO_STRING(_GUID).c_str(), *_CubeTextureSDR);

	bool _Found = false;

	for (size_t _Index = 0; _Index < BoundContext->CubeTextureSDRsGUIDs.GetSize(); _Index++)
	{
		if (BoundContext->CubeTextureSDRsGUIDs[_Index] == _GUID)
		{
			_Found = true;
			break;
		}
	}

	if (!_Found)
	{
		BoundContext->CubeTextureSDRsGUIDs.PushBack(_GUID);
	}

	BoundContext->Data->SetCubeTextureGUID((*_CubeTextureSDR)->Data, _GUID);

	BoundContext->Mutex->unlock();

	CubeTextureSDRsMutex->unlock();
}

void BFW::Rasterizer::Driver::SetCubeTextureHDRGUID(const uint64_t _Texture, const uint64_t _GUID)
{
	if (!(ContextStorage*)(BoundContext) || !_GUID)
	{
		LastError = true;
		return;
	}

	if (!_Texture)
	{
		BoundContext->Mutex->lock();

		BoundContext->CubeTextureHDRs.Erase(BFW_TO_STRING(_GUID).c_str());
		for (size_t _Index = 0; _Index < BoundContext->CubeTextureHDRsGUIDs.GetSize(); _Index++)
		{
			if (BoundContext->CubeTextureHDRsGUIDs[_Index] == _GUID)
			{
				BoundContext->CubeTextureHDRsGUIDs.Erase(_Index);
				break;
			}
		}

		BoundContext->Data->SetCubeTextureGUID(nullptr, _GUID);

		BoundContext->Mutex->unlock();

		return;
	}

	CubeTextureHDRsMutex->lock();

	SharedPointer<CubeTextureHDRStorage>* _CubeTextureHDR = CubeTextureHDRs.GetData(BFW_TO_STRING(_Texture).c_str());

	if (!_CubeTextureHDR || !(*_CubeTextureHDR)->CheckContextOwnership((ContextStorage*)(BoundContext), ShareGroups))
	{
		CubeTextureHDRsMutex->unlock();
		LastError = true;
		return;
	}

	BoundContext->Mutex->lock();

	BoundContext->CubeTextureHDRs.Push(BFW_TO_STRING(_GUID).c_str(), *_CubeTextureHDR);

	bool _Found = false;

	for (size_t _Index = 0; _Index < BoundContext->CubeTextureHDRsGUIDs.GetSize(); _Index++)
	{
		if (BoundContext->CubeTextureHDRsGUIDs[_Index] == _GUID)
		{
			_Found = true;
			break;
		}
	}

	if (!_Found)
	{
		BoundContext->CubeTextureHDRsGUIDs.PushBack(_GUID);
	}

	BoundContext->Data->SetCubeTextureGUID((*_CubeTextureHDR)->Data, _GUID);

	BoundContext->Mutex->unlock();

	CubeTextureHDRsMutex->unlock();
}

void BFW::Rasterizer::Driver::SetUniformBufferBinding(const size_t _Slot, const uint64_t _UniformBufferBinding, const size_t _UniformBufferBindingOffset, const size_t _UniformBufferBindingSize)
{
	if (!(ContextStorage*)(BoundContext))
	{
		LastError = true;
		return;
	}

	if (!_UniformBufferBinding)
	{
		BoundContext->Mutex->lock();

		BoundContext->Data->SetUniformBufferBinding(_Slot, nullptr, _UniformBufferBindingOffset, _UniformBufferBindingSize);

		if (LastError)
		{
			BoundContext->Mutex->unlock();
			return;
		}

		size_t _CurrentSize = BoundContext->UniformBufferBindings.GetSize();

		BoundContext->UniformBufferBindings.Reserve(_Slot + 1);

		for (size_t _Index = _CurrentSize; _Index < _Slot + 1; _Index++)
		{
			BoundContext->UniformBufferBindings.PushBack(SharedPointer<UBOStorage>());
		}

		BoundContext->UniformBufferBindings[_Slot] = SharedPointer<UBOStorage>();

		while (BoundContext->UniformBufferBindings.GetSize() && (UBOStorage*)(BoundContext->UniformBufferBindings[BoundContext->UniformBufferBindings.GetSize() - 1]) == nullptr)
		{
			BoundContext->UniformBufferBindings.Erase(BoundContext->UniformBufferBindings.GetSize() - 1);
		}

		BoundContext->Mutex->unlock();

		return;
	}

	UBOsMutex->lock();

	SharedPointer<UBOStorage>* _UBO = UBOs.GetData(BFW_TO_STRING(_UniformBufferBinding).c_str());

	if (!_UBO || !(*_UBO)->CheckContextOwnership((ContextStorage*)(BoundContext), ShareGroups))
	{
		UBOsMutex->unlock();
		LastError = true;
		return;
	}

	BoundContext->Mutex->lock();

	BoundContext->Data->SetUniformBufferBinding(_Slot, (*_UBO)->Data, _UniformBufferBindingOffset, _UniformBufferBindingSize);

	if (LastError)
	{
		BoundContext->Mutex->unlock();
		UBOsMutex->unlock();
		return;
	}

	size_t _CurrentSize = BoundContext->UniformBufferBindings.GetSize();

	BoundContext->UniformBufferBindings.Reserve(_Slot + 1);

	for (size_t _Index = _CurrentSize; _Index < _Slot + 1; _Index++)
	{
		BoundContext->UniformBufferBindings.PushBack(SharedPointer<UBOStorage>());
	}

	BoundContext->UniformBufferBindings[_Slot] = *_UBO;

	while (BoundContext->UniformBufferBindings.GetSize() && (UBOStorage*)(BoundContext->UniformBufferBindings[BoundContext->UniformBufferBindings.GetSize() - 1]) == nullptr)
	{
		BoundContext->UniformBufferBindings.Erase(BoundContext->UniformBufferBindings.GetSize() - 1);
	}

	BoundContext->Mutex->unlock();

	UBOsMutex->unlock();
}

BFW::Rasterizer::Driver& BFW::Rasterizer::Driver::GetInstance()
{
	static Driver _Driver;
	return _Driver;
}

const bool BFW::Rasterizer::Driver::GetLastError()
{
	if ((ContextStorage*)(BoundContext) == nullptr)
	{
		return true;
	}

	bool _Result = LastError;
	LastError = false;
	return _Result;
}

BFW::Rasterizer::Driver::Driver() :
	VBOsMutex(new std::mutex()), VBOs(), VBOsGUIDs(),
	IBOsMutex(new std::mutex()), IBOs(), IBOsGUIDs(),
	UBOsMutex(new std::mutex()), UBOs(), UBOsGUIDs(),
	VAOsMutex(new std::mutex()), VAOs(), VAOsGUIDs(),
	ProgramsMutex(new std::mutex()), Programs(), ProgramsGUIDs(),
	TextureSDRsMutex(new std::mutex()), TextureSDRs(), TextureSDRsGUIDs(),
	TextureHDRsMutex(new std::mutex()), TextureHDRs(), TextureHDRsGUIDs(),
	CubeTextureSDRsMutex(new std::mutex()), CubeTextureSDRs(), CubeTextureSDRsGUIDs(),
	CubeTextureHDRsMutex(new std::mutex()), CubeTextureHDRs(), CubeTextureHDRsGUIDs(),
	FBOsMutex(new std::mutex()), FBOs(), FBOsGUIDs(),
	ContextsMutex(new std::mutex()), Contexts(), ContextsGUIDs(),
	ShareGroupsMutex(new std::mutex()), ShareGroups()
{
	if (!VBOsMutex || !IBOsMutex || !UBOsMutex || !VAOsMutex || !ProgramsMutex || !TextureSDRsMutex || !TextureHDRsMutex || !CubeTextureSDRsMutex || !CubeTextureHDRsMutex || !FBOsMutex || !ContextsMutex || !ShareGroupsMutex)
	{
		delete VBOsMutex;
		VBOsMutex = nullptr;
		delete IBOsMutex;
		IBOsMutex = nullptr;
		delete UBOsMutex;
		UBOsMutex = nullptr;
		delete VAOsMutex;
		VAOsMutex = nullptr;
		delete ProgramsMutex;
		ProgramsMutex = nullptr;
		delete TextureSDRsMutex;
		TextureSDRsMutex = nullptr;
		delete TextureHDRsMutex;
		TextureHDRsMutex = nullptr;
		delete CubeTextureSDRsMutex;
		CubeTextureSDRsMutex = nullptr;
		delete CubeTextureHDRsMutex;
		CubeTextureHDRsMutex = nullptr;
		delete FBOsMutex;
		FBOsMutex = nullptr;
		delete ContextsMutex;
		ContextsMutex = nullptr;
		delete ShareGroupsMutex;
		ShareGroupsMutex = nullptr;

		throw nullptr;
	}
}

BFW::Rasterizer::Driver::~Driver()
{
	Vector<Vector<uint64_t>> _GUIDs = { VBOsGUIDs, IBOsGUIDs, UBOsGUIDs, VAOsGUIDs, ProgramsGUIDs, TextureSDRsGUIDs, TextureHDRsGUIDs, CubeTextureSDRsGUIDs, CubeTextureHDRsGUIDs, FBOsGUIDs, ContextsGUIDs };

	for (size_t _Type = 0; _Type < _GUIDs.GetSize(); _Type++)
	{
		for (size_t _Index = 0; _Index < _GUIDs[_Type].GetSize(); _Index++)
		{
			GUID::Release(_GUIDs[_Type][_Index]);
		}
	}

	delete VBOsMutex;
	delete IBOsMutex;
	delete UBOsMutex;
	delete VAOsMutex;
	delete ProgramsMutex;
	delete TextureSDRsMutex;
	delete TextureHDRsMutex;
	delete CubeTextureSDRsMutex;
	delete CubeTextureHDRsMutex;
	delete FBOsMutex;
	delete ContextsMutex;
	delete ShareGroupsMutex;
}

#ifdef __GNUC__

#pragma GCC diagnostic pop

#endif
