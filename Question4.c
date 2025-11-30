#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int ID;
    int popularity_score;
    int last_accessed;
}book;
void addBook(book b[],int *current_size,int *time, int capacity, int x,int y)
{
(*time)++;
int i,index=0;
//checks whether the book exists or not
for(i=0;i<*current_size;i++)
{
if(b[i].ID==x)
{
	//update popularity score
b[i].popularity_score=y;
b[i].last_accessed=*time;
return;
}
}
//if shelf has empty spaces then insert a new book
if(*current_size<capacity)
{
b[*current_size].ID=x;
b[*current_size].popularity_score=y;
b[*current_size].last_accessed=*time;
(*current_size)++;
return;
}
//if full then find least recently accessed book and replace it
if(*current_size>capacity)
{
int least=b[0].last_accessed;
for(i=0;i<*current_size;i++)
{
if(b[i].last_accessed<least)
{
least=b[i].last_accessed;
index=i;
}}}
b[index].ID=x;
b[index].popularity_score=y;
b[index].last_accessed=*time;
}
int accessBook(book b[], int x, int current_size, int* time)
{
(*time)++;
int i;
for(i=0;i<current_size;i++)
{
if(b[i].ID==x)
{
b[i].last_accessed=*time;
return b[i].popularity_score;
}
}
return -1;
}

int main() {
    int capacity, Q;
    printf("Enter shelf capacity: ");
    scanf("%d", &capacity);

    book b[capacity];
    int current_size = 0;
    int time = 0;
    char operation[20];
    int x,y;
    printf("Enter number of operations: ");
    scanf("%d", &Q);
    for(int i = 0; i < Q; i++) {
    printf("enter operation (ADD or ACCESS)");
    scanf("\n%s",operation);
    if(stricmp(operation,"ADD")==0)
    {
    printf("enter book id and popularity score");
    scanf("%d %d",&x,&y);
    addBook(b,&current_size,&time,capacity,x,y);
    }
    if(stricmp(operation,"ACCESS")==0)
    {
    printf("enter id");
    scanf("%d",&x);
    int res=accessBook(b,x,current_size,&time);
    printf("%d\n",res);
    }    
}
    

    return 0;
}
