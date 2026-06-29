#include "Main.h"
#include "RenderManager.h"
#include "Testobj.h"
#include <DirectXMath.h>

using namespace DirectX;

Testobj::Testobj()
{
    m_Model.Load("Assets\\torus.obj");
    // default transform
    m_Position = XMFLOAT3(0.0f, 0.0f, 0.0f);
    m_Rotation = XMFLOAT3(0.0f, 0.0f, 0.0f);
    m_Scale = XMFLOAT3(1.0f, 1.0f, 1.0f);

   
  
}


void Testobj::Update()
{
    // simple rotation animation (optional)
    m_Rotation.y += 0.01f;
}


void Testobj::Draw()
{
    RenderManager* renderManager = RenderManager::GetInstance();

    // マトリクス設定
    XMMATRIX world = XMMatrixIdentity();
    world *= XMMatrixScaling(m_Scale.x, m_Scale.y, m_Scale.z);
    world *= XMMatrixRotationRollPitchYaw(m_Rotation.x, m_Rotation.y, m_Rotation.z);
    world *= XMMatrixTranslation(m_Position.x, m_Position.y, m_Position.z);

    OBJECT_CONSTANT constant{};
    XMStoreFloat4x4(&constant.World, XMMatrixTranspose(world));

    renderManager->SetConstant(RenderManager::CONSTANT_TYPE::OBJECT, &constant, sizeof(constant));

    // パイプライン設定（G-buffer レンダリング）
    renderManager->SetPipelineState("Geometry");

    m_Model.Draw(true);
}
