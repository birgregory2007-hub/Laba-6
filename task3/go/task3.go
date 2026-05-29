package main

import (
    "fmt"
    "math"
)

const EPS = 1e-3
const MAX_ITER = 10000

func printMatrix(title string, A [][]float64, b []float64) {
    fmt.Println(title)
    n := len(A)
    for i := 0; i < n; i++ {
        for j := 0; j < n; j++ {
            fmt.Printf("%10.4f ", A[i][j])
        }
        fmt.Printf("| %10.4f\n", b[i])
    }
    fmt.Println()
}

// LU-разложение
func solveLU(A [][]float64, b []float64) []float64 {
    n := len(A)
    L := make([][]float64, n)
    U := make([][]float64, n)
    for i := 0; i < n; i++ {
        L[i] = make([]float64, n)
        U[i] = make([]float64, n)
    }
    x := make([]float64, n)
    y := make([]float64, n)
    
    fmt.Println("\n============================================================")
    fmt.Println("Прямой метод: LU-разложение")
    fmt.Println("============================================================")
    
    // LU-разложение
    for i := 0; i < n; i++ {
        for k := i; k < n; k++ {
            sum := 0.0
            for j := 0; j < i; j++ {
                sum += L[i][j] * U[j][k]
            }
            U[i][k] = A[i][k] - sum
        }
        
        for k := i; k < n; k++ {
            if i == k {
                L[i][i] = 1.0
            } else {
                sum := 0.0
                for j := 0; j < i; j++ {
                    sum += L[k][j] * U[j][i]
                }
                L[k][i] = (A[k][i] - sum) / U[i][i]
            }
        }
    }
    
    fmt.Println("\nМатрица L (нижняя треугольная):")
    for i := 0; i < n; i++ {
        for j := 0; j < n; j++ {
            fmt.Printf("%10.4f ", L[i][j])
        }
        fmt.Println()
    }
    
    fmt.Println("\nМатрица U (верхняя треугольная):")
    for i := 0; i < n; i++ {
        for j := 0; j < n; j++ {
            fmt.Printf("%10.4f ", U[i][j])
        }
        fmt.Println()
    }
    
    // Решение Ly = b
    fmt.Println("\nРешение Ly = b:")
    for i := 0; i < n; i++ {
        sum := 0.0
        for j := 0; j < i; j++ {
            sum += L[i][j] * y[j]
        }
        y[i] = b[i] - sum
        fmt.Printf("y%d = %.6f\n", i+1, y[i])
    }
    
    // Решение Ux = y
    fmt.Println("\nРешение Ux = y:")
    for i := n - 1; i >= 0; i-- {
        sum := 0.0
        for j := i + 1; j < n; j++ {
            sum += U[i][j] * x[j]
        }
        x[i] = (y[i] - sum) / U[i][i]
        fmt.Printf("x%d = %.6f\n", i+1, x[i])
    }
    
    return x
}

// Метод простой итерации
func solveIteration(A [][]float64, b []float64) []float64 {
    n := len(A)
    fmt.Println("\n============================================================")
    fmt.Println("Итерационный метод: Метод простой итерации")
    fmt.Println("============================================================")
    
    // Преобразование к каноническому виду
    C := make([][]float64, n)
    for i := 0; i < n; i++ {
        C[i] = make([]float64, n)
    }
    f := make([]float64, n)
    normC := 0.0
    
    fmt.Println("\nПреобразование к каноническому виду x = C*x + f:")
    for i := 0; i < n; i++ {
        f[i] = b[i] / A[i][i]
        rowSum := 0.0
        for j := 0; j < n; j++ {
            if i != j {
                C[i][j] = -A[i][j] / A[i][i]
                rowSum += math.Abs(C[i][j])
            }
        }
        if rowSum > normC {
            normC = rowSum
        }
        fmt.Printf("f[%d] = %.4f\n", i+1, f[i])
    }
    
    fmt.Printf("\nНорма матрицы ||C|| = %.4f", normC)
    if normC < 1.0 {
        fmt.Println(" (условие сходимости выполняется)")
    } else {
        fmt.Println(" (условие сходимости не выполнено)")
    }
    
    // Итерационный процесс
    x := make([]float64, n)
    xNew := make([]float64, n)
    
    fmt.Printf("\n%-6s %-12s %-12s %-12s %-12s %-12s\n", "N", "x1", "x2", "x3", "x4", "εn")
    fmt.Println("------------------------------------------------------------")
    
    for k := 1; k <= MAX_ITER; k++ {
        maxDiff := 0.0
        
        for i := 0; i < n; i++ {
		sum := 0.0
            for j := 0; j < n; j++ {
                sum += C[i][j] * x[j]
            }
            xNew[i] = sum + f[i]
            diff := math.Abs(xNew[i] - x[i])
            if diff > maxDiff {
                maxDiff = diff
            }
        }
        
        copy(x, xNew)
        
        fmt.Printf("%-6d %-12.4f %-12.4f %-12.4f %-12.4f %-12.6f\n", 
                   k, x[0], x[1], x[2], x[3], maxDiff)
        
        if maxDiff < EPS {
            fmt.Printf("\nДостигнута точность ε = %.0e за %d итераций.\n", EPS, k)
            break
        }
        
        if k == MAX_ITER {
            fmt.Println("\nПревышено максимальное число итераций.")
        }
    }
    
    return x
}

func main() {
    // Параметры для варианта 1
    M := -1.19
    N := -0.21
    P := 1.21
    
    // Матрица A
    A := [][]float64{
        {M, -0.04, 0.21, -1.16},
        {0.25, -1.23, N, -0.09},
        {-0.21, N, 0.80, -0.13},
        {0.15, -1.31, 0.06, P},
    }
    
    // Вектор b
    b := []float64{-1.24, P, 2.56, M}
    
    fmt.Printf("Параметры: M = %.2f, N = %.2f, P = %.2f\n", M, N, P)
    printMatrix("Исходная система Ax = b:", A, b)
    
    // Решение методом LU-разложения
    rootsLU := solveLU(A, b)
    
    // Решение итерационным методом
    rootsIter := solveIteration(A, b)
    
    // Вывод итоговых результатов
    fmt.Println("\n============================================================")
    fmt.Println("ИТОГОВЫЕ КОРНИ СИСТЕМЫ")
    fmt.Println("============================================================")
    
    fmt.Println("\nМетод LU-разложения:")
    for i := 0; i < 4; i++ {
        fmt.Printf("x%d = %.6f\n", i+1, rootsLU[i])
    }
    
    fmt.Println("\nМетод простой итерации:")
    for i := 0; i < 4; i++ {
        fmt.Printf("x%d = %.6f\n", i+1, rootsIter[i])
    }
}
