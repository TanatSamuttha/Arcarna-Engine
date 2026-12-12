#pragma once

#include <string_view>

namespace Arcarna::Config
{
    inline constexpr unsigned int FPS = 60;
    inline constexpr float WindowWidth = 640;
    inline constexpr float WindowHeight = 480;
    inline constexpr float Aspect = WindowWidth / WindowHeight;
    inline constexpr std::string_view WindowName = "My Game";
    
    inline float dt;

    inline bool IsRunning;
}