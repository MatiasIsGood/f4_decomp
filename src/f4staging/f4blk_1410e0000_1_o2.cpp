// src/f4staging/f4blk_1410e0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1410e17a0
namespace f4m_1410e17a0 {
class TargetVisitor {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void Visit(void* target);
};

struct VisitorStorage {
    void* vtable;
    void* data;
};

struct Actor;
void FUN_14108bbf0(Actor* actor, void* key);
void FUN_140f3fe10(VisitorStorage* visitor, Actor* actor);
void FUN_140f3fe30(VisitorStorage* visitor);

struct TargetInfo {
    void FUN_1410e17a0(Actor* actor);

    void* key;
    uint64_t target;
};

// Updates the actor and visits the target with a temporary visitor.
void TargetInfo::FUN_1410e17a0(Actor* actor) {
    FUN_14108bbf0(actor, key);
    VisitorStorage visitor;
    FUN_140f3fe10(&visitor, actor);
    reinterpret_cast<TargetVisitor*>(&visitor)->Visit(&target);
    FUN_140f3fe30(&visitor);
}
}   // namespace f4m_1410e17a0
