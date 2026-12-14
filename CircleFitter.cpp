
#include "CircleFitter.h"
#include <cmath>
#include <algorithm>

bool CircleFitter::fitCircle(
    const std::vector<std::pair<int, int>>& points,
    FittedCircle& result,
    std::string& errorMessage)
{
    // Check the number of selected points.
    if (points.size() < 3)
    {
        errorMessage = "Select at least 3 points.";
        return false;
    }

    // Remove duplicate points.
    std::vector<std::pair<int, int>> uniquePoints;

    for (const auto& point : points)
    {
        if (std::find(uniquePoints.begin(), uniquePoints.end(), point)
            == uniquePoints.end())
        {
            uniquePoints.push_back(point);
        }
    }

    if (uniquePoints.size() < 3)
    {
        errorMessage = "At least 3 unique points are required.";
        return false;
    }

    // Calculate the summations.
    double sumX = 0, sumY = 0;
    double sumX2 = 0, sumY2 = 0;
    double sumXY = 0;
    double sumX3 = 0, sumY3 = 0;
    double sumX2Y = 0, sumXY2 = 0;

    for (const auto& point : uniquePoints)
    {
        double x = point.first;
        double y = point.second;

        double x2 = x * x;
        double y2 = y * y;

        sumX += x;
        sumY += y;
        sumX2 += x2;
        sumY2 += y2;
        sumXY += x * y;

        sumX3 += x2 * x;
        sumY3 += y2 * y;
        sumX2Y += x2 * y;
        sumXY2 += x * y2;
    }

    // Construct the 3 x 3 normal-equation system.
    double matrix[3][4] =
    {
        { sumX2, sumXY, sumX,
          -(sumX3 + sumXY2) },

        { sumXY, sumY2, sumY,
          -(sumX2Y + sumY3) },

        { sumX, sumY, (double)uniquePoints.size(),
          -(sumX2 + sumY2) }
    };

    // Find the largest matrix coefficient for scaling.
    double matrixScale = 0;

    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            if (!std::isfinite(matrix[i][j]))
            {
                errorMessage = "Invalid numerical values.";
                return false;
            }

            matrixScale = std::max(
                matrixScale, std::fabs(matrix[i][j]));
        }
    }

    if (matrixScale == 0)
    {
        errorMessage = "Invalid or degenerate point selection.";
        return false;
    }

    // Gaussian elimination with partial pivoting.
    for (int i = 0; i < 3; i++)
    {
        int pivotRow = i;

        for (int j = i + 1; j < 3; j++)
        {
            if (std::fabs(matrix[j][i]) >
                std::fabs(matrix[pivotRow][i]))
            {
                pivotRow = j;
            }
        }

        // Check numerical stability.
        if (std::fabs(matrix[pivotRow][i]) <
            1e-10 * matrixScale)
        {
            errorMessage =
                "Points are collinear or numerically unstable.";
            return false;
        }

        // Swap rows.
        for (int j = i; j < 4; j++)
        {
            std::swap(
                matrix[i][j],
                matrix[pivotRow][j]
            );
        }

        // Eliminate entries below the pivot.
        for (int j = i + 1; j < 3; j++)
        {
            double factor = matrix[j][i] / matrix[i][i];

            for (int k = i; k < 4; k++)
            {
                matrix[j][k] -= factor * matrix[i][k];
            }
        }
    }

    // Back substitution.
    double solution[3] = { 0, 0, 0 };

    for (int i = 2; i >= 0; i--)
    {
        double value = matrix[i][3];

        for (int j = i + 1; j < 3; j++)
        {
            value -= matrix[i][j] * solution[j];
        }

        solution[i] = value / matrix[i][i];

        if (!std::isfinite(solution[i]))
        {
            errorMessage = "Circle calculation failed.";
            return false;
        }
    }

    // Recover A, B and C.
    double A = solution[0];
    double B = solution[1];
    double C = solution[2];

    // Calculate the circle center.
    double centerX = -A / 2.0;
    double centerY = -B / 2.0;

    // Calculate radius squared.
    double radiusSquared =
        (A * A + B * B) / 4.0 - C;

    if (!std::isfinite(radiusSquared) ||
        radiusSquared <= 0)
    {
        errorMessage = "Calculated radius is invalid.";
        return false;
    }

    double radius = std::sqrt(radiusSquared);

    if (!std::isfinite(centerX) ||
        !std::isfinite(centerY) ||
        !std::isfinite(radius))
    {
        errorMessage = "Calculated circle is invalid.";
        return false;
    }

    // Store the result.
    result.centerX = centerX;
    result.centerY = centerY;
    result.radius = radius;

    errorMessage.clear();
    return true;
}
