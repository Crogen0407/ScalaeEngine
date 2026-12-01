#include "Shader.h"

// Shader
Shader::Shader(ComPtr<ID3D11Device> device)
	: _device(device)
{
}

Shader::~Shader()
{
}

void Shader::LoadShaderFormFile(const wstring& path, const string& name, const string& version)
{
	_path = path;
	_name = name;

	const UINT compileFlags = D3DCOMPILE_DEBUG | D3DCOMPILE_SKIP_OPTIMIZATION;

	HRESULT hr = ::D3DCompileFromFile(
		path.c_str(),
		nullptr,
		D3D_COMPILE_STANDARD_FILE_INCLUDE,
		name.c_str(),
		version.c_str(),
		compileFlags,
		0,
		_blob.GetAddressOf(),
		nullptr
	);

	CHECK(hr);
}

// VertexShader
void VertexShader::Create(const wstring& path, const string& name, const string& version)
{
	LoadShaderFormFile(path, name, version);
	HRESULT hr = _device->CreateVertexShader(_blob->GetBufferPointer(), _blob->GetBufferSize(), nullptr, _vertexShader.GetAddressOf());
	CHECK(hr);
}

// PixelShader
void PixelShader::Create(const wstring& path, const string& name, const string& version)
{
	LoadShaderFormFile(path, name, version);
	HRESULT hr = _device->CreatePixelShader(_blob->GetBufferPointer(), _blob->GetBufferSize(), nullptr, _pixelShader.GetAddressOf());
	CHECK(hr);
}
