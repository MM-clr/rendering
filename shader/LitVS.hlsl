#include "Common.hlsl"

PS_INPUT main( VS_INPUT input )
{
    PS_INPUT output;

    // Compute world position
    float4 worldPos = mul(float4(input.Position, 1.0f), World);
    output.WorldPosition = worldPos;

    // Transform to clip space: world -> view -> projection
    float4 viewPos = mul(worldPos, View);
    output.Position = mul(viewPos, Projection);

    // Transform normal by world (use 3x3 part)
    float3 worldNormal = normalize(mul((float3x3)World, input.Normal));
    output.Normal = float4(worldNormal, 0.0f);

    output.TexCoord = input.TexCoord;
    output.Color = input.Color;

    return output;
}
