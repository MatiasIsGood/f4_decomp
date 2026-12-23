// src/f4staging/f4blk_1419a0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1419ab750
namespace f4m_1419ab750 {
// Builds an animation control for a binding: empty weight arrays and listener list, full weight, then default track weights.

class hkReferencedObject
{
public:
    hkReferencedObject() : memSizeAndRefCount(0xFFFF0001) {}
    virtual ~hkReferencedObject();

    void addReference() const
    {
        if (memSize != 0)
        {
            for (;;)
            {
                uint32_t oldValue = memSizeAndRefCount;
                uint32_t newValue = oldValue ^ (((oldValue + 1) ^ oldValue) & 0xFFFF);
                if ((uint32_t)_InterlockedCompareExchange((long*)&memSizeAndRefCount, newValue, oldValue) == oldValue)
                {
                    break;
                }
            }
        }
    }

    union
    {
        uint32_t memSizeAndRefCount;
        struct
        {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

template <class T>
class hkRefPtr
{
public:
    hkRefPtr(T* e)
    {
        if (e)
        {
            e->addReference();
        }
        pntr = e;
    }

    T* pntr;
};

template <class T>
struct hkArray
{
    hkArray() : data(0), size(0), capacityAndFlags(0x80000000) {}

    T* data;
    int32_t size;
    int32_t capacityAndFlags;
};

class hkaAnimationBinding : public hkReferencedObject
{
};

class hkaAnimationControlListener;

class hkaAnimationControl : public hkReferencedObject
{
public:
    hkaAnimationControl(const hkaAnimationBinding* binding);

protected:
    // src: PC_PDB_2019 0x1419abcd0
    void initWeights();

public:
    float localTime;
    float weight;
    hkArray<uint8_t> transformTrackWeights;
    hkArray<uint8_t> floatTrackWeights;
    hkRefPtr<const hkaAnimationBinding> binding;
    hkArray<hkaAnimationControlListener*> listeners;
    float motionTrackWeight;
};

// src: PC_PDB_2019 0x1419ab750
hkaAnimationControl::hkaAnimationControl(const hkaAnimationBinding* binding)
    : binding(binding)
{
    motionTrackWeight = 1.0f;
    weight = 1.0f;
    localTime = 0.0f;
    initWeights();
}
}   // namespace f4m_1419ab750

// @f4 0x1419ab800
namespace f4m_1419ab800 {
// src: PC_PDB_2019 0x1419ab800

struct hkMemoryAllocator1419ab800 {
    virtual void dtor_0() {}
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern "C" void* DAT_14382a4d0[];

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject {
public:
    unsigned short m_memSizeAndFlags; // 0x08
    short m_referenceCount;           // 0x0a
    int f0c;                          // 0x0c

    void removeReference() const {
        if (m_referenceCount != 0) {
            long* p = (long*)&m_memSizeAndFlags;
            for (;;) {
                long cur = *p;
                long next = cur ^ ((cur ^ (cur - 1)) & 0xffff);
                if (_InterlockedCompareExchange(p, next, cur) == cur) {
                    if ((short)next == 0) {
                        deleteThis();
                    }
                    break;
                }
            }
        }
    }
    virtual void v08() {}
    virtual void v10() {}
    virtual void deleteThis() const { delete this; }
};

template <class T>
struct hkArray1419ab800 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray1419ab800() {
        m_size = 0;
        if (m_capacityAndFlags >= 0) {
            ((hkMemoryAllocator1419ab800*)DAT_14382a4d0)->bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = (int)0x80000000;
    }
};

class hkaAnimationControl;

class hkaAnimationControlListener {
public:
    virtual void controlDeletedCallback(hkaAnimationControl* control) = 0;
};

class hkaAnimationBinding : public hkReferencedObject {};

template <class T>
struct hkRefPtr1419ab800 {
    T* m_pntr;
    ~hkRefPtr1419ab800() {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }
};

class hkaAnimationControl : public hkBaseObject {
public:
    char f08[0x10];
    hkArray1419ab800<unsigned char> m_transformTrackWeights; // 0x18
    hkArray1419ab800<unsigned char> m_floatTrackWeights;     // 0x28
    hkRefPtr1419ab800<hkaAnimationBinding> m_binding;        // 0x38
    hkArray1419ab800<hkaAnimationControlListener*> m_listeners; // 0x40

    virtual ~hkaAnimationControl();
};

hkaAnimationControl::~hkaAnimationControl() {
    for (int i = 0; i < m_listeners.m_size; ++i) {
        m_listeners.m_data[i]->controlDeletedCallback(this);
    }
}
}   // namespace f4m_1419ab800
