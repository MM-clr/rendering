#include "Common.hlsl"

PS_OUTPUT main( PS_INPUT input )
{
    PS_OUTPUT output;
    // Sample base color and modulate with material base color from Common.hlsl
    float4 base = TextureBaseColor.Sample(Sampler, input.TexCoord) * Material.BaseColor;

    // Normal (world space)
    float3 N = normalize(input.Normal.xyz);

    // Light direction: use negative of stored direction so L points from surface to light
    float3 L = normalize(-LightDirection.xyz);

    // View vector (from surface to camera) - CameraPosition is in Common.hlsl (float4)
    float3 V = normalize(CameraPosition.xyz - input.WorldPosition.xyz);

    // Half vector for Blinn-Phong
    float3 H = normalize(L + V);

    // Lambertian diffuse
    float NdotL = saturate(dot(N, L));
    float3 diffuse = base.rgb * LightColor.rgb * NdotL;

    // Specular (Blinn-like), using Material.Specular and Material.Roughness
    float specPower = max(1.0f, (1.0f - Material.Roughness) * 128.0f);
    float NdotH = saturate(dot(N, H));
    float3 specular = LightColor.rgb * Material.Specular * pow(NdotH, specPower);

    // simple ambient + emission
    float3 ambient = base.rgb * 0.1f + Material.EmissionColor.rgb;

    float3 color = diffuse + ambient + specular;

    output.Color = float4(color, base.a);

    return output;
}

