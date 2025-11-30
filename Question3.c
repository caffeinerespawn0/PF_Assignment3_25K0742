#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct{
    int ID;
    char name[50];
    char designation[50];
    int salary;
}employee;
void displayEmployee(employee e[],int n){
    int i;
   printf("\n%-5s %-20s %-20s %-10s\n", "ID", "Name", "Designation", "Salary");
    {
       printf("%-5d %-20s %-20s %-10d\n",e[i].ID,e[i].name,e[i].designation,e[i].salary); 
    }
    
}
int highestSalary(employee e[],int n){
    int i;
    int index=0;
   int highest=e[0].salary;
  for(i=1;i<n;i++){
      if(e[i].salary>highest)
      {
          highest=e[i].salary;
      }
  }
  return index;
}
void searchEmployee(employee e[],int n)
{
    int choice,id,i;
    char search_name[20];
    printf("\n1.search by id 2.search by name\n");
    printf("\nenter choice\n");
    scanf("\n%d",&choice);
    switch(choice)
    {
        case 1:// search by id
        printf("\nenter id to search\n");
        scanf("%d", &id);
        for(i=0;i<n;i++)
        {
        if(id==e[i].ID)
        {
            printf("\n%d\t%s\t%s\t%d\n",e[i].ID,e[i].name,e[i].designation,e[i].salary);
        }
    }
    break;
    case 2://search by name
    printf("\nenter name to search\n");
    scanf(" %[^\n]",search_name);
    for(i=0;i<n;i++)
    {
        if(strcmp(search_name,e[i].name)==0)
        {
           printf("\n%d\t%s\t%s\t%d\n",e[i].ID,e[i].name,e[i].designation,e[i].salary);
        }
    }
    break;
    default:
    printf("invalid choice\n");
}}
void addBonus(employee e[],int n)
{
int i;
for(i=0;i<n;i++)
{
    if(e[i].salary<50000)//10% bonus applied if salary is less than 50000
    {
        e[i].salary=e[i].salary+(.1*e[i].salary);
    }
}}
int main()
{
    int n,i,highest=0;
    printf("enter number of employee\n");
    scanf("%d",&n);
    employee e[n];
    for(i=0;i<n;i++)
    {
        printf("\nenter employee %d ID:",i+1);
        scanf("%d",&e[i].ID);
        printf("enter employee %d name:",i+1);
        scanf(" %[^\n]",e[i].name);
         printf("enter employee %d designation:",i+1);
        scanf(" %[^\n]",e[i].designation);
         printf("enter employee %d salary:",i+1);
        scanf("%d",&e[i].salary);
        
    }
     displayEmployee(e,n);
   int index= highestSalary(e,n);
     printf("\nhighest salary is: %d\n",e[index].salary);
     printf("\nEmployee with highest salary:\nID: %d\nName: %s\nDesignation: %s\n",
       e[index].ID, e[index].name, e[index].designation);
     searchEmployee(e, n);
     addBonus(e,n);
     printf("\n---Salary after adding bonus---\n");
      displayEmployee(e,n);
    return 0;
}
