//SMART TRAVEL PLANNER (Component 2 of Phase 1)
#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

// Global Constants
const int MAX_TRAVELLERS = 10;
const int MAX_DAYS = 30;

// Function prototypes
int displayMenu();
int getDestination();
void getTripDetails(int& travellers, int& duration);
void getBudget(int& budget);
int selectActivities(bool& sightseeing, bool& hiking, bool& boating, bool& museum, bool& adventure);
int calculateAccommodation(int destination, int duration, int travellers);
int calculateTransport(int destination, int travellers);
int calculateFood(int destination, int travellers, int duration);
int calculateActivities(int travellers, int activityRatePerPerson);
int calculateTotalCost(int accommodationCost, int transportCost, int foodCost, int activitiesCost);
void displayTripSummary(int destination, int travellers, int duration, int budget, bool sightseeing, bool hiking, bool boating, bool museum, bool adventure, int accommodationCost, int transportCost, int foodCost, int activitiesCost, int totalCost);

// Main function
int main()
{
	int menuChoice = 0;

	do
	{
		// Call funtion displayMenu
		menuChoice = displayMenu();

		if (menuChoice == 1)
		{
			// Call function getDestination
			int destination = getDestination();
			int travellers = 0;
			int duration = 0;
			int budget = 0;

			// Call function getTripDetails
			getTripDetails(travellers, duration);

			// Call function selectActivities
			bool sightseeing = false;
			bool hiking = false;
			bool boating = false;
			bool museum = false;
			bool adventure = false;
			int activityRate = selectActivities(sightseeing, hiking, boating, museum, adventure);

			// Call function getBudget
			getBudget(budget);

			// Call functions to calculate individual costs
			int accommodationCost = calculateAccommodation(destination, duration, travellers);
			int transportCost = calculateTransport(destination, travellers);
			int foodCost = calculateFood(destination, travellers, duration);
			int activitiesCost = calculateActivities(travellers, activityRate);

			// Call function calculateTotalCost
			int totalCost = calculateTotalCost(accommodationCost, transportCost, foodCost, activitiesCost);

			// Call function displayTripSummary
			displayTripSummary(destination, travellers, duration, budget, sightseeing, hiking, boating, museum, adventure, accommodationCost, transportCost, foodCost, activitiesCost, totalCost);
		}
		else if (menuChoice == 2)
		{
			cout << "\nAvailable Destinations:" << endl;
			cout << "1. Murree (Accommodation: 9000/night, Transport: 4000/person, Food: 3000/day)" << endl;
			cout << "2. Hunza  (Accommodation: 12000/night, Transport: 15000/person, Food: 3000/day)" << endl;
			cout << "3. Swat   (Accommodation: 8000/night, Transport: 6000/person, Food: 2000/day)" << endl;
			cout << "4. Naran  (Accommodation: 10000/night, Transport: 8000/person, Food: 2500/day)" << endl;
		}
		else if (menuChoice == 3)
		{
			cout << "Thank you for using the Smart Travel Planner. Goodbye!" << endl;
		}
		else
		{
			cout << "Invalid choice. Please try again." << endl;
		}

	} while (menuChoice != 3);

	return 0;
}

// Display Main Menu
int displayMenu()
{
	int choice = 0;
	cout << "\n======SMART TRAVEL PLANNER======" << endl;
	cout << "1. Plan a new trip" << endl;
	cout << "2. View available destinations" << endl;
	cout << "3. Exit" << endl;
	cout << "Enter your choice (1 to 3): ";
	cin >> choice;
	return choice;
}

// Get Destination
int getDestination()
{
	int choice = 0;
	while (choice < 1 || choice > 4)
	{
		cout << "\nSelect Destination:" << endl;
		cout << "1. Murree (Accommodation: 9000/night, Transport: 4000/person, Food: 3000/day)" << endl;
		cout << "2. Hunza  (Accomoodation: 12000/night, Transport: 15000/person, Food: 3000/day)" << endl;
		cout << "3. Swat   (Accommodation: 8000/night, Transport: 6000/person, Food: 2000/day)" << endl;
		cout << "4. Naran  (Accommodation: 10000/night, Transport: 8000/person, Food: 2500/day)" << endl;
		cout << "Enter choice (1-4): ";
		cin >> choice;

		if (choice < 1 || choice > 4)
		{
			cout << "Invalid choice. Please enter a number from 1 to 4." << endl;
		}
	}
	return choice;
}

// Get Trip Details (Travellers, Duration)
void getTripDetails(int& travellers, int& duration)
{
	travellers = 0;
	while (travellers < 1 || travellers > MAX_TRAVELLERS)
	{
		cout << "Enter number of travellers (1-10): ";
		cin >> travellers;
		if (travellers < 1 || travellers > MAX_TRAVELLERS)
			cout << "Please enter between 1 and 10." << endl;
	}

	duration = 0;
	while (duration < 1 || duration > MAX_DAYS)
	{
		cout << "Enter trip duration in days (1-30): ";
		cin >> duration;
		if (duration < 1 || duration > MAX_DAYS)
			cout << "Please enter between 1 and 30." << endl;
	}
}

// Get Budget
void getBudget(int& budget)
{
	budget = 0;
	while (budget <= 0)
	{
		cout << "Enter your budget in PKR: ";
		cin >> budget;
		if (budget <= 0)
			cout << "Budget must be greater than 0." << endl;
	}
}

// Select Multiple Activities 
int selectActivities(bool& sightseeing, bool& hiking, bool& boating, bool& museum, bool& adventure)
{
	int choice = 0;
	int totalActivityRate = 0;

	sightseeing = false;
	hiking = false;
	boating = false;
	museum = false;
	adventure = false;

	do
	{
		cout << "\nSelect Activities (Price per person):" << endl;
		cout << "1. Sightseeing (PKR 600)" << endl;
		cout << "2. Hiking (PKR 1200)" << endl;
		cout << "3. Boating (PKR 1100)" << endl;
		cout << "4. Museum (PKR 350)" << endl;
		cout << "5. Adventure (PKR 1800)" << endl;
		cout << "Enter choice (0 to finish): ";
		cin >> choice;

		if (choice == 1)
		{
			if (sightseeing)
			{
				cout << "Sightseeing is already added!" << endl;
			}
			else
			{
				sightseeing = true;
				totalActivityRate += 600;
				cout << "Sightseeing added!" << endl;
			}
		}
		else if (choice == 2)
		{
			if (hiking)
			{
				cout << "Hiking is already added!" << endl;
			}
			else
			{
				hiking = true;
				totalActivityRate += 1200;
				cout << "Hiking added!" << endl;
			}
		}
		else if (choice == 3)
		{
			if (boating)
			{
				cout << "Boating is already added!" << endl;
			}
			else
			{
				boating = true;
				totalActivityRate += 1100;
				cout << "Boating added!" << endl;
			}
		}
		else if (choice == 4)
		{
			if (museum)
			{
				cout << "Museum is already added!" << endl;
			}
			else
			{
				museum = true;
				totalActivityRate += 350;
				cout << "Museum added!" << endl;
			}
		}
		else if (choice == 5)
		{
			if (adventure)
			{
				cout << "Adventure is already added!" << endl;
			}
			else
			{
				adventure = true;
				totalActivityRate += 1800;
				cout << "Adventure added!" << endl;
			}
		}
		else if (choice != 0)
		{
			cout << "Invalid choice. Try again." << endl;
		}

	} while (choice != 0);

	return totalActivityRate;
}

// Calculate Accommodation Cost
int calculateAccommodation(int destination, int duration, int travellers)
{
	int accommodationRate = 0;
	if (destination == 1) accommodationRate = 9000;
	else if (destination == 2) accommodationRate = 12000;
	else if (destination == 3) accommodationRate = 8000;
	else if (destination == 4) accommodationRate = 10000;

	int rooms = (travellers + 1) / 2;
	int nights = duration - 1;

	return rooms * nights * accommodationRate;
}

// Calculate Transport Cost
int calculateTransport(int destination, int travellers)
{
	int transportPerPerson = 0;
	if (destination == 1) transportPerPerson = 4000;
	else if (destination == 2) transportPerPerson = 15000;
	else if (destination == 3) transportPerPerson = 6000;
	else if (destination == 4) transportPerPerson = 8000;

	return transportPerPerson * travellers;
}

// Calculate Food Cost
int calculateFood(int destination, int travellers, int duration)
{
	int dailyFood = 0;
	if (destination == 1) dailyFood = 3000;
	else if (destination == 2) dailyFood = 3000;
	else if (destination == 3) dailyFood = 2000;
	else if (destination == 4) dailyFood = 2500;

	return travellers * duration * dailyFood;
}

// Calculate Activities Cost
int calculateActivities(int travellers, int activityRatePerPerson)
{
	return travellers * activityRatePerPerson;
}

// Calculate Total Cost
int calculateTotalCost(int accommodationCost, int transportCost, int foodCost, int activitiesCost)
{
	return accommodationCost + transportCost + foodCost + activitiesCost;
}

// Display Trip Summary
void displayTripSummary(int destination, int travellers, int duration, int budget, bool sightseeing, bool hiking, bool boating, bool museum, bool adventure, int accommodationCost, int transportCost, int foodCost, int activitiesCost, int totalCost)
{
	cout << "\n" << endl;
	cout << "=======TRIP SUMMARY=======" << endl;
	cout << "\n" << endl;

	cout << "Destination: ";
	if (destination == 1) cout << "Murree" << endl;
	else if (destination == 2) cout << "Hunza" << endl;
	else if (destination == 3) cout << "Swat" << endl;
	else if (destination == 4) cout << "Naran" << endl;

	cout << "Number of Travellers: " << travellers << endl;
	cout << "Duration: " << duration << " days" << endl;

	cout << "Selected Activities: ";
	if (!sightseeing && !hiking && !boating && !museum && !adventure)
	{
		cout << "None";
	}
	else
	{
		bool first = true;
		if (sightseeing)
		{
			cout << "Sightseeing";
			first = false;
		}
		if (hiking)
		{
			if (!first) cout << ", ";
			cout << "Hiking";
			first = false;
		}
		if (boating)
		{
			if (!first) cout << ", ";
			cout << "Boating";
			first = false;
		}
		if (museum)
		{
			if (!first) cout << ", ";
			cout << "Museum";
			first = false;
		}
		if (adventure)
		{
			if (!first) cout << ", ";
			cout << "Adventure";
			first = false;
		}
	}
	cout << "======Cost Breakdown======" << endl;
	cout << "Accommodation: PKR " << accommodationCost << endl;
	cout << "Transport: PKR " << transportCost << endl;
	cout << "Food: PKR " << foodCost << endl;
	cout << "Activities: PKR " << activitiesCost << endl;
	cout << "\n==========" << endl;
	cout << "Total Estimated Cost: PKR " << totalCost << endl;
	cout << "Budget: PKR " << budget << endl;
	cout << "\n===========" << endl;

	if (totalCost <= budget)
	{
		cout << "WITHIN BUDGET - remaining PKR " << budget - totalCost << endl;
	}
	else
	{
		cout << "OVER BUDGET - exceeded by PKR " << totalCost - budget << endl;
	}
}