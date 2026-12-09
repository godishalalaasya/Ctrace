#include <stdio.h>
int main() {
  int a[50], n, key, i;
  printf("enter the size of the array;");
  scanf("%d", &n);
  for (i = 0; i < n; i++)
    scanf("%d", &a[i]);
  printf("enter the key value");
  scanf("%d", &key);
  for (i = 0; i < n; i++) {

    if (a[i] == key) {
      printf("\nkey element has been found at location %d", i + 1);
      break;
    }
  }
}
