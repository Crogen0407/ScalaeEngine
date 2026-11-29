#pragma once
#include <vector>
#include "../../VertexData/Public/VertexData.h"
#include "../../Geometry.h"

class GeometryFactory
{
public:
	static void CreateRectangle(shared_ptr<Geometry<VertexColorData>> geometry, Color color);
	static void CreateRectangle(shared_ptr<Geometry<VertexTextureData>> geometry);
};