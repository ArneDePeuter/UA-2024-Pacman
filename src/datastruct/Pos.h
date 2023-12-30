#ifndef PACMAN4_POS_H
#define PACMAN4_POS_H


class Pos {
private:
    float x, y;
public:
    Pos(float x, float y);
public:
    /**
     * Get the x value of the pos.
     * @return
     */
    [[nodiscard]] float getX() const;
    /**
     * Get the y value of the pos.
     * @return
     */
    [[nodiscard]] float getY() const;
    /**
     * Get the distance between two positions.
     * @param other
     * @return
     */
    [[nodiscard]] float getDist(const Pos& other) const;
public:
    /**
     * Move the position depending on the given offsets.
     * @param dx
     * @param dy
     */
    void move(float dx, float dy);
};


#endif //PACMAN4_POS_H
