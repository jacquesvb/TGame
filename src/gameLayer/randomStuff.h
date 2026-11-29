#pragma once
#include <random>
#include <raylib.h>

//  Returns a float in [min, max]
float getRandomFloat(std::ranlux24_base &rng, float min, float max);

// Returns on int in [min, max]
int getRandomInt(std::ranlux24_base &rng, int min, int max);

bool getRandomChance(std::ranlux24_base &rng, float chancer);