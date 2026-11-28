#pragma once

#include "entities.hpp"

struct State
{
    sf::Texture texture;
    Bird bird;
    Ground ground;
    std::vector<PipePair> pipes;
    Background background;
    HUD hud;
    GamePhase phase;
    int score;
    int best_score;

    State();
    void update(float time_delta);
    void init_pipes();
    void start_game();
    void reset_game();
    float random_gap_center_y();
    bool check_collisions();
    void draw(sf::RenderWindow& window);
};

inline bool rects_overlap(const sf::FloatRect& a, const sf::FloatRect& b)
{
    return a.position.x < b.position.x + b.size.x &&
           a.position.x + a.size.x > b.position.x &&
           a.position.y < b.position.y + b.size.y &&
           a.position.y + a.size.y > b.position.y;
}

inline State::State()
{
    score = 0;
    best_score = 0;
    phase = GamePhase::Menu;

    if (!texture.loadFromMemory(sprite_sheet_png, sprite_sheet_png_len))
        std::cerr << "Errore nel caricamento della texture dalla memoria\n";

    init_pipes();
}

inline float State::random_gap_center_y()
{
    float half_gap = pipe_gap * 0.5f;
    float min_y = half_gap + min_pipe_margin;
    float max_y = static_cast<float>(window_height) -
                  ground_height - half_gap - min_pipe_margin;

    int min_i = static_cast<int>(min_y);
    int max_i = static_cast<int>(max_y);
    if (max_i < min_i)
        max_i = min_i;

    int span = max_i - min_i + 1;
    int offset = std::rand() % span;
    return static_cast<float>(min_i + offset);
}

inline void State::init_pipes()
{
    pipes.clear();
    for (int i = 0; i < 3; ++i)
    {
        PipePair pipe;
        pipe.pos_x = 450.f + static_cast<float>(i) * pipe_spacing;
        pipe.gap_center_y = random_gap_center_y();
        pipe.passed = false;
        pipes.push_back(pipe);
    }
}

inline void State::start_game()
{
    phase = GamePhase::Playing;
    bird.flap();
}

inline void State::reset_game()
{
    score = 0;
    bird.reset();
    ground.reset();
    background.reset();
    init_pipes();
    start_game();
}

inline bool State::check_collisions()
{
    sf::FloatRect bird_rect(bird.pos, bird.size);
    float ground_y = static_cast<float>(window_height) - ground.height;

    if (bird.pos.y + bird.size.y >= ground_y)
        return true;

    float half_gap = pipe_gap * 0.5f;
    for (const PipePair& pipe : pipes)
    {
        float top_pipe_bottom = pipe.gap_center_y - half_gap;
        float bottom_pipe_top = pipe.gap_center_y + half_gap;

        sf::FloatRect top_rect(
            {pipe.pos_x, 0.f},
            {pipe.width, top_pipe_bottom}
        );
        if (rects_overlap(bird_rect, top_rect))
            return true;

        sf::FloatRect bottom_rect(
            {pipe.pos_x, bottom_pipe_top},
            {pipe.width, ground_y - bottom_pipe_top}
        );
        if (rects_overlap(bird_rect, bottom_rect))
            return true;
    }

    return false;
}

inline void State::update(float time_delta)
{
    if (phase == GamePhase::Menu)
    {
        background.update(time_delta);
        ground.update(time_delta);
        return;
    }

    if (phase == GamePhase::GameOver)
        return;

    background.update(time_delta);
    bird.update(time_delta);
    ground.update(time_delta);

    for (size_t i = 0; i < pipes.size(); ++i)
    {
        pipes[i].update(time_delta);

        if (!pipes[i].passed &&
            pipes[i].pos_x + pipes[i].width < bird.pos.x)
        {
            pipes[i].passed = true;
            ++score;
            if (score > best_score)
                best_score = score;
        }

        if (pipes[i].pos_x + pipes[i].width < 0.f)
        {
            float rightmost_x = 0.f;
            for (size_t j = 0; j < pipes.size(); ++j)
            {
                if (i != j && pipes[j].pos_x > rightmost_x)
                    rightmost_x = pipes[j].pos_x;
            }

            float new_x = rightmost_x + pipe_spacing;
            pipes[i].reset(new_x, random_gap_center_y());
        }
    }

    if (check_collisions())
        phase = GamePhase::GameOver;
}

inline void State::draw(sf::RenderWindow& window)
{
    background.draw(window, texture);

    if (phase != GamePhase::Menu)
    {
        for (PipePair& pipe : pipes)
            pipe.draw(window, texture);
    }

    bird.draw(window, texture);
    ground.draw(window, texture);
    hud.draw(window, texture, phase, score, best_score);
}
