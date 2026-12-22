#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cstdint>

#include <SFML/Graphics.hpp>

#include "imgui.h"
#include "imgui-SFML.h"
#include "imgui_stdlib.h"

enum class ShapeType {Circle, Rectangle};

struct Window 
{
    unsigned int  width   = 1280, 
            height  = 720;
};

struct Font
{
    std::string name    = "fonts/ProggyTiny.ttf";
    int size   = 0;
    float color[3]      = {0, 0, 0};
    
};


struct ShapeData
{
    ShapeType type;

    std::string name;

    float       pos[2]  = {0, 0},
                speed[2]= {0, 0},
                color[3] = {0, 0, 0},
                radius  = 0;

    int         size[2] = {0, 0};

    bool drawShape = true;
                
};

struct Config 
{
    Window window;
    Font font;
    std::vector<ShapeData> shapes;
};

void updateShape(Config& cfg)
{
    for (auto& shape : cfg.shapes)
    {
        shape.pos[0] += shape.speed[0];
        shape.pos[1] += shape.speed[1];
        if (shape.pos[0] <= 0)
            shape.speed[0] *= -1;
        if (shape.pos[1] <= 0)
            shape.speed[1] *= -1;
        if ((shape.pos[0] + shape.radius * 2) >= cfg.window.width || (shape.pos[0] + shape.size[0]) >= cfg.window.width)
            shape.speed[0] *= -1;
        if ((shape.pos[1] + shape.radius * 2) >= cfg.window.height || (shape.pos[1] + shape.size[1]) >= cfg.window.height)
            shape.speed[1] *= -1;
    }
}

void convertColorValue(float (&arr)[3])
{
    for (auto& c : arr)
    {
        c /= 255.f;
    }
}

Config readConfig(const std::string& configFile)
{
    Config cfg;
    std::ifstream fin(configFile);
    std::string key;

    while (fin >> key)
    {
        if (key == "Window")
        {
            fin >> cfg.window.width >> cfg.window.height;
        }
        else if (key == "Font")
        {
            fin >> cfg.font.name >> cfg.font.size >> cfg.font.color[0] >> cfg.font.color[1] >> cfg.font.color[2];
            convertColorValue(cfg.font.color);
        }
        else if (key == "Circle")
        {
            ShapeData c;
            c.type = ShapeType::Circle;
            fin >> c.name >> c.pos[0] >> c.pos[1] >> c.speed[0] >> c.speed[1] >> c.color[0] >> c.color[1] >> c.color[2] >> c.radius;
            convertColorValue(c.color);
            cfg.shapes.push_back(c);
        }
        else if (key == "Rectangle")
        {
            ShapeData r;
            r.type = ShapeType::Rectangle;
            fin >> r.name >> r.pos[0] >> r.pos[1] >> r.speed[0] >> r.speed[1] >> r.color[0] >> r.color[1] >> r.color[2] >> r.size[0] >> r.size[1];
            convertColorValue(r.color);
            cfg.shapes.push_back(r);
        }
    }
    return cfg;
}

int main(int argc, char* argv[])
{   
    //Read config.txt and obtain values
    Config cfg = readConfig("config.txt");

    //Initialize an array of shapes for later ImGui::Combo
    std::vector<const char*> items;
    for (auto&s : cfg.shapes ) {items.push_back(s.name.c_str());}

    //Initialize index for each shape
    int selected = 0;

    //Load the font
    sf::Font font;
    if (!font.openFromFile(cfg.font.name))
        std::cout << "Could not load font: " << cfg.font.name << "\n";

    //Create a new window of size w*h pixels
    sf::RenderWindow window(sf::VideoMode({cfg.window.width, cfg.window.height}), "Bouncing");
    window.setFramerateLimit(60); // Limit frame rate to 60 fps

    //Initialize ImGui and create a clock used for its internal timing
    if (!ImGui::SFML::Init(window))
    {
        std::cout << "Could not initialize window\n";
        std::exit(-1);
    }
    

    sf::Clock deltaClock;

    //Scale the ImGui UI and text size by 2
    ImGui::GetStyle().ScaleAllSizes(2.0f);
    ImGui::GetIO().FontGlobalScale = 2.0f;

    //The ImGui color {r, g ,b} wheel requires floats from 0 - 1
    //SFML will require instead of uint8_t from 0 - 255
    //Need to convert between sfml and imgui
    //float c[3] = {0.0f, 1.0f, 1.0f};

    while (window.isOpen())
    {
        //Process events
        while (const std::optional event = window.pollEvent())
        {
            //Pass the event to imgui to be parsed
            ImGui::SFML::ProcessEvent(window, *event);


            //Close window: exit
            if (event->is<sf::Event::Closed>())
                window.close();

            if (!window.isOpen()) 
                break;

        }
        if (!window.isOpen())
            break;

        //Update ImGui for this frame with the time that the last frame took
        ImGui::SFML::Update(window, deltaClock.restart());

        //Draw the UI
        ImGui::Begin("Shape properties");

        ImGui::Combo("Shape", &selected, items.data(), (int)items.size());
        
        ShapeData& shape = cfg.shapes[selected];
        
        ImGui::Checkbox("Draw Shape", &shape.drawShape);

        if (shape.type == ShapeType::Circle)
            ImGui::SliderFloat("Radius", &shape.radius, 0.f, 300.f);
        else
            ImGui::SliderInt2("Size", shape.size, 0, 300);

        ImGui::SliderFloat2("Velocity", shape.speed, -10.f, 10.f);

        ImGui::ColorEdit3("Color", shape.color);

        ImGui::InputText("Name", &shape.name);
        
        ImGui::End();

        //Clear screen
        window.clear();

        for (auto& s : cfg.shapes)
        {
            if (!s.drawShape) continue;

            sf::Color color(static_cast<std::uint8_t>(s.color[0] * 255),
                            static_cast<std::uint8_t>(s.color[1] * 255),
                            static_cast<std::uint8_t>(s.color[2] * 255));

            sf::Text text(font, s.name, cfg.font.size);
            auto bounds = text.getLocalBounds();
            text.setOrigin(bounds.position + bounds.size / 2.f);

            if (s.type == ShapeType::Circle)
            {   
                sf::CircleShape circle(s.radius);
                circle.setPosition({s.pos[0], s.pos[1]});
                circle.setFillColor({color});
                window.draw(circle);

                text.setPosition({(s.pos[0] + s.radius), (s.pos[1] + s.radius)});
                window.draw(text);
            }
            else
            {
                sf::RectangleShape rectangle({static_cast<float>(s.size[0]), static_cast<float>(s.size[1])});
                rectangle.setPosition({s.pos[0], s.pos[1]});
                rectangle.setFillColor({color});
                window.draw(rectangle);

                text.setPosition({(s.pos[0] + s.size[0] / 2.f), (s.pos[1] + s.size[1] / 2.f)});
                window.draw(text);
            }


        }

        //LET THEM MOVE AND BOUNCE
        updateShape(cfg);

        //Draw the UI last so its on top
        ImGui::SFML::Render(window);

        //Update the window
        window.display();
    }
    ImGui::SFML::Shutdown();

    return 0;
}