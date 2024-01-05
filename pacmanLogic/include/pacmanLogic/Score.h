#ifndef PACMANLOGIC_SCORE_H
#define PACMANLOGIC_SCORE_H

#include "./listener/PointsListener.h"

class Score: public PointsListener {
public:
    float points_;
public:
    Score();
public:
    /**
     * Points get applied to the score class
     * @param points
     * @return
     */
    bool onPoints(float points) override;
    /**
     * Add points to the score, can be negative
     * @param points
     */
    void addPoints(float points);
public:
    /**
     * Get the current points
     * @return
     */
    [[nodiscard]] float getPoints() const;
};


#endif //PACMANLOGIC_SCORE_H
