#include "alchemyworkshop.h"
#include <algorithm>
#include <cctype>
#include <iostream>

using namespace std;

int AlchemyWorkshop::findRecipeIndexByName(const string& name) const {
    for (size_t i = 0; i < recipes.size(); ++i) {
        if (recipes[i].potionName == name) return static_cast<int>(i);
    }
    return -1;
}

//1.레시피 추가
bool AlchemyWorkshop::addRecipe(const string& name, const vector<string>& ingredients) {
    if (findRecipeIndexByName(name) != -1) {
        cout << ">> '" << name << "' 은(는) 이미 존재합니다. 추가하지 않습니다.\n";
        return false;
    }
    recipes.emplace_back(name, ingredients);
    stock[name] = kMaxStock; 
    cout << ">> 새로운 레시피 '" << name << "'이(가) 추가되었습니다. (초기 재고: " << kMaxStock << ")\n";
    return true;
}

//2.모든 레시피 출력
void AlchemyWorkshop::displayAllRecipes() const {
    if (recipes.empty()) {
        cout << "아직 등록된 레시피가 없습니다.\n";
        return;
    }
    cout << "\n--- [ 전체 레시피 목록 ] ---\n";
    for (const auto& r : recipes) {
        cout << "- 물약 이름: " << r.potionName << " (재고: " << getStock(r.potionName) << ")\n";
        cout << "  > 필요 재료: ";
        for (size_t j = 0; j < r.ingredients.size(); ++j) {
            cout << r.ingredients[j] << (j + 1 < r.ingredients.size() ? ", " : "");
        }
        cout << "\n";
    }
    cout << "---------------------------\n";
}

//3.이름으로찾기
void AlchemyWorkshop::searchByName(const string& name) const {   
    string keyLower = name;
    for (const auto& r : recipes) {
        if (r.potionName == keyLower) {
            cout << "\n[검색 결과]\n";
            cout << "- 물약 이름: " << r.potionName << " (재고: " << getStock(r.potionName) << ")\n";
            cout << "  > 필요 재료: ";
            for (size_t j = 0; j < r.ingredients.size(); ++j) {
                cout << r.ingredients[j] << (j + 1 < r.ingredients.size() ? ", " : "");
            }
            cout << "\n";
            return;
        }
    }
    cout << "해당 이름의 물약을 찾지 못했습니다.\n";
}

//4.재료로 찾기
void AlchemyWorkshop::searchByIngredient(const string& ingredient) const {
    string needle = ingredient;
    bool found = false;
    for (const auto& r : recipes) {
        for (const auto& ing : r.ingredients) {
            if (ing.find(needle) != string::npos) {
                if (!found) {
                    cout << "\n[재료 검색 결과: '" << ingredient << "']\n";
                    found = true;
                }
                cout << "- " << r.potionName << " (재고: " << getStock(r.potionName) << ")\n";
                break;
            }
        }
    }
    if (!found) cout << "해당 재료를 포함한 레시피가 없습니다.\n";
}

//5. 재고확인
int AlchemyWorkshop::getStock(const string& name) const {
    auto it = stock.find(name);
    if (it == stock.end()) return 0;
    return it->second;
}

//6. 물약지급
void AlchemyWorkshop::givePotion(const string& name) {
    auto it = stock.find(name);
    if (it == stock.end()) {
        cout << "해당 물약은 존재하지 않습니다.\n";
        return;
    }
    if (it->second > 0) {
        it->second -= 1;
        cout << ">> '" << name << "' 1개 지급 완료. (남은 재고: " << it->second << ")\n";
    }
    else {
        cout << ">> '" << name << "' 재고가 없습니다. 지급할 수 없습니다.\n";
    }
}

//7. 물약회수
void AlchemyWorkshop::returnEmptyBottle(const string& name) {
    auto it = stock.find(name);
    if (it == stock.end()) {
        cout << "해당 물약은 존재하지 않습니다.\n";
        return;
    }
    if (it->second < kMaxStock) {
        it->second += 1;
        cout << ">> '" << name << "' 공병 반환 처리. (현재 재고: " << it->second << ")\n";
    }
    else {
        cout << ">> '" << name << "' 재고가 이미 최대치(" << kMaxStock << ")입니다. 반환 처리하지 않습니다.\n";
    }
}

//8. 모든재고출력
void AlchemyWorkshop::displayAllStocks() const {
    if (recipes.empty()) {
        cout << "아직 등록된 레시피가 없습니다.\n";
        return;
    }

    cout << "\n--- [ 전체 포션 재고 ] ---\n";
    for (const auto& r : recipes) {
        cout << "- " << r.potionName << " : " << getStock(r.potionName) << "\n";
    }
    cout << "-------------------------\n";
}

