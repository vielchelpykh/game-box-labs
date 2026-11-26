/**
 * @file cli.cpp
 * @brief Implementations of the console interface functions.
 *
 * Contains the interactive command-line interface for working with
 * GameBox and GameCase objects. Compiled only when the CLI macro
 * is defined.
 *
 * @author Viktoriia Chelpykh
 * @date 2026-10-13
 */


#include "cli.hpp"


#include <iostream>
#include "box.hpp"
#include <map>
#include <fstream>
#include <string>
#include <iostream>


void printMemoryUsage() {
    std::ifstream file("/proc/self/status");

    if (!file.is_open()) {
        std::cerr << "Cannot read memory information\n";
        return;
    }

    std::string line;

    while (std::getline(file, line)) {
        if (line.find("VmRSS:") == 0) {
            std::cout << "Physical memory usage: " << line.substr(6) << '\n';
        }

        if (line.find("VmSize:") == 0) {
            std::cout << "Virtual memory usage: " << line.substr(7) << '\n';
        }
    }
}


void viewOptions() {
    std::cout << "What you can do:\n";

    std::cout << "Any character except those listed below - end\n";

    std::cout << "1 - Create game box\n";
    std::cout << "2 - get width of game box with your id\n";
    std::cout << "3 - get length of game box with your id\n";
    std::cout << "4 - get x coordinate of game box with your id\n";
    std::cout << "5 - get y coordinate of game box with your id\n";
    std::cout << "6 - get title of game box with your id\n";
    std::cout << "7 - get center of mass of game box with your id\n";
    std::cout << "8 - get type of your game box\n";
    std::cout << "9 - set x coordinate of game box with your id\n";
    std::cout << "10 - set y coordinate of game box with your id\n";
    std::cout << "11 - set x and y coordinates of game box with your title\n";
    std::cout << "12 - check intersection game box [ first id ] with game box [ second id ]\n";
    std::cout << "13 - watch all your game boxes\n";

    std::cout << "14 - Create game case\n";
    std::cout << "15 - get width of game case with your id\n";
    std::cout << "16 - get height of game case with your id\n";
    std::cout << "17 - get x coordinate of game case with your id\n";
    std::cout << "18 - get y coordinate of game case with your id\n";
    std::cout << "19 - get size of game case with your id\n";
    std::cout << "20 - get center of mass of game case with your id\n";
    std::cout << "21 - get type of your game case\n";
    std::cout << "22 - set x coordinate of game case with your id\n";
    std::cout << "23 - set y coordinate of game case with your id\n";
    std::cout << "24 - set x and y coordinates of game case with your id\n";
    std::cout << "25 - check intersection game case [ first id ] with game case [ second id ]\n";
    std::cout << "26 - watch option to add in game case with your id\n";
    std::cout << "27 - add game box with your id to game case with your id\n";
    std::cout << "28 - watch all your game cases\n";

    std::cout << "29 - Create game tower\n";
    std::cout << "30 - add element with [ id ] in game tower with [ id ]\n";
    std::cout << "31 - remove last element from game tower with [ id ]\n";
    std::cout << "32 - remove all elements from game tower with [ id ]\n";
    std::cout << "33 - get last element from game tower with [ id ]\n";
    std::cout << "34 - replace last element from game tower with [ id ] on element with [ id ]\n";
    std::cout << "35 - watch all elements in tower with [ id ]\n";
    std::cout << "36 - watch all game towers\n";
    std::cout << "37 - get center of mass of game tower with [ id ]\n";

    std::cout << "38 - watch all options\n";
}


void runCLI() {
    std::cout << "<<<--- Console interface\n";

    std::cout << "Initial memory:\n";
    printMemoryUsage();

    viewOptions();

    int16_t option;
    std::cout << "Write your option: ";
    std::cin >> option;

    std::map<int64_t, GameBox> boxes;
    std::map<int64_t, GameCase> cases;
    std::map<int64_t, GameTower> towers;

    while (option != 0) {
        switch (option)
        {
        case 1: {
            std::cout << "Do you want to have the base game box, castom, or copy from any other one? (0 - base, 1 - castom, 2 - copy): ";
            int16_t choose;
            do {
                std::cin >> choose;
            } while (choose != 0 && choose != 1 && choose != 2);

            if (choose == 0) {
                GameBox box;
                boxes.emplace(box.getID(), box);
                std::cout << "Your new box:\n";
                box.print();
            } else if (choose == 1) {
                std::cout << "Write width, length, and gameTitle of your new game box: (width: , length: , gameTitle: ) ";
                double width, length;
                std::string gameTitle;
                std::cin >> width >> length >> gameTitle;
                GameBox box(width, length, gameTitle);
                boxes.emplace(box.getID(), box);
                std::cout << "Your new box:\n";
                box.print();
            } else {
                std::cout << "Write the id of game box witch your want to copy: ";
                int64_t id;
                std::cin >> id;
                try {
                    const GameBox& box = boxes.at(id);
                    boxes.emplace(box.getID(), box);
                    std::cout << "Your new box:\n";
                    box.print();
                } catch (const std::out_of_range &err) {
                    std::cerr << "key not found: " << err.what() << std::endl;
                }
            }
            break;
        }
        case 2: {
            std::cout << "Write the id of game box for view width: ";
            int64_t id;
            std::cin >> id;
            try {
                const GameBox& box = boxes.at(id);
                std::cout << "Width of your game box: " << box.getWidth();
            } catch (const std::out_of_range &err) {
                std::cerr << "key not found: " << err.what() << std::endl;
            }
            break;
        }
        case 3: {
            std::cout << "Write the id of game box for view length: ";
            int64_t id;
            std::cin >> id;
            try {
                const GameBox& box = boxes.at(id);
                std::cout << "Length of your game box: " << box.getLength();
            } catch (const std::out_of_range &err) {
                std::cerr << "key not found: " << err.what() << std::endl;
            }
            break;
        }
        case 4: {
            std::cout << "Write the id of game box for view x coordinate: ";
            int64_t id;
            std::cin >> id;
            try {
                const GameBox& box = boxes.at(id);
                std::cout << "x coordinate of your game box: " << box.getX();
            } catch (const std::out_of_range &err) {
                std::cerr << "key not found: " << err.what() << std::endl;
            }
            break;
        }
        case 5: {
            std::cout << "Write the id of game box for view y coordinate: ";
            int64_t id;
            std::cin >> id;
            try {
                const GameBox& box = boxes.at(id);
                std::cout << "y coordinate of your game box: " << box.getY();
            } catch (const std::out_of_range &err) {
                std::cerr << "key not found: " << err.what() << std::endl;
            }
            break;
        }
        case 6: {
            std::cout << "Write the id of game box for view title: ";
            int64_t id;
            std::cin >> id;
            try {
                const GameBox& box = boxes.at(id);
                std::cout << "Title of your game box: " << box.getTitle();
            } catch (const std::out_of_range &err) {
                std::cerr << "key not found: " << err.what() << std::endl;
            }
            break;
        }
        case 7: {
            std::cout << "Write the id of game box for view its center of mass: ";
            int64_t id;
            std::cin >> id;
            try {
                const GameBox& box = boxes.at(id);
                auto centerOfMass = box.getCenterOfMass();
                std::cout << "Center of mass of your game box: (" << centerOfMass.first << ", " << centerOfMass.second << ")\n";
            } catch (const std::out_of_range &err) {
                std::cerr << "key not found: " << err.what() << std::endl;
            }
            break;
        }
        case 8: {
            std::cout << "Write the id of game box for view its type: ";
            int64_t id;
            std::cin >> id;
            try {
                const GameBox& box = boxes.at(id);
                auto type = box.getType();
                if (type == BoxType::GameBox) {
                    std::cout << "Type of your game box: GameBox\n";
                } else {
                    std::cout << "Type of your game box: GameCase\n";
                }
            } catch (const std::out_of_range &err) {
                std::cerr << "key not found: " << err.what() << std::endl;
            }
            break;
        }
        case 9: {
            std::cout << "Write the id of game box for setting x coordinate: ";
            int64_t id;
            std::cin >> id;
            try {
                GameBox& box = boxes.at(id);
                double x;
                std::cout << "Write new x coordinate: " ;
                std::cin >> x;
                box.setX(x);
                std::cout << "Your new game box:\n";
                box.print();
            } catch (const std::out_of_range &err) {
                std::cerr << "key not found: " << err.what() << std::endl;
            }
            break;
        }
        case 10: {
            std::cout << "Write the id of game box for setting y coordinate: ";
            int64_t id;
            std::cin >> id;
            try {
                GameBox& box = boxes.at(id);
                double y;
                std::cout << "Write new y coordinate: " ;
                std::cin >> y;
                box.setY(y);
                std::cout << "Your new game box:\n";
                box.print();
            } catch (const std::out_of_range &err) {
                std::cerr << "key not found: " << err.what() << std::endl;
            }
            break;
        }
        case 11: {
            std::cout << "Write the id of game box for setting x and y coordinates: ";
            int64_t id;
            std::cin >> id;
            try {
                GameBox& box = boxes.at(id);
                double x;
                double y;
                std::cout << "Write new x and y coordinates (x: , y: ): " ;
                std::cin >> x >> y;
                box.setCoordinates(x, y);
                std::cout << "Your new game box:\n";
                box.print();
            } catch (const std::out_of_range &err) {
                std::cerr << "key not found: " << err.what() << std::endl;
            }
            break;
        }
        case 12: {
            std::cout << "Write the ids of game boxes for checking intersection (id1: , id2: ): ";
            int64_t id1, id2;
            std::cin >> id1 >> id2;
            try {
                GameBox box1 = boxes.at(id1);
                GameBox box2 = boxes.at(id2);
                
                if (box1.checkIntersection(box2)) {
                    std::cout << "Your game boxes intercect\n";
                } else {
                    std::cout << "Your game boxes don't intercect\n";
                }
            } catch (const std::out_of_range &err) {
                std::cerr << "key not found: " << err.what() << std::endl;
            }
            break;
        }
        case 13: {
            std::cout << "\n<--- ALL GAME BOXES --->\n";
            if (boxes.empty()) std::cout << "No boxes found.\n";
            for (const auto &[id, box] : boxes) {
                box.print();
                std::cout << "----------------------------------------\n";
            }
            break;
        }
        case 14: {
            std::cout << "Do you want to have the base game case, castom, or copy from any other one? (0 - base, 1 - castom, 2 - copy): ";
            int16_t choose;
            do {
                std::cin >> choose;
            } while (choose != 0 && choose != 1 && choose != 2);

            if (choose == 0) {
                GameCase gameCase;
                cases[gameCase.getID()] = gameCase;
                std::cout << "Your new game case:\n";
                gameCase.print();
            } else if (choose == 1) {
                std::cout << "Write width, length, and size of your new game case: (width: , length: , size: ) ";
                double width, length;
                int64_t size;
                std::cin >> width >> length >> size;
                GameCase gameCase(width, length, size);
                cases[gameCase.getID()] = gameCase;
                std::cout << "Your new game case:\n";
                gameCase.print();
            } else {
                std::cout << "Write the id of game case witch your want to copy: ";
                int64_t id;
                std::cin >> id;
                try {
                    GameCase copyGameCase = cases.at(id);
                    GameCase gameCase(copyGameCase);
                    cases[gameCase.getID()] = gameCase;
                    std::cout << "Your new game case:\n";
                    gameCase.print();
                } catch (const std::out_of_range &err) {
                    std::cerr << "key not found: " << err.what() << std::endl;
                }
            }
            break;
        }
        case 15: {
            std::cout << "Write the id of game case for view width: ";
            int64_t id;
            std::cin >> id;
            try {
                const GameCase& gameCase = cases.at(id);
                std::cout << "Width of your game case: " << gameCase.getWidth();
            } catch (const std::out_of_range &err) {
                std::cerr << "key not found: " << err.what() << std::endl;
            }
            break;
        }
        case 16: {
            std::cout << "Write the id of game case for view length: ";
            int64_t id;
            std::cin >> id;
            try {
                const GameCase& gameCase = cases.at(id);
                std::cout << "Length of your game case: " << gameCase.getLength();
            } catch (const std::out_of_range &err) {
                std::cerr << "key not found: " << err.what() << std::endl;
            }
            break;
        }
        case 17: {
            std::cout << "Write the id of game case for view x coordinate: ";
            int64_t id;
            std::cin >> id;
            try {
                const GameCase& gameCase = cases.at(id);
                std::cout << "x coordinate of your game case: " << gameCase.getX();
            } catch (const std::out_of_range &err) {
                std::cerr << "key not found: " << err.what() << std::endl;
            }
            break;
        }
        case 18: {
            std::cout << "Write the id of game case for view y coordinate: ";
            int64_t id;
            std::cin >> id;
            try {
                const GameCase& gameCase = cases.at(id);
                std::cout << "y coordinate of your game case: " << gameCase.getY();
            } catch (const std::out_of_range &err) {
                std::cerr << "key not found: " << err.what() << std::endl;
            }
            break;
        }
        case 19: {
            std::cout << "Write the id of game case for view size: ";
            int64_t id;
            std::cin >> id;
            try {
                const GameCase& gameCase = cases.at(id);
                std::cout << "Size of your game case: " << gameCase.getSize();
            } catch (const std::out_of_range &err) {
                std::cerr << "key not found: " << err.what() << std::endl;
            }
            break;
        }
        case 20: {
            std::cout << "Write the id of game case for view its center of mass: ";
            int64_t id;
            std::cin >> id;
            try {
                const GameCase& gameCase = cases.at(id);
                auto centerOfMass = gameCase.getCenterOfMass();
                std::cout << "Center of mass of your game case: (" << centerOfMass.first << ", " << centerOfMass.second << ")\n";
            } catch (const std::out_of_range &err) {
                std::cerr << "key not found: " << err.what() << std::endl;
            }
            break;
        }
        case 21: {
            std::cout << "Write the id of game case for view its type: ";
            int64_t id;
            std::cin >> id;
            try {
                const GameCase& gameCase = cases.at(id);
                auto type = gameCase.getType();
                if (type == BoxType::GameBox) {
                    std::cout << "Type of your game case: GameBox\n";
                } else {
                    std::cout << "Type of your game case: GameCase\n";
                }
            } catch (const std::out_of_range &err) {
                std::cerr << "key not found: " << err.what() << std::endl;
            }
            break;
        }
        case 22: {
            std::cout << "Write the id of game case for setting x coordinate: ";
            int64_t id;
            std::cin >> id;
            try {
                GameCase& gameCase = cases.at(id);
                double x;
                std::cout << "Write new x coordinate: " ;
                std::cin >> x;
                gameCase.setX(x);
                std::cout << "Your new game case:\n";
                gameCase.print();
            } catch (const std::out_of_range &err) {
                std::cerr << "key not found: " << err.what() << std::endl;
            }
            break;
        }
        case 23: {
            std::cout << "Write the id of game case for setting y coordinate: ";
            int64_t id;
            std::cin >> id;
            try {
                GameCase& gameCase = cases.at(id);
                double y;
                std::cout << "Write new y coordinate: " ;
                std::cin >> y;
                gameCase.setY(y);
                std::cout << "Your new game case:\n";
                gameCase.print();
            } catch (const std::out_of_range &err) {
                std::cerr << "key not found: " << err.what() << std::endl;
            }
            break;
        }
        case 24: {
            std::cout << "Write the id of game case for setting x and y coordinates: ";
            int64_t id;
            std::cin >> id;
            try {
                GameCase& gameCase = cases.at(id);
                double x;
                double y;
                std::cout << "Write new x and y coordinates (x: , y: ): " ;
                std::cin >> x >> y;
                gameCase.setCoordinates(x, y);
                std::cout << "Your new game case:\n";
                gameCase.print();
            } catch (const std::out_of_range &err) {
                std::cerr << "key not found: " << err.what() << std::endl;
            }
            break;
        }
        case 25: {
            std::cout << "Write the ids of game cases for checking intersection (id1: , id2: ): ";
            int64_t id1, id2;
            std::cin >> id1 >> id2;
            try {
                GameBox gameCase1 = cases.at(id1);
                GameBox gameCase2 = cases.at(id2);
                
                if (gameCase1.checkIntersection(gameCase2)) {
                    std::cout << "Your game cases intercect\n";
                } else {
                    std::cout << "Your game cases don't intercect\n";
                }
            } catch (const std::out_of_range &err) {
                std::cerr << "key not found: " << err.what() << std::endl;
            }
            break;
        }
        case 26: {
            std::cout << "Write the id of game case for view option to add: ";
            int64_t id;
            std::cin >> id;
            try {
                GameCase gameCase = cases.at(id);
                if (gameCase.optionToAdd()) {
                    std::cout << "You can add some new boxes at this case\n";
                } else {
                    std::cout << "You can't add some new boxes at this case\n";
                }
            } catch (const std::out_of_range &err) {
                std::cerr << "key not found: " << err.what() << std::endl;
            }
            break;
        }
        case 27: {
            std::cout << "Write the id of game box and the id of game case (box_id: , case_id: ): ";
            int64_t box_id, case_id;
            std::cin >> box_id >> case_id;
            try {
                GameBox& box = boxes.at(box_id);
                GameCase& gameCase = cases.at(case_id);
                if (box.isPlaced()) {
                    std::cout << "Error: This box is already placed in element with ID " << box.getPlacedInId() << "!\n";
                    break;
                }

                if (gameCase.add(box)) {
                    box.setPlacedInId(case_id);
                    std::cout << "Success: Box added to your case.\n";
                } else {
                    std::cout << "You can't add this box to this case.\n";
                }
            } catch (const std::out_of_range &err) {
                std::cerr << "key not found: " << err.what() << std::endl;
            }
            break;
        }
        case 28: {
            std::cout << "\n<--- ALL GAME CASES --->\n";
            if (cases.empty()) std::cout << "No cases found.\n";
            for (const auto &[id, gameCase] : cases) {
                gameCase.print();
                std::cout << "----------------------------------------\n";
            }
            break;
        }
        case 29: {
            std::cout << "Do you want to have a base game tower (empty) or copy from another one? (0 - base, 1 - copy): ";
            int16_t choose;
            do {
                std::cin >> choose;
            } while (choose != 0 && choose != 1);

            if (choose == 0) {
                GameTower tower;
                int64_t towerId = tower.getID();

                towers.emplace(towerId, std::move(tower));

                std::cout << "Your new empty tower (ID: " << towerId << "):\n";
                towers.at(towerId).print();
            } 
            else {
                std::cout << "Write the id of the game tower you want to copy: ";
                int64_t id;
                std::cin >> id;
                try {
                    GameTower& originalTower = towers.at(id);
                    
                    GameTower newTower(originalTower); 
                    
                    int64_t newId = newTower.getID();

                    towers.emplace(newId, std::move(newTower));

                    std::cout << "Tower copied successfully! New tower ID: " << newId << "\n";
                } catch (const std::out_of_range &err) {
                    std::cerr << "Key not found: " << err.what() << std::endl;
                }
            }
            break;
        }
        case 30: {
            int64_t towerId, boxId;
            double x, y;
            std::cout << "Enter tower ID: "; 
            std::cin >> towerId;
            std::cout << "Enter box ID: "; 
            std::cin >> boxId;
            std::cout << "Enter X and Y coordinates: "; 
            std::cin >> x >> y;
            try {
                GameTower& tower = towers.at(towerId);
                GameBox& box = boxes.at(boxId); 
                
                if (box.isPlaced()) {
                    std::cout << "Error: This box is already placed in element with ID " << box.getPlacedInId() << "!\n";
                    break;
                }

                GameBox boxCopy = box;
                boxCopy.setID(box.getID());

                if (tower.addLast(std::move(boxCopy), x, y)) {
                    box.setPlacedInId(towerId);
                    std::cout << "Box added successfully.\n";
                } else {
                    std::cout << "Cannot add box: tower will fall or doesn't fit.\n";
                }
            } catch (const std::out_of_range &) {
                std::cerr << "ID not found!\n";
            }
            break;
        }
        case 31: {
            int64_t towerId;
            std::cout << "Enter tower ID: "; std::cin >> towerId;
            try {
                GameTower& tower = towers.at(towerId);
                tower.removeLast();
                std::cout << "Last element removed.\n";
            } catch (const std::out_of_range &) {
                std::cerr << "Tower not found!\n";
            }
            break;
        }
        case 32: {
            int64_t towerId;
            std::cout << "Enter tower ID: "; std::cin >> towerId;
            try {
                towers.at(towerId).clear();
                std::cout << "Tower cleared.\n";
            } catch (const std::out_of_range &) {
                std::cerr << "Tower not found!\n";
            }
            break;
        }
        case 33: {
            int64_t towerId;
            std::cout << "Enter tower ID: "; std::cin >> towerId;
            try {
                GameBox lastBox = towers.at(towerId).getLast();
                std::cout << "Last element:\n";
                lastBox.print();
            } catch (const std::out_of_range &) {
                std::cerr << "Tower not found!\n";
            }
            break;
        }
        case 34: {
            int64_t towerId, boxId;
            double x, y;
            std::cout << "Enter tower ID: "; std::cin >> towerId;
            std::cout << "Enter new box ID: "; std::cin >> boxId;
            std::cout << "Enter X and Y: "; std::cin >> x >> y;
            
            try {
                GameTower& tower = towers.at(towerId);
                GameBox boxCopy = boxes.at(boxId);
                
                tower.replaceLast(std::move(boxCopy), x, y);
                std::cout << "Replaced successfully.\n";
            } catch (const std::out_of_range &) {
                std::cerr << "Tower or Box not found!\n";
            }
            break;
        }
        case 35: {
            int64_t towerId;
            std::cout << "Enter tower ID: "; std::cin >> towerId;
            try {
                towers.at(towerId).print();
            } catch (const std::out_of_range &) {
                std::cerr << "Tower not found!\n";
            }
            break;
        }
        case 36: {
            std::cout << "\n<--- ALL GAME TOWERS --->\n";
            if (towers.empty()) {
                std::cout << "No towers found.\n";
            } else {
                for (const auto &[id, tower] : towers) {
                    tower.print();
                    std::cout << "----------------------------------------\n";
                }
            }
            break;
        }
        case 37: {
            int64_t towerId;
            std::cout << "Enter tower ID: "; std::cin >> towerId;
            try {
                auto centerOfMass = towers.at(towerId).getCenterOfMass();
                std::cout << "Center of mass of tower: (" << centerOfMass.first << ", " << centerOfMass.second << ")\n";
            } catch (const std::out_of_range &) {
                std::cerr << "Tower not found!\n";
            }
            break;
        }
        case 38: {
            viewOptions();
            break;
        }
        default: {
            std::cout << "You have written invalid option. Try again.\n";
            break;
        }
        }

        std::cout << "Write your option: ";
        std::cin >> option;
    }
    
    std::cout << "\nMemory after creating objects:\n";
    printMemoryUsage();
    
    std::cout << "Thanks! See you!\n";
}