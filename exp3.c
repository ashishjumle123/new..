#include<stdio.h>
#include<unistd.h>
#include<stdlib.h>
#include<sys/syscall.h>
#include<pthread.h>
#include<semaphore.h>

void *producer(void *args);
void *consumer(void *args);

typedef struct{
  int buff[20];
  sem_t full,empty;
}shared;

shared sh;

int item;
int in = 0;
int out = 0;
sem_t mutex;

int main(){
  pthread_t ptid1, ptid2, ctid1;
  
  sem_init(&sh.empty, 0, 20);
  sem_init(&sh.full, 0, 0);
  sem_init(&mutex, 0, 1);
  
  pthread_create(&ptid1, NULL, producer, NULL);
  pthread_create(&ptid2, NULL, producer, NULL);
  pthread_create(&ctid1, NULL, consumer, NULL);
  
  pthread_join(ptid1, NULL);
  pthread_join(ctid1, NULL);
  pthread_join(ptid2, NULL);
  
  return 0;
}

void *producer(void *args){
  int ptid;
  
  while(1){
    item = in;
    sem_wait(&sh.empty);
    sem_wait(&mutex);
    
    sh.buff[in++]=item;
    printf("\nProducer ID and Item: %ld, %d\n", syscall(SYS_gettid),item);
    
    sem_post(&mutex);
    sem_post(&sh.full);
    
    sleep(2);
  }
}

void *consumer(void *args){
  int ctid;
  
  while(1){
    while(out<=in){
      sem_wait(&sh.full);
      sem_wait(&mutex);
    
      item = sh.buff[out++];
      printf("\nConsumer Thread ID and Item: %ld, %d\n",syscall(SYS_gettid),item);
      
      sem_post(&mutex);
      sem_post(&sh.empty);
      sleep(2);
    }
  }
}
