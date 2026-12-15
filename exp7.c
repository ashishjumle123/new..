#include<stdio.h>
#include<unistd.h>
#include<stdlib.h>
#include<sys/types.h>
#include<wait.h>
#include<string.h>
#define size 100

int main(){
  int p1[2], p2[2];
  pipe(p1);
  pipe(p2);
  char fname[size],inbuff[size];
  int n;
  FILE *fp;
  pid_t pid;
  
  printf("\nEnter filename: \n");
  scanf("%99s", fname);
  
  pid = fork();
  
  if(pid == 0){
    close(p1[1]);
    close(p2[0]);
    
    read(p1[0],fname,size);
    close(p1[0]);
    
    printf("\nReading from Parents Process: %s\n", fname);
    
    fp = fopen(fname,"r");
    
    if(fp == NULL){
      perror("File opening failed");
      close(p2[1]);
      exit(1);
    }
    
    while(fgets(inbuff,size,fp)!=0){
      write(p2[1],inbuff,strlen(inbuff));
    }
    fclose(fp);
    close(p2[1]);
    exit(0);
  }
  
  else if(pid > 0){
    close(p1[0]);
    close(p2[1]);
    
    write(p1[1], fname, strlen(fname)+1);
    close(p1[1]);
    
    printf("\nParent process receiving file contents: \n");
    
    while((n = read(p2[0],inbuff,size))>0){
      write(STDOUT_FILENO, inbuff, n);
    }
    close(p2[0]);
    wait(NULL);
  }
  else{
    perror("fork failed");
    exit(0);
  }
  return 0;
}
