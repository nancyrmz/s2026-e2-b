#include "scheduler.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static thread_t *queue[MAX_THREADS];
static int thread_count = 0;

thread_t *schedule_add(int tid, const char *name) {
  if (thread_count >= MAX_THREADS) {
    return NULL; // Queue full
  }
  // Check if tid already exists
  if (schedule_find(tid) != NULL) {
    return NULL;
  }

  thread_t *t = calloc(1, sizeof(thread_t));
  if (!t)
    return NULL;

  t->tid = tid;
  strncpy(t->name, name, NAME_LEN - 1);

  queue[thread_count] = t;
  thread_count++;

  return t;
}

thread_t *schedule_find(int tid) {
  for (int i = 0; i < thread_count; i++) {
    if (queue[i] && queue[i]->tid == tid) {
      return queue[i];
    }
  }
  return NULL;
}

thread_t *schedule_remove(int tid) {
  for (int i = 0; i < thread_count; i++) {
    if (queue[i] && queue[i]->tid == tid) {
      thread_t *t = queue[i];
      // Shift remaining elements left
      for (int j = i; j < thread_count - 1; j++) {
        queue[j] = queue[j + 1];
      }
      queue[thread_count - 1] = NULL;
      return t;
    }
  }
  return NULL;
}

int schedule_size(void) { return thread_count; }

void schedule_print(void) {
  printf("--- Thread Ready Queue ---\n");
  if (thread_count == 0) {
    printf("Empty Queue\n");
  } else {
    for (int i = 0; i < thread_count; i++) {
      printf("[%d] TID: %d, Name: %s\n", i, queue[i]->tid, queue[i]->name);
    }
  }
  printf("--------------------------\n");
}

void schedule_free_all(void) {
  for (int i = 0; i < thread_count; i++) {
    free(queue[i]);
    queue[i] = NULL;
  }
  thread_count = 0;
}
