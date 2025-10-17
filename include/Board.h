#ifndef BOARD_H
#define BOARD_H

class Board {
public:
    Board(int width, int height);
    
    int getWidth() const { return width_; }
    int getHeight() const { return height_; }
    
    bool isInBounds(int x, int y) const;

private:
    int width_;
    int height_;
};

#endif // BOARD_H

