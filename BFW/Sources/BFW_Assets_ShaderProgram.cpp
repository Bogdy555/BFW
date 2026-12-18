#include "../Headers/BFW.hpp"



static const bool ShaderProgramLoadPath(const BFW_CHAR_TYPE* _Path, const BFW_CHAR_TYPE* _CurrentPath, BFW_STRING_TYPE& _Name)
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



#if defined BFW_WINDOWS_PLATFORM || defined BFW_LINUX_PLATFORM

BFW::Assets::ShaderProgram::ShaderProgram() : VertexGLSL(BFW_STRING_PREFIX("")), FragmentGLSL(BFW_STRING_PREFIX("")), GeometryGLSL(BFW_STRING_PREFIX("")), UniformBlocks(), UniformBlockBindings(), Program(), ManagerPtr(nullptr)
{

}

BFW::Assets::ShaderProgram::ShaderProgram(const ShaderProgram& _Other) : VertexGLSL(BFW_STRING_PREFIX("")), FragmentGLSL(BFW_STRING_PREFIX("")), GeometryGLSL(BFW_STRING_PREFIX("")), UniformBlocks(), UniformBlockBindings(), Program(), ManagerPtr(nullptr)
{
	if (_Other.Program.CheckCreated())
	{
		SharedPointer<FileContent> _VS = _Other.ManagerPtr->GetGLSL(_Other.VertexGLSL.c_str());

#ifdef BFW_WINDOWS_PLATFORM

		if (!(FileContent*)(_VS))
		{
			size_t _Id = 0;
			BFW_STRING_STREAM_TYPE _Stream(_Other.VertexGLSL);

			if ((_Stream >> _Id) && _Stream.eof())
			{
				_VS = _Other.ManagerPtr->GetResourceGLSL(_Id);
			}
		}

#endif

		if (!(FileContent*)(_VS))
		{
			throw nullptr;
		}

		SharedPointer<FileContent> _FS = _Other.ManagerPtr->GetGLSL(_Other.FragmentGLSL.c_str());

#ifdef BFW_WINDOWS_PLATFORM

		if (!(FileContent*)(_FS))
		{
			size_t _Id = 0;
			BFW_STRING_STREAM_TYPE _Stream(_Other.FragmentGLSL);

			if ((_Stream >> _Id) && _Stream.eof())
			{
				_FS = _Other.ManagerPtr->GetResourceGLSL(_Id);
			}
		}

#endif

		if (!(FileContent*)(_FS))
		{
			throw nullptr;
		}

		SharedPointer<FileContent> _GS = _Other.ManagerPtr->GetGLSL(_Other.GeometryGLSL.c_str());

#ifdef BFW_WINDOWS_PLATFORM

		if (!(FileContent*)(_GS))
		{
			size_t _Id = 0;
			BFW_STRING_STREAM_TYPE _Stream(_Other.GeometryGLSL);

			if ((_Stream >> _Id) && _Stream.eof())
			{
				_GS = _Other.ManagerPtr->GetResourceGLSL(_Id);
			}
		}

#endif

		if (!(FileContent*)(_GS) || !_GS->GetData())
		{
			Vector<BFW_STRING_TYPE_A> _Errors;

			if (!Program.Create((const BFW_CHAR_TYPE_A*)(_VS->GetData()), (const BFW_CHAR_TYPE_A*)(_FS->GetData()), _Other.UniformBlocks, _Other.UniformBlockBindings, _Errors))
			{
				throw nullptr;
			}
		}
		else
		{
			Vector<BFW_STRING_TYPE_A> _Errors;

			if (!Program.Create((const BFW_CHAR_TYPE_A*)(_VS->GetData()), (const BFW_CHAR_TYPE_A*)(_FS->GetData()), _Other.UniformBlocks, _Other.UniformBlockBindings, _Errors, (const BFW_CHAR_TYPE_A*)(_GS->GetData())))
			{
				throw nullptr;
			}
		}
	}

	VertexGLSL = _Other.VertexGLSL;
	FragmentGLSL = _Other.FragmentGLSL;
	GeometryGLSL = _Other.GeometryGLSL;
	UniformBlocks = _Other.UniformBlocks;
	UniformBlockBindings = _Other.UniformBlockBindings;
	ManagerPtr = _Other.ManagerPtr;
}

BFW::Assets::ShaderProgram::ShaderProgram(ShaderProgram&& _Other) noexcept : VertexGLSL(_Other.VertexGLSL), FragmentGLSL(_Other.FragmentGLSL), GeometryGLSL(_Other.GeometryGLSL), UniformBlocks((Vector<BFW_STRING_TYPE_A>&&)(_Other.UniformBlocks)), UniformBlockBindings((Vector<size_t>&&)(_Other.UniformBlockBindings)), Program((Graphics::Program&&)(_Other.Program)), ManagerPtr(_Other.ManagerPtr)
{
	_Other.VertexGLSL = BFW_STRING_PREFIX("");
	_Other.FragmentGLSL = BFW_STRING_PREFIX("");
	_Other.GeometryGLSL = BFW_STRING_PREFIX("");
	_Other.ManagerPtr = nullptr;
}

BFW::Assets::ShaderProgram::~ShaderProgram()
{
	Destroy();
}

const bool BFW::Assets::ShaderProgram::Load(const FileContent& _FileContent, const BFW_CHAR_TYPE* _Path, const BFW_CHAR_TYPE* _CurrentPath)
{
	Destroy();

	if (_Path != nullptr && _CurrentPath != nullptr && ((std::filesystem::exists(_Path) && !std::filesystem::is_regular_file(_Path)) || !std::filesystem::is_directory(_CurrentPath)))
	{
		return false;
	}

	Json _Config;

	if (!_Config.Load(_FileContent))
	{
		return false;
	}

	if (_Config.GetType() != _ObjectJsonType ||
		_Config.GetObjectData().Tags.GetSize() != 4 ||
		_Config.GetObjectData().Tags[0] != "VertexShader" ||
		_Config.GetObjectData().Tags[1] != "FragmentShader" ||
		_Config.GetObjectData().Tags[2] != "GeometryShader" ||
		_Config.GetObjectData().Tags[3] != "UniformBlocks" ||
		_Config.GetObjectData().Object.GetSize() != 4 ||
		_Config.GetObjectData().Object[0].GetType() != _StringJsonType ||
		_Config.GetObjectData().Object[1].GetType() != _StringJsonType ||
		_Config.GetObjectData().Object[2].GetType() != _StringJsonType ||
		_Config.GetObjectData().Object[3].GetType() != _ArrayJsonType ||
		_Config.GetObjectData().Object[0].GetString().size() == 0 ||
		_Config.GetObjectData().Object[1].GetString().size() == 0)
	{
		return false;
	}

	Vector<Json>& _UniformBlocksArray = _Config.GetObjectData().Object[3].GetArray();

	for (size_t _Index = 0; _Index < _UniformBlocksArray.GetSize(); _Index++)
	{
		if (_UniformBlocksArray[_Index].GetType() != _ObjectJsonType ||
			_UniformBlocksArray[_Index].GetObjectData().Tags.GetSize() != 2 ||
			_UniformBlocksArray[_Index].GetObjectData().Tags[0] != "Name" ||
			_UniformBlocksArray[_Index].GetObjectData().Tags[1] != "Slot" ||
			_UniformBlocksArray[_Index].GetObjectData().Object.GetSize() != 2 ||
			_UniformBlocksArray[_Index].GetObjectData().Object[0].GetType() != _StringJsonType ||
			_UniformBlocksArray[_Index].GetObjectData().Object[1].GetType() != _NumberJsonType ||
			_UniformBlocksArray[_Index].GetObjectData().Object[0].GetString().size() == 0 ||
			_UniformBlocksArray[_Index].GetObjectData().Object[1].GetNumber() < 0.0f ||
			_UniformBlocksArray[_Index].GetObjectData().Object[1].GetNumber() > std::numeric_limits<size_t>::max() ||
			floorf(_UniformBlocksArray[_Index].GetObjectData().Object[1].GetNumber()) != _UniformBlocksArray[_Index].GetObjectData().Object[1].GetNumber())
		{
			Destroy();
			return false;
		}

		UniformBlocks.PushBack(_UniformBlocksArray[_Index].GetObjectData().Object[0].GetString());
		UniformBlockBindings.PushBack((size_t)(floorf(_UniformBlocksArray[_Index].GetObjectData().Object[1].GetNumber())));
	}

	bool _Error = false;

	VertexGLSL = BFW_UTF8_TO_MACHINE(_Config.GetObjectData().Object[0].GetString(), &_Error);

	if (_Error || !VertexGLSL.size())
	{
		Destroy();
		return false;
	}

	if (!ShaderProgramLoadPath(_Path, _CurrentPath, VertexGLSL))
	{
		Destroy();
		return false;
	}

	FragmentGLSL = BFW_UTF8_TO_MACHINE(_Config.GetObjectData().Object[1].GetString(), &_Error);

	if (_Error || !FragmentGLSL.size())
	{
		Destroy();
		return false;
	}

	if (!ShaderProgramLoadPath(_Path, _CurrentPath, FragmentGLSL))
	{
		Destroy();
		return false;
	}

	GeometryGLSL = BFW_UTF8_TO_MACHINE(_Config.GetObjectData().Object[2].GetString(), &_Error);

	if (_Error)
	{
		Destroy();
		return false;
	}

	if (GeometryGLSL.size() && !ShaderProgramLoadPath(_Path, _CurrentPath, GeometryGLSL))
	{
		Destroy();
		return false;
	}

	return true;
}

void BFW::Assets::ShaderProgram::Destroy()
{
	VertexGLSL = BFW_STRING_PREFIX("");
	FragmentGLSL = BFW_STRING_PREFIX("");
	GeometryGLSL = BFW_STRING_PREFIX("");
	UniformBlocks = Vector<BFW_STRING_TYPE_A>();
	UniformBlockBindings = Vector<size_t>();
	Program.Destroy();
	ManagerPtr = nullptr;
}

const bool BFW::Assets::ShaderProgram::CreateProgram(const Manager& _Manager, Vector<BFW_STRING_TYPE_A>& _Errors)
{
	SharedPointer<FileContent> _VS = _Manager.GetGLSL(VertexGLSL.c_str());

#ifdef BFW_WINDOWS_PLATFORM

	if (!(FileContent*)(_VS))
	{
		size_t _Id = 0;
		BFW_STRING_STREAM_TYPE _Stream(VertexGLSL);

		if ((_Stream >> _Id) && _Stream.eof())
		{
			_VS = _Manager.GetResourceGLSL(_Id);
		}
	}

#endif

	if (!(FileContent*)(_VS))
	{
		return false;
	}

	SharedPointer<FileContent> _FS = _Manager.GetGLSL(FragmentGLSL.c_str());

#ifdef BFW_WINDOWS_PLATFORM

	if (!(FileContent*)(_FS))
	{
		size_t _Id = 0;
		BFW_STRING_STREAM_TYPE _Stream(FragmentGLSL);

		if ((_Stream >> _Id) && _Stream.eof())
		{
			_FS = _Manager.GetResourceGLSL(_Id);
		}
	}

#endif

	if (!(FileContent*)(_FS))
	{
		return false;
	}

	SharedPointer<FileContent> _GS = _Manager.GetGLSL(GeometryGLSL.c_str());

#ifdef BFW_WINDOWS_PLATFORM

	if (!(FileContent*)(_GS))
	{
		size_t _Id = 0;
		BFW_STRING_STREAM_TYPE _Stream(GeometryGLSL);

		if ((_Stream >> _Id) && _Stream.eof())
		{
			_GS = _Manager.GetResourceGLSL(_Id);
		}
	}

#endif

	Graphics::Program _Program;

	if (!(FileContent*)(_GS) || !_GS->GetData())
	{
		if (!_Program.Create((const BFW_CHAR_TYPE_A*)(_VS->GetData()), (const BFW_CHAR_TYPE_A*)(_FS->GetData()), UniformBlocks, UniformBlockBindings, _Errors))
		{
			return false;
		}
	}
	else
	{
		if (!_Program.Create((const BFW_CHAR_TYPE_A*)(_VS->GetData()), (const BFW_CHAR_TYPE_A*)(_FS->GetData()), UniformBlocks, UniformBlockBindings, _Errors, (const BFW_CHAR_TYPE_A*)(_GS->GetData())))
		{
			return false;
		}
	}

	Program = (Graphics::Program&&)(_Program);
	ManagerPtr = &_Manager;

	return true;
}

const BFW::Assets::FileContent BFW::Assets::ShaderProgram::Save() const
{
	if (VertexGLSL.size() == 0 || FragmentGLSL.size() == 0 || UniformBlocks.GetSize() != UniformBlockBindings.GetSize())
	{
		return FileContent();
	}

	Json _Config;

	_Config.SetObject();

	bool _Error = false;

	_Config.GetObjectData().Tags.PushBack("VertexShader");
	_Config.GetObjectData().Object.EmplaceBack(Json()).SetString(BFW_MACHINE_TO_UTF8(VertexGLSL, &_Error));

	if (_Error)
	{
		return FileContent();
	}

	_Config.GetObjectData().Tags.PushBack("FragmentShader");
	_Config.GetObjectData().Object.EmplaceBack(Json()).SetString(BFW_MACHINE_TO_UTF8(FragmentGLSL, &_Error));

	if (_Error)
	{
		return FileContent();
	}

	_Config.GetObjectData().Tags.PushBack("GeometryShader");
	_Config.GetObjectData().Object.EmplaceBack(Json()).SetString(BFW_MACHINE_TO_UTF8(GeometryGLSL, &_Error));

	if (_Error)
	{
		return FileContent();
	}

	_Config.GetObjectData().Tags.PushBack("UniformBlocks");
	_Config.GetObjectData().Object.EmplaceBack(Json()).SetArray();

	Vector<Json>& _UniformBlocksArray = _Config.GetObjectData().Object[3].GetArray();

	for (size_t _Index = 0; _Index < UniformBlocks.GetSize(); _Index++)
	{
		if (UniformBlocks[_Index].size() == 0)
		{
			return FileContent();
		}

		_UniformBlocksArray.EmplaceBack(Json()).SetObject();

		_UniformBlocksArray[_Index].GetObjectData().Tags.PushBack("Name");
		_UniformBlocksArray[_Index].GetObjectData().Object.EmplaceBack(Json()).SetString(UniformBlocks[_Index]);

		_UniformBlocksArray[_Index].GetObjectData().Tags.PushBack("Slot");
		_UniformBlocksArray[_Index].GetObjectData().Object.EmplaceBack(Json()).SetNumber((float)(UniformBlockBindings[_Index]));
	}

	return _Config.Save();
}

const BFW::Vector<BFW_STRING_TYPE> BFW::Assets::ShaderProgram::GetGLSLs() const
{
	Vector<BFW_STRING_TYPE> _Result;

	if (VertexGLSL.size())
	{
		_Result.PushBack(VertexGLSL);
	}

	if (FragmentGLSL.size())
	{
		_Result.PushBack(FragmentGLSL);
	}

	if (GeometryGLSL.size())
	{
		_Result.PushBack(GeometryGLSL);
	}

	return _Result;
}

BFW::Assets::ShaderProgram& BFW::Assets::ShaderProgram::operator= (const ShaderProgram& _Other)
{
	if (this == &_Other)
	{
		return *this;
	}

	Destroy();

	if (_Other.Program.CheckCreated())
	{
		SharedPointer<FileContent> _VS = _Other.ManagerPtr->GetGLSL(_Other.VertexGLSL.c_str());

#ifdef BFW_WINDOWS_PLATFORM

		if (!(FileContent*)(_VS))
		{
			size_t _Id = 0;
			BFW_STRING_STREAM_TYPE _Stream(_Other.VertexGLSL);

			if ((_Stream >> _Id) && _Stream.eof())
			{
				_VS = _Other.ManagerPtr->GetResourceGLSL(_Id);
			}
		}

#endif

		if (!(FileContent*)(_VS))
		{
			throw nullptr;
		}

		SharedPointer<FileContent> _FS = _Other.ManagerPtr->GetGLSL(_Other.FragmentGLSL.c_str());

#ifdef BFW_WINDOWS_PLATFORM

		if (!(FileContent*)(_FS))
		{
			size_t _Id = 0;
			BFW_STRING_STREAM_TYPE _Stream(_Other.FragmentGLSL);

			if ((_Stream >> _Id) && _Stream.eof())
			{
				_FS = _Other.ManagerPtr->GetResourceGLSL(_Id);
			}
		}

#endif

		if (!(FileContent*)(_FS))
		{
			throw nullptr;
		}

		SharedPointer<FileContent> _GS = _Other.ManagerPtr->GetGLSL(_Other.GeometryGLSL.c_str());

#ifdef BFW_WINDOWS_PLATFORM

		if (!(FileContent*)(_GS))
		{
			size_t _Id = 0;
			BFW_STRING_STREAM_TYPE _Stream(_Other.GeometryGLSL);

			if ((_Stream >> _Id) && _Stream.eof())
			{
				_GS = _Other.ManagerPtr->GetResourceGLSL(_Id);
			}
		}

#endif

		if (!(FileContent*)(_GS) || !_GS->GetData())
		{
			Vector<BFW_STRING_TYPE_A> _Errors;

			if (!Program.Create((const BFW_CHAR_TYPE_A*)(_VS->GetData()), (const BFW_CHAR_TYPE_A*)(_FS->GetData()), _Other.UniformBlocks, _Other.UniformBlockBindings, _Errors))
			{
				throw nullptr;
			}
		}
		else
		{
			Vector<BFW_STRING_TYPE_A> _Errors;

			if (!Program.Create((const BFW_CHAR_TYPE_A*)(_VS->GetData()), (const BFW_CHAR_TYPE_A*)(_FS->GetData()), _Other.UniformBlocks, _Other.UniformBlockBindings, _Errors, (const BFW_CHAR_TYPE_A*)(_GS->GetData())))
			{
				throw nullptr;
			}
		}
	}

	VertexGLSL = _Other.VertexGLSL;
	FragmentGLSL = _Other.FragmentGLSL;
	GeometryGLSL = _Other.GeometryGLSL;
	UniformBlocks = _Other.UniformBlocks;
	UniformBlockBindings = _Other.UniformBlockBindings;
	ManagerPtr = _Other.ManagerPtr;

	return *this;
}

BFW::Assets::ShaderProgram& BFW::Assets::ShaderProgram::operator= (ShaderProgram&& _Other) noexcept
{
	if (this == &_Other)
	{
		return *this;
	}

	Destroy();

	VertexGLSL = _Other.VertexGLSL;
	FragmentGLSL = _Other.FragmentGLSL;
	GeometryGLSL = _Other.GeometryGLSL;
	UniformBlocks = (Vector<BFW_STRING_TYPE_A>&&)(_Other.UniformBlocks);
	UniformBlockBindings = (Vector<size_t>&&)(_Other.UniformBlockBindings);
	Program = (Graphics::Program&&)(_Other.Program);
	ManagerPtr = _Other.ManagerPtr;

	_Other.VertexGLSL = BFW_STRING_PREFIX("");
	_Other.FragmentGLSL = BFW_STRING_PREFIX("");
	_Other.GeometryGLSL = BFW_STRING_PREFIX("");
	_Other.ManagerPtr = nullptr;

	return *this;
}

#endif

#ifdef BFW_ESP32_PLATFORM

BFW::Assets::ShaderProgram::ShaderProgram() : Lib(BFW_STRING_PREFIX("")), NameSpace(BFW_STRING_PREFIX("")), Program()
{

}

BFW::Assets::ShaderProgram::ShaderProgram(const ShaderProgram& _Other) : Lib(BFW_STRING_PREFIX("")), NameSpace(BFW_STRING_PREFIX("")), Program()
{
	Vector<BFW_STRING_TYPE_A> _Errors;

	if (_Other.Program.CheckCreated() && !Program.Create(_Other.Lib.c_str(), _Other.NameSpace.c_str(), _Errors))
	{
		throw nullptr;
	}

	Lib = _Other.Lib;
	NameSpace = _Other.NameSpace;
}

BFW::Assets::ShaderProgram::ShaderProgram(ShaderProgram&& _Other) noexcept : Lib(_Other.Lib), NameSpace(_Other.NameSpace), Program((Graphics::Program&&)(_Other.Program))
{
	_Other.Lib = BFW_STRING_PREFIX("");
	_Other.NameSpace = BFW_STRING_PREFIX("");
}

BFW::Assets::ShaderProgram::~ShaderProgram()
{
	Destroy();
}

const bool BFW::Assets::ShaderProgram::Load(const FileContent& _FileContent, const BFW_CHAR_TYPE* _Path, const BFW_CHAR_TYPE* _CurrentPath)
{
	Destroy();

	if (_Path != nullptr && _CurrentPath != nullptr && ((std::filesystem::exists(_Path) && !std::filesystem::is_regular_file(_Path)) || !std::filesystem::is_directory(_CurrentPath)))
	{
		return false;
	}

	Json _Config;

	if (!_Config.Load(_FileContent))
	{
		return false;
	}

	if (_Config.GetType() != _ObjectJsonType ||
		_Config.GetObjectData().Tags.GetSize() != 2 ||
		_Config.GetObjectData().Tags[0] != "Lib" ||
		_Config.GetObjectData().Tags[1] != "NameSpace" ||
		_Config.GetObjectData().Object.GetSize() != 2 ||
		_Config.GetObjectData().Object[0].GetType() != _StringJsonType ||
		_Config.GetObjectData().Object[1].GetType() != _StringJsonType ||
		_Config.GetObjectData().Object[0].GetString().size() == 0 ||
		_Config.GetObjectData().Object[1].GetString().size() == 0)
	{
		return false;
	}

	bool _Error = false;

	Lib = BFW_UTF8_TO_MACHINE(_Config.GetObjectData().Object[0].GetString(), &_Error);

	if (_Error || !Lib.size())
	{
		Destroy();
		return false;
	}

	if (!ShaderProgramLoadPath(_Path, _CurrentPath, Lib))
	{
		Destroy();
		return false;
	}

	NameSpace = BFW_UTF8_TO_MACHINE(_Config.GetObjectData().Object[1].GetString(), &_Error);

	if (_Error || !NameSpace.size())
	{
		Destroy();
		return false;
	}

	return true;
}

void BFW::Assets::ShaderProgram::Destroy()
{
	Lib = BFW_STRING_PREFIX("");
	NameSpace = BFW_STRING_PREFIX("");
	Program.Destroy();
}

const bool BFW::Assets::ShaderProgram::CreateProgram(const Manager& _Manager, Vector<BFW_STRING_TYPE_A>& _Errors)
{
	if (!Lib.size() || !NameSpace.size())
	{
		return false;
	}

	Graphics::Program _Program;

	bool _Result = _Program.Create(Lib.c_str(), NameSpace.c_str(), _Errors);

	if (!_Result)
	{
		return _Result;
	}

	Program = (Graphics::Program&&)(_Program);

	return _Result;
}

const BFW::Assets::FileContent BFW::Assets::ShaderProgram::Save() const
{
	if (Lib.size() == 0 || NameSpace.size() == 0)
	{
		return FileContent();
	}

	Json _Config;

	_Config.SetObject();

	bool _Error = false;

	_Config.GetObjectData().Tags.PushBack("Lib");
	_Config.GetObjectData().Object.EmplaceBack(Json()).SetString(BFW_MACHINE_TO_UTF8(Lib, &_Error));

	if (_Error)
	{
		return FileContent();
	}

	_Config.GetObjectData().Tags.PushBack("NameSpace");
	_Config.GetObjectData().Object.EmplaceBack(Json()).SetString(BFW_MACHINE_TO_UTF8(NameSpace, &_Error));

	if (_Error)
	{
		return FileContent();
	}

	return _Config.Save();
}

const BFW::Vector<BFW_STRING_TYPE> BFW::Assets::ShaderProgram::GetGLSLs() const
{
	return Vector<BFW_STRING_TYPE>();
}

BFW::Assets::ShaderProgram& BFW::Assets::ShaderProgram::operator= (const ShaderProgram& _Other)
{
	if (this == &_Other)
	{
		return *this;
	}

	Destroy();

	Vector<BFW_STRING_TYPE_A> _Errors;

	if (_Other.Program.CheckCreated() && !Program.Create(_Other.Lib.c_str(), _Other.NameSpace.c_str(), _Errors))
	{
		throw nullptr;
	}

	Lib = _Other.Lib;
	NameSpace = _Other.NameSpace;

	return *this;
}

BFW::Assets::ShaderProgram& BFW::Assets::ShaderProgram::operator= (ShaderProgram&& _Other) noexcept
{
	if (this == &_Other)
	{
		return *this;
	}

	Destroy();

	Lib = _Other.Lib;
	NameSpace = _Other.NameSpace;
	Program = (Graphics::Program&&)(_Other.Program);

	_Other.Lib = BFW_STRING_PREFIX("");
	_Other.NameSpace = BFW_STRING_PREFIX("");

	return *this;
}

#endif
