#pragma once

// ============================================================================
// core/rules/TopNHeap.h - 融合点 05：Top-N 最小堆（推荐一周菜谱）
// @owner: 成员 B
// 数据结构动机：维护容量为 N 的最小堆，复杂度 O(M log N)，避免对全部 M 道菜谱
//               做全量 O(M log M) 排序。
// 单测重点：堆顶淘汰顺序、N=0、N > 候选总数、同分稳定性。
// ============================================================================

#include "rules/PreferenceScorer.h"

#include <algorithm>
#include <cstddef>
#include <queue>
#include <vector>

namespace t2 {

class TopNHeap {
public:
    explicit TopNHeap(std::size_t maxCount) : maxCount_(maxCount) {}

    /// TODO(B-4): 插入候选菜谱分数；若堆超过 maxCount_，弹出当前最低分元素
    void push(const ScoredRecipe& item) {
        if (maxCount_ == 0) return;
        // 提示：使用 std::priority_queue<..., std::vector<...>, MinCompare> 实现最小堆
        (void)item;
    }

    /// TODO(B-4): 弹出并返回按 score 降序排列的 Top-N 菜谱列表
    std::vector<ScoredRecipe> extractSortedDesc() {
        std::vector<ScoredRecipe> out;
        // TODO(B-4): 从最小堆逐个 pop 后 reverse
        return out;
    }

    std::size_t size() const { return heap_.size(); }
    bool empty() const { return heap_.empty(); }

private:
    struct MinCompare {
        bool operator()(const ScoredRecipe& a, const ScoredRecipe& b) const {
            if (a.score != b.score) return a.score > b.score; // 小分数优先放堆顶（先被淘汰）
            return a.recipeId < b.recipeId;
        }
    };

    std::size_t maxCount_ = 0;
    std::priority_queue<ScoredRecipe, std::vector<ScoredRecipe>, MinCompare> heap_;
};

} // namespace t2
