#include "input.hpp"

int main()
{
    sf::RenderWindow window(
        sf::VideoMode({window_width, window_height}),
        window_title
    );
    window.setFramerateLimit(max_frame_rate);
    window.setMinimumSize(window.getSize());

    State state;
    sf::Clock clock;
    std::srand(static_cast<unsigned>(std::time(nullptr)));

    while (window.isOpen())
    {
        float time_delta = clock.restart().asSeconds();

        window.handleEvents(
            [&window](const sf::Event::Closed&) {
                handle_close(window);
            },
            [&window](const sf::Event::Resized& event) {
                handle_resize(event, window);
            },
            [&state, &window](const auto& event) {
                handle(event, state, window);
            }
        );

        state.update(time_delta);

        window.clear(sf::Color::Black);
        state.draw(window);
        window.display();
    }
}
