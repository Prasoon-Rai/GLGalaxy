//
// Created by Prasoon Rai on 26/12/26.
//

#include "Point.h++"
#include "../globals.h++"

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
    std::vector<glm::vec3> output;
    output.reserve(count);

    for (int i = 0; i < count; i++) {
        output.push_back(glm::linearRand(worldMin, worldMax));
    }

    return output;
}

std::vector<glm::vec3> GenerateRandom3DPointsInCircle(int count, glm::vec3 axisRadius) {
    std::vector<glm::vec3> output;
    output.reserve(count);

    for (int i = 0; i < count; i++) {
        float u = glm::linearRand(0.0f, 1.0f);
        float v = glm::linearRand(0.0f, 1.0f);
        float w = glm::linearRand(0.0f, 1.0f);

        float r = u;
        float theta = 2.0f * PI * v;
        float phi = PI * w;

        float x = axisRadius.x * r * glm::sin(phi) * glm::cos(theta);
        float y = axisRadius.y * r * glm::sin(phi) * glm::sin(theta);
        float z = axisRadius.z * r * glm::cos(phi);

        output.push_back(glm::vec3(x, y, z));
    }

    return output;
}

std::vector<glm::vec3> GenerateExponentialDisk(int count, float hR, float hZ) {
    std::vector<glm::vec3> output;
    output.reserve(count);

    for (int i = 0; i < count; i++) {
        float u1 = glm::linearRand(1e-6f, 1.0f);
        float u2 = glm::linearRand(1e-6f, 1.0f);
        float u3 = glm::linearRand(1e-6f, 1.0f);
        float v  = glm::linearRand(0.0f, 1.0f);

        float r = -hR * std::log(u1 * u2);
        float theta = 2.0f * PI * v;

        float sign = (glm::linearRand(0.0f, 1.0f) < 0.5f) ? -1.0f : 1.0f;
        float y = sign * (-hZ * std::log(u3));

        float x = r * glm::cos(theta);
        float z = r * glm::sin(theta);

        output.emplace_back(x, y, z);
    }

    return output;
}

std::vector<glm::vec3> GenerateArchimedeanSpiralDisk(int count, int number_of_arms, float spiral_twist, float particle_spread, float hR, float hZ) {
    std::vector<glm::vec3> output;
    output.reserve(count);

    for (int i = 0; i < count; i++) {
        float u1 = glm::linearRand(1e-6f, 1.0f);
        float u2 = glm::linearRand(1e-6f, 1.0f);
        float u3 = glm::linearRand(1e-6f, 1.0f);

        float r = -hR * std::log(u1 * u2);

        int arm  = glm::linearRand(0, number_of_arms);
        float scatter = glm::linearRand(-particle_spread, particle_spread);

        float theta = (2.0f * PI) / static_cast<float>(arm) + (spiral_twist * r) + scatter;

        float sign = (glm::linearRand(0.0f, 1.0f) < 0.5f) ? -1.0f : 1.0f;
        float y = sign * (-hZ * std::log(u3));

        float x = r * glm::cos(theta);
        float z = r * glm::sin(theta);

        output.emplace_back(x, y, z);
    }

    return output;
}

std::vector<glm::vec3> GenerateLogarithmicSpiralDisk(int count, int number_of_arms, float pitch_angle, float particle_spread, float hR, float hZ) {
    std::vector<glm::vec3> output;
    output.reserve(count);

    for (int i = 0; i < count; i++) {
        float u1 = glm::linearRand(1e-6f, 1.0f);
        float u2 = glm::linearRand(1e-6f, 1.0f);
        float u3 = glm::linearRand(1e-6f, 1.0f);

        float r = -hR * std::log(u1 * u2);

        int arm = glm::linearRand(0, number_of_arms - 1);
        float scatter = glm::linearRand(-particle_spread, particle_spread);

        float theta = ((2.0f * PI / static_cast<float>(number_of_arms)) * arm) + (glm::log(r / hR) / glm::tan(glm::radians(pitch_angle))) + scatter;

        float sign = (glm::linearRand(0.0f, 1.0f) < 0.5f) ? -1.0f : 1.0f;
        float y = sign * (-hZ * std::log(u3));

        float x = r * glm::cos(theta);
        float z = r * glm::sin(theta);

        output.emplace_back(x, y, z);
    }

    return output;
}

std::vector<glm::vec3> GenerateGalacticBulge(int count, glm::vec3 standard_deviation) {
    std::vector<glm::vec3> output;
    output.reserve(count);

    for (int i = 0; i < count; i++) {
        output.push_back(glm::gaussRand(glm::vec3(0.0f), glm::vec3(1.0f)) * standard_deviation);
    }

    return output;
}