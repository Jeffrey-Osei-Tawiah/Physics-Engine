#pragma once
#include <vector>
#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>

class Actor
{
public:
	enum State { ALIVE, PAUSED, DEAD };
	Actor(class Game* game);
	~Actor();

	void AddComponent(class Component* comp);
	void RemoveComponent(class Component* comp);

	void Update(float deltaTime);
	void UpdateComponents(float deltaTime);

	virtual void UpdateActor(float deltaTime) {}

	// getter/setter
	const glm::vec3& GetPosition()const { return mPosition; }
	const glm::vec3& GetScale()const { return mScale; }
	const glm::quat& GetRotation()const { return mRotation; }

	void SetPosition(float x, float y, float z = 0) { mPosition = glm::vec3(x, y, z); }
	void SetPosition(const glm::vec3& pos) { mPosition = pos; }

	void SetScale(float s) { mScale = s * glm::vec3(1); }
	void SetScale(float x, float y, float z = 1) { mScale = glm::vec3(x, y, z); }

	void SetRotation(const glm::quat& rot) { mRotation = rot; }
	void SetRotation(float angle, const glm::vec3& axis) { mRotation = glm::angleAxis(angle, axis); }

	State GetState()const { return mState; }
	void SetState(State state) { mState = state; }
	void Destroy() { SetState(DEAD); }
private:
	State mState;
	glm::vec3 mPosition;
	glm::vec3 mScale;
	glm::quat mRotation;
	class Game* mGame;
	std::vector<class Component*> mComponents;
};