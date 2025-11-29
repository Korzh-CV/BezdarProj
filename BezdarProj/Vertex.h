#pragma once

#include <d3d11.h>
#include <DirectXMath.h> 
namespace DX = DirectX;


struct Vertex
{
    // (X, Y, Z)
    DX::XMFLOAT3 pos;

    // (R, G, B, A)
    DX::XMFLOAT4 color;

    DX::XMFLOAT2 uv;
};