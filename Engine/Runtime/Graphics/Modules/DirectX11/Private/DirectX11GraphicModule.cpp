#include "DirectX11GraphicModule.h"
#include "../../../Geometry/GeometryFactory/Public/GeometryFactory.h"
#include "../../../../../Sources/Developer/GameObjects/Public/GameObject.h"

void DirectX11GraphicModule::Initialize(HWND hWnd)
{
	CeateDeviceAndSwapChain(hWnd);
	CreateRenderTargetView();
	SetViewport();

	_pipeline = make_shared<Pipeline>(_deviceContext);
	_gameObject = make_shared<GameObject>(_device, _deviceContext);
}

void DirectX11GraphicModule::CeateDeviceAndSwapChain(HWND hWnd)
{
	DXGI_SWAP_CHAIN_DESC desc = {};
	ZeroMemory(&desc, sizeof(desc));
	{
		desc.BufferDesc.Width = SCREEN_WIDTH;
		desc.BufferDesc.Height = SCREEN_HEIGHT;
		desc.BufferDesc.RefreshRate.Numerator = 60;
		desc.BufferDesc.RefreshRate.Denominator = 1;
		desc.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
		desc.BufferDesc.ScanlineOrdering = DXGI_MODE_SCANLINE_ORDER_UNSPECIFIED;
		desc.BufferDesc.Scaling = DXGI_MODE_SCALING_UNSPECIFIED;
		desc.SampleDesc.Count = 1; // No multi-sampling
		desc.SampleDesc.Quality = 0;
		desc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
		desc.BufferCount = 1; // Double buffering
		desc.OutputWindow = hWnd;
		desc.Windowed = true; // Windowed mode
		desc.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;
	}

	// Create device and swap chain
	HRESULT hr = ::D3D11CreateDeviceAndSwapChain(
		nullptr,
		D3D_DRIVER_TYPE_HARDWARE,
		nullptr,
		0,
		nullptr,
		0,
		D3D11_SDK_VERSION,
		&desc,
		_swapChain.GetAddressOf(),
		_device.GetAddressOf(),
		nullptr,
		_deviceContext.GetAddressOf()
	);

	CHECK(hr);
}

void DirectX11GraphicModule::CreateRenderTargetView()
{
	HRESULT hr;

	ComPtr<ID3D11Texture2D> backBuffer = nullptr;
	hr = _swapChain->GetBuffer(0, __uuidof(ID3D11Texture2D), reinterpret_cast<void**>(backBuffer.GetAddressOf()));
	CHECK(hr);

	hr = _device->CreateRenderTargetView(backBuffer.Get(), nullptr, _renderTargetView.GetAddressOf());
	CHECK(hr);
}

void DirectX11GraphicModule::SetViewport()
{
	_viewport.TopLeftX = 0.f;
	_viewport.TopLeftY = 0.f;
	_viewport.Width = static_cast<float>(SCREEN_WIDTH);
	_viewport.Height = static_cast<float>(SCREEN_HEIGHT);
	_viewport.MinDepth = 0.f;
	_viewport.MaxDepth = 1.f;
}

void DirectX11GraphicModule::RenderBegin()
{
	_gameObject->Update();

	// Clear the render target view
	const Color clearColor = { 0.0f, 0.2f, 0.4f, 1.0f }; // RGBA
	_deviceContext->OMSetRenderTargets(1, _renderTargetView.GetAddressOf(), nullptr);
	_deviceContext->ClearRenderTargetView(_renderTargetView.Get(), clearColor);
	_deviceContext->RSSetViewports(1, &_viewport);

	_gameObject->Render(_pipeline);
}

void DirectX11GraphicModule::RenderEnd()
{
	// Present the back buffer to the screen
	HRESULT hr = _swapChain->Present(1, 0); // VSync enabled
	CHECK(hr);
}