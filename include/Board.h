#ifndef BOARD_H
#define BOARD_H

/**
 * Board class - represents the game board boundaries
 * 
 * This class is responsible for:
 * - Storing the dimensions of the game board
 * - Checking if a position is within valid bounds
 * 
 * This demonstrates the Single Responsibility Principle - one class, one job.
 */
class Board {
public:
    /**
     * Constructor - creates a board with given dimensions
     * 
     * @param width  The width of the board (number of columns)
     * @param height The height of the board (number of rows)
     */
    Board(int width, int height);
    
    /**
     * Getter methods - provide read-only access to private members
     * 
     * The "const" at the end means these methods don't modify the object.
     * These are "inline" functions (defined in the header), which is
     * efficient for simple one-line functions.
     * 
     * The underscore suffix (width_, height_) is a common naming convention
     * for private member variables.
     */
    int getWidth() const { return width_; }
    int getHeight() const { return height_; }
    
    /**
     * Check if coordinates are within board boundaries
     * 
     * @param x The x-coordinate to check
     * @param y The y-coordinate to check
     * @return true if the position is valid, false if it's out of bounds
     */
    bool isInBounds(int x, int y) const;

private:
    // Private member variables - encapsulated data
    // These can only be accessed by Board member functions
    int width_;
    int height_;
};

#endif // BOARD_H

