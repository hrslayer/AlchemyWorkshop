#pragma once
#include <string>
#include <vector>

struct PotionRecipe {
    std::string potionName;
    std::vector<std::string> ingredients;

    PotionRecipe(const std::string& name, const std::vector<std::string>& ings)
        : potionName(name), ingredients(ings) {
    }
};
