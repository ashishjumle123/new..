#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<sys/types.h>
#include<sys/wait.h>

void bubble_asc(int a[50], int n){
  int i,j,temp;
  for(i=0; i<n-1; i++){
    for(j=0; j<n-1-i; j++){
      if(a[j] > a[j+1]){
        temp = a[j];
        a[j] = a[j+1];
        a[j+1] = temp;
      }
    }
  }
}

void bubble_dsc(int a[50], int n){
  int i,j,temp;
  for(i=0; i<n-1; i++){
    for(j=0; j<n-1-i; j++){
      if(a[j] < a[j+1]){
        temp = a[j];
        a[j] = a[j+1];
        a[j+1] = temp;
      }
    }
  }
}

int main(){
  int a[50],n,pid,i,j;
  
  printf("Enter number of elements: ");
  scanf("%d", &n);
  
  printf("Enter the list of numbers: ");
  for(j=0;j<n;j++){
    scanf("%d", &a[j]);
  }
  
  pid = fork();
  
  if(pid==0){
    /* Orphan Process */
    sleep(5);
    printf("\nThis is an orphan process\n");
    printf("\nNew Parent ID: %d\n",getppid());
    
    printf("\nI'm child process. My ID is %d\n", getpid());
    printf("\nMy parent's ID is %d\n", getppid());
    
    bubble_asc(a,n);
    
    printf("\nNumbers Sorted in Ascending Order:\n");
    for(j=0;j<n;j++){
      printf("\n%d",a[j]);
    }
  }
  else{
    /* Zombie Process
    sleep(5);
    printf("\nChecking for Zombie Process\n");
    system("ps -el | grep Z");
    */
    
    /*i = wait(0);*/
    
    printf("\nI'm parent process. My ID is %d\n", getpid());
    printf("\nID of the terminated child process: %d\n", i);
    printf("\nID of the parent's parent process: %d\n", getppid());
    
    bubble_dsc(a,n);
    
    printf("\nNumbers sorted in descending order:\n");
    for(j=0;j<n;j++){
      printf("\n%d",a[j]);
    }
  }
  return 0;
}
