#include <iostream>
#include <string>
#include <vector>
#include <cmath> // For std::round

void printCatanBoard() {
    std::cout << R"(
 $$$$$$\   $$$$$$\ $$$$$$$$\  $$$$$$\  $$\   $$\       $$$$$$$\  $$$$$$\  $$$$$$\  $$$$$$$$\       $$$$$$$\   $$$$$$\  $$\       $$\       $$$$$$$$\ $$$$$$$\  
$$  __$$\ $$  __$$\\__$$  __|$$  __$$\ $$$\  $$ |      $$  __$$\ \_$$  _|$$  __$$\ $$  _____|      $$  __$$\ $$  __$$\ $$ |      $$ |      $$  _____|$$  __$$\ 
$$ /  \__|$$ /  $$ |  $$ |   $$ /  $$ |$$$$\ $$ |      $$ |  $$ |  $$ |  $$ /  \__|$$ |            $$ |  $$ |$$ /  $$ |$$ |      $$ |      $$ |      $$ |  $$ |
$$ |      $$$$$$$$ |  $$ |   $$$$$$$$ |$$ $$\$$ |      $$ |  $$ |  $$ |  $$ |      $$$$$\          $$$$$$$  |$$ |  $$ |$$ |      $$ |      $$$$$\    $$$$$$$  |
$$ |      $$  __$$ |  $$ |   $$  __$$ |$$ \$$$$ |      $$ |  $$ |  $$ |  $$ |      $$  __|         $$  __$$< $$ |  $$ |$$ |      $$ |      $$  __|   $$  __$$< 
$$ |  $$\ $$ |  $$ |  $$ |   $$ |  $$ |$$ |\$$$ |      $$ |  $$ |  $$ |  $$ |  $$\ $$ |            $$ |  $$ |$$ |  $$ |$$ |      $$ |      $$ |      $$ |  $$ |
\$$$$$$  |$$ |  $$ |  $$ |   $$ |  $$ |$$ | \$$ |      $$$$$$$  |$$$$$$\ \$$$$$$  |$$$$$$$$\       $$ |  $$ | $$$$$$  |$$$$$$$$\ $$$$$$$$\ $$$$$$$$\ $$ |  $$ |
 \______/ \__|  \__|  \__|   \__|  \__|\__|  \__|      \_______/ \______| \______/ \________|      \__|  \__| \______/ \________|\________|\________|\__|  \__|                                                                                                                                                                                                                                                                                                                    
    )" << std::endl;
}

// Helper function to render a clear visual bar chart indicator
void printProgressBar(double percentage) {
    int bars = static_cast<int>(std::round(percentage)); // 1 bar per 1%
    std::cout << "[";
    for (int i = 0; i < bars; ++i) {
        std::cout << "#";
    }
    for (int i = bars; i < 20; ++i) { // Graph boundary maximum size
        std::cout << " ";
    }
    std::cout << "] " << percentage << "%" << std::endl;
}

int main()
{
    bool running = true;
    bool gameStarted = false;
    bool gameStopped = false;

    std::vector<int> diceRollCount(11, 0); 
    int totalRolls{0};
    int numPlayers{0};

    printCatanBoard();
    while (running)
    {
        if (gameStopped)
        {
            std::cout << "\n=================== GAME OVER STATS ===================" << std::endl;
            std::cout << "Total rolls: " << totalRolls << std::endl;
            
            if (numPlayers > 0) {
                std::cout << "Number of rounds played: " << static_cast<double>(totalRolls) / static_cast<double>(numPlayers) << std::endl;
            } else {
                std::cout << "Number of rounds played: 0" << std::endl;
            }

            std::cout << "\n--- Dice Roll Comparison (Actual vs Expected) ---" << std::endl;
            for (size_t i = 0; i < diceRollCount.size(); i++)
            {
                int currentRollValue = i + 2;
                
                // Get standard mathematical probability distribution percentage
                double expectedPercentage = 0.0;
                if (i == 0 || i == 10)      expectedPercentage = (1.0 / 36.0) * 100.0;
                else if (i == 1 || i == 9)  expectedPercentage = (2.0 / 36.0) * 100.0;
                else if (i == 2 || i == 8)  expectedPercentage = (3.0 / 36.0) * 100.0;
                else if (i == 3 || i == 7)  expectedPercentage = (4.0 / 36.0) * 100.0;
                else if (i == 4 || i == 6)  expectedPercentage = (5.0 / 36.0) * 100.0;
                else if (i == 5)            expectedPercentage = (6.0 / 36.0) * 100.0;

                // Calculate ongoing custom percentage match
                double actualPercentage = 0.0;
                if (totalRolls > 0) {
                    actualPercentage = (static_cast<double>(diceRollCount[i]) / static_cast<double>(totalRolls)) * 100.0;
                }

                // Clean alignment formatting trick for single-digit vs double-digit numbers
                std::string spacing = (currentRollValue < 10) ? "  " : " ";

                std::cout << "Roll " << currentRollValue << spacing << "-> Count: " << diceRollCount[i] << std::endl;
                std::cout << "        Actual:   ";
                printProgressBar(actualPercentage);
                std::cout << "        Expected: ";
                printProgressBar(expectedPercentage);
                std::cout << "-------------------------------------------------------" << std::endl;
            }

            // Reset game state
            gameStopped = false;
            gameStarted = false;
            totalRolls = 0;
            diceRollCount.assign(11, 0);
            numPlayers = 0;
        }

        std::string input;
        
        if (!gameStarted) {
            std::cout << "\nEnter a command (game start / exit): ";
            std::getline(std::cin, input);

            if (input == "game start")
            {
                std::cout << "Enter number of players: ";
                std::getline(std::cin, input);
                try {
                    numPlayers = std::stoi(input);
                    if (numPlayers <= 0) {
                        std::cout << "Player count must be greater than 0." << std::endl;
                    } else {
                        std::cout << "Game started! (type 'game stop' to stop)" << std::endl;
                        gameStarted = true;
                    }
                } catch (...) {
                    std::cout << "Invalid input. Please enter a valid number." << std::endl;
                }
            }
            else if (input == "exit")
            {
                std::cout << "Exiting the program." << std::endl;
                running = false;
            }
            else if (input == "game stop")
            {
                std::cout << "Game not started yet. Please start the game first." << std::endl;
            } 
            else
            {
                std::cout << "Invalid command. Please try again." << std::endl;
            }
        } 
        else 
        {
            std::cout << "Enter round dice roll (2-12) or 'game stop': ";
            std::getline(std::cin, input);

            if (input == "game stop") {
                gameStarted = false;
                gameStopped = true;
            } 
            else {
                try {
                    int roll = std::stoi(input);
                    if (roll >= 2 && roll <= 12)
                    {
                        totalRolls++;
                        diceRollCount[roll - 2]++;
                    }
                    else
                    {
                        std::cout << "Invalid roll! Must be between 2 and 12." << std::endl;
                    }
                } catch (...) {
                    std::cout << "Invalid input. Enter a number (2-12) or 'game stop'." << std::endl;
                }
            }
        }
    }
    
    return 0;
}
