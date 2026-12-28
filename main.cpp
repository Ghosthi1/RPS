#include <iostream>
#include <string>
#include <random>
#include <tuple>
#include <unordered_map>
#include <sstream>
#include <array>

/// One glyph = 5 rows of text, all the same width.
using Glyph = std::array<std::string, 5>;

/// Block font: each character maps to its 5-row ASCII art.
const std::unordered_map<char, Glyph> FONT = {
    {'D', {"#### ", "#   #", "#   #", "#   #", "#### "}},
    {'C', {" ####", "#    ", "#    ", "#    ", " ####"}},
    {'K', {"#   #", "#  # ", "###  ", "#  # ", "#   #"}},
    {'R', {"#### ", "#   #", "#### ", "#  # ", "#   #"}},
    {'F', {"#####", "#    ", "#### ", "#    ", "#    "}},
    {'B', {"#### ", "#   #", "#### ", "#   #", "#### "}},
    {'A', {" ### ", "#   #", "#####", "#   #", "#   #"}},
    {'E', {"#####", "#    ", "#### ", "#    ", "#####"}},
    {'G', {" ####", "#    ", "#  ##", "#   #", " ### "}},
    {'H', {"#   #", "#   #", "#####", "#   #", "#   #"}},
    {'I', {"#####", "  #  ", "  #  ", "  #  ", "#####"}},
    {'L', {"#    ", "#    ", "#    ", "#    ", "#####"}},
    {'M', {"#   #", "## ##", "# # #", "#   #", "#   #"}},
    {'N', {"#   #", "##  #", "# # #", "#  ##", "#   #"}},
    {'O', {" ### ", "#   #", "#   #", "#   #", " ### "}},
    {'P', {"#### ", "#   #", "#### ", "#    ", "#    "}},
    {'S', {" ####", "#    ", " ### ", "    #", "#### "}},
    {'T', {"#####", "  #  ", "  #  ", "  #  ", "  #  "}},
    {'U', {"#   #", "#   #", "#   #", "#   #", " ### "}},
    {'W', {"#   #", "#   #", "# # #", "## ##", "#   #"}},
    {'Y', {"#   #", " # # ", "  #  ", "  #  ", "  #  "}},

    {'0', {" ### ", "#  ##", "# # #", "##  #", " ### "}},
    {'1', {"  #  ", " ##  ", "  #  ", "  #  ", " ### "}},
    {'2', {" ### ", "#   #", "  ## ", " #   ", "#####"}},
    {'3', {"#### ", "    #", " ### ", "    #", "#### "}},
    {'4', {"#   #", "#   #", "#####", "    #", "    #"}},
    {'5', {"#####", "#    ", "#### ", "    #", "#### "}},
    {'6', {" ### ", "#    ", "#### ", "#   #", " ### "}},
    {'7', {"#####", "    #", "   # ", "  #  ", "  #  "}},
    {'8', {" ### ", "#   #", " ### ", "#   #", " ### "}},
    {'9', {" ### ", "#   #", " ####", "    #", " ### "}},

    {'?', {" ### ", "#   #", "  ## ", "     ", "  #  "}},
    {'!', {"  #  ", "  #  ", "  #  ", "     ", "  #  "}},
    {' ', {"   ", "   ", "   ", "   ", "   "}},
};

/// Renders one line of text as a 5-row banner. Unknown characters are skipped.
std::string banner_line(const std::string &text) {
    std::array<std::string, 5> rows;

    for (char c: text) {
        auto it = FONT.find(static_cast<char>(std::toupper(static_cast<unsigned char>(c))));
        if (it == FONT.end()) continue;

        for (int r = 0; r < 5; r++) {
            rows[r] += it->second[r] + " "; // 1-column gap between letters
        }
    }

    std::string out;
    for (const auto &row: rows) out += row + "\n";
    return out;
}

/// Renders text as a banner. Use '\n' in the text to split it over several lines.
std::string banner(const std::string &text) {
    std::istringstream lines(text);
    std::string line, out;

    while (std::getline(lines, line)) {
        out += banner_line(line) + "\n";
    }
    return out;
}

/// Randomly selects a number between 1..3 to decide the opponents next move. 1 -> rock , 2 -> paper , 3 -> scissors.
static int opponent_rand() {
    static std::minstd_rand rng(std::random_device{}()); // create + seed once
    std::uniform_int_distribution<int> dist(1, 3); // 1..3
    return dist(rng);
}

/// Gets the input from the user for the text based game.
static int get_input(const bool replay, int game_type) {
    /// Turns the user input into a number for comparison
    int player = 0;
    /// Takes input from user
    std::string input;
    /// Is the input valid
    bool valid = false;

    if (game_type == 1) {
        // Gets the input form the user and checks its valid
        while (!valid) {
            if (replay) {
                std::cout << "Draw go again! ";
            }
            std::cout << "Rock, Paper, Scissors " << "\n";
            std::cin >> input;
            if (input == "rock") {
                player = 1;
                valid = true;
            } else if (input == "paper") {
                player = 2;
                valid = true;
            } else if (input == "scissors") {
                player = 3;
                valid = true;
            } else {
                std::cout << "Invalid input!\n";
                valid = false;
            }
        }

        return player;
    }
    if (game_type == 2) {
        // Gets the input form the user and checks its valid
        while (!valid) {
            if (replay) {
                std::cout << banner("Draw go again! ");
            }
            std::cout << banner("Rock, Paper, Scissors ");
            std::cin >> input;
            if (input == "rock") {
                player = 1;
                valid = true;
            } else if (input == "paper") {
                player = 2;
                valid = true;
            } else if (input == "scissors") {
                player = 3;
                valid = true;
            } else {
                std::cout << banner("Invalid input!");
                valid = false;
            }
        }

        return player;
    }

    return 0;
}

/// Turns the opponent's option from int into a string
static std::string get_opponent_string(int opponent) {
    /// Turns the opponent number into a string
    std::string opponent_string;
    switch (opponent) {
        case 1:
            opponent_string = "rock";
            break;
        case 2:
            opponent_string = "paper";
            break;
        case 3:
            opponent_string = "scissors";
            break;
        default:
            opponent_string = "";
    }
    return opponent_string;
}

/// The main loop for the game.
static std::pair<bool, int> game_loop(const bool replay, int win_counter, const int game_type) {
    /// If the player wins or looses
    bool win = false;
    int opponent = 0;
    int player = 0;

    if (game_type == 1) {
        player = get_input(replay, 1);
        if (player == 0) {
            return {false, win_counter};
        }
        opponent = opponent_rand();
        const std::string opponent_string = get_opponent_string(opponent);
        std::cout << "Your opponent plays " << opponent_string << "\n" << "\n";
    } else if (game_type == 2) {
        player = get_input(replay, 2);
        if (player == 0) {
            return {false, win_counter};
        }
        opponent = opponent_rand();
        const std::string opponent_string = get_opponent_string(opponent);
        std::cout << banner("Your opponent plays " + opponent_string);
    }

    switch (player) {
        // Rock
        case 1:
            switch (opponent) {
                case 1:
                    std::tie(win, win_counter) = game_loop(true, win_counter, game_type);
                    break;
                case 2:
                    win = false;
                    break;
                case 3:
                    win = true;
                    win_counter++;
                    break;
                default:
                    win = false;
            }
            break;
        // Paper
        case 2:
            switch (opponent) {
                case 1:
                    win = true;
                    break;
                case 2:
                    std::tie(win, win_counter) = game_loop(true, win_counter, game_type);
                    break;
                case 3:
                    win = false;
                    break;
                default:
                    win = false;
            }
            break;
        // Scissors
        case 3:
            switch (opponent) {
                case 1:
                    win = false;
                    break;
                case 2:
                    win = true;
                    break;
                case 3:
                    std::tie(win, win_counter) = game_loop(true, win_counter, game_type);
                    break;
                default:
                    win = false;
            }
            break;
        default:
            break;
    }

    return {win, win_counter};
}

/// Gets how many games the user want to play.
static int how_many_games(int game_type) {
    if (game_type == 1) {
        int n;
        while (true) {
            std::cout << "How many games to play: ";
            if (std::cin >> n && n > 0) return n;
            if (std::cin.eof()) return 0; // Ctrl+D: just quit
            std::cout << "Please enter a positive number.\n";
            std::cin.clear(); // reset the failed state
            std::cin.ignore(10000, '\n'); // throw away the bad input
        }
    }
    if (game_type == 2) {
        int n;
        while (true) {
            std::cout << banner("How many games to play: ");
            if (std::cin >> n && n > 0) return n;
            if (std::cin.eof()) return 0; // Ctrl+D: just quit
            std::cout << banner("Please enter a positive number.\n");
            std::cin.clear(); // reset the failed state
            std::cin.ignore(10000, '\n'); // throw away the bad input
        }
    }

    return 0;
}

/// Displays the end game text for the text based game based on the win count
static void end_game_text(const int win_counter, const int games, int game_type) {
    if (game_type == 1) {
        if (win_counter > (games + win_counter - 1) / win_counter) {
            std::cout << "You win the best of " << games << "\n";
        } else if (win_counter == (games + win_counter - 1) / win_counter) {
            std::cout << "You drew the best of " << games << "\n";
        } else {
            std::cout << "You lost the best of " << games << "\n";
        }
    }
    if (game_type == 2) {
        if (win_counter * 2 > games) {
            std::cout << banner("You win the best of " + std::to_string(games));
        } else if (win_counter * 2 == games) {
            std::cout << banner("You drew the best of " + std::to_string(games));
        } else {
            std::cout << banner("You lost the best of " + std::to_string(games));
        }
    }
}

/// Runs before the game loop. gets the game mode the user wants to play from the user. Text, ASCII
static int choose_game_mode() {
    std::cout << "Game mode: Text, ASCII \n";
    std::string game_mode_string;
    std::cin >> game_mode_string;

    while (game_mode_string != "text" && game_mode_string != "ascii") {
        std::cout << "Invalid input!\n";
        std::cin.clear();
        std::cin >> game_mode_string;
    }

    if (game_mode_string == "text") {
        return 1;
    }
    if (game_mode_string == "ascii") {
        return 2;
    }
    return 0;
}

/// Runs the text mode game.
static void text_mode(int opponent) {
    const int games = how_many_games(1);
    int win_counter = 0;

    for (int i = 0; i < games; i++) {
        std::cout << "Game: " << i + 1 << "\n";

        auto [win, win_counter_loop] = game_loop(false, 0, 1);

        if (win) {
            std::cout << "You win!\n";
        } else if (!win) {
            std::cout << "You lose!\n";
        }

        win_counter += win_counter_loop;
    }

    std::cout << win_counter << "\n";

    end_game_text(win_counter, games, 1);
}

/// Runs the ASCII mode game
static void ascii_mode(int opponent) {
    const int games = how_many_games(2);
    int win_counter = 0;

    for (int i = 0; i < games; i++) {
        std::cout << banner("Game " + std::to_string(i + 1));

        auto [win, win_counter_loop] = game_loop(false, 0, 2);

        if (win) {
            std::cout << banner("You win!");
        } else if (!win) {
            std::cout << banner("You lose!");
        }

        win_counter += win_counter_loop;
    }

    end_game_text(win_counter, games, 2);
}

int main() {
    const int game_mode = choose_game_mode();

    /// Random value between 1-3
    const int opponent = opponent_rand();

    switch (game_mode) {
        case 1:
            text_mode(opponent);
            break;
        case 2:
            ascii_mode(opponent);
            break;
        case 3:
            break;
        default:
            std::cout << "Invalid!\n";
    }

    return 0;
}
