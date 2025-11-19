//Functions 2: Smart Farm Irrigation Control System
#include <iostream>
using namespace std;

void controlIrrigation(int* moisture, int sunlight, int hours_since_irrigation, int* water_limit);

int main()
{
	int soilMoisture = 35;		//Starting Moisture
	int sunIntensity = 75;		//Sunlight %
	int hoursPassed = 9;		//Hours since Last Watering
	int dailyWaterLimit = 100;	//Water Limit Units

	cout << "Starting Soil Moisture: " << soilMoisture << endl;
	cout << "Daily Water Limit: " << dailyWaterLimit << endl;

	controlIrrigation(&soilMoisture, sunIntensity, hoursPassed, &dailyWaterLimit);

	cout << "-------------------------------\n";
	cout << "Ending Soil Moisture: " << soilMoisture << endl; 
	cout << "Remaining Water Limit: " << dailyWaterLimit << endl;

	return 0;
}

void controlIrrigation(int* moisture, int sunlight, int hours_since_irrigation, int* water_limit)
{
	//Rule 6: Water Limit Restriction
	if (*water_limit < 20)
	{
		cout << "Water Limit too low, irrigation skipped.\n";
	}
	else
	{
		//Rule 1: Extreme Dry
		if (*moisture < 25 && sunlight > 70 && hours_since_irrigation > 8)
		{
			*moisture = *moisture + (*moisture * 0.25);
			*water_limit -= 20;
			cout << "Emergency irrigation activated!\n";
		}
		//Rule 2: Moderate Dry
		else if (*moisture > 25 && *moisture < 40 && sunlight > 50)
		{
			*moisture = *moisture + (*moisture * 0.15); 
			*water_limit -= 10;
		}
		//Rule 3: Normal
		else if (*moisture > 40 && *moisture < 60)
		{
			*moisture = *moisture + (*moisture * 0.05); 
			*water_limit -= 5;
		}
		//Rule 4: High Moisture
		else if (*moisture > 60 && sunlight < 40)
		{
			*moisture = *moisture - (*moisture * 0.10);
		}
		//Rule 5: Over-Watering Protection
		else if (*moisture > 80)
		{
			*moisture = 80;
			cout << "Warning: Over-watering prevented.\n";
		}
	}
}