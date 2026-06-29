#pragma once

#include <DirectXMath.h>



    enum class LightType
    {
        Directional = 0,
        Point = 1,
        Spot = 2
    };

    // Matches shader `EnvConstantBuffer` (two float4 values)
    struct alignas(16) EnvConstantBuffer
    {
        DirectX::XMFLOAT4 LightDirection; // w can be unused
        DirectX::XMFLOAT4 LightColor;     // rgba
    };

    class Light
    {
    public:
        Light();
        explicit Light(LightType type);

        void SetDirection(const DirectX::XMFLOAT3& dir);
        void SetColor(const DirectX::XMFLOAT4& color);
        void SetIntensity(float intensity);

        // Render ImGui widgets to edit this light
        void DrawImGui();
        // Per-frame update (handles input like Camera::Update)
        void Update();
        // Apply and upload constants (call each frame before drawing)
        void ApplyConstants();

        LightType GetType() const;
        EnvConstantBuffer GetEnvCB() const;

    private:
        LightType m_type;
        DirectX::XMFLOAT4 m_direction;
        DirectX::XMFLOAT4 m_color;
        float m_intensity;
    };


