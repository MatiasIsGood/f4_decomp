// src/f4staging/f4blk_141de0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141de3340
namespace f4m_141de3340 {
extern "C" void* (__stdcall* DAT_142c175d0)(unsigned long dwTlsIndex);   // TlsGetValue import
extern unsigned long DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator DAT_14382a4d0;   // hkContainerHeapAllocator::s_alloc
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return DAT_14382a4d0; } };
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(DAT_142c175d0(DAT_145b02960)); }
    hkMemoryAllocator& heap() { return *m_heap; }
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    hkMemoryAllocator* m_heap;   // 58
};
template <typename T>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            hkContainerHeapAllocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
class hkBaseObject { public: virtual ~hkBaseObject() {} };
class hkReferencedObject : public hkBaseObject {
public:
    static void operator delete(void* p, size_t nbytes) {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, b->m_memSize == 0xffff ? static_cast<int>(nbytes) : b->m_memSize);
    }
    uint16_t m_referenceCount;   // 08
    uint16_t m_memSize;          // 0a
    uint32_t m_pad0c;
};
class __declspec(novtable) hkbEventsFromRangeModifierInternalState : public hkReferencedObject {
public:
    virtual ~hkbEventsFromRangeModifierInternalState() {}
    void* FUN_141de3340(unsigned flags);   // scalar deleting destructor
    hkArray<bool> m_wasActiveInPreviousFrame;   // 10
};

// unnamed: hkbEventsFromRangeModifierInternalState scalar deleting destructor
void* hkbEventsFromRangeModifierInternalState::FUN_141de3340(unsigned flags) {
    this->hkbEventsFromRangeModifierInternalState::~hkbEventsFromRangeModifierInternalState();
    if (flags & 1)
        hkbEventsFromRangeModifierInternalState::operator delete(this, sizeof(hkbEventsFromRangeModifierInternalState));
    return this;
}
}   // namespace f4m_141de3340

// @f4 0x141de3660
namespace f4m_141de3660 {
// src: PC_PDB_2019 0x141de3660
struct Allocator_14382a4d0
{
    struct VTable
    {
        void* slots[4];
        void (*bufFree)(Allocator_14382a4d0* self, void* p, int numBytes) throw(); // +0x20
    };
    VTable* vtbl;
};
extern Allocator_14382a4d0 DAT_14382a4d0; // hkContainerHeapAllocator::s_alloc

template <class T> class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    __forceinline ~hkArray()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
            DAT_14382a4d0.vtbl->bufFree(&DAT_14382a4d0, m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
};

class __declspec(novtable) hkReferencedObject
{
public:
    virtual ~hkReferencedObject() {}
    virtual void V1();
    virtual void V2();
    virtual void deleteThisReferencedObject() const throw(); // slot 3
    void removeReference() const
    {
        if (m_memSizeAndFlags != 0)
        {
            long updated;
            for (;;)
            {
                long old = m_countAndSize;
                updated = ((old - 1) ^ old) & 0xFFFF ^ old;
                if (_InterlockedCompareExchange(&m_countAndSize, updated, old) == old)
                    break;
            }
            if ((unsigned short)updated == 0)
                deleteThisReferencedObject();
        }
    }
    union
    {
        mutable long m_countAndSize;
        struct
        {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

template <class T> class hkRefPtr
{
public:
    ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }
    T* m_pntr;
};

class hkbGenerator
{
public:
    virtual ~hkbGenerator();
    char pad08[0x88];
};

class __declspec(novtable) hkbTransitionEffect : public hkbGenerator
{
public:
    hkRefPtr<hkReferencedObject> m_ref; // +0x90
    char pad98[0x10];
};

struct Pose_141de3660 { char data[0x30]; };

class __declspec(novtable) hkbBlendingTransitionEffect : public hkbTransitionEffect
{
public:
    virtual ~hkbBlendingTransitionEffect();
    char padA8[0x120 - 0xa8];
    hkArray<Pose_141de3660> m_characterPoseAtBeginningOfTransition; // +0x120
    char pad130[0x10];
};

hkbBlendingTransitionEffect::~hkbBlendingTransitionEffect()
{
}
}   // namespace f4m_141de3660

// @f4 0x141de3950
namespace f4m_141de3950 {
// src: PC_PDB_2019 0x141de3950 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkFinishLoadedObjectFlag { public: int unk00; };

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    uint8_t pad08[0x8];
};

class hkbGeneratorSyncInfo
{
public:
    hkbGeneratorSyncInfo(hkFinishLoadedObjectFlag);
    ~hkbGeneratorSyncInfo();

    uint8_t data[0xa8];
};

class hkbExtrapolatingTransitionEffectInternalState : public hkReferencedObject
{
public:
    hkbExtrapolatingTransitionEffectInternalState(hkFinishLoadedObjectFlag);

    hkbGeneratorSyncInfo m_fromGeneratorSyncInfo;   // 10
    uint8_t m_fromGeneratorPartitionInfo[0x28];   // B8 hkbGeneratorPartitionInfo
    uint8_t m_worldFromModel[0x30];   // E0 hkQsTransformf
    uint8_t m_motion[0x30];   // 110 hkQsTransformf
    uint8_t m_pose[0x10];   // 140 hkArray<hkQsTransformf,hkContainerHeapAllocator>
    uint8_t m_additivePose[0x10];   // 150 hkArray<hkQsTransformf,hkContainerHeapAllocator>
    uint8_t m_boneWeights[0x10];   // 160 hkArray<float,hkContainerHeapAllocator>
    float m_toGeneratorDuration;   // 170
    uint8_t m_isFromGeneratorActive[0x1];   // 174 hkBool
    uint8_t m_gotPose[0x1];   // 175 hkBool
    uint8_t m_gotAdditivePose[0xa];   // 176 hkBool
};

hkbExtrapolatingTransitionEffectInternalState::hkbExtrapolatingTransitionEffectInternalState(hkFinishLoadedObjectFlag flag)
    : m_fromGeneratorSyncInfo(flag)
{
}
}   // namespace f4m_141de3950
