#pragma once
#include "../../IGraphicModule.h"
#include "../../../Piplines/DirectX11/Public/Pipeline.h"

class GeometryFactory;
class GameObject;
class DirectX11GraphicModule : public IGraphicModule
{
public:
	void Initialize(HWND hWnd) override;

public:
	void CeateDeviceAndSwapChain(HWND hWnd);
	void CreateRenderTargetView();
	void SetViewport();

public:
	void RenderBegin() override;
	void RenderEnd() override;

public:
	ComPtr<ID3D11Device> GetDevice() { return _device; }
	ComPtr<ID3D11DeviceContext> GetDeviceContext() { return _deviceContext; }

private:
	shared_ptr<Pipeline> _pipeline = nullptr;

	// DirectX 11 device and context
	ComPtr<ID3D11Device> _device						      = nullptr;
	ComPtr<ID3D11DeviceContext> _deviceContext			      = nullptr;
	ComPtr<IDXGISwapChain> _swapChain					      = nullptr;

	ComPtr<ID3D11RenderTargetView> _renderTargetView	      = nullptr;
	D3D11_VIEWPORT _viewport = { 0 };					      

	shared_ptr<GameObject> _gameObject = nullptr;
};