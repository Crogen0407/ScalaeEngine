#pragma once

class SamplerState
{
public:
	SamplerState(ComPtr<ID3D11Device> device);
	~SamplerState() = default;

	ComPtr<ID3D11SamplerState> Get() { return _samplerState; }

	void Create();

private:
	ComPtr<ID3D11Device> _device = nullptr;
	ComPtr<ID3D11SamplerState> _samplerState = nullptr;
};