
#ifndef CircleFitter_h
#define CircleFitter_h

#include <vector>
#include <utility>
#include <string>

struct FittedCircle
{
    double centerX;
    double centerY;
    double radius;
};

class CircleFitter
{
public:
    static bool fitCircle(
        const std::vector<std::pair<int, int>>& points,
        FittedCircle& result,
        std::string& errorMessage
    );
};

#endif
#pragma once
