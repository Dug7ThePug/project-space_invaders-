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

    // Player settings
    static constexpr float player_speed = 300.f;
    static constexpr float player_fire_cooldown = 0.7f;

    // Invader shooting
    static constexpr int invader_min_cooldown = 4;
    static constexpr int invader_cooldown_range = 9;

    // Bullet settings
    static constexpr int bullet_pool_size = 256;
    static constexpr float bullet_speed = 200.f;
    static constexpr float inactive_position = -100.f;

    // Explosion settings
    static constexpr float explosion_duration = 1.f;

    // Sprite sheet coordinates
    static constexpr int player_column = 5;
    static constexpr int player_row = 1;

    static constexpr int player_bullet_column = 2;
    static constexpr int invader_bullet_column = 3;
    static constexpr int bullet_row = 1;

    static constexpr int explosion_column = 4;
    static constexpr int explosion_row = 1;
};