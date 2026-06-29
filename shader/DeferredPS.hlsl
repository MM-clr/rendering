#include "Common.hlsl"

PS_OUTPUT main( PS_INPUT input )
{
    PS_OUTPUT output;

    //G-bufferから読み込み
    float4 baseColor = TextureBaseColor.Sample(Sampler, input.TexCoord);
    float4 normal = TextureNormal.Sample(Sampler, input.TexCoord);

    //法線を正規化
    normal.xyz = normalize(normal.xyz);

    //ライティング (ランバート拡散照明)
    float diffuse = saturate(dot(-LightDirection.xyz, normal.xyz));
    output.Color = baseColor * diffuse * LightColor;

    //できたら
    //ハーフランバート
    //トゥーン
    //ImGUIで各種コントロール
    //フォント (ちょっと難しい)

    return output;
}
    