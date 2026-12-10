#pragma once

#include <vector>

#include "ECS/World.hpp"

class GameLoop;

class Scene
{
private:
    inline static std::vector<unsigned int> FreeIds;
    inline static std::vector<Scene> Scenes;
    inline static unsigned int CurrentId;

    unsigned int Id;
    ::World ThisWorld;
    unsigned int ThisCamera;

protected:
    friend class GameLoop;
    inline static ::World Universe;

public:
    inline static ::World World;
    inline static unsigned int MainCameraEntityId;

    Scene () : Id(0) {}

    Scene (int Id) : Id(Id) {}

    inline static unsigned int NewScene ()
    {
        unsigned int NewId = Scenes.size();

        if (!FreeIds.empty())
        {
            NewId = FreeIds.back();
            FreeIds.pop_back();
        }

        if (NewId >= Scenes.size())
        {
            Scenes.resize(NewId + 1);
        }

        return NewId;
    }

    inline static void SetScene (unsigned int Id)
    {
        if (CurrentId == Id) 
            return;

        Scenes[CurrentId].ThisWorld = std::move(World);
        Scenes[CurrentId].ThisCamera = MainCameraEntityId;
        World = std::move(Scenes[Id].ThisWorld);
        MainCameraEntityId = Scenes[Id].ThisCamera;
        CurrentId = Id;
        World.System.Start();
        Universe.System.Start();
    }

    inline static unsigned int GetScene ()
    {
        return CurrentId;
    }

    inline static void RemoveScene (unsigned int Id)
    {
        if (Id == CurrentId)
            throw std::runtime_error("Remove current scene");

        FreeIds.push_back(Id);
        Scenes[Id] = std::move(Scene());
    }

    inline static void AddStart (unsigned int Id, std::function<void()> Callable)
    {
        if (Id == CurrentId)
            World.System.AddStart(Callable);
        else
            Scenes[Id].ThisWorld.System.AddStart(Callable);
    }

    inline static void AddStart (unsigned int Id, std::function<void()> Callable, std::string DebugName)
    {
        if (Id == CurrentId)
            World.System.AddStart(Callable, DebugName);
        else
            Scenes[Id].ThisWorld.System.AddStart(Callable, DebugName);
    }

    inline static void AddUniversalStart (std::function<void()> Callable)
    {
        Universe.System.AddStart(Callable);
    }

    inline static void AddUniversalStart (std::function<void()> Callable, std::string DebugName)
    {
        Universe.System.AddStart(Callable, DebugName);
    }

    inline static void AddUpdate (unsigned int Id, std::function<void()> Callable)
    {
        if (Id == CurrentId)
            World.System.AddUpdate(Callable);
        else
            Scenes[Id].ThisWorld.System.AddUpdate(Callable);
    }

    inline static void AddUpdate (unsigned int Id, std::function<void()> Callable, std::string DebugName)
    {
        if (Id == CurrentId)
            World.System.AddUpdate(Callable, DebugName);
        else
            Scenes[Id].ThisWorld.System.AddUpdate(Callable, DebugName);
    }

    inline static void AddUniversalUpdate (std::function<void()> Callable)
    {
        Universe.System.AddUpdate(Callable);
    }

    inline static void AddUniversalUpdate (std::function<void()> Callable, std::string DebugName)
    {
        Universe.System.AddUpdate(Callable, DebugName);
    }
};