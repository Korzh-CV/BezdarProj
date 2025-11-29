#include "Drawable.h"
#include "D3DGraphics.h" 


Drawable::Drawable(
    ID3D11Device* pDevice,
    ID3D11DeviceContext* pContext,
    const std::vector<Vertex>& vertices)
{
    this->m_baseVertices = vertices;
    numVertices = (UINT)vertices.size();
    stride = sizeof(Vertex);
    offset = 0;

    D3D11_BUFFER_DESC vbd = {};
    vbd.ByteWidth = (UINT)(stride * numVertices);
    vbd.BindFlags = D3D11_BIND_VERTEX_BUFFER;

    vbd.Usage = D3D11_USAGE_DYNAMIC;
    vbd.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;

	pDevice->CreateBuffer(&vbd, nullptr, &pVertexBuffer); //Buffer without initial data

    D3D11_MAPPED_SUBRESOURCE ms;

    pContext->Map( 
        pVertexBuffer.Get(),
        0,
        D3D11_MAP_WRITE_DISCARD,
        0,
        &ms
    );

    std::memcpy(ms.pData, vertices.data(), vbd.ByteWidth);

    pContext->Unmap(pVertexBuffer.Get(), 0);

    worldMatrix = DX::XMMatrixIdentity();
}

void Drawable::SetWorldMatrix(const DX::XMMATRIX& matrix)
{
    worldMatrix = matrix;
}

void Drawable::Draw(D3DGraphics& gfx, const DX::XMMATRIX& viewMatrix) const
{

    gfx.pContext->IASetInputLayout(gfx.GetInputLayout());
    gfx.pContext->VSSetShader(gfx.GetVertexShader(), nullptr, 0);
    gfx.pContext->PSSetShader(gfx.GetPixelShader(), nullptr, 0);
    gfx.pContext->PSSetSamplers(0, 1, gfx.GetSamplerStateAddress());
    gfx.pContext->IASetVertexBuffers(0, 1, pVertexBuffer.GetAddressOf(), &stride, &offset);

    DX::XMMATRIX wvpMatrix = worldMatrix * viewMatrix * gfx.GetProjectionMatrix();

    // Mapping 
    D3D11_MAPPED_SUBRESOURCE ms;
    gfx.pContext->Map(
        gfx.pConstantBuffer.Get(), 0,
        D3D11_MAP_WRITE_DISCARD, 0, &ms
    );

    CBuffer cb;

    DX::XMMATRIX transposed = DX::XMMatrixTranspose(wvpMatrix);

    DX::XMStoreFloat4x4(&cb.WVP, transposed); 

    memcpy(ms.pData, &cb, sizeof(CBuffer));
    gfx.pContext->Unmap(gfx.pConstantBuffer.Get(), 0);

    ID3D11Buffer* pBuf = gfx.pConstantBuffer.Get();
    gfx.pContext->VSSetConstantBuffers(0, 1, &pBuf);

    gfx.pContext->Draw(numVertices, 0);
}