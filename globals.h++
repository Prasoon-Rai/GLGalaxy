//
// Created by Prasoon Rai on 26/12/26.
//

#ifndef GLGALAXY_GLOBALS_H
#define GLGALAXY_GLOBALS_H

#include <numbers>
#include <glm/glm.hpp>

// Numerical Constants
const float PI = std::numbers::pi;

inline float ScreenWidth = 1280.0f;
inline float ScreenHeight = 720.0f;

inline bool Quit = false;

// Background variables
inline int backgroundStarCount = 1700;
inline float backgroundStarMinDistance = 0.02f;

// Dust variables
inline int dustCount = 10000;

inline glm::mat4 model(1.0f);

inline float dustcloudrotationSpeed = 0.5f;

// Bulge variables
inline int bulgeCount = 5000;

#endif //GLGALAXY_GLOBALS_H