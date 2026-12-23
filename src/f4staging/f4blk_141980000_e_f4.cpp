// src/f4staging/f4blk_141980000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x14198e1a0
namespace f4m_14198e1a0 {
// src: PC_PDB_2019 0x14198e1a0

// Havok string pointer: the destructor is out of line in the engine.
class hkStringPtr
{
public:
    ~hkStringPtr();

    void* m_stringAndFlag;
};

// Havok's reference-counted base object. The reference count and the
// memory-size flags share one 32-bit word at +0x8.
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void getClassType();
    virtual void calcContentStatistics();
    virtual void deleteThisReferencedObject();

    void removeReference()
    {
        if (m_memSizeAndFlags == 0)
            return;

        long oldValue;
        long newValue;
        do
        {
            oldValue = m_referenceCountAndFlags;
            newValue = (long)(((unsigned long)oldValue & 0xffff0000UL) |
                              (((unsigned long)oldValue - 1) & 0xffffUL));
        } while (_InterlockedCompareExchange(&m_referenceCountAndFlags, newValue, oldValue) != oldValue);

        if ((unsigned short)newValue == 0)
            deleteThisReferencedObject();
    }

    union
    {
        long m_referenceCountAndFlags;   // 0x08
        struct
        {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

template <typename T>
class hkRefPtr
{
public:
    ~hkRefPtr()
    {
        if (m_pntr != 0)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    T* m_pntr;
};

// The rigid body half of the controller setup; only its string member needs
// destroying.
class hkbRigidBodySetup
{
public:
    unsigned int m_type;             // 0x00
    unsigned char m_ragdollBodies;   // 0x04
    unsigned short m_flags;          // 0x06
    float m_mass;                    // 0x08
    float m_friction;                // 0x0c
    hkStringPtr m_collisionFilter;   // 0x10
    unsigned char m_simulationType;  // 0x18
};

class hkbCharacterControllerSetup
{
public:
    ~hkbCharacterControllerSetup();

    hkbRigidBodySetup m_rigidBodySetup;                 // 0x00
    hkRefPtr<hkReferencedObject> m_controllerCinfo;     // 0x20
};

hkbCharacterControllerSetup::~hkbCharacterControllerSetup()
{
}
}   // namespace f4m_14198e1a0

// @f4 0x14198e6e0
namespace f4m_14198e6e0 {
// src: PC_PDB_2019 0x14198e6e0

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

struct hkStringMapOperations {};

template <class Ops, class Alloc>
class hkCachedHashMap {
public:
    uint8_t unk[0x18];
    ~hkCachedHashMap();
};

template <class V, class Alloc>
class hkStorageStringMap : public hkCachedHashMap<hkStringMapOperations, Alloc> {
public:
    void clear();
    __forceinline ~hkStorageStringMap() {
        clear();
    }
};

template <class K>
struct hkMapOperations {};

template <class K, class V, class Ops>
class hkMapBase {
public:
    uint8_t unk[0x10];
    ~hkMapBase();
    void clearAndDeallocate(hkMemoryAllocator& alloc);
};

template <class K, class V, class Alloc>
class hkPointerMap {
public:
    hkMapBase<uint64_t, uint64_t, hkMapOperations<uint64_t> > m_map;
    __forceinline ~hkPointerMap() {
        m_map.clearAndDeallocate(hkContainerHeapAllocator::get());
    }
};

class hkbProjectData;
class hkbBehaviorGraph;

class hkbProjectAssetManager : public hkReferencedObject {
public:
    struct CharacterInfo;
    struct ProjectDependencies;

    virtual ~hkbProjectAssetManager();
    void clearAssets();

    hkStorageStringMap<hkbProjectData*, hkContainerHeapAllocator> m_unk10;      // +0x10
    hkStorageStringMap<hkbBehaviorGraph*, hkContainerHeapAllocator> m_unk28;    // +0x28
    hkStorageStringMap<CharacterInfo*, hkContainerHeapAllocator> m_unk40;       // +0x40
    hkPointerMap<uint64_t, uint64_t, hkContainerHeapAllocator> m_unk58;         // +0x58
    hkRefPtr<hkReferencedObject> m_unk68;                                       // +0x68
    hkRefPtr<hkReferencedObject> m_unk70;                                       // +0x70
    hkPointerMap<uint64_t, uint64_t, hkContainerHeapAllocator> m_unk78;         // +0x78
    uint64_t unk88;                                                             // +0x88
    hkStorageStringMap<ProjectDependencies*, hkContainerHeapAllocator> m_unk90; // +0x90
    hkRefPtr<hkReferencedObject> m_unkA8;                                       // +0xa8
};

hkbProjectAssetManager::~hkbProjectAssetManager() {
    clearAssets();
}
}   // namespace f4m_14198e6e0
