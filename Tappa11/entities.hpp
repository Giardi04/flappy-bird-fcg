#pragma once

#include "config.hpp"

enum class GamePhase
{
    Menu,
    Playing,
    GameOver
};

struct HUD
{
    sf::Font font;
    bool font_loaded;
    sf::IntRect title_rect;
    sf::IntRect play_rect;
    sf::IntRect game_over_rect;
    sf::IntRect retry_rect;
    sf::FloatRect play_bounds;
    sf::FloatRect retry_bounds;

    HUD();
    void draw_menu(sf::RenderWindow& window, const sf::Texture& texture);
    void draw_playing(sf::RenderWindow& window, int score, int best_score);
    void draw_game_over(sf::RenderWindow& window, const sf::Texture& texture,
                        int score, int best_score);
    void draw(sf::RenderWindow& window, const sf::Texture& texture,
              GamePhase phase, int score, int best_score);
    bool is_play_clicked(sf::Vector2f point) const;
    bool is_retry_clicked(sf::Vector2f point) const;
};

struct Bird
{
    sf::Vector2f size;
    sf::Vector2f pos;
    sf::IntRect tex_rect;
    float vel_y;

    Bird();
    void reset();
    void flap();
    void update(float time_delta);
    void draw(sf::RenderWindow& window, sf::Texture& texture);
};

struct Ground
{
    float height;
    float border_height;
    float scroll_x;
    sf::IntRect tex_rect_body;
    sf::IntRect tex_rect_top;

    Ground();
    void reset();
    void update(float time_delta);
    void draw(sf::RenderWindow& window, sf::Texture& texture);
};

struct PipePair
{
    float pos_x;
    float gap_center_y;
    float width;
    float gap;
    float lip_height;
    bool passed;
    sf::IntRect tex_rect_top_body;
    sf::IntRect tex_rect_bottom_body;
    sf::IntRect tex_rect_top_lip;
    sf::IntRect tex_rect_bottom_lip;

    PipePair();
    void update(float time_delta);
    void reset(float new_x, float new_gap_center_y);
    void draw(sf::RenderWindow& window, sf::Texture& texture);
};

struct Background
{
    sf::IntRect tex_rect;
    float scroll_x;

    Background();
    void reset();
    void update(float time_delta);
    void draw(sf::RenderWindow& window, sf::Texture& texture);
};

inline HUD::HUD()
{
    font_loaded = false;
    title_rect = title_tex_rect;
    play_rect = play_button_tex_rect;
    game_over_rect = game_over_tex_rect;
    retry_rect = retry_button_tex_rect;
    play_bounds = sf::FloatRect({0.f, 0.f}, {0.f, 0.f});
    retry_bounds = sf::FloatRect({0.f, 0.f}, {0.f, 0.f});

    if (!font.openFromFile(font_path))
        std::cerr << "Avviso: font non caricato!\n";
    else
        font_loaded = true;
}

inline void HUD::draw_menu(sf::RenderWindow& window, const sf::Texture& texture)
{
    float center_x = static_cast<float>(window_width) * 0.5f;

    float title_scale = 2.f;
    sf::Vector2f title_size(
        static_cast<float>(title_rect.size.x) * title_scale,
        static_cast<float>(title_rect.size.y) * title_scale
    );
    sf::RectangleShape title_sprite(title_size);
    title_sprite.setPosition({center_x - title_size.x * 0.5f, 95.f});
    title_sprite.setTexture(&texture);
    title_sprite.setTextureRect(title_rect);
    window.draw(title_sprite);

    float play_scale = 2.f;
    sf::Vector2f play_size(
        static_cast<float>(play_rect.size.x) * play_scale,
        static_cast<float>(play_rect.size.y) * play_scale
    );
    sf::Vector2f play_pos(center_x - play_size.x * 0.5f, 250.f);
    sf::RectangleShape play_sprite(play_size);
    play_sprite.setPosition(play_pos);
    play_sprite.setTexture(&texture);
    play_sprite.setTextureRect(play_rect);
    window.draw(play_sprite);
    play_bounds = sf::FloatRect(play_pos, play_size);
}

inline void HUD::draw_playing(sf::RenderWindow& window, int score, int best_score)
{
    if (!font_loaded)
        return;

    sf::Text score_text(font, "Score: " + std::to_string(score), 28);
    score_text.setPosition({20.f, 16.f});
    score_text.setFillColor(sf::Color::White);
    score_text.setOutlineColor(sf::Color::Black);
    score_text.setOutlineThickness(2.f);
    window.draw(score_text);

    sf::Text best_text(font, "Best: " + std::to_string(best_score), 28);
    best_text.setPosition({20.f, 52.f});
    best_text.setFillColor(sf::Color::Yellow);
    best_text.setOutlineColor(sf::Color::Black);
    best_text.setOutlineThickness(2.f);
    window.draw(best_text);
}

inline void HUD::draw_game_over(sf::RenderWindow& window, const sf::Texture& texture,
                                int score, int best_score)
{
    draw_playing(window, score, best_score);
    float center_x = static_cast<float>(window_width) * 0.5f;

    sf::Vector2f go_size(
        static_cast<float>(game_over_rect.size.x) * 2.f,
        static_cast<float>(game_over_rect.size.y) * 2.f
    );
    sf::RectangleShape go_sprite(go_size);
    go_sprite.setPosition({center_x - go_size.x * 0.5f, 110.f});
    go_sprite.setTexture(&texture);
    go_sprite.setTextureRect(game_over_rect);
    window.draw(go_sprite);

    if (font_loaded)
    {
        sf::Text final_score(font, "Score: " + std::to_string(score), 32);
        final_score.setPosition({center_x - 55.f, 215.f});
        final_score.setFillColor(sf::Color::White);
        final_score.setOutlineColor(sf::Color::Black);
        final_score.setOutlineThickness(2.f);
        window.draw(final_score);

        sf::Text final_best(font, "Best: " + std::to_string(best_score), 32);
        final_best.setPosition({center_x - 55.f, 255.f});
        final_best.setFillColor(sf::Color::Yellow);
        final_best.setOutlineColor(sf::Color::Black);
        final_best.setOutlineThickness(2.f);
        window.draw(final_best);
    }

    sf::Vector2f retry_size(
        static_cast<float>(retry_rect.size.x) * 2.f,
        static_cast<float>(retry_rect.size.y) * 2.f
    );
    sf::Vector2f retry_pos(center_x - retry_size.x * 0.5f, 320.f);
    sf::RectangleShape retry_sprite(retry_size);
    retry_sprite.setPosition(retry_pos);
    retry_sprite.setTexture(&texture);
    retry_sprite.setTextureRect(retry_rect);
    window.draw(retry_sprite);
    retry_bounds = sf::FloatRect(retry_pos, retry_size);
}

inline void HUD::draw(sf::RenderWindow& window, const sf::Texture& texture,
                      GamePhase phase, int score, int best_score)
{
    if (phase == GamePhase::Menu)
        draw_menu(window, texture);
    else if (phase == GamePhase::Playing)
        draw_playing(window, score, best_score);
    else if (phase == GamePhase::GameOver)
        draw_game_over(window, texture, score, best_score);
}

inline bool HUD::is_play_clicked(sf::Vector2f point) const
{
    return play_bounds.contains(point);
}

inline bool HUD::is_retry_clicked(sf::Vector2f point) const
{
    return retry_bounds.contains(point);
}

inline Bird::Bird()
{
    size = bird_initial_size;
    pos = bird_initial_pos;
    vel_y = 0.f;
    tex_rect = bird_tex_rect;
}

inline void Bird::reset()
{
    size = bird_initial_size;
    pos = bird_initial_pos;
    vel_y = 0.f;
}

inline void Bird::flap()
{
    vel_y = bird_flap_impulse;
}

inline void Bird::update(float time_delta)
{
    vel_y += bird_gravity * time_delta;
    if (vel_y > bird_max_fall_speed)
        vel_y = bird_max_fall_speed;
    pos.y += vel_y * time_delta;

    if (pos.y < 0.f)
    {
        pos.y = 0.f;
        if (vel_y < 0.f)
            vel_y = 0.f;
    }

    float floor_y = static_cast<float>(window_height) - ground_height - size.y;
    if (pos.y > floor_y)
    {
        pos.y = floor_y;
        vel_y = 0.f;
    }
}

inline void Bird::draw(sf::RenderWindow& window, sf::Texture& texture)
{
    sf::RectangleShape bird_sprite(size);
    bird_sprite.setPosition(pos);
    bird_sprite.setTexture(&texture);
    bird_sprite.setTextureRect(tex_rect);
    window.draw(bird_sprite);
}

inline Ground::Ground()
{
    height = ground_height;
    scroll_x = 0.f;
    tex_rect_top = ground_tex_rect_top;
    tex_rect_body = ground_tex_rect_body;
    border_height = ground_border_height;
}

inline void Ground::reset()
{
    scroll_x = 0.f;
}

inline void Ground::update(float time_delta)
{
    float body_height = height - border_height;
    float scale_y = body_height / static_cast<float>(tex_rect_body.size.y);
    float tile_w = static_cast<float>(tex_rect_body.size.x) * scale_y;
    scroll_x += ground_scroll_speed * time_delta;
    if (tile_w > 0.f)
        scroll_x = std::fmod(scroll_x, tile_w);
}

inline void Ground::draw(sf::RenderWindow& window, sf::Texture& texture)
{
    float ground_y = static_cast<float>(window_height) - height;
    float body_height = height - border_height;
    float top_scale_y = border_height / static_cast<float>(tex_rect_top.size.y);
    float top_tile_w = static_cast<float>(tex_rect_top.size.x) * top_scale_y;
    float body_scale_y = body_height / static_cast<float>(tex_rect_body.size.y);
    float body_tile_w = static_cast<float>(tex_rect_body.size.x) * body_scale_y;

    for (float x = -scroll_x; x < static_cast<float>(window_width); x += top_tile_w)
    {
        float draw_x = std::round(x);
        float next_x = std::round(x + top_tile_w);
        sf::RectangleShape top_border({(next_x - draw_x) + 1.f, border_height});
        top_border.setPosition({draw_x, ground_y});
        top_border.setTexture(&texture);
        top_border.setTextureRect(tex_rect_top);
        window.draw(top_border);
    }

    for (float x = -scroll_x; x < static_cast<float>(window_width); x += body_tile_w)
    {
        float draw_x = std::round(x);
        float next_x = std::round(x + body_tile_w);
        sf::RectangleShape body({(next_x - draw_x) + 1.f, body_height});
        body.setPosition({draw_x, ground_y + border_height});
        body.setTexture(&texture);
        body.setTextureRect(tex_rect_body);
        window.draw(body);
    }
}

inline PipePair::PipePair()
{
    pos_x = 0.f;
    gap_center_y = 0.f;
    width = pipe_width;
    gap = pipe_gap;
    lip_height = pipe_lip_height;
    passed = false;
    tex_rect_bottom_body = bottom_pipe_tex_rect_body;
    tex_rect_top_body = top_pipe_tex_rect_body;
    tex_rect_bottom_lip = bottom_pipe_tex_rect_lip;
    tex_rect_top_lip = top_pipe_tex_rect_lip;
}

inline void PipePair::reset(float new_x, float new_gap_center_y)
{
    pos_x = new_x;
    gap_center_y = new_gap_center_y;
    passed = false;
}

inline void PipePair::update(float time_delta)
{
    pos_x -= pipe_speed * time_delta;
}

inline void PipePair::draw(sf::RenderWindow& window, sf::Texture& texture)
{
    float half_gap = gap * 0.5f;
    float top_height = gap_center_y - half_gap;
    float bottom_top_y = gap_center_y + half_gap;
    float ground_y = static_cast<float>(window_height) - ground_height;
    float bottom_height = ground_y - bottom_top_y;

    float body_height = top_height - lip_height;
    sf::RectangleShape body({width, body_height});
    body.setPosition({pos_x, 0.f});
    body.setTexture(&texture);
    body.setTextureRect(tex_rect_top_body);
    window.draw(body);

    sf::RectangleShape lip({width + 2.f, lip_height});
    lip.setPosition({pos_x - 1.f, body_height});
    lip.setTexture(&texture);
    lip.setTextureRect(tex_rect_top_lip);
    window.draw(lip);

    body_height = bottom_height - lip_height;
    lip.setSize({width + 2.f, lip_height});
    lip.setPosition({pos_x - 1.f, bottom_top_y});
    lip.setTexture(&texture);
    lip.setTextureRect(tex_rect_bottom_lip);
    window.draw(lip);

    body.setSize({width, body_height});
    body.setPosition({pos_x, bottom_top_y + lip_height});
    body.setTexture(&texture);
    body.setTextureRect(tex_rect_bottom_body);
    window.draw(body);
}

inline Background::Background()
{
    tex_rect = background_tex_rect;
    scroll_x = 0.f;
}

inline void Background::reset()
{
    scroll_x = 0.f;
}

inline void Background::update(float time_delta)
{
    float bg_height = static_cast<float>(window_height) - ground_height;
    float scale_y = bg_height / static_cast<float>(tex_rect.size.y);
    float tile_w = static_cast<float>(tex_rect.size.x) * scale_y;
    scroll_x += ground_scroll_speed * background_parallax_factor * time_delta;
    if (tile_w > 0.f)
        scroll_x = std::fmod(scroll_x, tile_w);
}

inline void Background::draw(sf::RenderWindow& window, sf::Texture& texture)
{
    float bg_height = static_cast<float>(window_height) - ground_height;
    float scale_y = bg_height / static_cast<float>(tex_rect.size.y);
    float tile_w = static_cast<float>(tex_rect.size.x) * scale_y;

    for (float x = -scroll_x; x < static_cast<float>(window_width); x += tile_w)
    {
        float draw_x = std::round(x);
        float next_x = std::round(x + tile_w);
        sf::RectangleShape tile({(next_x - draw_x) + 1.f, bg_height});
        tile.setPosition({draw_x, 0.f});
        tile.setTexture(&texture);
        tile.setTextureRect(tex_rect);
        window.draw(tile);
    }
}
