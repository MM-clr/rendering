#pragma once
#pragma once

#include <DirectXMath.h>
#include "Model.h"

using namespace DirectX;

class Testobj
{
public:
	Testobj();
	void Update();
	void Draw();

private:
	XMFLOAT3 m_Position;
	XMFLOAT3 m_Rotation;
	XMFLOAT3 m_Scale;

	Model m_Model;
};

