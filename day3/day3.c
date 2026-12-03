#include <stdio.h>
#include <string.h>

enum {
  MAXROW = 150,
  MAXCOL = 150,    // Change scanf string limit in line 11
};

int read_grid (int maxrow, int maxcol, char grid[maxrow][maxcol]) {
  int i = 0;
  while (i < maxrow && scanf("%149s", grid[i]) == 1) {++i;}
  return i;
}

int count_squares (int maxrow, int maxcol, const char grid[maxrow][maxcol], int nrow, int ncol) {
  int count = 0;
  for (int row = 0; row < nrow - 1; ++row) {    // For each row except the last
    for (int elm = 0; elm < ncol - 1; ++elm) {    // For each element except the last column
      if (grid[row][elm] == '#') {    // If the element is a valid top left corner #
        for (int span = 1; (elm + span) < ncol && row + span < nrow; ++span) {   // For each horizontal element that is within reach (start at 1 so that 1x1 squares dont count)
          if (grid[row][elm+span] == '#' && grid[row+span][elm] == '#' && grid[row+span][elm+span] == '#') {    // Check in order if the other corners exist #
            ++count;
          }
        }
      }
    }
  }
  return count;
}

int main () {
  char grid[MAXROW][MAXCOL];
  printf("reading grid...\n");
  int nrow = read_grid(MAXROW, MAXCOL, grid);
  int ncol = 0;
  if (nrow != 0) {
    ncol = strlen(grid[0]);
  }
  printf("Rows: %d, Columns: %d\n", nrow, ncol);
  printf("Counting...\n");
  int squares = count_squares(MAXROW, MAXCOL, grid, nrow, ncol);
  printf("The number of squares found was: %d\n", squares);
}
