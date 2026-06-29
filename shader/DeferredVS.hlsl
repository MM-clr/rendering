#include "Common.hlsl"

PS_INPUT main( VS_INPUT input )
{
    PS_INPUT output;

    output.Position = float4(input.Position, 1.0f);
    output.WorldPosition = float4(input.Position, 1.0f);

    output.Normal = float4(input.Normal, 0.0f);

    // スクリーン座標をUVに変換
    // input.TexCoord は既に [0, 1] 範囲
    output.TexCoord = input.TexCoord;

    output.Color = input.Color;

    return output;
}