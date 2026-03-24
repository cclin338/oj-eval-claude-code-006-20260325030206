#ifndef SERVER_H
#define SERVER_H

#include <cstdlib>
#include <iostream>

/*
 * You may need to define some global variables for the information of the game map here.
 * Although we don't encourage to use global variables in real cpp projects, you may have to use them because the use of
 * class is not taught yet. However, if you are member of A-class or have learnt the use of cpp class, member functions,
 * etc., you're free to modify this structure.
 */
int rows;         // The count of rows of the game map. You MUST NOT modify its name.
int columns;      // The count of columns of the game map. You MUST NOT modify its name.
int total_mines;  // The count of mines of the game map. You MUST NOT modify its name. You should initialize this
                  // variable in function InitMap. It will be used in the advanced task.
int game_state;  // The state of the game, 0 for continuing, 1 for winning, -1 for losing. You MUST NOT modify its name.

// Additional global variables to track game state
bool mine_map[35][35];        // true if cell contains mine, false otherwise
int cell_state[35][35];       // 0: unvisited, 1: visited, 2: marked
int mine_count[35][35];       // number of adjacent mines (for non-mine cells)
int visited_count;            // number of visited non-mine cells
int marked_mine_count;        // number of correctly marked mines

/**
 * @brief The definition of function InitMap()
 *
 * @details This function is designed to read the initial map from stdin. For example, if there is a 3 * 3 map in which
 * mines are located at (0, 1) and (1, 2) (0-based), the stdin would be
 *     3 3
 *     .X.
 *     ...
 *     ..X
 * where X stands for a mine block and . stands for a normal block. After executing this function, your game map
 * would be initialized, with all the blocks unvisited.
 */
void InitMap() {
  std::cin >> rows >> columns;

  // Initialize all arrays
  total_mines = 0;
  visited_count = 0;
  marked_mine_count = 0;
  game_state = 0;

  // Read the map
  for (int i = 0; i < rows; i++) {
    std::string line;
    std::cin >> line;
    for (int j = 0; j < columns; j++) {
      if (line[j] == 'X') {
        mine_map[i][j] = true;
        total_mines++;
      } else {
        mine_map[i][j] = false;
      }
      cell_state[i][j] = 0; // unvisited
      mine_count[i][j] = 0;
    }
  }

  // Calculate mine counts for each non-mine cell
  // Directions: 8 neighbors
  int dr[] = {-1, -1, -1, 0, 0, 1, 1, 1};
  int dc[] = {-1, 0, 1, -1, 1, -1, 0, 1};

  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < columns; j++) {
      if (!mine_map[i][j]) {
        int count = 0;
        for (int d = 0; d < 8; d++) {
          int ni = i + dr[d];
          int nj = j + dc[d];
          if (ni >= 0 && ni < rows && nj >= 0 && nj < columns && mine_map[ni][nj]) {
            count++;
          }
        }
        mine_count[i][j] = count;
      }
    }
  }
}

/**
 * @brief The definition of function VisitBlock(int, int)
 *
 * @details This function is designed to visit a block in the game map. We take the 3 * 3 game map above as an example.
 * At the beginning, if you call VisitBlock(0, 0), the return value would be 0 (game continues), and the game map would
 * be
 *     1??
 *     ???
 *     ???
 * If you call VisitBlock(0, 1) after that, the return value would be -1 (game ends and the players loses) , and the
 * game map would be
 *     1X?
 *     ???
 *     ???
 * If you call VisitBlock(0, 2), VisitBlock(2, 0), VisitBlock(1, 2) instead, the return value of the last operation
 * would be 1 (game ends and the player wins), and the game map would be
 *     1@1
 *     122
 *     01@
 *
 * @param r The row coordinate (0-based) of the block to be visited.
 * @param c The column coordinate (0-based) of the block to be visited.
 *
 * @note You should edit the value of game_state in this function. Precisely, edit it to
 *    0  if the game continues after visit that block, or that block has already been visited before.
 *    1  if the game ends and the player wins.
 *    -1 if the game ends and the player loses.
 *
 * @note For invalid operation, you should not do anything.
 */
// Helper function for recursive visiting when mine_count is 0
void VisitZeroCell(int r, int c) {
  // Directions: 8 neighbors
  int dr[] = {-1, -1, -1, 0, 0, 1, 1, 1};
  int dc[] = {-1, 0, 1, -1, 1, -1, 0, 1};

  for (int d = 0; d < 8; d++) {
    int nr = r + dr[d];
    int nc = c + dc[d];
    if (nr >= 0 && nr < rows && nc >= 0 && nc < columns) {
      // Only visit if unvisited and not marked
      if (cell_state[nr][nc] == 0) {
        // Mark as visited
        cell_state[nr][nc] = 1;

        if (mine_map[nr][nc]) {
          // This shouldn't happen if the map is consistent
          // But if it does, game over
          game_state = -1;
          return;
        } else {
          visited_count++;

          // Check win condition
          int total_non_mine = rows * columns - total_mines;
          if (visited_count == total_non_mine) {
            game_state = 1; // Win
            return;
          }

          // If this cell also has 0 mines around it, recursively visit its neighbors
          if (mine_count[nr][nc] == 0) {
            VisitZeroCell(nr, nc);
            // Check if game ended during recursive call
            if (game_state != 0) {
              return;
            }
          }
        }
      }
    }
  }
}

void VisitBlock(int r, int c) {
  // Check if coordinates are valid
  if (r < 0 || r >= rows || c < 0 || c >= columns) {
    return;
  }

  // Check if game has already ended
  if (game_state != 0) {
    return;
  }

  // Check if cell is already visited or marked
  if (cell_state[r][c] != 0) {
    return;
  }

  // Mark cell as visited
  cell_state[r][c] = 1;

  if (mine_map[r][c]) {
    // Visited a mine - game over (lose)
    game_state = -1;
  } else {
    // Visited a non-mine cell
    visited_count++;

    // Check if all non-mine cells are visited
    int total_non_mine = rows * columns - total_mines;
    if (visited_count == total_non_mine) {
      game_state = 1; // Win
    }

    // If this cell has 0 mines around it, recursively visit neighbors
    if (mine_count[r][c] == 0) {
      VisitZeroCell(r, c);
    }
  }
}

/**
 * @brief The definition of function MarkMine(int, int)
 *
 * @details This function is designed to mark a mine in the game map.
 * If the block being marked is a mine, show it as "@".
 * If the block being marked isn't a mine, END THE GAME immediately. (NOTE: This is not the same rule as the real
 * game) And you don't need to
 *
 * For example, if we use the same map as before, and the current state is:
 *     1?1
 *     ???
 *     ???
 * If you call MarkMine(0, 1), you marked the right mine. Then the resulting game map is:
 *     1@1
 *     ???
 *     ???
 * If you call MarkMine(1, 0), you marked the wrong mine(There's no mine in grid (1, 0)).
 * The game_state would be -1 and game ends immediately. The game map would be:
 *     1?1
 *     X??
 *     ???
 * This is different from the Minesweeper you've played. You should beware of that.
 *
 * @param r The row coordinate (0-based) of the block to be marked.
 * @param c The column coordinate (0-based) of the block to be marked.
 *
 * @note You should edit the value of game_state in this function. Precisely, edit it to
 *    0  if the game continues after visit that block, or that block has already been visited before.
 *    1  if the game ends and the player wins.
 *    -1 if the game ends and the player loses.
 *
 * @note For invalid operation, you should not do anything.
 */
void MarkMine(int r, int c) {
  // Check if coordinates are valid
  if (r < 0 || r >= rows || c < 0 || c >= columns) {
    return;
  }

  // Check if game has already ended
  if (game_state != 0) {
    return;
  }

  // Check if cell is already visited or marked
  if (cell_state[r][c] != 0) {
    return;
  }

  // Mark the cell
  cell_state[r][c] = 2; // marked

  if (mine_map[r][c]) {
    // Correctly marked a mine
    marked_mine_count++;
  } else {
    // Marked a non-mine - game over (lose)
    game_state = -1;
  }
}

/**
 * @brief The definition of function AutoExplore(int, int)
 *
 * @details This function is designed to auto-visit adjacent blocks of a certain block.
 * See README.md for more information
 *
 * For example, if we use the same map as before, and the current map is:
 *     ?@?
 *     ?2?
 *     ??@
 * Then auto explore is available only for block (1, 1). If you call AutoExplore(1, 1), the resulting map will be:
 *     1@1
 *     122
 *     01@
 * And the game ends (and player wins).
 */
void AutoExplore(int r, int c) {
  // Check if coordinates are valid
  if (r < 0 || r >= rows || c < 0 || c >= columns) {
    return;
  }

  // Check if game has already ended
  if (game_state != 0) {
    return;
  }

  // Check if target is a visited non-mine grid
  if (cell_state[r][c] != 1 || mine_map[r][c]) {
    return; // Not a visited non-mine grid
  }

  // Directions: 8 neighbors
  int dr[] = {-1, -1, -1, 0, 0, 1, 1, 1};
  int dc[] = {-1, 0, 1, -1, 1, -1, 0, 1};

  // Count marked mines around the target
  int marked_around = 0;
  for (int d = 0; d < 8; d++) {
    int nr = r + dr[d];
    int nc = c + dc[d];
    if (nr >= 0 && nr < rows && nc >= 0 && nc < columns) {
      if (cell_state[nr][nc] == 2) { // marked
        marked_around++;
      }
    }
  }

  // Check if number of marked mines equals the mine count
  if (marked_around == mine_count[r][c]) {
    // Visit all non-mine grids among the 8 surrounding grids
    for (int d = 0; d < 8; d++) {
      int nr = r + dr[d];
      int nc = c + dc[d];
      if (nr >= 0 && nr < rows && nc >= 0 && nc < columns) {
        // Only visit if unvisited and not marked
        if (cell_state[nr][nc] == 0) {
          // Call VisitBlock on this neighbor
          // We need to simulate what VisitBlock would do
          if (mine_map[nr][nc]) {
            // This is a mine - game over
            cell_state[nr][nc] = 1; // Mark as visited (will show X)
            game_state = -1;
            return; // Game ends immediately
          } else {
            // This is a non-mine - visit it
            VisitBlock(nr, nc);
            // Note: VisitBlock will handle recursive visiting if mine_count is 0
            // and will check win condition
            // Check if game ended
            if (game_state != 0) {
              return;
            }
          }
        }
      }
    }
  }
}

/**
 * @brief The definition of function ExitGame()
 *
 * @details This function is designed to exit the game.
 * It outputs a line according to the result, and a line of two integers, visit_count and marked_mine_count,
 * representing the number of blocks visited and the number of marked mines taken respectively.
 *
 * @note If the player wins, we consider that ALL mines are correctly marked.
 */
void ExitGame() {
  if (game_state == 1) {
    std::cout << "YOU WIN!" << std::endl;
    // If victory: marked_mine_count should be total number of mines
    std::cout << visited_count << " " << total_mines << std::endl;
  } else if (game_state == -1) {
    std::cout << "GAME OVER!" << std::endl;
    // If failure: number of correctly marked mines
    std::cout << visited_count << " " << marked_mine_count << std::endl;
  }
  exit(0);  // Exit the game immediately
}

/**
 * @brief The definition of function PrintMap()
 *
 * @details This function is designed to print the game map to stdout. We take the 3 * 3 game map above as an example.
 * At the beginning, if you call PrintMap(), the stdout would be
 *    ???
 *    ???
 *    ???
 * If you call VisitBlock(2, 0) and PrintMap() after that, the stdout would be
 *    ???
 *    12?
 *    01?
 * If you call VisitBlock(0, 1) and PrintMap() after that, the stdout would be
 *    ?X?
 *    12?
 *    01?
 * If the player visits all blocks without mine and call PrintMap() after that, the stdout would be
 *    1@1
 *    122
 *    01@
 * (You may find the global variable game_state useful when implementing this function.)
 *
 * @note Use std::cout to print the game map, especially when you want to try the advanced task!!!
 */
void PrintMap() {
  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < columns; j++) {
      if (game_state == 1) {
        // Victory: all mines show as '@' regardless of marked status
        if (mine_map[i][j]) {
          std::cout << '@';
        } else {
          // Non-mine cells show their number
          std::cout << mine_count[i][j];
        }
      } else {
        // Normal game state
        if (cell_state[i][j] == 0) {
          // Unvisited
          std::cout << '?';
        } else if (cell_state[i][j] == 1) {
          // Visited
          if (mine_map[i][j]) {
            std::cout << 'X';
          } else {
            std::cout << mine_count[i][j];
          }
        } else if (cell_state[i][j] == 2) {
          // Marked
          if (mine_map[i][j]) {
            std::cout << '@';
          } else {
            std::cout << 'X'; // Marked non-mine shows X
          }
        }
      }
    }
    std::cout << std::endl;
  }
}

#endif
