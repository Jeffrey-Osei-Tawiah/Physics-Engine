#pragma once

class Component
{
public:
	Component(class Actor* owner, int updateOrder = 100);
	~Component();

	virtual void Update(float deltaTime){}

	int GetUpdateOrder() const { return mUpdateOrder; }
private:
	int mUpdateOrder;
	class Actor* mOwner;
};

