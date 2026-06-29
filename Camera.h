#pragma once
#include "RenderManager.h"
#include <DirectXMath.h>

class Camera
{
public:
    Camera();
    void Update();
    // Apply camera constant buffer to GPU (call after RenderManager::DrawBegin())
    void ApplyConstants();
    void SetPosition(const DirectX::XMFLOAT3& pos) { m_Position = pos; }
    void SetTarget(const DirectX::XMFLOAT3& target) { m_Target = target; }
    void SetLens(float fovY, float aspect, float zn, float zf)
    {
        m_FovY = fovY; m_Aspect = aspect; m_Zn = zn; m_Zf = zf;
    }

private:
    DirectX::XMFLOAT3 m_Position;
    DirectX::XMFLOAT3 m_Target;
    float m_FovY;
    float m_Aspect;
    float m_Zn;
    float m_Zf;
};
