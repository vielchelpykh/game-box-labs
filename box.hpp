/**
 * @file box.hpp
 * @brief All needed classes for the lab.
 *
 * @author Viktoriia Chelpykh
 * @date 2026-09-21
 */


#pragma once

#include <string>
#include <vector>


enum class BoxType {
    GameBox,
    GameCase,
    GameTower,
};


/****************************GameCase********************* */
/****************************GameCase********************* */
/**
 * @class GameBox
 * @brief A game box class.
 *
 * Represents a box with a game. A game box is a rectangle
 * that has a width, length, title, center of mass and coordinates (x, y).
 * All necessary functions for working with this class are implemented.
 * 
 * @note The weight of each box is assumed to be 1 by default, so the center of mass
 *       is calculated based on the geometric center of the rectangle.
 *
 * @note Coordinates are set relative to the tower's coordinate system
 *       where the box is placed. Each tower has its own coordinate system.
 */
class GameBox {
public:
    /**
     * @brief Default constructor.
     *
     * Creates a box with default values.
     */
    GameBox();

    /**
     * @brief Parameterized constructor.
     *
     * @param width The width of the box (must be > 0).
     * @param length The length of the box (must be > 0).
     * @param gameTitle The title of the game (must not be empty).
     *                  Defaults to "some game".
     *
     * @warning Be careful! The constructor validates input data:
     *          - width must be > 0
     *          - length must be > 0
     *          - gameTitle must not be empty
     *          If any of these conditions is violated, it throws an exception.
     *
     * @throws std::invalid_argument If width <= 0, length <= 0, or gameTitle is empty.
     */
    GameBox(double width, double length, const std::string &gameTitle = "some game");
    
    /**
     * @brief Copy constructor.
     *
     * Creates a new box by copying all fields from another box.
     * The coordinates (x, y) are set to zero by default, since the box
     * is not yet placed in any tower.
     *
     * @param Box The box to copy from.
     */
    GameBox(const GameBox &Box);

    /**
     * @brief Virtual destructor.
     *
     * Ensures correct destruction of derived objects (e.g. GameCase) when
     * deleted through a GameBox pointer.
     *
     * @note Defaulted; no manual cleanup is required.
     */
    virtual ~GameBox() = default;

    /**
     * @brief Gets the width of the box.
     *
     * @return The width as a double.
     */
    double getWidth() const;

    /**
     * @brief Gets the length of the box.
     *
     * @return The length as a double.
     */
    double getLength() const;

    /**
     * @brief Gets the title of the game.
     *
     * @return The title as a std::string.
     */
    const std::string getTitle() const;

    /**
     * @brief Gets the X coordinate of the box.
     *
     * @return The X coordinate as a double.
     */
    double getX() const;

    /**
     * @brief Gets the Y coordinate of the box.
     *
     * @return The Y coordinate as a double.
     */
    double getY() const;

    /**
     * @brief Gets the center of mass of the box.
     * 
     *  @return A std::pair<double, double> containing the (x, y) coordinates
     *          of the center of mass.
     */
    std::pair<double, double> getCenterOfMass() const;

    /**
     * @brief Returns the runtime type of the box.
     *
     * Virtual; overridden by derived classes to report their own type.
     *
     * @return BoxType::GameBox for this class.
     */
    virtual BoxType getType() const;

    /**
     * @brief Returns the unique identifier of this box.
     *
     * The ID is assigned at construction from a static counter shared
     * across all GameBox objects and their descendants, guaranteeing
     * uniqueness within a single program run.
     *
     * @return Unique int64_t identifier.
     */
    int64_t getID() const;

    /**
     * @brief Sets the X coordinate of the box.
     * 
     * Updates the X coordinate and recalculates the center of mass,
     * since moving the box shifts its geometric center.
     * 
     * @param x The new X coordinate relative to the tower's coordinate system.
     * 
     * @note The center of mass is recalculated automatically; the box
     *       is treated as a homogeneous rectangle with weight 1.
     */
    void setX(double x);

    /**
     * @brief Sets the Y coordinate of the box.
     * 
     * Updates the Y coordinate and recalculates the center of mass,
     * since moving the box shifts its geometric center.
     * 
     * @param y The new X coordinate relative to the tower's coordinate system.
     * 
     * @note The center of mass is recalculated automatically; the box
     *       is treated as a homogeneous rectangle with weight 1.
     */
    void setY(double y);

    /**
     * @brief Sets both X and Y coordinates of the box.
     *
     * Convenience method that updates both coordinates at once.
     * Internally calls setX() and setY(), each of which triggers
     * a recalculation of the center of mass.
     *
     * @param x The new X coordinate.
     * @param y The new Y coordinate.
     *
     * @note The center of mass is recalculated twice (once per setter).
     */
    void setCoordinates(double x, double y);

    /**
     * @brief Checks intersection with another box.
     *
     * Checks whether this box intersects with another box.
     * The function is implemented in reverse: it checks 4 cases
     * when boxes definitely do NOT intersect — when one box is
     * completely to the left, right, above, or below the other.
     * Touching is also not considered an intersection.
     *
     * @param Box The other box to check intersection with.
     * @return true if the boxes intersect, false otherwise.
     */
    bool checkIntersection(const GameBox &Box) const;

    /**
     * @brief Prints the box's state to standard output.
     *
     * Virtual; derived classes may override to add their own fields.
     *
     * @note const; does not modify the object.
     */
    virtual void print() const;

    /**
     * @brief Checks whether the box is placed inside another container.
     *
     * @return true if the box is currently placed, false otherwise.
     */
    bool isPlaced() const;

    /**
     * @brief Sets the placement status of the box.
     *
     * @param status The new placement status.
     */
    void setPlaced(bool status);

    /**
     * @brief Gets the ID of the container in which the box is placed.
     *
     * @return The ID of the parent container, or -1 if the box
     *         is not placed inside any container.
     */
    int64_t getPlacedInId() const;
    
    /**
     * @brief Sets the ID of the container in which the box is placed.
     *
     * Also marks the box as placed.
     *
     * @param id The ID of the parent container.
     */
    void setPlacedInId(int64_t id);

    /**
     * @brief Changes the unique identifier of the box.
     *
     * @param newId The new identifier to assign.
     *
     * @note This method allows preserving an object's ID when
     *       transferring it between containers.
     */
    void setID(int64_t newId);
protected:
    double x;
    double y;
    std::pair<double, double> centerOfMass;
    double width;
    double length;
    int64_t id;
    inline static int64_t uniqueID = 0;
    bool placementStatus;
    int64_t placedInId;
private:
    std::string gameTitle;

    /**
     * @brief Recalculates the center of mass from current coordinates and dimensions.
     *
     * Since the box is a homogeneous rectangle with weight 1, its center of mass
     * coincides with the geometric center. The method computes:
     *   - centerOfMass.first  = x + width  / 2
     *   - centerOfMass.second = y + length / 2
     *
     * @note This is a private helper and must be called every time the box's
     *       position (x, y) changes, so that the stored center of mass stays
     *       consistent with the actual geometry. Currently invoked from:
     *       - the parameterized constructor,
     *       - setX(), setY(), setCoordinates(),
     *       - the copy constructor (to reset the center after copying).
     *
     * @warning Does not validate that width and length are positive.
     *          It is assumed that the constructor has already enforced this.
     */
    void initializeCenterOfMass();
};


/**
 * @class GameCase
 * @brief A container box (case) that holds game boxes and forms a tower.
 *
 * Inherits from GameBox, so it has its own dimensions, position, and center
 * of mass. Unlike a plain GameBox, a GameCase can store other boxes inside it
 * (a "box with games" from the problem statement). The class is responsible
 * for the stability of the resulting tower: a box can be placed only if its
 * center of mass rests on top of another box or on the case floor, and the
 * overall structure must not tip over.
 *
 * @note The maximum number of items is fixed at construction time via @ref size.
 * @note All geometric checks (intersection, falling) rely on GameBox's
 *       coordinate system, where the case itself is the frame of reference.
 */


/****************************GameCase********************* */
/****************************GameCase********************* */
class GameCase: public GameBox {
public:
    /**
     * @brief Default constructor.
     *
     * Creates an empty case with default dimensions inherited from GameBox
     * and a default capacity of 5 boxes.
     *
     * @note The internal container is only reserved (not resized) for @ref size
     *       elements, so the case starts with zero stored boxes but without
     *       reallocations during subsequent insertions.
     */
    GameCase();

    /**
     * @brief Parameterized constructor.
     *
     * Creates an empty case with the given dimensions and maximum capacity.
     * The base GameBox is initialized with the given width and length; the
     * game title is left at its default value, since a case is a container
     * rather than a game box itself.
     *
     * @param width  The width of the case (must be > 0).
     * @param length The length of the case (must be > 0).
     * @param size   Maximum number of boxes the case can hold (must be > 0).
     *
     * @throws std::invalid_argument If width <= 0 or length <= 0
     *         (propagated from the GameBox base constructor), or if size <= 0.
     *
     * @note Uses reserve() rather than resize(), so the case starts with
     *       zero stored boxes while avoiding reallocations during insertions.
     *       This is important for @ref optionToAdd, which compares the current
     *       number of stored boxes against @p size.
     */
    GameCase(double width, double length, int64_t size);

    /**
     * @brief Copy constructor.
     *
     * Creates a new case by copying the geometric parameters of another case:
     * dimensions, position, center of mass (from the GameBox base), and the
     * maximum capacity. The boxes stored inside the source case are not copied,
     * since physical boxes cannot be duplicated — the new case starts empty.
     *
     * @param gameCase The case to copy parameters from.
     *
     * @note The internal container is only reserved for @p size elements,
     *       not populated. This keeps the new case ready to accept boxes
     *       without reallocations, while remaining semantically empty.
     */
    GameCase(const GameCase &gameCase);

    /**
     * @brief Move constructor.
     *
     * Creates a case by transferring the resources from another case.
     *
     * @param gameCase The case whose resources are moved.
     */
    GameCase(GameCase &&gameCase) = default;

    /**
     * @brief Destructor.
     *
     * Defaulted; the std::vector<GameBox> member manages its own memory.
     * Overrides the virtual ~GameBox for correct polymorphic destruction.
     */
    ~GameCase() override = default;

    /**
     * @brief Copy assignment operator.
     *
     * Copies the properties and contents of another case.
     *
     * @param gameCase The case to copy from.
     * @return A reference to the current object.
     */
    GameCase& operator=(const GameCase& gameCase) = default;

    /**
     * @brief Move assignment operator.
     *
     * Transfers the resources from another case.
     *
     * @param gameCase The case whose resources are moved.
     * @return A reference to the current object.
     */
    GameCase& operator=(GameCase&& gameCase) = default;

    /**
     * @brief Checks whether another box can be added to the case.
     *
     * Verifies that the case has not yet reached its maximum capacity,
     * i.e. the current number of stored boxes is strictly less than @ref size.
     *
     * @return true if there is still room for at least one more box,
     *         false if the case is full.
     *
     * @note This method only checks capacity, not geometric stability.
     *       Whether the box would actually stay on top of the tower
     *       (center of mass supported, no intersection) is verified
     *       separately inside @ref add.
     *
     * @note This is a const method and does not modify the object.
     */
    bool optionToAdd() const;

    /**
     * @brief Attempts to add a box to the case.
     *
     * Validates three conditions in order: free capacity (@ref optionToAdd),
     * geometric fit within the case (@ref isFit), and stability of the
     * resulting structure via the predicted center of mass (@ref isFell).
     * On success, the box is stored and the case's center of mass is updated;
     * on failure, the object is left unchanged.
     *
     * @param gameBox The box to add (not modified).
     * @return true if added, false otherwise.
     */
    bool add(const GameBox &gameBox);

    /**
     * @brief Returns the runtime type of this object.
     *
     * Overrides GameBox::getType() to identify this object as a GameCase.
     *
     * @return BoxType::GameCase.
     */
    BoxType getType() const override;

    /**
     * @brief Returns the maximum capacity of the case.
     *
     * Set at construction and never changes.
     *
     * @return Maximum number of boxes the case can hold.
     */
    virtual std::size_t getSize() const;

    /**
     * @brief Prints the case's state and all stored boxes.
     *
     * Overrides GameBox::print(), adding capacity and contents on top of
     * the base fields.
     */
    void print() const override;
private:
    int64_t size;
    std::vector<GameBox> boxes;
protected:
    /**
     * @brief Updates the stored center of mass of the case.
     *
     * Replaces the current center of mass with a newly computed one, typically
     * obtained from @ref createNewCenterOfMass after a box has been successfully
     * added. Uses move semantics to take ownership of the passed pair.
     *
     * @param newCenterOfMass The new center of mass, passed as an rvalue reference
     *        so it can be moved rather than copied. Coordinates are in the case's
     *        local coordinate system.
     *
     * @note The rvalue reference (&&) reflects that the argument is always a
     *       temporary produced by @ref createNewCenterOfMass.
     */
    void changeCenterOfMass(std::pair<double, double> &&newCenterOfMass);
    /**
     * @brief Predicts the case's center of mass after adding a box.
     *
     * Computes a weighted average of two contributions:
     *   - the case's current center of mass, weighted by (1 + number of boxes
     *     already inside) — the case itself plus all stored boxes;
     *   - the center of mass of the candidate box, weighted by 1.
     *
     * The result is used to test stability before actually inserting the box,
     * without modifying the object.
     *
     * @param gameBox The box about to be added (not modified).
     * @return The hypothetical center of mass of the case after insertion,
     *         as (x, y) coordinates in the case's local coordinate system.
     *
     * @note Does NOT modify the object. The actual update is performed by
     *       @ref changeCenterOfMass once stability has been confirmed.
     *
     * @warning Assumes each box weighs 1, including the case itself.
     */
    std::pair<double, double> createNewCenterOfMass(const GameBox &gameBox) const;
    /**
     * @brief Determines whether the tower would fall for a given center of mass.
     *
     * Checks whether the provided center of mass lies inside the case's
     * rectangle, spanning from (x, y) to (x + width, y + length). If it does,
     * the structure is considered stable; if it falls outside these bounds,
     * the tower would topple.
     *
     * @param newCenterOfMass The candidate center of mass to test, expressed
     *        in the case's local coordinate system. Passed by const reference
     *        since std::pair is cheap to pass and is not modified.
     * @return true if the structure would fall (center of mass outside the
     *         case bounds), false if it is stable (inside the bounds).
     *
     * @note The boundary check is inclusive: a center of mass exactly on the
     *       edge of the case is treated as stable.
     *
     * @note This is a const method and does not modify the object.
     */
    bool isFell(const std::pair<double, double> &newCenterOfMass) const;

    /**
     * @brief Checks whether a box fits inside the case's boundaries.
     *
     * Returns true if the box's entire rectangle lies within the case's
     * rectangle; touching the boundary is allowed. Does not check
     * intersections with stored boxes or stability — see @ref add.
     */
    bool isFit(const GameBox &gameBox) const;
};


/****************************GameTower********************* */
/****************************GameTower********************* */
/**
 * @class GameTower
 * @brief A game tower class.
 *
 * Represents a tower that stores game boxes.
 * Boxes can be added to and removed from the top of the tower.
 *
 * The tower maintains its dimensions and center of mass,
 * updating them whenever its contents change.
 */
class GameTower: public GameCase {
public:
    /**
     * @brief Default constructor.
     *
     * Creates an empty tower with default dimensions and coordinates.
     */
    GameTower() = default;

    /**
     * @brief Move constructor.
     *
     * Creates a tower by transferring the resources and stored boxes
     * from another tower.
     *
     * @param tower The tower whose contents are moved.
     */
    GameTower(GameTower &&tower);

    /**
     * @brief Copy constructor.
     *
     * Creates a new tower by copying the properties and stored boxes
     * of another tower.
     *
     * @param tower The tower to copy from.
     */
    GameTower(const GameTower &tower);

    /**
     * @brief Destructor.
     *
     * Releases the resources owned by the tower.
     *
     * @note Defaulted; the vector automatically destroys its elements.
     */
    ~GameTower() = default;

    /**
     * @brief Copy assignment operator.
     *
     * Copies the properties and stored boxes from another tower.
     *
     * @param gameTower The tower to copy from.
     * @return A reference to the current tower.
     */
    GameTower& operator=(const GameTower& gameTower) = default;

    /**
     * @brief Move assignment operator.
     *
     * Transfers the properties and stored boxes from another tower.
     *
     * @param gameCase The tower whose resources are moved.
     * @return A reference to the current tower.
     */
    GameTower& operator=(GameTower&& gameCase) = default;

    /**
     * @brief Adds a game box to the top of the tower.
     *
     * Sets the specified coordinates for the box, checks whether it
     * fits within the tower's boundaries and whether the resulting
     * center of mass satisfies the stability condition.
     *
     * If the box is successfully added, the tower's center of mass
     * and dimensions are updated.
     *
     * @param gameBox The box to add. Its contents may be moved into the tower.
     * @param x The X coordinate at which the box is placed.
     * @param y The Y coordinate at which the box is placed.
     *
     * @return true if the box was successfully added, false otherwise.
     *
     * @note The first box establishes the initial geometry of the tower.
     */
    bool addLast(GameBox &&gameBox, double x, double y);

    /**
     * @brief Removes the topmost game box from the tower.
     *
     * Removes the last box stored in the tower and recalculates
     * the center of mass.
     *
     * If the removed box was the only box, the tower is reset
     * to its default empty state.
     *
     * @throws std::out_of_range If the tower is empty.
     */
    void removeLast();

    /**
     * @brief Removes all game boxes from the tower.
     *
     * Clears the internal storage and restores the tower's
     * default dimensions, coordinates and center of mass.
     */
    void clear();

    /**
     * @brief Gets the number of boxes stored in the tower.
     *
     * @return The number of stored boxes as std::size_t.
     */
    std::size_t getSize() const override;

    /**
     * @brief Gets the topmost game box.
     *
     * Returns the last box stored in the tower without creating
     * a copy of it.
     *
     * @return A constant reference to the topmost game box.
     *
     * @throws std::out_of_range If the tower is empty.
     */
    GameBox getLast() const;

    /**
     * @brief Replaces the topmost game box.
     *
     * Removes the current topmost box and attempts to add the
     * specified replacement box at the given coordinates.
     *
     * If the replacement cannot be added, the original box
     * is restored.
     *
     * @param box The replacement box.
     * @param x The X coordinate for the replacement box.
     * @param y The Y coordinate for the replacement box.
     *
     * @return true if the replacement was successful,
     *         false otherwise.
     *
     * @note If the replacement fails, the tower should retain
     *       its original contents.
     */
    bool replaceLast(GameBox &&box, double x, double y);

    /**
     * @brief Prints the tower's state to standard output.
     *
     * Displays information about the tower and its stored boxes.
     *
     * @note Overrides the print() method from the base class.
     */
    void print() const override;

    /**
     * @brief Returns the runtime type of the tower.
     *
     * @return BoxType::GameTower.
     */
    BoxType getType() const override;
private:
    /**
     * @brief Calculates the new center of mass of the tower.
     *
     * Calculates the center of mass after adding or removing a box.
     * Each stored box is assumed to have the same weight.
     *
     * @param gameBox The box being added or removed.
     * @param increase If true, calculates the center of mass after
     *                 adding the box; otherwise, calculates it after
     *                 removing the box.
     *
     * @return A pair containing the new X and Y coordinates
     *         of the tower's center of mass.
     */
    std::pair<double, double> createNewCenterOfMass(const GameBox &gameBox, bool increase);

    /**
     * @brief Inherited methods hidden from the public interface.
     *
     * Prevents using the GameCase methods for adding boxes directly
     * to the tower, since boxes must be added through addLast().
     */
    using GameCase::add, GameCase::optionToAdd;

    std::vector<GameBox> storage;
};