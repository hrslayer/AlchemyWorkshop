#include <iostream>
#include <limits>
#include <string>
#include <vector>
#include "alchemyworkshop.h"

using namespace std;

// 문자열 입력
string EnterText(const string& prompt) {
    std::cout << prompt;
    std::string s;

    if (!std::cin.good()) {
        std::cin.clear();
    }

    std::getline(std::cin >> std::ws, s);
    return s;
}

int main() {
    AlchemyWorkshop shop;

    while (true) {
        cout << "=== 연금술 공방 관리 시스템 ===\n";
        cout << "1. 레시피 추가\n";
        cout << "2. 모든 레시피 출력\n";
        cout << "3. 물약 이름으로 검색\n";
        cout << "4. 재료로 검색\n";
        cout << "5. 재고 조회(이름)\n";
        cout << "6. 물약 지급(이름)\n";
        cout << "7. 공병 반환(이름)\n";
        cout << "8. 모든 포션 재고 출력\n";
        cout << "9. 종료\n";

        int choice;
        cout << "선택: ";
        cin >> choice;

        if (choice == 1) {
            string name = EnterText("물약 이름: ");

            vector<string> ingredients_input;
            cout << "필요한 재료들을 입력하세요. (입력 완료 시 '끝' 입력)\n";
            while (true) {
                string ing = EnterText("재료 입력: ");
                if (ing == "끝") break;
                if (!ing.empty()) ingredients_input.push_back(ing);
            }
            if (!ingredients_input.empty()) {
                shop.addRecipe(name, ingredients_input);
            }
            else {
                cout << ">> 재료가 입력되지 않아 레시피 추가를 취소합니다.\n";
            }

        }
        else if (choice == 2) {
            shop.displayAllRecipes();

        }
        else if (choice == 3) {
            shop.searchByName(EnterText("검색할 물약 이름: "));

        }
        else if (choice == 4) {
            shop.searchByIngredient(EnterText("검색할 재료 : "));

        }
        else if (choice == 5) {
            string name = EnterText("재고를 조회할 물약 이름: ");
            cout << ">> '" << name << "' 현재 재고: " << shop.getStock(name) << "\n";

        }
        else if (choice == 6) {
            shop.givePotion(EnterText("지급할 물약 이름: "));

        }
        else if (choice == 7) {
            shop.returnEmptyBottle(EnterText("공병을 반환할 물약 이름: "));

        }
        else if (choice == 8) {
            shop.displayAllStocks();
        }
        else if (choice == 9) {
            cout << "공방 문을 닫습니다...\n";
            break;

        }
        else {
            cout << "잘못된 선택입니다. 다시 시도하세요.\n";
        }
    }
    return 0;
}
