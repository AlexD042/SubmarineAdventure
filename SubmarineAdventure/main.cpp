#include "Position.hpp"
#include "Treasure.hpp"
#include "Levels.hpp"
#include <iostream>
#include <string>
#include <cctype>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <limits>
#include <fstream>

bool saveGame(const std::string& filename, Submarine& s, int areaRow, int areaCol, Position map[2][3], std::vector<Treasure>& possibleTreasures);
bool loadGame(const std::string& filename, Submarine& s, int& areaRow, int& areaCol, Position map[2][3], std::vector<Treasure>& possibleTreasures);

int main() {
	// seed random function
	std::srand(std::time(0));

	// declare upgrade costs
	const int OXYGEN_COST = 50;
	const int STRENGTH_COST = 75;
	const int CAMERA_COST = 100;

	bool appRunning = true;

	// APP LOOP
	while (appRunning) {
		std::cout << "*******************************\n";
		std::cout << "Welcome to Submarine Adventure!\n";
		std::cout << "*******************************\n\n";
		std::cout << "1. New Game\n";
		std::cout << "2. Load Game\n";
		std::cout << "3. Quit Game\n\n";
		std::cout << "Enter choice (1, 2, or 3): ";

		std::string menuChoice;
		std::cin >> menuChoice;

		if (menuChoice == "3") {
			std::cout << "Thanks for playing!\n";
			appRunning = false;
			break;
		}
		else if (menuChoice == "1" || menuChoice == "2") {

			std::system("cls");

			bool isRunning = true;

			Position map[2][3] = { { Position(levelAreaR0C0), Position(levelAreaR0C1), Position(levelAreaR0C2) },
								   { Position(levelAreaR1C0), Position(levelAreaR1C1), Position(levelAreaR1C2) }
			}; // map has 6 areas -> 2 rows and 3 columns

			int currentAreaRow = 0;
			int currentAreaColumn = 1; // starting area

			Position* currentArea = &map[currentAreaRow][currentAreaColumn];
			Submarine s;

			// Treasure objects
			std::vector<Treasure> possibleTreasures = { Treasure("Gold Coin", 35),
														Treasure("Silver Band", 10) ,
														Treasure("Bejeweled Crown", 80) ,
														Treasure("Diamond of the Ocean", 100) ,
														Treasure("Rock", 1),
														Treasure("Ruby", 70),
														Treasure("Amethyst", 60),
														Treasure("Driftwood", 1),
														Treasure("Broken Glasses", 1),
														Treasure("Golden Chalice", 90),
														Treasure("Copper Coins", 10),
														Treasure("Ancient Helmet", 50),
														Treasure("Gold Band", 30),
														Treasure("Jade", 40),
														Treasure("Iron Bar", 45),
														Treasure("Treasure Chest", 250),
														Treasure("Topaz", 35) };
			// Submarine cargo
			std::vector<Treasure> treasuresFound = { };

			// Non-treasure objects
			std::vector<std::string> sceneryObjects = { "an ancient skeleton",
														"a rusted ship anchor",
														"a bed of coral",
														"some glowing underwater crystals",
														"an empty diving suit",
														"a rusty bathtub",
														"some shiny stones"};

			// Keep track of which scenery spawned at each map coordinate
			std::string assignedScenery[10][10];

			// Door 1 & Lever 1
			map[1][2].addDoor(4, 4, 1);
			map[1][2].addDoor(5, 4, 1);
			map[1][2].addDoor(6, 4, 1);
			map[1][2].addLever(7, 6, 1);

			// Door 2 & Lever 2
			map[1][0].addDoor(6, 3, 2);
			map[1][0].addDoor(7, 3, 2);
			map[1][0].addDoor(8, 3, 2);
			map[1][0].addLever(2, 4, 2);

			map[0][2].addBreakableWall(9, 8, 3);

			// Loading save file
			if (menuChoice == "2") {
				if (loadGame("savegame.txt", s, currentAreaRow, currentAreaColumn, map, possibleTreasures)) {
					currentArea = &map[currentAreaRow][currentAreaColumn];
					std::cout << "Save file loaded!\n\n";
				}
				else {
					std::cout << "No save file found. Starting a new game.\n\n";
				}
			}

			currentArea->displayLevelCamera(s);
			std::cout << "Oxygen: " << s.getOxygen() << '/' << s.getMaxOxygen() << "\n\n";

			// GAME LOOP
			while (isRunning) {

				if (s.getOxygen() == 0) {
					std::cout << "Your submarine has run out of oxygen. GAME OVER!\n";
					std::cout << "Total Earnings: $" << s.getTotalEarnings() << "\n\n";

					// Pause so user can read
					std::cout << "Press Enter to return to the main menu...";
					std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
					std::cin.get();

					std::system("cls");
					isRunning = false;
					break; // return to the main menu
				}

				int submarineRow = s.getRow();
				int submarineColumn = s.getColumn();

				std::string move;
				std::cout << "\nEnter a move (WASD or INSPECT): ";
				std::cin >> move;

				if (!std::cin) {
					std::cout << "Invalid input.\n";
					std::cin.clear();
					std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
					continue;
				}

				std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

				// Convert to uppercase
				for (char& c : move) {
					c = std::toupper(c);
				}

				// Check if user entered a valid command
				if (move != "W" && move != "A" && move != "S" && move != "D" && move != "INSPECT") {
					std::cout << "Please enter only WASD or INSPECT.\n";
					continue;
				}

				// Move Up
				if (move == "W") {
					if (submarineRow == 0) {
						if (currentAreaRow == 1) {
							currentAreaRow--;
							currentArea = &map[currentAreaRow][currentAreaColumn];

							s.setRow(9);
							s.setOxygen(s.getOxygen() - 1);

							std::system("cls");
							currentArea->displayLevelCamera(s);
						}
						else {
							std::cout << "You can't move off the map! Try again!\n";
						}
					}
					else if (currentArea->isObstacle(submarineRow - 1, submarineColumn)) {
						std::cout << "You can't move into an obstacle! Try again!\n";
					}
					else if (currentArea->charAt(submarineRow - 1, submarineColumn) == 'O') {
						s.setOxygen(s.getMaxOxygen());
						s.moveUp();
						std::system("cls");
						currentArea->displayLevelCamera(s);
					}
					else if (submarineRow == 1 && currentAreaRow == 0) { // SUBMARINE RESURFACED
						s.moveUp();
						s.setOxygen(s.getMaxOxygen());
						std::system("cls");
						currentArea->displayLevelCamera(s);
						std::cout << "You reached the surface!\n";
						std::cout << "Oxygen refilled.\n\n";

						if (!treasuresFound.empty()) {
							std::cout << "Treasure collected:\n";

							int tempEarnings = 0;
							for (Treasure t : treasuresFound) {
								int treasureValue = t.getValue();
								std::cout << t.getName() << ": $" << treasureValue << '\n';
								s.setTotalEarnings(s.getTotalEarnings() + treasureValue);
								tempEarnings += treasureValue;
							}
							std::cout << '\n';
							treasuresFound.clear();

							std::cout << "Earnings this descent: $" << tempEarnings << "\n\n";
						}

						std::cout << "----- Submarine Stats -----\n";
						std::cout << "Total Earnings:  $" << s.getTotalEarnings() << "\n";
						std::cout << "Max Oxygen:      " << s.getMaxOxygen() << "\n";
						std::cout << "Strength:        " << s.getStrength() << "\n";
						std::cout << "Camera Range:    " << s.getCameraRange() << "\n";
						std::cout << "---------------------------\n\n";

						std::string purchaseChoice;
						std::cout << "Purchase Upgrade? (y/n): ";
						std::cin >> purchaseChoice;
						while (purchaseChoice != "Y" && purchaseChoice != "y" && purchaseChoice != "N" && purchaseChoice != "n") {
							std::cout << "Invalid choice. Purchase Upgrade? (y/n): ";
							std::cin >> purchaseChoice;
						}

						bool shop = false;
						while (purchaseChoice == "y" || purchaseChoice == "Y") {
							shop = true;
							std::system("cls");
							std::cout << "\nTotal Earnings: $" << s.getTotalEarnings() << "\n";
							std::cout << "Available Upgrades:\n";
							std::cout << "1. Oxygen (+10) - $" << OXYGEN_COST << "\n";
							std::cout << "2. Strength (+1) - $" << STRENGTH_COST << "\n";
							if (s.getCameraRange() < 10) {
								std::cout << "3. Camera Range (+1) - $" << CAMERA_COST << "\n";
							}
							std::cout << "4. Exit Shop\n";
							std::cout << "Choose: ";

							std::string upgradeChoice;
							std::cin >> upgradeChoice;

							if (upgradeChoice == "1") {
								if (s.getTotalEarnings() >= OXYGEN_COST) {
									s.setTotalEarnings(s.getTotalEarnings() - OXYGEN_COST);
									s.setMaxOxygen(s.getMaxOxygen() + 10);
									s.setOxygen(s.getMaxOxygen());
									std::cout << "Max oxygen increased to " << s.getMaxOxygen() << "!\n";
								}
								else {
									std::cout << "Not enough money!\n";
								}
							}
							else if (upgradeChoice == "2") {
								if (s.getTotalEarnings() >= STRENGTH_COST) {
									s.setTotalEarnings(s.getTotalEarnings() - STRENGTH_COST);
									s.setStrength(s.getStrength() + 1);
									std::cout << "Strength increased to " << s.getStrength() << "!\n";
								}
								else {
									std::cout << "Not enough money!\n";
								}
							}
							else if (upgradeChoice == "3" && s.getCameraRange() < 10) {
								if (s.getTotalEarnings() >= CAMERA_COST) {
									s.setTotalEarnings(s.getTotalEarnings() - CAMERA_COST);
									s.setCameraRange(s.getCameraRange() + 1);
									std::cout << "Camera range increased to " << s.getCameraRange() << "!\n";
								}
								else {
									std::cout << "Not enough money!\n";
								}
							}
							else if (upgradeChoice == "4") {
								break;
							}
							else {
								std::cout << "Invalid choice.\n";
							}

							std::cout << "\nPurchase another upgrade? (y/n): ";
							std::cin >> purchaseChoice;
							while (purchaseChoice != "Y" && purchaseChoice != "y" && purchaseChoice != "N" && purchaseChoice != "n") {
								std::cout << "Invalid choice. Purchase another upgrade? (y/n): ";
								std::cin >> purchaseChoice;
							}
						}

						if (shop || purchaseChoice == "N" || purchaseChoice == "n") {
							std::system("cls");
							currentArea->displayLevelCamera(s);
						}

						// Option to save your game
						std::string saveChoice;
						std::cout << "Save Game? (y/n): ";
						std::cin >> saveChoice;
						while (saveChoice != "Y" && saveChoice != "y" && saveChoice != "N" && saveChoice != "n") {
							std::cout << "Invalid choice. Save Game? (y/n): ";
							std::cin >> saveChoice;
						}

						if (saveChoice == "y" || saveChoice == "Y") {
							if (saveGame("savegame.txt", s, currentAreaRow, currentAreaColumn, map, possibleTreasures)) {
								std::cout << "Game saved!\n\n";
							}
							else {
								std::cout << "Error: Could not save game.\n\n";
							}
						}
						
						// Option to quite the game
						std::string quitChoice;
						std::cout << "Quit to Main Menu? (y/n): ";
						std::cin >> quitChoice;
						while (quitChoice != "Y" && quitChoice != "y" && quitChoice != "N" && quitChoice != "n") {
							std::cout << "Invalid choice. Quit to Main Menu? (y/n): ";
							std::cin >> quitChoice;
						}

						if (quitChoice == "y" || quitChoice == "Y") {
							std::system("cls");
							isRunning = false;
							break;
						}
					}
					else {
						s.setOxygen(s.getOxygen() - 1);
						s.moveUp();
						std::system("cls");
						currentArea->displayLevelCamera(s);
					}
					std::cout << "Oxygen: " << s.getOxygen() << '/' << s.getMaxOxygen() << "\n\n";
				}
				// Move left
				else if (move == "A") {
					if (submarineColumn == 0) {
						if (currentAreaColumn == 1 || currentAreaColumn == 2) {
							currentAreaColumn--;
							currentArea = &map[currentAreaRow][currentAreaColumn];

							s.setColumn(9);
							s.setOxygen(s.getOxygen() - 1);

							std::system("cls");
							currentArea->displayLevelCamera(s);
						}
						else {
							std::cout << "You can't move off the map! Try again!\n";
						}
					}
					else if (currentArea->isObstacle(submarineRow, submarineColumn - 1)) {
						std::cout << "You can't move into an obstacle! Try again!\n";
					}
					else if (currentArea->charAt(submarineRow, submarineColumn - 1) == 'O') {
						s.setOxygen(s.getMaxOxygen());
						s.moveLeft();
						std::system("cls");
						currentArea->displayLevelCamera(s);
					}
					else {
						if (submarineRow != 0) { s.setOxygen(s.getOxygen() - 1); };
						s.moveLeft();
						std::system("cls");
						currentArea->displayLevelCamera(s);
					}
					std::cout << "Oxygen: " << s.getOxygen() << '/' << s.getMaxOxygen() << "\n\n";
				}
				// Move down
				else if (move == "S") {
					if (submarineRow == 9) {
						if (currentAreaRow == 0) {
							currentAreaRow++;
							currentArea = &map[currentAreaRow][currentAreaColumn];

							s.setRow(0);
							s.setOxygen(s.getOxygen() - 1);

							std::system("cls");
							currentArea->displayLevelCamera(s);
						}
						else {
							std::cout << "You can't move off the map! Try again!\n";
						}
					}
					else if (currentArea->isObstacle(submarineRow + 1, submarineColumn)) {
						std::cout << "You can't move into an obstacle! Try again!\n";
					}
					else if (currentArea->charAt(submarineRow + 1, submarineColumn) == 'O') {
						s.setOxygen(s.getMaxOxygen());
						s.moveDown();
						std::system("cls");
						currentArea->displayLevelCamera(s);
					}
					else {
						s.setOxygen(s.getOxygen() - 1);
						s.moveDown();
						std::system("cls");
						currentArea->displayLevelCamera(s);
					}
					std::cout << "Oxygen: " << s.getOxygen() << '/' << s.getMaxOxygen() << "\n\n";
				}
				// Move right
				else if (move == "D") {
					if (submarineColumn == 9) {
						if (currentAreaColumn == 0 || currentAreaColumn == 1) {
							currentAreaColumn++;
							currentArea = &map[currentAreaRow][currentAreaColumn];

							s.setColumn(0);
							s.setOxygen(s.getOxygen() - 1);

							std::system("cls");
							currentArea->displayLevelCamera(s);
						}
						else {
							std::cout << "You can't move off the map! Try again!\n";
						}
					}
					else if (currentArea->isObstacle(submarineRow, submarineColumn + 1)) {
						std::cout << "You can't move into an obstacle! Try again!\n";
					}
					else if (currentArea->charAt(submarineRow, submarineColumn + 1) == 'O') {
						s.setOxygen(s.getMaxOxygen());
						s.moveRight();
						std::system("cls");
						currentArea->displayLevelCamera(s);
					}
					else {
						if (submarineRow != 0) { s.setOxygen(s.getOxygen() - 1); };
						s.moveRight();
						std::system("cls");
						currentArea->displayLevelCamera(s);
					}
					std::cout << "Oxygen: " << s.getOxygen() << '/' << s.getMaxOxygen() << "\n\n";
				}
				// Inspecting move
				else if (move == "INSPECT") {
					int startRow = submarineRow - 1;
					int startColumn = submarineColumn - 1;

					bool foundSomething = false;

					std::vector<std::string> outputMessage;
					std::vector<int> doorsAlreadyInspected;

					// Look at 3x3 grid around submarine
					for (int i = 0; i < 3; i++) {
						for (int j = 0; j < 3; j++) {
							int currentRow = startRow + i;
							int currentColumn = startColumn + j;

							if (currentRow >= 0 && currentRow <= 9 && currentColumn >= 0 && currentColumn <= 9) {
								char inspectedChar = currentArea->charAt(currentRow, currentColumn);

								// Inspecting treasure (*)
								if (inspectedChar == '*' && !possibleTreasures.empty()) {
									foundSomething = true;
									currentArea->setCharAt(currentRow, currentColumn, ' '); // Remove from map
									int randomNumber = std::rand() % possibleTreasures.size();

									outputMessage.push_back(" - You found treasure: " + possibleTreasures[randomNumber].getName() +
										" (Value: $" + std::to_string(possibleTreasures[randomNumber].getValue()) + ")");

									treasuresFound.push_back(possibleTreasures[randomNumber]);
									possibleTreasures.erase(possibleTreasures.begin() + randomNumber);
								}
								// Inspecting non-treasure (^)
								else if (inspectedChar == '^') {
									foundSomething = true;

									if (assignedScenery[currentRow][currentColumn].empty()) {
										int randomScenery = std::rand() % sceneryObjects.size();
										assignedScenery[currentRow][currentColumn] = sceneryObjects[randomScenery];
									}

									outputMessage.push_back(" - You investigate a strange object... You find " + assignedScenery[currentRow][currentColumn] + ".");
								}
								// Inspecting a door (|)
								else if (inspectedChar == '|') {
									foundSomething = true;
									int doorIndex = currentArea->getDoorIndex(currentRow, currentColumn);

									bool alreadyFound = false;
									for (int index : doorsAlreadyInspected) {
										if (index == doorIndex) {
											alreadyFound = true;
											break;
										}
									}

									if (!alreadyFound) {
										doorsAlreadyInspected.push_back(doorIndex); // Keep track of if we looked at a door already so the message is only displayed one time
										outputMessage.push_back(" - There is a closed door with the number " + std::to_string(doorIndex) + " on it.");
									}
								}
								// Inspecting a Lever ('\' or '/')
								else if (inspectedChar == '\\' || inspectedChar == '/') {
									foundSomething = true;
									std::string leverMessage = currentArea->toggleLever(currentRow, currentColumn);

									outputMessage.push_back(leverMessage);
								}
								// Inspecting a breakable wall (X)
								else if (inspectedChar == 'X') {
									foundSomething = true;
									int durability = currentArea->getWallDurability(currentRow, currentColumn);

									if (s.getStrength() >= durability) {
										currentArea->setCharAt(currentRow, currentColumn, ' ');
										outputMessage.push_back(" - You broke through a wall!");
									}
									else {
										outputMessage.push_back(" - This wall has a durability of " + std::to_string(durability) + ". (Requires strength " + std::to_string(durability) + ")");
									}
								}
							}
						}
					}
					std::system("cls");
					currentArea->displayLevelCamera(s);
					std::cout << "Oxygen: " << s.getOxygen() << '/' << s.getMaxOxygen() << "\n\n";

					std::cout << "You inspect the area around your submarine...\n\n";
					if (!foundSomething) {
						std::cout << "...but there was nothing to be found.\n";
					}
					else {
						for (std::string text : outputMessage) {
							std::cout << text << "\n";
						}
					}
					std::cout << "\n";
					}
			}
		}
		else {
			std::system("cls");
			std::cout << "Invalid choice. Please try again.\n\n";
		}
	}

	return 0;
}

bool saveGame(const std::string& filename, Submarine& s, int areaRow, int areaCol, Position map[2][3], std::vector<Treasure>& possibleTreasures) {
	std::ofstream out(filename);
	if (!out.is_open()) {
		return false;
	}
		
	// Save position, stats, and money
	out << areaRow << ' ' << areaCol << ' ' << s.getRow() << ' ' << s.getColumn() << '\n';
	out << s.getOxygen() << ' ' << s.getMaxOxygen() << ' ' << s.getStrength() << ' ' << s.getCameraRange() << ' ' << s.getTotalEarnings() << '\n';

	// Save remaining possible treasures
	out << possibleTreasures.size() << '\n';
	for (Treasure& t : possibleTreasures) {
		out << t.getValue() << ' ' << t.getName() << '\n';
	}

	// Save all 6 10x10 maps
	for (int areaRow = 0; areaRow < 2; areaRow++) {
		for (int areaColumn = 0; areaColumn < 3; areaColumn++) {
			for (int row = 0; row < 10; row++) {
				for (int column = 0; column < 10; column++) {
					out.put(map[areaRow][areaColumn].charAt(row, column));
				}
				out.put('\n');
			}
			// Save lever activation states for this area
			const auto& levers = map[areaRow][areaColumn].getLevers();
			out << levers.size() << '\n';
			for (const Lever& l : levers) {
				out << l.index << ' ' << l.isActivated << '\n';
			}
		}
	}
	return true;
}

bool loadGame(const std::string& filename, Submarine& s, int& areaRow, int& areaCol, Position map[2][3], std::vector<Treasure>& possibleTreasures) {
	std::ifstream in(filename);
	if (!in.is_open()) {
		return false;
	}

	// Set position, stats, and money
	int submarineRow, submarineCol, oxygen, maxOxygen, strength, cameraRange, money;
	in >> areaRow >> areaCol >> submarineRow >> submarineCol;
	in >> oxygen >> maxOxygen >> strength >> cameraRange >> money;
	s.setRow(submarineRow);
	s.setColumn(submarineCol);
	s.setMaxOxygen(maxOxygen);
	s.setOxygen(oxygen);
	s.setStrength(strength);
	s.setCameraRange(cameraRange);
	s.setTotalEarnings(money);

	// Set remaining possible treasures
	int treasureCount;
	in >> treasureCount;
	in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
	possibleTreasures.clear();
	for (int i = 0; i < treasureCount; i++) {
		int val;
		std::string name;
		in >> val;
		in.ignore();
		std::getline(in, name);
		possibleTreasures.push_back(Treasure(name, val));
	}

	// Set maps
	for (int areaRow = 0; areaRow < 2; areaRow++) {
		for (int areaColumn = 0; areaColumn < 3; areaColumn++) {
			for (int row = 0; row < 10; row++) {
				std::string line;
				std::getline(in, line);
				for (int column = 0; column < 10 && column < (int)line.size(); column++) {
					map[areaRow][areaColumn].setCharAt(row, column, line[column]);
				}
			}
			int leverCount;
			in >> leverCount;
			for (int i = 0; i < leverCount; i++) {
				int index;
				bool active;
				in >> index >> active;
				map[areaRow][areaColumn].setLeverState(index, active);
			}
			in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		}
	}
	return true;
}