// src/f4staging/f4blk_1426e0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "Setting.h"

// @f4 0x1426e9860
namespace f4m_1426e9860 {
__declspec(thread) char DAT_tls_pad[0x9c0];


namespace BSScript {
class BoundScript {
public:
    enum class DiffType { One = 1, Two = 2, Three = 3 };
};
class MergedBoundScript : public BoundScript {
public:
    BoundScript::DiffType GetDiffType() const;
    char pad[0x40];
};
}

class BSScrapArrayAllocator {};

template <class T, class A>
class BSTArray {
public:
    unsigned int Add(const T& value);
};

class Context {
public:
    void* array;
    bool flag;
    char pad[7];
};

struct TlsGuard {
    unsigned int previous;
    TlsGuard() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x16; }
    ~TlsGuard() { DAT_146a8c9c0 = previous; }
};

int FUN_1426e9860(Context* self, void* arg2, BSScript::MergedBoundScript* script) {
    TlsGuard guard;
    if (script->GetDiffType() != BSScript::BoundScript::DiffType::Three || self->flag) {
        ((BSTArray<BSScript::MergedBoundScript, BSScrapArrayAllocator>*)self->array)->Add(*script);
    }
    return 1;
}
}   // namespace f4m_1426e9860
