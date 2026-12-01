#pragma once
#include "../../IGraphicModule.h"
#include "../../../Geometry/VertexData/Public/VertexData.h"
#include "../../../Piplines/DirectX11/01.InputAssembler/Public/VertexBuffer.h"
#include "../../../Piplines/DirectX11/01.InputAssembler/Public/IndexBuffer.h"
#include "../../../Piplines/DirectX11/01.InputAssembler/Public/InputLayout.h"
#include "../../../Geometry/Geometry.h"
#include "../../../Shaders/DirectX11/Public/Shader.h"
#include "../../../Shaders/DirectX11/Public/ConstantBuffer.h"
#include "../../../Shaders/DirectX11/Public/Texture.h"

class GeometryFactory;

class DirectX11GraphicModule : public IGraphicModule
{
public:
	void Initialize(HWND hWnd) override;

public:
	void CeateDeviceAndSwapChain(HWND hWnd);
	void CreateRenderTargetView();
	void SetViewport();

public:
	void CreateGeometry();
	void CreateVS();
	void CreatePS();

	void CreateRasterizerState();
	void CreateSamplerState();
	void CreateBlendState();
	void CreateSRV();
	void CreateConstantBuffer();

	void LoadShaderFormFile(const wstring& path, const string& name, const string& version, ComPtr<ID3DBlob>& blob);

public:
	void RenderBegin() override;
	void RenderEnd() override;

public:
	ComPtr<ID3D11Device> GetDevice() { return _device; }
	ComPtr<ID3D11DeviceContext> GetDeviceContext() { return _deviceContext; }

private:
	// DirectX 11 device and context
	ComPtr<ID3D11Device> _device						      = nullptr;
	ComPtr<ID3D11DeviceContext> _deviceContext			      = nullptr;
	ComPtr<IDXGISwapChain> _swapChain					      = nullptr;
														      
	// RTV												      
	ComPtr<ID3D11RenderTargetView> _renderTargetView	      = nullptr;
														      
	// Misc												      
	D3D11_VIEWPORT _viewport = { 0 };					      
														      
	shared_ptr<VertexShader> _vertexShader				      = nullptr;
	shared_ptr<PixelShader> _pixelShader				      = nullptr;
														      
	// RS												      
	ComPtr<ID3D11RasterizerState> _rasterizerState		      = nullptr;
														      
	// SRV												      
	ComPtr<ID3D11SamplerState> _samplerState		          = nullptr;
	ComPtr<ID3D11BlendState> _blendState				      = nullptr;

private:
	shared_ptr<Texture> _texture                              = nullptr;
	shared_ptr<Geometry<VertexTextureData>> _geometry;
	shared_ptr<VertexBuffer> _vertexBuffer;
	shared_ptr<IndexBuffer> _indexBuffer;
	shared_ptr<InputLayout> _inputLayout;

	TransformData _transformData;
	shared_ptr<ConstantBuffer<TransformData>> _constantBuffer = nullptr;

	Vector3D _localPosition = { 0.f, 0.f, 0.f };
	Vector3D _localRotation = { 0., 0.f, 0.f };
	Vector3D _localScale = { 1.0f, 1.0f, 1.0f };

};