#pragma once

#include "Drawable.h"
#include <memory>

class Sprite : public Drawable
{
public:
    Sprite(
        ID3D11Device* pDevice,
        ID3D11DeviceContext* pContext,
        const wchar_t* textureFilename,
        D3DGraphics& gfx // for gfx.LoadTexture
    );

    void Move(float dx, float dy, float dz);

    float GetPosX() const;

    DX::XMFLOAT3 GetPosition() const { return position; }

    void SetPosition(const DX::XMFLOAT3& newPos)
    {
        position = newPos;
        UpdateWorldMatrix(); 
    }
    void Draw(D3DGraphics& gfx, const DX::XMMATRIX& viewMatrix) const;
    void UpdateWorldMatrix();



protected:

    wrl::ComPtr<ID3D11ShaderResourceView> pTextureSRV;
    DX::XMFLOAT3 position = { 0.0f, 0.0f, 0.0f };
    float rotation = 0.0f; 

};