#ifndef BFW_Templates_hpp

#define BFW_Templates_hpp



#include "BFW.hpp"



#include "BFW_Vector.hpp"

#include "BFW_SmartPointers.hpp"

#include "BFW_Trie.hpp"

#include "BFW_Heap.hpp"

#include "BFW_Animation.hpp"

#include "BFW_Rasterizer_Storage.hpp"



#if defined BFW_BUILD_DYNAMIC || defined BFW_LINK_DYNAMIC



#ifdef BFW_WINDOWS_PLATFORM

struct BFW_API std::_Container_base12;
BFW_EXTERN template struct BFW_API std::char_traits<BFW_CHAR_TYPE_A>;
BFW_EXTERN template class BFW_API std::allocator<BFW_CHAR_TYPE_A>;
BFW_EXTERN template struct BFW_API std::_Simple_types<BFW_CHAR_TYPE_A>;
union BFW_API std::_String_val<std::_Simple_types<BFW_CHAR_TYPE_A>>::_Bxty;
BFW_EXTERN template class BFW_API std::_String_val<std::_Simple_types<BFW_CHAR_TYPE_A>>;
BFW_EXTERN template class BFW_API std::_Compressed_pair<std::allocator<BFW_CHAR_TYPE_A>, std::_String_val<std::_Simple_types<BFW_CHAR_TYPE_A>>, true>;
BFW_EXTERN template class BFW_API std::basic_string<BFW_CHAR_TYPE_A, std::char_traits<BFW_CHAR_TYPE_A>, std::allocator<BFW_CHAR_TYPE_A>>;
BFW_EXTERN template struct BFW_API std::char_traits<BFW_CHAR_TYPE_W>;
BFW_EXTERN template class BFW_API std::allocator<BFW_CHAR_TYPE_W>;
BFW_EXTERN template struct BFW_API std::_Simple_types<BFW_CHAR_TYPE_W>;
union BFW_API std::_String_val<std::_Simple_types<BFW_CHAR_TYPE_W>>::_Bxty;
BFW_EXTERN template class BFW_API std::_String_val<std::_Simple_types<BFW_CHAR_TYPE_W>>;
BFW_EXTERN template class BFW_API std::_Compressed_pair<std::allocator<BFW_CHAR_TYPE_W>, std::_String_val<std::_Simple_types<BFW_CHAR_TYPE_W>>, true>;
BFW_EXTERN template class BFW_API std::basic_string<BFW_CHAR_TYPE_W, std::char_traits<BFW_CHAR_TYPE_W>, std::allocator<BFW_CHAR_TYPE_W>>;

BFW_EXTERN template class BFW_API std::mersenne_twister_engine<uint32_t, 32, 624, 397, 31, 2567483615, 11, 4294967295, 7, 2636928640, 15, 4022730752, 18, 1812433253>;
BFW_EXTERN template class BFW_API std::mersenne_twister_engine<uint64_t, 64, 312, 156, 31, 13043109905998158313, 29, 6148914691236517205, 17, 8202884508482404352, 37, 18444473444759240704, 43, 6364136223846793005>;

BFW_EXTERN template class BFW_API std::chrono::duration<std::chrono::system_clock::rep, std::chrono::system_clock::period>;
BFW_EXTERN template class BFW_API std::chrono::time_point<std::chrono::system_clock>;

#endif



BFW_EXTERN template class BFW_API BFW::Vector<bool>;
BFW_EXTERN template class BFW_API BFW::Vector<float>;
BFW_EXTERN template class BFW_API BFW::Vector<void*>;
BFW_EXTERN template class BFW_API BFW::Vector<int8_t>;
BFW_EXTERN template class BFW_API BFW::Vector<uint8_t>;
BFW_EXTERN template class BFW_API BFW::Vector<int16_t>;
BFW_EXTERN template class BFW_API BFW::Vector<uint16_t>;
BFW_EXTERN template class BFW_API BFW::Vector<int32_t>;
BFW_EXTERN template class BFW_API BFW::Vector<uint32_t>;
BFW_EXTERN template class BFW_API BFW::Vector<int64_t>;
BFW_EXTERN template class BFW_API BFW::Vector<uint64_t>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW_CHAR_TYPE_A>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW_CHAR_TYPE_W>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW_STRING_TYPE_A>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW_STRING_TYPE_W>;

#ifdef BFW_WINDOWS_PLATFORM

BFW_EXTERN template class BFW_API BFW::Vector<intptr_t>;
BFW_EXTERN template class BFW_API BFW::Vector<size_t>;

#endif

BFW_EXTERN template class BFW_API BFW::UniquePointer<bool>;
BFW_EXTERN template class BFW_API BFW::UniquePointer<float>;
BFW_EXTERN template class BFW_API BFW::UniquePointer<void*>;
BFW_EXTERN template class BFW_API BFW::UniquePointer<int8_t>;
BFW_EXTERN template class BFW_API BFW::UniquePointer<uint8_t>;
BFW_EXTERN template class BFW_API BFW::UniquePointer<int16_t>;
BFW_EXTERN template class BFW_API BFW::UniquePointer<uint16_t>;
BFW_EXTERN template class BFW_API BFW::UniquePointer<int32_t>;
BFW_EXTERN template class BFW_API BFW::UniquePointer<uint32_t>;
BFW_EXTERN template class BFW_API BFW::UniquePointer<int64_t>;
BFW_EXTERN template class BFW_API BFW::UniquePointer<uint64_t>;
BFW_EXTERN template class BFW_API BFW::UniquePointer<BFW_CHAR_TYPE_A>;
BFW_EXTERN template class BFW_API BFW::UniquePointer<BFW_CHAR_TYPE_W>;
BFW_EXTERN template class BFW_API BFW::UniquePointer<BFW_STRING_TYPE_A>;
BFW_EXTERN template class BFW_API BFW::UniquePointer<BFW_STRING_TYPE_W>;

#ifdef BFW_WINDOWS_PLATFORM

BFW_EXTERN template class BFW_API BFW::UniquePointer<intptr_t>;
BFW_EXTERN template class BFW_API BFW::UniquePointer<size_t>;

#endif

BFW_EXTERN template class BFW_API BFW::Vector<BFW::Trie<bool, BFW_CHAR_TYPE_A>>;
BFW_EXTERN template class BFW_API BFW::Trie<bool, BFW_CHAR_TYPE_A>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW::Trie<float, BFW_CHAR_TYPE_A>>;
BFW_EXTERN template class BFW_API BFW::Trie<float, BFW_CHAR_TYPE_A>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW::Trie<void*, BFW_CHAR_TYPE_A>>;
BFW_EXTERN template class BFW_API BFW::Trie<void*, BFW_CHAR_TYPE_A>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW::Trie<int8_t, BFW_CHAR_TYPE_A>>;
BFW_EXTERN template class BFW_API BFW::Trie<int8_t, BFW_CHAR_TYPE_A>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW::Trie<uint8_t, BFW_CHAR_TYPE_A>>;
BFW_EXTERN template class BFW_API BFW::Trie<uint8_t, BFW_CHAR_TYPE_A>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW::Trie<int16_t, BFW_CHAR_TYPE_A>>;
BFW_EXTERN template class BFW_API BFW::Trie<int16_t, BFW_CHAR_TYPE_A>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW::Trie<uint16_t, BFW_CHAR_TYPE_A>>;
BFW_EXTERN template class BFW_API BFW::Trie<uint16_t, BFW_CHAR_TYPE_A>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW::Trie<int32_t, BFW_CHAR_TYPE_A>>;
BFW_EXTERN template class BFW_API BFW::Trie<int32_t, BFW_CHAR_TYPE_A>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW::Trie<uint32_t, BFW_CHAR_TYPE_A>>;
BFW_EXTERN template class BFW_API BFW::Trie<uint32_t, BFW_CHAR_TYPE_A>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW::Trie<int64_t, BFW_CHAR_TYPE_A>>;
BFW_EXTERN template class BFW_API BFW::Trie<int64_t, BFW_CHAR_TYPE_A>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW::Trie<uint64_t, BFW_CHAR_TYPE_A>>;
BFW_EXTERN template class BFW_API BFW::Trie<uint64_t, BFW_CHAR_TYPE_A>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW::Trie<BFW_CHAR_TYPE_A, BFW_CHAR_TYPE_A>>;
BFW_EXTERN template class BFW_API BFW::Trie<BFW_CHAR_TYPE_A, BFW_CHAR_TYPE_A>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW::Trie<BFW_CHAR_TYPE_W, BFW_CHAR_TYPE_A>>;
BFW_EXTERN template class BFW_API BFW::Trie<BFW_CHAR_TYPE_W, BFW_CHAR_TYPE_A>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW::Trie<BFW_STRING_TYPE_A, BFW_CHAR_TYPE_A>>;
BFW_EXTERN template class BFW_API BFW::Trie<BFW_STRING_TYPE_A, BFW_CHAR_TYPE_A>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW::Trie<BFW_STRING_TYPE_W, BFW_CHAR_TYPE_A>>;
BFW_EXTERN template class BFW_API BFW::Trie<BFW_STRING_TYPE_W, BFW_CHAR_TYPE_A>;

#ifdef BFW_WINDOWS_PLATFORM

BFW_EXTERN template class BFW_API BFW::Vector<BFW::Trie<intptr_t, BFW_CHAR_TYPE_A>>;
BFW_EXTERN template class BFW_API BFW::Trie<intptr_t, BFW_CHAR_TYPE_A>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW::Trie<size_t, BFW_CHAR_TYPE_A>>;
BFW_EXTERN template class BFW_API BFW::Trie<size_t, BFW_CHAR_TYPE_A>;

#endif

BFW_EXTERN template class BFW_API BFW::Vector<BFW::Trie<bool, BFW_CHAR_TYPE_W>>;
BFW_EXTERN template class BFW_API BFW::Trie<bool, BFW_CHAR_TYPE_W>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW::Trie<float, BFW_CHAR_TYPE_W>>;
BFW_EXTERN template class BFW_API BFW::Trie<float, BFW_CHAR_TYPE_W>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW::Trie<void*, BFW_CHAR_TYPE_W>>;
BFW_EXTERN template class BFW_API BFW::Trie<void*, BFW_CHAR_TYPE_W>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW::Trie<int8_t, BFW_CHAR_TYPE_W>>;
BFW_EXTERN template class BFW_API BFW::Trie<int8_t, BFW_CHAR_TYPE_W>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW::Trie<uint8_t, BFW_CHAR_TYPE_W>>;
BFW_EXTERN template class BFW_API BFW::Trie<uint8_t, BFW_CHAR_TYPE_W>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW::Trie<int16_t, BFW_CHAR_TYPE_W>>;
BFW_EXTERN template class BFW_API BFW::Trie<int16_t, BFW_CHAR_TYPE_W>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW::Trie<uint16_t, BFW_CHAR_TYPE_W>>;
BFW_EXTERN template class BFW_API BFW::Trie<uint16_t, BFW_CHAR_TYPE_W>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW::Trie<int32_t, BFW_CHAR_TYPE_W>>;
BFW_EXTERN template class BFW_API BFW::Trie<int32_t, BFW_CHAR_TYPE_W>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW::Trie<uint32_t, BFW_CHAR_TYPE_W>>;
BFW_EXTERN template class BFW_API BFW::Trie<uint32_t, BFW_CHAR_TYPE_W>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW::Trie<int64_t, BFW_CHAR_TYPE_W>>;
BFW_EXTERN template class BFW_API BFW::Trie<int64_t, BFW_CHAR_TYPE_W>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW::Trie<uint64_t, BFW_CHAR_TYPE_W>>;
BFW_EXTERN template class BFW_API BFW::Trie<uint64_t, BFW_CHAR_TYPE_W>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW::Trie<BFW_CHAR_TYPE_A, BFW_CHAR_TYPE_W>>;
BFW_EXTERN template class BFW_API BFW::Trie<BFW_CHAR_TYPE_A, BFW_CHAR_TYPE_W>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW::Trie<BFW_CHAR_TYPE_W, BFW_CHAR_TYPE_W>>;
BFW_EXTERN template class BFW_API BFW::Trie<BFW_CHAR_TYPE_W, BFW_CHAR_TYPE_W>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW::Trie<BFW_STRING_TYPE_A, BFW_CHAR_TYPE_W>>;
BFW_EXTERN template class BFW_API BFW::Trie<BFW_STRING_TYPE_A, BFW_CHAR_TYPE_W>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW::Trie<BFW_STRING_TYPE_W, BFW_CHAR_TYPE_W>>;
BFW_EXTERN template class BFW_API BFW::Trie<BFW_STRING_TYPE_W, BFW_CHAR_TYPE_W>;

#ifdef BFW_WINDOWS_PLATFORM

BFW_EXTERN template class BFW_API BFW::Vector<BFW::Trie<intptr_t, BFW_CHAR_TYPE_W>>;
BFW_EXTERN template class BFW_API BFW::Trie<intptr_t, BFW_CHAR_TYPE_W>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW::Trie<size_t, BFW_CHAR_TYPE_W>>;
BFW_EXTERN template class BFW_API BFW::Trie<size_t, BFW_CHAR_TYPE_W>;

#endif



BFW_EXTERN template class BFW_API BFW::Vector<BFW::Debug::HeapPointer>;



BFW_EXTERN template class BFW_API BFW::Vector<BFW::Rasterizer::VertexArrayEntry>;

BFW_EXTERN template class BFW_API BFW::Vector<BFW::Rasterizer::Vertex>;

BFW_EXTERN template class BFW_API BFW::UniquePointer<BFW::Rasterizer::Uniform>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW::Trie<BFW::Rasterizer::Uniform, BFW_CHAR_TYPE_A>>;
BFW_EXTERN template class BFW_API BFW::Trie<BFW::Rasterizer::Uniform, BFW_CHAR_TYPE_A>;

BFW_EXTERN template class BFW_API BFW::Vector<BFW::Assets::BitMap>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW::Assets::Hdr>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW::Rasterizer::TextureSDR>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW::Rasterizer::TextureHDR>;

BFW_EXTERN template class BFW_API BFW::Vector<const BFW::Rasterizer::UniformBuffer*>;
BFW_EXTERN template class BFW_API BFW::UniquePointer<const BFW::Rasterizer::Texture*>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW::Trie<const BFW::Rasterizer::Texture*>>;
BFW_EXTERN template class BFW_API BFW::Trie<const BFW::Rasterizer::Texture*>;
BFW_EXTERN template class BFW_API BFW::UniquePointer<const BFW::Rasterizer::CubeTexture*>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW::Trie<const BFW::Rasterizer::CubeTexture*>>;
BFW_EXTERN template class BFW_API BFW::Trie<const BFW::Rasterizer::CubeTexture*>;

BFW_EXTERN template class BFW_API BFW::Vector<BFW::Rasterizer::Context*>;

BFW_EXTERN template class BFW_API BFW::Rasterizer::Storage<BFW::Rasterizer::VertexBuffer>;
BFW_EXTERN template class BFW_API BFW::Rasterizer::Storage<BFW::Rasterizer::IndexBuffer>;
BFW_EXTERN template class BFW_API BFW::Rasterizer::Storage<BFW::Rasterizer::UniformBuffer>;
BFW_EXTERN template class BFW_API BFW::Rasterizer::Storage<BFW::Rasterizer::VertexArray>;
BFW_EXTERN template class BFW_API BFW::Rasterizer::Storage<BFW::Rasterizer::Program>;
BFW_EXTERN template class BFW_API BFW::Rasterizer::Storage<BFW::Rasterizer::TextureSDR>;
BFW_EXTERN template class BFW_API BFW::Rasterizer::Storage<BFW::Rasterizer::TextureHDR>;
BFW_EXTERN template class BFW_API BFW::Rasterizer::Storage<BFW::Rasterizer::CubeTextureSDR>;
BFW_EXTERN template class BFW_API BFW::Rasterizer::Storage<BFW::Rasterizer::CubeTextureHDR>;
BFW_EXTERN template class BFW_API BFW::Rasterizer::Storage<BFW::Rasterizer::FrameBuffer>;
BFW_EXTERN template class BFW_API BFW::Rasterizer::Storage<BFW::Rasterizer::Context>;

BFW_EXTERN template class BFW_API BFW::SharedPointer<BFW::Rasterizer::VBOStorage, false>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW::SharedPointer<BFW::Rasterizer::VBOStorage, false>>;
BFW_EXTERN template class BFW_API BFW::SharedPointer<BFW::Rasterizer::IBOStorage, false>;
BFW_EXTERN template class BFW_API BFW::SharedPointer<BFW::Rasterizer::TextureSDRStorage, false>;
BFW_EXTERN template class BFW_API BFW::SharedPointer<BFW::Rasterizer::TextureHDRStorage, false>;
BFW_EXTERN template class BFW_API BFW::SharedPointer<BFW::Rasterizer::CubeTextureSDRStorage, false>;
BFW_EXTERN template class BFW_API BFW::SharedPointer<BFW::Rasterizer::CubeTextureHDRStorage, false>;
BFW_EXTERN template class BFW_API BFW::SharedPointer<BFW::Rasterizer::ContextStorage, false>;
BFW_EXTERN template class BFW_API BFW::SharedPointer<BFW::Rasterizer::UBOStorage, false>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW::SharedPointer<BFW::Rasterizer::UBOStorage, false>>;

BFW_EXTERN template class BFW_API BFW::UniquePointer<BFW::SharedPointer<BFW::Rasterizer::VBOStorage, false>>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW::Trie<BFW::SharedPointer<BFW::Rasterizer::VBOStorage, false>>>;
BFW_EXTERN template class BFW_API BFW::Trie<BFW::SharedPointer<BFW::Rasterizer::VBOStorage, false>>;
BFW_EXTERN template class BFW_API BFW::UniquePointer<BFW::SharedPointer<BFW::Rasterizer::IBOStorage, false>>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW::Trie<BFW::SharedPointer<BFW::Rasterizer::IBOStorage, false>>>;
BFW_EXTERN template class BFW_API BFW::Trie<BFW::SharedPointer<BFW::Rasterizer::IBOStorage, false>>;
BFW_EXTERN template class BFW_API BFW::UniquePointer<BFW::SharedPointer<BFW::Rasterizer::UBOStorage, false>>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW::Trie<BFW::SharedPointer<BFW::Rasterizer::UBOStorage, false>>>;
BFW_EXTERN template class BFW_API BFW::Trie<BFW::SharedPointer<BFW::Rasterizer::UBOStorage, false>>;
BFW_EXTERN template class BFW_API BFW::UniquePointer<BFW::SharedPointer<BFW::Rasterizer::VAOStorage, false>>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW::Trie<BFW::SharedPointer<BFW::Rasterizer::VAOStorage, false>>>;
BFW_EXTERN template class BFW_API BFW::Trie<BFW::SharedPointer<BFW::Rasterizer::VAOStorage, false>>;
BFW_EXTERN template class BFW_API BFW::UniquePointer<BFW::SharedPointer<BFW::Rasterizer::ProgramStorage, false>>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW::Trie<BFW::SharedPointer<BFW::Rasterizer::ProgramStorage, false>>>;
BFW_EXTERN template class BFW_API BFW::Trie<BFW::SharedPointer<BFW::Rasterizer::ProgramStorage, false>>;
BFW_EXTERN template class BFW_API BFW::UniquePointer<BFW::SharedPointer<BFW::Rasterizer::TextureSDRStorage, false>>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW::Trie<BFW::SharedPointer<BFW::Rasterizer::TextureSDRStorage, false>>>;
BFW_EXTERN template class BFW_API BFW::Trie<BFW::SharedPointer<BFW::Rasterizer::TextureSDRStorage, false>>;
BFW_EXTERN template class BFW_API BFW::UniquePointer<BFW::SharedPointer<BFW::Rasterizer::TextureHDRStorage, false>>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW::Trie<BFW::SharedPointer<BFW::Rasterizer::TextureHDRStorage, false>>>;
BFW_EXTERN template class BFW_API BFW::Trie<BFW::SharedPointer<BFW::Rasterizer::TextureHDRStorage, false>>;
BFW_EXTERN template class BFW_API BFW::UniquePointer<BFW::SharedPointer<BFW::Rasterizer::CubeTextureSDRStorage, false>>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW::Trie<BFW::SharedPointer<BFW::Rasterizer::CubeTextureSDRStorage, false>>>;
BFW_EXTERN template class BFW_API BFW::Trie<BFW::SharedPointer<BFW::Rasterizer::CubeTextureSDRStorage, false>>;
BFW_EXTERN template class BFW_API BFW::UniquePointer<BFW::SharedPointer<BFW::Rasterizer::CubeTextureHDRStorage, false>>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW::Trie<BFW::SharedPointer<BFW::Rasterizer::CubeTextureHDRStorage, false>>>;
BFW_EXTERN template class BFW_API BFW::Trie<BFW::SharedPointer<BFW::Rasterizer::CubeTextureHDRStorage, false>>;
BFW_EXTERN template class BFW_API BFW::UniquePointer<BFW::SharedPointer<BFW::Rasterizer::FBOStorage, false>>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW::Trie<BFW::SharedPointer<BFW::Rasterizer::FBOStorage, false>>>;
BFW_EXTERN template class BFW_API BFW::Trie<BFW::SharedPointer<BFW::Rasterizer::FBOStorage, false>>;
BFW_EXTERN template class BFW_API BFW::UniquePointer<BFW::SharedPointer<BFW::Rasterizer::ContextStorage, false>>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW::Trie<BFW::SharedPointer<BFW::Rasterizer::ContextStorage, false>>>;
BFW_EXTERN template class BFW_API BFW::Trie<BFW::SharedPointer<BFW::Rasterizer::ContextStorage, false>>;

BFW_EXTERN template class BFW_API BFW::Vector<BFW::Rasterizer::ShareGroup>;



BFW_EXTERN template class BFW_API BFW::Vector<BFW::Input::ClickEvent>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW::Input::WheelEvent>;



BFW_EXTERN template class BFW_API BFW::Vector<BFW::SafePointer<BFW::GUI::PopUp>*>;
BFW_EXTERN template class BFW_API BFW::SafePointer<BFW::GUI::PopUp>;

BFW_EXTERN template class BFW_API BFW::Vector<BFW::SafePointer<BFW::GUI::PopUp>>;
BFW_EXTERN template class BFW_API BFW::Vector<const BFW::SafePointer<BFW::GUI::PopUp>>;

BFW_EXTERN template class BFW_API BFW::Vector<BFW::GUI::PopUp>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW::Vector<BFW::GUI::PopUp>>;



BFW_EXTERN template class BFW_API BFW::UniquePointer<BFW::Assets::Sprite>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW::Trie<BFW::Assets::Sprite>>;
BFW_EXTERN template class BFW_API BFW::Trie<BFW::Assets::Sprite>;

BFW_EXTERN template class BFW_API BFW::Vector<BFW::Assets::TriangleVertexData>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW::Assets::TriangleIndexData>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW::Assets::LineVertexData>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW::Assets::LineIndexData>;
BFW_EXTERN template class BFW_API BFW::UniquePointer<BFW::Assets::Mesh>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW::Trie<BFW::Assets::Mesh>>;
BFW_EXTERN template class BFW_API BFW::Trie<BFW::Assets::Mesh>;

BFW_EXTERN template class BFW_API BFW::Vector<BFW::Assets::TextureSettings>;
BFW_EXTERN template class BFW_API BFW::UniquePointer<BFW::Assets::Material>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW::Trie<BFW::Assets::Material>>;
BFW_EXTERN template class BFW_API BFW::Trie<BFW::Assets::Material>;

BFW_EXTERN template class BFW_API BFW::Vector<BFW::Assets::XMLNode>;

BFW_EXTERN template class BFW_API BFW::Vector<BFW::Assets::Json>;

BFW_EXTERN template class BFW_API BFW::UniquePointer<BFW::Trie<void*>>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW::Trie<BFW::Trie<void*>>>;
BFW_EXTERN template class BFW_API BFW::Trie<BFW::Trie<void*>>;

BFW_EXTERN template class BFW_API BFW::WeakPointer<BFW::Assets::FileContent>;
BFW_EXTERN template class BFW_API BFW::WeakPointer<BFW::Assets::BitMap>;
BFW_EXTERN template class BFW_API BFW::WeakPointer<BFW::Assets::Hdr>;
BFW_EXTERN template class BFW_API BFW::WeakPointer<BFW::Assets::CubeBitMap>;
BFW_EXTERN template class BFW_API BFW::WeakPointer<BFW::Assets::CubeHdr>;
BFW_EXTERN template class BFW_API BFW::WeakPointer<BFW::Assets::Wave>;
BFW_EXTERN template class BFW_API BFW::WeakPointer<BFW::Assets::TextureAtlas>;
BFW_EXTERN template class BFW_API BFW::WeakPointer<BFW::Assets::WaveFrontObj>;
BFW_EXTERN template class BFW_API BFW::WeakPointer<BFW::Assets::MaterialLib>;
BFW_EXTERN template class BFW_API BFW::WeakPointer<BFW::Assets::ShaderProgram>;
BFW_EXTERN template class BFW_API BFW::WeakPointer<BFW::Assets::XML>;
BFW_EXTERN template class BFW_API BFW::WeakPointer<BFW::Assets::Json>;
BFW_EXTERN template class BFW_API BFW::WeakPointer<BFW::Assets::ScriptLib>;

BFW_EXTERN template class BFW_API BFW::SharedPointer<BFW::Assets::FileContent>;
BFW_EXTERN template class BFW_API BFW::SharedPointer<BFW::Assets::BitMap>;
BFW_EXTERN template class BFW_API BFW::SharedPointer<BFW::Assets::Hdr>;
BFW_EXTERN template class BFW_API BFW::SharedPointer<BFW::Assets::CubeBitMap>;
BFW_EXTERN template class BFW_API BFW::SharedPointer<BFW::Assets::CubeHdr>;
BFW_EXTERN template class BFW_API BFW::SharedPointer<BFW::Assets::Wave>;
BFW_EXTERN template class BFW_API BFW::SharedPointer<BFW::Assets::TextureAtlas>;
BFW_EXTERN template class BFW_API BFW::SharedPointer<BFW::Assets::WaveFrontObj>;
BFW_EXTERN template class BFW_API BFW::SharedPointer<BFW::Assets::MaterialLib>;
BFW_EXTERN template class BFW_API BFW::SharedPointer<BFW::Assets::ShaderProgram>;
BFW_EXTERN template class BFW_API BFW::SharedPointer<BFW::Assets::XML>;
BFW_EXTERN template class BFW_API BFW::SharedPointer<BFW::Assets::Json>;
BFW_EXTERN template class BFW_API BFW::SharedPointer<BFW::Assets::ScriptLib>;

BFW_EXTERN template class BFW_API BFW::UniquePointer<BFW::SharedPointer<BFW::Assets::FileContent>>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW::Trie<BFW::SharedPointer<BFW::Assets::FileContent>>>;
BFW_EXTERN template class BFW_API BFW::Trie<BFW::SharedPointer<BFW::Assets::FileContent>>;
BFW_EXTERN template class BFW_API BFW::UniquePointer<BFW::SharedPointer<BFW::Assets::BitMap>>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW::Trie<BFW::SharedPointer<BFW::Assets::BitMap>>>;
BFW_EXTERN template class BFW_API BFW::Trie<BFW::SharedPointer<BFW::Assets::BitMap>>;
BFW_EXTERN template class BFW_API BFW::UniquePointer<BFW::SharedPointer<BFW::Assets::Hdr>>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW::Trie<BFW::SharedPointer<BFW::Assets::Hdr>>>;
BFW_EXTERN template class BFW_API BFW::Trie<BFW::SharedPointer<BFW::Assets::Hdr>>;
BFW_EXTERN template class BFW_API BFW::UniquePointer<BFW::SharedPointer<BFW::Assets::CubeBitMap>>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW::Trie<BFW::SharedPointer<BFW::Assets::CubeBitMap>>>;
BFW_EXTERN template class BFW_API BFW::Trie<BFW::SharedPointer<BFW::Assets::CubeBitMap>>;
BFW_EXTERN template class BFW_API BFW::UniquePointer<BFW::SharedPointer<BFW::Assets::CubeHdr>>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW::Trie<BFW::SharedPointer<BFW::Assets::CubeHdr>>>;
BFW_EXTERN template class BFW_API BFW::Trie<BFW::SharedPointer<BFW::Assets::CubeHdr>>;
BFW_EXTERN template class BFW_API BFW::UniquePointer<BFW::SharedPointer<BFW::Assets::Wave>>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW::Trie<BFW::SharedPointer<BFW::Assets::Wave>>>;
BFW_EXTERN template class BFW_API BFW::Trie<BFW::SharedPointer<BFW::Assets::Wave>>;
BFW_EXTERN template class BFW_API BFW::UniquePointer<BFW::SharedPointer<BFW::Assets::TextureAtlas>>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW::Trie<BFW::SharedPointer<BFW::Assets::TextureAtlas>>>;
BFW_EXTERN template class BFW_API BFW::Trie<BFW::SharedPointer<BFW::Assets::TextureAtlas>>;
BFW_EXTERN template class BFW_API BFW::UniquePointer<BFW::SharedPointer<BFW::Assets::WaveFrontObj>>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW::Trie<BFW::SharedPointer<BFW::Assets::WaveFrontObj>>>;
BFW_EXTERN template class BFW_API BFW::Trie<BFW::SharedPointer<BFW::Assets::WaveFrontObj>>;
BFW_EXTERN template class BFW_API BFW::UniquePointer<BFW::SharedPointer<BFW::Assets::MaterialLib>>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW::Trie<BFW::SharedPointer<BFW::Assets::MaterialLib>>>;
BFW_EXTERN template class BFW_API BFW::Trie<BFW::SharedPointer<BFW::Assets::MaterialLib>>;
BFW_EXTERN template class BFW_API BFW::UniquePointer<BFW::SharedPointer<BFW::Assets::ShaderProgram>>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW::Trie<BFW::SharedPointer<BFW::Assets::ShaderProgram>>>;
BFW_EXTERN template class BFW_API BFW::Trie<BFW::SharedPointer<BFW::Assets::ShaderProgram>>;
BFW_EXTERN template class BFW_API BFW::UniquePointer<BFW::SharedPointer<BFW::Assets::XML>>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW::Trie<BFW::SharedPointer<BFW::Assets::XML>>>;
BFW_EXTERN template class BFW_API BFW::Trie<BFW::SharedPointer<BFW::Assets::XML>>;
BFW_EXTERN template class BFW_API BFW::UniquePointer<BFW::SharedPointer<BFW::Assets::Json>>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW::Trie<BFW::SharedPointer<BFW::Assets::Json>>>;
BFW_EXTERN template class BFW_API BFW::Trie<BFW::SharedPointer<BFW::Assets::Json>>;
BFW_EXTERN template class BFW_API BFW::UniquePointer<BFW::SharedPointer<BFW::Assets::ScriptLib>>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW::Trie<BFW::SharedPointer<BFW::Assets::ScriptLib>>>;
BFW_EXTERN template class BFW_API BFW::Trie<BFW::SharedPointer<BFW::Assets::ScriptLib>>;

BFW_EXTERN template class BFW_API BFW::UniquePointer<BFW::WeakPointer<BFW::Assets::FileContent>>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW::Trie<BFW::WeakPointer<BFW::Assets::FileContent>>>;
BFW_EXTERN template class BFW_API BFW::Trie<BFW::WeakPointer<BFW::Assets::FileContent>>;
BFW_EXTERN template class BFW_API BFW::UniquePointer<BFW::WeakPointer<BFW::Assets::BitMap>>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW::Trie<BFW::WeakPointer<BFW::Assets::BitMap>>>;
BFW_EXTERN template class BFW_API BFW::Trie<BFW::WeakPointer<BFW::Assets::BitMap>>;
BFW_EXTERN template class BFW_API BFW::UniquePointer<BFW::WeakPointer<BFW::Assets::Hdr>>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW::Trie<BFW::WeakPointer<BFW::Assets::Hdr>>>;
BFW_EXTERN template class BFW_API BFW::Trie<BFW::WeakPointer<BFW::Assets::Hdr>>;
BFW_EXTERN template class BFW_API BFW::UniquePointer<BFW::WeakPointer<BFW::Assets::CubeBitMap>>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW::Trie<BFW::WeakPointer<BFW::Assets::CubeBitMap>>>;
BFW_EXTERN template class BFW_API BFW::Trie<BFW::WeakPointer<BFW::Assets::CubeBitMap>>;
BFW_EXTERN template class BFW_API BFW::UniquePointer<BFW::WeakPointer<BFW::Assets::CubeHdr>>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW::Trie<BFW::WeakPointer<BFW::Assets::CubeHdr>>>;
BFW_EXTERN template class BFW_API BFW::Trie<BFW::WeakPointer<BFW::Assets::CubeHdr>>;
BFW_EXTERN template class BFW_API BFW::UniquePointer<BFW::WeakPointer<BFW::Assets::Wave>>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW::Trie<BFW::WeakPointer<BFW::Assets::Wave>>>;
BFW_EXTERN template class BFW_API BFW::Trie<BFW::WeakPointer<BFW::Assets::Wave>>;
BFW_EXTERN template class BFW_API BFW::UniquePointer<BFW::WeakPointer<BFW::Assets::TextureAtlas>>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW::Trie<BFW::WeakPointer<BFW::Assets::TextureAtlas>>>;
BFW_EXTERN template class BFW_API BFW::Trie<BFW::WeakPointer<BFW::Assets::TextureAtlas>>;
BFW_EXTERN template class BFW_API BFW::UniquePointer<BFW::WeakPointer<BFW::Assets::WaveFrontObj>>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW::Trie<BFW::WeakPointer<BFW::Assets::WaveFrontObj>>>;
BFW_EXTERN template class BFW_API BFW::Trie<BFW::WeakPointer<BFW::Assets::WaveFrontObj>>;
BFW_EXTERN template class BFW_API BFW::UniquePointer<BFW::WeakPointer<BFW::Assets::MaterialLib>>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW::Trie<BFW::WeakPointer<BFW::Assets::MaterialLib>>>;
BFW_EXTERN template class BFW_API BFW::Trie<BFW::WeakPointer<BFW::Assets::MaterialLib>>;
BFW_EXTERN template class BFW_API BFW::UniquePointer<BFW::WeakPointer<BFW::Assets::ShaderProgram>>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW::Trie<BFW::WeakPointer<BFW::Assets::ShaderProgram>>>;
BFW_EXTERN template class BFW_API BFW::Trie<BFW::WeakPointer<BFW::Assets::ShaderProgram>>;
BFW_EXTERN template class BFW_API BFW::UniquePointer<BFW::WeakPointer<BFW::Assets::XML>>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW::Trie<BFW::WeakPointer<BFW::Assets::XML>>>;
BFW_EXTERN template class BFW_API BFW::Trie<BFW::WeakPointer<BFW::Assets::XML>>;
BFW_EXTERN template class BFW_API BFW::UniquePointer<BFW::WeakPointer<BFW::Assets::Json>>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW::Trie<BFW::WeakPointer<BFW::Assets::Json>>>;
BFW_EXTERN template class BFW_API BFW::Trie<BFW::WeakPointer<BFW::Assets::Json>>;
BFW_EXTERN template class BFW_API BFW::UniquePointer<BFW::WeakPointer<BFW::Assets::ScriptLib>>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW::Trie<BFW::WeakPointer<BFW::Assets::ScriptLib>>>;
BFW_EXTERN template class BFW_API BFW::Trie<BFW::WeakPointer<BFW::Assets::ScriptLib>>;



BFW_EXTERN template class BFW_API BFW::UniquePointer<BFW::ECS::CameraComponent>;

BFW_EXTERN template class BFW_API BFW::Vector<BFW::Math::Mat4>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW::ECS::TransformComponent>;



BFW_EXTERN template class BFW_API BFW::Vector<BFW::SafePointer<BFW::ECS::SpriteComponent>*>;
BFW_EXTERN template class BFW_API BFW::SafePointer<BFW::ECS::SpriteComponent>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW::SafePointer<BFW::ECS::MeshComponent>*>;
BFW_EXTERN template class BFW_API BFW::SafePointer<BFW::ECS::MeshComponent>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW::SafePointer<BFW::ECS::CameraComponent>*>;
BFW_EXTERN template class BFW_API BFW::SafePointer<BFW::ECS::CameraComponent>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW::SafePointer<BFW::ECS::LightComponent>*>;
BFW_EXTERN template class BFW_API BFW::SafePointer<BFW::ECS::LightComponent>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW::SafePointer<BFW::ECS::ScriptComponent>*>;
BFW_EXTERN template class BFW_API BFW::SafePointer<BFW::ECS::ScriptComponent>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW::SafePointer<BFW::ECS::Entity>*>;
BFW_EXTERN template class BFW_API BFW::SafePointer<BFW::ECS::Entity>;

BFW_EXTERN template class BFW_API BFW::Vector<BFW::Rasterizer::Uniform>;

BFW_EXTERN template class BFW_API BFW::WeakPointer<BFW::Graphics::UniformBuffer, false>;
BFW_EXTERN template class BFW_API BFW::SharedPointer<BFW::Graphics::UniformBuffer, false>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW::SharedPointer<BFW::Graphics::UniformBuffer, false>>;

BFW_EXTERN template class BFW_API BFW::Vector<BFW::ECS::Entity>;

BFW_EXTERN template class BFW_API BFW::Vector<BFW::ECS::Entity*>;

BFW_EXTERN template class BFW_API BFW::Vector<BFW::ECS::SpriteComponent>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW::ECS::MeshComponent>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW::ECS::CameraComponent>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW::ECS::LightComponent>;
BFW_EXTERN template class BFW_API BFW::Vector<BFW::ECS::ScriptComponent>;

BFW_EXTERN template class BFW_API BFW::Vector<BFW::SafePointer<BFW::ECS::Entity>>;



#endif



#endif
