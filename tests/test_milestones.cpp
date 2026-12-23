// The play milestones the browser game announces: each one once, at the move
// that reaches it and not before.
#include <string>
#include <vector>

#include "check.h"
#include "sim/milestones.h"

using namespace cauldron;

int main() {
    Game g;
    Milestones milestones;
    std::vector<std::string> said;
    const auto watch = [&] { milestones.watch(milestonesReached(g), [&](const char* id) { said.push_back(id); }); };
    using L = std::vector<std::string>;

    watch();
    g.add(recipes()[0].steps[0]);
    watch();
    CHECK(said.empty());
    // A wrong brew is still a first stir, not a potion.
    g.stir();
    watch();
    CHECK(said == L{"first-stir"});
    g.pourOut();
    for (Ingredient i : recipes()[0].steps) g.add(i);
    watch();
    CHECK(said.size() == 1);
    g.stir();
    watch();
    CHECK(said == (L{"first-stir", "first-potion"}));
    g.next();
    watch();
    while (!g.done()) {
        const bool riddle = recipes()[static_cast<size_t>(g.recipe)].riddle;
        watch();
        CHECK((said.size() >= 3) == riddle);
        for (Ingredient i : recipes()[static_cast<size_t>(g.recipe)].steps) g.add(i);
        g.stir();
        watch();
        if (g.recipe + 1 < recipeCount()) CHECK(said.size() < 4);
        g.next();
        watch();
        if (said.size() >= 3) break;
    }
    CHECK(said == (L{"first-stir", "first-potion", "riddle-reached"}));
    while (!g.done()) {
        CHECK(said.size() == 3);
        for (Ingredient i : recipes()[static_cast<size_t>(g.recipe)].steps) g.add(i);
        g.stir();
        watch();
        if (g.recipe + 1 == recipeCount()) CHECK(said.back() == "all-potions");
        g.next();
    }
    watch();
    CHECK(said == (L{"first-stir", "first-potion", "riddle-reached", "all-potions"}));
    // Starting the book again says nothing twice.
    g = Game{};
    g.add(recipes()[0].steps[0]);
    g.stir();
    watch();
    CHECK(said.size() == 4);
    TEST_MAIN_END();
}
