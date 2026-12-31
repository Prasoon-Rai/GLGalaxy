//
// Created by Prasoon Rai on 26/12/26.
//

#include "Point.h++"

std::vector<glm::vec2> GenerateRandomPointCoordinates(int number_of_point, float min_distance, glm::vec2 world_min, glm::vec2 world_max) {
    std::vector<glm::vec2> output; // the output vector
    output.reserve(number_of_point);

    while (output.size() < number_of_point) {
        glm::vec2 candidate = glm::linearRand(world_min, world_max);

        bool overlap = false;

        for (const glm::vec2& existing : output) {
            if (glm::distance(existing, candidate) < min_distance) {
                overlap = true;
                break;
            }
        }

        if (overlap == false) {
            output.push_back(candidate);
        }
    }
    return output;
}

std::vector<glm::vec3> GenerateRandom3DPoints(int count, glm::vec3 worldMin, glm::vec3 worldMax) {
    std::vector<glm::vec3> points;
    points.reserve(count);

    for (int i = 0; i < count; i++) {
        points.push_back(glm::linearRand(worldMin, worldMax));
    }

    return points;
}