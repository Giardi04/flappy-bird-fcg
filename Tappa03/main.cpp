#include <SFML/Graphics.hpp>
#include <vector>
#include "../resources/sprite_sheet.hpp"
#include <iostream>


//////////////////////
// Initial defaults //
//////////////////////

// window
const char* window_title = "03 - textures";
const unsigned window_width = 800;
const unsigned window_height = 600;
const float max_frame_rate = 60;


// bird
const sf::Vector2f bird_initial_size = {36.f, 28.f};
const sf::Vector2f bird_initial_pos = {160.f, 240.f};

// ground
const float ground_height = 100.f;
const float ground_scroll_speed = 200.f;


// pipe
const float pipe_width = 70.f;
const float pipe_gap = 160.f;
const float pipe_speed = 200.f;


//////////////////////
// Sprite sheet rectangles //
//////////////////////
const sf::IntRect bird_tex_rect({381, 187}, {17, 12});

const sf::IntRect top_pipe_tex_rect({152, 3}, {26, 160});
const sf::IntRect bottom_pipe_tex_rect({180, 3}, {26, 160});

const sf::IntRect ground_tex_rect({215,10}, {168,56});


///////////////////////////////////
// Internal state representation //
///////////////////////////////////

struct Bird
{
    sf::Vector2f size;
    sf::Vector2f pos;
    sf::IntRect tex_rect;

    Bird();
    void draw (sf::RenderWindow& window, sf::Texture& texture);
};


struct Ground
{
    float height;
    float scroll_x; //Tiene traccia del traslamento del terreno durante il movimento
    sf::IntRect tex_rect;

    Ground();  
    void draw (sf::RenderWindow& window, sf::Texture& texture);
};


struct PipePair
{
    float pos_x;
    float gap_center_y; //Centro del  varco
    float width; 
    float gap; //Dimensione del varco
    bool passed;
    sf::IntRect tex_rect_top;
    sf::IntRect tex_rect_bottom;

    PipePair();
    void draw (sf::RenderWindow& window, sf::Texture& texture);
};


struct State
{
    sf::Texture texture;
    Bird bird;
    Ground ground;
    std::vector<PipePair> pipes;
    int score;
    bool game_over;

    State();
    void draw (sf::RenderWindow& window);
};


Bird::Bird() {
    size = bird_initial_size;
    pos = bird_initial_pos;
    tex_rect = bird_tex_rect;
}

Ground::Ground() {
    height = ground_height;
    scroll_x = 0.f;
    tex_rect = ground_tex_rect;
}

PipePair::PipePair() {
    pos_x = 0.f;
    gap_center_y = 0.f;
    width = pipe_width;
    gap = pipe_gap;
    passed = false;
    tex_rect_bottom = bottom_pipe_tex_rect;
    tex_rect_top = top_pipe_tex_rect;
}

State::State() {
    score = 0;
    game_over = false;

    if (!texture.loadFromMemory(sprite_sheet_png, sprite_sheet_png_len))
        std::cerr << "Errore nel caricamento della texture dalla memoria\n";

    PipePair first_pipe;
    first_pipe.pos_x = 450.f;
    first_pipe.gap_center_y = 260.f;

    PipePair second_pipe;
    second_pipe.pos_x = 700.f;
    second_pipe.gap_center_y = 330.f;



    pipes.push_back(first_pipe);
    pipes.push_back(second_pipe);
}


//////////
// Draw //
//////////

void Bird::draw(sf::RenderWindow& window, sf::Texture& texture) {
    sf::RectangleShape bird(size);
    bird.setPosition(pos);
    bird.setTexture(&texture);
    bird.setTextureRect(tex_rect);
    window.draw(bird);
}

void Ground::draw(sf::RenderWindow& window, sf::Texture& texture) {
    float ground_y = static_cast<float>(window_height) - height;
    sf::RectangleShape ground_shape({static_cast<float>(window_width), height});

    ground_shape.setTexture(&texture);
    ground_shape.setTextureRect(tex_rect);

    ground_shape.setPosition({-scroll_x, ground_y});
    window.draw(ground_shape);
}

void PipePair::draw(sf::RenderWindow& window, sf::Texture& texture) {
    float half_gap = gap * 0.5f;
    float top_height = gap_center_y - half_gap; //altezza tubo superiore 

    float bottom_top_y = gap_center_y + half_gap; //coordinata y lato superiore del tubo inferiore
    float ground_y = static_cast<float>(window_height) - ground_height; //bordo superiore del terreno
    float bottom_height = ground_y - bottom_top_y; //altezza tubo inferiore

    sf::RectangleShape top_pipe({width, top_height});
    top_pipe.setPosition({pos_x, 0.f});
    top_pipe.setTexture(&texture);
    top_pipe.setTextureRect(top_pipe_tex_rect);
    window.draw(top_pipe);

    sf::RectangleShape bottom_pipe({width, bottom_height});
    bottom_pipe.setPosition({pos_x, bottom_top_y});
    bottom_pipe.setTexture(&texture);
    bottom_pipe.setTextureRect(bottom_pipe_tex_rect);
    window.draw(bottom_pipe);
}


void State::draw (sf::RenderWindow& window)
{
    for (PipePair& pipe : pipes)
    {
        pipe.draw(window, texture);
    }
    bird.draw (window, texture);
    ground.draw (window, texture);
}



////////////
// Events //
////////////

void handle_close (sf::RenderWindow& window)
{
    window.close();
}
void handle_resize (const sf::Event::Resized& resized, sf::RenderWindow& window)
{   // constrain aspect ratio and map always the same portion of the world
    float aspect = static_cast<float>(window_width)/static_cast<float>(window_height);
    sf::Vector2u ws = resized.size;
    float new_aspect = static_cast<float>(ws.x)/static_cast<float>(ws.y);
    if (new_aspect < aspect)
        ws = {ws.x,static_cast<unsigned>(ws.x/aspect)};
        else
        ws = {static_cast<unsigned>(ws.y*aspect),ws.y};
    window.setSize(ws);
}



//////////
// Loop //
//////////

int main()
{
    sf::RenderWindow window (sf::VideoMode ({window_width, window_height}), window_title);
    window.setFramerateLimit (max_frame_rate);
    window.setMinimumSize(window.getSize());

    State state;

    while (window.isOpen())
    {
        // events
        window.handleEvents (
                             [&window](const sf::Event::Closed&) { handle_close (window); },
                             [&window](const sf::Event::Resized& event) { handle_resize (event, window); }
        );

        // display
        window.clear (sf::Color::Black);
        state.draw (window);
        window.display ();
    }
}
