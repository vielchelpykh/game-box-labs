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


/****************************GameBox********************* */
/****************************GameBox********************* */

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
    placementStatus = false;
    placedInId = -1;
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
    placementStatus = false;
    placedInId = -1;
    initializeCenterOfMass();
}

GameBox::GameBox(const GameBox &Box) {
    width = Box.width;
    length = Box.length;
    gameTitle = Box.gameTitle;
    x = Box.x;
    y = Box.y;
    id = uniqueID++;
    placementStatus = false;
    placedInId = -1;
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
    if (placementStatus) {
        std::cout << "game box is placed in element witd id = `" << placedInId << "`" << std::endl;
    } else {
        std::cout << "game box is not placed" << std::endl;
    }
}

bool GameBox::isPlaced() const {
    return placementStatus;
}

void GameBox::setPlaced(bool status) {
    placementStatus = status;
}

int64_t GameBox::getPlacedInId() const {
    return placedInId;
}
    
void GameBox::setPlacedInId(int64_t id) {
    placedInId = id;
    setPlaced(true);
}

void GameBox::setID(int64_t newId) {
    id = newId;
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
    boxes.back().setID(gameBox.getID());
    boxes.back().setPlacedInId(getID());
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
    std::cout << "capacity: " << boxes.size() << " / " << size << std::endl;
    if (placementStatus) {
        std::cout << "game case is placed in element witd id = `" << placedInId << "`" << std::endl;
    } else {
        std::cout << "game case is not placed" << std::endl;
    }
    std::cout << "inner boxes:\n";
    for (const auto &box : boxes) {
        box.print();
    }
}

std::size_t GameCase::getSize() const {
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

/****************************GameTower********************* */
/****************************GameTower********************* */

GameTower::GameTower(GameTower &&tower) 
    : GameCase(std::move(tower)),
    storage(std::move(tower.storage))
    {}

GameTower::GameTower(const GameTower &tower)
    : GameCase(tower),
    storage(tower.storage)
    {}

bool GameTower::addLast(GameBox &&gameBox, double x, double y) {
    gameBox.setCoordinates(x, y);
    
    if (storage.empty()) {
        storage.push_back(std::move(gameBox));

        changeCenterOfMass(storage.back().getCenterOfMass());

        this->x = storage.back().getX();
        this->y = storage.back().getY();
        width = storage.back().getWidth();
        length = storage.back().getLength();

        return true;
    }

    if (!isFit(gameBox)) {
        return false;
    }

    std::pair<double, double> newCenterOfMass = createNewCenterOfMass(gameBox, true);
    if (isFell(newCenterOfMass)) {
        return false;
    }

    storage.push_back(gameBox);
    changeCenterOfMass(std::move(newCenterOfMass));
    this->x = std::min(gameBox.getX(), this->x) ;
    this->y = std::max(gameBox.getY(), this->y);
    width = std::max(gameBox.getWidth(), width);
    length = std::max(gameBox.getLength(), length);

    return true;
}

std::pair<double, double> GameTower::createNewCenterOfMass(const GameBox &gameBox, bool increase) {
    std::pair<double, double> newCenterOfMass;
    std::pair<double, double> gameBoxCenterOfMass = gameBox.getCenterOfMass();

    double countBoxesInCase = static_cast<double>(storage.size());
    if (increase) {
        double totalWeight = countBoxesInCase + 1.0;
    
        newCenterOfMass.first = (centerOfMass.first * countBoxesInCase + gameBoxCenterOfMass.first) / totalWeight;
        newCenterOfMass.second = (centerOfMass.second * countBoxesInCase + gameBoxCenterOfMass.second) / totalWeight;
    } else {
        if (countBoxesInCase == 0) {
            return std::make_pair(0, 0);
        }
        double totalWeight = countBoxesInCase - 1.0;
    
        newCenterOfMass.first = (centerOfMass.first * countBoxesInCase - gameBoxCenterOfMass.first) / totalWeight;
        newCenterOfMass.second = (centerOfMass.second * countBoxesInCase - gameBoxCenterOfMass.second) / totalWeight;
    }
    return newCenterOfMass;
}

void GameTower::removeLast() {
    if (storage.empty()) {
        throw std::out_of_range("Tower is empty");
    }

    if (storage.size() == 1) {
        storage.pop_back();

        width = 10;
        length = 10;
        setCoordinates(0, 0);
        return;
    }

    changeCenterOfMass(
        createNewCenterOfMass(storage.back(), false)
    );

    storage.pop_back();
}

void GameTower::clear() {
    storage.clear();

    width = 10;
    length = 10;
    setCoordinates(0, 0);
}

std::size_t GameTower::getSize() const {
    return storage.size();
}

GameBox GameTower::getLast() const {
    if (storage.empty()) {
        throw std::out_of_range("Tower is empty");
    }

    return storage.back();
}

bool GameTower::replaceLast(GameBox&& box, double x, double y) {
    if (storage.empty()) {
        return false;
    }

    GameBox oldBox = storage.back();
    oldBox.setID(storage.back().getID());

    removeLast();

    if (addLast(std::move(box), x, y)) {
        return true;
    }

    addLast(std::move(oldBox), oldBox.getX(), oldBox.getY());
    return false;
}

void GameTower::print() const {
    std::cout << "id: " << id << std::endl;
    std::cout << "x: " << x << std::endl;
    std::cout << "y: " << y << std::endl;
    std::cout << "width: " << width << std::endl;
    std::cout << "length: " << length << std::endl;
    std::cout << "centerOfMass: (" << centerOfMass.first << ", " << centerOfMass.second << ")" << std::endl;
    std::cout << "size: " << this->getSize() << std::endl;
    std::cout << "fill (boxes in tower): " << storage.size() << std::endl;
    std::cout << "inner elements:\n";
    for (const auto &element : storage) {
        element.print();
    }
}

BoxType GameTower::getType() const {
    return BoxType::GameTower;
}