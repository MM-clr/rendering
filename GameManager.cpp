

#include "Main.h"
#include "GameManager.h"
#include "Polygon2D.h"
#include "Camera.h"
#include "Field3D.h"
#include "Light.h"
#include "Testobj.h"



GameManager* GameManager::m_Instance = nullptr;





GameManager::GameManager()
{
	m_Instance = this;


}




GameManager::~GameManager()
{
	m_RenderManger.WaitGPU();
}








void GameManager::Update()
{
    // Update camera and scene objects
	m_Light.Update();
	m_Camera.Update();
	m_Field3D.Update();
	m_Testobj.Update();
	m_Polygon2D.Update();
}




void GameManager::Draw()
{

	m_RenderManger.DrawBegin();

	// Apply camera constants after DrawBegin so root signature / heaps are active
	m_Light.ApplyConstants();
	m_Camera.ApplyConstants();
	m_Field3D.Draw();
	m_Testobj.Draw();
	m_Polygon2D.Draw();

	m_RenderManger.DrawEnd();

}


