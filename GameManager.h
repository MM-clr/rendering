#pragma once


#include "RenderManager.h"
#include "Polygon2D.h"
#include "Camera.h"
#include "Field3D.h"
#include "Testobj.h"
#include "Light.h"

class GameManager
{
private:

	static GameManager* m_Instance;

    RenderManager	m_RenderManger;
	Light		m_Light;
	Camera		m_Camera;
	Field3D		m_Field3D;
	Testobj		m_Testobj;
	Polygon2D	m_Polygon2D;



public:
	static GameManager* GetInstance() { return m_Instance; }

	GameManager();
	~GameManager();



	void Update();
	void Draw();


};

