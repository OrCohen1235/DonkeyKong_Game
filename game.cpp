#include "game.h"
#include <thread>
#include <typeinfo>
#include "gameLoading.h"

// Main game loop: manages the flow of the game, checking for win conditions, processing user input, and updating the game state.
void game::run()
{
    hideCursor();

    // Load the screen files for the game (e.g., levels, UI elements).
    if (!currBoard.loadScreenFiles())
    {
        return;
    }

    point ExplodeMe;
    bool hasExplode = false;
    bool checkHitByBarrel = false;
    bool checkHitByGhost = false;
    bool hit = false;
    bool canStart = false;

    // Display menu and start a new game if the player selects 'start'.
    canStart = menuGame();

    while (player.NumLives() > 0 && canStart && !unmatching_result_found)
    {
        printLegend(); // Display game legend (e.g., score, lives)
        gettingReadyToPlay(); // Initialize game setup

        char PressedKey = 's';
        bool printHammer = true;
        freezeGameOnStart(); // Freeze the game momentarily on start

        while (!player.isDead() && !unmatching_result_found) // Loop as long as player is alive and no error occurs
        {
            // Check if the player has picked up the hammer and update the game state accordingly
            if (player.checkHammer() && printHammer)
            {
                printHammer = false;
                printLegend(); // Update legend to show hammer status
            }

            // Check if the player has won the current stage
            if (player.checkWin())
            {
                increaseScore(); // Increase the player's score when they win
                if (isSave)
                {
                    results.addResult(numItration, Results::Finished); // Save the result if necessary
                    saveFiles(); // Save game progress
                }
                canStart = Win(); // Handle game win and decide whether to continue
                if (!canStart)
                {
                    break;
                }
            }

            numItration++; // Increment iteration counter for each loop
            spawnBarrel(numItration); // Spawn new barrels based on the iteration count
            processKeyPresses(hit); // Process any key presses (e.g., player actions)

            eraseGameObjects(); // Erase any game objects from the screen
            if (hit)
            {
                handleHit(hit); // Handle collision detection and player actions
            }

            player.move(); // Move the player

            // If the player hasn't won yet, update the game objects (ghosts, barrels)
            if (!player.checkWin())
            {
                checkHitByGhost = arrGhosts.MoveGhosts(player.getPosition(), player.getPosition() - player.getDirection());
                checkHitByBarrel = arrBarrels.updateBarrels(player.getPosition(), player.getPosition() - player.getDirection(), &ExplodeMe);
            }

            // If the current game is of type 'gameLoading', check results
            if (typeid(*this) == typeid(gameLoading))
            {
                auto* gameLoad = dynamic_cast<gameLoading*>(this);
                gameLoad->checkResults(checkHitByBarrel, checkHitByGhost);
                if (unmatching_result_found)
                {
                    break;
                }
            }

            // Handle explosion animations and remove old explosions
            if (hasExplode)
            {
                eraseExplosion(ExplodeMe);
                ExplodeMe.setPos(0, 0);
                hasExplode = false;
            }

            // If a barrel needs to explode, handle the explosion animation
            if (ExplodeMe.getX() != 0 && ExplodeMe.getY() != 0)
            {
                drawExplosion(ExplodeMe); // Draw the explosion
                player.draw(); // Redraw player
                hasExplode = true;
            }

            // If the player is hit or dead, handle the death process
            if ((checkHitByBarrel || checkHitByGhost) || player.isDead())
            {
                Dead(); // Process player death
            }
            else
            {
                // If the player is still alive, draw game objects on screen
                if (!player.checkWin())
                {
                    drawGameObjects();
                }
            }
        }

        // If the player has more stages to play, load the next stage
        if (checkExistFile && !unmatching_result_found)
        {
            stillHasMoreStages(canStart);
        }
    }
}

// Saves the current game progress to files
void game::saveFiles()
{
    createResultsFileName();
    results.updateScoreToFile(score);
    results.saveResults(currentFile); // Save game results to file
    results.makeEmptyList(); // Clear the results list
    createStepsFileName();
    steps.saveSteps(currentFile); // Save game steps to file
    steps.makeEmptyList(); // Clear the steps list
    numItration = 0; // Reset iteration counter
}

// Handles the player's death process
void game::Dead()
{
    if (isSave)
    {
        results.addResult(numItration, Results::Dead); // Record the player's death in results
    }
    freezegameCusDead(); // Freeze the game during death sequence
    player.changeStatus(); // Change player status to "dead"
}

// If the player still has more stages, set up for the next stage
void game::stillHasMoreStages(bool& canStart)
{
    if (player.NumLives() != 0)
    {
        player.getBackTolife(); // Revive the player if they still have lives
    }

    reset(currBoard); // Reset the current board to its initial state
    gotoxy(0, 0); // Reset cursor position

    // If the player is dead or has no lives left, show the game over screen
    if (player.isDead() || player.NumLives() == 0)
    {
        if (isSave)
        {
            saveFiles(); // Save the game state if needed
        }

        if (typeid(*this) == typeid(game))
        {
            currBoard.printBoard(currBoard.GAMEOVER); // Show "Game Over" screen
            score = 0; // Reset score
            screenNumber = 0; // Reset screen number
            printLegend(); // Print legend with score and lives
            Sleep(1000); // Pause for a brief moment
            canStart = menuGame(); // Go to the menu for a new game
        }
        else
        {
            // Handle results if the game is of type gameLoading
            if (results.isFinishedBy(numItration))
            {
                gotoxy(0, 0);
                if (this->results.score == score)
                    printFinalGoodMsg(); // Print final success message
                else
                    std::cout << "Results score doesn't match:"; // Show mismatch message
            }
            else
            {
                gotoxy(0, 0);
                std::cout << "Something went wrong :/"; // Show error message
            }
        }
    }
}

// Erases the game objects (ghosts, barrels) from the screen
void game::eraseGameObjects()
{
    if (!isSilent)
    {
        arrGhosts.eraseGhosts();
        arrBarrels.eraseBarrels(); // Erase barrels and ghosts
        player.drawback(); // Redraw player background
    }
}

// Draws the game objects (player, barrels, ghosts) on the screen
void game::drawGameObjects()
{
    if (!isSilent)
    {
        player.draw(); // Draw player
        arrBarrels.drawBarrels(); // Draw barrels
        arrGhosts.drawGhosts(); // Draw ghosts
        Sleep(200); // Add a small delay for smoother animation
    }
}

// Handles the player's hammer action, checking for kills and updating game objects
void game::handleHit(bool& hit)
{
    if (player.checkHammer())
    {
        if (!isSilent)
        {
            HammerAnimation(); // Play hammer animation
        }
        arrGhosts.killGhosts(player.getPosition(), player.getDirection(), &score); // Kill ghosts in the player's path
        arrBarrels.killBarrels(player.getPosition(), player.getDirection(), &score); // Kill barrels in the player's path
        if (!isSilent)
            printLegend(); // Update the legend (score, lives, etc.)
    }
    hit = false; // Reset hit status
}

// Spawns a new barrel at regular intervals
void game::spawnBarrel(int count)
{
    if (count % BARREL_SPAWN_RATE == 0)
    {
        arrBarrels.addBarrel(); // Add a new barrel to the game
    }
}

// Processes key presses, handling movement and special actions like hammer usage
void game::processKeyPresses(bool& hit)
{
    int keyPressCount = 0;
    std::string str = "  ";
    bool isValidMove = false;

    // Loop to process up to 2 key presses
    while (_kbhit() && keyPressCount < 2)
    {
        char pressedKey = _getch(); // Get the pressed key

        // Check for special keys (e.g., ESC to freeze game)
        if (pressedKey == ESC)
        {
            freezegame(); // Freeze the game if ESC is pressed
        }
        else if (pressedKey == 'p')
        {
            hit = true; // Mark that the hammer was pressed
            if (str[0] == ' ')
            {
                str[0] = pressedKey; // Record the 'p' key for hammer action
            }
            else
            {
                str[1] = pressedKey; // Store the second key if needed
            }
        }
        else
        {
            isValidMove = player.KeyPressed(pressedKey); // Handle movement commands
            if (isValidMove && str[0] == ' ')
            {
                str[0] = pressedKey;
            }
            else if (isValidMove && str[1] == ' ')
            {
                str[1] = pressedKey;
            }
        }
        keyPressCount++; // Increment key press count
    }

    // Add the recorded steps for the iteration
    if (str[0] != ' ')
    {
        steps.addStep(numItration, str, isSave); // Record the first key press
    }
    else if (str[1] != ' ')
    {
        str[0] = str[1]; // Move the second key press to the first slot if needed
        steps.addStep(numItration, str, isSave); // Record the step
    }
}

// Returns the file for the current screen (level or stage)
const std::string& game::getScreen()
{
    const std::vector<std::string>& screenFilesNames = *currBoard.getScreenFiles(); // Get screen file names

    if (screenNumber < screenFilesNames.size()) // If a valid screen exists
    {
        const std::string& file = screenFilesNames[screenNumber]; // Return the current screen file
        checkExistFile = true; // Indicate that the file exists
        currentFile = screenFilesNames[screenNumber]; // Update current file reference
        return file; // Return the screen file name
    }

    // Return an empty string if no more screens are available
    static const std::string empty = "";
    checkExistFile = false;
    return empty;
}

// Reset the current board and prepare for the next stage
void game::reset(board currBoard)
{
    currBoard.printBoard(currBoard.FAIL); // Display fail screen
    gotoxy(currBoard.getLegenedPos().getX(), currBoard.getLegenedPos().getY());
    if (!isSilent)
    {
        std::cout << "Lives remaining: " << player.NumLives();
        Sleep(1000);
    }
    currBoard.turnOFFHammerFlag(); // Turn off hammer flag
    currBoard.printCurrentBoard(); // Reset current board display
}

// Freeze the game and wait for ESC to be pressed to unfreeze
void game::freezegame()
{
    gotoxy(0, 0);
    currBoard.printBoard(currBoard.PAUSE); // Show pause screen
    while (_getch() != ESC); // Wait for ESC key to resume
    currBoard.printBoard(currBoard.PAUSE); // Clear pause screen
    gotoxy(0, 0); // Reset cursor position
}

void game::freezegameCusDead() // Freeze game and show to the player he died.
{
    for (int i = 0; i < 5; i++)
    {
        player.draw();
        Sleep(50);
        player.erase();
        Sleep(50);
    }
    gotoxy(0,0);
    currBoard.printBoard(currBoard.FAIL);
    if (typeid(*this) != typeid(gameLoading))
    {
        while (_getch() != '1')
        {

        }
    }

}
void game::freezeGameOnStart()
{
    for (int i = 0; i < 5; i++)
    {
        player.draw();
        Sleep(50);
        player.erase();
        Sleep(50);
    }
}
bool game::Win() // Changing the game if the player won.
{
    currBoard.printBoard(currBoard.VICTORY);
    printLegend();
    if (isSave)
    {
        results.updateScoreToFile(score);
    }
    char pressedKey = _getch();
    while (pressedKey != 'N' && pressedKey != 'n')
    {
        pressedKey = _getch();
    }
    return LoadNextLevel();
}
// Preaparing the game to play
void game::gettingReadyToPlay()
{
    printLegend();
    player.setArr();
    player.setPos();
    player.cancelHammer();
    currBoard.turnOFFHammerFlag();
    arrBarrels.resetBarrels();
    arrGhosts.resetGhosts();
    arrGhosts.CreateGhosts(&currBoard);
} 
void game::increaseScore()
{
    // Randomize the points for the score increase
    int randomPoints = enemy::getRandomNumber(300,500);  // Random number between 300 and 500
    int targetScore = score + randomPoints;  // Target score after the increase
    int increment = (targetScore - score) / 10;  // Divide into 10 increments

    // Increase the score in small steps for animation effect
    for (int i = 0; i < 10; ++i)
    {
        score += increment;  // Increase the score incrementally
        printLegend();        // Redraw the legend with the updated score
        Sleep(50);            // Short delay to show the score change on the screen
    }

    // Ensure the final score matches the target
    score = targetScore;
    printLegend();  // Redraw the legend to show the final score
}

void game::printLegend()
{
    if (!isSilent) // Only print if the game is not in silent mode
    {
        // Print the current player's lives at the designated legend position
        gotoxy(currBoard.getLegenedPos().getX(), currBoard.getLegenedPos().getY());
        std::cout << "Lives:" << player.NumLives();

        // Print the current score below the lives
        gotoxy(currBoard.getLegenedPos().getX(), currBoard.getLegenedPos().getY() + 1);
        std::cout << "Score:" << score;

        // Print whether the hammer is on or off
        gotoxy(currBoard.getLegenedPos().getX(), currBoard.getLegenedPos().getY() + 2);
        if (player.checkHammer())
        {
            std::cout << "Hammer is ***ON***";
        }
        else
        {
            std::cout << "Hammer is OFF:";
        }
    }
}

bool game::menuGame() {
    currBoard.printBoard(currBoard.MENU); // Display the main menu
    auto file = getScreen(); // Get the first screen file
    char pressedKey = _getch(); // Wait for user input

    while (pressedKey) {
        switch (pressedKey) {
        case '1':
            return startNewGame(file); // Start a new game if '1' is pressed
            break;

        case '2':
            if (chooseStage()) // Allow the user to choose a stage
            {
                return true;
            }
            break;

        case '8':
            showInstructions(); // Show instructions if '8' is pressed
            break;

        case '9':
            exitGame(); // Exit the game if '9' is pressed
            return false;

        default:
            break; // Handle invalid input
        }

        pressedKey = _getch();  // Wait for the next input
    }

    return false; // Return false if no valid option is selected
}

bool game::startNewGame(const std::string& file) {
    long random_seed = static_cast<long>(std::chrono::system_clock::now().time_since_epoch().count());
    steps.setRandomSeed(random_seed); // Set a random seed for the steps
    if (typeid(*this) != typeid(gameLoading)) // If it's not a game loading, set the seed for save
    {
        if (isSave)
        {
            steps.setRandomSeed(random_seed);
        }
    }
    srand(random_seed); // Set the seed for random functions
    if (checkExistFile && currBoard.setBoard(file)) {
        currBoard.printCurrentBoard(); // Print the current board
        player.restartLife(); // Reset the player's life
        player.getBackTolife(); // Revive the player
        return true; // Start the game successfully
    }
    showError("Can't open the file or missing data"); // Show error if file can't be opened
    return false;
}

bool game::chooseStage() {
    currBoard.printAvailableBoards(); // Display available boards for the user to choose from
    char numScreen = _getch(); // Wait for user input
    while (numScreen >= '0' && numScreen <= '9') {
        screenNumber = numScreen - '0'; // Convert the input to screen number
        auto file = getScreen(); // Get the file for the chosen screen

        if (checkExistFile && currBoard.setBoard(file)) {
            currBoard.printCurrentBoard(); // Print the selected board
            player.restartLife(); // Reset the player's life
            player.getBackTolife(); // Revive the player
            return true;
        }
        else {
            showError("No Available Stage"); // Show error if the stage is unavailable
            numScreen = _getch(); // Wait for a valid input
        }
    }
    currBoard.printBoard(board::MENU); // Return to the menu if invalid input is given
    return false;
}

void game::showError(const std::string& message) {
    gotoxy(0, 0);
    std::cout << message; // Display the error message
}

void game::showInstructions() {
    currBoard.printBoard(currBoard.INSTRUCTIONS); // Show instructions screen
    while (_getch() != 27);  // Wait for ESC to return to menu
    currBoard.printBoard(currBoard.MENU); // Return to the menu
}

void game::exitGame() {
    gotoxy(0, 0);
    std::cout << "Exiting game..."; // Display exit message
}

void game::drawExplosion(point posToExplode) // Draw the explosion at the given position
{
    int radius = 2; // Radius of the explosion
    point newp;
    for (int dx = -radius; dx <= radius; dx++) {
        for (int dy = -radius; dy <= radius; dy++) {
            int x = posToExplode.getX() + dx;
            int y = posToExplode.getY() + dy;
            newp.setPos(x, y);
            char check = currBoard.getCharfromBoard(newp); // Check the character at the given position
            if (check == ' ')
            {
                draw1('B', x, y); // Draw the explosion symbol
            }
        }
    }
}

bool game::LoadNextLevel() {
    long random_seed = static_cast<long>(std::chrono::system_clock::now().time_since_epoch().count());
    steps.setRandomSeed(random_seed); // Set a random seed for the steps
    if (isSave)
    {
        steps.setRandomSeed(random_seed);
    }
    srand(random_seed); // Set the seed for random functions
    currBoard.clearBoard(); // Clear the current board
    screenNumber++; // Increment the screen number
    while (!currBoard.setBoard(getScreen()) && screenNumber < currBoard.getNumScreensAvailable())
    {
        screenNumber++; // Continue until a valid board is found
    }
    if (checkExistFile)
    {
        gettingReadyToPlay(); // Prepare for the next level
        currBoard.printCurrentBoard(); // Print the new board
        printLegend(); // Print the legend (score, lives, etc.)
        player.swapWin(); // Update the player's win status
        return true;
    }
    currBoard.printBoard(currBoard.GAMEOVER); // Show game over screen if no valid level is found
    return false;
}

void game::eraseExplosion(point posToExplode) {
    int radius = 2; // Radius of the explosion
    point newp;
    for (int dx = -radius; dx <= radius; dx++) {
        for (int dy = -radius; dy <= radius; dy++) {
            int x = posToExplode.getX() + dx;
            int y = posToExplode.getY() + dy;
            newp.setPos(x, y);
            draw1(currBoard.getCharfromBoard(newp), x, y); // Erase the explosion by redrawing the original board
        }
    }
}

void game::HammerAnimation()
{
    double x = player.getPosition().getX();
    double y = player.getPosition().getY();
    double newX = player.getPosition().getX() + player.getDirection().getX() * 2;  // Move 2 steps ahead

    // Animation loop - move until x reaches newX (with a step size that makes sense)
    while ((player.getDirection().getX() > 0 && x < newX) || (player.getDirection().getX() < 0 && x > newX))
    {
        // Erase the previous position by printing a space
        gotoxy(static_cast<int>(x), static_cast<int>(y));
        std::cout << ' ';  // Clear the previous 'p'

        // Update x position of the hammer
        x += player.getDirection().getX() * 0.5;  // Move the hammer by a step in the x-direction

        // Draw the hammer at the new position
        gotoxy(static_cast<int>(x), static_cast<int>(y));
        std::cout << 'p';  // Draw the hammer

        // Delay to make the animation visible
        std::this_thread::sleep_for(std::chrono::milliseconds(50));  // Adjust the delay as needed
    }

    // Optionally clear the final position of the hammer after animation is done (this step can be omitted if not needed)
    gotoxy(static_cast<int>(x), static_cast<int>(y));
    std::cout << ' ';
}
void game::printFinalGoodMsg()
{
    gotoxy(0, 0);
    std::cout << "Player has reached to end." << std::endl;
    std::cout << "Working succecfully." << std::endl;
    std::cout << "Final score: " << results.score;
}

