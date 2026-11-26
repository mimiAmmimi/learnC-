#include <SFML/Graphics.hpp>
#include <vector>
#include <random>
#include <string>

using namespace std;
// Константы для настройки мира
const unsigned int WORLD_WIDTH = 250;  // Ширина сетки
const unsigned int WORLD_HEIGHT = 200;  // Высота сетки
const unsigned int CELL_SIZE = 5;  // Размер клетки в пикселях
const sf::Color LIVE_COLOR = sf::Color::White;  // Цвет "живых" клеток
const sf::Color DEAD_COLOR = sf::Color::Black;  // Цвет "мертвых" клеток
const sf::Color GRID_COLOR = sf::Color::Red;    // Цвет линий сетки

// Структура Point представляет клетку сетки, хранящую её статус
struct Point {
    bool is_live = false;  // Флаг, жива ли клетка
};

void initWorld(std::vector<std::vector<Point>>& world) {
    random_device rd;
    mt19937 gen(rd());                    // генератор случайных чисел
    uniform_int_distribution<> dis(0, 1); // диапазон: 0 или 1

    for (unsigned int y = 0; y < WORLD_HEIGHT; ++y) {
        for (unsigned int x = 0; x < WORLD_WIDTH; ++x) {
            world[y][x].is_live = dis(gen) == 1;  // случайный статус
        }
    }
}

void updateWorld(vector<vector<Point>>& world,
    const vector<vector<Point>>& prevWorld) {
    // Лямбда-функция для подсчёта живых соседей вокруг клетки
    auto countLiveNeighbors = [&](unsigned int x, unsigned int y) -> unsigned int {
        unsigned int count = 0;
        for (int dy = -1; dy <= 1; ++dy) {
            for (int dx = -1; dx <= 1; ++dx) {
                if (dx == 0 && dy == 0) continue;  // пропуск самой клетки
                int nx = static_cast<int>(x) + dx;
                int ny = static_cast<int>(y) + dy;
                if (nx >= 0 && ny >= 0 && nx < static_cast<int>(WORLD_WIDTH) && ny < static_cast<int>(WORLD_HEIGHT)
                    && prevWorld[ny][nx].is_live) {
                    ++count;
                }
            }
        }
        return count;
        };

    // Применение правил «Жизни» к каждой клетке 
    for (unsigned int y = 0; y < WORLD_HEIGHT; ++y) {
        for (unsigned int x = 0; x < WORLD_WIDTH; ++x) {
            unsigned int liveNeighbors = countLiveNeighbors(x, y);
            if (prevWorld[y][x].is_live) {
                world[y][x].is_live = liveNeighbors != 6 || liveNeighbors != 7 || liveNeighbors != 8;  // S12345
            }
            else {
                world[y][x].is_live = liveNeighbors == 3;                        // B3
            }
        }
    }
}

bool worldsAreEqual(const vector<vector<Point>>& w1,
    const vector<vector<Point>>& w2) {
    for (unsigned int y = 0; y < WORLD_HEIGHT; ++y) {
        for (unsigned int x = 0; x < WORLD_WIDTH; ++x) {
            if (w1[y][x].is_live != w2[y][x].is_live) {
                return false;
            }
        }
    }
    return true;
}

int main() {
    sf::RenderWindow window(sf::VideoMode(WORLD_WIDTH * CELL_SIZE,
        WORLD_HEIGHT * CELL_SIZE), "Game of Life");

    // Текущее и предыдущее состояния мира (массивы хранят клетки — Point!)
    vector<vector<Point>> world(WORLD_HEIGHT, vector<Point>(WORLD_WIDTH));
    vector<vector<Point>> prevWorld(WORLD_HEIGHT, vector<Point>(WORLD_WIDTH));

    initWorld(world);  // инициализируем мир

    sf::Font font;
    if (!font.loadFromFile("arial.ttf")) {  // путь к файлу шрифта
        return 1;
    }
    sf::Text statusText;
    statusText.setFont(font);
    statusText.setCharacterSize(24);
    statusText.setFillColor(sf::Color::Red);

    sf::Clock clock;
    const sf::Time updateInterval = sf::seconds(0.5f);  // интервал обновления

    bool optimalDetected = false;
    bool showGrid = false;   // отображение сетки
    bool isPaused = false;   // пауза

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            }
            else if (event.type == sf::Event::KeyPressed) {
                if (event.key.code == sf::Keyboard::G) {
                    showGrid = !showGrid;              // переключение сетки
                }
                else if (event.key.code == sf::Keyboard::P) {
                    isPaused = !isPaused;              // переключение паузы
                    if (isPaused) statusText.setString("Paused");
                }
                else if (event.key.code == sf::Keyboard::R) {
                    initWorld(world);                  // перезапуск игры
                    isPaused = false;
                    optimalDetected = false;
                    statusText.setString("");
                }
            }
        }

        // Если пауза не активна и интервал прошёл — обновляем мир
        if (!isPaused && clock.getElapsedTime() >= updateInterval) {
            clock.restart();
            prevWorld = world;
            updateWorld(world, prevWorld);

            if (worldsAreEqual(world, prevWorld)) {
                statusText.setString("Optimal configuration detected");
                optimalDetected = true;
            }

            // Проверка на отсутствие живых клеток
            bool allDead = true;
            for (const auto& row : world) {
                for (const auto& cell : row) {
                    if (cell.is_live) { allDead = false; break; }
                }
                if (!allDead) break;
            }
            if (allDead) {
                statusText.setString("All points died");
                optimalDetected = true;
            }
        }

        window.clear(sf::Color::Black);

        // Рисование клеток
        for (unsigned int y = 0; y < WORLD_HEIGHT; ++y) {
            for (unsigned int x = 0; x < WORLD_WIDTH; ++x) {
                sf::RectangleShape cell(sf::Vector2f(CELL_SIZE, CELL_SIZE));
                cell.setPosition(x * CELL_SIZE, y * CELL_SIZE);
                cell.setFillColor(world[y][x].is_live ? LIVE_COLOR : DEAD_COLOR);
                window.draw(cell);
            }
        }

        // Отображение сетки, если включена
        if (showGrid) {
            sf::VertexArray gridLines(sf::Lines);
            for (unsigned int i = 0; i <= WORLD_WIDTH; ++i) {
                gridLines.append(sf::Vertex(sf::Vector2f(i * CELL_SIZE, 0), GRID_COLOR));
                gridLines.append(sf::Vertex(sf::Vector2f(i * CELL_SIZE, WORLD_HEIGHT * CELL_SIZE), GRID_COLOR));
            }
            for (unsigned int i = 0; i <= WORLD_HEIGHT; ++i) {
                gridLines.append(sf::Vertex(sf::Vector2f(0, i * CELL_SIZE), GRID_COLOR));
                gridLines.append(sf::Vertex(sf::Vector2f(WORLD_WIDTH * CELL_SIZE, i * CELL_SIZE), GRID_COLOR));
            }
            window.draw(gridLines);
        }

        // Отображение статуса (стабильная конфигурация или пауза)
        if (optimalDetected || isPaused) {
            window.draw(statusText);
        }

        window.display();
    }
    return 0;
}
