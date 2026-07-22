#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <limits>
#include <filesystem>
// Camilo Rendon
// INTRO TO C++

using namespace std;

// Number of players on the team
const int TEAM_SIZE = 11;

// Structure that stores each player's information
struct SoccerPlayer
{
    string name;
    int number;
    int goals;
};

// Function prototypes
void displayMenu();
bool loadTeam(SoccerPlayer team[], int size);
void displayRoster(const SoccerPlayer team[], int size);
int calculateTotalGoals(const SoccerPlayer team[], int size);
void displayTotalGoals(const SoccerPlayer team[], int size);
int findMostGoals(const SoccerPlayer team[], int size);
void displayStars(const SoccerPlayer team[], int size);
int getMenuOption();

int main()
{
    SoccerPlayer team[TEAM_SIZE];

    int option;
    bool teamLoaded = false;

    cout << "Soccer Team Goals ..." << endl;

    // Displays the folder where the program searches for the text file
    cout << "Current folder: "
        << filesystem::current_path()
        << endl;

    cout << endl;

    do
    {
        displayMenu();
        option = getMenuOption();

        switch (option)
        {
        case 1:
            // Load the team's information from the file
            teamLoaded = loadTeam(team, TEAM_SIZE);
            break;

        case 2:
            // Display the roster only if the team was loaded
            if (teamLoaded)
            {
                displayRoster(team, TEAM_SIZE);
            }
            else
            {
                cout << "\nYou must load the team's information first.\n";
            }
            break;

        case 3:
            // Display the total number of goals
            if (teamLoaded)
            {
                displayTotalGoals(team, TEAM_SIZE);
            }
            else
            {
                cout << "\nYou must load the team's information first.\n";
            }
            break;

        case 4:
            // Display the player or players with the most goals
            if (teamLoaded)
            {
                displayStars(team, TEAM_SIZE);
            }
            else
            {
                cout << "\nYou must load the team's information first.\n";
            }
            break;

        case 5:
            cout << "\nGood Bye ..." << endl;
            break;
        }

        cout << endl;

    } while (option != 5);

    return 0;
}

// Displays the available menu options
void displayMenu()
{
    cout << "Choose one of the following options" << endl;
    cout << "\t1. Load team's information." << endl;
    cout << "\t2. Display team's roster." << endl;
    cout << "\t3. Display team's goals." << endl;
    cout << "\t4. Display team's star(s)." << endl;
    cout << "\t5. Quit." << endl;
}

// Reads and validates the selected menu option
int getMenuOption()
{
    int option;

    cout << "Option: ";
    cin >> option;

    // Validate that the input is a number between 1 and 5
    while (cin.fail() || option < 1 || option > 5)
    {
        cout << "Invalid option. Enter a number from 1 to 5: ";

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cin >> option;
    }

    // Remove the remaining newline character from the input buffer
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    return option;
}

// Loads the information of 11 players from a file
bool loadTeam(SoccerPlayer team[], int size)
{
    string fileName;

    cout << "\nEnter File Name: ";
    getline(cin, fileName);

    // Display the full path where the program will search for the file
    filesystem::path fullPath =
        filesystem::current_path() / fileName;

    cout << "Searching for file at: "
        << fullPath
        << endl;

    ifstream inputFile(fileName);

    // Check if the file opened successfully
    if (!inputFile)
    {
        cout << "Error opening file: "
            << fileName
            << endl;

        cout << "Make sure the file is located in:" << endl;
        cout << filesystem::current_path() << endl;

        return false;
    }

    for (int index = 0; index < size; index++)
    {
        // Read the player's full name
        getline(inputFile, team[index].name);

        // Read the player's number and goals
        inputFile >> team[index].number;
        inputFile >> team[index].goals;

        // Check if the player information was read correctly
        if (inputFile.fail())
        {
            cout << "Error reading player information from the file."
                << endl;

            inputFile.close();
            return false;
        }

        // Remove the newline character after reading the numbers
        inputFile.ignore(
            numeric_limits<streamsize>::max(),
            '\n'
        );
    }

    inputFile.close();

    cout << "Team information loaded successfully." << endl;

    return true;
}

// Displays the information of all players
void displayRoster(const SoccerPlayer team[], int size)
{
    cout << endl;

    cout << left
        << setw(22) << "Player Name"
        << setw(12) << "Number"
        << "Goals"
        << endl;

    cout << setfill('-')
        << setw(44) << ""
        << setfill(' ')
        << endl;

    for (int index = 0; index < size; index++)
    {
        cout << left
            << setw(22) << team[index].name
            << setw(12) << team[index].number
            << team[index].goals
            << endl;
    }
}

// Calculates and returns the total number of goals
int calculateTotalGoals(const SoccerPlayer team[], int size)
{
    int totalGoals = 0;

    for (int index = 0; index < size; index++)
    {
        totalGoals += team[index].goals;
    }

    return totalGoals;
}

// Displays the team's total number of goals
void displayTotalGoals(const SoccerPlayer team[], int size)
{
    int totalGoals = calculateTotalGoals(team, size);

    cout << "\nTotal goals scored: "
        << totalGoals
        << endl;
}

// Finds and returns the highest number of goals
int findMostGoals(const SoccerPlayer team[], int size)
{
    int mostGoals = team[0].goals;

    for (int index = 1; index < size; index++)
    {
        if (team[index].goals > mostGoals)
        {
            mostGoals = team[index].goals;
        }
    }

    return mostGoals;
}

// Displays all players who have the highest number of goals
void displayStars(const SoccerPlayer team[], int size)
{
    int mostGoals = findMostGoals(team, size);

    cout << "\nTop team player(s): ";

    for (int index = 0; index < size; index++)
    {
        // Display every player in case there is a tie
        if (team[index].goals == mostGoals)
        {
            cout << team[index].name
                << " ( "
                << team[index].goals
                << " goals ) ";
        }
    }

    cout << endl;
}