#ifndef SCHEDULER_H
#define SCHEDULER_H

#define MAX_THREADS 10
#define NAME_LEN 16

typedef struct Thread {
    int tid;
    char name[NAME_LEN];
} thread_t;

thread_t *schedule_add(int tid, const char *name);
thread_t *schedule_remove(int tid);
thread_t *schedule_find(int tid);
int schedule_size(void);
void schedule_print(void);
void schedule_free_all(void);

#endif
