#include "f4_common.h"

// FUN_14268c380: scalar deleting destructor of the bnet HTTP request element.
// src: sibling teardown disassembly

void __cdecl FreeDefaultAlignedAllocation(void* p);
extern "C" void FUN_142612120(void*) throw(...);
extern "C" { extern void (*const DAT_1465a34c0)(void*); }

namespace bnet {

struct PtrTriple {
    void* m_ptr08;
    void* m_ptr10;
    void* m_ptr18;
    ~PtrTriple() {
        if (m_ptr08) {
            DAT_1465a34c0(m_ptr08);
            m_ptr08 = 0;
            m_ptr10 = 0;
            m_ptr18 = 0;
        }
    }
};

struct FieldGuard {
    char m_pad[0x20];
    ~FieldGuard() { FUN_142612120(this); }
};

struct FlagGuard {
    char m_flag;
    char m_pad[7];
    ~FlagGuard() { if (m_flag) m_flag = 0; }
};

class RequestElement {
    char       m_pad00[8];
    PtrTriple  m_ptrs;
    char       m_pad20[0x38 - 0x20];
    FieldGuard m_field;
    char       m_pad58[0x290 - 0x58];
    FlagGuard  m_flag;

public:
    void operator delete(void* p) { ::FreeDefaultAlignedAllocation(p); }
};

template <class T> void trigger(T* p) { delete p; }
template void trigger<RequestElement>(RequestElement*);

} // namespace bnet
