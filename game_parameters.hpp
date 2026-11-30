#pragma once

struct Parameters {

    // Game settings
    static constexpr int game_width = 800;
    static constexpr int game_height = 600;
    static constexpr int sprite_size = 32;
    static constexpr int frame_rate = 60;

    // Invader formation
    static constexpr int rows = 3;
    static constexpr int columns = 10;

    // Invader movement
    static constexpr float invader_speed = 20.f;
    static constexpr float invader_acceleration = 5.f;
    static constexpr float invader_drop = 20.f;

    // Invader positioning
    static constexpr float horizontal_spacing = 50.f;
    static constexpr float vertical_spacing = 50.f;
    static constexpr float start_y = 100.f;
};