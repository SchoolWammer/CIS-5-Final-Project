// CIS 5 Final Project
// Programming Concepts and Methodology I
// Moreno Valley College, Fall 2026
// Student name: Joshua Van Brunt
//
// Write your program in this file. Your program must use variables,
// if/else, a loop, functions, at least one array, a pointer, a
// reference, std::string, a struct, iostream, iomanip (including setw),
// and one additional library from Week 15: fstream, cctype, or rand.
// Classes, the vector container, and images are not allowed.

#include <cctype>
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <string>
#include <fstream>

const int dvlkinds = 10;
const int mapsize = 12;

struct controllercharacter {
	std::string name;
	int hp;
	int maxhp;
	int skulls;
	int verpos;
	int horpos;
	int movecount;
	int dvlslain;
};

struct dvlcharacter {
	std::string name;
	int hp;
	int attack;
};

void placespace(char map[mapsize][mapsize], char symbol, int count);
void drawmap(const char map[mapsize][mapsize],const controllercharacter& controller);
void currentstatus(const controllercharacter& controller);
void showbookofdemons(const dvlcharacter list[], int count);
void controlmove(controllercharacter* controller, char direction);
void healcontroller(controllercharacter& controller, int amount);
bool battle(controllercharacter& controller, dvlcharacter enemy, std::ofstream& logfile);
std::string cleanupname(std::string text);
int loadhighscore();
void savehighscore(int score);
int playgame(const std::string& name, const dvlcharacter dvlegion[],
	std::ofstream& log);
bool playagain();

int main() {
	std::srand(static_cast<unsigned>(std::time(nullptr)));
	dvlcharacter dvlegion[dvlkinds] = {
		{ "Roaming Soul", 10, 2 },
		{ "Imp", 15, 3 },
		{ "Zombieguy", 20, 4 },
		{ "Pinkal", 25, 5 },
		{ "Knight of Hell", 30, 7 },
		{ "Hell Baron", 40, 10 },
		{ "Cackledemon", 27, 8 },
		{ "Robotyrant", 50, 15 },
		{ "Archevil", 45, 12 },
		{ "Arachnid Queen", 60, 20 } 
	};

	std::cout << "----DOOMED DUNGEONS----" << std::endl;
	std::cout <<"You are a stranded space marine left on the surface of mars after the legions of hell invaded! Rip and tear your way through the hordes of hell to stop their onslaught once and for all!" << std::endl;
	std::cout << "Enter Your Marine: ";
	std::string typed;
	std::getline(std::cin, typed);
	std::string name = cleanupname(typed);
	std::cout << "Welcome to the slaughter, " << name << "!\n\n";

	showbookofdemons(dvlegion, dvlkinds);

	std::cout << "@ = you, $ = skulls, p = potion, V = demon, > = exit\n";
	std::cout << "Move with WASD, type 'q' to quit. \n\n";

	std::ofstream logfile("dunlog.txt");
	if (!logfile.is_open()) {
		std::cerr << "Could not open log file." << std::endl;
		return 1;
	}
	int best = loadhighscore();
	bool again = true;

	do {
		int score = playgame(name, dvlegion, logfile);
		if (score > best) {
			best = score;
			savehighscore(best);
			std::cout << "New high score: " << best << std::endl;
		}
		std::cout << "high score: " << best << "\n\n";
		again = playagain();

	} while (again);

	logfile.close();
	std::cout << "Thanks for playing, " << name << "!" << "\n";
	return 0;
}

void placespace(char map[mapsize][mapsize], char symbol, int count) {
	while (count > 0) {
		int x = std::rand() % mapsize;
		int y = std::rand() % mapsize;
		if (map[y][x] == '.') {
			map[y][x] = symbol;
			count--;
		}
	}
}

void drawmap(const char map[mapsize][mapsize], const controllercharacter& controller) {
	for (int y = 0; y < mapsize; y++) {
		for (int x = 0; x < mapsize; x++) {
			if (y == controller.verpos && x == controller.horpos) {
				std::cout << '@';
			}
			else {
				std::cout << map[y][x];
			}
		}
		std::cout << "\n";
	}
}

void currentstatus(const controllercharacter& controller) {
	std::cout << std::left << std::setw(10) << "Name: "
		<< std::setw(8) << "HP"
		<< std::setw(8) << "Skulls" << "\n";
	std::cout << std::left << std::setw(10) << controller.name
		<< std::setw(8) << controller.hp
		<< std::setw(8) << controller.skulls << "\n";
}

void showbookofdemons(const dvlcharacter list[], int count) {
	std::cout << "Book of Demons\n";
	std::cout << std::left << std::setw(16) << "Name"
		<< std::setw(6) << "HP"
		<< std::setw(6) << "Hits" << "\n";
	for (int i = 0; i < count; i++) {
		std::cout << std::left << std::setw(16) << list[i].name
			<< std::setw(6) << list[i].hp
			<< "1-" << list[i].attack << "\n";
	}
	std::cout << "\n";
}

void controlmove(controllercharacter* controller, char direction) {
	if (direction == 'w' && controller->verpos > 0) {
		controller->verpos = controller->verpos - 1;
	}
	else if (direction == 's' && controller->verpos < mapsize - 1) {
		controller->verpos = controller->verpos + 1;
	}
	else if (direction == 'a' && controller->horpos > 0) {
		controller->horpos = controller->horpos - 1;
	}
	else if (direction == 'd' && controller->horpos < mapsize - 1) {
		controller->horpos = controller->horpos + 1;
	}
	else {
		std::cout << "This area is blocked.\n";
	}
}
void healcontroller(controllercharacter & controller, int amount) {
		controller.hp += amount;
		if (controller.hp > controller.maxhp) {
			controller.hp = controller.maxhp;
		}
	}

	bool battle(controllercharacter& controller, dvlcharacter enemy, std::ofstream& logfile) {
		std::cout << "\nA " << enemy.name << " yearns for the flesh of man\n";
		logfile << controller.name << " prepares to slaughter a " << enemy.name << "\n";

		while (controller.hp > 0 && enemy.hp > 0) {
			int playerhit = (std::rand() % 6) + 5;
			int enemyhit = (std::rand() % enemy.attack) + 1;

			enemy.hp -= playerhit;
			std::cout << std::left << std::setw(16) << controller.name << "attacks for "
				<< std::right << std::setw(2) << playerhit << " \n";

			if (enemy.hp > 0) {
				controller.hp -= enemyhit;
				std::cout << std::left << std::setw(16) << enemy.name << "assaults for "
					<< std::right << std::setw(2) << enemyhit << " \n";
			}
		}
		if (controller.hp > 0) {
			std::cout << "\nThe " << enemy.name << " is done for.\n";
			logfile << controller.name << " has slain a " << enemy.name << ".\n";
			return true;
		}
		logfile << controller.name << " was slain by the " << enemy.name << ".\n";
		return false;
	}
	
	std::string cleanupname(std::string text) {
		std::string result = "";
		for (int i = 0; i < static_cast<int>(text.size()); i++) {
			if (std::isalpha(static_cast<unsigned char>(text[i]))) {
				result = result + text[i];
			}
		}
		if (result.size() > 8) {
			result = result.substr(0, 8);
		}
		if (result.empty()) {
			result = "Marine";
		}
		for (int i = 0; i < static_cast <int>(result.size()); i++) {
			if (i == 0) {
				result[i] = std::toupper(static_cast<unsigned char>(result[i]));
			}
			else {
				result[i] = std::tolower(static_cast<unsigned char>(result[i]));
			}
		}return result;

	}
	
	int loadhighscore() {
		std::ifstream in("highscore.txt");
		int best = 0;
		if (in.is_open()) {
			in >> best;
		}
		return best;
	}

	void savehighscore(int score) {
		std::ofstream out("highscore.txt");
		out << score << "\n";
	}

	int playgame(const std::string& name, const dvlcharacter dvlegion[],
		std::ofstream& logfile) {
		char map[mapsize][mapsize];
		for (int y = 0; y < mapsize; y++) {
			for (int x = 0; x < mapsize; x++) {
				map[y][x] = '.';
			}
		}
		placespace(map, '$', 10);
		placespace(map, 'p', 8);
		placespace(map, 'V', 12);
		map[0][0] = '.';
		map[mapsize - 1][mapsize - 1] = '>';

		controllercharacter controller = { name, 100, 100, 0, 0, 0, 0, 0 };
		controllercharacter* controllerptr = &controller;

		logfile << "--- New Game: " << name << " ---\n";

		bool won = false;
		bool quit = false;

		while (controller.hp > 0 && !won && !quit) {
			drawmap(map, controller);
			currentstatus(controller);

			std::string line;
			std::cout << "Move WASD or Q to quit: ";
			if (!std::getline(std::cin, line)) {
				quit = true;
			}
			char key = 'x';
			if (line.size() > 0) {
				key = std::tolower(static_cast<unsigned char>(line[0]));
			}

			if (key == 'q') {
				quit = true;
			}
			else if (!quit) {
				int oldver = controller.verpos;
				int oldhor = controller.horpos;
				controlmove(controllerptr, key);
				if (controller.verpos != oldver || controller.horpos != oldhor) {
					controller.movecount++;
				}

				char tile = map[controller.verpos][controller.horpos];
				if (tile == '$') {
					int found = (std::rand() % 10) + 5;
					controller.skulls += found;
					std::cout << "You collect " << found << " skulls\n";
					logfile << name << " collected " << found << " skulls\n";
					map[controller.verpos][controller.horpos] = '.';
				}
				else if (tile == 'p') {
					healcontroller(controller, 25);
					std::cout << "You drink a potion and feel better \n";
					logfile << name << " drank a potion\n";
					map[controller.verpos][controller.horpos] = '.';
				}
				else if (tile == 'V') {
					int depth = (controller.verpos + controller.horpos)* dvlkinds / (2* mapsize -1);
					if (depth >= dvlkinds) {
						depth = dvlkinds - 1;
					}
					dvlcharacter enemy = dvlegion[depth];
					if (battle(controller, enemy, logfile)) {
						controller.dvlslain++;
						map[controller.verpos][controller.horpos] = '.';
					}
				}
				else if (tile == '>') {
					won = true;

				}
				std::cout << "\n";
			}
		}

		std::string result = "Quit";
		int score = controller.skulls + (controller.dvlslain * 5);
		if (won) {
			result = "Finished!";
			score += 50;
		}
		else if (controller.hp <= 0) {
			result = "Slaughtered...";
		}

		logfile << "--- Game Over: " << result << ", score: " << score << " ---\n";

		std::cout << "\n=== REPORT ===\n";
		std::cout << std::left << std::setw(16) << "Result" << result << "\n";
		std::cout << std::left << std::setw(16) << "Moves"
			<< std::right << std::setw(5) << controller.movecount << "\n";
		std::cout << std::left << std::setw(16) << "Demons Slain"
			<< std::right << std::setw(5) << controller.dvlslain << "\n";
		std::cout << std::left << std::setw(16) << "Skulls Collected"
			<< std::right << std::setw(5) << controller.skulls << "\n";
		std::cout << std::left << std::setw(16) << "Final Score"
			<< std::right << std::setw(5) << score << "\n";
		return score;
	}

	bool playagain() {
		std::string line;
		std::cout << "Play again? (y/n): ";
		if (!std::getline(std::cin, line)|| line.empty()) {
			return false;
		}
		return std::tolower(static_cast<unsigned char>(line[0])) == 'y';
	}