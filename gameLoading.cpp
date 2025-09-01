#include "gameLoading.h"

// Processes key presses based on the current step and iteration.
void gameLoading::processKeyPresses(bool& hit)
{
    // Loop through steps while the current step is valid for the current iteration.
    while (steps.isNextStepOnIteration(numItration))
    {
        // Get the next step as a string.
        std::string getString = steps.popStep(numItration);

        // If the first character is not 'p' or null, process the key press.
        if (getString[0] != 'p' && getString[0] != '\0')
        {
            player.KeyPressed(getString[0]);
        }

        // If the second character is not 'p' or null, process the key press.
        if (getString[1] != 'p' && getString[1] != '\0')
        {
            player.KeyPressed(getString[1]);
        }

        // Check if the character corresponds to the hammer action, set the 'hit' flag if so.
        if (getString[1] == getCurrBoard().Hammer || getString[0] == getCurrBoard().Hammer)
        {
            hit = true;
        }
    }
}

// Handles the main menu logic, including starting a new game and loading necessary files.
bool gameLoading::menuGame()
{
    // Get the screen or file to be loaded.
    auto file = getScreen();

    try {
        // Try starting a new game and loading new files.
        if (startNewGame(file))
        {
            LoadNewFiles();
            return true; // Successfully started a new game.
        }
        return false; // Failed to start a new game.
    }
    catch (const std::runtime_error& e) {
        // If an error occurs, clear the board and print an error message.
        currBoard.clearBoard();
        currBoard.printCurrentBoard();
        gotoxy(0, 0);
        std::cerr << e.what() << std::endl; // Print the error message.
        // Handle the error (e.g., log it or notify the user).
        return false; // Return false to indicate failure.
    }
}

// Handles the player's death logic and moves to the next result if applicable.
void gameLoading::Dead()
{
    // Check if the current iteration matches the "next dead iteration" in the results.
    if (numItration == results.getNextDeadIteration())
    {
        results.goToNextResult(); // Move to the next result.
        freezegameCusDead(); // Freeze the game state due to the death.
        player.changeStatus(); // Change the player's status (e.g., dead or respawned).
    }
    else
    {
        // If the iteration doesn't match, indicate a mismatch in results.
        getCurrBoard().ResultsNotMatch();
        unmatching_result_found = true;
    }
}

// Loads necessary files for the game, including steps and results.
void gameLoading::LoadNewFiles()
{
    // Create and set the file name for the steps.
    createStepsFileName();

    // Load the steps from the file.
    steps = Steps::loadSteps(currentFile);

    // Further processing with the loaded steps (e.g., setting random seed).
    long random_seed = steps.getRandomSeed();
    srand(random_seed); // Set the random seed for game events.

    // Create and set the file name for the results.
    createResultsFileName();

    // Load the results from the file.
    results = Results::loadResults(currentFile);

    // Initialize iteration counter to 0.
    numItration = 0;
}

// Checks if the player has won and loads the next level if applicable.
bool gameLoading::Win()
{
    // Check if the current iteration is marked as finished in the results.
    if (results.isFinishedBy(numItration))
    {
        // If a next level is available, load it and continue.
        if (LoadNextLevel())
        {
            LoadNewFiles();
            return true;
        }
        else
        {
            // If no next level is available, check if the results match the score.
            if (results.isFinishedBy(numItration))
            {
                gotoxy(0, 0);
                // If results match, print a success message.
                if (results.score == getScore())
                {
                    printFinalGoodMsg();
                }
                else
                {
                    std::cout << "Results doesn't match."; // Results mismatch message.
                }
            }
            else
            {
                // If something went wrong, print an error message.
                gotoxy(0, 0);
                std::cout << "Something Wrong :/";
            }
            return false; // Game has not been won.
        }
    }
    else
    {
        // If the results don't match, indicate a mismatch.
        getCurrBoard().ResultsNotMatch();
        unmatching_result_found = true;
        return false; // Game has not been won.
    }
}

// Checks the results against the player's current status (e.g., hit by barrel, win/lose).
void gameLoading::checkResults(bool checkHitByBarrel, bool checkHitByGhost)
{
    // Check if the current iteration matches the next dead or win iteration in the results.
    if (results.getNextDeadIteration() == numItration || results.getNextWinIteration() == numItration)
    {
        // If the player is dead or has won, the results are valid.
        if ((checkHitByBarrel || checkHitByGhost) || player.isDead() || player.checkWin());
        else
        {
            // If the results don't match, indicate a mismatch.
            unmatching_result_found = true;
            currBoard.ResultsNotMatch();
        }
    }
}
