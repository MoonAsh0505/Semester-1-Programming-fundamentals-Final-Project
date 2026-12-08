//Smart Travel Planner (Component 3)
#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

// Global constants
const int NUM_DESTINATIONS = 4;
const int NUM_ACTIVITIES = 5;
const int MAX_TRAVELLERS = 10;
const int MAX_DAYS = 30;

// All function prototypes are here
int displayMenu();
int getDestination(const string destinationNames[], const int accommodationRate[], const int transportRate[], const int foodRate[]);
void getTripDetails(int& travellers, int& duration);
void getBudget(int& budget);
int selectActivities(int destIndex, const string activityNames[], const int activityCost[][NUM_ACTIVITIES], bool selected[]);
int calculateAccommodation(int destIndex, int duration, int travellers, const int accommodationRate[]);
int calculateTransport(int destIndex, int travellers, const int transportRate[]);
int calculateFood(int destIndex, int travellers, int duration, const int foodRate[]);
int calculateActivities(int destIndex, int travellers, const int activityCost[][NUM_ACTIVITIES], const bool selected[]);
int calculateTotalCost(int accommodationCost, int transportCost, int foodCost, int activitiesCost);
void displayTripSummary(int destIndex, int travellers, int duration, int budget, const string destinationNames[], const string activityNames[], const bool selected[], int accommodationCost, int transportCost, int foodCost, int activitiesCost, int totalCost);

// New functions for Phase 2
void viewDestinations(const string destinationNames[], const int accommodationRate[], const int transportRate[], const int foodRate[]);
int linearSearch(const string arr[], int size, const string& key);
void lookupActivityCost(const string destinationNames[], const string activityNames[], const int activityCost[][NUM_ACTIVITIES]);

// Main function
int main()
{
	// We are using parallel arrays, same index means same destination
	// 0 = Murree, 1 = Hunza, 2 = Swat, 3 = Naran
	string destinationNames[NUM_DESTINATIONS] = { "Murree", "Hunza", "Swat", "Naran" };
	int accommodationRate[NUM_DESTINATIONS] = { 9000, 12000, 8000, 10000 };
	int transportRate[NUM_DESTINATIONS] = { 4000, 15000, 6000, 8000 };
	int foodRate[NUM_DESTINATIONS] = { 3000, 3000, 2000, 2500 };

	// Activity names, 0 to 4
	string activityNames[NUM_ACTIVITIES] = { "Sightseeing", "Hiking", "Boating", "Museum", "Adventure" };

	// 2D array for activity cost, row = destination, column = activity
	int activityCost[NUM_DESTINATIONS][NUM_ACTIVITIES] = {
		{ 500, 1000,  800, 300, 1500 }, // Murree
		{ 700, 1200, 1500, 400, 2000 }, // Hunza
		{ 400,  900, 1000, 350, 1800 }, // Swat
		{ 600, 1500, 1200, 300, 2200 }  // Naran
	};

	int menuChoice = 0;

	do
	{
		// Showing menu and taking choice from user
		menuChoice = displayMenu();

		if (menuChoice == 1)
		{
			// User chose 1, so we will plan a trip
			// getDestination gives 1 to 4, minus 1 gives index 0 to 3
			int destination = getDestination(destinationNames, accommodationRate, transportRate, foodRate);
			int destIndex = destination - 1;

			int travellers = 0;
			int duration = 0;
			int budget = 0;

			// Taking travellers and days as input
			getTripDetails(travellers, duration);

			// bool array to remember which activities user selected
			bool selected[NUM_ACTIVITIES] = { false, false, false, false, false };
			selectActivities(destIndex, activityNames, activityCost, selected);

			// Taking budget
			getBudget(budget);

			// Calculating all costs one by one
			int accommodationCost = calculateAccommodation(destIndex, duration, travellers, accommodationRate);
			int transportCost = calculateTransport(destIndex, travellers, transportRate);
			int foodCost = calculateFood(destIndex, travellers, duration, foodRate);
			int activitiesCost = calculateActivities(destIndex, travellers, activityCost, selected);
			int totalCost = calculateTotalCost(accommodationCost, transportCost, foodCost, activitiesCost);

			// Showing trip summary
			displayTripSummary(destIndex, travellers, duration, budget, destinationNames, activityNames, selected, accommodationCost, transportCost, foodCost, activitiesCost, totalCost);
		}
		else
		{
			if (menuChoice == 2)
			{
				// Showing all destinations
				viewDestinations(destinationNames, accommodationRate, transportRate, foodRate);
			}
			else
			{
				if (menuChoice == 3)
				{
					// Looking up activity cost
					lookupActivityCost(destinationNames, activityNames, activityCost);
				}
				else
				{
					if (menuChoice == 4)
					{
						// Exit option
						cout << "Thank you for using the Smart Travel Planner. Goodbye!" << endl;
					}
					else
					{
						// If user enters invalid number
						cout << "Invalid choice. Please try again." << endl;
					}
				}
			}
		}

		// Loop will continue until user enters 4
	} while (menuChoice != 4);

	return 0;
}

// This function shows menu and returns user's choice
int displayMenu()
{
	int choice = 0;
	cout << "\n======SMART TRAVEL PLANNER======" << endl;
	cout << "1. Plan a trip" << endl;
	cout << "2. View available destinations" << endl;
	cout << "3. Look up activity cost" << endl;
	cout << "4. Exit" << endl;
	cout << "Enter your choice (1 to 4): ";
	cin >> choice;
	return choice;
}

// This function shows destinations and takes a valid choice 1 to 4
int getDestination(const string destinationNames[], const int accommodationRate[], const int transportRate[], const int foodRate[])
{
	int choice = 0;
	while (choice < 1 || choice > NUM_DESTINATIONS)
	{
		cout << "\nSelect Destination:" << endl;
		// Loop to print all destinations with their rates
		for (int i = 0; i < NUM_DESTINATIONS; i++)
		{
			cout << (i + 1) << ". " << destinationNames[i]
				<< " (Accommodation: " << accommodationRate[i] << "/night, "
				<< "Transport: " << transportRate[i] << "/person, "
				<< "Food: " << foodRate[i] << "/day)" << endl;
		}
		cout << "Enter choice (1-" << NUM_DESTINATIONS << "): ";
		cin >> choice;

		if (choice < 1 || choice > NUM_DESTINATIONS)
		{
			cout << "Invalid choice. Please enter a number from 1 to " << NUM_DESTINATIONS << "." << endl;
		}
	}
	return choice;
}

// Taking travellers and duration, and checking they are in range
void getTripDetails(int& travellers, int& duration)
{
	travellers = 0;
	while (travellers < 1 || travellers > MAX_TRAVELLERS)
	{
		cout << "Enter number of travellers (1-10): ";
		cin >> travellers;
		if (travellers < 1 || travellers > MAX_TRAVELLERS)
		{
			cout << "Please enter between 1 and 10." << endl;
		}
	}

	duration = 0;
	while (duration < 1 || duration > MAX_DAYS)
	{
		cout << "Enter trip duration in days (1-30): ";
		cin >> duration;
		if (duration < 1 || duration > MAX_DAYS)
		{
			cout << "Please enter between 1 and 30." << endl;
		}
	}
}

// Taking budget, it should be more than 0
void getBudget(int& budget)
{
	budget = 0;
	while (budget <= 0)
	{
		cout << "Enter your budget in PKR: ";
		cin >> budget;
		if (budget <= 0)
		{
			cout << "Budget must be greater than 0." << endl;
		}
	}
}

// This function shows activities for selected destination and lets user select
int selectActivities(int destIndex, const string activityNames[], const int activityCost[][NUM_ACTIVITIES], bool selected[])
{
	int choice = 0;
	int countSelected = 0;

	// Making all selected false in start
	for (int j = 0; j < NUM_ACTIVITIES; j++)
	{
		selected[j] = false;
	}

	do
	{
		cout << "\nSelect Activities (Price per person):" << endl;
		// Showing activity prices from 2D array for this destination
		for (int j = 0; j < NUM_ACTIVITIES; j++)
		{
			cout << (j + 1) << ". " << activityNames[j] << " (PKR " << activityCost[destIndex][j] << ")" << endl;
		}
		cout << "Enter choice (0 to finish): ";
		cin >> choice;

		if (choice >= 1 && choice <= NUM_ACTIVITIES)
		{
			// Changing 1-5 to 0-4 for array index
			int actIndex = choice - 1;
			if (selected[actIndex])
			{
				// If already selected, showing message
				cout << "Already added" << endl;
			}
			else
			{
				selected[actIndex] = true;
				countSelected++;
				cout << activityNames[actIndex] << " added!" << endl;
			}
		}
		else
		{
			if (choice != 0)
			{
				cout << "Invalid choice. Try again." << endl;
			}
		}

		// 0 means user is done selecting
	} while (choice != 0);

	return countSelected;
}

// Calculating accommodation cost
// Nights = days - 1, rooms = travellers/2, if odd then one extra room
int calculateAccommodation(int destIndex, int duration, int travellers, const int accommodationRate[])
{
	int rate = accommodationRate[destIndex];
	int rooms = (travellers + 1) / 2;
	int nights = duration - 1;
	return rooms * nights * rate;
}

// Calculating transport cost, rate * travellers
int calculateTransport(int destIndex, int travellers, const int transportRate[])
{
	return transportRate[destIndex] * travellers;
}

// Calculating food cost, travellers * days * rate
int calculateFood(int destIndex, int travellers, int duration, const int foodRate[])
{
	return travellers * duration * foodRate[destIndex];
}

// Calculating activities cost
int calculateActivities(int destIndex, int travellers, const int activityCost[][NUM_ACTIVITIES], const bool selected[])
{
	int sumPerPerson = 0;
	for (int j = 0; j < NUM_ACTIVITIES; j++)
	{
		if (selected[j])
		{
			sumPerPerson += activityCost[destIndex][j];
		}
	}
	return travellers * sumPerPerson;
}

// Adding all costs to get total
int calculateTotalCost(int accommodationCost, int transportCost, int foodCost, int activitiesCost)
{
	return accommodationCost + transportCost + foodCost + activitiesCost;
}

// Showing full trip summary with costs and budget status
void displayTripSummary(int destIndex, int travellers, int duration, int budget, const string destinationNames[], const string activityNames[], const bool selected[], int accommodationCost, int transportCost, int foodCost, int activitiesCost, int totalCost)
{
	cout << "\n" << endl;
	cout << "=======TRIP SUMMARY=======" << endl;
	cout << "\n" << endl;

	// Showing destination name using index
	cout << "Destination: " << destinationNames[destIndex] << endl;
	cout << "Number of Travellers: " << travellers << endl;
	cout << "Duration: " << duration << " days" << endl;

	// Showing selected activities with commas
	cout << "Selected Activities: ";
	bool anySelected = false;
	bool first = true;
	for (int j = 0; j < NUM_ACTIVITIES; j++)
	{
		if (selected[j])
		{
			if (!first)
			{
				cout << ", ";
			}
			cout << activityNames[j];
			first = false;
			anySelected = true;
		}
	}
	if (!anySelected)
	{
		cout << "None";
	}
	cout << endl;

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
		cout << "WITHIN BUDGET - remaining PKR " << (budget - totalCost) << endl;
	}
	else
	{
		cout << "OVER BUDGET - exceeded by PKR " << (totalCost - budget) << endl;
	}
}

// Showing all destinations with rates using loop
void viewDestinations(const string destinationNames[], const int accommodationRate[], const int transportRate[], const int foodRate[])
{
	cout << "\nAvailable Destinations:" << endl;
	for (int i = 0; i < NUM_DESTINATIONS; i++)
	{
		cout << (i + 1) << ". " << destinationNames[i]
			<< " (Accommodation: " << accommodationRate[i] << "/night, "
			<< "Transport: " << transportRate[i] << "/person, "
			<< "Food: " << foodRate[i] << "/day)" << endl;
	}
}

// Linear search, checks array one by one and returns index, or -1 if not found
int linearSearch(const string arr[], int size, const string& key)
{
	for (int i = 0; i < size; i++)
	{
		if (arr[i] == key)
		{
			return i;
		}
	}
	return -1;
}

// Taking destination and activity name from user and showing its cost
void lookupActivityCost(const string destinationNames[], const string activityNames[], const int activityCost[][NUM_ACTIVITIES])
{
	string destInput;
	string actInput;

	// Taking both inputs first
	cout << "Enter destination name: ";
	cin >> destInput;
	cout << "Enter activity name: ";
	cin >> actInput;

	int destIdx = linearSearch(destinationNames, NUM_DESTINATIONS, destInput);
	int actIdx = linearSearch(activityNames, NUM_ACTIVITIES, actInput);

	if (destIdx != -1 && actIdx != -1)
	{
		// Both found, showing cost from 2D array
		cout << "Cost shown: PKR " << activityCost[destIdx][actIdx] << " per person" << endl;
	}
	else
	{
		// Showing which one was not found
		if (destIdx == -1)
		{
			cout << "Destination not found" << endl;
		}
		if (actIdx == -1)
		{
			cout << "Activity not found" << endl;
		}
	}
}
