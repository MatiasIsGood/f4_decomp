// src/f4staging/f4blk_140810000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x140812330
namespace f4m_140812330 {
struct BSReadWriteLock {
    uint64_t unk00;
    uint64_t unk08;
};

void FUN_141b10930(BSReadWriteLock* lock) throw();
void FUN_141b10bf0(BSReadWriteLock* lock) throw();

struct BSReadLocker {
    BSReadLocker(BSReadWriteLock* lock) : lock(lock)
    {
        FUN_141b10930(lock);
    }
    ~BSReadLocker()
    {
        if (lock) {
            FUN_141b10bf0(lock);
        }
    }
    BSReadWriteLock* lock;
};

class BGSSynchronizedAnimationInstance {
public:
    void Revert() throw();
};

template <class T>
struct BSTArrayIterator_140812330 {
    T* pCurr;
};

template <class T, class Allocator>
class BSTArray_140812330 : public Allocator, public BSTArrayBase
{
public:
    T* begin() { T* r = 0; if (size) r = (T*)data; return r; }
    T* end() { T* r = 0; if (size) r = (T*)data + size; return r; }
};

class BGSSynchronizedAnimationManager {
public:
    void Revert();
    void ProcessesScenes() throw();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    BSTArray_140812330<BGSSynchronizedAnimationInstance*, BSTArrayHeapAllocator> CurrentSynchAnimA;
    BSReadWriteLock SynchAnimALock;
    int AtomicSyncLock;
    uint32_t unk3C;
    uint64_t InternalsLock;
};

// src: PC_PDB_2019 0x140812330
void BGSSynchronizedAnimationManager::Revert()
{
    {
        BSReadLocker locker(&SynchAnimALock);
        BSTArrayIterator_140812330<BGSSynchronizedAnimationInstance*> it = { CurrentSynchAnimA.begin() };
        BGSSynchronizedAnimationInstance** last = CurrentSynchAnimA.end();
        for (; it.pCurr != last; ++it.pCurr)
            (*it.pCurr)->Revert();
    }
    ProcessesScenes();
}
}   // namespace f4m_140812330

// @f4 0x1408123b0
namespace f4m_1408123b0 {
void FUN_141b41d70(BSFixedString* result, const BSFixedString& source);

class NiPoint4
{
public:
    __m128 m_pt;
};

class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

namespace BGSSynchronizedAnimationManager
{
struct SceneEventData
{
    SceneEventData(const NiTransform& arOffset, unsigned int auiLinkCRC, const BSFixedString& arBehaviorGraphName);

    NiTransform Offset;
    unsigned int uiLinkCRC;
    BSFixedString BehaviorGraphName;
};

// src: PC_PDB_2019 0x1408123b0
SceneEventData::SceneEventData(const NiTransform& arOffset, unsigned int auiLinkCRC, const BSFixedString& arBehaviorGraphName)
{
    __m128 value = _mm_load_ps((const float*)&arOffset.m_Rotate.m_pEntry[0]);
    _mm_store_ps((float*)&Offset.m_Rotate.m_pEntry[0], value);
    value = _mm_load_ps((const float*)&arOffset.m_Rotate.m_pEntry[1]);
    _mm_store_ps((float*)&Offset.m_Rotate.m_pEntry[1], value);
    value = _mm_load_ps((const float*)&arOffset.m_Rotate.m_pEntry[2]);
    _mm_store_ps((float*)&Offset.m_Rotate.m_pEntry[2], value);
    Offset.m_fScale = 1.0f;
    value = _mm_load_ps((const float*)&arOffset.m_Translate);
    _mm_store_ps((float*)&Offset.m_Translate, value);
    uiLinkCRC = auiLinkCRC;
    FUN_141b41d70(&BehaviorGraphName, arBehaviorGraphName);
}
}
}   // namespace f4m_1408123b0

// @f4 0x140812400
namespace f4m_140812400 {
class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const BSFixedString&);
    ~BSFixedString();

private:
    const char* data;
};

class NiMatrix3
{
public:
    NiMatrix3(const NiMatrix3& other)
    {
        _mm_store_ps(rows[0].m128_f32, _mm_load_ps(other.rows[0].m128_f32));
        _mm_store_ps(rows[1].m128_f32, _mm_load_ps(other.rows[1].m128_f32));
        _mm_store_ps(rows[2].m128_f32, _mm_load_ps(other.rows[2].m128_f32));
    }

    __m128 rows[3];
};

class NiTransform
{
public:
    NiTransform(const NiTransform& other) : rotation(other.rotation), scale(1.0f)
    {
        // Translation and scale share the last SIMD lane group.
        _mm_store_ps(&translation.x, _mm_load_ps(&other.translation.x));
    }

    NiMatrix3 rotation;
    NiPoint3 translation;
    float scale;
};

extern const NiTransform DAT_145c08db0; // NiTransform::IDENTITY.

class BGSSynchronizedAnimationManager
{
public:
    struct SceneEventData
    {
        SceneEventData();

        NiTransform transform;
        unsigned int eventFlags;
        BSFixedString eventName;
    };
};

// src: PDB 1.10.155
BGSSynchronizedAnimationManager::SceneEventData::SceneEventData()
    : transform(DAT_145c08db0), eventFlags(0), eventName()
{}
}   // namespace f4m_140812400

// @f4 0x140812790
namespace f4m_140812790 {
struct Slot_140812790 {
    void* key;
    void* value;
    Slot_140812790* next;
};

void FUN_14081a5a0(Slot_140812790* slot, void** value);
void FUN_14081a590(Slot_140812790* slot, void** value);

extern uint32_t DAT_14374bb7c;
extern uint32_t DAT_14374bb80;
extern uint32_t DAT_14374bb84;
extern Slot_140812790* DAT_14374bb98;
struct Table_140812790 {
    uint32_t unk00;
    uint32_t count;
    uint32_t limit;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    Slot_140812790* slots;
};

extern Table_140812790 DAT_14374bba8;

void FUN_140812790()
{
    Slot_140812790* slot = DAT_14374bb98;
    if (slot != nullptr)
    {
        uint32_t remaining = DAT_14374bb7c;
        while (remaining--)
        {
            if (slot->next != nullptr)
            {
                FUN_14081a5a0(slot, &slot->value);
                slot->next = nullptr;
            }
            ++slot;
        }
    }
    else
    {
        DAT_14374bb7c = 0;
    }
    DAT_14374bb80 = DAT_14374bb7c;
    DAT_14374bb84 = DAT_14374bb7c;

    slot = DAT_14374bba8.slots;
    if (slot != nullptr)
    {
        uint32_t remaining = DAT_14374bba8.count;
        while (remaining--)
        {
            if (slot->next != nullptr)
            {
                FUN_14081a590(slot, &slot->value);
                slot->next = nullptr;
            }
            ++slot;
        }
    }
    else
    {
        DAT_14374bba8.count = 0;
        DAT_14374bba8.limit = 0;
    }
    DAT_14374bba8.limit = DAT_14374bba8.count;
    DAT_14374bba8.unk0c = DAT_14374bba8.count;
}
}   // namespace f4m_140812790

// @f4 0x1408128a0
namespace f4m_1408128a0 {
struct AnimationKey {
    const char* name;
    uint32_t hash;
};

struct AnimationMap;

struct AnimationRegistry {
    char base[0x100];
    char animationMap[8];
};

struct SynchronizedAnimationManager {
    char base[0x38];
    uint32_t pendingCount;
};

extern AnimationRegistry* DAT_1438ccfd0;
extern void FUN_141b6f0e0(AnimationKey*, const char*);
extern void FUN_140814e10(void*, uint32_t, AnimationKey**);

int FUN_1408128a0(SynchronizedAnimationManager* manager)
{
    AnimationKey key;
    FUN_141b6f0e0(&key, "Meshes\\AnimTextData\\SyncAnimData\\");

    AnimationKey value;
    FUN_141b6f0e0(&value, "DirList.txt");

    manager->pendingCount = 0;
    AnimationKey* entry = &value;
    FUN_140814e10(DAT_1438ccfd0->animationMap, key.hash, &entry);
    return 0;
}
}   // namespace f4m_1408128a0

// @f4 0x140812910
namespace f4m_140812910 {
// FUN_140812910: 20 bytes.
// Adjustor forwarder on BGSSynchronizedAnimationManager (src: RTTI): the
// incoming pointer addresses a subobject 8 bytes into the object, so it is
// stepped back to the object start before the call. Always returns 0.

struct BGSSynchronizedAnimationManager;

void FUN_140812790(BGSSynchronizedAnimationManager* object);

int FUN_140812910(BGSSynchronizedAnimationManager* object)
{
    FUN_140812790(reinterpret_cast<BGSSynchronizedAnimationManager*>(reinterpret_cast<char*>(object) - 8));
    return 0;
}
}   // namespace f4m_140812910

// @f4 0x1408129a0
namespace f4m_1408129a0 {
struct LazyStatic;
struct LazyResult;

// src: reasoned name. Any object with a virtual destructor in vtable slot 0.
struct VirtualDestructible {
    virtual ~VirtualDestructible();
};

extern LazyResult* DAT_145a588f0;  // the cached result
extern void* DAT_145b067d0;        // a pointer cleared with it

// src: reasoned name (one instance of a lazy-static teardown, the partner of the initializer that fills
// DAT_145a588f0). Clears the companion pointer, then destroys the cached result (without freeing it) and forgets it.
void FUN_1408129a0()
{
    LazyResult* result = DAT_145a588f0;
    DAT_145b067d0 = 0;
    if (result) {
        reinterpret_cast<VirtualDestructible*>(result)->~VirtualDestructible();
        DAT_145a588f0 = 0;
    }
}
}   // namespace f4m_1408129a0

// @f4 0x1408129e0
namespace f4m_1408129e0 {
// Does nothing (an empty override or callback).
void FUN_1408129e0()
{
}
}   // namespace f4m_1408129e0

// @f4 0x1408129f0
namespace f4m_1408129f0 {
// Handle wrapping one pointer.
struct PointerHandle
{
    void* pointer;

    PointerHandle* FUN_1408129f0(void* value);
};

// Constructor: stores the wrapped pointer.
PointerHandle* PointerHandle::FUN_1408129f0(void* value)
{
    pointer = value;
    return this;
}
}   // namespace f4m_1408129f0

// @f4 0x140812a00
namespace f4m_140812a00 {
class VisitedItem;

void FUN_140011500(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t FUN_140812a00(VisitedItem* const& item)
{
    FUN_140011500(item);
    return 1;
}
}   // namespace f4m_140812a00

// @f4 0x140812a30
namespace f4m_140812a30 {
class VisitedItem;

void FUN_1400115b0(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t FUN_140812a30(VisitedItem* const& item)
{
    FUN_1400115b0(item);
    return 1;
}
}   // namespace f4m_140812a30

// @f4 0x140812c40
namespace f4m_140812c40 {
class VisitedItem;

void FUN_140818ac0(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t FUN_140812c40(VisitedItem* const& item)
{
    FUN_140818ac0(item);
    return 1;
}
}   // namespace f4m_140812c40

// @f4 0x140812c70
namespace f4m_140812c70 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

struct Owner {
    char unknown000[0x40];
    Member member;
};

struct Item {
    char unknown000[0x10];
    char data[1];
};

void FUN_14081bb30(Member* member, Item* item, char* data);

// Hands each item and its data to the owner's member; always continues.
int FUN_140812c70(Owner* const* owner, Item* item)
{
    FUN_14081bb30(&(*owner)->member, item, item->data);
    return 1;
}
}   // namespace f4m_140812c70
