#pragma once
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

struct PipelineInfo
{
	shared_ptr<InputLayout> inputLayout = nullptr;
	shared_ptr<VertexShader> vertexShader = nullptr;
	shared_ptr<PixelShader> pixelShader = nullptr;
	shared_ptr<RasterizerState> rasterizerState = nullptr;
	shared_ptr<BlendState> blendState = nullptr;
	D3D11_PRIMITIVE_TOPOLOGY topology = D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST;
};

class Pipeline
{
public:
	Pipeline(ComPtr<ID3D11DeviceContext> deviceContext);
	~Pipeline() = default;

	void UpdatePipeline(const PipelineInfo& info);

	void SetVertexBuffer(shared_ptr<VertexBuffer> vertexBuffer);
	void SetIndexBuffer(shared_ptr<IndexBuffer> indexBuffer);

	template<typename T>
	void SetConstantBuffer(UINT slot, UINT scope, shared_ptr<ConstantBuffer<T>> constantBuffer)
	{
		if (scope & SS_VERTEXSHADER)
			_deviceContext->VSSetConstantBuffers(slot, 1, constantBuffer->Get().GetAddressOf());
		if (scope & SS_PIXELSHADER)
			_deviceContext->PSSetConstantBuffers(slot, 1, constantBuffer->Get().GetAddressOf());
	}
	void SetTexture(UINT slot, UINT scope, shared_ptr<Texture> texture);
	void SetSamplerState(UINT slot, UINT scope, shared_ptr<SamplerState> samplerState);

	void Draw(UINT vertexCount, UINT startVertexLocation);
	void DrawIndexed(UINT indexCount, UINT startIndexLocation, INT baseVertexLocation);

private:
	ComPtr<ID3D11DeviceContext> _deviceContext;
};