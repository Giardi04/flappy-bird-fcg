#pragma once

#include "game.hpp"

inline void handle_close(sf::RenderWindow& window)
{
    window.close();
}

inline void handle_resize(const sf::Event::Resized& resized,
                          sf::RenderWindow& window)
{
    float aspect =
        static_cast<float>(window_width) / static_cast<float>(window_height);
    sf::Vector2u size = resized.size;
    float new_aspect =
        static_cast<float>(size.x) / static_cast<float>(size.y);

    if (new_aspect < aspect)
        size = {size.x, static_cast<unsigned>(size.x / aspect)};
    else
        size = {static_cast<unsigned>(size.y * aspect), size.y};

    window.setSize(size);
}

template <typename T>
inline void handle(T& event, State& state, sf::RenderWindow& window)
{
    (void)event;
    (void)state;
    (void)window;
}

inline void handle(const sf::Event::KeyPressed& key,
                   State& state,
                   sf::RenderWindow& window)
{
    (void)window;
    switch (key.scancode)
    {
    case sf::Keyboard::Scancode::Space:
        if (state.phase == GamePhase::Menu)
            state.start_game();
        else if (state.phase == GamePhase::Playing)
            state.bird.flap();
        else if (state.phase == GamePhase::GameOver)
            state.reset_game();
        break;
    default:
        break;
    }
}

inline void handle(const sf::Event::MouseButtonPressed& mouse,
                   State& state,
                   sf::RenderWindow& window)
{
    if (mouse.button != sf::Mouse::Button::Left)
        return;

    sf::Vector2f click_pos =
        window.mapPixelToCoords(mouse.position);

    if (state.phase == GamePhase::Menu &&
        state.hud.is_play_clicked(click_pos))
    {
        state.start_game();
    }
    else if (state.phase == GamePhase::Playing)
    {
        state.bird.flap();
    }
    else if (state.phase == GamePhase::GameOver &&
             state.hud.is_retry_clicked(click_pos))
    {
        state.reset_game();
    }
}
