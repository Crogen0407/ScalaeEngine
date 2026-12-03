#include "Pipeline.h"

Pipeline::Pipeline(ComPtr<ID3D11DeviceContext> deviceContext)
	:_deviceContext(deviceContext)
{
}

void Pipeline::UpdatePipeline(const PipelineInfo& info)
{
	// IA
	_deviceContext->IASetInputLayout(info.inputLayout->GetData().Get());
	_deviceContext->IASetPrimitiveTopology(info.topology);

	// VS
	if (info.vertexShader)
		_deviceContext->VSSetShader(info.vertexShader->Get().Get(), nullptr, 0);

	// RS
	if (info.rasterizerState)
		_deviceContext->RSSetState(info.rasterizerState->Get().Get());

	// PS
	if (info.pixelShader)
		_deviceContext->PSSetShader(info.pixelShader->Get().Get(), nullptr, 0);

	// OM
	if (info.blendState)
		_deviceContext->OMSetBlendState(info.blendState->Get().Get(), &info.blendState->BlenderFactor.Get(), info.blendState->SampleMask.Get());
}

void Pipeline::SetVertexBuffer(shared_ptr<VertexBuffer> vertexBuffer)
{
	UINT stride = vertexBuffer->Stride.Get();
	UINT offset = vertexBuffer->Offset.Get();
	_deviceContext->IASetVertexBuffers(0, 1, vertexBuffer->GetData().GetAddressOf(), &stride, &offset);
}


void Pipeline::SetIndexBuffer(shared_ptr<IndexBuffer> indexBuffer)
{
	_deviceContext->IASetIndexBuffer(indexBuffer->GetData().Get(), DXGI_FORMAT_R32_UINT, 0);
}

void Pipeline::SetTexture(UINT slot, UINT scope, shared_ptr<Texture> texture)
{
	if (scope & SS_VERTEXSHADER)
		_deviceContext->VSSetShaderResources(slot, 1, texture->Get().GetAddressOf());
	if (scope & SS_PIXELSHADER)
		_deviceContext->PSSetShaderResources(slot, 1, texture->Get().GetAddressOf());
}

void Pipeline::SetSamplerState(UINT slot, UINT scope, shared_ptr<SamplerState> samplerState)
{
	if (scope & SS_VERTEXSHADER)
		_deviceContext->VSSetSamplers(slot, 1, samplerState->Get().GetAddressOf());
	if (scope & SS_PIXELSHADER)
		_deviceContext->PSSetSamplers(slot, 1, samplerState->Get().GetAddressOf());
}

void Pipeline::Draw(UINT vertexCount, UINT startVertexLocation)
{
	_deviceContext->Draw(vertexCount, startVertexLocation);
}

void Pipeline::DrawIndexed(UINT indexCount, UINT startIndexLocation, INT baseVertexLocation)
{
	_deviceContext->DrawIndexed(indexCount, startIndexLocation, baseVertexLocation);
}
