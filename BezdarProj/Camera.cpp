#include "Camera.h"
#include "Keyboard.h" 
#include <Windows.h>

Camera::Camera(DX::XMFLOAT3 startPos)
    : position(startPos)
{
}

DX::XMMATRIX Camera::GetViewMatrix() const
{
    using namespace DX;

    XMVECTOR lookAt = XMVectorSet(0.0f, 0.0f, 1.0f, 0.0f);

    XMMATRIX rotationMatrix = XMMatrixRotationRollPitchYaw(pitch, yaw, 0.0f);
    lookAt = XMVector3TransformCoord(lookAt, rotationMatrix); 

    XMVECTOR pos = XMLoadFloat3(&position);
    XMVECTOR target = XMVectorAdd(pos, lookAt);

    XMVECTOR up = XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f); 

    return XMMatrixLookAtLH(pos, target, up);
}

void Camera::Follow(const DX::XMFLOAT3& targetPos)
{

   if (targetPos.x < LeftBoundX) {
            position.x = LeftBoundX;
            return;
   }
   if (targetPos.x > RightBoundX) {
            position.x = RightBoundX;
            return;
   }
   
   position.x = targetPos.x;
}