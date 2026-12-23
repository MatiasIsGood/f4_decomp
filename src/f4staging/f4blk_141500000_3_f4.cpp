// src/f4staging/f4blk_141500000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141503830
namespace f4m_141503830 {
// A Havok reference-counted object.  src: modding community (hkReferencedObject)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void Unk01();
    virtual void Unk02();
    virtual void deleteThisReferencedObject();

    void removeReference() {
        if (memSizeAndFlags != 0) {
            long old;
            long updated;
            do {
                old = referenceCount;
                updated = ((old - 1) ^ old) & 0xffff ^ old;
            } while (_InterlockedCompareExchange(&referenceCount, updated, old) != old);
            if (static_cast<uint16_t>(updated) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        volatile long referenceCount;
        struct {
            uint16_t count;
            uint16_t memSizeAndFlags;
        };
    };
};

// src: RTTI
class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

// A counted Havok pointer.  src: modding community (hkRefPtr)
template <class T>
struct hkRefPtr {
    ~hkRefPtr() {
        if (pointer) {
            pointer->removeReference();
        }
        pointer = 0;
    }

    T* pointer;
};

struct __declspec(novtable) ShapeHolder : hkBaseObject {
    ~ShapeHolder();

    uint64_t unk08;
    hkRefPtr<hkReferencedObject> shape;
};

ShapeHolder::~ShapeHolder() {
}
}   // namespace f4m_141503830
