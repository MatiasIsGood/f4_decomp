// src/f4staging/f4blk_1412c0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1412ce440
namespace f4m_1412ce440 {
class CountedObject {
public:
    virtual void DeleteThis(uint32_t flags);

    volatile long refCount;
};

// A counted pointer.  src: modding community (NiPointer)
class ObjectPointer {
public:
    ObjectPointer() : object(0) {}
    ~ObjectPointer() {
        CountedObject* held = object;
        if (held && _InterlockedDecrement(&held->refCount) == 0) {
            held->DeleteThis(1);
        }
    }
    operator CountedObject*() const { return object; }

    CountedObject* object;
};

class ObjectSource {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void GetObject(ObjectPointer& object);
};

// What the containment visitor looks for, and whether it found it.
struct ContainsVisitor {
    void* target;
    bool found;
};

void FUN_14041d820(CountedObject* object, ContainsVisitor* visitor);

struct VisitorOwner {
    uint8_t unk00[0x48];
    ObjectSource source;
};

// True when the owner's current object contains target.
bool FUN_1412ce440(VisitorOwner* owner, void* target) {
    ObjectPointer object;
    owner->source.GetObject(object);
    bool found = false;
    if (object) {
        ContainsVisitor visitor = { target, found };
        FUN_14041d820(object, &visitor);
        found = visitor.found;
    }
    return found;
}
}   // namespace f4m_1412ce440
