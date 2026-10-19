/**
 * @file box.cpp
 * @brief Implementation of all methods declared in box.hpp.
 *
 * This file contains the implementation of all methods
 * of the GameBox class declared in box.hpp.
 * 
 * @author Viktoriia Chelpykh
 * @date 2026-09-21
 */


#include "box.hpp"

#include <stdexcept>
#include <iostream>

void GameBox::initializeCenterOfMass() {
    centerOfMass.first = x + width / 2;
    centerOfMass.second = y + length / 2;
}

GameBox::GameBox() {
    width = 10;
    length = 10;
    gameTitle = "some game";
    x = 0;
    y = 0;
    id = uniqueID++;
    initializeCenterOfMass();
}

GameBox::GameBox(
    double width, 
    double length, 
    const std::string &gameTitle
) {
    if (width <= 0 || length <= 0) {
        throw std::invalid_argument("width and length must be positive");
    }

    if (gameTitle.length() == 0) {
        throw std::invalid_argument("game must has a name");
    }

    this->width = width;
    this->length = length;
    this->gameTitle = gameTitle;
    x = 0;
    y = 0;
    id = uniqueID++;
    initializeCenterOfMass();
}

GameBox::GameBox(const GameBox &Box) {
    width = Box.width;
    length = Box.length;
    gameTitle = Box.gameTitle;
    x = 0;
    y = 0;
    id = uniqueID++;
    initializeCenterOfMass();
}

double GameBox::getWidth() const {
    return width;
}

double GameBox::getLength() const {
    return length;
}

const std::string GameBox::getTitle() const {
    return gameTitle;
}

double GameBox::getX() const
{
    return x;
}

double GameBox::getY() const
{
    return y;
}

std::pair<double, double> GameBox::getCenterOfMass() const {
    return centerOfMass;
}

BoxType GameBox::getType() const {
    return BoxType::GameBox;
}

int64_t GameBox::getID() const {
    return id;
}

void GameBox::setX(double x) {
    this->x = x;
    initializeCenterOfMass();
}
void GameBox::setY(double y) {
    this->y = y;
    initializeCenterOfMass();
}

void GameBox::setCoordinates(double x, double y) {
    setX(x);
    setY(y);
}

bool GameBox::checkIntersection(const GameBox &Box) const {
    if ((Box.x + Box.width <= x) || 
       (x + width <= Box.x) || 
       (Box.y + Box.length <= y) || 
       (y + length <= Box.y)) {
        return false;
    }

    return true;
}

void GameBox::print() const {
    std::cout << "id: " << id << std::endl;
    std::cout << "gameTitle: " << gameTitle << std::endl;
    std::cout << "x: " << x << std::endl;
    std::cout << "y: " << y << std::endl;
    std::cout << "width: " << width << std::endl;
    std::cout << "length: " << length << std::endl;
    std::cout << "centerOfMass: (" << centerOfMass.first << ", " << centerOfMass.second << ")" << std::endl;
}

/****************************GameCase********************* */
/****************************GameCase********************* */

GameCase::GameCase() : GameBox(), size(5) { boxes.reserve(5); }

GameCase::GameCase(
    double width,
    double length,
    int64_t size
) : GameBox(width, length) { 
    if (size <= 0) {
        throw std::invalid_argument("parameter 'size' must be positive");
    }

    this->size = size;
    boxes.reserve(size); 
}

GameCase::GameCase(const GameCase &gameCase) : GameBox(gameCase) {
    size = gameCase.size;
    boxes.reserve(size);
}

bool GameCase::optionToAdd() const {
    if (boxes.size() < static_cast<size_t>(size)) {
        return true;
    }

    return false;
}

std::pair<double, double> GameCase::createNewCenterOfMass(const GameBox &gameBox) const {
    std::pair<double, double> newCenterOfMass;
    std::pair<double, double> gameBoxCenterOfMass = gameBox.getCenterOfMass();

    double countBoxesInCase = static_cast<double>(boxes.size());
    double caseWeight = 1.0 + countBoxesInCase;
    double totalWeight = caseWeight + 1.0;

    newCenterOfMass.first = (centerOfMass.first * caseWeight + gameBoxCenterOfMass.first) / totalWeight;
    newCenterOfMass.second = (centerOfMass.second * caseWeight + gameBoxCenterOfMass.second) / totalWeight;
    return newCenterOfMass;
}

bool GameCase::isFell(const std::pair<double, double> &newCenterOfMass) const {
    if (newCenterOfMass.first >= x && 
        newCenterOfMass.first <= x + width &&
        newCenterOfMass.second >= y &&
        newCenterOfMass.second <= y + length
    ) {
        return false;
    }

    return true;
}

bool GameCase::add(const GameBox &gameBox) {
    if (!optionToAdd() || !isFit(gameBox)) {
        return false;
    }

    std::pair<double, double> newCenterOfMass = createNewCenterOfMass(gameBox);
    if (isFell(newCenterOfMass)) {
        return false;
    }

    boxes.push_back(gameBox);
    changeCenterOfMass(std::move(newCenterOfMass));

    return true;
}

BoxType GameCase::getType() const {
    return BoxType::GameCase;
}

void GameCase::changeCenterOfMass(std::pair<double, double> &&newCenterOfMass) {
    centerOfMass = std::move(newCenterOfMass);
}

void GameCase::print() const {
    std::cout << "id: " << id << std::endl;
    std::cout << "x: " << x << std::endl;
    std::cout << "y: " << y << std::endl;
    std::cout << "width: " << width << std::endl;
    std::cout << "length: " << length << std::endl;
    std::cout << "centerOfMass: (" << centerOfMass.first << ", " << centerOfMass.second << ")" << std::endl;
    std::cout << "size: " << size << std::endl;
    std::cout << "inner boxes:\n";
    for (const auto &box : boxes) {
        box.print();
    }
}

int64_t GameCase::getSize() const {
    return size;
}

bool GameCase::isFit(const GameBox &gameBox) const {
    if ((gameBox.getX() >= x) && 
        (gameBox.getX() + gameBox.getWidth() <= x + width) &&
        (gameBox.getY() >= y) && 
        (gameBox.getY() + gameBox.getLength() <= y + length)
    ) {
        return true;
    }

    return false;
}