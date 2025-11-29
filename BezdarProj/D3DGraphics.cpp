
#include "D3DGraphics.h"
#include <d3dcompiler.h> 
#include <stdexcept>     

namespace wrl = Microsoft::WRL;
namespace DX = DirectX;

DX::XMMATRIX D3DGraphics::GetViewMatrix(const Camera& cam) const
{
    return cam.GetViewMatrix(); 
}

DX::XMMATRIX D3DGraphics::GetProjectionMatrix() const
{
    return projectionMatrix;
}

ID3D11Device* D3DGraphics::GetDevice() const
{
    return pDevice.Get();
}

ID3D11SamplerState* D3DGraphics::GetSamplerState() const
{
    return pSamplerState.Get();
}

ID3D11BlendState* D3DGraphics::GetBlendState() const
{
    return pBlendStateAlpha.Get();
}

D3DGraphics::D3DGraphics(HWND hWnd, int width, int height)
{
    // 1. SWAP CHAIN
    DXGI_SWAP_CHAIN_DESC sd = {};
    sd.BufferDesc.Width = width;
    sd.BufferDesc.Height = height;
    sd.BufferDesc.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
    sd.BufferDesc.RefreshRate.Numerator = 0;
    sd.BufferDesc.RefreshRate.Denominator = 0;
    sd.SampleDesc.Count = 1;
    sd.SampleDesc.Quality = 0;
    sd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    sd.BufferCount = 1;
    sd.OutputWindow = hWnd;
    sd.Windowed = TRUE;
    sd.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;
    sd.Flags = 0;

	// 2. CREATE DEVICE AND SWAP CHAIN
    D3D11CreateDeviceAndSwapChain(
        nullptr,
        D3D_DRIVER_TYPE_HARDWARE,
        nullptr,
        D3D11_CREATE_DEVICE_DEBUG,
        nullptr,
        0,
        D3D11_SDK_VERSION,
        &sd,
        &pSwap,
        &pDevice,
        nullptr,
        &pContext
    );

	// 3. Get the back buffer and create a render target view
    wrl::ComPtr<ID3D11Resource> pBackBuffer;
    pSwap->GetBuffer(0, __uuidof(ID3D11Resource), &pBackBuffer);
    pDevice->CreateRenderTargetView(pBackBuffer.Get(), nullptr, &pTarget);

	// 4. CREATE DEPTH STENCIL BUFFER(Z-buffer)
    D3D11_DEPTH_STENCIL_DESC dsDesc = {};
    dsDesc.DepthEnable = TRUE;
    dsDesc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ALL;
    dsDesc.DepthFunc = D3D11_COMPARISON_LESS;

    wrl::ComPtr<ID3D11DepthStencilState> pDSState;
    pDevice->CreateDepthStencilState(&dsDesc, &pDSState);
    pContext->OMSetDepthStencilState(pDSState.Get(), 1);

    wrl::ComPtr<ID3D11Texture2D> pDepthStencil;
    D3D11_TEXTURE2D_DESC descDepth = {};
    descDepth.Width = width;
    descDepth.Height = height;
    descDepth.MipLevels = 1;
    descDepth.ArraySize = 1;
    descDepth.Format = DXGI_FORMAT_D24_UNORM_S8_UINT;
    descDepth.SampleDesc.Count = 1;
    descDepth.SampleDesc.Quality = 0;
    descDepth.Usage = D3D11_USAGE_DEFAULT;
    descDepth.BindFlags = D3D11_BIND_DEPTH_STENCIL;
    pDevice->CreateTexture2D(&descDepth, nullptr, &pDepthStencil);

    D3D11_DEPTH_STENCIL_VIEW_DESC dsvDesc = {};
    dsvDesc.Format = descDepth.Format;
    dsvDesc.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2D;
    dsvDesc.Texture2D.MipSlice = 0;
    pDevice->CreateDepthStencilView(pDepthStencil.Get(), &dsvDesc, &pDSV);

    // 5. Output Merger Stage
    pContext->OMSetRenderTargets(1, pTarget.GetAddressOf(), pDSV.Get());

    // 6. VIEWPORT
    D3D11_VIEWPORT vp = {};
    vp.Width = (float)width;
    vp.Height = (float)height;
    vp.MinDepth = 0.0f;
    vp.MaxDepth = 1.0f;
    vp.TopLeftX = 0.0f;
    vp.TopLeftY = 0.0f;
    pContext->RSSetViewports(1, &vp);

    // 7. VS
    wrl::ComPtr<ID3DBlob> pVShaderBlob;
    wrl::ComPtr<ID3DBlob> pErrorBlobVS;

    HRESULT hr = D3DCompileFromFile(
        L"ColorVS.hlsl",
        nullptr,
        D3D_COMPILE_STANDARD_FILE_INCLUDE,
        "main",
        "vs_5_0",
        D3DCOMPILE_DEBUG,
        0,
        &pVShaderBlob,
        &pErrorBlobVS
    );

    if (FAILED(hr))
    {
        if (pErrorBlobVS)
        {
            OutputDebugStringA((char*)pErrorBlobVS->GetBufferPointer());
        }
        throw std::exception("Failed to compile Vertex Shader!");
    }

    pDevice->CreateVertexShader(pVShaderBlob->GetBufferPointer(), pVShaderBlob->GetBufferSize(), nullptr, &pVertexShader);


    // 8. Input Layout
    D3D11_INPUT_ELEMENT_DESC ied[] =
    {
        { "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0 },
        { "COLOR", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, D3D11_APPEND_ALIGNED_ELEMENT, D3D11_INPUT_PER_VERTEX_DATA, 0 },
        { "TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, D3D11_APPEND_ALIGNED_ELEMENT, D3D11_INPUT_PER_VERTEX_DATA, 0 }, 
    };

    pDevice->CreateInputLayout(
        ied,
        (UINT)std::size(ied),
        pVShaderBlob->GetBufferPointer(),
        pVShaderBlob->GetBufferSize(),
        &pInputLayout
    );

    pContext->IASetInputLayout(pInputLayout.Get());


    // 9. PS
    wrl::ComPtr<ID3DBlob> pPShaderBlob;
    wrl::ComPtr<ID3DBlob> pErrorBlobPS;

    hr = D3DCompileFromFile(
        L"ColorPS.hlsl",
        nullptr,
        D3D_COMPILE_STANDARD_FILE_INCLUDE,
        "main",
        "ps_5_0",
        D3DCOMPILE_DEBUG,
        0,
        &pPShaderBlob,
        &pErrorBlobPS
    );

    if (FAILED(hr))
    {
        if (pErrorBlobPS)
        {
            OutputDebugStringA((char*)pErrorBlobPS->GetBufferPointer());
        }
        throw std::exception("Failed to compile Pixel Shader!");
    }

    pDevice->CreatePixelShader(pPShaderBlob->GetBufferPointer(), pPShaderBlob->GetBufferSize(), nullptr, &pPixelShader);


	// 10. CONSTANT BUFFER
    D3D11_BUFFER_DESC cbd = {};
    cbd.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
    cbd.Usage = D3D11_USAGE_DYNAMIC;
    cbd.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
    cbd.MiscFlags = 0;
    cbd.ByteWidth = sizeof(CBuffer);
    cbd.StructureByteStride = 0;

    pDevice->CreateBuffer(&cbd, nullptr, &pConstantBuffer);

    D3D11_SAMPLER_DESC sampDesc = {};
    sampDesc.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR; 
    sampDesc.AddressU = D3D11_TEXTURE_ADDRESS_WRAP;
    sampDesc.AddressV = D3D11_TEXTURE_ADDRESS_WRAP;
    sampDesc.AddressW = D3D11_TEXTURE_ADDRESS_WRAP;
    sampDesc.ComparisonFunc = D3D11_COMPARISON_NEVER;
    sampDesc.MinLOD = 0;
    sampDesc.MaxLOD = D3D11_FLOAT32_MAX;

    pDevice->CreateSamplerState(&sampDesc, &pSamplerState);

    float aspectRatio = (float)width / height;
    projectionMatrix = DX::XMMatrixPerspectiveFovLH(
        DX::XMConvertToRadians(45.0f),
        aspectRatio,
        1.0f,
        100.0f
    );

	
    hr = CoInitialize(nullptr); 
    if (SUCCEEDED(hr))
    {
        hr = CoCreateInstance(
            CLSID_WICImagingFactory,
            nullptr,
            CLSCTX_INPROC_SERVER,
            IID_PPV_ARGS(&pWICFactory)
        );
    }


    // 12. BLEND STATE (Alpha-chanel)
    D3D11_BLEND_DESC blendDesc = {};
    blendDesc.RenderTarget[0].BlendEnable = TRUE;
    blendDesc.RenderTarget[0].SrcBlend = D3D11_BLEND_SRC_ALPHA; 
    blendDesc.RenderTarget[0].DestBlend = D3D11_BLEND_INV_SRC_ALPHA; 
    blendDesc.RenderTarget[0].BlendOp = D3D11_BLEND_OP_ADD;
    blendDesc.RenderTarget[0].SrcBlendAlpha = D3D11_BLEND_ONE;
    blendDesc.RenderTarget[0].DestBlendAlpha = D3D11_BLEND_ZERO;
    blendDesc.RenderTarget[0].BlendOpAlpha = D3D11_BLEND_OP_ADD;
    blendDesc.RenderTarget[0].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL;

    pDevice->CreateBlendState(&blendDesc, &pBlendStateAlpha);
}

//Windows Imaging Component
void D3DGraphics::LoadTexture(
    const wchar_t* filename,
    wrl::ComPtr<ID3D11ShaderResourceView>& pSRV
)
{
    using namespace wrl;

    ComPtr<IWICBitmapDecoder> pDecoder;
    ComPtr<IWICBitmapFrameDecode> pFrame;
    ComPtr<IWICFormatConverter> pConverter;

    HRESULT hr = pWICFactory->CreateDecoderFromFilename(
        filename,
        nullptr,
        GENERIC_READ,
        WICDecodeMetadataCacheOnLoad,
        &pDecoder
    );
    if (FAILED(hr)) { return; }

    hr = pDecoder->GetFrame(0, &pFrame);
    if (FAILED(hr)) {  return; }

    hr = pWICFactory->CreateFormatConverter(&pConverter);
    if (FAILED(hr)) { return; }

    hr = pConverter->Initialize(
        pFrame.Get(),
        GUID_WICPixelFormat32bppBGRA, 
        WICBitmapDitherTypeNone,
        nullptr,
        0.0f,
        WICBitmapPaletteTypeCustom
    );
    if (FAILED(hr)) { return; }

    UINT width, height;
    pConverter->GetSize(&width, &height);

    UINT stride = width * 4; 
    UINT bufSize = stride * height;

    std::vector<BYTE> textureData(bufSize);

    hr = pConverter->CopyPixels(nullptr, stride, bufSize, textureData.data());
    if (FAILED(hr)) { return; }

    D3D11_TEXTURE2D_DESC texDesc = {};
    texDesc.Width = width;
    texDesc.Height = height;
    texDesc.MipLevels = 1;
    texDesc.ArraySize = 1;
    texDesc.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
    texDesc.SampleDesc.Count = 1;
    texDesc.Usage = D3D11_USAGE_DEFAULT;
    texDesc.BindFlags = D3D11_BIND_SHADER_RESOURCE;

    D3D11_SUBRESOURCE_DATA initData = {};
    initData.pSysMem = textureData.data();
    initData.SysMemPitch = stride; 

    ComPtr<ID3D11Texture2D> pTexture;
    pDevice->CreateTexture2D(&texDesc, &initData, &pTexture);

    D3D11_SHADER_RESOURCE_VIEW_DESC srvDesc = {};
    srvDesc.Format = texDesc.Format;
    srvDesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
    srvDesc.Texture2D.MipLevels = 1;

    pDevice->CreateShaderResourceView(pTexture.Get(), &srvDesc, &pSRV);
}

//EndFrame and BeginFrame
void D3DGraphics::EndFrame()
{
    // Present the back buffer to the screen
    pSwap->Present(1u, 0u);
}

void D3DGraphics::BeginFrame(float r, float g, float b)
{
    const float color[] = { r, g, b, 1.0f };
    pContext->ClearRenderTargetView(pTarget.Get(), color);

    pContext->ClearDepthStencilView(pDSV.Get(), D3D11_CLEAR_DEPTH, 1.0f, 0u);
}