#pragma once
#include "../../Public/Component.h"

class Transform : public Component
{
public:
	Transform();
	~Transform() override;

public:
	virtual void Initialize() override;
	virtual void Update() override;

	void UpdateTransform();

	// Local
	Vector3D GetLocalScale() const { return _localScale; }
	void SetLocalScale(const Vector3D& scale) { _localScale = scale; UpdateTransform(); }
	Vector3D GetLocalRotation() const { return _localRotation; }
	void SetLocalRotation(const Vector3D& rotation) { _localRotation = rotation; UpdateTransform(); }
	Vector3D GetLocalPosition() const { return _localPosition; }
	void SetLocalPosition(const Vector3D& position) { _localPosition = position; UpdateTransform(); }

	// World
	Vector3D GetScale() const { return _scale; }
	void SetScale(const Vector3D& scale);
	Vector3D GetRotation() const { return _rotation; }
	void SetRotation(const Vector3D& rotation);
	Vector3D GetPosition() const { return _position; }
	void SetPosition(const Vector3D& position);
	Matrix4x4 GetWorldMatrix() const { return _worldMatrix; }

	// Hierarchy
	bool HasParent() const { return _parent != nullptr; }
	shared_ptr<Transform> GetParent() const { return _parent; }

	const vector<shared_ptr<Transform>>& GetChildren() const { return _children; }
	void AddChild(shared_ptr<Transform> child) { _children.push_back(child); }

private:
	Vector3D _localPosition = { 0.f, 0.f, 0.f };
	Vector3D _localRotation = { 0., 0.f, 0.f };
	Vector3D _localScale = { 1.0f, 1.0f, 1.0f };

	// Cache
	Matrix4x4 _localMatrix = Matrix4x4::Identity;
	Matrix4x4 _worldMatrix = Matrix4x4::Identity;
	 
	Vector3D _scale = { 1.0f, 1.0f, 1.0f };
	Vector3D _rotation = { 0.f, 0.f, 0.f };
	Vector3D _position = { 0.f, 0.f, 0.f };

	Vector3D _right = { 1.f, 0.f, 0.f };
	Vector3D _up = { 0.f, 1.f, 0.f };
	Vector3D _forward = { 0.f, 0.f, 1.f };
private:
	shared_ptr<Transform> _parent;
	vector<shared_ptr<Transform>> _children;
};