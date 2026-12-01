#pragma once

enum ShaderScope
{
	SS_NONE = 0,
	SS_VERTEXSHADER = 1 << 0,
	SS_PIXELSHADER = 1 << 1,
	SS_BOTH = SS_VERTEXSHADER | SS_PIXELSHADER
};

class Shader
{
public:
	Shader(ComPtr<ID3D11Device> device);
	virtual ~Shader();

	virtual void Create(const wstring& path, const string& name, const string& version) abstract;

	ComPtr<ID3DBlob> GetBlob() { return _blob; }

protected:
	void LoadShaderFormFile(const wstring& path, const string& name, const string& version);

protected:
	wstring _path;
	string _name;
	ComPtr<ID3D11Device> _device			 = nullptr;
	ComPtr<ID3DBlob> _blob				 = nullptr;
};

class VertexShader : public Shader
{
public:
	VertexShader(ComPtr<ID3D11Device> device) : Shader(device) {}
	~VertexShader() = default;

	ComPtr<ID3D11VertexShader> Get() { return _vertexShader; }

	void Create(const wstring& path, const string& name, const string& version) override;

protected:
	ComPtr<ID3D11VertexShader> _vertexShader = nullptr;
};


class PixelShader : public Shader
{
public:
	PixelShader(ComPtr<ID3D11Device> device) : Shader(device) {}
	~PixelShader() = default;

	ComPtr<ID3D11PixelShader> Get() { return _pixelShader; }

	void Create(const wstring& path, const string& name, const string& version) override;

protected:
	ComPtr<ID3D11PixelShader> _pixelShader = nullptr;
};