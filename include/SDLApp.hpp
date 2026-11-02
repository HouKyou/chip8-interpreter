#pragma once

#include <SDL3/SDL.h>

#include <array>

#include "Chip8.hpp"

class Debugger;

class SDLApp {
public:
    SDLApp();
    ~SDLApp();

    bool processEvents(std::array<std::uint8_t, Chip8::KeyCount>& keypad, Debugger& debugger);
    void renderDisplay(const std::array<std::uint8_t, Chip8::DisplayWidth * Chip8::DisplayHeight>& display);

private:
    SDL_Window* window_{nullptr};
    SDL_Renderer* renderer_{nullptr};

    static constexpr int Scale{15};
};
