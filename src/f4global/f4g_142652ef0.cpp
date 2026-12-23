#include "f4_common.h"

// FUN_142652ef0: scalar deleting destructor for Callback_142652ef0
// src: reasoned

void __cdecl FreeDefaultAlignedAllocation(void* p);

namespace bnet {

struct CallbackOwnedPointer {
    void* m_ptr;
    void (*m_deleter)(void*);

    ~CallbackOwnedPointer() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }
};

class Callback_142652ef0 {
    CallbackOwnedPointer m_ptr0;
    CallbackOwnedPointer m_ptr1;

public:
    void operator delete(void* p) {
        ::FreeDefaultAlignedAllocation(p);
    }
};

template<class T> void trigger(T* p) {
    delete p;
}

template void trigger<Callback_142652ef0>(Callback_142652ef0*);

} // namespace bnet
