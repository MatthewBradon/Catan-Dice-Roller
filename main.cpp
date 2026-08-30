#include <iostream>
#include <string>
#include <vector>
#include <cmath>
#include <fstream>
#include <sstream>

#include <algorithm>
#include <unordered_map>

// Enum declarations first
enum class CommandType {
    Start,
    Stop,
    Exit,
    Help,
    Stats,
    DiceRoll,
    Invalid
};


enum class GameState {
    NotStarted,
    InProgress,
    Stopped
};



// Global variables
bool running = true;
GameState currentGameState = GameState::NotStarted;

std::vector<int> diceRollCount(11, 0);
std::vector<std::string> playerNames;
int totalRolls{0};
int numPlayers{0};

// Command vectors
std::vector<std::string>  helpCommands = {"help", "?", "h"};
std::vector<std::string>  startCommands = {"game start", "start"};
std::vector<std::string>  stopCommands = {"game stop", "stop"};
std::vector<std::string>  exitCommands = {"exit", "quit", "byebye"};
std::vector<std::string>  statsCommands = {"game stats", "stats"};
std::vector<std::string> diceRollCommands = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "11", "12"};

// Command maps
std::unordered_map<std::string, CommandType> commandMap = {
    {"game start", CommandType::Start},
    {"start", CommandType::Start},
    {"exit", CommandType::Exit},
    {"quit", CommandType::Exit},
    {"byebye", CommandType::Exit},
    {"help", CommandType::Help},
    {"?", CommandType::Help},
    {"h", CommandType::Help},
    {"game stats", CommandType::Stats},
    {"stats", CommandType::Stats}
};



std::unordered_map<std::string, CommandType> gameCommandMap = {
    {"game stop", CommandType::Stop},
    {"stop", CommandType::Stop},
    {"help", CommandType::Help},
    {"?", CommandType::Help},
    {"h", CommandType::Help},
    {"game stats", CommandType::Stats},
    {"stats", CommandType::Stats},
    {"2", CommandType::DiceRoll},
    {"3", CommandType::DiceRoll},
    {"4", CommandType::DiceRoll},
    {"5", CommandType::DiceRoll},
    {"6", CommandType::DiceRoll},
    {"7", CommandType::DiceRoll},
    {"8", CommandType::DiceRoll},
    {"9", CommandType::DiceRoll},
    {"10", CommandType::DiceRoll},
    {"11", CommandType::DiceRoll},
    {"12", CommandType::DiceRoll}
};

const double expectedPercentages[11] = {
    2.78,  // Roll 2: 1/36 * 100
    5.56,  // Roll 3: 2/36 * 100
    8.33,  // Roll 4: 3/36 * 100
    11.11, // Roll 5: 4/36 * 100
    13.89, // Roll 6: 5/36 * 100
    16.67, // Roll 7: 6/36 * 100
    13.89, // Roll 8: 5/36 * 100
    11.11, // Roll 9: 4/36 * 100
    8.33,  // Roll 10: 3/36 * 100
    5.56,  // Roll 11: 2/36 * 100
    2.78   // Roll 12: 1/36 * 100
};

void printCatanBoard() {
    std::cout << " $$$$$$\\   $$$$$$\\ $$$$$$$$\\  $$$$$$\\  $$\\   $$\\       $$$$$$$\\  $$$$$$\\  $$$$$$\\  $$$$$$$$\\       $$$$$$$\\   $$$$$$\\  $$\\       $$\\       $$$$$$$$\\ $$$$$$$$\\\n";
    std::cout << "$$  __$$\\ $$  __$$\\\\__$$  __|$$  __$$\\ $$$\\  $$ |      $$  __$$\\ \\_$$  _|$$  __$$\\ $$  _____|      $$  __$$\\ $$  __$$\\ $$ |      $$ |      $$  _____|$$  __$$\\\n";
    std::cout << "$$ /  \\__|$$ /  $$ |  $$ |   $$ /  $$ |$$$$\\ $$ |      $$ |  $$ |  $$ |  $$ /  \\__|$$ |            $$ |  $$ |$$ /  $$ |$$ |      $$ |      $$ |      $$ |  $$ |\n";
    std::cout << "$$ |      $$$$$$$$ |  $$ |   $$$$$$$$ |$$ $$\\$$ |      $$ |  $$ |  $$ |  $$ |      $$$$$\\          $$$$$$$  |$$ |  $$ |$$ |      $$ |      $$$$$\\    $$$$$$$  |\n";
    std::cout << "$$ |      $$  __$$ |  $$ |   $$  __$$ |$$ \\$$$$ |      $$ |  $$ |  $$ |  $$ |      $$  __|         $$  __$$< $$ |  $$ |$$ |      $$ |      $$  __|   $$  __$$< \n";
    std::cout << "$$ |  $$\\ $$ |  $$ |  $$ |   $$ |  $$ |$$ |\\$$$ |      $$ |  $$ |  $$ |  $$ |  $$\\ $$ |            $$ |  $$ |$$ |  $$ |$$ |      $$ |      $$ |      $$ |  $$ |\n";
    std::cout << "\\$$$$$$  |$$ |  $$ |  $$ |   $$ |  $$ |$$ | \\$$ |      $$$$$$$  |$$$$$$\\ \\$$$$$$  |$$$$$$$$\\       $$ |  $$ | $$$$$$  |$$$$$$$$\\ $$$$$$$$\\ $$$$$$$$\\ $$ |  $$ |\n";
    std::cout << " \\______/ \\__|  \\__|  \\__|   \\__|  \\__|\\__|  \\__|      \\_______/ \\______| \\______/ \\________|      \\__|  \\__| \\______/ \\________|\\________|\\________|\\__|  \\__|\n";
}

void printProgressBar(double percentage) {
    int bars = static_cast<int>(std::round(percentage)); // 1 bar per 1%
    std::cout << "[";
    for (int i = 0; i < bars; ++i) {
        std::cout << "#";
    }
    for (int i = bars; i < 20; ++i) {
        std::cout << " ";
    }
    std::cout << "] " << percentage << "%" << std::endl;
}

void printGameStats()
{
    std::cout << "\n=================== GAME STATS ===================" << std::endl;
    std::cout << "Total rolls: " << totalRolls << std::endl;

    if (numPlayers > 0) {
        std::cout << "Number of rounds played: " << static_cast<double>(totalRolls) / static_cast<double>(numPlayers) << std::endl;
    } else {
        std::cout << "Number of rounds played: 0" << std::endl;
    }

    std::cout << "\n--- Dice Roll Comparison (Actual vs Expected) ---" << std::endl;
    // Expected percentages for dice rolls 2-12
    
    for (size_t i = 0; i < diceRollCount.size(); i++)
    {
        int currentRollValue = i + 2;
        
        // Get standard mathematical probability distribution percentage
        double expectedPercentage = expectedPercentages[i];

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
}

void archiveGameStats()
{
    // Ask who won the game
    std::cout << "Enter the name of the winning player: ";
    std::string winner;
    std::getline(std::cin, winner);

    std::transform(winner.begin(), winner.end(), winner.begin(), ::toupper);

    // Write to CSV file
    std::ofstream csvFile("game_stats.csv", std::ios::app);
    if (csvFile.is_open()) {
        // Write header if file is empty
        csvFile << winner;
        for (int i = 0; i < 11; i++) {
            csvFile << "," << diceRollCount[i];
        }
        csvFile << "," << totalRolls;
        csvFile << "," << numPlayers;
        csvFile << "," << static_cast<double>(totalRolls) / static_cast<double>(numPlayers);
        csvFile << "\n";
        csvFile.close();
    } else {
        std::cout << "Unable to open file for writing." << std::endl;
    }
}

void printAllTimeStats()
{
    std::ifstream csvFile("game_stats.csv");
    if (!csvFile.is_open()) {
        std::cout << "No game stats available." << std::endl;
        return;
    }

    std::string line;
    std::cout << "\n=================== ALL-TIME GAME STATS ===================" << std::endl;
    
    // Count wins per player
    std::unordered_map<std::string, int> playerWins;
    int totalRollsAllTime = 0;
    int totalRoundsAllTime = 0;
    std::vector<int> diceRollCountAllTime(11, 0);
    
    while (std::getline(csvFile, line)) {
        if (line.empty()) continue;
        
        std::stringstream ss(line);
        std::string player;
        std::getline(ss, player, ',');
        
        // Count player wins
        playerWins[player]++;
        
        // Parse dice roll counts
        int rollCount;
        for (int i = 0; i < 11; i++) {
            std::string value;
            std::getline(ss, value, ',');
            if (!value.empty()) {
                rollCount = std::stoi(value);
                diceRollCountAllTime[i] += rollCount;
                totalRollsAllTime += rollCount;
            }
        }
        
        // Read remaining fields (totalRolls, numPlayers, rounds)
        std::string temp;
        std::getline(ss, temp, ',');  // totalRolls
        std::getline(ss, temp, ',');  // numPlayers
        std::getline(ss, temp);       // rounds
        
        if (!temp.empty()) {
            totalRoundsAllTime += std::stoi(temp);
        }
    }
    
    csvFile.close();
    
    // Print player wins sorted by count (descending)
    std::vector<std::pair<std::string, int>> sortedWins(playerWins.begin(), playerWins.end());
    std::sort(sortedWins.begin(), sortedWins.end(), [](const auto& a, const auto& b) {
        return a.second > b.second;
    });
    
    std::cout << "\nPlayer Wins (sorted by count):" << std::endl;
    for (const auto& pair : sortedWins) {
        std::cout << "  " << pair.first << ": " << pair.second << " wins" << std::endl;
    }
    
    // Print total stats
    std::cout << "\nTotal Rolls: " << totalRollsAllTime << std::endl;
    std::cout << "Total Rounds Played: " << totalRoundsAllTime << std::endl;
    
    // Print cumulative dice roll statistics (similar to printGameStats)
    std::cout << "\n--- Cumulative Dice Roll Statistics ---" << std::endl;
    
    for (size_t i = 0; i < diceRollCountAllTime.size(); i++)
    {
        int currentRollValue = i + 2;
        
        // Get standard mathematical probability distribution percentage
        double expectedPercentage = expectedPercentages[i];

        // Calculate ongoing custom percentage match
        double actualPercentage = 0.0;
        if (totalRollsAllTime > 0) {
            actualPercentage = (static_cast<double>(diceRollCountAllTime[i]) / static_cast<double>(totalRollsAllTime)) * 100.0;
        }

        // Clean alignment formatting trick for single-digit vs double-digit numbers
        std::string spacing = (currentRollValue < 10) ? "  " : " ";

        std::cout << "Roll " << currentRollValue << spacing << "-> Count: " << diceRollCountAllTime[i] << std::endl;
        std::cout << "        Actual:   ";
        printProgressBar(actualPercentage);
        std::cout << "        Expected: ";
        printProgressBar(expectedPercentage);
        std::cout << "-------------------------------------------------------" << std::endl;
    }
}

void printHelp()
{
    if (currentGameState == GameState::NotStarted) {
        std::cout << "Available commands:\n";
        std::cout << "  game start - Start a new game\n";
        std::cout << "  game stats - Show current game statistics\n";
        std::cout << "  exit       - Exit the program\n";
        std::cout << "  help       - Show this help message\n";
    } else {
        std::cout << "Game is currently running. Available commands:\n";
        std::cout << "  game stop  - Stop the current game and show stats\n";
        std::cout << "  game stats - Show current game statistics\n";
        std::cout << "  exit       - Exit the program\n";
        std::cout << "  help       - Show this help message\n";
    }
}

CommandType getCommandType(const std::string& input) {
    const auto& currentCommandMap = (currentGameState == GameState::InProgress) ? gameCommandMap : commandMap;
    
    // Check if the input matches any of the command vectors in the map
    for (const auto& pair : currentCommandMap) {
        const auto& commands = pair.first;
        if (commands == input) {
            return pair.second;
        }
    }
    
    return CommandType::Invalid;
}

void handleCommand(const std::string& input)
{    
    switch (getCommandType(input))
    {
        case CommandType::Start:
        {
            std::cout << "Enter number of players: ";
            std::string playerInput;
            std::getline(std::cin, playerInput);
            try {
                numPlayers = std::stoi(playerInput);
                if (numPlayers <= 0) {
                    std::cout << "Player count must be greater than 0." << std::endl;
                } else {
                    std::cout << "Game started! (type 'help' to see available commands)" << std::endl;
                    currentGameState = GameState::InProgress;
                }
            } catch (...) {
                std::cout << "Invalid input." << std::endl;
            }
            break;
        }
        case CommandType::Exit:
        {
            std::cout << "Exiting the program." << std::endl;
            running = false;
            break;
        }
        case CommandType::Help:
        {
            printHelp();
            break;
        }
        case CommandType::Stats:
        {
            printAllTimeStats();
            break;
        }
        case CommandType::Invalid:
        default:
        {
            std::cout << "Invalid command. Use help for a list of available commands." << std::endl;
            break;
        }
    }
}


void gameLoop()
{
    while (running)
    {
        if (currentGameState == GameState::Stopped)
        {
            printAllTimeStats();
            currentGameState = GameState::NotStarted;
            totalRolls = 0;
            diceRollCount.assign(11, 0);
            numPlayers = 0;
        }
        else if (currentGameState == GameState::NotStarted)
        {
            std::cout << "Enter command (type 'help' for available commands): ";
            std::string input;
            std::getline(std::cin, input);
            handleCommand(input);
        }
        else if (currentGameState == GameState::InProgress) 
        {
            std::cout << "Enter turn dice roll (2-12): ";
            std::string input;
            std::getline(std::cin, input);

            CommandType cmd = getCommandType(input);

            if (cmd == CommandType::Stop)
            {
                archiveGameStats();
                currentGameState = GameState::Stopped;
            }
            else if (cmd == CommandType::Help)
            {
                printHelp();
            }
            else if (cmd == CommandType::Stats)
            {
                printGameStats();
            }
            else if (cmd == CommandType::DiceRoll) 
            {

                totalRolls++;
                diceRollCount[std::stoi(input) - 2]++;
            }
            else
            {
                std::cout << "Invalid command. Use help for a list of available commands." << std::endl;
            }
        }
    }
}

int main()
{
    running = true;

    printCatanBoard();
    
    gameLoop();
    
    return 0;
}
