#include "Game.h"
#include <SDL3/SDL_log.h>
#include <GL/glew.h>

#include <algorithm>

const int FPS = 1 / 60;

Game::Game()
    : mWindow(NULL), mContext(NULL), mTicksCount(0), mIsRunning(false), mUpdatingActors(false)
{}
bool Game::Initialize()
{
    if (!SDL_Init(SDL_INIT_VIDEO))
    {
        SDL_Log("Failed to Initialize SDL: %s", SDL_GetError());
        return false;
    }

    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 4);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 6);

    SDL_GL_SetAttribute(SDL_GL_RED_SIZE, 8);
    SDL_GL_SetAttribute(SDL_GL_GREEN_SIZE, 8);
    SDL_GL_SetAttribute(SDL_GL_BLUE_SIZE, 8);

    SDL_GL_SetAttribute(SDL_GL_ACCELERATED_VISUAL, 1);

    mWindow = SDL_CreateWindow("Physics Engine", 800, 600, SDL_WINDOW_OPENGL);

    if (!mWindow)
    {
        SDL_Log("Failed to Create Window: %s", SDL_GetError());
        return false;
    }

    mContext = SDL_GL_CreateContext(mWindow);
    if (!mContext)
    {
        SDL_Log("Failed to create openGL Context: %s", SDL_GetError());
        return false;
    }

    int status = glewInit();
    if (status != GLEW_OK)
    {
        SDL_Log("Failed to Init glew: %s", glewGetErrorString(status));
        return false;
    }

    SDL_Log("Created window.\nglew version: %s", glGetString(GL_VERSION));
    mIsRunning = true;
    mTicksCount = SDL_GetTicks();

    LoadData();
    return true;
}

void Game::RunLoop()
{
    while (mIsRunning)
    {
        HandleInput();
        UpdateGame();
        Render();
    }
}

void Game::Shutdown()
{
    UnloadData();
    SDL_GL_DestroyContext(mContext);
    SDL_DestroyWindow(mWindow);
    SDL_Quit();
}

void Game::AddActor(Actor* actor)
{
    if (mUpdatingActors)
    {
        mPendingActors.push_back(actor);
    }
    else
    {
        mActors.push_back(actor);
    }
}

void Game::RemoveActor(Actor* actor)
{
    auto iter = std::find(mActors.begin(), mActors.end(), actor);
    if (iter != mActors.end())
    {
        std::iter_swap(iter, mActors.end() - 1);
        mActors.pop_back();
    }
    else
    {
        iter = std::find(mPendingActors.begin(), mPendingActors.end(), actor);
        if (iter != mPendingActors.end())
        {
            std::iter_swap(iter, mPendingActors.end() - 1);
            mPendingActors.pop_back();
        }
    }
}

void Game::HandleInput()
{
    SDL_Event event;

    while (SDL_PollEvent(&event))
    {
        switch (event.type)
        {
            case SDL_EVENT_QUIT:
                mIsRunning = false;
                break;
        }
    }

    const bool* mKeys = SDL_GetKeyboardState(NULL);

    if (mKeys[SDL_SCANCODE_ESCAPE])
    {
        mIsRunning = false;
    }
}

void Game::UpdateGame()
{
    while (SDL_GetTicks() < mTicksCount + FPS)
    {
        SDL_Delay(mTicksCount + FPS - SDL_GetTicks());
    }

    float deltaTime = (SDL_GetTicks() - mTicksCount) / 1000.0f;
    mTicksCount = SDL_GetTicks();


    mUpdatingActors = true;
    for (Actor* actor : mActors)
    {
        actor->Update(deltaTime);
    }
    mUpdatingActors = false;

    for (Actor* pendingActor : mPendingActors)
    {
        AddActor(pendingActor);
    }
    mPendingActors.clear();

    std::vector<Actor*> deadActors;
    for (Actor* actor : mActors)
    {
        if (actor->GetState() == Actor::DEAD)
            deadActors.push_back(actor);
    }

    while (!deadActors.empty())
        delete deadActors.back();

    deadActors.clear();
}

void Game::Render()
{
    glClearColor(1, 1, 1, 1);
    glClear(GL_COLOR_BUFFER_BIT);

    SDL_GL_SwapWindow(mWindow);
}

void Game::LoadData()
{

}

void Game::UnloadData()
{
    while (!mActors.empty())
    {
        delete mActors.back();
    }
    mActors.clear();
}
