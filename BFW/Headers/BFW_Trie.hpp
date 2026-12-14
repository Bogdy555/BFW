#ifndef BFW_Trie_hpp

#define BFW_Trie_hpp



#include "BFW.hpp"



namespace BFW
{

	template <typename T, typename CharT, bool HasCopy> requires (!std::is_const_v<CharT>) class Trie
	{

	private:

		using Type = std::remove_const_t<T>;
		using ConstType = std::add_const_t<T>;

	public:

		Trie() : Id((CharT)('\0')), Data(), Children()
		{

		}

		Trie(const Trie& _Other) requires HasCopy : Id(_Other.Id), Data(_Other.Data), Children(_Other.Children)
		{

		}

		Trie(Trie&& _Other) noexcept : Id(_Other.Id), Data((UniquePointer<Type, HasCopy>&&)(_Other.Data)), Children((Vector<Trie, HasCopy>&&)(_Other.Children))
		{
			_Other.Id = (CharT)('\0');
		}

		~Trie()
		{

		}

		T& Push(const CharT* _Name, ConstType& _Data) requires HasCopy
		{
			if (!_Name)
			{
				throw nullptr;
			}

			if (_Name[0] == (CharT)('\0'))
			{
				Data = UniquePointer<Type, HasCopy>::MakeUnique(_Data);
				return *Data;
			}

			Trie* _Child = nullptr;

			for (size_t _Index = 0; _Index < Children.GetSize(); _Index++)
			{
				if (_Name[0] == Children[_Index].Id)
				{
					_Child = &Children[_Index];
					break;
				}
			}

			if (_Child == nullptr)
			{
				Children.PushBack(Trie());
				_Child = &Children[Children.GetSize() - 1];
				_Child->Id = _Name[0];
			}

			return _Child->Push(_Name + 1, _Data);
		}

		T& Push(const CharT* _Name, const size_t _Length, ConstType& _Data) requires HasCopy
		{
			if (!_Name)
			{
				throw nullptr;
			}

			if (_Length == 0)
			{
				Data = UniquePointer<Type, HasCopy>::MakeUnique(_Data);
				return *Data;
			}

			Trie* _Child = nullptr;

			for (size_t _Index = 0; _Index < Children.GetSize(); _Index++)
			{
				if (_Name[0] == Children[_Index].Id)
				{
					_Child = &Children[_Index];
					break;
				}
			}

			if (_Child == nullptr)
			{
				Children.PushBack(Trie());
				_Child = &Children[Children.GetSize() - 1];
				_Child->Id = _Name[0];
			}

			return _Child->Push(_Name + 1, _Length - 1, _Data);
		}

		T& Emplace(const CharT* _Name, Type&& _Data)
		{
			if (!_Name)
			{
				throw nullptr;
			}

			if (_Name[0] == (CharT)('\0'))
			{
				Data = UniquePointer<Type, HasCopy>::MakeUnique((Type&&)(_Data));
				return *Data;
			}

			Trie* _Child = nullptr;

			for (size_t _Index = 0; _Index < Children.GetSize(); _Index++)
			{
				if (_Name[0] == Children[_Index].Id)
				{
					_Child = &Children[_Index];
					break;
				}
			}

			if (_Child == nullptr)
			{
				Children.EmplaceBack(Trie());
				_Child = &Children[Children.GetSize() - 1];
				_Child->Id = _Name[0];
			}

			return _Child->Emplace(_Name + 1, (Type&&)(_Data));
		}

		T& Emplace(const CharT* _Name, const size_t _Length, Type&& _Data)
		{
			if (!_Name)
			{
				throw nullptr;
			}

			if (_Length == 0)
			{
				Data = UniquePointer<Type, HasCopy>::MakeUnique((Type&&)(_Data));
				return *Data;
			}

			Trie* _Child = nullptr;

			for (size_t _Index = 0; _Index < Children.GetSize(); _Index++)
			{
				if (_Name[0] == Children[_Index].Id)
				{
					_Child = &Children[_Index];
					break;
				}
			}

			if (_Child == nullptr)
			{
				Children.EmplaceBack(Trie());
				_Child = &Children[Children.GetSize() - 1];
				_Child->Id = _Name[0];
			}

			return _Child->Emplace(_Name + 1, _Length - 1, (Type&&)(_Data));
		}

		void Erase(const CharT* _Name)
		{
			if (!_Name)
			{
				throw nullptr;
			}

			if (_Name[0] == (CharT)('\0'))
			{
				Data = UniquePointer<Type, HasCopy>();
				return;
			}

			for (size_t _Index = 0; _Index < Children.GetSize(); _Index++)
			{
				if (_Name[0] == Children[_Index].Id)
				{
					Children[_Index].Erase(_Name + 1);

					if ((Type*)(Children[_Index].Data) == nullptr && Children[_Index].Children.GetSize() == 0)
					{
						Children.Erase(_Index);
					}

					return;
				}
			}
		}

		void Erase(const CharT* _Name, const size_t _Length)
		{
			if (!_Name)
			{
				throw nullptr;
			}

			if (_Length == 0)
			{
				Data = UniquePointer<Type, HasCopy>();
				return;
			}

			for (size_t _Index = 0; _Index < Children.GetSize(); _Index++)
			{
				if (_Name[0] == Children[_Index].Id)
				{
					Children[_Index].Erase(_Name + 1, _Length - 1);

					if ((Type*)(Children[_Index].Data) == nullptr && Children[_Index].Children.GetSize() == 0)
					{
						Children.Erase(_Index);
					}

					return;
				}
			}
		}

		void Clear()
		{
			Id = (CharT)('\0');
			Data = UniquePointer<Type, HasCopy>();
			Children.Clear();
		}

		Type* GetData(const CharT* _Name) requires (!std::is_const_v<T>)
		{
			if (!_Name)
			{
				throw nullptr;
			}

			if (_Name[0] == (CharT)('\0'))
			{
				return Data.GetData();
			}

			for (size_t _Index = 0; _Index < Children.GetSize(); _Index++)
			{
				if (_Name[0] == Children[_Index].Id)
				{
					return Children[_Index].GetData(_Name + 1);
				}
			}

			return nullptr;
		}

		Type* GetData(const CharT* _Name, const size_t _Length) requires (!std::is_const_v<T>)
		{
			if (!_Name)
			{
				throw nullptr;
			}

			if (_Length == 0)
			{
				return Data.GetData();
			}

			for (size_t _Index = 0; _Index < Children.GetSize(); _Index++)
			{
				if (_Name[0] == Children[_Index].Id)
				{
					return Children[_Index].GetData(_Name + 1, _Length - 1);
				}
			}

			return nullptr;
		}

		ConstType* GetData(const CharT* _Name) const
		{
			if (!_Name)
			{
				throw nullptr;
			}

			if (_Name[0] == (CharT)('\0'))
			{
				return Data.GetData();
			}

			for (size_t _Index = 0; _Index < Children.GetSize(); _Index++)
			{
				if (_Name[0] == Children[_Index].Id)
				{
					return Children[_Index].GetData(_Name + 1);
				}
			}

			return nullptr;
		}

		ConstType* GetData(const CharT* _Name, const size_t _Length) const
		{
			if (!_Name)
			{
				throw nullptr;
			}

			if (_Length == 0)
			{
				return Data.GetData();
			}

			for (size_t _Index = 0; _Index < Children.GetSize(); _Index++)
			{
				if (_Name[0] == Children[_Index].Id)
				{
					return Children[_Index].GetData(_Name + 1, _Length - 1);
				}
			}

			return nullptr;
		}

		Type& operator[] (const CharT* _Name) requires (!std::is_const_v<T>)
		{
			Type* _Result = GetData(_Name);

			if (!_Result)
			{
				throw nullptr;
			}

			return *_Result;
		}

		ConstType& operator[] (const CharT* _Name) const
		{
			ConstType* _Result = GetData(_Name);

			if (!_Result)
			{
				throw nullptr;
			}

			return *_Result;
		}

		Trie& operator= (const Trie& _Other) requires HasCopy
		{
			if (this == &_Other)
			{
				return *this;
			}

			Id = _Other.Id;
			Data = _Other.Data;
			Children = _Other.Children;

			return *this;
		}

		Trie& operator= (Trie&& _Other) noexcept
		{
			if (this == &_Other)
			{
				return *this;
			}

			Id = _Other.Id;
			Data = (UniquePointer<Type, HasCopy>&&)(_Other.Data);
			Children = (Vector<Trie, HasCopy>&&)(_Other.Children);

			_Other.Id = (CharT)('\0');

			return *this;
		}

	private:

		CharT Id;
		UniquePointer<Type, HasCopy> Data;
		Vector<Trie, HasCopy> Children;

	};

}



#endif
