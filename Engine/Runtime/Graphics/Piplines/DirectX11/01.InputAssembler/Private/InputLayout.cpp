#include "InputLayout.h"

void InputLayout::Create(ComPtr<ID3DBlob> vsBlob, D3D11_INPUT_ELEMENT_DESC desc[], int count)
{
	HRESULT hr;
	hr = _device->CreateInputLayout(desc, count, vsBlob->GetBufferPointer(), vsBlob->GetBufferSize(), _inputLayout.GetAddressOf());
	CHECK(hr);
}
