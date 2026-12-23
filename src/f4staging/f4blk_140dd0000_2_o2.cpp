// src/f4staging/f4blk_140dd0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"

// @f4 0x140dd2080
namespace f4m_140dd2080 {
// A 40-byte array entry; its fields are not known yet.
struct Entry_140dd2080 {
    uint64_t data[5];
};

// The owner: an array of entries after an 8-byte header.
struct Owner_140dd2080 {
    void* header;
    BSTArrayHeapAllocator entries;
    BSTArrayBase entryCount;
};

int FUN_140dc7c10(void* context, Entry_140dd2080* entry);

int FUN_140dd2080(Owner_140dd2080* owner, void* context) {
    Entry_140dd2080* last = 0;
    Entry_140dd2080* it = 0;
    if (owner->entryCount.size) {
        it = static_cast<Entry_140dd2080*>(owner->entries.data);
    }
    if (owner->entryCount.size) {
        last = static_cast<Entry_140dd2080*>(owner->entries.data) + owner->entryCount.size;
    }
    int result = 1;
    for (; it != last; ++it) {
        result = FUN_140dc7c10(context, it);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_140dd2080

// @f4 0x140dd2100
namespace f4m_140dd2100 {
class Actor;
class TESBoundObject;

// src: PC_PDB_2019 (EffectSetting: its flags at 0x70, its taper duration at 0xc8)
class EffectSetting
{
public:
    enum
    {
        FLAG_NO_DURATION = 0x200,
        FLAG_NO_MAGNITUDE_DURATION = 0x400,
    };

    char cData00[0x70];
    unsigned int uiFlags;       // 0x70
    char cData74[0xc8 - 0x74];
    float fTaperDuration;       // 0xc8
};

// src: PC_PDB_2019 (EffectItem: its effect setting at 0x10)
class EffectItem
{
public:
    int GetDuration() const;

    char cData00[0x10];
    EffectSetting* pEffectSetting;   // 0x10
};

// src: PC_PDB_2019 (MagicItem)
class MagicItem
{
public:
    virtual ~MagicItem();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual float GetMagnitude(Actor* apCaster, EffectItem* apEffect, TESBoundObject* apSource);   // slot 8
};

namespace MagicTarget
{
    struct IPostCreationModification;
}

// src: PC_PDB_2019 (ActiveEffect: caster 0x48, effect 0x50, spell 0x58, source 0x60, duration 0x7c)
class ActiveEffect
{
public:
    template <class T>
    void ResetMagnitude(float afMagnitude, Actor* apTarget, T* apModification);

    char cData00[0x48];
    Actor* pCaster;              // 0x48
    EffectItem* pEffect;         // 0x50
    MagicItem* pSpell;           // 0x58
    TESBoundObject* pSource;     // 0x60
    char cData68[0x7c - 0x68];
    float fDuration;             // 0x7c
};

struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer: the object pointer)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pObject;
};

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSTArray<BSTSmartPointer<ActiveEffect>>: 24 bytes, the items at 0x0 and the count at 0x10),
// walked with an iterator that is null when the array is empty.
template <class T>
class EffectArray
{
public:
    class iterator
    {
    public:
        explicit iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& arRhs) const { return pItem != arRhs.pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        T& operator*() const { return *pItem; }

        T* pItem;
    };

    iterator begin() const { return iterator(uiSize == 0 ? 0 : pData); }
    iterator end() const { return iterator(uiSize == 0 ? 0 : pData + uiSize); }

    T* pData;                  // 0x00
    unsigned int uiCapacity;   // 0x08
    unsigned int uiPad0C;
    unsigned int uiSize;       // 0x10
};

// BSTArray<BSTSmartPointer<ActiveEffect>>::ForEach<lambda_1f3cc53ea4b38d29df39ed90543805d6> from Actor.cpp, with the
// lambda's body inlined: it restarts each active effect with its full duration (plus its taper) and a freshly computed
// magnitude, and always continues. The symbol map has no name for this instance, so it is defined under its address
// with the array as the explicit first argument (the lambda captures nothing).
// src: PC_PDB_2019 0x140dd2100
BSContainer::ForEachResult FUN_140dd2100(EffectArray<BSTSmartPointer<ActiveEffect> >& arEffects)
{
    for (EffectArray<BSTSmartPointer<ActiveEffect> >::iterator it = arEffects.begin(), itEnd = arEffects.end(); it != itEnd; ++it)
    {
        const EffectSetting* pSetting = (*it).pObject->pEffect->pEffectSetting;
        const float fTaper = !(pSetting->uiFlags & (EffectSetting::FLAG_NO_DURATION | EffectSetting::FLAG_NO_MAGNITUDE_DURATION)) ? pSetting->fTaperDuration : 0.0f;
        const int iDuration = (*it).pObject->pEffect->GetDuration();
        ActiveEffect* __restrict pActiveEffect = (*it).pObject;   // Q14: __restrict lets the spell's vtable load move above the duration store, as in the game
        pActiveEffect->fDuration = static_cast<float>(iDuration) + fTaper;
        const float fMagnitude = pActiveEffect->pSpell->GetMagnitude(pActiveEffect->pCaster, pActiveEffect->pEffect, pActiveEffect->pSource);
        pActiveEffect->ResetMagnitude<MagicTarget::IPostCreationModification>(fMagnitude, 0, 0);
    }
    return BSContainer::Continue;
}
}   // namespace f4m_140dd2100

// @f4 0x140dd21c0
namespace f4m_140dd21c0 {
struct Listener;
struct ListenerList
{
    Listener** entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;
    uint32_t dispatchFlags;
    uint8_t dispatchDepth;

    void FUN_140dd21c0();
};

void FUN_140dd2100(ListenerList* listeners);

void ListenerList::FUN_140dd21c0()
{
    ++dispatchDepth;
    FUN_140dd2100(this);
    --dispatchDepth;
}
}   // namespace f4m_140dd21c0

// @f4 0x140dd21e0
namespace f4m_140dd21e0 {
// FUN_140dd21e0: visits every ref-counted entry of an array with a visitor,
// stopping at the first result other than 1 (continue).

struct RefCounted
{
	void* vtable;
	uint32_t refCount;
};

template <class T>
class NiPointer
{
public:
	NiPointer(T* a_object) : object(a_object)
	{
		if (object)
			_InterlockedIncrement((long*)&object->refCount);
	}

	NiPointer(const NiPointer& a_rhs) : object(a_rhs.object)
	{
		if (object)
			_InterlockedIncrement((long*)&object->refCount);
	}

	~NiPointer()
	{
		if (object && _InterlockedDecrement((long*)&object->refCount) == 0)
			object = 0;
	}

	T* object;
};

struct EntryArray
{
	struct iterator
	{
		iterator(RefCounted** a_ptr) : ptr(a_ptr) {}
		bool operator!=(const iterator& a_rhs) const { return ptr != a_rhs.ptr; }
		iterator& operator++() { ++ptr; return *this; }
		RefCounted* operator*() const { return *ptr; }

		RefCounted** ptr;
	};

	iterator begin() { return iterator(size == 0 ? 0 : (RefCounted**)allocator.data); }
	iterator end() { return iterator(size == 0 ? 0 : (RefCounted**)allocator.data + size); }

	BSTArrayHeapAllocator allocator;
	uint32_t size;
};

uint32_t FUN_140dcce40(void* visitor, NiPointer<RefCounted> entry);

uint32_t FUN_140dd21e0(EntryArray* entries, void* visitor)
{
	uint32_t result = 1;
	for (EntryArray::iterator it = entries->begin(), last = entries->end(); it != last; ++it) {
		result = [&it, visitor]() { return FUN_140dcce40(visitor, NiPointer<RefCounted>(*it)); }();
		if (result != 1)
			break;
	}
	return result;
}
}   // namespace f4m_140dd21e0

// @f4 0x140dd2280
namespace f4m_140dd2280 {
// Acquires the lock.  src: reasoned name
extern "C" void FUN_1400244d0(BSSpinLock* aLock, uint32_t aUnused);

// The lock the release is done under.  src: reasoned name (layout from BSSpinLock.h)
extern "C" BSSpinLock DAT_1458d0658;

// The object this release works on.  src: reasoned name
struct ReleasedList
{
    char pad0[0x18];
};

// Applies the release to the list at +0x18.  src: reasoned name
void FUN_140dd21e0(void* aList, void* aObject);

// Releases the lock, taking the owning-thread field with the last count.
// src: reasoned name
static __forceinline void Unlock(BSSpinLock* lock)
{
    uint32_t oldCount = lock->lockCount;
    uint32_t newCount = oldCount - 1;
    if (newCount == 0) {
        lock->owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock->lockCount, newCount, oldCount);
    } else {
        _InterlockedDecrement((long*)&lock->lockCount);
    }
}

// Removes one object from the list under the global lock.
// src: reasoned name
void FUN_140dd2280(ReleasedList* self, void* aObject)
{
    FUN_1400244d0(&DAT_1458d0658, 0);
    FUN_140dd21e0((char*)self + 0x18, aObject);
    Unlock(&DAT_1458d0658);
}
}   // namespace f4m_140dd2280

// @f4 0x140dd22f0
namespace f4m_140dd22f0 {
struct Target_140dd22f0
{
    char pad[0x20];
    void* field20;
};

struct Context_140dd22f0
{
    char pad[0x300];
    void* field300;
};

struct Visitor_140dd22f0
{
    Context_140dd22f0* context;     // 0x00
    Target_140dd22f0* target;       // 0x08
};

void FUN_140e70d50(void* a, void* b, uint32_t id);

struct IdArray_140dd22f0
{
    uint32_t capacityAndFlags;      // 0x00
    char pad04[4];
    union
    {
        uint32_t* heap;             // 0x08
        uint32_t local[1];
    };
    char pad10[8];
    uint32_t size;                  // 0x18

    uint32_t* data() { return (capacityAndFlags & 0x80000000) ? local : heap; }
    uint32_t* begin() { return size == 0 ? 0 : data(); }
    uint32_t* end() { return size == 0 ? 0 : data() + size; }

    int FUN_140dd22f0(Visitor_140dd22f0* visitor);
};

int IdArray_140dd22f0::FUN_140dd22f0(Visitor_140dd22f0* visitor)
{
    uint32_t* it = begin();
    uint32_t* last = end();
    for (; it != last; ++it)
        FUN_140e70d50(visitor->context->field300, visitor->target->field20, *it);
    return 1;
}
}   // namespace f4m_140dd22f0

// @f4 0x140dd2380
namespace f4m_140dd2380 {
bool HasIndexedStackActivity(const void* stack, uint32_t index);
int FUN_1401a61d0(void* p);

struct Elem_140dd2380 {
    void* key;
    void* extra;
};

struct Ctx_140dd2380 {
    void** match;
    bool* found;
    bool* active;
    uint16_t* value;

    int Visit(Elem_140dd2380* e)
    {
        if (e->key == *match) {
            *found = true;
            *active = HasIndexedStackActivity(e, 0);
            *value = (uint16_t)FUN_1401a61d0(e);
            return 0;
        }
        return 1;
    }
};

struct Array_140dd2380 {
    Elem_140dd2380* data;
    uint32_t pad;
    uint32_t pad2;
    uint32_t size;

    Elem_140dd2380* begin() { return size == 0 ? 0 : data; }
    Elem_140dd2380* end() { return size == 0 ? 0 : data + size; }

    int FUN_140dd2380(Ctx_140dd2380* ctx);
};

int Array_140dd2380::FUN_140dd2380(Ctx_140dd2380* ctx)
{
    Elem_140dd2380* it = begin();
    Elem_140dd2380* last = end();
    int result = 1;
    for (; it != last; ++it) {
        int r = 1;
        if (it->key == *ctx->match) {
            *ctx->found = true;
            *ctx->active = HasIndexedStackActivity(it, 0);
            *ctx->value = (uint16_t)FUN_1401a61d0(it);
            r = 0;
        }
        result = r;
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140dd2380

// @f4 0x140dd2440
namespace f4m_140dd2440 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock140dd2440 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock140dd2440* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock140dd2440* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard140dd2440 {
    explicit ReadLockGuard140dd2440(ReadWriteLock140dd2440* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard140dd2440() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock140dd2440* lock;
};

struct Collection140dd2440 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock140dd2440 lock;  // 78

    void FUN_140dd2440(void* argument);
};
// Work on the items with `argument`.
void FUN_140dd2380(void* items, void* argument) throw();

// Run FUN_140dd2380 on the items under the read lock.
void Collection140dd2440::FUN_140dd2440(void* argument)
{
    ReadLockGuard140dd2440 guard(&lock);
    FUN_140dd2380(items, argument);
}
}   // namespace f4m_140dd2440

// @f4 0x140dd2490
namespace f4m_140dd2490 {
// A 40-byte array entry; its fields are not known yet.
struct Entry_140dd2080_140dd2490 {
    uint64_t data[5];
};

// The owner: an array of entries after an 8-byte header.
struct Owner_140dd2080_140dd2490 {
    void* header;
    BSTArrayHeapAllocator entries;
    BSTArrayBase entryCount;
};

int FUN_140dc74e0(void* context, Entry_140dd2080_140dd2490* entry);

int FUN_140dd2490(Owner_140dd2080_140dd2490* owner, void* context) {
    Entry_140dd2080_140dd2490* last = 0;
    Entry_140dd2080_140dd2490* it = 0;
    if (owner->entryCount.size) {
        it = static_cast<Entry_140dd2080_140dd2490*>(owner->entries.data);
    }
    if (owner->entryCount.size) {
        last = static_cast<Entry_140dd2080_140dd2490*>(owner->entries.data) + owner->entryCount.size;
    }
    int result = 1;
    for (; it != last; ++it) {
        result = FUN_140dc74e0(context, it);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_140dd2490

// @f4 0x140dd2510
namespace f4m_140dd2510 {

struct Object_140dd2510
{
    virtual void v000(); 
    virtual void v008(); 
    virtual void v010(); 
    virtual void v018(); 
    virtual void v020(); 
    virtual void v028(); 
    virtual void v030(); 
    virtual void v038(); 
    virtual void v040(); 
    virtual void v048(); 
    virtual void v050(); 
    virtual void v058(); 
    virtual void v060(); 
    virtual void v068(); 
    virtual void v070(); 
    virtual void v078(); 
    virtual void v080(); 
    virtual void v088(); 
    virtual void v090(); 
    virtual void v098(); 
    virtual void v0a0(); 
    virtual void v0a8(); 
    virtual void v0b0(); 
    virtual void v0b8(); 
    virtual void v0c0(); 
    virtual void v0c8(); 
    virtual void v0d0(); 
    virtual void v0d8(); 
    virtual void v0e0(); 
    virtual void v0e8(); 
    virtual void v0f0(); 
    virtual void v0f8(); 
    virtual void v100(); 
    virtual void v108(); 
    virtual void v110(); 
    virtual void v118(); 
    virtual void v120(); 
    virtual void v128(); 
    virtual void v130(); 
    virtual void v138(); 
    virtual void v140(); 
    virtual void v148(); 
    virtual void v150(); 
    virtual void v158(); 
    virtual void v160(); 
    virtual void v168(); 
    virtual void v170(); 
    virtual void v178(); 
    virtual void v180(); 
    virtual void v188(); 
    virtual void v190(); 
    virtual void v198(); 
    virtual void v1a0(); 
    virtual void v1a8(); 
    virtual void v1b0(); 
    virtual void v1b8(); 
    virtual void v1c0(); 
    virtual void v1c8(); 
    virtual void v1d0(); 
    virtual void v1d8(); 
    virtual void v1e0(); 
    virtual void v1e8(); 
    virtual void v1f0(); 
    virtual void v1f8(); 
    virtual void v200(); 
    virtual void v208(); 
    virtual void v210(); 
    virtual void v218(); 
    virtual void v220(); 
    virtual void v228(); 
    virtual void v230(); 
    virtual void v238(); 
    virtual void v240(); 
    virtual void v248(); 
    virtual void v250(); 
    virtual void v258(); 
    virtual void v260(); 
    virtual void v268(); 
    virtual void v270(); 
    virtual void v278(); 
    virtual void v280(); 
    virtual void v288(); 
    virtual void v290(); 
    virtual void v298(); 
    virtual void v2a0(); 
    virtual void v2a8(); 
    virtual void v2b0(); 
    virtual void v2b8(); 
    virtual void v2c0(); 
    virtual void v2c8(); 
    virtual void v2d0(); 
    virtual void v2d8(); 
    virtual void* v2e0(); 

    uint64_t unk008; 
    uint64_t unk010; 
    uint64_t unk018; 
    uint64_t unk020; 
    uint64_t unk028; 
    uint64_t unk030; 
    uint64_t unk038; 
    uint64_t unk040; 
    uint64_t unk048; 
    uint64_t unk050; 
    uint64_t unk058; 
    uint64_t unk060; 
    uint64_t unk068; 
    uint64_t unk070; 
    uint64_t unk078; 
    uint64_t unk080; 
    uint64_t unk088; 
    uint64_t unk090; 
    uint64_t unk098; 
    uint64_t unk0a0; 
    uint64_t unk0a8; 
    uint64_t unk0b0; 
    uint64_t unk0b8; 
    uint64_t unk0c0; 
    uint64_t unk0c8; 
    void* field0d0;  
    uint64_t unk0d8; 
    uint64_t unk0e0; 
    uint64_t unk0e8; 
    uint64_t unk0f0; 
    uint64_t unk0f8; 
    uint64_t unk100; 
    uint64_t unk108; 
    uint64_t unk110; 
    uint64_t unk118; 
    uint64_t unk120; 
    uint64_t unk128; 
    uint64_t unk130; 
    uint64_t unk138; 
    uint64_t unk140; 
    uint64_t unk148; 
    uint64_t unk150; 
    uint64_t unk158; 
    uint64_t unk160; 
    uint64_t unk168; 
    uint64_t unk170; 
    uint64_t unk178; 
    uint64_t unk180; 
    uint64_t unk188; 
    uint64_t unk190; 
    uint64_t unk198; 
    uint64_t unk1a0; 
    uint64_t unk1a8; 
    uint64_t unk1b0; 
    uint64_t unk1b8; 
    uint64_t unk1c0; 
    uint64_t unk1c8; 
    uint64_t unk1d0; 
    uint64_t unk1d8; 
    uint64_t unk1e0; 
    uint64_t unk1e8; 
    uint64_t unk1f0; 
    uint64_t unk1f8; 
    uint64_t unk200; 
    uint64_t unk208; 
    uint64_t unk210; 
    uint64_t unk218; 
    uint64_t unk220; 
    uint64_t unk228; 
    uint64_t unk230; 
    uint64_t unk238; 
    uint64_t unk240; 
    uint64_t unk248; 
    uint64_t unk250; 
    uint64_t unk258; 
    uint64_t unk260; 
    uint64_t unk268; 
    uint64_t unk270; 
    uint64_t unk278; 
    uint64_t unk280; 
    uint64_t unk288; 
    uint64_t unk290; 
    uint64_t unk298; 
    uint64_t unk2a0; 
    uint64_t unk2a8; 
    uint64_t unk2b0; 
    uint64_t unk2b8; 
    uint64_t unk2c0; 
    uint64_t unk2c8; 
    uint64_t unk2d0; 
    uint64_t unk2d8; 
    uint64_t unk2e0; 
    uint64_t unk2e8; 
    uint64_t unk2f0; 
    uint64_t unk2f8; 
    void* field300;  
    uint64_t unk308; 
    uint64_t unk310; 
    uint64_t unk318; 
    uint64_t unk320; 
    uint64_t unk328; 
    uint64_t unk330; 
    uint64_t unk338; 
    uint64_t unk340; 
    uint64_t unk348; 
    uint64_t unk350; 
    uint64_t unk358; 
    uint64_t unk360; 
    uint64_t unk368; 
    uint64_t unk370; 
    uint64_t unk378; 
    uint32_t unk380; 
    uint32_t field384; 
};

struct Component_140dd2510;

struct Result_140dd2510
{
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t unk10; 
    uint64_t unk18; 
    uint64_t unk20; 
    uint64_t unk28; 
    uint64_t unk30; 
    uint64_t unk38; 
    uint32_t unk40; 
    uint8_t field44; 
};

struct CounterState_140dd2510
{
    uint32_t field00; 
    uint32_t unk04;   
    uint32_t unk08;   
    uint32_t unk0c;   
    uint32_t unk10;   
    uint32_t field14; 
};

struct Block_140dd2510
{
    Object_140dd2510* entries[32]; 
    Block_140dd2510* next;         
};

struct Container_140dd2510
{
    uint64_t unk00;                    
    Block_140dd2510* block;            
    uint64_t unk10;                    
    uint64_t unk18;                    
    uint64_t unk20;                    
    uint64_t unk28;                    
    Object_140dd2510** current;        
    uint32_t remaining;                
};

extern uint32_t DAT_1438cce04;
extern void* DAT_145ac64f0;
extern CounterState_140dd2510* DAT_1458ceb30;

Component_140dd2510* FUN_14040f290(Object_140dd2510* object);
Result_140dd2510* FUN_140493df0(Component_140dd2510* component, void** field);
void FUN_140e73f40(void* target, Object_140dd2510* object, void* field, float value);
void FUN_140e0eaa0(Object_140dd2510* object, bool first, bool second, bool third);
bool FUN_140e79590(void* target);
void FUN_140d59480(void* context, Object_140dd2510* object, float value, int flags, uint8_t first, uint8_t second);
CounterState_140dd2510* FUN_140411410(Object_140dd2510* object, uint64_t* local);
void FUN_140ca3f50(CounterState_140dd2510* state, Object_140dd2510* object, void* value, uint8_t flag);

int FUN_140dd2510(Container_140dd2510* self)
{
    Block_140dd2510* block = self->block;
    uint32_t remaining = self->remaining;
    Object_140dd2510** current = self->current;
    Object_140dd2510** blockEnd = (Object_140dd2510 **)(&block->next);

    while (remaining != 0)
    {
        Object_140dd2510* object = *current;
        Component_140dd2510* component;
        Result_140dd2510* scanned;
        Object_140dd2510* held;
        Object_140dd2510* retry;
        CounterState_140dd2510* state;
        CounterState_140dd2510* tracker;
        uint64_t local;
        uint32_t expected;
        void* value;
        bool force = true;

        --remaining;

        if ((*current)->field300 == 0)
            goto nextEntry;

        component = object ? FUN_14040f290(object) : 0;
        scanned = component ? FUN_140493df0(component, &object->field0d0) : 0;
        if (scanned != 0 && scanned->field44 == 8)
        {
            retry = *current;
            FUN_140e73f40(retry->field300, retry, &retry->field0d0, 0.0f);
            goto nextEntry;
        }

        FUN_140e0eaa0(*current, force, force, force);
        held = *current;

        if (held->field300 != 0)
        {
            if (FUN_140e79590(held->field300))
                goto nextEntry;
        }

        held->field384 = DAT_1438cce04;
        FUN_140d59480(DAT_145ac64f0, held, 0.0f, 0, 1, 0);

        expected = DAT_1458ceb30->field14;
        state = FUN_140411410(held, &local);
        if (expected != state->field00)
            goto nextEntry;

        tracker = DAT_1458ceb30;
        value = held->v2e0();
        FUN_140ca3f50(tracker, held, value, 1);

    nextEntry:
        ++current;
        if (current >= blockEnd)
        {
            block = block->next;
            if (block != 0)
            {
                current = block->entries;
                blockEnd = (Object_140dd2510 **)(&block->next);
            }
        }
    }

    return 1;
}
}   // namespace f4m_140dd2510

// @f4 0x140dd2680
namespace f4m_140dd2680 {
struct Actor;
struct UpdateController;

struct ActorValueOwner
{
    unsigned char precedingState[0x40];
    uint32_t mode;
    unsigned char actorSelectionState[0x4c];
    Actor* activeActor;
};

struct UpdateKind
{
    uint8_t type;
};

struct UpdateForm
{
    const void* dispatch;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formID;
    uint16_t formDetails;
    uint8_t type;
};

struct UpdateTarget
{
    unsigned char targetState[0x28];
    UpdateController* controller;
};

struct UpdateEntry
{
    UpdateForm* form;
    unsigned char entryState[0x18];
    UpdateTarget* target;
};

struct ActorReference
{
    Actor* actor;
};

struct ActorContext
{
    ActorReference* reference;
};

struct UpdateRequest
{
    UpdateKind* kind;
    ActorContext** context;
};

extern float DAT_145b5b6d0;
extern ActorValueOwner* DAT_1458e2a30;
float FUN_140fe3da0(ActorValueOwner* owner, Actor* actor);
void FUN_140fc7320(UpdateController* controller, float delta, Actor* actor);

struct UpdateEntryArray
{
    UpdateEntry* entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;

    UpdateEntry* Iterator(uint32_t index) const
    {
        UpdateEntry* iterator = 0;
        if (count)
        {
            iterator = entries + index;
        }
        return iterator;
    }

    uint32_t FUN_140dd2680(const UpdateRequest& request);
};

uint32_t UpdateEntryArray::FUN_140dd2680(const UpdateRequest& request)
{
    UpdateEntry* entry = Iterator(0);
    UpdateEntry* end = Iterator(count);
    for (; entry != end; ++entry)
    {
        if (entry->form->type == request.kind->type)
        {
            UpdateController* controller = entry->target->controller;
            if (controller)
            {
                const ActorReference* reference = (*request.context)->reference;
                float delta = DAT_145b5b6d0;
                ActorValueOwner* owner = DAT_1458e2a30;
                if (owner->mode == 1 && reference->actor == owner->activeActor)
                {
                    delta *= FUN_140fe3da0(owner, reference->actor);
                }
                FUN_140fc7320(controller, delta, reference->actor);
            }
        }
    }
    return 1;
}
}   // namespace f4m_140dd2680

// @f4 0x140dd2760
namespace f4m_140dd2760 {
struct Element {
    uint64_t field_00;
    uint64_t field_08;
};

struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element* begin() const { return base.size == 0 ? 0 : static_cast<Element*>(allocator.data); }
    Element* end() const { return base.size == 0 ? 0 : static_cast<Element*>(allocator.data) + base.size; }
};

extern bool FUN_1401a6c20(Element* element, int flags);
extern int FUN_140de5c60(void* context, Element* element);

inline int Visit(Element* element, void** context) {
    if (FUN_1401a6c20(element, 0)) {
        return FUN_140de5c60(*context, element);
    }
    return 1;
}

// Visits each element; stops at the first result other than 1.
int FUN_140dd2760(ElementList* list, void** context) {
    int result = 1;
    for (Element& element : *list) {
        result = Visit(&element, context);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_140dd2760

// @f4 0x140dd27f0
namespace f4m_140dd27f0 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock140dd27f0 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock140dd27f0* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock140dd27f0* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard140dd27f0 {
    explicit ReadLockGuard140dd27f0(ReadWriteLock140dd27f0* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard140dd27f0() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock140dd27f0* lock;
};

struct Collection140dd27f0 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock140dd27f0 lock;  // 78

    void FUN_140dd27f0(void* argument);
};
// Work on the items with `argument`.
void FUN_140dd2760(void* items, void* argument) throw();

// Run FUN_140dd2760 on the items under the read lock.
void Collection140dd27f0::FUN_140dd27f0(void* argument)
{
    ReadLockGuard140dd27f0 guard(&lock);
    FUN_140dd2760(items, argument);
}
}   // namespace f4m_140dd27f0

// @f4 0x140dd2840
namespace f4m_140dd2840 {
struct ElementPair_140dd2840
{
    uint64_t key;
    void* object;
};

struct ObjectWithType_140dd2840
{
    uint8_t unk00[0x18];
    int32_t type;
};

struct PairArray_140dd2840
{
    ElementPair_140dd2840* data;
    uint8_t unk08[8];
    uint32_t count;
};

void FUN_140f5de90(ObjectWithType_140dd2840* object);

int FUN_140dd2840(PairArray_140dd2840* array)
{
    ElementPair_140dd2840* end = 0;
    ElementPair_140dd2840* begin = 0;
    if (array->count != 0)
    {
        begin = array->data;
        end = begin + array->count;
    }
    for (ElementPair_140dd2840* pair = begin; pair != end; ++pair)
    {
        ObjectWithType_140dd2840* object = (ObjectWithType_140dd2840*)pair->object;
        if (object->type == 4)
            FUN_140f5de90(object);
    }
    return 1;
}
}   // namespace f4m_140dd2840

// @f4 0x140dd2890
namespace f4m_140dd2890 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Element;

struct Object3
{
    Object5* m0; // +0x0
};

struct Object4
{
    unsigned char m0; // +0x0
};

struct Object5
{
    uint8_t pad0[0x1a];
    unsigned char m1a; // +0x1a
};

struct Object6
{
    Object7* m0; // +0x0
};

struct Object7
{
    void* m0; // +0x0
};

struct Object2
{
    Object4* m0; // +0x0
    Object6* m8; // +0x8
};

struct Element
{
    Object5* m0; // +0x0
    uint8_t pad8[0x20];
};

struct Object
{
    void* m0; // +0x0
    unsigned char pad8[0x8];
    uint32_t m10; // +0x10
    bool empty() const { return m10 == 0; }
    Element* begin() const { return empty() ? 0 : (Element*)m0; }
    Element* end() const { return empty() ? 0 : (Element*)m0 + m10; }
    int FUN_140dd2890(Object2* apArg2);
};

void FUN_1400115b0(void*, void*) throw();

int Object::FUN_140dd2890(Object2* __restrict apArg2)
{
    Element* first = begin();
    Element* last = end();
    for (Element* cur = first; cur != last; ++cur)
    {
        if (cur->m0->m1a == apArg2->m0->m0)
        {
            FUN_1400115b0(apArg2->m8->m0->m0, cur);
        }
    }
    return 1;
}
}   // namespace f4m_140dd2890

// @f4 0x140dd2910
namespace f4m_140dd2910 {
// addr: 0x140dd2910
// src: RTTI, PC_PDB_2019 0x140dd2910

struct EquippedItemObject_140dd2910 {
    char pad[0x1a];
    unsigned char type;
};

struct AimBase_140dd2910 {
};

struct AimModel : AimBase_140dd2910 {
    void Update(float);
};

struct EquippedItemComponent_140dd2910 {
    char pad[0x20];
    AimModel* aimModel;
};

struct EquippedItem_140dd2910 {
    EquippedItemObject_140dd2910* object;
    char pad[0x18];
    EquippedItemComponent_140dd2910* component;
};

struct LambdaFunctor_140dd2910 {
    unsigned char const* type;
};

struct Array_140dd2910 : public BSTArrayHeapAllocator, public BSTArrayBase {
};

extern "C" float DAT_145b5b6d0;

int FUN_140dd2910(Array_140dd2910 const* self, LambdaFunctor_140dd2910 const& functor)
{
    EquippedItem_140dd2910* it = self->size == 0 ? 0 : (EquippedItem_140dd2910*)self->data;
    EquippedItem_140dd2910* last = self->size == 0 ? 0 : (EquippedItem_140dd2910*)self->data + self->size;
    for (; it != last; ++it) {
        if (it->object->type == *functor.type) {
            AimModel* aim = it->component->aimModel;
            if (aim) {
                aim->Update(DAT_145b5b6d0);
            }
        }
    }
    return 1;
}
}   // namespace f4m_140dd2910

// @f4 0x140dd29a0
namespace f4m_140dd29a0 {
// addr: 0x140dd29a0
// src: reasoned, PC_PDB_2019 0x140dd29a0
// BSTArray<BGSInventoryItem>::ForEach with the armor rating lambda: hands each inventory item that has an
// indexed stack activity to the armor rating visitor and stops as soon as the visitor does not ask to continue.


enum ForEachResult_140dd29a0
{
    kStop_140dd29a0 = 0,
    kContinue_140dd29a0 = 1
};

class BGSInventoryItem_140dd29a0
{
public:
    void* pObject;      // 0x00
    void* pStackData;   // 0x08
};

bool FUN_1401a6c20(const void* apItem, uint32_t auiStackIndex);

class ArmorRatingVisitorBase_140dd29a0
{
public:
    ForEachResult_140dd29a0 FUN_140ca7130(const BGSInventoryItem_140dd29a0& arItem, uint32_t auiStackIndex);
};

struct ArmorRatingFunctor_140dd29a0
{
    ArmorRatingVisitorBase_140dd29a0* pVisitor;   // 0x00

    ForEachResult_140dd29a0 operator()(const BGSInventoryItem_140dd29a0& arItem) const
    {
        if (FUN_1401a6c20(&arItem, 0))
            return pVisitor->FUN_140ca7130(arItem, 0xFFFFFFFF);
        return kContinue_140dd29a0;
    }
};

class InventoryItemArray_140dd29a0
{
public:
    BGSInventoryItem_140dd29a0* pData;   // 0x00
    uint32_t uiCapacity;                 // 0x08
    uint32_t uiPad0C;                    // 0x0c
    uint32_t uiSize;                     // 0x10

    const BGSInventoryItem_140dd29a0* begin() const { return uiSize ? pData : 0; }
    const BGSInventoryItem_140dd29a0* end() const { return uiSize ? pData + uiSize : 0; }

    ForEachResult_140dd29a0 FUN_140dd29a0(const ArmorRatingFunctor_140dd29a0& arFunctor) const;
};

ForEachResult_140dd29a0 InventoryItemArray_140dd29a0::FUN_140dd29a0(const ArmorRatingFunctor_140dd29a0& arFunctor) const
{
    const BGSInventoryItem_140dd29a0* pEnd = 0;
    const BGSInventoryItem_140dd29a0* pIter = 0;
    if (uiSize)
    {
        pIter = pData;
        pEnd = pIter + uiSize;
    }
    ForEachResult_140dd29a0 eResult = kContinue_140dd29a0;
    for (; pIter != pEnd; ++pIter)
    {
        eResult = arFunctor(*pIter);
        if (eResult != kContinue_140dd29a0)
            break;
    }
    return eResult;
}
}   // namespace f4m_140dd29a0

// @f4 0x140dd2a30
namespace f4m_140dd2a30 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock140dd2a30 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock140dd2a30* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock140dd2a30* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard140dd2a30 {
    explicit ReadLockGuard140dd2a30(ReadWriteLock140dd2a30* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard140dd2a30() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock140dd2a30* lock;
};

struct Collection140dd2a30 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock140dd2a30 lock;  // 78

    void FUN_140dd2a30(void* argument);
};
// Work on the items with `argument`.
void FUN_140dd29a0(void* items, void* argument) throw();

// Run FUN_140dd29a0 on the items under the read lock.
void Collection140dd2a30::FUN_140dd2a30(void* argument)
{
    ReadLockGuard140dd2a30 guard(&lock);
    FUN_140dd29a0(items, argument);
}
}   // namespace f4m_140dd2a30

// @f4 0x140dd2a80
namespace f4m_140dd2a80 {
struct Element
{
    uint8_t unknown000[0x28];
};

class Visitor
{
public:
    uint32_t FUN_140dc9390(Element* element);
};

class ElementArray
{
public:
    uint32_t FUN_140dd2a80(Visitor* visitor);

    Element* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ElementArray::FUN_140dd2a80(Visitor* visitor)
{
    uint32_t result = 1;
    Element* begin = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    for (Element* element = begin; element != end; ++element)
    {
        result = visitor->FUN_140dc9390(element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140dd2a80

// @f4 0x140dd2b00
namespace f4m_140dd2b00 {
// A 40-byte array entry; its fields are not known yet.
struct Entry_140dd2080_140dd2b00 {
    uint64_t data[5];
};

// The owner: an array of entries after an 8-byte header.
struct Owner_140dd2080_140dd2b00 {
    void* header;
    BSTArrayHeapAllocator entries;
    BSTArrayBase entryCount;
};

int FUN_140dc7e70(void* context, Entry_140dd2080_140dd2b00* entry);

int FUN_140dd2b00(Owner_140dd2080_140dd2b00* owner, void* context) {
    Entry_140dd2080_140dd2b00* last = 0;
    Entry_140dd2080_140dd2b00* it = 0;
    if (owner->entryCount.size) {
        it = static_cast<Entry_140dd2080_140dd2b00*>(owner->entries.data);
    }
    if (owner->entryCount.size) {
        last = static_cast<Entry_140dd2080_140dd2b00*>(owner->entries.data) + owner->entryCount.size;
    }
    int result = 1;
    for (; it != last; ++it) {
        result = FUN_140dc7e70(context, it);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_140dd2b00

// @f4 0x140dd2b80
namespace f4m_140dd2b80 {
// FUN_140dd2b80: hands each item of an array whose object has the filter's type to FUN_140dceb90 with the filter's
// target, stopping with that result when it is anything but 1 (continue); 1 otherwise. The array, its items and the
// filter are private stand-ins; BSTArray's begin/end are written as the shared header's fields allow.

struct TypedObject
{
    uint8_t unknown000[0x1a];
    uint8_t type;
};

struct Item
{
    TypedObject* object;
    uint8_t unknown008[0x20];
};

class Target;

uint32_t FUN_140dceb90(Target* target, Item* item);

struct TypeFilter
{
    uint32_t operator()(Item& item) const
    {
        return item.object->type == *type ? FUN_140dceb90(*target, &item) : 1;
    }

    const uint8_t* type;
    Target** target;
};

struct ItemArray
{
    bool empty() const { return base.size == 0; }
    Item* begin() { return empty() ? 0 : static_cast<Item*>(allocator.data); }
    Item* end() { return empty() ? 0 : static_cast<Item*>(allocator.data) + base.size; }

    uint32_t FUN_140dd2b80(TypeFilter& filter);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t ItemArray::FUN_140dd2b80(TypeFilter& filter)
{
    uint32_t result = 1;
    for (Item& item : *this)
    {
        result = filter(item);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140dd2b80

// @f4 0x140dd2d50
namespace f4m_140dd2d50 {
// Only the addresses of these types matter here.  src: PDB 1.10.155
struct BGSInventoryItem;
struct InventoryForEachFunctor;

// The lock that guards the inventory's read path.  src: PDB 1.10.155
struct BSReadWriteLock {
    uint32_t readerCount;
    uint32_t writerLock;
};

// BSTArray<BGSInventoryItem, BSTArrayHeapAllocator> layout.  src: PDB 1.10.155
struct InventoryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// src: PDB 1.10.155  BGSInventoryList
struct BGSInventoryList {
    char pad0[0x58];
    InventoryArray DataA;
    float fCachedWeight;
    uint32_t hOwner;
    BSReadWriteLock RWLock;
};

// Callees.  src: PDB 1.10.155
extern void FUN_141b10930(BSReadWriteLock* lock);                                         // BSReadWriteLock::LockForRead
extern void FUN_140dd2c20(InventoryArray* array, const InventoryForEachFunctor* functor); // BSTArray<...>::ForEach
extern void FUN_141b10bf0(BSReadWriteLock* lock);                                         // BSReadWriteLock::UnlockRead

// Takes the lock for reading and keeps its address for the matching unlock.
struct ReadLockScope {
    BSReadWriteLock* lock;
    ReadLockScope(BSReadWriteLock* l) : lock(l) { FUN_141b10930(l); }
};

// BGSInventoryList::ForEach<lambda_47a53347c5ef0374903a448eff2a5f04>  src: PDB 1.10.155
void FUN_140dd2d50(BGSInventoryList* self, const InventoryForEachFunctor* arFunctor)
{
    ReadLockScope guard(&self->RWLock);
    FUN_140dd2c20(&self->DataA, arFunctor);
    if (guard.lock != nullptr)
        FUN_141b10bf0(guard.lock);
}
}   // namespace f4m_140dd2d50

// @f4 0x140dd2e00
namespace f4m_140dd2e00 {
struct TaggedObject;

// Descriptor of a tracked item; only its category is read here.
struct ItemDescriptor
{
    uint8_t pad00[0x1A];
    uint8_t category;  // 0x1A
};

// One tracked item: its descriptor and the object that handles it.
struct TrackedItem
{
    ItemDescriptor* descriptor;  // 0x00
    uint64_t pad08[3];
    TaggedObject* handler;       // 0x20
};

// Category to match, passed by address.
struct CategoryFilter
{
    const uint8_t* category;
};

void FUN_140e6f680(TaggedObject* handler, bool flag);

// BSTArray<TrackedItem>.
struct TrackedItemArray : BSTArrayHeapAllocator, BSTArrayBase
{
    TrackedItem* begin() const { return size == 0 ? 0 : static_cast<TrackedItem*>(data); }
    TrackedItem* end() const { return size == 0 ? 0 : static_cast<TrackedItem*>(data) + size; }

    int FUN_140dd2e00(const CategoryFilter& filter);
};

// Flags the handler of every item in the filter's category.
int TrackedItemArray::FUN_140dd2e00(const CategoryFilter& filter)
{
    TrackedItem* it = begin();
    TrackedItem* last = end();
    for (; it != last; ++it)
    {
        if (it->descriptor->category == *filter.category)
            FUN_140e6f680(it->handler, true);
    }
    return 1;
}
}   // namespace f4m_140dd2e00

// @f4 0x140dd2e80
namespace f4m_140dd2e80 {
struct NiAVObject;  // src: PDB 1.10.155
class Actor;        // src: PDB 1.10.155

// A form's type byte.  src: F4SE (GameForms.h, formType at 0x1A)
struct TESForm {
    char pad00[0x1A];
    unsigned char formType;  // +0x1A
};

// The equip slot an item sits in.  src: PDB 1.10.155
struct BGSEquipIndex {
    unsigned int uiIndex;
};

// A form together with its instance data.  src: PDB 1.10.155
struct BGSObjectInstance {
    TESForm* pObject;      // +0x00
    void* spInstanceData;  // +0x08
};

// One entry of an actor's equipped-item array.  src: PDB 1.10.155
struct EquippedItem {
    BGSObjectInstance Item;     // +0x00
    const void* pEquipSlot;     // +0x10
    BGSEquipIndex EquipIndex;   // +0x18
    void* spData;               // +0x20
};

// Actor::PrecacheData::<lambda_95afeccb95e6927aee22534f2e0c0409>: the actor
// the outer closure belongs to.  src: PDB 1.10.155
struct PrecacheDataLambda {
    Actor* __this;  // +0x00
};

// AIProcess::ForEachEquippedWeapon::<lambda_0024e56185ad56e07e4691319f626faa>.
// src: PDB 1.10.155
struct EquippedWeaponLambda {
    const PrecacheDataLambda* arFunctor;  // +0x00
};

// AIProcess::ForEachEquippedItem::<lambda_5231fff4b4213e04bc5842fbce3874bf>.
// src: PDB 1.10.155
struct EquippedItemLambda {
    unsigned char* aeFormType;                // +0x00
    const EquippedWeaponLambda* arFunctor;    // +0x08
};

// BSTArray<EquippedItem,BSTArrayHeapAllocator>.  src: PDB 1.10.155
struct EquippedItemArray {
    BSTArrayHeapAllocator allocator;  // +0x00
    BSTArrayBase base;                // +0x10

    EquippedItem* data() const { return static_cast<EquippedItem*>(allocator.data); }

    EquippedItem* begin() const
    {
        if (base.size == 0)
            return nullptr;
        return data();
    }

    EquippedItem* end() const
    {
        EquippedItem* pItem = nullptr;
        if (base.size != 0)
            pItem = data() + base.size;
        return pItem;
    }
};

extern NiAVObject* FUN_140d979b0(Actor* pActor, BGSEquipIndex slot);  // Actor::GetFireNode

// BSTArray<EquippedItem,BSTArrayHeapAllocator>::ForEach<<lambda_5231fff4b4213e04bc5842fbce3874bf> >  src: PC_PDB_2019 0x140dd2e80
int FUN_140dd2e80(const EquippedItemArray* pArray, const EquippedItemLambda* pFunctor)
{
    for (EquippedItem* pItem = pArray->begin(), *pItemEnd = pArray->end(); pItem != pItemEnd; ++pItem)
    {
        if (pItem->Item.pObject->formType == *pFunctor->aeFormType)
            FUN_140d979b0(pFunctor->arFunctor->arFunctor->__this, pItem->EquipIndex);
    }
    return 1;
}
}   // namespace f4m_140dd2e80

// @f4 0x140dd2f00
namespace f4m_140dd2f00 {
class Entry;

extern "C" void FUN_140078140(Entry* entry);

class EntryArray
{
public:
    uint32_t FUN_140dd2f00();

    Entry** entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t EntryArray::FUN_140dd2f00()
{
    Entry** current = count == 0 ? 0 : entries;
    Entry** end = count == 0 ? 0 : entries + count;
    for (; current != end; ++current)
    {
        Entry* entry = *current;
        if (entry != 0)
            FUN_140078140(entry);
    }
    return 1;
}
}   // namespace f4m_140dd2f00

// @f4 0x140dd2f50
namespace f4m_140dd2f50 {
struct Item_140dd2f50
{
    void* a;
    void* b;
};

bool FUN_1401a6c20(Item_140dd2f50* item, void* arg);
int FUN_140de6400(void* visitor, Item_140dd2f50* item);

struct ItemList_140dd2f50
{
    Item_140dd2f50* data;       // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10

    Item_140dd2f50* begin() { return size == 0 ? 0 : data; }
    Item_140dd2f50* end() { return size == 0 ? 0 : data + size; }
};

int FUN_140dd2f50(ItemList_140dd2f50* list, void** visitor)
{
    Item_140dd2f50* it = list->begin();
    Item_140dd2f50* last = list->end();
    int result = 1;
    for (; it != last; ++it)
    {
        if (FUN_1401a6c20(it, 0))
        {
            result = FUN_140de6400(*visitor, it);
            if (result != 1)
                break;
        }
        else
        {
            result = 1;
        }
    }
    return result;
}
}   // namespace f4m_140dd2f50

// @f4 0x140dd2fe0
namespace f4m_140dd2fe0 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock140dd2fe0 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock140dd2fe0* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock140dd2fe0* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard140dd2fe0 {
    explicit ReadLockGuard140dd2fe0(ReadWriteLock140dd2fe0* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard140dd2fe0() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock140dd2fe0* lock;
};

struct Collection140dd2fe0 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock140dd2fe0 lock;  // 78

    void FUN_140dd2fe0(void* argument);
};
// Work on the items with `argument`.
void FUN_140dd2f50(void* items, void* argument) throw();

// Run FUN_140dd2f50 on the items under the read lock.
void Collection140dd2fe0::FUN_140dd2fe0(void* argument)
{
    ReadLockGuard140dd2fe0 guard(&lock);
    FUN_140dd2f50(items, argument);
}
}   // namespace f4m_140dd2fe0
