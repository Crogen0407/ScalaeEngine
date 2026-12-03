#include "GameObject.h"
#include "../../../Geometry/GeometryFactory/Public/GeometryFactory.h"
#include "../../../Piplines/DirectX11/Public/Pipeline.h"

GameObject::GameObject(ComPtr<ID3D11Device> device, ComPtr<ID3D11DeviceContext> deviceContext)
	:_device(device)
{
	_geometry = make_shared<Geometry<VertexTextureData>>();
	GeometryFactory::CreateRectangle(_geometry);

	_vertexBuffer = make_shared<VertexBuffer>(device);
	_vertexBuffer->Create(_geometry->GetVertices());

	_indexBuffer = make_shared<IndexBuffer>(device);
	_indexBuffer->Create(_geometry->GetIndices());

	_vertexShader = make_shared<VertexShader>(device);
	_vertexShader->Create(L"Default.hlsl", "VS", "vs_5_0");

	_inputLayout = make_shared<InputLayout>(device);;
	_inputLayout->Create(_vertexShader->GetBlob(), VertexTextureData::descs, 2);

	_pixelShader = make_shared<PixelShader>(device);
	_pixelShader->Create(L"Default.hlsl", "PS", "ps_5_0");

	_rasterizerState = make_shared<RasterizerState>(device);
	_rasterizerState->Create();

	_blendState = make_shared<BlendState>(device);
	_blendState->Create();


	_constantBuffer = make_shared<ConstantBuffer<TransformData>>(device, deviceContext);
	_constantBuffer->Create();

	_texture = make_shared<Texture>(device);
	_texture->Create(L"stellive.png");

	_samplerState = make_shared<SamplerState>(device);
	_samplerState->Create();
}

GameObject::~GameObject()
{
	
}

void GameObject::Update()
{
	Matrix4x4 matScale = Matrix4x4::CreateScale(_localScale.x, _localScale.y, _localScale.z);
	Matrix4x4 matRotation = Matrix4x4::CreateRotationX(_localRotation.x);
	matRotation *= Matrix4x4::CreateRotationY(_localRotation.y);
	matRotation *= Matrix4x4::CreateRotationZ(_localRotation.z);
	Matrix4x4 matTranslation = Matrix4x4::CreateTranslation(_localPosition.x, _localPosition.y, _localPosition.z);

	Matrix4x4 matWorld = matScale * matRotation * matTranslation;

	_transformData.matWorld = matWorld;
	//_transformData

	_constantBuffer->CopyData(_transformData);
}

void GameObject::Render(shared_ptr<Pipeline> pipeline)
{
	PipelineInfo info;
	info.inputLayout = _inputLayout;
	info.vertexShader = _vertexShader;
	info.pixelShader = _pixelShader;
	info.rasterizerState = _rasterizerState;
	info.blendState = _blendState;
	pipeline->UpdatePipeline(info);

	pipeline->SetVertexBuffer(_vertexBuffer);
	pipeline->SetIndexBuffer(_indexBuffer);
	pipeline->SetConstantBuffer(0, SS_VERTEXSHADER, _constantBuffer);
	pipeline->SetTexture(0, SS_PIXELSHADER, _texture);
	pipeline->SetSamplerState(0, SS_PIXELSHADER, _samplerState);

	pipeline->DrawIndexed(_geometry->GetIndexCount(), 0, 0);
}
