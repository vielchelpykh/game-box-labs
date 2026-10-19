
/**
 * @file tests.cpp
 * @brief Implementations of the test functions declared in tests.hpp.
 *
 * Contains the actual test bodies that verify the behavior of GameBox
 * and GameCase. Each function uses assert() for checks and prints a
 * short message on completion.
 *
 * @author Viktoriia Chelpykh
 * @date 2026-10-13
 */


#include "tests.hpp"
#include "box.hpp"


#include <assert.h>
#include <iostream>


void runFirstTest() {
    GameBox firstBox;
    assert(firstBox.getWidth() == 10);
    assert(firstBox.getLength() == 10);
    assert(firstBox.getTitle() == "some game");
    assert(firstBox.getX() == 0);
    assert(firstBox.getY() == 0);
    firstBox.setCoordinates(10, 20);
    assert(firstBox.getX() == 10);
    assert(firstBox.getY() == 20);

    std::cout << "The first test complited.\n";
}

void runSecondTest() {
    GameBox secondBox;

    bool caught;
    try {
        secondBox = GameBox(30, 40, "Monopoly");
        caught = false;
    } catch (const std::invalid_argument &error) {
        caught = true;
    }

    assert(caught == false);
    assert(secondBox.getWidth() == 30);
    assert(secondBox.getLength() == 40);
    assert(secondBox.getTitle() == "Monopoly");
    assert(secondBox.getX() == 0);
    assert(secondBox.getY() == 0);
    secondBox.setCoordinates(100, 200);
    assert(secondBox.getX() == 100);
    assert(secondBox.getY() == 200);

    std::cout << "The second test complited.\n";
}

void runThirdTest() {
    bool caught;

    try {
        GameBox secondBox(0, 40, "Monopoly");
        caught = false;
    } catch (const std::invalid_argument &error) {
        caught = true;
    }
    assert(caught == true);

    try {
        GameBox secondBox(20, 0, "Monopoly");
        caught = false;
    } catch (const std::invalid_argument &error) {
        caught = true;
    }
    assert(caught == true);

    try {
        GameBox secondBox(20, 20, "");
        caught = false;
    } catch (const std::invalid_argument &error) {
        caught = true;
    }
    assert(caught == true);

    try {
        GameBox secondBox(0, 0, "");
        caught = false;
    } catch (const std::invalid_argument &error) {
        caught = true;
    }
    assert(caught == true);

    std::cout << "The third test complited.\n";
}

void runFourthTest() {
    GameBox firstBox;
    GameBox thirdBox(firstBox);
    assert(thirdBox.getWidth() == 10);
    assert(thirdBox.getLength() == 10);
    assert(thirdBox.getTitle() == "some game");
    assert(thirdBox.getX() == 0);
    assert(thirdBox.getY() == 0);
    thirdBox.setCoordinates(1000, 2000);
    assert(thirdBox.getX() == 1000);
    assert(thirdBox.getY() == 2000);

    std::cout << "The fourth test complited.\n";
}

void runFifthTest() {
    GameBox firstBox;
    GameBox secondBox(30, 40, "Monopoly");
    GameBox thirdBox(firstBox);
    
    assert(firstBox.checkIntersection(secondBox) == true);
    assert(firstBox.checkIntersection(thirdBox) == true);

    assert(secondBox.checkIntersection(firstBox) == true);
    assert(secondBox.checkIntersection(thirdBox) == true);

    assert(thirdBox.checkIntersection(firstBox) == true);
    assert(thirdBox.checkIntersection(secondBox) == true);
    
    secondBox.setCoordinates(50, 50);
    thirdBox.setCoordinates(100, 100);
    assert(firstBox.checkIntersection(secondBox) == false);
    assert(firstBox.checkIntersection(thirdBox) == false);
    assert(secondBox.checkIntersection(thirdBox) == false);

    firstBox.setCoordinates(50, -100);
    thirdBox.setCoordinates(40.3, 90);
    assert(firstBox.checkIntersection(secondBox) == false);
    assert(firstBox.checkIntersection(thirdBox) == false);
    assert(secondBox.checkIntersection(thirdBox) == false);

    std::cout << "The fifth test complited.\n";
}

void runSixthTest() {
    GameBox box(5, 5, "Monopoly");
    box.setCoordinates(1000, 1000);
    GameCase baseCase;
    assert(baseCase.optionToAdd() == true);
    assert(baseCase.getType() == BoxType::GameCase);
    assert(baseCase.getSize() == 5);
    assert(baseCase.add(box) == false);
    baseCase.setCoordinates(1000, 1000);
    assert(baseCase.add(box) == true);

    std::cout << "The sixth test complited.\n";
}

void runSeventhTest() {
    bool caught;

    try {
        GameCase baseCase(30, 30, 0);
        caught = false;
    } catch(const std::invalid_argument &err) {
        caught = true;
    }
    assert(caught == true);

    try {
        GameCase baseCase(30, 0, 4);
        caught = false;
    } catch(const std::invalid_argument &err) {
        caught = true;
    }
    assert(caught == true);

    try {
        GameCase baseCase(0, 30, 4);
        caught = false;
    } catch(const std::invalid_argument &err) {
        caught = true;
    }
    assert(caught == true);

    try {
        GameCase baseCase(30, 30, 4);
        caught = false;
    } catch(const std::invalid_argument &err) {
        caught = true;
    }
    assert(caught == false);

    std::cout << "The seventh test complited.\n";
}

void runEighthTest() {
    GameCase firstCase(30, 40, 3);
    GameCase secondCase(firstCase);
    assert(secondCase.getSize() == 3);
    assert(secondCase.getType() == BoxType::GameCase);
    assert(secondCase.optionToAdd() == true);

    assert(secondCase.getWidth() == 30);
    assert(secondCase.getLength() == 40);
    assert(secondCase.getX() == 0);
    assert(secondCase.getY() == 0);
    auto centerOfMass = secondCase.getCenterOfMass();
    assert(centerOfMass.first == 15);
    assert(centerOfMass.second == 20);
    assert(firstCase.checkIntersection(secondCase) == true);

    GameBox box1(30, 30, "some game 1");
    GameBox box2(30, 30, "some game 2");
    GameBox box3(30, 30, "some game 3");
    assert(secondCase.add(box1) == true);
    assert(secondCase.add(box2) == true);
    assert(secondCase.add(box3) == true);
    assert(secondCase.optionToAdd() == false);

    std::cout << "The eighth test complited.\n";
}