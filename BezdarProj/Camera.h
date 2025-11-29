#pragma once

#include <DirectXMath.h>

namespace DX = DirectX;

class Camera
{
public:
    Camera(DX::XMFLOAT3 startPos = { 0.0f, 0.0f, -1.0f });

    void Update(float dt);

    DX::XMMATRIX GetViewMatrix() const;

   void Follow(const DX::XMFLOAT3& targetPos);

   void SetXBounds(float left, float right)
    {
        LeftBoundX = left;
        RightBoundX = right;
    }
    
   float GetPosX() const { return position.x; }

private:
    DX::XMFLOAT3 position;

    float pitch = 0.0f; // rotation X 
    float yaw = 0.0f;   // rotation Y 

    float LeftBoundX;
    float RightBoundX;

    float movementSpeed = 8.0f; 
};