#include "RenderManager.h"

#include "RenderManager.h"
#include "Light.h"
#include <DirectXMath.h>
#include <Windows.h>
#include "ImGUI/imgui.h"



Light::Light()
    : m_type(LightType::Directional),
      m_direction(0.0f, -1.0f, 0.0f, 0.0f),
      m_color(1.0f, 1.0f, 1.0f, 1.0f),
      m_intensity(1.0f)
{
}

void Light::Update()
{
    // If ImGui wants keyboard input, do not process movement/rotation keys
    ImGuiIO& io = ImGui::GetIO();
    if (io.WantCaptureKeyboard)
        return;

    using namespace DirectX;

    XMVECTOR dir = XMLoadFloat4(&m_direction);
    dir = XMVector3Normalize(dir);
    XMVECTOR up = XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f);

    const float dt = 1.0f / 60.0f; // approximate
    const float rotSpeed = XMConvertToRadians(90.0f); // degrees per second

    float yaw = 0.0f;
    float pitch = 0.0f;

    if (GetAsyncKeyState(VK_LEFT) & 0x8000)
        yaw = rotSpeed * dt;
    if (GetAsyncKeyState(VK_RIGHT) & 0x8000)
        yaw = -rotSpeed * dt;
    if (GetAsyncKeyState(VK_UP) & 0x8000)
        pitch = rotSpeed * dt;
    if (GetAsyncKeyState(VK_DOWN) & 0x8000)
        pitch = -rotSpeed * dt;

    if (yaw != 0.0f)
    {
        XMMATRIX rot = XMMatrixRotationY(yaw);
        dir = XMVector3TransformNormal(dir, rot);
    }

    if (pitch != 0.0f)
    {
        XMVECTOR right = XMVector3Normalize(XMVector3Cross(dir, up));

        // If right vector is zero (dir is parallel to up), use alternative axis
        if (XMVector3Equal(right, XMVectorZero()))
        {
            right = XMVectorSet(1.0f, 0.0f, 0.0f, 0.0f);
        }

        XMMATRIX rot = XMMatrixRotationAxis(right, pitch);
        dir = XMVector3TransformNormal(dir, rot);
    }

    XMFLOAT4 newDir;
    XMStoreFloat4(&newDir, XMVector3Normalize(dir));
    m_direction = newDir;
}

void Light::DrawImGui()
{
    int type = static_cast<int>(m_type);
    if (ImGui::Combo("Light Type", &type, "Directional\0Point\0Spot\0"))
    {
        m_type = static_cast<LightType>(type);
    }

    float dir[3] = { m_direction.x, m_direction.y, m_direction.z };
    if (ImGui::DragFloat3("Direction", dir, 0.05f, -1.0f, 1.0f))
    {
        SetDirection(DirectX::XMFLOAT3(dir[0], dir[1], dir[2]));
    }

    float color[4] = { m_color.x, m_color.y, m_color.z, m_color.w };
    if (ImGui::ColorEdit4("Color", color))
    {
        SetColor(DirectX::XMFLOAT4(color[0], color[1], color[2], color[3]));
    }

    float intensity = m_intensity;
    if (ImGui::DragFloat("Intensity", &intensity, 0.01f, 0.0f, 10.0f))
    {
        SetIntensity(intensity);
    }
}

Light::Light(LightType type)
    : Light()
{
    m_type = type;
}

void Light::SetDirection(const DirectX::XMFLOAT3& dir)
{
    m_direction = DirectX::XMFLOAT4(dir.x, dir.y, dir.z, 0.0f);
}

void Light::SetColor(const DirectX::XMFLOAT4& color)
{
    m_color = color;
}

void Light::SetIntensity(float intensity)
{
    m_intensity = intensity;
}

LightType Light::GetType() const
{
    return m_type;
}

EnvConstantBuffer Light::GetEnvCB() const
{
    EnvConstantBuffer cb{};
    // normalize direction (3 components)
    DirectX::XMVECTOR v = DirectX::XMLoadFloat4(&m_direction);
    v = DirectX::XMVector3Normalize(v);
    DirectX::XMFLOAT4 dirNorm;
    DirectX::XMStoreFloat4(&dirNorm, v);
    cb.LightDirection = dirNorm;
    // color multiplied by intensity
    cb.LightColor = DirectX::XMFLOAT4(m_color.x * m_intensity, m_color.y * m_intensity, m_color.z * m_intensity, m_color.w);
    return cb;
}

void Light::ApplyConstants()
{
    RenderManager* render_manager = RenderManager::GetInstance();

    EnvConstantBuffer cb = GetEnvCB();

    // ImGui window for light settings
    ImGui::SetNextWindowSize(ImVec2(300.0f, 200.0f), ImGuiCond_FirstUseEver);
    if (ImGui::Begin("Light"))
    {
        // Reuse DrawImGui controls
        DrawImGui();
    }
    ImGui::End();

    render_manager->SetConstant(RenderManager::CONSTANT_TYPE::ENV, &cb, sizeof(cb));
}
