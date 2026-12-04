#include "Transform.h"
#include "../../../../../Types/Matrix.h"
Transform::Transform()
{
	
}

Transform::~Transform()
{
}

void Transform::Initialize()
{
}

void Transform::Update()
{
}

Vector3D QuaternionToEuler(float x, float y, float z, float w) {
	// Roll (x-axis rotation)
	float sinr_cosp = 2.0 * (w * x + y * z);
	float cosr_cosp = 1.0 - 2.0 * (x * x + y * y);
	float roll = std::atan2(sinr_cosp, cosr_cosp);

	// Pitch (y-axis rotation)
	float sinp = 2.0 * (w * y - z * x);
	float pitch;
	if (std::abs(sinp) >= 1.0) {
		pitch = std::copysign(PI / 2.0, sinp);
	}
	else {
		pitch = std::asin(sinp);
	}

	// Yaw (z-axis rotation)
	float siny_cosp = 2.0 * (w * z + x * y);
	float cosy_cosp = 1.0 - 2.0 * (y * y + z * z);
	float yaw = std::atan2(siny_cosp, cosy_cosp);

	return { roll, pitch, yaw };
}

void Transform::UpdateTransform()
{
	Matrix4x4 matScale = Matrix4x4::CreateScale(_localScale.x, _localScale.y, _localScale.z);
	Matrix4x4 matRotation = Matrix4x4::CreateRotationX(_localRotation.x);
	matRotation *= Matrix4x4::CreateRotationY(_localRotation.y);
	matRotation *= Matrix4x4::CreateRotationZ(_localRotation.z);
	Matrix4x4 matTranslation = Matrix4x4::CreateTranslation(_localPosition.x, _localPosition.y, _localPosition.z);

	_localMatrix = matScale * matRotation * matTranslation;
	if (HasParent())
	{
		_worldMatrix = _localMatrix * _parent->GetWorldMatrix();
	}
	else
	{
		_worldMatrix = _localMatrix;
	}

	DirectX::SimpleMath::Vector3 scale;
	DirectX::SimpleMath::Quaternion rotation;
	DirectX::SimpleMath::Vector3 translation;
	_worldMatrix.Decompose(scale, rotation, translation);
	_scale = { scale.x, scale.y, scale.z };
	_rotation = QuaternionToEuler(rotation.x, rotation.y, rotation.z, rotation.w);
	_position = { translation.x, translation.y, translation.z };

	_right = Vector3D::TransformNormal(Vector3D::Right, _worldMatrix);
	_up = Vector3D::TransformNormal(Vector3D::Up, _worldMatrix);
	_forward = Vector3D::TransformNormal(Vector3D::Backward, _worldMatrix);

	// Children update
	for (auto& child : _children)
		child->UpdateTransform();
}

void Transform::SetScale(const Vector3D& scale)
{
	if (HasParent())
	{
		Vector3D parentScale = _parent->GetScale();
		Vector3D localScale = 
		{ 
			scale.x / parentScale.x, 
			scale.y / parentScale.y, 
			scale.z / parentScale.z 
		};
		SetLocalScale(localScale);
	}
	else
		SetLocalScale(scale);
}

void Transform::SetRotation(const Vector3D& rotation)
{
	if (HasParent())
	{
		Matrix4x4 inverseMatrix = _parent->GetWorldMatrix().Invert();
		Vector3D localRotation;
		localRotation.TransformNormal(rotation, inverseMatrix);
		SetLocalRotation(localRotation);
	}
	else
		SetLocalRotation(rotation);
}

void Transform::SetPosition(const Vector3D& position)
{
	if (HasParent())
	{
		Matrix4x4 worldToParentLocalMatrix = _parent->GetWorldMatrix().Invert();
		Vector3D localPosition;
		localPosition.Transform(position, worldToParentLocalMatrix);
		SetLocalPosition(localPosition);
	}
	else
		SetLocalPosition(position);
}
