// src/f4staging/f4blk_140840000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x14084c4f0
namespace f4m_14084c4f0 {
void FUN_14108bbf0(void* self, void* arg);
void FUN_140e8f060(void* self, void* arg);

struct PairData_14084c4f0 {
    void* first;
    void* second;
    void* third;
};

void FUN_14084c4f0(PairData_14084c4f0* self, void* rhs)
{
    FUN_14108bbf0(rhs, self->first);
    FUN_14108bbf0(rhs, self->second);
    FUN_140e8f060(&self->third, rhs);
}
}   // namespace f4m_14084c4f0

// @f4 0x14084c540
namespace f4m_14084c540 {
// A reference-counted engine object: vtable first, reference count second.
struct NiRefObject {
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement((long*)&refCount); }
    long DecRefCount() { return _InterlockedDecrement((long*)&refCount); }

    long refCount;
};

template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* object) {
        T* old = m_pObject;
        if (old != object) {
            if (object)
                object->IncRefCount();
            m_pObject = object;
            if (old) {
                long count = old->DecRefCount();
                if (count == 0)
                    old->DeleteThis();
            }
        }
        return *this;
    }

    T* m_pObject;
};

struct Target {
    NiPointer<NiRefObject> m_first;
    NiPointer<NiRefObject> m_second;
    uint64_t m_third;
};

extern NiRefObject* FUN_14108b190(void* object);
extern void FUN_140e8f110(void* dest, void* object);

// src: none; placeholder name.
void FUN_14084c540(Target* self, void* object)
{
    self->m_first = FUN_14108b190(object);
    self->m_second = FUN_14108b190(object);
    FUN_140e8f110(&self->m_third, object);
}
}   // namespace f4m_14084c540
