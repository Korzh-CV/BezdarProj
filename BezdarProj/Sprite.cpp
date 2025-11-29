
#include "Sprite.h"
#include "D3DGraphics.h"

static std::vector<Vertex> CreateSpriteVertices()
{
    return
    {
        //Pos( x     y     z  )               Color                 UV
        { { -0.5f,  0.5f, 0.0f }, { 1.0f, 1.0f, 1.0f, 1.0f }, { 0.0f, 0.0f } }, // Top left (0,0)
        { {  0.5f,  0.5f, 0.0f }, { 1.0f, 1.0f, 1.0f, 1.0f }, { 1.0f, 0.0f } }, // Top right (1,0)
        { { -0.5f, -0.5f, 0.0f }, { 1.0f, 1.0f, 1.0f, 1.0f }, { 0.0f, 1.0f } }, // Bottom left (0,1)

        { {  0.5f,  0.5f, 0.0f }, { 1.0f, 1.0f, 1.0f, 1.0f }, { 1.0f, 0.0f } },
        { {  0.5f, -0.5f, 0.0f }, { 1.0f, 1.0f, 1.0f, 1.0f }, { 1.0f, 1.0f } }, // Bottom right (1,1)
        { { -0.5f, -0.5f, 0.0f }, { 1.0f, 1.0f, 1.0f, 1.0f }, { 0.0f, 1.0f } },
    };
}

Sprite::Sprite(
    ID3D11Device* pDevice,
    ID3D11DeviceContext* pContext,
    const wchar_t* textureFilename,
    D3DGraphics& gfx
) :

    Drawable(pDevice, pContext, CreateSpriteVertices())
{

    gfx.LoadTexture(textureFilename, pTextureSRV);
}

void Sprite::Draw(D3DGraphics& gfx, const DX::XMMATRIX& viewMatrix) const
{
    gfx.pContext->PSSetShaderResources(0, 1, pTextureSRV.GetAddressOf());

    ID3D11SamplerState* pSampler = gfx.GetSamplerState();
    gfx.pContext->PSSetSamplers(0, 1, &pSampler); 

    Drawable::Draw(gfx, viewMatrix);
}

void Sprite::UpdateWorldMatrix()
{
	// Matrix Rotation
    DX::XMMATRIX rotMatrix = DX::XMMatrixRotationZ(rotation);

    // Matrix Translation
    DX::XMMATRIX transMatrix = DX::XMMatrixTranslation(position.x, position.y, position.z);

    SetWorldMatrix(rotMatrix * transMatrix);
}

void Sprite::Move(float dx, float dy, float dz)
{
    position.x += dx;
    position.y += dy;
    position.z += dz;

    UpdateWorldMatrix();
}

float Sprite::GetPosX() const
{
    return position.x;
}