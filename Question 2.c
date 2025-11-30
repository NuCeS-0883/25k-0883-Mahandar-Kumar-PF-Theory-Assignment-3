#include<stdio.h>
void calculateFuel(int fuel, int consumption, int recharge, int solarBonus, int planet, int totalPlanets){
    if(fuel<=0 || planet > totalPlanets){
        if(fuel <= 0 && planet <= totalPlanets) printf("Spacecraft will not complete its journey\n");
         return;
    }
    int bonus=0;
    if(planet%4==0) bonus = solarBonus;
    int remaining = fuel-consumption+recharge+bonus;
    if(remaining < 0) remaining = 0;
    printf("Planet %d: Fuel Remaining = %d\n", planet, remaining);
    if(remaining > 0 && planet== totalPlanets)
    printf("Spacecraft will complete its journey\n");
    calculateFuel(remaining,consumption, recharge, solarBonus, planet+1, totalPlanets);
}
int main(){
    int fuel,consumption,recharge,solarBonus,    planet,totalPlanets;
      printf("Enter total fuel quantity: ");
    scanf("%d", &fuel);
       printf("Enter consumption quantity: ");
    scanf("%d", &consumption);
       printf("Enter Regenerated amount: ");
    scanf("%d", &recharge);
       printf("Enter Solar bonus: ");
    scanf("%d", &solarBonus);
     printf("Enter total number of planets: ");
       scanf("%d", &totalPlanets);
        printf("Enter starting planet: ");
    scanf("%d", &planet);
    if(planet<1 || planet > totalPlanets){ 
	printf("Invalid planet number.\n");
    return 0;
    }
    calculateFuel(fuel, consumption, recharge, solarBonus, planet, totalPlanets);
    return 0;
}
