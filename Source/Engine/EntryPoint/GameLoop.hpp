#include <chrono>
#include <thread>

#include "Config.hpp"
#include "Render/Render.hpp"
#include "Input/Input.hpp"
#include "Physics/Physics.hpp"
#include "Scene/Scene.hpp"

class GameLoop
{
public:
    inline static void Init ()
    {
        Render::Init();
        Mesh::Init();

        Input::window = Render::window;

        Scene::AddUniversalStart(Arcarna::Physics::Start, "Physics");
        Scene::AddUniversalUpdate(Arcarna::Physics::Update, "Physics");

        Arcarna::Init();
    }

    inline static void Run ()
    {
        using Clock = std::chrono::steady_clock;

        constexpr auto FrameTime = std::chrono::nanoseconds(1'000'000'000 / Arcarna::Config::FPS);

        Arcarna::Config::IsRunning = true;

        auto NextFrame = Clock::now();

        auto Previous = Clock::now();

        Scene::Universe.System.Start();
        Scene::World.System.Start();

        // int count = 0;
        while (Arcarna::Config::IsRunning)
        {
            NextFrame += FrameTime;

            double dt = std::chrono::duration<double>(Clock::now() - Previous).count();
            Previous = Clock::now();

            Arcarna::Physics::dt = dt;

            Scene::Universe.System.Update();
            Scene::World.System.Update();

            Render::Update();

            // std::cout << std::chrono::duration<double>(Clock::now() - Previous).count() << '\n';
            std::this_thread::sleep_until(NextFrame);
            // ++count;
            // if (count == 20)
            //     break;
        }
    }
};