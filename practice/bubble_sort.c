#include <stdio.h>
int main() {
  int a[50], key, i, j, n, temp;
  printf("\n enter the size of the array");
  scanf("%d", &n);
  for (i = 0; i < n; i++) {
    printf("\nenter %d value of the array", i);
    scanf("%d", &a[i]);
  }
  for (i = 0; i < n; i++) {
    for (j = i + 1; j < n - 1; j++) {
      if (a[i] < a[j]) {
        temp = a[i];
        a[i] = a[j];
        a[j] = temp;
      }
    }
  }
  for (i = 0; i < n; i++)
    printf("\n%d", a[i]);
}
