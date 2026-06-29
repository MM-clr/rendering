#include "RenderManager.h"

#include "Camera.h"
#include <DirectXMath.h>
#include <Windows.h>
#include "ImGUI/imgui.h"

using namespace DirectX;

Camera::Camera()
{
    RenderManager* rm = RenderManager::GetInstance();
    m_Position = { 0.0f, 5.0f, -20.0f };
    m_Target = { 0.0f, 0.0f, 0.0f };
    m_FovY = XM_PI / 4.0f;
    m_Aspect = (float)rm->GetBackBufferWidth() / (float)rm->GetBackBufferHeight();
    m_Zn = 0.1f;
    m_Zf = 100.0f;
}

void Camera::Update()
{
    // If ImGui wants keyboard input, do not process movement keys
    ImGuiIO& io = ImGui::GetIO();
    if (io.WantCaptureKeyboard)
    {
        return;
    }

    // Simple keyboard-driven movement
    // W/S: forward/back, A/D: left/right, Q/E: down/up
    // Left/Right arrows: yaw

    XMVECTOR pos = XMLoadFloat3(&m_Position);
    XMVECTOR target = XMLoadFloat3(&m_Target);
    XMVECTOR up = XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f);

    XMVECTOR forward = XMVector3Normalize(XMVectorSubtract(target, pos));
    XMVECTOR right = XMVector3Normalize(XMVector3Cross(forward, up));

    const float dt = 1.0f / 60.0f; // approximate
    const float moveSpeed = 50.0f; // units per second
    const float yawSpeed = XMConvertToRadians(90.0f); // degrees per second -> rad/s

    float move = moveSpeed * dt;
    float yaw = 0.0f;

    if (GetAsyncKeyState('W') & 0x8000)
    {
        pos = XMVectorAdd(pos, XMVectorScale(forward, move));
    }
    if (GetAsyncKeyState('S') & 0x8000)
    {
        pos = XMVectorSubtract(pos, XMVectorScale(forward, move));
    }
    if (GetAsyncKeyState('A') & 0x8000)
    {
        pos = XMVectorSubtract(pos, XMVectorScale(right, move));
    }
    if (GetAsyncKeyState('D') & 0x8000)
    {
        pos = XMVectorAdd(pos, XMVectorScale(right, move));
    }
    if (GetAsyncKeyState('Q') & 0x8000)
    {
        pos = XMVectorSubtract(pos, XMVectorSet(0.0f, move, 0.0f, 0.0f));
    }
    if (GetAsyncKeyState('E') & 0x8000)
    {
        pos = XMVectorAdd(pos, XMVectorSet(0.0f, move, 0.0f, 0.0f));
    }

    if (GetAsyncKeyState(VK_LEFT) & 0x8000)
        yaw = yawSpeed * dt;
    if (GetAsyncKeyState(VK_RIGHT) & 0x8000)
        yaw = -yawSpeed * dt;

    // preserve offset vector and rotate if yaw present
    XMVECTOR offset = XMVectorSubtract(target, XMLoadFloat3(&m_Position));
    float offsetLen = XMVectorGetX(XMVector3Length(offset));
    // recalc forward from current pos->target
    forward = XMVector3Normalize(XMVectorSubtract(target, pos));

    if (yaw != 0.0f)
    {
        XMMATRIX rot = XMMatrixRotationY(yaw);
        XMVECTOR newOffset = XMVector3TransformNormal(offset, rot);
        // ensure length preserved
        newOffset = XMVectorScale(XMVector3Normalize(newOffset), offsetLen);
        target = XMVectorAdd(pos, newOffset);
    }
    else
    {
        // if moved but not rotated, keep same offset from new position
        XMVECTOR oldOffset = XMVectorSubtract(target, XMLoadFloat3(&m_Position));
        target = XMVectorAdd(pos, oldOffset);
    }

    XMStoreFloat3(&m_Position, pos);
    XMStoreFloat3(&m_Target, target);
}

void Camera::ApplyConstants()
{
    RenderManager* render_manager = RenderManager::GetInstance();

    XMMATRIX view = XMMatrixLookAtLH(XMLoadFloat3(&m_Position), XMLoadFloat3(&m_Target), XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f));

    XMMATRIX projection;
    float aspect = (float)render_manager->GetBackBufferWidth() / (float)render_manager->GetBackBufferHeight();
    projection = XMMatrixPerspectiveFovLH(m_FovY, aspect, m_Zn, m_Zf);

    CAMERA_CONSTANT constant{};
    XMStoreFloat4x4(&constant.View, XMMatrixTranspose(view));
    XMStoreFloat4x4(&constant.Projection, XMMatrixTranspose(projection));
    constant.Position = { m_Position.x, m_Position.y, m_Position.z, 1.0f };

    // ImGui controls for camera (allow editing even while paused)
    // Place ImGui controls here so they render inside frame and before Draw calls
    ImGui::SetNextWindowSize(ImVec2(300.0f, 200.0f), ImGuiCond_FirstUseEver);
    if (ImGui::Begin("Camera"))
    {
        ImGui::DragFloat3("Position", &m_Position.x, 0.1f);
        ImGui::DragFloat3("Target", &m_Target.x, 0.1f);
        float fovDeg = m_FovY * 180.0f / XM_PI;
        if (ImGui::DragFloat("FOV", &fovDeg, 1.0f, 1.0f, 179.0f))
            m_FovY = fovDeg * XM_PI / 180.0f;
        ImGui::DragFloat("Near", &m_Zn, 0.01f, 0.01f, 1000.0f);
        ImGui::DragFloat("Far", &m_Zf, 1.0f, 1.0f, 10000.0f);
    }
    ImGui::End();

    render_manager->SetConstant(RenderManager::CONSTANT_TYPE::CAMERA, &constant, sizeof(constant));
}
