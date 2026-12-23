// Play milestones: how far a player has got, in the order they are met. The
// rules know nothing about them; the browser game watches the world and tells
// the arcade's page about each one once (app/web_main.cpp).
#pragma once

#include "sim/brew.h"

namespace cauldron {

constexpr const char* kMilestoneIds[] = {"first-stir", "first-potion", "riddle-reached", "all-potions"};

// Potions made: the one on show counts before the page moves on.
inline int potions(const Game& g) {
    return static_cast<int>(g.triesPerRecipe.size()) + (g.stirred && g.last.outcome == Outcome::Success ? 1 : 0);
}

// The ones this evening has reached: bit i for kMilestoneIds[i].
inline unsigned milestonesReached(const Game& g) {
    const bool reached[] = {
        g.stirred || !g.triesPerRecipe.empty(),
        potions(g) >= 1,
        !g.done() && recipes()[static_cast<size_t>(g.recipe)].riddle,
        potions(g) >= recipeCount()};
    unsigned bits = 0, bit = 1;
    for (bool r : reached) {
        if (r) bits |= bit;
        bit <<= 1;
    }
    return bits;
}

class Milestones {
public:
    // What a loaded save had already reached was earned in an earlier sitting.
    void start(unsigned reached) { announced_ |= reached; }
    // Calls announce(id) for each milestone reached for the first time.
    template <class Announce>
    void watch(unsigned reached, Announce announce) {
        const unsigned fresh = reached & ~announced_;
        announced_ |= reached;
        unsigned bit = 1;
        for (const char* id : kMilestoneIds) {
            if (fresh & bit) announce(id);
            bit <<= 1;
        }
    }

private:
    unsigned announced_ = 0;
};

}  // namespace cauldron
