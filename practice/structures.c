#include <stdio.h>

struct person {
  char name[50];
  int age;
  float salary;
};

int main() {
  struct person charan = {"charan", 15, 50000.0};

  printf("name: %s\n", charan.name);
  printf("age: %d\n", charan.age);
  printf("salary: %.2f\n", charan.salary);

  return 0;
}
