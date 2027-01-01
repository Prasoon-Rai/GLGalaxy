//
// Created by Prasoon Rai on 26/12/26.
//

#ifndef GLGALAXY_POINT_H
#define GLGALAXY_POINT_H

#include <glm/vec2.hpp>
#include <vector>
#include <glm/vec3.hpp>
#include <glm/gtc/random.hpp>

std::vector<glm::vec2> GenerateRandomPointCoordinates(int number_of_point, float min_distance, glm::vec2 world_min, glm::vec2 world_max);

std::vector<glm::vec3> GenerateRandom3DPoints(int count, glm::vec3 worldMin, glm::vec3 worldMax);

std::vector<glm::vec3> GenerateRandom3DPointsInCircle(int count, glm::vec3 axisRadius);

std::vector<glm::vec3> GenerateExponentialDisk(int count, float hR, float hz);

std::vector<glm::vec3> GenerateArchimedeanSpiralDisk(int count, int number_of_arms, float spiral_twist, float particle_spread, float hR, float hZ);

std::vector<glm::vec3> GenerateLogarithmicSpiralDisk(int count, int number_of_arms, float pitch_angle, float particle_spread, float hR, float hZ);

std::vector<glm::vec3> GenerateGalacticBulge(int count, glm::vec3 standard_deviation);

#endif //GLGALAXY_POINT_H