#include "Common.hlsl"

struct PS_OUTPUT_GEOMETRY
{
    float4 Color : SV_TARGET0;
    float4 Normal : SV_TARGET1;
};

PS_OUTPUT_GEOMETRY main(PS_INPUT input)
{
    PS_OUTPUT_GEOMETRY output;

    output.Color = TextureBaseColor.Sample(Sampler, input.TexCoord);
    output.Normal = input.Normal;
    output.Normal.a = 1.0f;

    return output;
}
