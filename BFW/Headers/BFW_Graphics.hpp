#ifndef BFW_Graphics_hpp

#define BFW_Graphics_hpp



#include "BFW.hpp"



namespace BFW
{

	namespace Graphics
	{

		class BFW_API VertexBuffer;

		class BFW_API IndexBuffer;

		class BFW_API UniformBuffer;

		class BFW_API VertexArray;

		class BFW_API Program;

		class BFW_API TextureSDR;

		class BFW_API TextureHDR;

		class BFW_API CubeTextureSDR;

		class BFW_API CubeTextureHDR;

		class BFW_API FrameBuffer;

		class BFW_API Context;

		const bool BFW_API Init();
		void BFW_API Stop();

	}

}



#endif
