// ImaanFatima_MahnoorAshraf_TravelPlanner_Component 3.cpp : This file contains the 'main' function. Program execution begins and ends there.
//(Component 3)
#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

// PHASE 2 CHANGE: Added NUM_DESTINATIONS and NUM_ACTIVITIES as named constants.
// Only size/limit constants are global, actual data arrays are declared inside main().
const int NUM_DESTINATIONS = 4;
const int NUM_ACTIVITIES = 5;
const int MAX_TRAVELLERS = 10;
const int MAX_DAYS = 30;

// Function prototypes: updated to pass arrays and destination indices instead of
// hard-coding rates or passing 5 separate activity bools.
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

// NEW PHASE 2 FUNCTIONS:
// 1. viewDestinations: loops through the parallel destination arrays to print rates.
// 2. linearSearch: searches a string array for an exact, case-sensitive match and returns index or -1.
// 3. lookupActivityCost: menu option 3 flow asking for destination + activity and showing cost or not-found messages.
void viewDestinations(const string destinationNames[], const int accommodationRate[], const int transportRate[], const int foodRate[]);
int linearSearch(const string arr[], int size, const string& key);
void lookupActivityCost(const string destinationNames[], const string activityNames[], const int activityCost[][NUM_ACTIVITIES]);

// Main function: declares all destination and activity arrays locally and runs the 4-option loop.
int main()
{
	// PHASE 2 CHANGE: Parallel 1D arrays for the 4 dest  inations (indices 0 to 3).
	// Index 0 = Murree, Index 1 = Hunza, Index 2 = Swat, Index 3 = Naran.
	// Every array shares the same index for a given destination.
	string destinationNames[NUM_DESTINATIONS] = { "Murree", "Hunza", "Swat", "Naran" };
	int accommodationRate[NUM_DESTINATIONS] = { 9000, 12000, 8000, 10000 };
	int transportRate[NUM_DESTINATIONS] = { 4000, 15000, 6000, 8000 };
	int foodRate[NUM_DESTINATIONS] = { 3000, 3000, 2000, 2500 };

	// PHASE 2 CHANGE: 1D array of 5 activity names (indices 0 to 4).
	// Index 0 = Sightseeing, 1 = Hiking, 2 = Boating, 3 = Museum, 4 = Adventure.
	string activityNames[NUM_ACTIVITIES] = { "Sightseeing", "Hiking", "Boating", "Museum", "Adventure" };

	// PHASE 2 CHANGE: 2D array (4 rows x 5 columns) storing cost per person in PKR.
	// Row = destination index (0..3), Column = activity index (0..4).
	// Replaces Phase 1's single fixed activity prices.
	int activityCost[NUM_DESTINATIONS][NUM_ACTIVITIES] = {
		{ 500, 1000,  800, 300, 1500 }, // Row 0: Murree
		{ 700, 1200, 1500, 400, 2000 }, // Row 1: Hunza
		{ 400,  900, 1000, 350, 1800 }, // Row 2: Swat
		{ 600, 1500, 1200, 300, 2200 }  // Row 3: Naran
	};

	int menuChoice = 0;

	do
	{
		// Show 1..4 menu and read user selection
		menuChoice = displayMenu();

		if (menuChoice == 1)
		{
			// getDestination() returns 1..4; subtract 1 to get 0-based array index (0..3)
			int destination = getDestination(destinationNames, accommodationRate, transportRate, foodRate);
			int destIndex = destination - 1;

			int travellers = 0;
			int duration = 0;
			int budget = 0;

			// Validate travellers (1..10) and duration (1..30)
			getTripDetails(travellers, duration);

			// PHASE 2 CHANGE: Instead of 5 separate bool variables (sightseeing, hiking, etc.),
			// we use a bool array of size 5 so loops can check and update selections cleanly.
			bool selected[NUM_ACTIVITIES] = { false, false, false, false, false };
			selectActivities(destIndex, activityNames, activityCost, selected);

			// Validate budget (> 0)
			getBudget(budget);

			// Calculate each category using array rates for destIndex
			int accommodationCost = calculateAccommodation(destIndex, duration, travellers, accommodationRate);
			int transportCost = calculateTransport(destIndex, travellers, transportRate);
			int foodCost = calculateFood(destIndex, travellers, duration, foodRate);
			int activitiesCost = calculateActivities(destIndex, travellers, activityCost, selected);
			int totalCost = calculateTotalCost(accommodationCost, transportCost, foodCost, activitiesCost);

			// Print full summary and budget status
			displayTripSummary(destIndex, travellers, duration, budget, destinationNames, activityNames, selected, accommodationCost, transportCost, foodCost, activitiesCost, totalCost);
		}`	```
		else
		{
			if (menuChoice == 2)
			{
				// PHASE 2 CHANGE: Uses a loop over parallel arrays instead of hard-coded cout lines
				viewDestinations(destinationNames, accommodationRate, transportRate, foodRate);
			}
			else
			{
				if (menuChoice == 3)
				{
					// PHASE 2 NEW OPTION: Look up activity cost using linear search
					lookupActivityCost(destinationNames, activityNames, activityCost);
				}
				else
				{
					if (menuChoice == 4)
					{
						// PHASE 2 CHANGE: Exit moved from option 3 to option 4
						cout << "Thank you for using the Smart Travel Planner. Goodbye!" << endl;
					}
					else
					{
						// Handles 0, 5, or any other invalid menu number
						cout << "Invalid choice. Please try again." << endl;
					}
				}
			}
		}

		// Loop repeats until user enters 4
	} while (menuChoice != 4);

	return 0;
}

// Displays the 4 menu options required by Phase 2 and returns the chosen integer.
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

// Prints destinations and rates from the parallel arrays using a loop, then validates 1..4.
int getDestination(const string destinationNames[], const int accommodationRate[], const int transportRate[], const int foodRate[])
{
	int choice = 0;
	while (choice < 1 || choice > NUM_DESTINATIONS)
	{
		cout << "\nSelect Destination:" << endl;
		// Loop from i = 0 to 3; print (i + 1) as user-facing number 1..4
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

// Validates traveller count (1..10) and trip duration in days (1..30).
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

// Validates that the user's budget is greater than 0 PKR.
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

// Shows activity prices for the chosen destination (row destIndex), prevents duplicates via
// selected[], and returns how many unique activities were chosen.
int selectActivities(int destIndex, const string activityNames[], const int activityCost[][NUM_ACTIVITIES], bool selected[])
{
	int choice = 0;
	int countSelected = 0;

	// Reset all 5 flags to false at the start of selection
	for (int j = 0; j < NUM_ACTIVITIES; j++)
	{
		selected[j] = false;
	}

	do
	{
		cout << "\nSelect Activities (Price per person):" << endl;
		// PHASE 2 CHANGE: Prices come from activityCost[destIndex][j] instead of fixed numbers
		for (int j = 0; j < NUM_ACTIVITIES; j++)
		{
			cout << (j + 1) << ". " << activityNames[j] << " (PKR " << activityCost[destIndex][j] << ")" << endl;
		}
		cout << "Enter choice (0 to finish): ";
		cin >> choice;

		if (choice >= 1 && choice <= NUM_ACTIVITIES)
		{
			// Convert user input 1..5 to 0-based activity index 0..4
			int actIndex = choice - 1;
			if (selected[actIndex])
			{
				// PHASE 2 CHANGE: Duplicate check via selected[actIndex]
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

		// Entering 0 finishes activity selection (selecting none is allowed)
	} while (choice != 0);

	return countSelected;
}

// PHASE 2 CHANGE: Reads accommodation rate from accommodationRate[destIndex] instead of if/else.
// Nights = duration - 1; rooms = travellers / 2 rounded up via (travellers + 1) / 2.
int calculateAccommodation(int destIndex, int duration, int travellers, const int accommodationRate[])
{
	int rate = accommodationRate[destIndex];
	int rooms = (travellers + 1) / 2;
	int nights = duration - 1;
	return rooms * nights * rate;
}

// PHASE 2 CHANGE: Reads transport rate from transportRate[destIndex] instead of if/else.
int calculateTransport(int destIndex, int travellers, const int transportRate[])
{
	return transportRate[destIndex] * travellers;
}

// PHASE 2 CHANGE: Reads food rate from foodRate[destIndex] instead of if/else.
int calculateFood(int destIndex, int travellers, int duration, const int foodRate[])
{
	return travellers * duration * foodRate[destIndex];
}

// PHASE 2 CHANGE: Loops through selected[0..4], adds activityCost[destIndex][j] for chosen
// activities, and multiplies the per-person sum by the number of travellers.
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

// Adds all four cost components together.
int calculateTotalCost(int accommodationCost, int transportCost, int foodCost, int activitiesCost)
{
	return accommodationCost + transportCost + foodCost + activitiesCost;
}

// Prints destination name, travellers, duration, selected activities (via loop),
// itemized costs, total cost, budget, and budget status line.
void displayTripSummary(int destIndex, int travellers, int duration, int budget, const string destinationNames[], const string activityNames[], const bool selected[], int accommodationCost, int transportCost, int foodCost, int activitiesCost, int totalCost)
{
	cout << "\n" << endl;
	cout << "=======TRIP SUMMARY=======" << endl;
	cout << "\n" << endl;

	// PHASE 2 CHANGE: Direct array lookup instead of if/else chain on destination
	cout << "Destination: " << destinationNames[destIndex] << endl;
	cout << "Number of Travellers: " << travellers << endl;
	cout << "Duration: " << duration << " days" << endl;

	// PHASE 2 CHANGE: Loop over activityNames[0..4] using selected[j] instead of 5 bool checks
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

// PHASE 2 CHANGE: Menu option 2 prints all 4 destinations and their rates using a loop.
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

// PHASE 2 NEW FUNCTION: Linear search over a string array (exact, case-sensitive match).
// Returns the matching index (0..size-1) or -1 if not found.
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

// PHASE 2 NEW FUNCTION: Menu option 3 asks for destination name and activity name first,
// searches both arrays with linearSearch(), prints cost from activityCost[destIdx][actIdx]
// if both are found, or prints not-found message(s) and returns to the menu.
void lookupActivityCost(const string destinationNames[], const string activityNames[], const int activityCost[][NUM_ACTIVITIES])
{
	string destInput;
	string actInput;

	// Prompt both inputs before printing lookup results
	cout << "Enter destination name: ";
	cin >> destInput;
	cout << "Enter activity name: ";
	cin >> actInput;

	int destIdx = linearSearch(destinationNames, NUM_DESTINATIONS, destInput);
	int actIdx = linearSearch(activityNames, NUM_ACTIVITIES, actInput);

	if (destIdx != -1 && actIdx != -1)
	{
		cout << "Cost shown: PKR " << activityCost[destIdx][actIdx] << " per person" << endl;
	}
	else
	{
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
