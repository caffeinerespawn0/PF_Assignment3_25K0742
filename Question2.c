#include <stdio.h>
#include <stdlib.h>

int calculateFuel(int fuel, int consumption, int recharge, int solarBonus, int planet, int totalPlanets)
{ 
int remFuel;
    if (fuel <= 0) {
        printf("Planet %d: Fuel depleted. Mission failed!\n", planet);
        return 0;
    }
    if (planet > totalPlanets) {
        printf("Mission completed! Final fuel: %d\n", fuel);
        return fuel;
    }
        remFuel=(fuel-consumption)+recharge;
     if(planet%4==0)
     {
     	remFuel+=solarBonus;
	 }
    
    printf ("planet %d: Remaining fuel=%d\n",planet,remFuel);
    //recursive case
    return calculateFuel(remFuel,consumption,recharge,solarBonus,planet+1,totalPlanets);
}
int main()
{ 
   int fuel=1000,totalPlanets=8,consumption=150,recharge=50,solarBonus=100;
   int planet=1;
   calculateFuel(fuel,consumption,recharge,solarBonus,planet,totalPlanets);
    

    return 0;
}
