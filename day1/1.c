#include <stdio.h>

int part1(char *s) {
  FILE *fp = fopen(s, "r");

  // add some error handling to make sure file is open
  if (fp == NULL) {
    fprintf(stderr, "error: could not open file '%s'.\n", s);
    return 1;
  }

  char dir;
  int dist;
  int pos = 50;
  int counter = 0;

  // main loop
  while (fscanf(fp, " %c%d", &dir, &dist) != EOF) {
    if (dir == 'L')
      pos -= dist;
    else if (dir == 'R')
      pos += dist;
    else
      return -1;

    while (pos < 0)
      pos += 100;
    while (pos > 99)
      pos -= 100;

    if (pos == 0)
      counter++;
    // printf("%c%d\t%d\t%d\n", dir, dist, pos, counter);
  }

  // close file
  fclose(fp);
  return counter;
}

int part2(char *s) {
  FILE *fp = fopen(s, "r");

  // add some error handling to make sure file is open
  if (fp == NULL) {
    fprintf(stderr, "error: could not open file '%s'.\n", s);
    return 1;
  }

  char dir;
  int dist;
  int pos = 50;
  int counter = 0;
  // main loop
  while (fscanf(fp, " %c%d", &dir, &dist) != EOF) {
    if (dir == 'L') {
      while (dist >= 100) {
        dist -= 100;
        counter++;
      }
      if (dist < pos) {
        pos -= dist;
      } else if (dist > pos) {
        if (pos != 0)
          counter++;
        pos = pos - dist + 100;
      } else if (dist == pos) {
        pos -= dist;
        counter++;
      }
    } else if (dir == 'R') {
      while (dist >= 100) {
        dist -= 100;
        counter++;
      }
      if (dist + pos > 100) {
        pos = pos + dist - 100;
        counter++;
      } else if (dist + pos == 100) {
        pos = 0;
        counter++;
      } else if (dist + pos < 100) {
        pos += dist;
      }
    }
    printf("The dial is rotated %c%d to point at %d; points to 0 %d\n", dir,
           dist, pos, counter);
  }

  // close file
  fclose(fp);
  return counter;
}

int main(void) {
  int answerPt1Test = part1("test.txt");
  int answerPt2Test = part2("test.txt");
  int answerPt1Input = part1("input.txt");
  int answerPt2Input = part2("input.txt");
  printf("test1: %d\n", answerPt1Test);
  printf("test2: %d\n", answerPt2Test);
  printf("pt1: %d\n", answerPt1Input);
  printf("pt2: %d\n", answerPt2Input);
}
