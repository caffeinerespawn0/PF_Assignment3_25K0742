#include <stdio.h>
#include <stdlib.h>
int currentYear=1;

int calculateRepayment(int loan,float interestRate,int year,int amount){
if (year <=0 || loan<=0){
return 0;
}
float interest=0.05*loan; //interest is 5% per year
int remLoan=(loan+interest)-amount;
printf("\nYear %d: Remaining loan=%d",currentYear,remLoan);
currentYear++;
return amount+calculateRepayment



(remLoan, interestRate, year-1,amount);
}

int main()
{
    int loan=100000;
    float interestRate=0.05;
    int year=3;
    int amount=20000;
    int totalRep=calculateRepayment(loan, interestRate, year,amount);
    printf("\ntotal repayment of years %d is: %d",year,totalRep);

    return 0;
}
