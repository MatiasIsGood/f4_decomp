// src/f4staging/f4blk_1418a0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1418af0a0
namespace f4m_1418af0a0 {
// src: PC_PDB_2019 0x1418af0a0

class hkMemoryAllocator {
public:
    virtual void f00();
    virtual void f08();
    virtual void f10();
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern "C" char DAT_14382a4d0[];

struct hkContainerHeapAllocator {
    static __forceinline hkMemoryAllocator& get() {
        return *reinterpret_cast<hkMemoryAllocator*>(DAT_14382a4d0);
    }
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject {
public:
    virtual void vfn08();
    virtual void vfn10();
    virtual void deleteThis() const;

    union {
        long m_refCountAndSize;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };

    __forceinline void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refCountAndSize), nextVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(nextVal) == 0) {
                deleteThis();
            }
        }
    }
};

template <class T>
struct hkRefPtr {
    T* m_pntr;

    __forceinline ~hkRefPtr() {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }
};

template <class T>
struct hkPodArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkPodArray() {
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

class hkStringPtr {
public:
    const char* m_stringAndFlag;
    ~hkStringPtr();
};

class __declspec(novtable) hkaAnimationBinding : public hkReferencedObject {
public:
    virtual ~hkaAnimationBinding();
    hkStringPtr m_unk10;                  // +0x10
    hkRefPtr<hkReferencedObject> m_unk18; // +0x18
    hkPodArray<uint16_t> m_unk20;         // +0x20
    hkPodArray<uint16_t> m_unk30;         // +0x30
    hkPodArray<uint16_t> m_unk40;         // +0x40
};

hkaAnimationBinding::~hkaAnimationBinding() {
}
}   // namespace f4m_1418af0a0

// @f4 0x1418af1c0
namespace f4m_1418af1c0 {
// src: PC_PDB_2019 0x1418af1c0

class hkMemoryAllocator {
public:
    virtual void f00();
    virtual void f08();
    virtual void f10();
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern "C" char DAT_14382a4d0[];

struct hkContainerHeapAllocator {
    static __forceinline hkMemoryAllocator& get() {
        return *reinterpret_cast<hkMemoryAllocator*>(DAT_14382a4d0);
    }
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject {
public:
    virtual void vfn08();
    virtual void vfn10();
    virtual void deleteThis() const;

    union {
        long m_refCountAndSize;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };

    __forceinline void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refCountAndSize), nextVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(nextVal) == 0) {
                deleteThis();
            }
        }
    }
};

template <class T>
struct hkRefPtr {
    T* m_pntr;

    __forceinline ~hkRefPtr() {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }
};

template <class T>
struct hkPodArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkPodArray() {
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

class hkStringPtr {
public:
    const char* m_stringAndFlag;
    ~hkStringPtr();
};

class hkbGenerator : public hkReferencedObject {
public:
    virtual ~hkbGenerator();
    uint8_t unk10[0x78];
};

struct Elem240 {
    uint8_t b[240];
};

struct Elem16 {
    uint8_t b[16];
};

class __declspec(novtable) hkbClipGenerator : public hkbGenerator {
public:
    virtual ~hkbClipGenerator();
    hkStringPtr m_unk88;                  // +0x88
    hkStringPtr m_unk90;                  // +0x90
    hkRefPtr<hkReferencedObject> m_unk98; // +0x98
    uint8_t unkA0[0x20];                  // +0xa0
    hkPodArray<Elem240> m_unkC0;          // +0xc0
    hkRefPtr<hkReferencedObject> m_unkD0; // +0xd0
    hkRefPtr<hkReferencedObject> m_unkD8; // +0xd8
    uint8_t unkE0[0x50];                  // +0xe0
    hkPodArray<Elem16> m_unk130;          // +0x130
};

hkbClipGenerator::~hkbClipGenerator() {
}
}   // namespace f4m_1418af1c0

// @f4 0x1418af3e0
namespace f4m_1418af3e0 {
// src: PC_PDB_2019 0x1418af3e0
class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class __declspec(novtable) hkReferencedObject : public hkBaseObject
{
public:
    virtual void vf01();
    virtual void vf02();
    virtual void deleteThisReferencedObject() const throw(); // slot 3

    void addReference() const
    {
        if (m_memSize != 0)
        {
            long old;
            do
            {
                old = m_countAndSize;
            } while (_InterlockedCompareExchange(&m_countAndSize, ((old + 1) ^ old) & 0xFFFF ^ old, old) != old);
        }
    }
    void removeReference() const
    {
        if (m_memSize != 0)
        {
            long old;
            long updated;
            do
            {
                old = m_countAndSize;
                updated = ((old - 1) ^ old) & 0xFFFF ^ old;
            } while (_InterlockedCompareExchange(&m_countAndSize, updated, old) != old);
            if ((unsigned short)updated == 0)
                deleteThisReferencedObject();
        }
    }

    union
    {
        mutable long m_countAndSize; // +0x08
        struct
        {
            unsigned short m_referenceCount;  // +0x08
            unsigned short m_memSize;         // +0x0a
        };
    };
};


class hkMemoryAllocator
{
public:
    virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void vf03();
    virtual void bufFree(void* p, int numBytes); // slot 4
};
extern hkMemoryAllocator DAT_14382a4d0; // hkContainerHeapAllocator::s_alloc
struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

template <class TYPE> class hkRefPtr
{
public:
    ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }
    TYPE* m_pntr;
};

template <class T> __forceinline void hkArrayUtil_destruct(T* t, int numElements)
{
    for (int i = numElements - 1; i >= 0; i--)
        t[i].~T();
}

template <class T> class hkArray
{
public:
    __forceinline ~hkArray()
    {
        hkArrayUtil_destruct(m_data, m_size);
        m_size = 0;
        if (m_capacityAndFlags >= 0)
            hkContainerHeapAllocator::get().bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkbEventPayload : public hkReferencedObject {};

struct hkbClipTrigger
{
    float m_localTime;                     // +0x00
    int m_id;                              // +0x08
    int pad0c;
    hkRefPtr<hkbEventPayload> m_payload;   // +0x10
    bool m_relativeToEndOfClip;            // +0x18
    bool m_acyclic;
    bool m_isAnnotation;
};

class __declspec(novtable) hkbClipTriggerArray : public hkReferencedObject
{
public:
    virtual ~hkbClipTriggerArray();
    hkArray<hkbClipTrigger> m_triggers; // +0x10
};

hkbClipTriggerArray::~hkbClipTriggerArray()
{
}
}   // namespace f4m_1418af3e0
