#pragma once

class Texture
{
public:
	Texture(ComPtr<ID3D11Device> device);
	~Texture() = default;

	ComPtr<ID3D11ShaderResourceView> Get() { return _shaderResourceView; }
	void Create(const wstring& path);

private:
	ComPtr<ID3D11Device> _device;
	ComPtr<ID3D11ShaderResourceView> _shaderResourceView = nullptr;
};