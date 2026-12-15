#include<stdio.h>

int main(){
  int need[20][20], max[20][20], allocated[20][20];
  int available[20] = {0};
  int finish[20] = {0};
  int total[20];
  int process,res;
  int cntprocess,cntres;
  int flag, execflag, executed;
  
  printf("\nEnter number of processes: \n");
  scanf("%d", &process);
  
  printf("\nEnter number of resources: \n");
  scanf("%d", &res);
  
  printf("\nEnter total available instances of each resource: \n");
  for(cntres = 0; cntres<res; cntres++){
    printf("\nResource #%d: \n", cntres);
    scanf("%d", &total[cntres]);
  }
  
  printf("\nEnter max required resources for every process: \n");
  for(cntprocess=0;cntprocess<process;cntprocess++){
    printf("\nProcess P%d: \n", cntprocess);
    for(cntres=0;cntres<res;cntres++){
      printf("\nResource #%d: \n",cntres);
      scanf("%d", &max[cntprocess][cntres]);
    }
  }
  
  printf("\nEnter resources allocated for each process: \n");
  for(cntprocess=0;cntprocess<process;cntprocess++){
    printf("\nProcess P%d: \n", cntprocess);
    for(cntres=0;cntres<res;cntres++){
      printf("\nResource #%d: \n", cntres);
      scanf("%d", &allocated[cntprocess][cntres]);
    }
  }
  
  /*Calculating available instances of each resource*/
  for(cntres=0;cntres<res;cntres++){
    available[cntres] = total[cntres];
    for(cntprocess=0;cntprocess<process;cntprocess++){
      available[cntres] -= allocated[cntprocess][cntres];
    }
  }
  
  printf("\nAvailable resources:\n");
  for(cntres=0;cntres<res;cntres++){
    printf("\nResource #%d: ", cntres);
    printf("%d", available[cntres]);
  }
  
  /*Calculating need matrix*/
  for(cntprocess=0;cntprocess<process;cntprocess++){
    for(cntres=0;cntres<res;cntres++){
      need[cntprocess][cntres] = max[cntprocess][cntres] - allocated[cntprocess][cntres];
    }
  }
  
  printf("\nNeed Matrix:\n");
  for(cntprocess=0;cntprocess<process;cntprocess++){
    printf("P%d: ", cntprocess);
    for(cntres=0;cntres<res;cntres++){
      printf("%d",need[cntprocess][cntres]);
    }
    printf("\n");
  }
  
  /*Check for safe sequence*/
  executed = 0;
  
  printf("\nProcess Execution Sequence: \n");
  
  do{
    execflag = 0;
    
    for(cntprocess=0;cntprocess<process;cntprocess++){
      if(finish[cntprocess]!=0){
        continue;
      }
      
      flag = 0;
      
      for(cntres=0;cntres<res;cntres++){
        if(need[cntprocess][cntres] > available[cntres]){
          flag = 1;
          break;
        }
      }
      
      if(flag==0){
        printf("\nProcess P%d\n",cntprocess);
        
        finish[cntprocess]=1;
        
        for(cntres=0;cntres<res;cntres++){
          available[cntres] += allocated[cntprocess][cntres];
        }
        
        execflag=1;
        executed++;
      }
    }
  }while(executed<process && execflag == 1);
  
  if(executed == process){
    printf("\nSystem is in safe state\n");
  }
  else{
    printf("\nSystem is in unsafe state\n");
  }
  return 0;
}
