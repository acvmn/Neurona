#pragma once

class Window
{
private:
    struct Square
    {
        Square() = default;

        sf::RectangleShape square;
        int rgb = 0;
    };

    std::vector<Square> squares;
public:
    Window() = default;

    std::vector<float> get()
    {
        std::vector<float> result;
        result.reserve(squares.size());
        for (Square& square : squares)
        {
            result.push_back(square.rgb / 255.0f);
        }
        return result;
    }

    void print()
    {
        for (Square& square : squares)
        {
            std::cout << square.rgb / 255.0f << " ";
        }
        std::cout << std::endl;
    }

    Window(const int cells_x, const int cells_y, const int cell_width, const int cell_height, const int force)
    {
        squares.resize(cells_x * cells_y);
        sf::RenderWindow window(sf::VideoMode(cell_width * cells_x, cell_height * cells_y), "Neurona", sf::Style::Close | sf::Style::Titlebar);
        sf::Vector2i mouse;

        window.clear(sf::Color::Black);
        window.display();

        int y = 0;
        while (y < cells_y)
        {
            int x = 0;
            while (x < cells_x)
            {
                squares[x + (y * cells_x)].square.setSize(sf::Vector2f((float)cell_width, (float)cell_height));
                squares[x + (y * cells_x)].square.setPosition((float)(x * cell_width), (float)(y * cell_height));
                squares[x + (y * cells_x)].square.setFillColor(sf::Color::Black);
                x++;
            }
            y++;
        }

        while (window.isOpen())
        {
            sf::Event event;
            while (window.pollEvent(event))
            {
                switch (event.type)
                {
                case sf::Event::Closed:
                    window.close();
                    break;
                }
            }

            if (sf::Mouse::isButtonPressed(sf::Mouse::Left) or sf::Mouse::isButtonPressed(sf::Mouse::Right))
            {
                mouse = sf::Mouse::getPosition(window);
                if (mouse.x < cells_x * cell_width and mouse.y < cells_y * cell_height and mouse.x >= 0 and mouse.y >= 0)
                {
                    mouse.x = (int)(mouse.x / cell_width);
                    mouse.y = (int)(mouse.y / cell_height);
                    window.clear(sf::Color::Black);

                    int y = -1;
                    while (y < 2)
                    {
                        if ((mouse.y + y) >= 0 and (mouse.y + y) < cells_y)
                        {
                            int x = -1;
                            while (x < 2)
                            {
                                if ((mouse.x + x) >= 0 and (mouse.x + x) < cells_x)
                                {
                                    int pixel = 0;
                                    if (x == 0 and y == 0)
                                    {
                                        pixel = force;
                                    }
                                    else if ((x > 0 and y == 0) or (x < 0 and y == 0) or (x == 0 and y < 0) or (x == 0 and y > 0))
                                    {
                                        pixel = force / 4;
                                    }
                                    else if ((x > 0 and y > 0) or (x < 0 and y < 0) or (x > 0 and y < 0) or (x < 0 and y > 0))
                                    {
                                        pixel = force / 16;
                                    }

                                    if (sf::Mouse::isButtonPressed(sf::Mouse::Left))
                                    {
                                        squares[mouse.x + x + ((mouse.y + y) * cells_x)].rgb = std::max(0, std::min(squares[mouse.x + x + ((mouse.y + y) * cells_x)].rgb + pixel, 255));
                                    }
                                    else if (sf::Mouse::isButtonPressed(sf::Mouse::Right))
                                    {
                                        squares[mouse.x + x + ((mouse.y + y) * cells_x)].rgb = std::max(0, std::min(squares[mouse.x + x + ((mouse.y + y) * cells_x)].rgb - pixel, 255));
                                    }

                                    int rgb = squares[mouse.x + x + ((mouse.y + y) * cells_x)].rgb;
                                    squares[mouse.x + x + ((mouse.y + y) * cells_x)].square.setFillColor(sf::Color(rgb, rgb, rgb));
                                }
                                x++;
                            }
                        }
                        y++;
                    }

                    for (const Square& square : squares)
                    {
                        window.draw(square.square);
                    }

                    window.display();
                }
            }

            sf::sleep(sf::milliseconds(10));
        }

        window.close();
    }
};