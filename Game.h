#pragma once
#include <vector>
#include <SDL3/SDL.h>

class Game
{
public:
	Game();
	bool Initialize();
	void RunLoop();
	void Shutdown();

	void AddActor(class Actor* actor);
	void RemoveActor(class Actor* actor);
private:
	void HandleInput();
	void UpdateGame();
	void Render();

	void LoadData();
	void UnloadData();

	SDL_Window* mWindow;
	SDL_GLContext mContext;

	Uint64 mTicksCount;
	bool mIsRunning;

	std::vector<class Actor*> mActors;
	std::vector<class Actor*> mPendingActors;
	bool mUpdatingActors;
};

