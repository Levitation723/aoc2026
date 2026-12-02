#include <stdio.h>
#include <string.h>

enum {
  MAXIN = 1000,
  MAXLAYOUT = 8,
};

struct Data {
  int nelems;
  char instruction[MAXIN];
};

const char LAYOUT[MAXLAYOUT] = "roygbv";

void readlist (struct Data* data) {
  char c;
  int i = 0;
  scanf("%c", &c);
  do {
    data -> instruction[i] = c;
    ++data -> nelems;
    ++i;
    scanf("%c", &c);
  } while (c != 'x'); 
}

void mod_increase (int* n, int mod) {
  ++*n;
  *n %= mod;
}

int step (const char goal, int* pos) {
  int step = 0;
  int len = strlen(LAYOUT);
  mod_increase(pos, len);
  ++step;
  while (LAYOUT[*pos] != goal) {
    mod_increase(pos, len);
    ++step;
  }
  return step;
}

long long countsteps (struct Data* data) {
  long long steps = 0;
  int pos = 0;
  for (int i = 0; i < data -> nelems && data -> instruction[i] != 'x'; ++i) {
    steps += step(data -> instruction[i], &pos);
  }
  return steps;
}

void count_instructions (const struct Data* data, int nelems, int count[nelems]) {
  int len = strlen(LAYOUT);
  for (int i = 0; i < len; ++i) {
    for (int j = 0; j < data -> nelems && data -> instruction[j] != 'x'; ++j) {
      if (data -> instruction[j] == LAYOUT[i]) {
        ++count[i];
      }
    }
  }
}

void rearrange (struct Data* data) {
  int len = strlen(LAYOUT);
  int count[MAXLAYOUT] = {0};
  count_instructions(data, MAXLAYOUT, count);

  int pos;

  for (pos = 0; pos < count[0]; ++pos) {    // Adding all the r elements first (index [0])
    data -> instruction[pos] = LAYOUT[0];
  }

  for (int elm = len - 1; elm > 0; --elm) {
    for (int i = pos; i < pos + count[elm]; ++i) {
      data -> instruction[i] = LAYOUT[elm];
    }
    pos += count[elm];
  }
}

int main () {
  struct Data data;
  data.nelems = 0;
  printf("Reading instructions...\n");
  readlist(&data);
  printf("Counting steps...\n");
  long long steps = countsteps(&data);
  printf("The number of steps taken was: %lld\n", steps);
  printf("Rearranging...\n");
  rearrange(&data);
  printf("Counting steps...\n");
  steps = countsteps(&data);
  printf("The extended number of steps taken was: %lld\n", steps);
}
