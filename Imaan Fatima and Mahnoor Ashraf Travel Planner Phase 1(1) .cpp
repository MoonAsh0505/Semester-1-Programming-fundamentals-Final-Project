//SMART TRAVEL PLANNER (Component 1 of phase 1)
#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

// Function prototypes
int displayMenu();
int getDestination();
void getTripDetails(int& travellers, int& duration, int& budget);
int selectActivities();
int calculateAccommodation(int destination, int duration, int travellers);
int calculateTransport(int destination, int travellers);
int calculateFood(int destination, int travellers, int duration);
int calculateActivities(int travellers, int activityRatePerPerson);
int calculateTotalCost(int accommodationCost, int transportCost, int foodCost, int activitiesCost);
void displayTripSummary(int destination, int travellers, int duration, int budget, int accommodationCost, int transportCost, int foodCost, int activitiesCost, int totalCost);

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
			getTripDetails(travellers, duration, budget);

			// Call function selectActivities
			int activityRate = selectActivities();

			// Call functions to calculate individual costs
			int accommodationCost = calculateAccommodation(destination, duration, travellers);
			int transportCost = calculateTransport(destination, travellers);
			int foodCost = calculateFood(destination, travellers, duration);
			int activitiesCost = calculateActivities(travellers, activityRate);

			// Call function calculateTotalCost
			int totalCost = calculateTotalCost(accommodationCost, transportCost, foodCost, activitiesCost);

			// Call function displayTripSummary
			displayTripSummary(destination, travellers, duration, budget, accommodationCost, transportCost, foodCost, activitiesCost, totalCost);
		}
		else if (menuChoice == 2)
		{
			cout << "Thank you for using the Smart Travel Planner. Goodbye!" << endl;
		}
		else
		{
			cout << "Invalid choice. Please try again." << endl;
		}

	} while (menuChoice != 2);

	return 0;
}

// Display Main Menu
int displayMenu()
{
	int choice = 0;
	cout << "\n======SMART TRAVEL PLANNER======" << endl;
	cout << "1. Plan a new trip" << endl;
	cout << "2. Exit" << endl;
	cout << "Enter your choice (1 or 2): ";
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
		cout << "1. Swat   (Hotel: 5000/night, Transport: 4000/person, Food: 2500/day)" << endl;
		cout << "2. Hunza  (Hotel: 7000/night, Transport: 15000/person, Food: 3000/day)" << endl;
		cout << "3. Naran  (Hotel: 6000/night, Transport: 9000/person, Food: 2800/day)" << endl;
		cout << "4. Skardu (Hotel: 8000/night, Transport: 18000/person, Food: 3300/day)" << endl;
		cout << "Enter choice (1-4): ";
		cin >> choice;

		if (choice < 1 || choice > 4)
		{
			cout << "Invalid choice. Please enter a number from 1 to 4." << endl;
		}
	}
	return choice;
}

// Get Trip Details (Travellers, Duration, Budget)
void getTripDetails(int& travellers, int& duration, int& budget)
{
	travellers = 0;
	while (travellers < 1 || travellers > 10)
	{
		cout << "Enter number of travellers (1-10): ";
		cin >> travellers;
		if (travellers < 1 || travellers > 10)
			cout << "Please enter between 1 and 10." << endl;
	}

	duration = 0;
	while (duration < 1 || duration > 30)
	{
		cout << "Enter trip duration in days (1-30): ";
		cin >> duration;
		if (duration < 1 || duration > 30)
			cout << "Please enter between 1 and 30." << endl;
	}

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
int selectActivities()
{
	int choice = 0;
	int totalActivityRate = 0;

	do
	{
		cout << "\nSelect Activities (Price per person):" << endl;
		cout << "1. Sightseeing (PKR 5000)" << endl;
		cout << "2. Bonefire & BBQ (PKR 7000)" << endl;
		cout << "3. Hiking (PKR 8000)" << endl;
		cout << "4. Cable car (PKR 4000)" << endl;
		cout << "Enter choice (0 to finish): ";
		cin >> choice;

		if (choice == 1)
		{
			totalActivityRate += 5000;
			cout << "Sightseeing added!" << endl;
		}
		else if (choice == 2)
		{
			totalActivityRate += 7000;
			cout << "Bonefire & BBQ added!" << endl;
		}
		else if (choice == 3)
		{
			totalActivityRate += 8000;
			cout << "Hiking added!" << endl;
		}
		else if (choice == 4)
		{
			totalActivityRate += 4000;
			cout << "Cable car added!" << endl;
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
	int nightlyRate = 0;
	if (destination == 1) nightlyRate = 5000;
	else if (destination == 2) nightlyRate = 7000;
	else if (destination == 3) nightlyRate = 6000;
	else if (destination == 4) nightlyRate = 8000;

	return duration * travellers * nightlyRate;
}

// Calculate Transport Cost
int calculateTransport(int destination, int travellers)
{
	int transportPerPerson = 0;
	if (destination == 1) transportPerPerson = 4000;
	else if (destination == 2) transportPerPerson = 15000;
	else if (destination == 3) transportPerPerson = 9000;
	else if (destination == 4) transportPerPerson = 18000;

	return transportPerPerson * travellers;
}

// Calculate Food Cost
int calculateFood(int destination, int travellers, int duration)
{
	int dailyFood = 0;
	if (destination == 1) dailyFood = 2500;
	else if (destination == 2) dailyFood = 3000;
	else if (destination == 3) dailyFood = 2800;
	else if (destination == 4) dailyFood = 3300;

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
void displayTripSummary(int destination, int travellers, int duration, int budget, int accommodationCost, int transportCost, int foodCost, int activitiesCost, int totalCost)
{
	cout << "\n" << endl;
	cout << "======TRIP SUMMARY======" << endl;
	cout << "\n" << endl;

	cout << "Destination: ";
	if (destination == 1) cout << "Swat" << endl;
	else if (destination == 2) cout << "Hunza" << endl;
	else if (destination == 3) cout << "Naran" << endl;
	else if (destination == 4) cout << "Skardu" << endl;

	cout << "Travellers: " << travellers << endl;
	cout << "Duration: " << duration << " days" << endl;
	cout << "Budget: PKR " << budget << endl;
	cout << "\n==========" << endl;
	cout << "Accommodation: PKR " << accommodationCost << endl;
	cout << "Transport: PKR " << transportCost << endl;
	cout << "Food: PKR " << foodCost << endl;
	cout << "Activities: PKR " << activitiesCost << endl;
	cout << "\n==========" << endl;
	cout << "Total Cost: PKR " << totalCost << endl;
	cout << "\n==========" << endl;

	if (totalCost <= budget)
	{
		cout << "RESULT: Your trip is within budget!" << endl;
	}
	else
	{
		cout << "RESULT: Your total cost exceeds your budget!" << endl;
	}
	cout << "\n" << endl;
}