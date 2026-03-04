#pragma once

#include <vector>

struct Position {
    int x, y;
    bool operator==(const Position& other) const {
        return x == other.x && y == other.y;
    }
};

// Custom hash for the Position struct
struct PosHash {
    std::size_t operator()(const Position& p) const {
        return std::hash<int>{}(p.x) ^ (std::hash<int>{}(p.y) << 1);
    }
};
