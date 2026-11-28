#include <SFML/Graphics.hpp>
#include <vector>
#include "../resources/sprite_sheet.hpp"
#include <iostream>
#include <cmath>
#include <string>


//////////////////////
// Initial defaults //
//////////////////////

// window
const char* window_title = "10 - interfaccia utente";
const unsigned window_width = 800;
const unsigned window_height = 600;
const float max_frame_rate = 60;
const char* font_path = "resources/Arial.ttf";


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

const float pipe_spacing = 250.f;     // distanza orizzontale tra una coppia di tubi e la successiva
const float min_pipe_margin = 50.f;   // margine minimo tra varco e bordi alto/basso

// background
const float background_parallax_factor = 0.25f; //Quanto più lento deve andare il background rispetto al terreno 


//////////////////////
// Sprite sheet rectangles //
//////////////////////
//BIRD
const sf::IntRect bird_tex_rect({381, 187}, {17, 12});

//PIPES
const sf::IntRect top_pipe_tex_rect_body({153, 3}, {24, 148});
const sf::IntRect bottom_pipe_tex_rect_body({181, 15}, {24, 148});
const sf::IntRect top_pipe_tex_rect_lip({152, 151}, {26, 12});
const sf::IntRect bottom_pipe_tex_rect_lip({180, 3}, {26, 12});
const float pipe_lip_height = 12.f;

//GROUND
const sf::IntRect ground_tex_rect_top({215,10}, {168,10});
const sf::IntRect ground_tex_rect_body({215,20}, {168,46});
const float ground_border_height = 10.f;

//BACKGROUND
const sf::IntRect background_tex_rect({3, 0}, {144, 256});

//HUD
const sf::IntRect title_tex_rect({152, 200}, {89, 24});
const sf::IntRect play_button_tex_rect({267, 139}, {52, 29});
const sf::IntRect game_over_tex_rect({152, 173}, {96, 21});
const sf::IntRect retry_button_tex_rect({267, 139}, {52, 29});


///////////////////////////////////
// Internal state representation //
///////////////////////////////////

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
    
    //pulsanti play e riprova
    sf::FloatRect play_bounds; 
    sf::FloatRect retry_bounds;

    HUD();
    void draw_menu(sf::RenderWindow& window, const sf::Texture& texture);
    void draw_playing(sf::RenderWindow& window, int score, int best_score);
    void draw_game_over(sf::RenderWindow& window, const sf::Texture& texture, int score, int best_score);
    void draw(sf::RenderWindow& window, const sf::Texture& texture, GamePhase phase, int score, int best_score);

    bool is_play_clicked(sf::Vector2f point) const;
    bool is_retry_clicked(sf::Vector2f point) const;
};


struct Bird
{
    sf::Vector2f size;
    sf::Vector2f pos;
    sf::IntRect tex_rect;
    float vel_y; //velocità verticale attuale

    Bird();
    void reset();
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
    void reset();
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
    void update(float time_delta);
    void reset(float new_x, float new_gap_center_y);
    void draw (sf::RenderWindow& window, sf::Texture& texture);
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
    void reset_game();
    float random_gap_center_y();
    bool check_collisions();
    void draw (sf::RenderWindow& window);
};



HUD::HUD()
{
    font_loaded = false;
    title_rect = title_tex_rect;
    play_rect = play_button_tex_rect;
    game_over_rect = game_over_tex_rect;
    retry_rect = retry_button_tex_rect;

    play_bounds = sf::FloatRect({0.f, 0.f}, {0.f, 0.f});
    retry_bounds = sf::FloatRect({0.f, 0.f}, {0.f, 0.f});

    if (font.openFromFile(font_path))
        font_loaded = true;
    else
        std::cerr << "Avviso: font non caricato!\n";
}

void HUD::draw_menu(sf::RenderWindow& window, const sf::Texture& texture)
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

void HUD::draw_playing(sf::RenderWindow& window, int score, int best_score)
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

void HUD::draw_game_over(sf::RenderWindow& window, const sf::Texture& texture, int score, int best_score)
{
    draw_playing(window, score, best_score);

    float center_x = static_cast<float>(window_width) * 0.5f;

    float go_scale = 2.f;
    sf::Vector2f go_size(
        static_cast<float>(game_over_rect.size.x) * go_scale,
        static_cast<float>(game_over_rect.size.y) * go_scale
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

    float retry_scale = 2.f;
    sf::Vector2f retry_size(
        static_cast<float>(retry_rect.size.x) * retry_scale,
        static_cast<float>(retry_rect.size.y) * retry_scale
    );
    sf::Vector2f retry_pos(center_x - retry_size.x * 0.5f, 320.f);

    sf::RectangleShape retry_sprite(retry_size);
    retry_sprite.setPosition(retry_pos);
    retry_sprite.setTexture(&texture);
    retry_sprite.setTextureRect(retry_rect);
    window.draw(retry_sprite);

    retry_bounds = sf::FloatRect(retry_pos, retry_size);
}

void HUD::draw(sf::RenderWindow& window, const sf::Texture& texture, GamePhase phase, int score, int best_score)
{
    if (phase == GamePhase::Menu)
        draw_menu(window, texture);
    else if (phase == GamePhase::Playing)
        draw_playing(window, score, best_score);
    else if (phase == GamePhase::GameOver)
        draw_game_over(window, texture, score, best_score);
}

bool HUD::is_play_clicked(sf::Vector2f point) const
{
    return play_bounds.contains(point);
}

bool HUD::is_retry_clicked(sf::Vector2f point) const
{
    return retry_bounds.contains(point);
}



Bird::Bird() {
    size = bird_initial_size;
    pos = bird_initial_pos;
    vel_y = 0.f;
    tex_rect = bird_tex_rect;
}

void Bird::reset()
{
    size = bird_initial_size;
    pos = bird_initial_pos;
    vel_y = 0.f;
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

void Ground::reset()
{
    scroll_x = 0.f;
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

void PipePair::reset(float new_x, float new_gap_center_y)
{
    pos_x = new_x;
    gap_center_y = new_gap_center_y;
    passed = false;
}

void PipePair::update(float time_delta)
{
    pos_x -= pipe_speed * time_delta;
}



Background::Background() {
    tex_rect = background_tex_rect;
    scroll_x = 0.f;
}

void Background::reset()
{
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
    best_score = 0;
    phase = GamePhase::Menu;

    if (!texture.loadFromMemory(sprite_sheet_png, sprite_sheet_png_len))
        std::cerr << "Errore nel caricamento della texture dalla memoria\n";

    init_pipes();
}

void State::init_pipes()
{
    pipes.clear();
    for (int i = 0; i < 3; ++i)
    {
        PipePair p;
        p.pos_x = 450.f + static_cast<float>(i) * pipe_spacing;
        p.gap_center_y = random_gap_center_y();
        p.passed = false;
        pipes.push_back(p);
    }
}

void State::reset_game()
{
    score = 0;
    bird.reset();
    ground.reset();
    background.reset();
    init_pipes();
    phase = GamePhase::Playing;
    bird.flap();
}


float State::random_gap_center_y()
{
    float half_gap = pipe_gap * 0.5f;
    float min_y = half_gap + min_pipe_margin;
    float max_y = static_cast<float>(window_height) - ground_height - half_gap - min_pipe_margin;

    int min_i = static_cast<int>(min_y);
    int max_i = static_cast<int>(max_y);
    if (max_i < min_i)
        max_i = min_i;

    int span = max_i - min_i + 1; //quantità di valori possibili nell'intervallo [min_i, max_i], quindi i centri delle aperture estraibili
    int offset = std::rand() % span; 
    return static_cast<float>(min_i + offset); //centro ottenuto
}


bool rects_overlap(const sf::FloatRect& a, const sf::FloatRect& b)
{
    return a.position.x < b.position.x + b.size.x &&
           a.position.x + a.size.x > b.position.x &&
           a.position.y < b.position.y + b.size.y &&
           a.position.y + a.size.y > b.position.y;
}

bool State::check_collisions() 
{
    sf::FloatRect bird_rect(bird.pos, bird.size);

    //terreno
    float ground_y = static_cast<float>(window_height) - ground.height;
    if (bird.pos.y + bird.size.y >= ground_y)
        return true;

    //tubi
    float half_gap = pipe_gap * 0.5f;
    for (const PipePair& pipe : pipes)
    {
        float top_pipe_bottom = pipe.gap_center_y - half_gap; //fondo del tubo superiore
        float bottom_pipe_top = pipe.gap_center_y + half_gap; //superficie del tubo inferiore

        sf::FloatRect top_rect({pipe.pos_x, 0.f}, {pipe.width, top_pipe_bottom});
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

void State::update(float time_delta)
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

        if (!pipes[i].passed && (pipes[i].pos_x + pipes[i].width < bird.pos.x)) //se il tubo viene superato adesso...
        {
            pipes[i].passed = true;
            score++;
            if (score > best_score)
                best_score = score;
        }

        if (pipes[i].pos_x + pipes[i].width < 0.f) //il tubo è fuori dallo schermo completamente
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

    if (phase != GamePhase::Menu)
    {
        for (PipePair& pipe : pipes)
        {
            pipe.draw(window, texture);
        }
    }
    bird.draw (window, texture);
    ground.draw (window, texture);
    hud.draw(window, texture, phase, score, best_score);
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
void handle (T& event, State& state, sf::RenderWindow& window) {}

void handle (const sf::Event::KeyPressed& key, State& state, sf::RenderWindow& window)
{
    switch (key.scancode) {
    case sf::Keyboard::Scancode::Space:
        if (state.phase == GamePhase::Menu)
        {
            state.phase = GamePhase::Playing;
            state.bird.flap();
        }
        else if (state.phase == GamePhase::Playing)
        {
            state.bird.flap();
        }
        else if (state.phase == GamePhase::GameOver)
        {
            state.reset_game();
        }
        return;
    default:
        return;
    }
}


void handle(const sf::Event::MouseButtonPressed& mouse, State& state, sf::RenderWindow& window)
{
    if (mouse.button != sf::Mouse::Button::Left)
        return;

    sf::Vector2f click_pos = window.mapPixelToCoords(mouse.position);

    if (state.phase == GamePhase::Menu && state.hud.is_play_clicked(click_pos))
    {
        state.phase = GamePhase::Playing;
        state.bird.flap();
    }
    else if (state.phase == GamePhase::Playing)
    {
        state.bird.flap();
    }
    else if (state.phase == GamePhase::GameOver && state.hud.is_retry_clicked(click_pos))
    {
        state.reset_game();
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

    std::srand(static_cast<unsigned>(std::time(nullptr)));

    while (window.isOpen())
    {
        float dt = clock.restart().asSeconds();

        window.handleEvents(
            [&window](const sf::Event::Closed&) { handle_close(window); },
            [&window](const sf::Event::Resized& event) { handle_resize(event, window); },
            [&state, &window] (const auto& event) { handle (event, state, window); }
        );

        state.update(dt);

        window.clear(sf::Color::Black);
        state.draw(window);
        window.display();
    }
}
