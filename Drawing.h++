//
// Created by Prasoon Rai on 26/12/26.
//

#ifndef GLGALAXY_DRAWING_H
#define GLGALAXY_DRAWING_H

#include <glm/vec2.hpp>
#include <vector>
#include "globals.h++"
#include <glm/gtc/random.hpp>

std::vector<glm::vec2> GenerateRandomPointCoordinates(int number_of_point, float min_distance, glm::vec2 world_min, glm::vec2 world_max);

#endif //GLGALAXY_DRAWING_H