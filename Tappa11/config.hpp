#pragma once

#include <SFML/Graphics.hpp>
#include "../resources/sprite_sheet.hpp"
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <string>
#include <vector>

inline const char* window_title = "11 - Gioco finale";
inline const unsigned window_width = 800;
inline const unsigned window_height = 600;
inline const float max_frame_rate = 60;
inline const char* font_path = "resources/Arial.ttf";

inline const sf::Vector2f bird_initial_size = {36.f, 28.f};
inline const sf::Vector2f bird_initial_pos = {160.f, 240.f};
inline const float bird_gravity = 1200.f;
inline const float bird_flap_impulse = -380.f;
inline const float bird_max_fall_speed = 600.f;

inline const float ground_height = 100.f;
inline const float ground_scroll_speed = 200.f;
inline const float ground_border_height = 10.f;

inline const float pipe_width = 70.f;
inline const float pipe_gap = 160.f;
inline const float pipe_speed = 200.f;
inline const float pipe_spacing = 250.f;
inline const float min_pipe_margin = 50.f;
inline const float pipe_lip_height = 12.f;

inline const float background_parallax_factor = 0.25f;

inline const sf::IntRect bird_tex_rect({381, 187}, {17, 12});

inline const sf::IntRect top_pipe_tex_rect_body({153, 3}, {24, 148});
inline const sf::IntRect bottom_pipe_tex_rect_body({181, 15}, {24, 148});
inline const sf::IntRect top_pipe_tex_rect_lip({152, 151}, {26, 12});
inline const sf::IntRect bottom_pipe_tex_rect_lip({180, 3}, {26, 12});

inline const sf::IntRect ground_tex_rect_top({215, 10}, {168, 10});
inline const sf::IntRect ground_tex_rect_body({215, 20}, {168, 46});
inline const sf::IntRect background_tex_rect({3, 0}, {144, 256});

inline const sf::IntRect title_tex_rect({152, 200}, {89, 24});
inline const sf::IntRect play_button_tex_rect({267, 139}, {52, 29});
inline const sf::IntRect game_over_tex_rect({152, 173}, {96, 21});
inline const sf::IntRect retry_button_tex_rect({267, 139}, {52, 29});
