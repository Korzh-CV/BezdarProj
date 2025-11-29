#define WIN32_LEAN_AND_MEAN
#include <Windows.h>
#include <cmath>
#include <DirectXMath.h>
#include <vector>

#include "Window.h"
#include "D3DGraphics.h"
#include "Drawable.h" 
#include "Sprite.h"
#include "AnimatedSprite.h"
#include "Keyboard.h" 
#include "Camera.h"

namespace DX = DirectX;

int WINAPI WinMain(
    HINSTANCE hInstance,
    HINSTANCE hPrevInstance,
    LPSTR lpCmdLine,
    int nCmdShow)
{
    (void)hPrevInstance;
    (void)lpCmdLine;
    (void)nCmdShow;

    try
    {
        Window wnd(1500, 800, L"DirectX 11");
        D3DGraphics gfx(wnd.GetHandle(), wnd.GetWidth(), wnd.GetHeight());

        LARGE_INTEGER lastTime;
        LARGE_INTEGER currentTime;
        LARGE_INTEGER frequency;

        float timer = 0.0f;
        float dt = 0.0f;

        QueryPerformanceFrequency(&frequency);
        QueryPerformanceCounter(&lastTime);

        const float Aspect_Ratio = (float)wnd.GetWidth() / (float)wnd.GetHeight();

        const float Camera_Z = -1.0f;
        const float Player_Z = 5.0f;
        const float BG_Z = 10.0f;

        const float World_Height_Plr = 2.0f * (Player_Z - Camera_Z)*tan(DX::XMConvertToRadians(45.0f) / 2.0f);
        const float Plr_Scale_Y = World_Height_Plr * 0.40f;
        const float Plr_Scale_X = Plr_Scale_Y;
	
        const float World_Height_BG = 2.0f * (BG_Z - Camera_Z)*tan(DX::XMConvertToRadians(45.0f) / 2.0f);
        const float BG_Scale_Y = World_Height_BG;
        const float BG_Scale_X = BG_Scale_Y * Aspect_Ratio * 2;
        const float worldLeftEdge = -BG_Scale_X / 2.0f;

        AnimatedSprite playerSprite(gfx.GetDevice(), gfx.pContext.Get(), L"player_sheet.png", gfx);
        //AnimatedSprite playerSprite(gfx.GetDevice(), gfx.pContext.Get(), L"player.png", gfx);
        playerSprite.SetAnimation(4, 0.15f); // 4 fps
        playerSprite.SetPosition({ 0.0f, -1.0f, Player_Z });

        //Sprite backgroundSprite(gfx.GetDevice(), gfx.pContext.Get(), L"background.png", gfx);
        Sprite backgroundSprite(gfx.GetDevice(), gfx.pContext.Get(), L"bg.png", gfx);

        Camera cam;
		cam.SetXBounds(-(BG_Scale_X - World_Height_BG * Aspect_Ratio)/2.0f, (BG_Scale_X - World_Height_BG * Aspect_Ratio) / 2.0f);

		float TargetX = 0.0f;

        MSG msg;
        BOOL g_bIsActive = TRUE;

        while (g_bIsActive)
        {
            while (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE))
            {
                if (msg.message == WM_QUIT)
                {
                    g_bIsActive = FALSE;
                }
                TranslateMessage(&msg);
                DispatchMessage(&msg);
            }

            if (g_bIsActive)
            {
                QueryPerformanceCounter(&currentTime);
                dt = (float)(currentTime.QuadPart - lastTime.QuadPart) / frequency.QuadPart;
                lastTime = currentTime;
                timer += dt;

                Keyboard& kbd = Keyboard::GetInstance();
                const float playerSpeed = 5.0f;

                if (kbd.GetTargetFlag()) {

                    if(abs(playerSprite.GetPosX()) > (BG_Scale_X - World_Height_BG * Aspect_Ratio) / 2.0f) {

                        TargetX = ((kbd.GetTargetX() / wnd.GetWidth()) * 2.0f - 1.0f) * (World_Height_Plr * Aspect_Ratio / 2.0) + cam.GetPosX();
                    }
                    else{

                        TargetX = ((kbd.GetTargetX() / wnd.GetWidth()) * 2.0f - 1.0f) * (World_Height_Plr * Aspect_Ratio) + cam.GetPosX();

                    }

                    kbd.SetTargetFlag(false);
                }
                float dx = 0.0f;//!!!


                if(abs(TargetX - playerSprite.GetPosX()) > 0.1f)
                {
                    if (TargetX < playerSprite.GetPosX())
                    {
                        dx -= playerSpeed * dt;
                    }
                    else if (TargetX > playerSprite.GetPosX())
                    {
                        dx += playerSpeed * dt;
                    }
				}

                if (!(dx == 0.0f))
                {
                    playerSprite.PlayAnimation();
                }
                else 
                {
                    playerSprite.StopAnimation(); 
                }

                playerSprite.Move(dx, 0.0f, 0.0f);
                playerSprite.Update(dt);

                cam.Follow(playerSprite.GetPosition());

                gfx.BeginFrame(0.1f, 0.1f, 0.5f);

                DX::XMMATRIX viewMatrix = cam.GetViewMatrix();

                gfx.pContext->VSSetConstantBuffers(0, 1, gfx.pConstantBuffer.GetAddressOf());
                gfx.pContext->VSSetShader(gfx.pVertexShader.Get(), nullptr, 0);
                gfx.pContext->PSSetShader(gfx.pPixelShader.Get(), nullptr, 0);
                gfx.pContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

                const float blendFactor[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
                gfx.pContext->OMSetBlendState(gfx.GetBlendState(), blendFactor, 0xffffffff);

                DX::XMMATRIX worldBG = DX::XMMatrixScaling(BG_Scale_X, BG_Scale_Y, 1.0f) * DX::XMMatrixTranslation(0.0f, 0.0f, BG_Z);
                backgroundSprite.SetWorldMatrix(worldBG);
                backgroundSprite.Draw(gfx, viewMatrix);

                DX::XMMATRIX worldPlayer = DX::XMMatrixScaling(Plr_Scale_X, Plr_Scale_Y, 1.0f) * DX::XMMatrixTranslation(playerSprite.GetPosition().x,  playerSprite.GetPosition().y, Player_Z);
                playerSprite.SetWorldMatrix(worldPlayer);
                playerSprite.Draw(gfx, viewMatrix);

                gfx.EndFrame();
            }
        }
    }
    catch (const std::exception& e)
    {
        MessageBoxA(nullptr, e.what(), "FATAL ERROR", MB_OK | MB_ICONERROR);
    }
    catch (...)
    {
        MessageBoxA(nullptr, "Unknown error.", "FATAL ERROR", MB_OK | MB_ICONERROR);
    }

    return 0;
}