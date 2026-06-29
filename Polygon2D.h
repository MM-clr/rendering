#pragma once
#include <memory>
#include "RenderManager.h"

class Polygon2D
{
public:
	Polygon2D();
	void Update();
	void Draw();
private:
	std::unique_ptr<VERTEX_BUFFER> m_VertexBuffer;
	std::unique_ptr<TEXTURE> m_Texture;
};

