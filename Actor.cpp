#include "Actor.h"
#include "Game.h"
#include "Component.h"

#include <algorithm>

Actor::Actor(Game* game)
	:mGame(game), mPosition(glm::vec3(0)), mScale(glm::vec3(1)), mRotation(glm::quat(1, 0, 0, 0))
{
	mGame->AddActor(this);
}

Actor::~Actor()
{
	while (!mComponents.empty())
	{
		delete mComponents.back();
	}
	mComponents.clear();
	mGame->RemoveActor(this);
}

void Actor::AddComponent(Component* comp)
{
	int updateOrder = comp->GetUpdateOrder();
	auto iter = mComponents.begin();

	for (; iter != mComponents.end(); iter++)
	{
		if ((*iter)->GetUpdateOrder() < updateOrder)continue;
		break;
	}

	mComponents.insert(iter, comp);
}

void Actor::RemoveComponent(Component* comp)
{
	auto iter = std::find(mComponents.begin(), mComponents.end(), comp);
	if (iter != mComponents.end())
	{
		mComponents.erase(iter);
	}
}

void Actor::Update(float deltaTime)
{
	UpdateComponents(deltaTime);
	UpdateActor(deltaTime);
}

void Actor::UpdateComponents(float deltaTime)
{
	for (Component* comp : mComponents)
	{
		comp->Update(deltaTime);
	}
}
