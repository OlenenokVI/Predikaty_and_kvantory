#include <iostream>
#include <string>
#include <algorithm> 
#include <windows.h>


struct NPC {
    std::string name;          // Имя
    bool inDarkForest;         // Находится в Темном лесу?
    bool isInGame;             // Находится в игре?
    bool isPlayer;             // Это персонаж игрока?
    int level;                 // Уровень
    bool hasDragonSlayer;      // Есть ачивка "Убийца драконов"?
    bool isFrozen;             // Статус "Заморожен"?
    bool isBurning;            // Статус "Горит"?
    bool isEnemy;              // Это враг?
    bool isDefeated;           // Враг побежден?
};

// В лесу нет тех, кто не в игре
bool checkRule1(const NPC world[], int count) {
    return std::none_of(world, world + count, [](const NPC& npc) {
        return npc.inDarkForest && !npc.isInGame;
        });
}

// хотя бы один игрок 100 уровня с ачивкой
bool checkRule2(const NPC world[], int count) {
    return std::any_of(world, world + count, [](const NPC& npc) {
        return npc.isPlayer && npc.level == 100 && npc.hasDragonSlayer;
        });
}

// Нет игроков, которые одновременно горят и заморожены
bool checkRule3(const NPC world[], int count) {
    return std::none_of(world, world + count, [](const NPC& npc) {
        return npc.isPlayer && npc.isFrozen && npc.isBurning;
        });
}

// Есть хоть один непобежденный враг
bool checkRule4(const NPC world[], int count) {
    return std::any_of(world, world + count, [](const NPC& npc) {
        return npc.isEnemy && !npc.isDefeated;
        });
}

// поиск нарушителя для Правила 1 (в лесу, но не в игре)
std::string findRule1Violator(const NPC world[], int count) {
    auto it = std::find_if(world, world + count, [](const NPC& npc) {
        return npc.inDarkForest && !npc.isInGame;
        });

    if (it != world + count) {
        return it->name;
    }
    return "Нет нарушителей";
}

// поиск нарушителя для Правила 3 (горит и мерзнет)
std::string findRule3Violator(const NPC world[], int count) {
    auto it = std::find_if(world, world + count, [](const NPC& npc) {
        return npc.isPlayer && npc.isFrozen && npc.isBurning;
        });
    if (it != world + count) {
        return it->name;
    }
    return "Нет нарушителей";
}

// для вывода результатов тестов (сделал вывод красивее)
void printTestResult(std::string ruleName, bool result) {
    std::cout << "  " << ruleName << ": " << (result ? "СОБЛЮДЕНО" : "НАРУШЕНО")
        << std::endl;
}

int main() {
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    std::cout << "ПРАВИЛО 1 (Темный лес):\n";
    std::cout << "  1. Логика предикатов: НЕ СУЩЕСТВУЕТ x (Forest(x) И НЕ InGame(x))\n";
    std::cout << "  2. Эквивалент (Any/All): std::none_of( ... inDarkForest && !isInGame)\n\n";

    std::cout << "ПРАВИЛО 2 (Герой):\n";
    std::cout << "  1. Логика предикатов: СУЩЕСТВУЕТ x (Player(x) И MaxLevel(x) И DragonSlayer(x))\n";
    std::cout << "  2. Эквивалент (Any/All): std::any_of( ... isPlayer && level==100 && hasDragonSlayer)\n\n";

    std::cout << "ПРАВИЛО 3 (Статусы):\n";
    std::cout << "  1. Логика предикатов: НЕ СУЩЕСТВУЕТ x (Player(x) И Frozen(x) И Burning(x))\n";
    std::cout << "  2. Эквивалент (Any/All): std::none_of( ... isPlayer && isFrozen && isBurning)\n\n";

    std::cout << "ПРАВИЛО 4 (Враги):\n";
    std::cout << "  1. Логика предикатов: СУЩЕСТВУЕТ x (Enemy(x) И НЕ Defeated(x))\n";
    std::cout << "  2. Эквивалент (Any/All): std::any_of( ... isEnemy && !isDefeated)\n\n";

    std::cout << "===============================================================\n";
    std::cout << "\t\t\t Тесты\n";

    std::cout << "\n--- 1 ---" << std::endl;

    NPC emptyWorld[1];
    int countEmpty = 0;
    printTestResult("Правило 1", checkRule1(emptyWorld, countEmpty)); 
    printTestResult("Правило 2", checkRule2(emptyWorld, countEmpty)); 
    printTestResult("Правило 3", checkRule3(emptyWorld, countEmpty)); 
    printTestResult("Правило 4", checkRule4(emptyWorld, countEmpty)); 

    std::cout << "\n--- 2 ---" << std::endl;

    // Порядок: имя, вЛесу, вИгре, игрок, лвл, убийца, заморожен, горит, враг, побежден
    NPC perfectWorld[4] = {
        { "Вася",   false, true,  true,  100, true,  false, false, false, false },
        { "Эльф",   true,  true,  true,  10,  false, false, false, false, false },
        { "Дракон", false, true,  false, 90,  false, false, false, true,  false },
        { "Гоблин", false, true,  false, 5,   false, false, false, true,  true }
    };
    printTestResult("Правило 1", checkRule1(perfectWorld, 4));
    printTestResult("Правило 2", checkRule2(perfectWorld, 4));
    printTestResult("Правило 3", checkRule3(perfectWorld, 4));
    printTestResult("Правило 4", checkRule4(perfectWorld, 4));

    std::cout << "\n--- 3 ---" << std::endl;

    NPC oneViolatorWorld[5] = {
        { "Вася",   false, true,  true,  100, true,  false, false, false, false },
        { "Эльф",   true,  true,  true,  10,  false, false, false, false, false },
        { "Дракон", false, true,  false, 90,  false, false, false, true,  false },
        { "Гоблин", false, true,  false, 5,   false, false, false, true,  true },
        { "Призрак", true, false, false, 1, false, false, false, false, false } // Нарушитель!
    };
    printTestResult("Правило 1", checkRule1(oneViolatorWorld, 5));
    std::cout << "нарушил: " << findRule1Violator(oneViolatorWorld, 5) << std::endl;

    std::cout << "\n--- 4 ---" << std::endl;

    NPC multipleViolatorsWorld[6] = {
        { "Вася",   false, true,  true,  100, true,  false, false, false, false },
        { "Эльф",   true,  true,  true,  10,  false, false, false, false, false },
        { "Дракон", false, true,  false, 90,  false, false, false, true,  false },
        { "Гоблин", false, true,  false, 5,   false, false, false, true,  true },
        { "Петя", false, true, true, 50, false, true, true, false, false }, // Нарушитель
        { "Коля", false, true, true, 60, false, true, true, false, false }  // Нарушитель
    };
    printTestResult("Правило 3", checkRule3(multipleViolatorsWorld, 6));
    std::cout << "нарушил: " << findRule3Violator(multipleViolatorsWorld, 6) << " (он горит и мерзнет)" << std::endl;

    std::cout << "\n--- 5 ---" << std::endl;

    NPC edgeCaseWorld[4] = {
        { "Вася",   false, true,  true,  100, false, false, false, false, false }, // Ачивки нет!
        { "Эльф",   true,  true,  true,  10,  false, false, false, false, false },
        { "Дракон", false, true,  false, 90,  false, false, false, true,  false },
        { "Гоблин", false, true,  false, 5,   false, false, false, true,  true }
    };
    printTestResult("Правило 2", checkRule2(edgeCaseWorld, 4));
    std::cout << "Ошибка: Вася достиг 100 уровня, но не получил ачивку." << std::endl;

    std::cout << "\n--- 6: Все враги побеждены ---" << std::endl;

    NPC allEnemiesDefeatedWorld[4] = {
        { "Вася",   false, true,  true,  100, true,  false, false, false, false },
        { "Эльф",   true,  true,  true,  10,  false, false, false, false, false },
        { "Дракон", false, true,  false, 90,  false, false, false, true,  true }, // Побежден!
        { "Гоблин", false, true,  false, 5,   false, false, false, true,  true }
    };
    printTestResult("Правило 4", checkRule4(allEnemiesDefeatedWorld, 4));
    std::cout << "Ошибка: И Дракон, и Гоблин уже побеждены. Живых врагов нет" << std::endl;

    return 0;
}