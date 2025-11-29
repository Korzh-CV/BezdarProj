#include "AnimatedSprite.h"
#include "D3DGraphics.h"
#include "Vertex.h" 

namespace DX = DirectX;

AnimatedSprite::AnimatedSprite(
    ID3D11Device* pDevice,
    ID3D11DeviceContext* pContext,
    const wchar_t* textureFilename,
    D3DGraphics& gfx
) : Sprite(pDevice, pContext, textureFilename, gfx)
{
}

void AnimatedSprite::SetAnimation(int numFramesX, float duration)
{
    totalFrames = numFramesX;
    timePerFrame = duration;
    frameWidthUV = 1.0f / (float)totalFrames;
    currentFrame = 0;
    timeElapsed = 0.0f;
}

void AnimatedSprite::Update(float dt)
{
    if (!isPlaying)
    {
        return;
    }

    Sprite::UpdateWorldMatrix(); 

    timeElapsed += dt;

    if (timeElapsed >= timePerFrame)
    {
        while (timeElapsed >= timePerFrame)
        {
            currentFrame = (currentFrame + 1) % totalFrames;
            timeElapsed -= timePerFrame; 
        }
    }
}

void AnimatedSprite::UpdateVertexBuffer(ID3D11DeviceContext* pContext)
{
    std::vector<Vertex> vertices_to_write = m_baseVertices;

    float uv_start = currentFrame * frameWidthUV;
    float uv_end = uv_start + frameWidthUV;

    vertices_to_write[0].uv = { uv_start, 0.0f }; 
    vertices_to_write[1].uv = { uv_end, 0.0f };   
    vertices_to_write[2].uv = { uv_start, 1.0f }; 

    vertices_to_write[3].uv = { uv_end, 0.0f };   
    vertices_to_write[4].uv = { uv_end, 1.0f };   
    vertices_to_write[5].uv = { uv_start, 1.0f };

    D3D11_MAPPED_SUBRESOURCE ms;
    HRESULT hr = pContext->Map(pVertexBuffer.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &ms);
    if (FAILED(hr)) return;

    std::memcpy(ms.pData, vertices_to_write.data(), sizeof(Vertex) * vertices_to_write.size());

    pContext->Unmap(pVertexBuffer.Get(), 0);
}

void AnimatedSprite::Draw(D3DGraphics& gfx, const DX::XMMATRIX& viewMatrix) const
{
    const_cast<AnimatedSprite*>(this)->UpdateVertexBuffer(gfx.pContext.Get());

    Sprite::Draw(gfx, viewMatrix);
}

void AnimatedSprite::StopAnimation()
{
    if (isPlaying)
    {
        isPlaying = false;

        currentFrame = 0;
        timeElapsed = 0.0f;

    }
}