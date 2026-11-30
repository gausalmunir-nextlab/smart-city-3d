#pragma once

enum class TreeStyle {
    ROUND,     // deciduous: stacked spheres
    CONIFER    // pine: stacked cones
};

// Primitive tree: cylinder trunk + sphere or cone foliage.
class Tree {
public:
    Tree() = default;
    Tree(float x, float z, float scale, TreeStyle style, int seed = 0);

    void setPosition(float x, float z) { x_ = x; z_ = z; }
    void setScale(float scale) { scale_ = scale; }
    void render() const;

private:
    float x_ = 0.0f, z_ = 0.0f;
    float scale_ = 1.0f;
    TreeStyle style_ = TreeStyle::ROUND;
    int seed_ = 0;
};
