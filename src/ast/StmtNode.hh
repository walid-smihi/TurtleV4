#pragma once

class Driver;

namespace ast {

struct StmtNode {
    virtual ~StmtNode() = default;
    virtual void exec(Driver& d) const = 0;
};

} // namespace ast
