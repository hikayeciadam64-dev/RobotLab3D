// Worker handles are joined before the simulation data are released.
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <process.h>
static HANDLE h[20];
static unsigned __stdcall run(void *p);
#else
#include <pthread.h>
#include <stdatomic.h>
#include <stdio.h>
static pthread_t h[20];
static atomic_int done[20];
static void *run(void *p);
#endif
typedef struct {void (*fn)(int);int i;} Task;
static Task jobs[20];
#ifdef _WIN32
static unsigned __stdcall run(void *p){
 Task *t=p;t->fn(t->i);return 0;}
#else
static void *run(void *p){
 Task *t=p;t->fn(t->i);atomic_store(&done[t->i],1);return NULL;}
#endif
int launch(int i,void (*fn)(int)){
 jobs[i]=(Task){fn,i};
#ifdef _WIN32
 h[i]=(HANDLE)_beginthreadex(NULL,0,run,jobs+i,0,NULL);return h[i]!=NULL;
#else
 atomic_store(&done[i],0);return pthread_create(h+i,NULL,run,jobs+i)==0;
#endif
}
int ended(int i){
#ifdef _WIN32
 return WaitForSingleObject(h[i],0)==WAIT_OBJECT_0;
#else
 return atomic_load(&done[i]);
#endif
}
void joinJob(int i){
#ifdef _WIN32
 WaitForSingleObject(h[i],INFINITE);CloseHandle(h[i]);
#else
 pthread_join(h[i],NULL);
#endif
}
int commitFile(const char *tmp,const char *name){
#ifdef _WIN32
 return MoveFileExA(tmp,name,MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH)!=0;
#else
 return rename(tmp,name)==0;
#endif
}

#ifndef _WIN32
#include <time.h>
#endif
double monotonicSeconds(void){
#ifdef _WIN32
 LARGE_INTEGER freq,now;QueryPerformanceFrequency(&freq);QueryPerformanceCounter(&now);
 return (double)now.QuadPart/freq.QuadPart;
#else
 struct timespec now;clock_gettime(CLOCK_MONOTONIC,&now);
 return now.tv_sec+now.tv_nsec*1e-9;
#endif
}
