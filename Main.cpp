
#include <iostream>
#include <iomanip>
#include <string>
#include <ctime>
#include <cstdlib>
using namespace std;

// Constants that determine the size of the game board
const int rowamount = 10;
const int columnamount = 10;


// FUNCTION PROTOTYPES
// ----------------------------------------------------------------------------------------------------------------
// Pre- condition:
// Post-condition: Fills a board with water (~)
void water(char board[rowamount][columnamount]);

// Pre- condition: 
// Post-Condition: Displays the game board with row and column numbers
void display(char board[rowamount][columnamount]);

// Pre- condition: 
// Post-Condition: Allows the player to place a ship on the board
void placeShip(char board[rowamount][columnamount], int shipsize, string shipname);

// Pre- condition: 
// Post-Condition: Checks whether a ship can legally be placed at a certain location
bool checkPlacement(char board[rowamount][columnamount],int row, int column, char direction, int shipsize);

// Pre- condition: 
// Post-Condition: Allows the player to place all five ships
void playeroneships();

// Pre- condition: 
// Post-Condition: Randomly places all five computer ships
void allcomputerships();

// Pre- condition: 
// Post-Condition: Generates random coordinates and a direction
void randomcoordinates(int& row, int& column, char& direction);

// Pre- condition: 
// Post-Condition: Places one computer ship at a random location
void placeComputerShip(char board[rowamount][columnamount], int shipsize);

// Pre- condition: 
// Post-Condition: Handles the player's attack
void playerturn();

// Pre- condition: 
// Post-Condition: Handles the computer's attack
void computerturn();

// Pre- condition: 
// Post-Condition: Checks whether an attack hits a ship
bool checkhit(char board[rowamount][columnamount], int row, int column);

// Pre- condition: 
// Post-Condition: Counts how many successful hits have been made
int countHits(char board[rowamount][columnamount]);


// GLOBAL VARIABLES
//--------------------------------------------------------------------------------------------------------------------

// These four boards are used to keep track of ships and attacks.

// Stores the player's ships
char playerboard[rowamount][columnamount];

// Stores the computer's ships
char computerboard[rowamount][columnamount];

// Stores where the player has attacked the computer
char playerguessboard[rowamount][columnamount];

// Stores where the computer has attacked the player
char computerguessboard[rowamount][columnamount];


// Ship names and their sizes.

int carrier = 5;
int battleship = 4;
int cruiser = 3;
int submarine = 3;
int destroyer = 2;

// MAIN FUNCTION
//--------------------------------------------------------------------------------------------------------------------

int main()
{
    // Starts the random number generator.
    srand(time(NULL));
   
    // The water function fills every position with '~'.
    water(playerboard);
    water(computerboard);
    water(playerguessboard);
    water(computerguessboard);

    //player places all five ships.
    playeroneships();

    // Have the computer randomly place its five ships.
    cout << "\nThe computer is placing its ships..." << endl;
    allcomputerships();

    cout << "\nThe game is starting!" << endl;

    // The game continues as long as neither player has 17 hits.
    while (countHits(playerguessboard) < 17 && countHits(computerguessboard) < 17)
    {
        // PLAYER'S TURN
        
        cout << "           PLAYER'S TURN" << endl;

        // This shows previous hits and misses against the computer.
        cout << "\nYour attack board:" << endl;
        display(playerguessboard);

        // Display the player's own ships and their locations.
        cout << "\nYour ships:" << endl;
        display(playerboard);

        // Player can attack
        playerturn();

        // Check whether the player has sunk all computer ships.
        // If the player has 17 hits, the game ends.
        if (countHits(playerguessboard) == 17)
        {
            break;
        }
        cout << "          COMPUTER'S TURN" << endl;

       // Cmputers trun to attack
        computerturn();

        if (countHits(computerguessboard) == 17)
        {
            break;
        }
    }

    // Display the final game results
    cout << "             GAME OVER" << endl;

    // If the player's attack board has 17 hits, the player wins.
    if (countHits(playerguessboard) == 17)
    {
        cout << "\nCongratulations! You sunk all the computer's ships!" << endl;
        cout << "YOU WIN!" << endl;
    }

    //The computer wins
    else
    {
        cout << "\nThe computer sunk all your ships!" << endl;
        cout << "YOU LOSE!" << endl;
    }

    // Display the final attack boards.
    cout << "\nYour final attack board:" << endl;
    display(playerguessboard);

    cout << "\nComputer's final attack board:" << endl;
    display(computerguessboard);

    return 0;
}

// FILL THE BOARD WITH WATER
//--------------------------------------------------------------------------------------------------------------------

void water(char board[rowamount][columnamount])
{
    for (int i = 0; i < rowamount; i++)
    {
        for (int j = 0; j < columnamount; j++)
        {
            // Sets the location to water
            board[i][j] = '~';
        }
    }
}

// DISPLAY THE BOARD
//--------------------------------------------------------------------------------------------------------------------

void display(char board[rowamount][columnamount])
{
    // Display the column numbers across the top of the board.
    cout << "\n    1   2   3   4   5   6   7   8   9   10" << endl;

    // Go through each row of the board.
    for (int i = 0; i < rowamount; i++)
    {
        // Display the row number
        cout << setw(2) << i + 1 << "  ";

        // Go through each column in the current row.
        for (int j = 0; j < columnamount; j++)
        {
            // Display the character stored in the current position.
            cout << board[i][j] << "   ";
        }

        // Move down to the next row.
        cout << endl;
        cout << endl;
    }

    // Display what each board character represents
    cout << "H = HIT!     M = MISS     ~ = WATER" << endl;
}

// PLAYER PLACES ALL FIVE SHIPS
//--------------------------------------------------------------------------------------------------------------------

void playeroneships()
{
    cout << "Welcome to Battleship!" << endl;
    cout << "Player, place your ships on the board." << endl;

    // Display the empty board before placing ships.
    display(playerboard);

    // Each function call places one ship.
    // The ship size and name are inputed into placeShip.
    placeShip(playerboard, carrier, "Aircraft Carrier");
    display(playerboard);

    placeShip(playerboard, battleship, "Battleship");
    display(playerboard);

    placeShip(playerboard, cruiser, "Cruiser");
    display(playerboard);

    placeShip(playerboard, submarine, "Submarine");
    display(playerboard);

    placeShip(playerboard, destroyer, "Destroyer");
    display(playerboard);

    cout << "\nAll ships have been placed!" << endl;
}

// COMPUTER RANDOMLY PLACES ALL FIVE SHIPS
//--------------------------------------------------------------------------------------------------------------------

void allcomputerships()
{
    // Call placeComputerShip once for each ship.
    // The computer randomly chooses where each ship goes.
    placeComputerShip(computerboard, carrier);
    placeComputerShip(computerboard, battleship);
    placeComputerShip(computerboard, cruiser);
    placeComputerShip(computerboard, submarine);
    placeComputerShip(computerboard, destroyer);

    cout << "Computer ships have been placed!" << endl;
}

// PLACE A COMPUTER SHIP
//--------------------------------------------------------------------------------------------------------------------

void placeComputerShip(char board[rowamount][columnamount], int shipsize)
{
    int row;
    int column;
    char direction;

    //keeps track of whether the ship was successfully placed.
    bool placed = false;

    //generating random locations until a valid location is found.
    while (placed == false)
    {
        // Generate a random row, column, and direction.
        randomcoordinates(row, column, direction);

        // Check whether the ship fits and does not overlap another ship.
        if (checkPlacement(board, row, column, direction, shipsize))
        {
            // If the direction is horizontal, place the ship across columns.
            if (direction == 'H')
            {
                for (int i = 0; i < shipsize; i++)
                {
                    board[row - 1][column - 1 + i] = 'S';
                }
            }

            //place the ship vertically down the rows.
            else
            {
                for (int i = 0; i < shipsize; i++)
                {
                    board[row - 1 + i][column - 1] = 'S';
                }
            }

            // The ship was successfully placed.
            placed = true;
        }
    }
}

// PLAYER PLACES A SHIP
//--------------------------------------------------------------------------------------------------------------------

void placeShip(char board[rowamount][columnamount], int shipsize, string shipname)
{
    int row;
    int column;
    char direction;

    // Keeps track of whether the ship has been placed successfully.
    bool placed = false;

    // Continue asking for coordinates until the player enters a valid placement.
    while (placed == false)
    {
        cout << "\nPlace " << shipname << " (" << shipsize << " spaces)" << endl;

        // Ask the player which row the ship should start in.
        cout << "Enter starting row: ";
        cin >> row;

        // Ask the player which column the ship should start in.
        cout << "Enter starting column: ";
        cin >> column;

        // Ask whether the ship should be horizontal or vertical.
        cout << "Horizontal (H) or Vertical (V): ";
        cin >> direction;

        // Check whether the requested location is valid.
        if (checkPlacement(board, row, column, direction, shipsize))
        {
            // Place the ship horizontally.
            if (direction == 'H' || direction == 'h')
            {
                // Repeat once for every space the ship occupies.
                for (int i = 0; i < shipsize; i++)
                {
                    // Place an 'S' in each position across the row.
                    board[row - 1][column - 1 + i] = 'S';
                }
            }

            // Place the ship vertically.
            else
            {
                // Repeat once for every space the ship occupies.
                for (int i = 0; i < shipsize; i++)
                {
                    // Place an 'S' in each position down the column.
                    board[row - 1 + i][column - 1] = 'S';
                }
            }

            // The ship has been placed successfully.
            placed = true;
        }

        // If the placement is invalid, ask the player to try again.
        else
        {
            cout << "\nInvalid placement! Try again." << endl;
        }
    }
}

// CHECK WHETHER A SHIP CAN BE PLACED
//--------------------------------------------------------------------------------------------------------------------

bool checkPlacement(char board[rowamount][columnamount],
    int row, int column, char direction, int shipsize)
{
    // Make sure the starting row and column are between 1 and 10.
    // This prevents the program from accessing positions outside the array.
    if (row < 1 || row > 10 || column < 1 || column > 10)
    {
        return false;
    }

    // Make sure the player entered a valid direction.
    if (direction != 'H' && direction != 'h' &&
        direction != 'V' && direction != 'v')
    {
        return false;
    }

    // Check whether the ship fits horizontally.
    if (direction == 'H' || direction == 'h')
    {
        // If the last space would be beyond column 10, placement is invalid.
        if (column + shipsize - 1 > 10)
        {
            return false;
        }
    }

    // Check whether the ship fits vertically.
    else
    {
        // If the last space would be beyond row 10, placement is invalid.
        if (row + shipsize - 1 > 10)
        {
            return false;
        }
    }

    // Check every position the ship would occupy.
    // This prevents ships from overlapping one another.
    for (int i = 0; i < shipsize; i++)
    {
        // Check positions across the row for a horizontal ship.
        if (direction == 'H' || direction == 'h')
        {
            // If the position already contains an 'S',
            // another ship is already occupying that space.
            if (board[row - 1][column - 1 + i] == 'S')
            {
                return false;
            }
        }

        // Check positions down the column for a vertical ship.
        else
        {
            if (board[row - 1 + i][column - 1] == 'S')
            {
                return false;
            }
        }
    }

    // If all checks pass, the ship can be placed.
    return true;
}


// GENERATE RANDOM COORDINATES AND DIRECTION
//--------------------------------------------------------------------------------------------------------------------

void randomcoordinates(int& row, int& column, char& direction)
{
    // Generate a random row between 1 and 10.
    row = rand() % 10 + 1;

    // Generate a random column between 1 and 10.
    column = rand() % 10 + 1;

    // Generate either a horizontal or vertical direction.
    // rand() % 2 produces either 0 or 1.
    if (rand() % 2 == 0)
    {
        direction = 'H';
    }
    else
    {
        direction = 'V';
    }
}

// PLAYER'S TURN
//--------------------------------------------------------------------------------------------------------------------

void playerturn()
{
    int row;
    int column;

    // Keeps track of whether the player entered a valid attack location.
    bool validguess = false;

    // Continue asking for coordinates until a valid guess is entered.
    while (validguess == false)
    {
        cout << "\nEnter the row you want to attack: ";
        cin >> row;

        cout << "Enter the column you want to attack: ";
        cin >> column;

        // Check whether the coordinates are outside the board.
        if (row < 1 || row > 10 || column < 1 || column > 10)
        {
            cout << "\nInvalid coordinates! Enter numbers 1-10." << endl;
        }

        // Check whether the player has already attacked this position.
        // A position other than '~' means it has already been attacked.
        else if (playerguessboard[row - 1][column - 1] != '~')
        {
            cout << "\nYou already attacked that location! Try again." << endl;
        }

        // If both checks pass, the attack location is valid.
        else
        {
            validguess = true;
        }
    }

    // Check whether the computer has a ship at the selected location.
    if (checkhit(computerboard, row, column))
    {
        // Record an H on the player's attack board.
        playerguessboard[row - 1][column - 1] = 'H';

        cout << "\nDIRECT HIT! You hit a computer ship!" << endl;
    }

    // If there is no ship, the attack is a miss.
    else
    {
        // Record an M on the player's attack board.
        playerguessboard[row - 1][column - 1] = 'M';

        cout << "\nMISS! There was no ship there." << endl;
    }

    // Display how many successful hits the player has made.
    cout << "\nYour current hits: "
        << countHits(playerguessboard) << " / 17" << endl;
}

// COMPUTER'S TURN
//--------------------------------------------------------------------------------------------------------------------

void computerturn()
{
    int row;
    int column;
    char direction;

    // Keeps track of whether the computer has selected an unused location.
    bool validguess = false;

    // Generate random coordinates until an unused position is found.
    while (validguess == false)
    {
        randomcoordinates(row, column, direction);

        // Check whether the computer has already attacked this position.
        if (computerguessboard[row - 1][column - 1] == '~')
        {
            validguess = true;
        }
    }

    // Tell the player where the computer is attacking.
    cout << "\nThe computer attacks row " << row
        << ", column " << column << "!" << endl;

    // Check whether the player's board contains a ship at this location.
    if (checkhit(playerboard, row, column))
    {
        // Record a hit on the computer's attack board.
        computerguessboard[row - 1][column - 1] = 'H';

        cout << "\nThe computer HIT one of your ships!" << endl;
    }

    // If there is no ship at the location, it is a miss.
    else
    {
        // Record a miss on the computer's attack board.
        computerguessboard[row - 1][column - 1] = 'M';

        cout << "\nThe computer MISSED!" << endl;
    }

    // Display how many successful hits the computer has made.
    cout << "\nComputer's current hits: "
        << countHits(computerguessboard) << " / 17" << endl;
}

// CHECK WHETHER A GUESS HITS A SHIP
//--------------------------------------------------------------------------------------------------------------------

bool checkhit(char board[rowamount][columnamount], int row, int column)
{
    // Look at the board position selected by the player or computer.
    // Subtract 1 because array positions start at 0 instead of 1.
    if (board[row - 1][column - 1] == 'S')
    {
        // Return true if a ship is found at that position.
        return true;
    }

    // Return false if there is no ship at that position.
    else
    {
        return false;
    }
}

// COUNT THE NUMBER OF HITS
//--------------------------------------------------------------------------------------------------------------------

int countHits(char board[rowamount][columnamount])
{
    // Start the hit counter at zero.
    int hits = 0;

    // Go through every row of the board.
    for (int i = 0; i < rowamount; i++)
    {
        // Go through every column of the current row.
        for (int j = 0; j < columnamount; j++)
        {
            // Check whether the current position contains an H.
            if (board[i][j] == 'H')
            {
                // Add one to the hit counter.
                hits++;
            }
        }
    }

    // Return the total number of hits found on the board.
    return hits;
}
