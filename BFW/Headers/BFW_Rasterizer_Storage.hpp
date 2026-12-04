#ifdef _MSVC_LANG

#pragma warning(disable : 4297)

#endif

#ifdef __GNUC__

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wterminate"

#endif

#ifndef BFW_Rasterizer_Storage_hpp

#define BFW_Rasterizer_Storage_hpp



#include "BFW.hpp"



namespace BFW
{

	namespace Rasterizer
	{

		template <typename T> class Storage
		{

		private:

			using Type = std::remove_const_t<T>;
			using ConstType = std::add_const_t<T>;

		public:

			Storage(ContextStorage* _Owner = nullptr) : Data(new Type), Mutex(new std::mutex), Owner(_Owner)
			{
				if (!Data || !Mutex)
				{
					delete Data;
					Data = nullptr;
					delete Mutex;
					Mutex = nullptr;
					Owner = nullptr;
					throw nullptr;
				}
			}

			Storage(const Storage& _Other) : Data(nullptr), Mutex(nullptr), Owner(nullptr)
			{
				throw nullptr;
			}

			Storage(Storage&& _Other) noexcept : Data(new Type), Mutex(new std::mutex), Owner(nullptr)
			{
				if (!Data || !Mutex)
				{
					delete Data;
					Data = nullptr;
					delete Mutex;
					Mutex = nullptr;
					Owner = nullptr;
					throw nullptr;
				}

				_Other.Mutex->lock();

				*Data = (Type&&)(*_Other.Data);
				Owner = _Other.Owner;

				_Other.Owner = nullptr;

				_Other.Mutex->unlock();
			}

			virtual ~Storage()
			{
				delete Data;
				delete Mutex;
			}

			const bool CheckContextOwnership(const ContextStorage* _BoundContext, const Vector<ShareGroup>& _ShareGroups) const
			{
				if (!Owner || !_BoundContext)
				{
					return false;
				}

				for (size_t _Group = 0; _Group < _ShareGroups.GetSize(); _Group++)
				{
					bool _Found = false;

					for (size_t _Index = 0; _Index < _ShareGroups[_Group].GetSize(); _Index++)
					{
						if ((Storage<Context>*)(Owner)->Data == _ShareGroups[_Group][_Index])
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
						if ((Storage<Context>*)(_BoundContext)->Data == _ShareGroups[_Group][_Index])
						{
							return true;
						}
					}

					break;
				}

				return false;
			}

			Storage& operator= (const Storage& _Other)
			{
				throw nullptr;
			}

			Storage& operator= (Storage&& _Other) noexcept
			{
				if (this == &_Other)
				{
					return *this;
				}

				_Other.Mutex->lock();

				*Data = (Type&&)(*_Other.Data);
				Owner = _Other.Owner;

				_Other.Owner = nullptr;

				_Other.Mutex->unlock();

				return *this;
			}

		protected:

			friend Driver;

			Type* Data;
			std::mutex* Mutex;
			ContextStorage* Owner;

		};

	}

}



#endif

#ifdef __GNUC__

#pragma GCC diagnostic pop

#endif
