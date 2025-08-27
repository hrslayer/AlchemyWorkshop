#pragma once
#include <string>
#include <vector>
#include <unordered_map>
#include "potionrecipe.h"

class AlchemyWorkshop {
public:
    // 레시피 추가 시 자동으로 재고 3개 생성
    bool addRecipe(const std::string& name, const std::vector<std::string>& ingredients);

    // 목록/검색
    void displayAllRecipes() const;
    // 대소문자 무시, 정확 일치
    void searchByName(const std::string& name) const;      
    // 부분 문자열 매칭
    void searchByIngredient(const std::string& ingredient) const; 

    // 재고
    int  getStock(const std::string& name) const;
    // 재고 > 0 일 때 1개 지급
    void givePotion(const std::string& name);      
    // 공병 반환, 최대 3 제한
    void returnEmptyBottle(const std::string& name); 
    // 모든재고 출력
    void displayAllStocks() const;

private:
    int findRecipeIndexByName(const std::string& name) const;

private:
    std::vector<PotionRecipe> recipes;
    std::unordered_map<std::string, int> stock;
    static constexpr int kMaxStock = 3;
};
