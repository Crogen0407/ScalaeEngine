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
#include "../../../Piplines/DirectX11/03.Rasterizer/Public/RasterizerState.h"
#include "../../../Piplines/DirectX11/03.Rasterizer/Public/SamplerState.h"
#include "../../../Piplines/DirectX11/05.OutputMerger/Public/BlendState.h"
class Pipeline;

class GameObject
{
public:
	GameObject(ComPtr<ID3D11Device> device, ComPtr<ID3D11DeviceContext> deviceContext);
	~GameObject();

	void Update();
	void Render(shared_ptr<Pipeline> pipeline);

private:
	// DirectX 11 device and context
	ComPtr<ID3D11Device> _device = nullptr;

	shared_ptr<VertexBuffer> _vertexBuffer;
	shared_ptr<IndexBuffer> _indexBuffer;
	shared_ptr<InputLayout> _inputLayout;
	shared_ptr<VertexShader> _vertexShader = nullptr;
	shared_ptr<RasterizerState> _rasterizerState = nullptr;
	shared_ptr<PixelShader> _pixelShader = nullptr;
	shared_ptr<SamplerState> _samplerState = nullptr;
	shared_ptr<BlendState> _blendState = nullptr;
	shared_ptr<Texture> _texture = nullptr;

private:
	shared_ptr<Geometry<VertexTextureData>> _geometry;
	TransformData _transformData;
	shared_ptr<ConstantBuffer<TransformData>> _constantBuffer = nullptr;

	Vector3D _localPosition = { 0.f, 0.f, 0.f };
	Vector3D _localRotation = { 0., 0.f, 0.f };
	Vector3D _localScale = { 1.0f, 1.0f, 1.0f };
};