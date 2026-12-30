#include "rules/PreferenceScorer.h"

namespace t2 {

double PreferenceScorer::score(const Recipe& recipe, const ScoringContext& /*ctx*/) const {
    // TODO(B-4):
    // 1. base = recipe.baseRating
    // 2. + hitFavoriteTagsCount * ctx.weights.favoriteTagWeight
    // 3. + hitNearExpiryIngredientCount * ctx.weights.nearExpiryBonusWeight
    // 4. - (in recentHistoryIds ? ctx.weights.historyPenaltyWeight : 0)
    // 5. + costBonus (避免除零)
    return recipe.baseRating;
}

std::vector<ScoredRecipe> PreferenceScorer::scoreAll(const std::vector<Recipe>& candidates,
                                                     const ScoringContext& ctx) const {
    std::vector<ScoredRecipe> result;
    result.reserve(candidates.size());
    for (const auto& r : candidates) {
        result.push_back(ScoredRecipe{r.id, score(r, ctx)});
    }
    return result;
}

} // namespace t2
