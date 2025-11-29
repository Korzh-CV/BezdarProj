#pragma once

#include <d3d11.h>
#include <wrl.h>
#include <DirectXMath.h>
#include <vector>

#include "Vertex.h"

namespace wrl = Microsoft::WRL;
namespace DX = DirectX;

class D3DGraphics;


class Drawable
{
public:

    Drawable(
        ID3D11Device* pDevice,
        ID3D11DeviceContext* pContext,
        const std::vector<Vertex>& vertices
    );

    void Draw(D3DGraphics& gfx, const DX::XMMATRIX& viewMatrix) const;

    void SetWorldMatrix(const DX::XMMATRIX& worldMatrix);

protected:
    wrl::ComPtr<ID3D11Buffer> pVertexBuffer;
    UINT numVertices;
    UINT stride;
    UINT offset;
    std::vector<Vertex> m_baseVertices;
    DX::XMMATRIX worldMatrix;
};