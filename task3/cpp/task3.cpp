#include <iostream>
#include <vector>
#include <cmath>
#include <iomanip>

const double EPS = 1e-3;
const int MAX_ITER = 10000;

void printMatrix(const std::string& title, const std::vector<std::vector<double>>& A, const std::vector<double>& b) {
    std::cout << title << std::endl;
    int n = A.size();
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            std::cout << std::setw(10) << std::fixed << std::setprecision(4) << A[i][j] << " ";
        }
        std::cout << "| " << std::setw(10) << b[i] << std::endl;
    }
    std::cout << std::endl;
}

// ============================== LU-разложение ==============================
std::vector<double> solveLU(std::vector<std::vector<double>> A, std::vector<double> b) {
    int n = A.size();
    std::vector<std::vector<double>> L(n, std::vector<double>(n, 0.0));
    std::vector<std::vector<double>> U(n, std::vector<double>(n, 0.0));
    std::vector<double> x(n), y(n);
    
    std::cout << "\n============================================================" << std::endl;
    std::cout << "Прямой метод: LU-разложение" << std::endl;
    std::cout << "============================================================" << std::endl;
    
    // LU-разложение (метод Дулиттла)
    for (int i = 0; i < n; ++i) {
        // Верхняя треугольная матрица U
        for (int k = i; k < n; ++k) {
            double sum = 0.0;
            for (int j = 0; j < i; ++j) {
                sum += L[i][j] * U[j][k];
            }
            U[i][k] = A[i][k] - sum;
        }
        
        // Нижняя треугольная матрица L
        for (int k = i; k < n; ++k) {
            if (i == k) {
                L[i][i] = 1.0;
            } else {
                double sum = 0.0;
                for (int j = 0; j < i; ++j) {
                    sum += L[k][j] * U[j][i];
                }
                L[k][i] = (A[k][i] - sum) / U[i][i];
            }
        }
    }
    
    std::cout << "\nМатрица L (нижняя треугольная):" << std::endl;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            std::cout << std::setw(10) << std::fixed << std::setprecision(4) << L[i][j] << " ";
        }
        std::cout << std::endl;
    }
    
    std::cout << "\nМатрица U (верхняя треугольная):" << std::endl;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            std::cout << std::setw(10) << std::fixed << std::setprecision(4) << U[i][j] << " ";
        }
        std::cout << std::endl;
    }
    
    // Решение Ly = b (прямая подстановка)
    std::cout << "\nРешение Ly = b:" << std::endl;
    for (int i = 0; i < n; ++i) {
        double sum = 0.0;
        for (int j = 0; j < i; ++j) {
            sum += L[i][j] * y[j];
        }
        y[i] = b[i] - sum;
        std::cout << "y" << i + 1 << " = " << std::fixed << std::setprecision(6) << y[i] << std::endl;
    }
    
    // Решение Ux = y (обратная подстановка)
    std::cout << "\nРешение Ux = y:" << std::endl;
    for (int i = n - 1; i >= 0; --i) {
        double sum = 0.0;
        for (int j = i + 1; j < n; ++j) {
            sum += U[i][j] * x[j];
        }
        x[i] = (y[i] - sum) / U[i][i];
        std::cout << "x" << i + 1 << " = " << std::fixed << std::setprecision(6) << x[i] << std::endl;
    }
    
    return x;
}

// ============================== Метод простой итерации ==============================
std::vector<double> solveIteration(std::vector<std::vector<double>> A, std::vector<double> b) {
    int n = A.size();
    std::cout << "\n============================================================" << std::endl;
    std::cout << "Итерационный метод: Метод простой итерации" << std::endl;
    std::cout << "============================================================" << std::endl;
    
    // Преобразование к каноническому виду
    std::vector<std::vector<double>> C(n, std::vector<double>(n, 0.0));
    std::vector<double> f(n);
    double normC = 0.0;
    
    std::cout << "\nПреобразование к каноническому виду x = C*x + f:" << std::endl;
    for (int i = 0; i < n; ++i) {
        f[i] = b[i] / A[i][i];
        double rowSum = 0.0;
        for (int j = 0; j < n; ++j) {
            if (i != j) {
                C[i][j] = -A[i][j] / A[i][i];
                rowSum += fabs(C[i][j]);
            }
        }
        normC = std::max(normC, rowSum);
        std::cout << "f[" << i + 1 << "] = " << std::fixed << std::setprecision(4) << f[i] << std::endl;
    }
    
    std::cout << "\nНорма матрицы ||C|| = " << std::fixed << std::setprecision(4) << normC;
    if (normC < 1.0) {
        std::cout << " (условие сходимости выполняется)" << std::endl;
    } else {
        std::cout << " (условие сходимости не выполнено)" << std::endl;
    }
    
    // Итерационный процесс
    std::vector<double> x(n, 0.0);
    std::vector<double> x_new(n);
    
    std::cout << "\n" << std::left << std::setw(6) << "N" 
              << std::setw(12) << "x1" << std::setw(12) << "x2" 
              << std::setw(12) << "x3" << std::setw(12) << "x4" 
              << std::setw(12) << "εn" << std::endl;
    std::cout << std::string(60, '-') << std::endl;
    
    for (int k = 1; k <= MAX_ITER; ++k) {
        double maxDiff = 0.0;
        
        for (int i = 0; i < n; ++i) {
            double sum = 0.0;
            for (int j = 0; j < n; ++j) {
                sum += C[i][j] * x[j];
            }
            x_new[i] = sum + f[i];
            maxDiff = std::max(maxDiff, fabs(x_new[i] - x[i]));
        }
        
        x = x_new;
        
        std::cout << std::left << std::setw(6) << k 
                  << std::setw(12) << std::fixed << std::setprecision(4) << x[0]
                  << std::setw(12) << x[1] << std::setw(12) << x[2] 
                  << std::setw(12) << x[3] << std::setw(12) << maxDiff << std::endl;
        
        if (maxDiff < EPS) {
            std::cout << "\nДостигнута точность ε = " << EPS << " за " << k << " итераций." << std::endl;
            break;
        }
        
        if (k == MAX_ITER) {
            std::cout << "\nПревышено максимальное число итераций." << std::endl;
        }
    }
    
    return x;
}

// ============================== Проверка решения ==============================
void verifySolution(const std::vector<std::vector<double>>& A, const std::vector<double>& b, const std::vector<double>& x, const std::string& methodName) {
    int n = A.size();
    std::cout << "\nПроверка решения (" << methodName << "):" << std::endl;
    std::cout << "A*x - b = ";
    
    for (int i = 0; i < n; ++i) {
        double sum = 0.0;
        for (int j = 0; j < n; ++j) {
            sum += A[i][j] * x[j];
        }
        double residual = sum - b[i];
        std::cout << std::fixed << std::setprecision(6) << residual << " ";
    }
    std::cout << std::endl;
}

int main() {
    // Параметры для варианта 1
    const double M = -1.19;
    const double N = -0.21;
    const double P = 1.21;
    
    // Матрица A
    std::vector<std::vector<double>> A = {
        {M,    -0.04,  0.21,  -1.16},
        {0.25, -1.23,  N,     -0.09},
        {-0.21, N,     0.80,  -0.13},
        {0.15, -1.31,  0.06,  P}
    };
    
    // Вектор b
    std::vector<double> b = {-1.24, P, 2.56, M};
    
    std::cout << "Параметры: M = " << M << ", N = " << N << ", P = " << P << std::endl;
    printMatrix("Исходная система Ax = b:", A, b);
    
    // Вычисление определителя для проверки
    double det = A[0][0] * (A[1][1] * (A[2][2] * A[3][3] - A[2][3] * A[3][2]) -
                            A[1][2] * (A[2][1] * A[3][3] - A[2][3] * A[3][1]) +
                            A[1][3] * (A[2][1] * A[3][2] - A[2][2] * A[3][1])) -
                 A[0][1] * (A[1][0] * (A[2][2] * A[3][3] - A[2][3] * A[3][2]) -
                            A[1][2] * (A[2][0] * A[3][3] - A[2][3] * A[3][0]) +
                            A[1][3] * (A[2][0] * A[3][2] - A[2][2] * A[3][0])) +
                 A[0][2] * (A[1][0] * (A[2][1] * A[3][3] - A[2][3] * A[3][1]) -
                            A[1][1] * (A[2][0] * A[3][3] - A[2][3] * A[3][0]) +
                            A[1][3] * (A[2][0] * A[3][1] - A[2][1] * A[3][0])) -
                 A[0][3] * (A[1][0] * (A[2][1] * A[3][2] - A[2][2] * A[3][1]) -
                            A[1][1] * (A[2][0] * A[3][2] - A[2][2] * A[3][0]) +
                            A[1][2] * (A[2][0] * A[3][1] - A[2][1] * A[3][0]));
    
    std::cout << "Определитель матрицы A: " << std::fixed << std::setprecision(6) << det << std::endl;
    if (fabs(det) < 1e-10) {
        std::cout << "Внимание: определитель близок к нулю, решение может быть неединственным!" << std::endl;
    }
    
    // Решение методом LU-разложения
    std::vector<double> rootsLU = solveLU(A, b);
    
    // Решение итерационным методом
    std::vector<double> rootsIter = solveIteration(A, b);
    
    // Вывод итоговых результатов
    std::cout << "\n============================================================" << std::endl;
    std::cout << "ИТОГОВЫЕ КОРНИ СИСТЕМЫ" << std::endl;
    std::cout << "============================================================" << std::endl;
    
    std::cout << "\nМетод LU-разложения:" << std::endl;
    for (int i = 0; i < 4; ++i) {
        std::cout << "x" << i + 1 << " = " << std::fixed << std::setprecision(6) << rootsLU[i] << std::endl;
    }
    verifySolution(A, b, rootsLU, "LU-разложение");
    
    std::cout << "\nМетод простой итерации:" << std::endl;
    for (int i = 0; i < 4; ++i) {
        std::cout << "x" << i + 1 << " = " << std::fixed << std::setprecision(6) << rootsIter[i] << std::endl;
    }
    verifySolution(A, b, rootsIter, "простая итерация");
    
    return 0;
}
