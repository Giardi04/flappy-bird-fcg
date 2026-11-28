#include <SFML/Graphics.hpp>
#include <vector>


//////////////////////
// Initial defaults //
//////////////////////

// window
const char* window_title = "01 - basic structure";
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



///////////////////////////////////
// Internal state representation //
///////////////////////////////////

struct Bird
{
    sf::Vector2f size;
    sf::Vector2f pos;

    Bird(){};
    void draw (sf::RenderWindow& window){};
};


struct Ground
{
    float height;
    float scroll_x; //Tiene traccia del traslamento del terreno durante il movimento

    Ground(){};  
    void draw (sf::RenderWindow& window){};
};


struct PipePair
{
    float pos_x;
    float gap_center_y; //Centro del  varco
    float width; 
    float gap; //Dimensione del varco
    bool passed;

    PipePair(){};
    void draw (sf::RenderWindow& window){};
};


struct State
{
    Bird bird;
    Ground ground;
    std::vector<PipePair> pipes;
    int score;
    bool game_over;

    State(){};
    void draw (sf::RenderWindow& window){};
};




//////////
// Draw //
//////////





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
