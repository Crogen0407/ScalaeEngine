#pragma once
class GameObject;
class Component
{
public:
	Component();
	virtual ~Component();

	virtual void Initialize() abstract;
	virtual void Update() abstract;
	
	shared_ptr<GameObject> GetGameObject() { return _owner.lock(); }

protected:
	weak_ptr<GameObject> _owner;
};