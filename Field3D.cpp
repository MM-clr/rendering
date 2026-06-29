#include "Main.h"
#include "RenderManager.h"
#include "Field3D.h"

Field3D::Field3D()
{
    RenderManager* render_manager = RenderManager::GetInstance();

    m_VertexBuffer = render_manager->CreateVertexBuffer(sizeof(VERTEX_3D), 4);

    // Fill vertex data (a quad on XZ plane)
    VERTEX_3D* buffer{};
    HRESULT hr = m_VertexBuffer->Resource->Map(0, nullptr, (void**)&buffer);
    assert(SUCCEEDED(hr));

    // 頂点順序を変更：三角ストリップで時計回り(front)になるように配置
    buffer[0].Position = { -20.0f, 0.0f, -20.0f }; // 左上
    buffer[1].Position = { -20.0f, 0.0f,  20.0f }; // 左下 (入れ替え)
    buffer[2].Position = {  20.0f, 0.0f, -20.0f }; // 右上 (入れ替え)
    buffer[3].Position = {  20.0f, 0.0f,  20.0f }; // 右下

    for (int i = 0; i < 4; ++i)
    {
        buffer[i].Color = { 1.0f, 1.0f, 1.0f, 1.0f };
        buffer[i].Normal = { 0.0f, 1.0f, 0.0f };
    }

    // テクスチャ座標も頂点順に合わせて修正
    buffer[0].TexCoord = { 0.0f, 0.0f };
    buffer[1].TexCoord = { 0.0f, 1.0f };
    buffer[2].TexCoord = { 1.0f, 0.0f };
    buffer[3].TexCoord = { 1.0f, 1.0f };

    m_VertexBuffer->Resource->Unmap(0, nullptr);

    m_Texture = render_manager->LoadTexture("Assets/field004.dds");
}

void Field3D::Update()
{
}

void Field3D::Draw()
{
    RenderManager* render_manager = RenderManager::GetInstance();

    // Object constant (world matrix)
    {
        XMMATRIX world = XMMatrixIdentity();
        OBJECT_CONSTANT constant{};
        XMStoreFloat4x4(&constant.World, XMMatrixTranspose(world));
        render_manager->SetConstant(RenderManager::CONSTANT_TYPE::OBJECT, &constant, sizeof(constant));
    }

    // Set vertex buffer
    render_manager->SetVertexBuffer(m_VertexBuffer.get());

    // Set texture
    render_manager->SetTexture(RenderManager::TEXTURE_TYPE::BASE_COLOR, m_Texture.get());

    // Set primitive topology
    render_manager->GetGraphicsCommandList()->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP);

    // Set pipeline (Geometry for G-buffer rendering)
    render_manager->SetPipelineState("Geometry");

    // Draw
    render_manager->GetGraphicsCommandList()->DrawInstanced(4, 1, 0, 0);
}
