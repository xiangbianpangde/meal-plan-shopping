#pragma once

// ============================================================================
// core/rules/TagTree.h - 融合点 01：标签多叉树
// @owner: 成员 B
// 作用：表达标签层级（例如 "口味/清淡"、"场景/快手"），配合 TagIndex 展开子标签。
// ============================================================================

#include <memory>
#include <string>
#include <vector>

namespace t2 {

struct TagTreeNode {
    std::string tag;
    std::vector<std::shared_ptr<TagTreeNode>> children;
};

class TagTree {
public:
    TagTree();

    /// TODO(B-3): 插入父子标签关系（如 parent="口味", child="清淡"）
    void addEdge(const std::string& parentTag, const std::string& childTag);

    /// TODO(B-3): 展开指定标签及其所有后代标签
    std::vector<std::string> expandSubtree(const std::string& tag) const;

private:
    std::shared_ptr<TagTreeNode> root_;
};

} // namespace t2
