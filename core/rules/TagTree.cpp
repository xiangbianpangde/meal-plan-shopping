#include "rules/TagTree.h"

namespace t2 {

TagTree::TagTree() : root_(std::make_shared<TagTreeNode>()) {
    root_->tag = "ROOT";
}

void TagTree::addEdge(const std::string& /*parentTag*/, const std::string& /*childTag*/) {
    // TODO(B-3): 查找或创建 parentTag 节点，挂接 childTag 子节点（避免形成环）
}

std::vector<std::string> TagTree::expandSubtree(const std::string& tag) const {
    // TODO(B-3): DFS/BFS 返回 tag 及其全部子孙标签
    return {tag};
}

} // namespace t2
