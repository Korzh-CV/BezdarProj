#pragma once

#include "Sprite.h"

class AnimatedSprite : public Sprite
{
public:
    AnimatedSprite(
        ID3D11Device* pDevice,
        ID3D11DeviceContext* pContext,
        const wchar_t* textureFilename,
        D3DGraphics& gfx
    );

    void SetAnimation(
        int numFramesX,          
        float frameDuration      
    );

    void Update(float dt);

    void Draw(D3DGraphics& gfx, const DX::XMMATRIX& viewMatrix) const;

    void PlayAnimation() { isPlaying = true; }
    void StopAnimation();

private:
    int totalFrames = 1;
    int currentFrame = 0;
    float timePerFrame = 0.0f;
    float timeElapsed = 0.0f;
    float frameWidthUV = 1.0f;  

    void UpdateVertexBuffer(ID3D11DeviceContext* pContext);

    bool isPlaying = true;
};
