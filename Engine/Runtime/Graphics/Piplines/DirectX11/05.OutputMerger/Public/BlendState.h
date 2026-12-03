#pragma once

class BlendState
{
public:
	BlendState(ComPtr<ID3D11Device> device);
	~BlendState() = default;

	ComPtr<ID3D11BlendState> Get() { return _blendState; }

	void Create(D3D11_RENDER_TARGET_BLEND_DESC blendDesc = 
		{
			true,
			D3D11_BLEND_SRC_ALPHA,
			D3D11_BLEND_INV_SRC_ALPHA,
			D3D11_BLEND_OP_ADD,
			D3D11_BLEND_ONE,
			D3D11_BLEND_ZERO,
			D3D11_BLEND_OP_ADD,
			D3D11_COLOR_WRITE_ENABLE_ALL
		}, float factor = 0.f);

public:
	ReadOnlyProperty<float, BlendState> BlenderFactor = 0.f;
	ReadOnlyProperty<UINT, BlendState> SampleMask = 0xffffffff;

private:
	ComPtr<ID3D11Device> _device = nullptr;
	ComPtr<ID3D11BlendState> _blendState = nullptr;
};