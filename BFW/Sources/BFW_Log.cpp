#include "../Headers/BFW.hpp"



static std::mutex Mutex;

BFW_DEBUG_CALL(static std::mutex LoggingFileMutex);

BFW_DEBUG_CALL(static std::mutex ProfilingFileMutex);
BFW_DEBUG_CALL(static BFW::Assets::Json ProfilingJson);
BFW_DEBUG_CALL(static uint64_t ProfilingStart = 0);

#ifdef BFW_WINDOWS_PLATFORM

static HANDLE ConsoleHandle = INVALID_HANDLE_VALUE;
static uint16_t DefaultAttribute = BFW::Log::_TxtWhiteAttribute | BFW::Log::_BkgBlackAttribute;

#endif

static std::mutex InfoMutex;
static BFW::Vector<BFW_STRING_TYPE> Infos;
static std::mutex WarningMutex;
static BFW::Vector<BFW_STRING_TYPE> Warnings;
static std::mutex ErrorMutex;
static BFW::Vector<BFW_STRING_TYPE> Errors;



BFW_API std::mutex* BFW::Log::Mutex = &::Mutex;

BFW_DEBUG_CALL(std::ofstream BFW_API BFW::Log::LoggingFile);
BFW_DEBUG_CALL(BFW_API std::mutex* BFW::Log::LoggingFileMutex = &::LoggingFileMutex);

BFW_DEBUG_CALL(std::ofstream BFW_API BFW::Log::ProfilingFile);
BFW_DEBUG_CALL(BFW_API std::mutex* BFW::Log::ProfilingFileMutex = &::ProfilingFileMutex);
BFW_DEBUG_CALL(BFW_API BFW::Assets::Json* BFW::Log::ProfilingJson = &::ProfilingJson);
BFW_DEBUG_CALL(BFW_API const uint64_t& BFW::Log::ProfilingStart = ::ProfilingStart);



#if defined BFW_WINDOWS_PLATFORM || defined BFW_LINUX_PLATFORM

#ifdef BFW_WINDOWS_PLATFORM

const bool BFW_API BFW::Log::Init()
{
	if (ConsoleHandle != INVALID_HANDLE_VALUE)
	{
		return true;
	}

	ConsoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);

	if (ConsoleHandle == INVALID_HANDLE_VALUE)
	{
		return false;
	}

	CONSOLE_SCREEN_BUFFER_INFO _ConsoleInfo = { 0 };

	if (!GetConsoleScreenBufferInfo(ConsoleHandle, &_ConsoleInfo))
	{
		CloseHandle(ConsoleHandle);
		ConsoleHandle = INVALID_HANDLE_VALUE;
		return false;
	}

	DefaultAttribute = _ConsoleInfo.wAttributes;

	BFW_DEBUG_CALL(uint64_t _TimeStamp = Time::GetTimeStamp());

	BFW_DEBUG_CALL(LoggingFile.open(BFW_STRING_TYPE(BFW_STRING_PREFIX("./BFW_Log_LoggingFile ")) + BFW_TO_STRING(_TimeStamp) + BFW_STRING_PREFIX(".txt"), std::ios::binary));

	BFW_DEBUG_CALL(ProfilingFile.open(BFW_STRING_TYPE(BFW_STRING_PREFIX("./BFW_Log_ProfilingFile ")) + BFW_TO_STRING(_TimeStamp) + BFW_STRING_PREFIX(".json"), std::ios::binary));
	BFW_DEBUG_CALL
	(
		ProfilingJson->SetObject();
		ProfilingJson->GetObjectData().Tags.EmplaceBack("displayTimeUnit");
		ProfilingJson->GetObjectData().Object.EmplaceBack(Assets::Json()).SetString("ms");
		ProfilingJson->GetObjectData().Tags.EmplaceBack("traceEvents");
		ProfilingJson->GetObjectData().Object.EmplaceBack(Assets::Json()).SetArray();
	);
	BFW_DEBUG_CALL(::ProfilingStart = _TimeStamp);

	return true;
}

void BFW_API BFW::Log::Stop()
{
	if (ConsoleHandle == INVALID_HANDLE_VALUE)
	{
		return;
	}

	SetConsoleAttribute(DefaultAttribute);
	DefaultAttribute = BFW::Log::_TxtWhiteAttribute | BFW::Log::_BkgBlackAttribute;

	ConsoleHandle = INVALID_HANDLE_VALUE;

	BFW_DEBUG_CALL
	(
		ProfilingJson->Save().Save(ProfilingFile);
		*ProfilingJson = Assets::Json();
		::ProfilingStart = 0;
	);
	BFW_DEBUG_CALL(LoggingFile.close());
	BFW_DEBUG_CALL(ProfilingFile.close());
}

#endif

#ifdef BFW_LINUX_PLATFORM

const bool BFW_API BFW::Log::Init()
{
	BFW_DEBUG_CALL(uint64_t _TimeStamp = Time::GetTimeStamp());

	BFW_DEBUG_CALL(LoggingFile.open(BFW_STRING_TYPE(BFW_STRING_PREFIX("./BFW_Log_LoggingFile ")) + BFW_TO_STRING(_TimeStamp) + BFW_STRING_PREFIX(".txt"), std::ios::binary));

	BFW_DEBUG_CALL(ProfilingFile.open(BFW_STRING_TYPE(BFW_STRING_PREFIX("./BFW_Log_ProfilingFile ")) + BFW_TO_STRING(_TimeStamp) + BFW_STRING_PREFIX(".json"), std::ios::binary));
	BFW_DEBUG_CALL
	(
		ProfilingJson->SetObject();
		ProfilingJson->GetObjectData().Tags.EmplaceBack("displayTimeUnit");
		ProfilingJson->GetObjectData().Object.EmplaceBack(Assets::Json()).SetString("ms");
		ProfilingJson->GetObjectData().Tags.EmplaceBack("traceEvents");
		ProfilingJson->GetObjectData().Object.EmplaceBack(Assets::Json()).SetArray();
	);
	BFW_DEBUG_CALL(::ProfilingStart = _TimeStamp);

	return true;
}

void BFW_API BFW::Log::Stop()
{
	std::wcout << L"\033[0m";

	BFW_DEBUG_CALL
	(
		ProfilingJson->Save().Save(ProfilingFile);
		*ProfilingJson = Assets::Json();
		::ProfilingStart = 0;
	);
	BFW_DEBUG_CALL(LoggingFile.close());
	BFW_DEBUG_CALL(ProfilingFile.close());
}

#endif

#endif

#ifdef BFW_ESP32_PLATFORM

const bool BFW_API BFW::Log::Init(const BFW_STRING_VIEW_TYPE& _SDCardPath)
{
#ifdef BFW_DEBUG

	uint64_t _TimeStamp = Time::GetTimeStamp();

	LoggingFile.open(BFW_STRING_TYPE(_SDCardPath) + BFW_STRING_PREFIX("BFW_Log_LoggingFile ") + BFW_TO_STRING(_TimeStamp) + BFW_STRING_PREFIX(".txt"), std::ios::binary);
	ProfilingFile.open(BFW_STRING_TYPE(_SDCardPath) + BFW_STRING_PREFIX("BFW_Log_ProfilingFile ") + BFW_TO_STRING(_TimeStamp) + BFW_STRING_PREFIX(".json"), std::ios::binary);

	ProfilingJson->SetObject();
	ProfilingJson->GetObjectData().Tags.EmplaceBack("displayTimeUnit");
	ProfilingJson->GetObjectData().Object.EmplaceBack(Assets::Json()).SetString("ms");
	ProfilingJson->GetObjectData().Tags.EmplaceBack("traceEvents");
	ProfilingJson->GetObjectData().Object.EmplaceBack(Assets::Json()).SetArray();

	::ProfilingStart = _TimeStamp;

#endif

	return true;
}

void BFW_API BFW::Log::Stop()
{
#ifdef BFW_DEBUG

	ProfilingJson->Save().Save(ProfilingFile);

	*ProfilingJson = Assets::Json();
	::ProfilingStart = 0;

	LoggingFile.close();
	ProfilingFile.close();

#endif
}

#endif

#ifdef BFW_DEBUG

const bool BFW_API BFW::Log::FlushProfilingJsonToFile()
{
	if (!ProfilingJson->Save().Save(ProfilingFile))
	{
		return false;
	}

	BFW_ESP32_PLATFORM_CALL(BFW_DEBUG_CALL(ProfilingJson->GetObjectData().Object[1].GetArray().Clear()));

	if (!ProfilingFile.flush())
	{
		return false;
	}

	return true;
}

#endif

#if defined BFW_WINDOWS_PLATFORM || defined BFW_LINUX_PLATFORM

#ifdef BFW_WINDOWS_PLATFORM

const bool BFW_API BFW::Log::SetConsoleAttribute(const uint16_t _Attribute)
{
	if (ConsoleHandle == INVALID_HANDLE_VALUE)
	{
		return false;
	}

	return SetConsoleTextAttribute(ConsoleHandle, _Attribute);
}

#endif

#ifdef BFW_LINUX_PLATFORM

const bool BFW_API BFW::Log::SetConsoleAttribute(const uint16_t _Attribute)
{
	const uint16_t _Txt = _Attribute & 0b0000000000001111;
	const uint16_t _Bkg = _Attribute & 0b0000000011110000;

	switch (_Txt)
	{
	case _TxtBlackAttribute:
	{
		std::wcout << L"\033[38;2;0;0;0m";
		break;
	}
	case _TxtBlueAttribute:
	{
		std::wcout << L"\033[38;2;0;0;255m";
		break;
	}
	case _TxtGreenAttribute:
	{
		std::wcout << L"\033[38;2;0;255;0m";
		break;
	}
	case _TxtAquaAttribute:
	{
		std::wcout << L"\033[38;2;0;255;255m";
		break;
	}
	case _TxtRedAttribute:
	{
		std::wcout << L"\033[38;2;255;0;0m";
		break;
	}
	case _TxtPurpleAttribute:
	{
		std::wcout << L"\033[38;2;255;0;255m";
		break;
	}
	case _TxtYellowAttribute:
	{
		std::wcout << L"\033[38;2;255;255;0m";
		break;
	}
	case _TxtLightGrayAttribute:
	{
		std::wcout << L"\033[38;2;169;169;169m";
		break;
	}
	case _TxtGrayAttribute:
	{
		std::wcout << L"\033[38;2;84;84;84m";
		break;
	}
	case _TxtLightBlueAttribute:
	{
		std::wcout << L"\033[38;2;127;127;255m";
		break;
	}
	case _TxtLightGreenAttribute:
	{
		std::wcout << L"\033[38;2;127;255;127m";
		break;
	}
	case _TxtTurquoiseAttribute:
	{
		std::wcout << L"\033[38;2;127;255;255m";
		break;
	}
	case _TxtPinkAttribute:
	{
		std::wcout << L"\033[38;2;255;127;127m";
		break;
	}
	case _TxtLightPurpleAttribute:
	{
		std::wcout << L"\033[38;2;255;127;255m";
		break;
	}
	case _TxtLightYellowAttribute:
	{
		std::wcout << L"\033[38;2;255;255;127m";
		break;
	}
	case _TxtWhiteAttribute:
	{
		std::wcout << L"\033[38;2;255;255;255m";
		break;
	}
	default:
	{
		std::wcout << L"\033[38;2;255;255;255m";
		break;
	}
	}

	switch (_Bkg)
	{
	case _BkgBlackAttribute:
	{
		std::wcout << L"\033[48;2;0;0;0m";
		break;
	}
	case _BkgBlueAttribute:
	{
		std::wcout << L"\033[48;2;0;0;255m";
		break;
	}
	case _BkgGreenAttribute:
	{
		std::wcout << L"\033[48;2;0;255;0m";
		break;
	}
	case _BkgAquaAttribute:
	{
		std::wcout << L"\033[48;2;0;255;255m";
		break;
	}
	case _BkgRedAttribute:
	{
		std::wcout << L"\033[48;2;255;0;0m";
		break;
	}
	case _BkgPurpleAttribute:
	{
		std::wcout << L"\033[48;2;255;0;255m";
		break;
	}
	case _BkgYellowAttribute:
	{
		std::wcout << L"\033[48;2;255;255;0m";
		break;
	}
	case _BkgLightGrayAttribute:
	{
		std::wcout << L"\033[48;2;169;169;169m";
		break;
	}
	case _BkgGrayAttribute:
	{
		std::wcout << L"\033[48;2;84;84;84m";
		break;
	}
	case _BkgLightBlueAttribute:
	{
		std::wcout << L"\033[48;2;127;127;255m";
		break;
	}
	case _BkgLightGreenAttribute:
	{
		std::wcout << L"\033[48;2;127;255;127m";
		break;
	}
	case _BkgTurquoiseAttribute:
	{
		std::wcout << L"\033[48;2;127;255;255m";
		break;
	}
	case _BkgPinkAttribute:
	{
		std::wcout << L"\033[48;2;255;127;127m";
		break;
	}
	case _BkgLightPurpleAttribute:
	{
		std::wcout << L"\033[48;2;255;127;255m";
		break;
	}
	case _BkgLightYellowAttribute:
	{
		std::wcout << L"\033[48;2;255;255;127m";
		break;
	}
	case _BkgWhiteAttribute:
	{
		std::wcout << L"\033[48;2;255;255;255m";
		break;
	}
	default:
	{
		std::wcout << L"\033[48;2;255;255;255m";
		break;
	}
	}

	return true;
}

#endif

#endif

#ifdef BFW_WINDOWS_PLATFORM

const bool BFW_API BFW::Log::GetConsoleAttribute(uint16_t& _Attribute)
{
	if (ConsoleHandle == INVALID_HANDLE_VALUE)
	{
		return false;
	}

	CONSOLE_SCREEN_BUFFER_INFO _ConsoleInfo = { 0 };

	if (!GetConsoleScreenBufferInfo(ConsoleHandle, &_ConsoleInfo))
	{
		return false;
	}

	_Attribute = _ConsoleInfo.wAttributes;

	return true;
}

const HANDLE BFW_API BFW::Log::GetConsoleHandle()
{
	return ConsoleHandle;
}

const uint16_t BFW_API BFW::Log::GetDefaultAttribute()
{
	return DefaultAttribute;
}

#endif

void BFW_API BFW::Log::Info(const BFW_STRING_VIEW_TYPE& _Text)
{
	InfoMutex.lock();
	Infos.PushBack(BFW_STRING_TYPE(_Text));
	InfoMutex.unlock();
}

void BFW_API BFW::Log::Warning(const BFW_STRING_VIEW_TYPE& _Text)
{
	WarningMutex.lock();
	Warnings.PushBack(BFW_STRING_TYPE(_Text));
	WarningMutex.unlock();
}

void BFW_API BFW::Log::Error(const BFW_STRING_VIEW_TYPE& _Text)
{
	ErrorMutex.lock();
	Errors.PushBack(BFW_STRING_TYPE(_Text));
	ErrorMutex.unlock();
}

const BFW::Vector<BFW_STRING_TYPE> BFW_API BFW::Log::GetInfos()
{
	BFW::Vector<BFW_STRING_TYPE> _Result;

	InfoMutex.lock();
	_Result = Infos;
	InfoMutex.unlock();

	return _Result;
}

const BFW::Vector<BFW_STRING_TYPE> BFW_API BFW::Log::GetWarnings()
{
	BFW::Vector<BFW_STRING_TYPE> _Result;

	WarningMutex.lock();
	_Result = Warnings;
	WarningMutex.unlock();

	return _Result;
}

const BFW::Vector<BFW_STRING_TYPE> BFW_API BFW::Log::GetErrors()
{
	BFW::Vector<BFW_STRING_TYPE> _Result;

	ErrorMutex.lock();
	_Result = Errors;
	ErrorMutex.unlock();

	return _Result;
}

void BFW_API BFW::Log::Info(const BFW_STRING_VIEW_TYPE& _Text)
{
	InfoMutex.lock();
	Infos.Clear();
	InfoMutex.unlock();
}

void BFW_API BFW::Log::Warning(const BFW_STRING_VIEW_TYPE& _Text)
{
	WarningMutex.lock();
	Warnings.Clear();
	WarningMutex.unlock();
}

void BFW_API BFW::Log::Error(const BFW_STRING_VIEW_TYPE& _Text)
{
	ErrorMutex.lock();
	Errors.Clear();
	ErrorMutex.unlock();
}
