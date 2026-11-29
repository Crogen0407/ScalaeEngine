#include "GeometryFactory.h"

void GeometryFactory::CreateRectangle(shared_ptr<Geometry<VertexColorData>> geometry, Color color)
{
	std::vector<VertexColorData> vertices;
	vertices.resize(4);

	// 12
	// 03
	vertices[0].position = { -0.5f, -0.5f, 0.0f };
	vertices[0].color = color;

	vertices[1].position = { -0.5f, 0.5f, 0.0f };
	vertices[1].color = color;

	vertices[2].position = { 0.5f, 0.5f, 0.0f };
	vertices[2].color = color;

	vertices[3].position = { 0.5f, -0.5f, 0.0f };
	vertices[3].color = color;

	geometry->SetVertices(vertices);
	std::vector<UINT> indices = { 0, 1, 2, 0, 2, 3 };
	geometry->SetIndices(indices);
}

void GeometryFactory::CreateRectangle(shared_ptr<Geometry<VertexTextureData>> geometry)
{
	std::vector<VertexTextureData> vertices;
	vertices.resize(4);

	// 12
	// 03
	vertices[0].position = { -0.5f, -0.5f, 0.0f };
	vertices[0].uv = { 0.f, 1.f };

	vertices[1].position = { -0.5f, 0.5f, 0.0f };
	vertices[1].uv = { 0.f, 0.f };

	vertices[2].position = { 0.5f, 0.5f, 0.0f };
	vertices[2].uv = { 1.f, 0.f };

	vertices[3].position = { 0.5f, -0.5f, 0.0f };
	vertices[3].uv = { 1.f, 1.f };

	geometry->SetVertices(vertices);
	std::vector<UINT> indices = { 0, 1, 2, 0, 2, 3 };
	geometry->SetIndices(indices);
}