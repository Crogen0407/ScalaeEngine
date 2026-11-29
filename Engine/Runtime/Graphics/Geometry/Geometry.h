#pragma once
#include <vector>
using std::vector;

template<typename T>
class Geometry {
public:
	Geometry() { }
	~Geometry() { }

public:
	unsigned int GetVertexCount() { return static_cast<unsigned int>(_vertices.size()); }
	void* GetVertexData() { return _vertices.data(); }
	const vector<T>& GetVertices() { return _vertices; }

	unsigned int GetIndexCount() { return static_cast<unsigned int>(_indices.size()); }
	void* GetIndexData() { return _indices.data(); }
	const vector<unsigned int>& GetIndices() { return _indices; }

public:
	void AddVertex(const T& vertex) { _vertices.push_back(vertex); }
	void AddVertices(const vector<T>& vertices) { _vertices.insert(_vertices.end(), vertices.begin(), vertices.end()); }
	void SetVertices(const vector<T>& vertices) { _vertices = vertices; }

	void AddIndex(unsigned int index) { _indices.push_back(index); }
	void AddIndices(const vector<T>& indices) { _indices.insert(_indices.end(), indices.begin(), indices.end()); }
	void SetIndices(const vector<unsigned int>& indices) { _indices = indices; }

private:
	vector<T> _vertices;
	vector<unsigned int> _indices;
};