// src/f4staging/f4blk_1420f0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1420f5380
namespace f4m_1420f5380 {
namespace Scaleform {

class RefCountNTSImpl {
public:
    uint64_t vtable;
    mutable int32_t RefCount;
    void AddRef() const { RefCount++; }
    void Release() const;
};

template <class C>
class Ptr {
public:
    C* pObject;
    Ptr(const Ptr<C>& src) {
        if (src.pObject) src.pObject->AddRef();
        pObject = src.pObject;
    }
    ~Ptr() {
        if (pObject) pObject->Release();
    }
    const Ptr<C>& operator=(const Ptr<C>& src) {
        if (src.pObject) src.pObject->AddRef();
        if (pObject) pObject->Release();
        pObject = src.pObject;
        return *this;
    }
    operator C*() const { return pObject; }
};

namespace GFx {

class InteractiveObject : public RefCountNTSImpl {
public:
    uint8_t unk10[0xac];
    int16_t TabIndex;
};

class TabIndexSortFunctor {
public:
    bool operator()(const InteractiveObject* a, const InteractiveObject* b) const {
        return a->TabIndex < b->TabIndex;
    }
};

}  // namespace GFx

struct ArrayDH_IObj_1420f5380 {
    Ptr<GFx::InteractiveObject>* Data;
    Ptr<GFx::InteractiveObject>& operator[](size_t i) { return Data[i]; }
};

namespace Alg {

template <class T>
static __forceinline void Swap(T& a, T& b) {
    T temp(a);
    a = b;
    b = temp;
}

// src: PC_PDB_2019 0x1420f5380
void QuickSortSliced_1420f5380(
    ArrayDH_IObj_1420f5380& arr,
    size_t start,
    size_t end,
    GFx::TabIndexSortFunctor less) {
    enum {
        Threshold = 9
    };

    if (end - start < 2) {
        return;
    }

    intptr_t stack[80];
    intptr_t* top = stack;
    intptr_t base = static_cast<intptr_t>(start);
    intptr_t limit = static_cast<intptr_t>(end);

    for (;;) {
        intptr_t len = limit - base;
        intptr_t i;
        intptr_t j;
        intptr_t pivot;

        if (len > Threshold) {
            pivot = base + len / 2;
            Swap(arr[base], arr[pivot]);

            i = base + 1;
            j = limit - 1;

            if (less(arr[j], arr[i])) {
                Swap(arr[j], arr[i]);
            }
            if (less(arr[base], arr[i])) {
                Swap(arr[base], arr[i]);
            }
            if (less(arr[j], arr[base])) {
                Swap(arr[j], arr[base]);
            }

            for (;;) {
                do {
                    i++;
                } while (less(arr[i], arr[base]));
                do {
                    j--;
                } while (less(arr[base], arr[j]));

                if (i > j) {
                    break;
                }

                Swap(arr[i], arr[j]);
            }

            Swap(arr[base], arr[j]);

            if (j - base > limit - i) {
                top[0] = base;
                top[1] = j;
                base = i;
            } else {
                top[0] = i;
                top[1] = limit;
                limit = j;
            }
            top += 2;
        } else {
            j = base;
            i = j + 1;

            for (; i < limit; j = i, i++) {
                for (; less(arr[j + 1], arr[j]); j--) {
                    Swap(arr[j + 1], arr[j]);
                    if (j == base) {
                        break;
                    }
                }
            }
            if (top > stack) {
                top -= 2;
                base = top[0];
                limit = top[1];
            } else {
                break;
            }
        }
    }
}

}  // namespace Alg
}  // namespace Scaleform
}   // namespace f4m_1420f5380
