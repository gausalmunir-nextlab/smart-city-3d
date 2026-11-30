#pragma once

// Road network: a north-south main road (along x = 0) and an east-west
// secondary road (along z = 0) crossing at a four-way intersection at the
// origin. Includes lane markings, road edges, curbs, sidewalks, zebra
// crossings and stop lines for every approach.
class Road {
public:
    void render() const;

private:
    void renderAsphalt() const;
    void renderSidewalks() const;
    void renderLaneMarkings() const;
    void renderCrosswalks() const;
    void renderStopLines() const;
};
