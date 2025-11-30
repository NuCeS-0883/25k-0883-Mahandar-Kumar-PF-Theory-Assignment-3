#include<stdio.h>
float calculateRepayment( float loan,float interestRate, int year){
	if(loan <= 0 || year == 0) {
		printf("loan is fully paid\n");
		return 0;
	} 
		loan = loan*(1 + interestRate/100);
		float instalment = loan/year;
		loan = loan-instalment;
		printf("Year = %d remaining loan = %f\n",year ,loan);
		return instalment + calculateRepayment(loan,interestRate,year-1);
	}
int main( ) {
	float loan;
	float interestRate;
	int  year;
	printf("Enter loan: ");
	scanf("%f",&loan);
	printf("Enter Interest Rate: ");
	scanf("%f",&interestRate);
	printf("Enter for how many years you want to take loan : ");
	scanf("%d",&year);
	float totalRepayment = calculateRepayment(loan,interestRate, year);
	printf("total repayment over %d years is = %.2f\n",year,totalRepayment);
	
	return 0;
}
