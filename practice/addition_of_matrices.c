#include <stdio.h>
int main() {
  int a[20][20], b[20][20], i, j, n, m;
  printf("enter size of matrices");
  scanf("%d%d", &n, &m);
  for (i = 0; i < n; i++) {
    for (j = 0; j < m; j++) {
      printf("enter %d x %d valuue of the matrix A", i + 1, j + 1);
      scanf("%d", &a[i][j]);
    }
  }
  for (i = 0; i < n; i++) {
    for (j = 0; j < m; j++) {
      printf("enter %dx%d valuue of the matrix b", i + 1, j + 1);
      scanf("%d", &b[i][j]);
    }
  }
  for (i = 0; i < n; i++) {
    printf("\n");
    for (j = 0; j < m; j++) {
      printf("\t%d", a[i][j] = a[i][j] + b[i][j]);
    }
  }
}
