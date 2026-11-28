#include <SFML/Graphics.hpp>
#include <vector>
#include "../resources/sprite_sheet.hpp"
#include <iostream>
#include <cmath>


//////////////////////
// Initial defaults //
//////////////////////

// window
const char* window_title = "06 - movimento background";
const unsigned window_width = 800;
const unsigned window_height = 600;
const float max_frame_rate = 60;


// bird
const sf::Vector2f bird_initial_size = {36.f, 28.f};
const sf::Vector2f bird_initial_pos = {160.f, 240.f};

// bird physics
const float bird_gravity = 1200.f;      // px/s^2 verso il basso (accelerazione gravitazionale)
const float bird_flap_impulse = -380.f; // px/s verso l'alto (negativo perché y cresce verso il basso)
const float bird_max_fall_speed = 600.f; // massima velocità raggiungibile



// ground
const float ground_height = 100.f;
const float ground_scroll_speed = 200.f;


// pipe
const float pipe_width = 70.f;
const float pipe_gap = 160.f;
const float pipe_speed = 200.f;

// background
const float background_parallax_factor = 0.25f; //Quanto più lento deve andare il background rispetto al terreno 


//////////////////////
// Sprite sheet rectangles //
//////////////////////
const sf::IntRect bird_tex_rect({381, 187}, {17, 12});

const sf::IntRect top_pipe_tex_rect_body({153, 3}, {24, 148});
const sf::IntRect bottom_pipe_tex_rect_body({181, 15}, {24, 148});
const sf::IntRect top_pipe_tex_rect_lip({152, 151}, {26, 12});
const sf::IntRect bottom_pipe_tex_rect_lip({180, 3}, {26, 12});
const float pipe_lip_height = 12.f;

const sf::IntRect ground_tex_rect_top({215,10}, {168,10});
const sf::IntRect ground_tex_rect_body({215,20}, {168,46});
const float ground_border_height = 10.f;

const sf::IntRect background_tex_rect({3, 0}, {144, 256});


///////////////////////////////////
// Internal state representation //
///////////////////////////////////

struct Bird
{
    sf::Vector2f size;
    sf::Vector2f pos;
    sf::IntRect tex_rect;
    float vel_y; //velocità verticale attuale

    Bird();
    void flap(); //richiamata quando si preme il tasto di salto
    void update(float time_delta);
    void draw (sf::RenderWindow& window, sf::Texture& texture);
};


struct Ground
{
    float height;
    float border_height;
    float scroll_x; //Tiene traccia del traslamento del terreno durante il movimento
    sf::IntRect tex_rect_body;
    sf::IntRect tex_rect_top;

    Ground();  
    void update(float time_delta);
    void draw (sf::RenderWindow& window, sf::Texture& texture);
};


struct PipePair
{
    float pos_x;
    float gap_center_y; //Centro del  varco
    float width; 
    float gap; //Dimensione del varco
    float lip_height;
    bool passed;
    sf::IntRect tex_rect_top_body;
    sf::IntRect tex_rect_bottom_body;
    sf::IntRect tex_rect_top_lip;
    sf::IntRect tex_rect_bottom_lip;

    PipePair();
    void draw (sf::RenderWindow& window, sf::Texture& texture);
};

struct Background
{
    sf::IntRect tex_rect;
    float scroll_x;

    Background();
    void update(float time_delta);
    void draw(sf::RenderWindow& window, sf::Texture& texture);
};


struct State
{
    sf::Texture texture;
    Bird bird;
    Ground ground;
    std::vector<PipePair> pipes;
    Background background;
    int score;
    bool game_over;

    State();
    void draw (sf::RenderWindow& window);
};


Bird::Bird() {
    size = bird_initial_size;
    pos = bird_initial_pos;
    vel_y = 0.f;
    tex_rect = bird_tex_rect;
}

void Bird::flap() {
    vel_y = bird_flap_impulse; //si interrompe qualsiasi caduta e si va verso l'alto (salto)
}

void Bird::update(float time_delta) {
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

Ground::Ground() {
    height = ground_height;
    scroll_x = 0.f;
    tex_rect_top = ground_tex_rect_top;
    tex_rect_body = ground_tex_rect_body;
    border_height = ground_border_height;
}

void Ground::update(float time_delta) {
    float body_height = height - border_height;
    float scale_y = body_height / static_cast<float>(tex_rect_body.size.y);
    float tile_w = static_cast<float>(tex_rect_body.size.x) * scale_y;

    scroll_x += ground_scroll_speed * time_delta;
    if (tile_w > 0.f)
        scroll_x = std::fmod(scroll_x, tile_w);
}

PipePair::PipePair() {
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

Background::Background() {
    tex_rect = background_tex_rect;
    scroll_x = 0.f;
}

void Background::update(float time_delta)
{
    float bg_height = static_cast<float>(window_height) - ground_height;
    float scale_y = bg_height / static_cast<float>(tex_rect.size.y);
    float tile_w = static_cast<float>(tex_rect.size.x) * scale_y;

    scroll_x += ground_scroll_speed * background_parallax_factor * time_delta;
    if (tile_w > 0.f)
        scroll_x = std::fmod(scroll_x, tile_w);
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
    float body_height = height - border_height;

    float top_scale_y = border_height / static_cast<float>(tex_rect_top.size.y);
    float top_tile_w = static_cast<float>(tex_rect_top.size.x) * top_scale_y;

    float body_scale_y = body_height / static_cast<float>(tex_rect_body.size.y);
    float body_tile_w = static_cast<float>(tex_rect_body.size.x) * body_scale_y;

    for (float x = -scroll_x; x < static_cast<float>(window_width); x += top_tile_w)
    {
        float draw_x = std::round(x);
        float next_x = std::round(x + top_tile_w);
        float w = (next_x - draw_x) + 1.f;

        sf::RectangleShape top_border({w, border_height});
        top_border.setPosition({draw_x, ground_y});
        top_border.setTexture(&texture);
        top_border.setTextureRect(tex_rect_top);
        window.draw(top_border);
    }

    for (float x = -scroll_x; x < static_cast<float>(window_width); x += body_tile_w)
    {
        float draw_x = std::round(x);
        float next_x = std::round(x + body_tile_w);
        float w = (next_x - draw_x) + 1.f;

        sf::RectangleShape body({w, body_height});
        body.setPosition({draw_x, ground_y + border_height});
        body.setTexture(&texture);
        body.setTextureRect(tex_rect_body);
        window.draw(body);
    }
}

void PipePair::draw(sf::RenderWindow& window, sf::Texture& texture) {
    float half_gap = gap * 0.5f;
    float top_height = gap_center_y - half_gap; //altezza tubo superiore 

    float bottom_top_y = gap_center_y + half_gap; //coordinata y lato superiore del tubo inferiore
    float ground_y = static_cast<float>(window_height) - ground_height; //bordo superiore del terreno
    float bottom_height = ground_y - bottom_top_y; //altezza tubo inferiore

    //Top pipe

    float body_height = top_height - lip_height;

    sf::RectangleShape body({width, body_height});
    body.setPosition({pos_x, 0.f});
    body.setTexture(&texture);
    body.setTextureRect(tex_rect_top_body);
    window.draw(body);

    sf::RectangleShape lip({width+2, lip_height});
    lip.setPosition({pos_x-1, body_height});
    lip.setTexture(&texture);
    lip.setTextureRect(tex_rect_top_lip);
    window.draw(lip);


    //Bottom pipe

    body_height = bottom_height - lip_height;

    lip.setSize({width+2, lip_height});
    lip.setPosition({pos_x-1, bottom_top_y});
    lip.setTexture(&texture);
    lip.setTextureRect(tex_rect_bottom_lip);
    window.draw(lip);

    body.setSize({width, body_height});
    body.setPosition({pos_x, bottom_top_y + lip_height});
    body.setTexture(&texture);
    body.setTextureRect(tex_rect_bottom_body);
    window.draw(body);
}


void Background::draw(sf::RenderWindow& window, sf::Texture& texture)
{
    float bg_height = static_cast<float>(window_height) - ground_height;
    float scale_y = bg_height / static_cast<float>(tex_rect.size.y); //scala per mantenere la proporzione
    float tile_w = static_cast<float>(tex_rect.size.x) * scale_y;

    for (float x = -scroll_x; x < static_cast<float>(window_width); x += tile_w)
    {
        float draw_x = std::round(x);
        float next_x = std::round(x + tile_w);
        float w = (next_x - draw_x) + 1.f; // +1.f copre i micro-buchi

        sf::RectangleShape tile({w, bg_height});
        tile.setPosition({draw_x, 0.f});
        tile.setTexture(&texture);
        tile.setTextureRect(tex_rect);
        window.draw(tile);
    }
}

void State::draw (sf::RenderWindow& window)
{
    background.draw(window, texture);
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


template <typename T>
void handle (T& event, State& state) {}

void handle (const sf::Event::KeyPressed& key, State& state)
{
    switch (key.scancode) {
    case sf::Keyboard::Scancode::Space:
        state.bird.flap();
        return;
    default:
        return;
    }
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
    sf::Clock clock;

    while (window.isOpen())
    {
        float dt = clock.restart().asSeconds();

        window.handleEvents(
            [&window](const sf::Event::Closed&) { handle_close(window); },
            [&window](const sf::Event::Resized& event) { handle_resize(event, window); },
            [&state] (const auto& event) { handle (event, state); }
        );

        state.background.update(dt);
        state.bird.update(dt);
        state.ground.update(dt);

        window.clear(sf::Color::Black);
        state.draw(window);
        window.display();
    }
}
