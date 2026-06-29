#include "Common.hlsl"

PS_INPUT main(VS_INPUT input)
{
    PS_INPUT output;

    float4 worldPosition = mul(float4(input.Position, 1.0f), World);
    output.WorldPosition = worldPosition;

    float4 viewPosition = mul(worldPosition, View);
    output.Position = mul(viewPosition, Projection);

    float3 worldNormal = mul(input.Normal, (float3x3)World);
    output.Normal = float4(normalize(worldNormal), 0.0f);

    output.TexCoord = input.TexCoord;
    output.Color = input.Color;

    return output;
}
