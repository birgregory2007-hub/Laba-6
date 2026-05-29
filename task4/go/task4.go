package main

import (
 "container/list"
 "fmt"
)

// Преобразование доски в строку
func boardToString(board [][]int) string {
 res := ""
 for i := 0; i < len(board); i++ {
  for j := 0; j < len(board[0]); j++ {
   res += fmt.Sprintf("%d", board[i][j])
  }
 }
 return res
}

// Преобразование строки в доску
func stringToBoard(s string, n, m int) [][]int {
 board := make([][]int, n)
 for i := 0; i < n; i++ {
  board[i] = make([]int, m)
  for j := 0; j < m; j++ {
   board[i][j] = int(s[i*m+j] - '0')
  }
 }
 return board
}

// Вывод доски
func printBoard(board [][]int, step int, label string) {
 n := len(board)
 m := len(board[0])
 fmt.Printf("\nШАГ %d: %s\n", step, label)
 for i := 0; i < n; i++ {
  for j := 0; j < m; j++ {
   fmt.Printf("%d ", board[i][j])
  }
  fmt.Println()
 }
 fmt.Println()
}

// ========== ШАХМАТНЫЙ ПАТТЕРН (Вариант 1) ==========
func isChessPattern(board [][]int) bool {
 n := len(board)
 m := len(board[0])

 // Паттерн 1: чётная сумма координат = 0, нечётная = 1
 pattern1 := true
 for i := 0; i < n && pattern1; i++ {
  for j := 0; j < m; j++ {
   expected := 0
   if (i+j)%2 == 0 {
    expected = 0
   } else {
    expected = 1
   }
   if board[i][j] != expected {
    pattern1 = false
    break
   }
  }
 }

 // Паттерн 2: чётная сумма координат = 1, нечётная = 0
 pattern2 := true
 for i := 0; i < n && pattern2; i++ {
  for j := 0; j < m; j++ {
   expected := 0
   if (i+j)%2 == 0 {
    expected = 1
   } else {
    expected = 0
   }
   if board[i][j] != expected {
    pattern2 = false
    break
   }
  }
 }

 return pattern1 || pattern2
}

// Генерация возможных ходов (переворачивание пары соседних монет)
func getMoves(n, m int) [][4]int {
 moves := make([][4]int, 0)

 for i := 0; i < n; i++ {
  for j := 0; j < m; j++ {
   // Горизонтальная пара
   if j+1 < m {
    moves = append(moves, [4]int{i, j, i, j + 1})
   }
   // Вертикальная пара
   if i+1 < n {
    moves = append(moves, [4]int{i, j, i + 1, j})
   }
  }
 }

 return moves
}

// BFS для поиска минимального числа ходов
func BFS(n, m int, startBoard [][]int) {
 startStr := boardToString(startBoard)
 queue := list.New()
 visited := make(map[string]bool)
 parent := make(map[string]string)
 distance := make(map[string]int)

 queue.PushBack(startStr)
 visited[startStr] = true
 parent[startStr] = ""
 distance[startStr] = 0

 var targetStr string
 minMoves := -1

 moves := getMoves(n, m)

 for queue.Len() > 0 {
  front := queue.Front()
  queue.Remove(front)
  curStr := front.Value.(string)

  if isChessPattern(stringToBoard(curStr, n, m)) {
   targetStr = curStr
   minMoves = distance[curStr]
   break
  }

  curBoard := stringToBoard(curStr, n, m)

  for _, mv := range moves {
   r1, c1, r2, c2 := mv[0], mv[1], mv[2], mv[3]

   // Копируем доску
   nextBoard := make([][]int, n)
   for i := 0; i < n; i++ {
    nextBoard[i] = make([]int, m)
    copy(nextBoard[i], curBoard[i])
   }

   // Переворачиваем монеты
   if nextBoard[r1][c1] == 0 {
    nextBoard[r1][c1] = 1
   } else {
    nextBoard[r1][c1] = 0
   }
   if nextBoard[r2][c2] == 0 {
    nextBoard[r2][c2] = 1
   } else {
    nextBoard[r2][c2] = 0
   }

   nextStr := boardToString(nextBoard)

   if !visited[nextStr] {
    visited[nextStr] = true
    parent[nextStr] = curStr
    distance[nextStr] = distance[curStr] + 1
    queue.PushBack(nextStr)
   }
  }
 }

 if minMoves == -1 {
  fmt.Println("\nРешение не найдено.")
  return
 }

 // Восстановление пути
 path := make([]string, 0)
 curr := targetStr
 for curr != "" {
  path = append([]string{curr}, path...)
  curr = parent[curr]
 }

 for step := 0; step < len(path); step++ {
  board := stringToBoard(path[step], n, m)
  label := ""
  if step == 0 {
   label = "Начальное состояние"
  } else if step == len(path)-1 {
   label = "Итоговый шахматный паттерн"
  } else {
   label = "Промежуточный шаг"
  }
  printBoard(board, step, label)
 }

 fmt.Printf("Минимальное число ходов: %d\n", minMoves)
}

func main() {
 var n, m int
 fmt.Print("Введите размеры доски N x M: ")
 fmt.Scan(&n, &m)

 // Убираем ограничение на размер! Доска может быть любого размера.
 if n <= 0 || m <= 0 {
  fmt.Println("Ошибка: размеры должны быть положительными числами")
  return
 }

 board := make([][]int, n)
 fmt.Printf("Введите начальное состояние (%d строк по %d чисел 0 или 1):\n", n, m)

 for i := 0; i < n; i++ {
  board[i] = make([]int, m)
  for j := 0; j < m; j++ {
   fmt.Scan(&board[i][j])
   if board[i][j] != 0 && board[i][j] != 1 {
    fmt.Println("Ошибка: допустимы только 0 или 1")
    return
   }
  }
 }

 BFS(n, m, board)
}
