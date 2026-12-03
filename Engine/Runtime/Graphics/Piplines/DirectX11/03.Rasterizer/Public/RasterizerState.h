#pragma once

class RasterizerState
{
public:
	RasterizerState(ComPtr<ID3D11Device> device);
	~RasterizerState() = default;

	ComPtr<ID3D11RasterizerState> Get() { return _rasterizerState; }

	void Create();

private:
	ComPtr<ID3D11Device> _device = nullptr;
	ComPtr<ID3D11RasterizerState> _rasterizerState = nullptr;
};