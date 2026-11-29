#pragma once
#include <vector>

struct VertexTextureData
{
	Vector3D position = { 0, 0, 0 };
	Vector2D uv = { 0, 0 };

	static D3D11_INPUT_ELEMENT_DESC descs[];
};

struct VertexColorData
{
	Vector3D position = { 0, 0, 0 };
	Color color = { 0, 0, 0, 0 };

	static D3D11_INPUT_ELEMENT_DESC descs[];
};

struct TransformData
{
	Matrix4x4 matWorld = Matrix4x4::Identity;
	Matrix4x4 matView = Matrix4x4::Identity;
	Matrix4x4 matProjection = Matrix4x4::Identity;
};