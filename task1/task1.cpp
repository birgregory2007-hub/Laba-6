#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <algorithm>
#include <thread>
#include <chrono>
#include <random>

void task1_1() {
    std::cout << "\n========== Задание 1.1 ==========" << std::endl;
    
    int M, N;
    std::cout << "Введите размеры матрицы M и N: ";
    std::cin >> M >> N;
    
    // Инициализация матрицы случайными числами [0, 100]
    std::vector<std::vector<int>> matrix(M, std::vector<int>(N));
    for (int i = 0; i < M; ++i) {
        for (int j = 0; j < N; ++j) {
            matrix[i][j] = rand() % 101;
        }
    }
    
    std::cout << "\nИсходная матрица:" << std::endl;
    for (int i = 0; i < M; ++i) {
        for (int j = 0; j < N; ++j) {
            std::cout << std::setw(4) << matrix[i][j];
        }
        std::cout << std::endl;
    }
    
    // Вычисление общего среднего арифметического
    double total_sum = 0;
    for (int i = 0; i < M; ++i) {
        for (int j = 0; j < N; ++j) {
            total_sum += matrix[i][j];
        }
    }
    double total_avg = total_sum / (M * N);
    std::cout << "\nСреднее арифметическое всех элементов: " << std::fixed << std::setprecision(2) << total_avg << std::endl;
    
    // Вычисление среднего арифметического для каждой строки
    std::vector<double> row_avg(M);
    double max_avg = -1;
    int max_row_index = 0;
    
    std::cout << "\nСреднее арифметическое по строкам:" << std::endl;
    for (int i = 0; i < M; ++i) {
        double row_sum = 0;
        for (int j = 0; j < N; ++j) {
            row_sum += matrix[i][j];
        }
        row_avg[i] = row_sum / N;
        std::cout << "Строка " << i + 1 << ": " << std::fixed << std::setprecision(2) << row_avg[i] << std::endl;
        
        if (row_avg[i] > max_avg) {
            max_avg = row_avg[i];
            max_row_index = i;
        }
    }
    
    std::cout << "\nИндекс строки с максимальным средним арифметическим: " << max_row_index + 1 << std::endl;
}

void task1_2() {
    std::cout << "\n========== Задание 1.2 ==========" << std::endl;
    
    int N;
    std::cout << "Введите размер квадратной матрицы N (N > 5): ";
    std::cin >> N;
    
    // Инициализация квадратной матрицы случайными числами [-100, 100]
    std::vector<std::vector<int>> matrix(N, std::vector<int>(N));
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            matrix[i][j] = -100 + rand() % 201;
        }
    }
    
    std::cout << "\nИсходная матрица:" << std::endl;
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            std::cout << std::setw(5) << matrix[i][j];
        }
        std::cout << std::endl;
    }
    
    // Сортировка столбцов: чётные индексы по возрастанию, нечётные по убыванию
    for (int j = 0; j < N; ++j) {
        std::vector<int> column(N);
        for (int i = 0; i < N; ++i) {
            column[i] = matrix[i][j];
        }
        
        if (j % 2 == 0) {
            // Чётный столбец - сортировка по возрастанию
            std::sort(column.begin(), column.end());
        } else {
            // Нечётный столбец - сортировка по убыванию
            std::sort(column.begin(), column.end(), std::greater<int>());
        }
        
        for (int i = 0; i < N; ++i) {
            matrix[i][j] = column[i];
        }
    }
    
    std::cout << "\nМатрица после сортировки столбцов:" << std::endl;
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            std::cout << std::setw(5) << matrix[i][j];
        }
        std::cout << std::endl;
    }
}

// Клеточный автомат
class GameOfLife {
private:
    std::vector<std::vector<bool>> grid;
    std::vector<std::vector<bool>> nextGrid;
    int rows, cols;
    
    int countLiveNeighbors(int r, int c)
{
        int count = 0;
        for (int dr = -1; dr <= 1; ++dr) {
            for (int dc = -1; dc <= 1; ++dc) {
                if (dr == 0 && dc == 0) continue;
                int nr = r + dr;
                int nc = c + dc;
                if (nr >= 0 && nr < rows && nc >= 0 && nc < cols) {
                    if (grid[nr][nc]) count++;
                }
            }
        }
        return count;
    }
    
public:
    GameOfLife(int r, int c) : rows(r), cols(c) {
        grid.resize(rows, std::vector<bool>(cols, false));
        nextGrid.resize(rows, std::vector<bool>(cols, false));
    }
    
    void setCell(int r, int c, bool alive) {
        if (r >= 0 && r < rows && c >= 0 && c < cols) {
            grid[r][c] = alive;
        }
    }
    
    void addGlider(int r, int c) {
        // Glider pattern (движется по диагонали)
        setCell(r, c+1, true);
        setCell(r+1, c+2, true);
        setCell(r+2, c, true);
        setCell(r+2, c+1, true);
        setCell(r+2, c+2, true);
    }
    
    void addLightweightSpaceship(int r, int c) {
        // LWSS (Lightweight Spaceship)
        setCell(r, c+1, true);
        setCell(r, c+2, true);
        setCell(r+1, c, true);
        setCell(r+1, c+3, true);
        setCell(r+2, c, true);
        setCell(r+2, c+3, true);
        setCell(r+3, c+1, true);
        setCell(r+3, c+2, true);
        setCell(r+3, c+3, true);
    }
    
    void addMiddleweightSpaceship(int r, int c) {
        // MWSS (Middleweight Spaceship)
        setCell(r, c+1, true);
        setCell(r, c+2, true);
        setCell(r+1, c, true);
        setCell(r+1, c+4, true);
        setCell(r+2, c, true);
        setCell(r+2, c+4, true);
        setCell(r+3, c, true);
        setCell(r+3, c+4, true);
        setCell(r+4, c+1, true);
        setCell(r+4, c+2, true);
        setCell(r+4, c+3, true);
    }
    
    void addHeavyweightSpaceship(int r, int c) {
        // HWSS (Heavyweight Spaceship)
        setCell(r, c+1, true);
        setCell(r, c+2, true);
        setCell(r+1, c, true);
        setCell(r+1, c+5, true);
        setCell(r+2, c, true);
        setCell(r+2, c+5, true);
        setCell(r+3, c, true);
        setCell(r+3, c+5, true);
        setCell(r+4, c, true);
        setCell(r+4, c+5, true);
        setCell(r+5, c+1, true);
        setCell(r+5, c+2, true);
        setCell(r+5, c+3, true);
        setCell(r+5, c+4, true);
    }
    
    void addQueenBeeShuttle(int r, int c) {
        // Queen Bee Shuttle
        setCell(r, c+1, true);
        setCell(r, c+2, true);
        setCell(r+1, c, true);
        setCell(r+1, c+3, true);
        setCell(r+2, c+1, true);
        setCell(r+2, c+2, true);
        setCell(r+2, c+3, true);
        setCell(r+3, c+1, true);
        setCell(r+3, c+3, true);
        setCell(r+4, c+2, true);
    }
    
    void randomFill(int density = 30) {
        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < cols; ++j) {
                grid[i][j] = (rand() % 100) < density;
            }
        }
    }
    
    void update() {
        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < cols; ++j) {
                int neighbors = countLiveNeighbors(i, j);
                if (grid[i][j]) {
                    // Живая клетка выживает при 2 или 3 соседях
                    nextGrid[i][j] = (neighbors == 2 || neighbors == 3);
                } else {
                    // Мёртвая клетка оживает при 3 соседях
                    nextGrid[i][j] = (neighbors == 3);
                }
            }
        }
        std::swap(grid, nextGrid);
    }
    
    void display() {
        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < cols; ++j) {
                std::cout << (grid[i][j] ? "█" : " ");
            }
            std::cout << std::endl;
        }
    }
    
    void displayWithNumbers() {
        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < cols; ++j) {
                std::cout << (grid[i][j] ? "1" : "0") << " ";
            }
            std::cout << std::endl;
        }
    }
    
    void runAnimation(int generations, int delayMs) {
        std::cout << "\nНачальное состояние:" << std::endl;
        displayWithNumbers();
        std::cout << std::endl;
        
        for (int gen = 1; gen <= generations; ++gen) {
            update();
            std::this_thread::sleep_for(std::chrono::milliseconds(delayMs));
            
            // Очистка консоли
            std::cout << "\033[2J\033[1;1H";
            
            std::cout << "Поколение " << gen << ":" << std::endl;
            displayWithNumbers();
            std::cout << std::endl;
        }
    }
};

void task1_3() {
    std::cout << "\n========== Задание 1.3 ==========" << std::endl;
    std::cout << "Клеточный автомат Джона Конвея 'Игра Жизнь'" << std::endl;
    
    int rows = 20, cols = 40;
    GameOfLife game(rows, cols);
    
    std::cout << "\nВыберите фигуру для демонстрации:" << std::endl;
    std::cout << "1 - Glider (планер)" << std::endl;
    std::cout << "2 - Lightweight Spaceship (лёгкий корабль)" << std::endl;
    std::cout << "3 - Middleweight Spaceship (средний корабль)" << std::endl;
    std::cout << "4 - Heavyweight Spaceship (тяжёлый корабль)" << std::endl;
    std::cout << "5 - Queen Bee Shuttle (пчелиный челнок)" << std::endl;
    std::cout << "6 - Случайная колония" << std::endl;
    
    int choice;
    std::cin >> choice;
    
    switch (choice) {
        case 1:
            game.addGlider(rows/2 - 2, cols/2 - 2);
            break;
        case 2:
            game.addLightweightSpaceship(rows/2 - 3, cols/2 - 3);
            break;
        case 3:
            game.addMiddleweightSpaceship(rows/2 - 3, cols/2 - 4);
            break;
        case 4:
            game.addHeavyweightSpaceship(rows/2 - 4, cols/2 - 4);
            break;
        case 5:
            game.addQueenBeeShuttle(rows/2 - 4, cols/2 - 4);
            break;
        case 6:
            game.randomFill(25);
            break;
        default:
            game.addGlider(rows/2 - 2, cols/2 - 2);
            break;
    }
    
    std::cout << "\nСколько поколений показать? ";
    int generations;
    std::cin >> generations;
    
    game.runAnimation(generations, 200);
}

int main() {
    srand(static_cast<unsigned>(time(nullptr)));
    
    task1_1();
    task1_2();
    task1_3();
    
    return 0;
}

