#include <iostream>
#include <vector>
#include <string>
#include <queue>
#include <set>
#include <map>
#include <algorithm>

std::string boardToString(const std::vector<std::vector<int>>& board) {
    std::string res;
    for (const auto& row : board) {
        for (int val : row) {
            res += std::to_string(val);
        }
    }
    return res;
}

std::vector<std::vector<int>> stringToBoard(const std::string& s, int n, int m) {
    std::vector<std::vector<int>> board(n, std::vector<int>(m));
    int idx = 0;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            board[i][j] = s[idx++] - '0';
        }
    }
    return board;
}

void printBoard(const std::vector<std::vector<int>>& board, int step, const std::string& label = "") {
    int n = board.size(), m = board[0].size();
    std::cout << "\nШАГ " << step << ": " << label << std::endl;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            std::cout << board[i][j] << " ";
        }
        std::cout << std::endl;
    }
    std::cout << std::endl;
}

// ШАХМАТНЫЙ ПАТТЕРН (Вариант 1)
bool isChessPattern(const std::vector<std::vector<int>>& board) {
    int n = board.size(), m = board[0].size();

    // Паттерн 1: чётная сумма координат = 0, нечётная = 1
    bool pattern1 = true;
    for (int i = 0; i < n && pattern1; ++i) {
        for (int j = 0; j < m; ++j) {
            int expected = ((i + j) % 2 == 0) ? 0 : 1;
            if (board[i][j] != expected) {
                pattern1 = false;
                break;
            }
        }
    }

    // Паттерн 2: чётная сумма координат = 1, нечётная = 0
    bool pattern2 = true;
    for (int i = 0; i < n && pattern2; ++i) {
        for (int j = 0; j < m; ++j) {
            int expected = ((i + j) % 2 == 0) ? 1 : 0;
            if (board[i][j] != expected) {
                pattern2 = false;
                break;
            }
        }
    }

    return pattern1 || pattern2;
}

// Генерация возможных ходов (переворачивание пары соседних монет)
std::vector<std::pair<std::pair<int,int>, std::pair<int,int>>> getMoves(int n, int m) {
    std::vector<std::pair<std::pair<int,int>, std::pair<int,int>>> moves;

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            // Горизонтальная пара
            if (j + 1 < m) {
                moves.push_back({{i, j}, {i, j + 1}});
            }
            // Вертикальная пара
            if (i + 1 < n) {
                moves.push_back({{i, j}, {i + 1, j}});
            }
        }
    }

    return moves;
}

// BFS для поиска минимального числа ходов
void BFS(int n, int m, const std::vector<std::vector<int>>& startBoard) {
    std::string startStr = boardToString(startBoard);
    std::queue<std::pair<std::string, int>> q;
    std::set<std::string> visited;
    std::map<std::string, std::string> parent;

    q.push({startStr, 0});
    visited.insert(startStr);
    parent[startStr] = "";

    std::string targetStr = "";
    int minMoves = -1;

    std::vector<std::pair<std::pair<int,int>, std::pair<int,int>>> moveOrder = getMoves(n, m);

    while (!q.empty()) {
        auto front = q.front();
        q.pop();

        std::string curStr = front.first;
        int moves = front.second;

        // Проверка, достигли ли мы шахматного паттерна
        if (isChessPattern(stringToBoard(curStr, n, m))) {
            targetStr = curStr;
            minMoves = moves;
            break;
        }

        std::vector<std::vector<int>> curBoard = stringToBoard(curStr, n, m);

        // Перебираем все возможные ходы
        for (const auto& mv : moveOrder) {
            int r1 = mv.first.first, c1 = mv.first.second;
            int r2 = mv.second.first, c2 = mv.second.second;

            std::vector<std::vector<int>> nextBoard = curBoard;
            nextBoard[r1][c1] ^= 1;  // Переворачиваем монету
            nextBoard[r2][c2] ^= 1;  // Переворачиваем монету

            std::string nextStr = boardToString(nextBoard);

            if (visited.find(nextStr) == visited.end()) {
                visited.insert(nextStr);
                parent[nextStr] = curStr;
                q.push({nextStr, moves + 1});
            }
        }
    }

    if (minMoves == -1) {
        std::cout << "\nРешение не найдено." << std::endl;
        return;
    }

    // Восстановление пути
    std::vector<std::string> path;
    std::string curr = targetStr;
    while (!curr.empty()) {
        path.push_back(curr);
        curr = parent[curr];
    }
    std::reverse(path.begin(), path.end());

    for (size_t step = 0; step < path.size(); ++step) {
        std::vector<std::vector<int>> board = stringToBoard(path[step], n, m);
        std::string label;
        if (step == 0) {
            label = "Начальное состояние";
        } else if (step == path.size() - 1) {
            label = "Итоговый шахматный паттерн";
        } else {
            label = "Промежуточный шаг";
        }
        printBoard(board, step, label);
    }

    std::cout << "Минимальное число ходов: " << minMoves << std::endl;
}

int main() {
    int n, m;
    std::cout << "Введите размеры доски N x M: ";
    std::cin >> n >> m;

    // Убираем ограничение на размер! Доска может быть любого размера.
    if (n <= 0 || m <= 0) {
        std::cout << "Ошибка: размеры должны быть положительными числами" << std::endl;
        return 1;
    }

    std::vector<std::vector<int>> board(n, std::vector<int>(m));
    std::cout << "Введите начальное состояние (" << n << " строк по " << m << " чисел 0 или 1):" << std::endl;

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            std::cin >> board[i][j];
            if (board[i][j] != 0 && board[i][j] != 1) {
                std::cout << "Ошибка: допустимы только 0 или 1" << std::endl;
                return 1;
            }
        }
    }

    BFS(n, m, board);

    return 0;
}
