
cbuffer Transformation : register(b0)
{
    float4x4 transform;
};


struct Vertex 
{
    float3 pos : POSITION;
    float4 color : COLOR;
    float2 uv : TEXCOORD;
};


    struct PSIn
{
    float4 pos : SV_POSITION;
    float4 color : COLOR;
    float2 uv : TEXCOORD;
};

PSIn main(Vertex input)
{
    PSIn output;
    output.pos = mul(float4(input.pos, 1.0f), transform);
    output.color = input.color;
    output.uv = input.uv;
    return output;
}