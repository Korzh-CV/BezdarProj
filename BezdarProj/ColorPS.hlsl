// ColorPS.hlsl

// Структура входных данных (должна соответствовать VSOut)
struct PSIn
{
    float4 pos : SV_POSITION;
    float4 color : COLOR;
    float2 uv : TEXCOORD;
};

Texture2D shaderTexture : register(t0); 
SamplerState basicSampler : register(s0); 

float4 main(PSIn input) : SV_Target
{
    
    float4 textureColor = shaderTexture.Sample(basicSampler, input.uv);
    
    return textureColor * input.color;
    
    return textureColor;
    
}