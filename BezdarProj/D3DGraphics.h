#pragma once

#include <d3d11.h>
#include <wrl.h> // Для удобного управления COM-объектами (Microsoft::WRL::ComPtr)
#include "Window.h" // Зависимость от класса Window для получения HWND
#include <DirectXMath.h> // Нам понадобятся структуры DirectX для математики
#include <d3dcompiler.h>
#include <wincodec.h>

namespace wrl = Microsoft::WRL;
namespace DX = DirectX;

#include "Drawable.h"
#include "CBuffer.h"
#include "Camera.h"

class D3DGraphics
{
public:
    D3DGraphics(HWND hWnd, int width, int height);

    ~D3DGraphics() = default;

    D3DGraphics(const D3DGraphics&) = delete;
    D3DGraphics& operator=(const D3DGraphics&) = delete;

    void EndFrame(); 
    void BeginFrame(float r, float g, float b); 
    DX::XMMATRIX GetViewMatrix(const Camera& cam) const;
    DX::XMMATRIX GetProjectionMatrix() const;
    ID3D11Device* GetDevice() const;
    ID3D11SamplerState* GetSamplerState() const;
    ID3D11BlendState* GetBlendState() const;
    ID3D11VertexShader* GetVertexShader() const { return pVertexShader.Get(); }
    ID3D11PixelShader* GetPixelShader() const { return pPixelShader.Get(); }
    ID3D11InputLayout* GetInputLayout() const { return pInputLayout.Get(); }
    ID3D11SamplerState* const* GetSamplerStateAddress() const { return pSamplerState.GetAddressOf(); }

    wrl::ComPtr<ID3D11DeviceContext> pContext; 

    wrl::ComPtr<ID3D11VertexShader> pVertexShader;
    wrl::ComPtr<ID3D11PixelShader> pPixelShader;
    wrl::ComPtr<ID3D11InputLayout> pInputLayout;

    wrl::ComPtr<ID3D11Buffer> pConstantBuffer;

    void LoadTexture(
        const wchar_t* filename,
        wrl::ComPtr<ID3D11ShaderResourceView>& pSRV 
    );

private:
    // Main devices of DirectX 11
    wrl::ComPtr<ID3D11Device> pDevice;            
    wrl::ComPtr<IDXGISwapChain> pSwap;            
    wrl::ComPtr<ID3D11SamplerState> pSamplerState;
    wrl::ComPtr<IWICImagingFactory> pWICFactory;
    wrl::ComPtr<ID3D11BlendState> pBlendStateAlpha;

    // Buffers
    wrl::ComPtr<ID3D11RenderTargetView> pTarget;   
    wrl::ComPtr<ID3D11DepthStencilView> pDSV;    

    DX::XMMATRIX projectionMatrix;

};

