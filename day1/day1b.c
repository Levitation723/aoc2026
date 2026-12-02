#include <stdio.h>
#include <stdbool.h>

enum {
  MAXELM = 1000,
};

struct Data {
  int number[MAXELM];
  int times[MAXELM];
};

bool save (int num, struct Data* data) {
  bool found = false;
  int i = 0;
  for (i = 0; i < MAXELM && data -> number[i] != 0; ++i) {
    if (data -> number[i] == num) {
      ++(data -> times[i]);
      found = true;
    }
  }
  if (!found) {
    data -> number[i] = num;
    ++(data -> times[i]);
  }
  return !found;
}

int main () {
  int num;
  int nelems = 0;
  struct Data data = {0};
  
  printf("Reading input...\n");

  scanf(" %d", &num);
  do {
    bool added = save(num, &data);
    if (added) {
      ++nelems;
    }
    scanf(" %d", &num);
  } while (num != -1);

  int first = 0;
  int ifirst = -1;
  int second = 0;
  int isecond = -1;
  int third = 0;
  int ithird = -1;

  printf("Searching...\n");

  for (int j = 0; j < nelems; ++j) {
    int x = data.times[j];
    if (ifirst == -1 || x < data.times[ifirst]) {
      third = second;
      ithird = isecond;
      second = first;
      isecond = ifirst;
      first = data.number[j];
      ifirst = j;
    } else if (isecond == -1 || x < data.times[isecond]) {
      third = second;
      ithird = isecond;
      second = data.number[j];
      isecond = j;
    } else if (ithird == -1 || x < data.times[ithird]) {
      third = data.number[j];
      ithird = j;
    }
  }
  long long result = (long long)first * second * third;
  printf("The three least common elements are: %d %d %d\n%lld\n", first, second, third, result);
}
