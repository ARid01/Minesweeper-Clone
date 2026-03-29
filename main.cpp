#include "SFML/Graphics.hpp"
#include <vector>
#include <iostream>

using namespace std;

void generateGrid(int gridW, int gridH, vector<vector<int>>& grid, float percentFill, vector<vector<bool>>& hidden) {
    hidden.resize(gridH, vector<bool>(gridW, true));
    grid.resize(gridH, vector<int>(gridW, 0));
    int targetFill = gridW * gridH * percentFill;

    for (int i = 0; i < targetFill; i++) {
        int x, y;
        do {
            x = rand() % gridW;
            y = rand() % gridH;
        } while (grid[y][x] == -1);

        grid[y][x] = -1;
    }

    for (int y = 0; y < gridH; y++) {
        for (int x = 0; x < gridW; x++) {
            if (grid[y][x] == -1) continue;
            int bcount = 0;
            for (int dy = -1; dy <= 1; dy++) {
                if (y + dy < 0 || y + dy >= gridH) continue;

                for (int dx = -1; dx <= 1; dx++) {
                    if (x + dx < 0 || x + dx >= gridW || (dx == 0 && dy == 0)) continue;

                    if (grid[y + dy][x + dx] == -1) bcount++;
                }
            }

            grid[y][x] = bcount;
        }
    }
}

void clearGrids(vector<vector<int>>& grid, vector<vector<bool>>& hidden) {
    for (int y = 0; y < grid.size(); y++) {
        for (int x = 0; x < grid[0].size(); x++) {
            grid[y][x] = 0;
            hidden[y][x] = true;
        }
    }
}

void printGrid(vector<vector<int>>& grid) {
    for (vector<int>& v : grid) {
        for (int& i : v) {
            cout << to_string(i) << " ";
        }
        cout << endl;
    }
}

void floodfill(vector<vector<int>>& grid, int x, int y, vector<vector<bool>>& hidden) {
    vector<pair<int, int>> coordsToProcess;

    coordsToProcess.push_back(make_pair(x, y));

    while (!coordsToProcess.empty()) {
        pair<int, int> coord = coordsToProcess.back();
        coordsToProcess.pop_back();

        int nx = coord.first;
        int ny = coord.second;
        hidden[ny][nx] = false;

        if (grid[ny][nx] != 0) continue;

        if (nx - 1 >= 0 && hidden[ny][nx - 1]) {
            coordsToProcess.push_back(make_pair(nx - 1, ny));
        }
        if (nx + 1 < grid[0].size() && hidden[ny][nx + 1]) {
            coordsToProcess.push_back(make_pair(nx + 1, ny));
        }
        if (ny - 1 >= 0 && hidden[ny - 1][nx]) {
            coordsToProcess.push_back(make_pair(nx, ny - 1));
        }
        if (ny + 1 < grid.size() && hidden[ny + 1][nx]) {
            coordsToProcess.push_back(make_pair(nx, ny + 1));
        }
    }
}

bool gameWinCheck(vector<vector<int>>& grid, float percentFill, vector<vector<bool>>& hidden) {
    int bombCount = grid.size() * grid[0].size() * percentFill;

    int currCount = 0;

    for (int y = 0; y < grid.size(); y++) {
        for (int x = 0; x < grid[0].size(); x++) {
            if (hidden[y][x]) {
                currCount++;

                if (grid[y][x] != -1) {
                    return false;
                }
            }
        }
    }

    return (bombCount == currCount);
}

int main()
{
    srand(time(NULL));
    cout << "Click on cells to check for mines.\nPress R to restart.\nPress Escape to exit." << endl;

    bool playing = true;
    bool wonGame = false;
    int gridW = 16;
    int gridH = 16;
    int scale = 40;
    float percentFill = 0.15f;

    vector<vector<int>> grid;
    vector<vector<bool>> hidden;

    sf::RenderWindow window(sf::VideoMode(gridW * scale, gridH * scale), "Minesweeper!");
    window.setFramerateLimit(60);

    generateGrid(gridW, gridH, grid, percentFill, hidden);
    //printGrid(grid);

    sf::RectangleShape cell(sf::Vector2f(scale, scale));
    cell.setOutlineColor(sf::Color::Black);
    cell.setOutlineThickness(2);

    sf::Font font;
    sf::Text txt;
    if (!font.loadFromFile("Minecraft.ttf")) {
        cout << "Error loading font." << endl;
    }
    txt.setFont(font);
    txt.setCharacterSize(30);
    txt.setOutlineThickness(1);

    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                window.close();
            if (event.type == sf::Event::MouseButtonPressed) {
                if (event.mouseButton.button == sf::Mouse::Button::Left && playing) {
                    //get position
                    sf::Vector2f mPos(sf::Mouse::getPosition(window).x / scale, sf::Mouse::getPosition(window).y / scale);
                    
                    if (mPos.y < gridH) {
                        if (hidden[mPos.y][mPos.x]) {
                            if (grid[mPos.y][mPos.x] == -1) {
                                //Game over!!
                                playing = false;
                                hidden[mPos.y][mPos.x] = false;
                            }
                            else if (grid[mPos.y][mPos.x] == 0) {
                                //Floodfill till hit numbers
                                floodfill(grid, mPos.x, mPos.y, hidden);
                            }
                            else {
                                hidden[mPos.y][mPos.x] = false;
                            }
                        }
                    }

                    //Get game win state
                    if (gameWinCheck(grid, percentFill, hidden)) {
                        wonGame = true;
                        playing = false;
                    }
                }
            }
            if (event.type == sf::Event::KeyPressed) {
                if (event.key.code == sf::Keyboard::R) {
                    playing = true;
                    wonGame = false;
                    clearGrids(grid, hidden);
                    generateGrid(gridW, gridH, grid, percentFill, hidden);
                }
                if (event.key.code == sf::Keyboard::Escape) {
                    window.close();
                }
            }
        }

        window.clear();
        for (int y = 0; y < gridH; y++) {
            for (int x = 0; x < gridW; x++) {
                cell.setPosition(sf::Vector2f(x * scale, y * scale));
                if (hidden[y][x]) {
                    cell.setFillColor(sf::Color(200, 200, 200));
                    window.draw(cell);
                }
                else {
                    if (grid[y][x] == -1) {
                        cell.setFillColor(wonGame ? sf::Color::Green : sf::Color::Red);
                        window.draw(cell);
                    }
                    else {
                        cell.setFillColor(sf::Color(240, 240, 240));
                        window.draw(cell);

                        if (grid[y][x] != 0) {
                            int bcount = grid[y][x];
                            txt.setPosition(sf::Vector2f((x + 0.5f) * scale - txt.getCharacterSize() / 4.0f, y * scale));
                            txt.setString(to_string(bcount));
                            sf::Color fillCol;

                            switch (bcount) {
                            case 1:
                                fillCol = { 0, 0, 255 };
                                break;
                            case 2:
                                fillCol = { 0, 155, 0 };
                                break;
                            case 3:
                                fillCol = { 220, 0, 0 };
                                break;
                            case 4:
                                fillCol = { 0, 0, 153 };
                                break;
                            case 5:
                                fillCol = { 179, 0, 0 };
                                break;
                            case 6:
                                fillCol = { 0, 128, 128 };
                                break;
                            case 7:
                                fillCol = { 0, 0, 0 };
                                break;
                            case 8:
                                fillCol = { 128, 128, 128 };
                            }

                            txt.setFillColor(fillCol);
                            window.draw(txt);
                        }
                    }
                }
            }
        }
        window.display();
    }

    return 0;
}