#pragma once // Include SimpleMath.h for TransformNormal usage

#include "Matrix.h"

struct Vector2D
{
	float x, y;

	bool operator== (const Vector2D& other) const
	{
		return x == other.x && y == other.y;
	}
	Vector2D& operator+= (const Vector2D& other)
	{
		x += other.x;
		y += other.y;
		return *this;
	}
	Vector2D& operator-= (const Vector2D& other)
	{
		x -= other.x;
		y -= other.y;
		return *this;
	}

	float& operator[](int index)
	{
		if (0 == index)
			return x;
		else
			return y;
	}
};

struct Vector3D
{
	float x, y, z;

	static const Vector3D Zero;
	static const Vector3D One;
	static const Vector3D Right;
	static const Vector3D Up;
	static const Vector3D Forward;
	static const Vector3D Backward;

	bool operator== (const Vector3D& other) const
	{
		return x == other.x && y == other.y && z == other.z;
	}
	Vector3D& operator+= (const Vector3D& other)
	{
		x += other.x;
		y += other.y;
		z += other.z;
		return *this;
	}
	Vector3D& operator-= (const Vector3D& other)
	{
		x -= other.x;
		y -= other.y;
		z -= other.z;
		return *this;
	}
	Vector3D& operator+= (const Vector2D& other)
	{
		x += other.x;
		y += other.y;
		return *this;
	}
	Vector3D& operator-= (const Vector2D& other)
	{
		x -= other.x;
		y -= other.y;
		return *this;
	}

	float& operator[](int index)
	{
		if (0 == index)
			return x;
		else if (1 == index)
			return y;
		else
			return z;
	}

	Vector3D Transform(const Vector3D& vector, const Matrix4x4& matrix) const
	{
		DirectX::SimpleMath::Vector3 newVector;
		DirectX::SimpleMath::Vector3 v(vector.x, vector.y, vector.z);
		auto f = newVector.Transform(v, matrix);
		return { f.x, f.y, f.z };
	}
	static Vector3D TransformNormal(const Vector3D& normal, const Matrix4x4& matrix) 
	{
		DirectX::SimpleMath::Vector3 v(normal.x, normal.y, normal.z);
		DirectX::SimpleMath::Vector3 transformed = DirectX::SimpleMath::Vector3::TransformNormal(v, matrix);
		return { transformed.x, transformed.y, transformed.z };
	}
};

inline const Vector3D Vector3D::Zero = { 0.f, 0.f , 0.f };
inline const Vector3D Vector3D::One = { 1.f, 1.f , 1.f };
inline const Vector3D Vector3D::Right = { 1.f, 0.f, 0.f };
inline const Vector3D Vector3D::Up = { 0.f, 1.f, 0.f };
inline const Vector3D Vector3D::Forward = { 0.f, 0.f, 1.f };
inline const Vector3D Vector3D::Backward = { 0.f, 0.f, -1.f };
