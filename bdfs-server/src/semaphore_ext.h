#ifndef _SEMAPHORE_EXT_H_
#define _SEMAPHORE_EXT_H_

#include <pthread.h>

typedef struct Semaphore {
   pthread_mutex_t mutex;
} Semaphore;

extern void Semaphore_Lock(Semaphore *sema);
extern void Semaphore_Unlock(Semaphore *sema);
extern void Semaphore_Init(char *name, Semaphore *sema, int32 value, int rank);

#endif
