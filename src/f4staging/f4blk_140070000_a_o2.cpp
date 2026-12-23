// src/f4staging/f4blk_140070000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include <stdint.h>

// @f4 0x14007a000
namespace f4m_14007a000 {
struct QueuedMagicItem;
struct EffectSetting;
struct Object3;

struct QueuedMagicItem
{
    void* m0; // +0x0
    uint8_t pad8[0x58];
    void* m60; // +0x60
    uint8_t pad68[0x20];
    unsigned int m88; // +0x88
    uint8_t pad8c[0x34];
    unsigned char mc0; // +0xc0
    uint8_t padc1[0x7];
    unsigned int mc8; // +0xc8
    uint8_t padcc[0x4];
    void* md0; // +0xd0
    void* md8; // +0xd8
    void* me0; // +0xe0
    void* me8; // +0xe8
};

struct EffectSetting
{
    uint8_t pad0[0xe0];
    Object3* me0; // +0xe0
};

struct Object3
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

struct StackObj20
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
};

extern unsigned char DAT_142c4f558[];
extern unsigned char DAT_142c4f610[];
extern unsigned char DAT_142c4fe28[];
extern unsigned char DAT_142c4fee0[];
void* FUN_1401376b0(void*, void*, void*);
void* FUN_141b10d00(void*);
void* FUN_141ca8880(void*, int, int, unsigned char);

void* FUN_14007a000(QueuedMagicItem* apThis, void* apMagicItem, EffectSetting* apAVEffect)
{
    StackObj20 tmp;
    FUN_141ca8880(apThis, 0, 0, 1);
    apThis->m0 = DAT_142c4f558;
    apThis->m60 = DAT_142c4f610;
    (&apThis->m88)[0] = 0x80000000;
    FUN_141b10d00(&apThis->mc0);
    apThis->mc8 = 0xffffffff;
    apThis->m0 = DAT_142c4fe28;
    apThis->me0 = apMagicItem;
    apThis->md0 = 0;
    apThis->md8 = 0;
    apThis->m60 = DAT_142c4fee0;
    void* value3;
    if (apAVEffect != 0 && apAVEffect->me0 != 0)
    {
        value3 = &apAVEffect->me0->m78;
    }
    else
    {
        value3 = 0;
    }
    apThis->me8 = value3;
    if (value3 != 0)
    {
        tmp.m0 = 0;
        tmp.m8 = (tmp.m8 & 0xed) | 0x2d;
        FUN_1401376b0(apThis, value3, &tmp);
    }
    return apThis;
}
}   // namespace f4m_14007a000

// @f4 0x14007a160
namespace f4m_14007a160 {
// TESModelDB::TESQueuedHandles: a BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 2> (primary vtable at +0,
// BSResource::IEntryDB::PostFlushNotify vtable at +0x60).  src: RTTI
struct TESModelDB_TESQueuedHandles {
    const void* const* vtable;
    uint8_t unk08[0x58];
    const void* const* postFlushNotifyVtable;
    uint8_t unk68[0x20];
    volatile uint32_t queueState;  // shared with the loader threads
    uint8_t unk8c[0x34];
    uint32_t queueSize;
    uint32_t unkc4;
    int32_t unkc8;
};

// vtables of the collection base and of TESModelDB::TESQueuedHandles (primary, PostFlushNotify) (src: RTTI)
extern const void* const DAT_142c4f558[];
extern const void* const DAT_142c4f610[];
extern const void* const DAT_142c4fc68[];
extern const void* const DAT_142c4fd20[];
// base-class constructor
void FUN_141ca8880(TESModelDB_TESQueuedHandles* collection, void* arg1, void* arg2, bool arg3);
// BSTArrayBase constructor
void FUN_141b10d00(uint32_t* arrayBase);

// src: RTTI: constructor of TESModelDB::TESQueuedHandles (BSQueuedResourceCollection constructor inlined)
TESModelDB_TESQueuedHandles* ConstructTESModelDB_TESQueuedHandles(TESModelDB_TESQueuedHandles* handles, void* arg1, void* arg2)
{
    FUN_141ca8880(handles, arg1, arg2, true);
    handles->vtable = DAT_142c4f558;
    handles->postFlushNotifyVtable = DAT_142c4f610;
    handles->queueState = 0x80000000;
    FUN_141b10d00(&handles->queueSize);
    handles->unkc8 = -1;
    handles->vtable = DAT_142c4fc68;
    handles->postFlushNotifyVtable = DAT_142c4fd20;
    return handles;
}
}   // namespace f4m_14007a160

// @f4 0x14007a1d0
namespace f4m_14007a1d0 {
// src: RTTI vtable ??_7?$BSAutoQueuedResourceCollection@VTESModelAndAnimationHandles@AnimationSystemUtils@@@@6B@
namespace AnimationSystemUtils { class TESModelAndAnimationHandles {}; }
template<class T> class BSAutoQueuedResourceCollection { public: virtual void f() {} };
typedef BSAutoQueuedResourceCollection<AnimationSystemUtils::TESModelAndAnimationHandles> Type;
extern void FUN_141ca7d50(void*);
void FUN_14007a1d0(Type* self)
{
    self->Type::BSAutoQueuedResourceCollection();
    void* p = *(void**)((char*)self + 8);
    if (p) FUN_141ca7d50(p);
    p = *(void**)((char*)self + 8);
    if (p && _InterlockedDecrement((long*)((char*)p + 0x30)) == 0) {
        void** vt = *(void***)p;
        ((void(*)(void*, int))vt[0])(p, 1);
    }
}
}   // namespace f4m_14007a1d0

// @f4 0x14007a220
namespace f4m_14007a220 {
// The QueuedFile base (vtable ??_7QueuedFile@@6B@ installed by its teardown FUN_141ca7c70): a reference-counted
// object at +0x48 and an owned allocation at +0x50 are the fields that teardown names.
class QueuedFile
{
public:
	virtual ~QueuedFile();

	void* m_unk08;
	void* m_unk10;
	void* m_unk18;
	void* m_unk20;
	void* m_unk28;
	void* m_unk30;
	void* m_unk38;
	void* m_unk40;
	void* m_object;   // 48
	void* m_buffer;   // 50
	void* m_unk58;
};

void FUN_141ca7c70(QueuedFile* a_file);

// The member at +0x60 (0x28 bytes), torn down by FUN_141b6d090.
struct QueuedFileMember60
{
	void* m_unk00;
	void* m_unk08;
	void* m_unk10;
	void* m_unk18;
	void* m_unk20;
};

// The member at +0x88 (0x38 bytes), cleared by FUN_14007afa0.
struct QueuedFileMember88
{
	void* m_unk00;
	void* m_unk08;
	void* m_unk10;
	void* m_unk18;
	void* m_unk20;
	void* m_unk28;
	void* m_unk30;
};

// The member at +0xc0, whose teardown FUN_141b10fc0 does nothing.
struct QueuedFileMemberC0
{
	void* m_unk00;
};

void FUN_14007afa0(QueuedFileMember88* a_member, bool a_release);
void FUN_141b10fc0(QueuedFileMemberC0* a_member);
void FUN_141b6d090(QueuedFileMember60* a_member);

// The block at +0x60: three members, cleared and torn down together.
struct QueuedFileParts
{
	QueuedFileMember60 m_member60;   // 00
	QueuedFileMember88 m_member88;   // 28
	QueuedFileMemberC0 m_memberC0;   // 60

	void Teardown()
	{
		FUN_14007afa0(&m_member88, true);
		FUN_141b10fc0(&m_memberC0);
		FUN_141b6d090(&m_member60);
	}
};

class QueuedFile_14007a220 : public QueuedFile
{
public:
	QueuedFileParts m_parts;   // 60

	void FUN_14007a220();
};

// Teardown: clears the member at +0x88, tears down the members at +0xc0 and +0x60, then the QueuedFile base.
void QueuedFile_14007a220::FUN_14007a220()
{
	m_parts.Teardown();
	FUN_141ca7c70(this);
}
}   // namespace f4m_14007a220

// @f4 0x14007a270
namespace f4m_14007a270 {
struct EffectItem;  // EffectItem
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<EffectItem*, BSTArrayHeapAllocator>
struct EffectItemPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_14007a270();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void EffectItemPtrArray::FUN_14007a270()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_14007a270

// @f4 0x14007a2b0
namespace f4m_14007a2b0 {
extern "C" void FUN_14007afa0(void* p, bool flag);
extern "C" void FUN_141b10fc0(void* p);
void FUN_14007a2b0(void* self)
{
    FUN_14007afa0(self, true);
    FUN_141b10fc0((char*)self + 0x38);
}
}   // namespace f4m_14007a2b0

// @f4 0x14007a2e0
namespace f4m_14007a2e0 {
extern "C" void FUN_14007afa0(void* p, bool flag);
extern "C" void FUN_141b10fc0(void* p);
void FUN_14007a2e0(void* self)
{
    FUN_14007afa0(self, true);
    FUN_141b10fc0((char*)self + 0x38);
}
}   // namespace f4m_14007a2e0

// @f4 0x14007a340
namespace f4m_14007a340 {
extern "C" void FUN_141b6d090(void* p);
extern "C" void FUN_141ca7c70(void* p);
void FUN_14007a340(void* self)
{
    FUN_141b6d090((char*)self + 0x60);
    FUN_141ca7c70(self);
}
}   // namespace f4m_14007a340

// @f4 0x14007a390
namespace f4m_14007a390 {
class BSFixedString {
public:
    ~BSFixedString();
    const char* data;
};

struct ResourceEntryBucket {
    uint32_t lock;
    void* head;
    void** tail;
};

struct ResourceEntryDB;

extern "C" ResourceEntryDB* DAT_1458cd0a0;
extern "C" bool FUN_141b6e100(void* entry);
extern "C" void FUN_14000e6f0(ResourceEntryBucket* bucket, void* entry);

struct ResourceEntryDB {
    uint8_t headerData[0x88700];
    ResourceEntryBucket buckets[512];
    uint32_t currentBucket;

    void QueueRelease(void* entry, bool immediate) {
        uint32_t bucketIndex = currentBucket;
        if (!immediate) {
            bucketIndex += 511;
        }
        FUN_14000e6f0(&buckets[bucketIndex & 511], entry);
    }
};

struct ResourceEntryHandle {
    void* entry;
    BSFixedString name;

    void Destroy();
};

// Destroys the fixed string key and releases the resource entry into the delayed-release ring buffer.  // src: reasoned
void ResourceEntryHandle::Destroy() {
    name.~BSFixedString();
    void* resource = entry;
    if (resource) {
        ResourceEntryDB* db = DAT_1458cd0a0;
        if (FUN_141b6e100(resource)) {
            db->QueueRelease(resource, false);
        }
    }
}
}   // namespace f4m_14007a390

// @f4 0x14007a4b0
namespace f4m_14007a4b0 {
// Counted object whose reference count is at 0x30; deleted through its virtual destructor on the last release.
class CountedObject
{
public:
    virtual ~CountedObject();

    uint8_t pad08[0x28];
    long refCount;  // 0x30
};

// Counted pointer: assignment takes the new reference before dropping the old one.
struct CountedPointer
{
    CountedObject* pointer;

    CountedPointer* FUN_14007a4b0(CountedObject* object);
};

// Points at object, adjusting both reference counts; returns this.
CountedPointer* CountedPointer::FUN_14007a4b0(CountedObject* object)
{
    CountedObject* old = pointer;
    if (object != old)
    {
        if (object)
            _InterlockedIncrement(&object->refCount);
        pointer = object;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}
}   // namespace f4m_14007a4b0

// @f4 0x14007a4f0
namespace f4m_14007a4f0 {
struct RefObject
{
    virtual void unknown000(uint32_t decrement) = 0;
    uint8_t unknown008[0x28];
    long refCount;
};

struct RefPointerSlot
{
    RefObject* pointer;
};

RefPointerSlot* FUN_14007a4f0(RefPointerSlot* self, RefObject* next)
{
    RefObject* previous = self->pointer;
    if (next != previous)
    {
        if (next != NULL)
            _InterlockedIncrement(&next->refCount);
        self->pointer = next;
        if (previous != NULL)
        {
            if (_InterlockedDecrement(&previous->refCount) == 0)
                previous->unknown000(1);
        }
    }
    return self;
}
}   // namespace f4m_14007a4f0

// @f4 0x14007a5e0
namespace f4m_14007a5e0 {
template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object with its count at +0x30 that deletes itself through its first virtual (the deleting
// destructor, flag 1 = free the memory) when the count reaches zero; DecRefCount returns the new count.
class RefObjectCountAt30
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	void*         unk08;       // 08
	void*         unk10;       // 10
	void*         unk18;       // 18
	void*         unk20;       // 20
	void*         unk28;       // 28
	volatile long m_refCount;  // 30
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void FUN_141b0f450(MemoryManager* a_manager, int* a_state);

// The constructor of the object created here (0xe0 bytes): takes the owner's word at +0x18 and pointer at +0x10.
RefObjectCountAt30* FUN_14007a0e0(void* a_memory, unsigned int a_value, void* a_pointer);

// An owner of a lazily created reference-counted object: the object pointer at +8, then the two values its
// constructor is given.
struct LazyObjectOwnereb500_14007a5e0
{
	void*                         unk00;     // 00
	NiPointer<RefObjectCountAt30> m_object;  // 08
	void*                         m_pointer; // 10
	unsigned int                  m_value;   // 18

	NiPointer<RefObjectCountAt30>& FUN_14007a5e0();
};

// Returns the object, creating it on first use from the game's memory manager (set up first if needed).
NiPointer<RefObjectCountAt30>& LazyObjectOwnereb500_14007a5e0::FUN_14007a5e0()
{
	if (!m_object.m_object) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		void* memory = DAT_1438cc980.Allocate(0xe0, 0, false);
		RefObjectCountAt30* object = memory ? FUN_14007a0e0(memory, m_value, m_pointer) : 0;
		RefObjectCountAt30* old = m_object.m_object;
		if (object != old) {
			if (object) {
				_InterlockedIncrement(&object->m_refCount);
			}
			m_object.m_object = object;
			if (old) {
				old->DecRefCount();
			}
		}
	}
	return m_object;
}
}   // namespace f4m_14007a5e0

// @f4 0x14007a6e0
namespace f4m_14007a6e0 {
extern void FUN_1400793d0(void*, uint32_t, uint8_t, void*, void*);
int FUN_14007a6e0(uint8_t* self, void* dest)
{
    FUN_1400793d0(dest, *(uint32_t*)(self + 0x1c), *(uint8_t*)(self + 0x20), self + 0x10, self + 0x18);
    return true;
}
}   // namespace f4m_14007a6e0

// @f4 0x14007a710
namespace f4m_14007a710 {
class Effect;
extern int32_t FUN_14006d230(const Effect* effect);

class LargestAreaFunctor {
public:
    virtual ~LargestAreaFunctor();
    virtual uint32_t operator()(const Effect* effect);
    int32_t area;
};

// src: RTTI for LargestAreaFunctor; retains the largest effect area and continues traversal.
uint32_t LargestAreaFunctor::operator()(const Effect* effect)
{
    int32_t largest = area;
    int32_t current = FUN_14006d230(effect);
    if (current > largest)
        largest = current;
    area = largest;
    return 1;
}
}   // namespace f4m_14007a710

// @f4 0x14007a740
namespace f4m_14007a740 {
class Effect;
extern int32_t FUN_14006d290(const Effect* effect);

class LongestDurationFunctor {
public:
    virtual ~LongestDurationFunctor();
    virtual uint32_t operator()(const Effect* effect);
    int32_t duration;
};

// src: RTTI for LongestDurationFunctor; retains the largest effect duration and continues traversal.
uint32_t LongestDurationFunctor::operator()(const Effect* effect)
{
    int32_t largest = duration;
    int32_t current = FUN_14006d290(effect);
    if (current > largest)
        largest = current;
    duration = largest;
    return 1;
}
}   // namespace f4m_14007a740

// @f4 0x14007a770
namespace f4m_14007a770 {
struct S { char pad[8]; uint32_t f8; uint32_t pad2; uint32_t f10; };
int FUN_14007a770(S* self)
{
    bool (**vt)(S*) = (bool (**)(S*))*(void***)self;
    if (vt[2](self)) {
        self->f8 = self->f10;
        return false;
    }
    ++self->f10;
    return true;
}
}   // namespace f4m_14007a770

// @f4 0x14007a800
namespace f4m_14007a800 {
// src: RTTI vtable ??_7?$BSAutoQueuedResourceCollection@VTESModelAndAnimationHandles@AnimationSystemUtils@@@@6B@
namespace AnimationSystemUtils { class TESModelAndAnimationHandles {}; }
template<class T> class BSAutoQueuedResourceCollection { public: virtual void f() {} };
typedef BSAutoQueuedResourceCollection<AnimationSystemUtils::TESModelAndAnimationHandles> Type;
extern void FUN_141ca7d50(void*);
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(void*, void*);
void FUN_141b0f2e0(void*, void*, int);
void* FUN_14007a800(Type* self, uint32_t flags)
{
    self->Type::BSAutoQueuedResourceCollection();
    void* p = *(void**)((char*)self + 8);
    if (p) FUN_141ca7d50(p);
    p = *(void**)((char*)self + 8);
    if (p && _InterlockedDecrement((long*)((char*)p + 0x30)) == 0) {
        void** vt = *(void***)p;
        ((void(*)(void*, int))vt[0])(p, 1);
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14007a800

// @f4 0x14007a890
namespace f4m_14007a890 {
// src: PC_PDB_2019 0x14007a890
// BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>,2>::`scalar deleting destructor'

extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* allocator, int* lockState) throw();
void FUN_141b0f2e0(void* allocator, void* block, bool aligned) throw();
void FUN_14007afa0(void* state, bool flag) throw();
void FUN_141b10fc0(void* array) throw();
void FUN_141b6d090(void* subObject) throw();
void FUN_141ca7c70(void* object) throw();

// src: RTTI QueuedFile
struct QueuedFile {
    ~QueuedFile() throw() { FUN_141ca7c70(this); }
    void* vtable;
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
    uint64_t unk58;
};

// src: RTTI BSResource::IEntryDB::PostFlushNotify
struct PostFlushNotify {
    ~PostFlushNotify() throw() { FUN_141b6d090(this); }
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

// src: PC_PDB_2019 HandlesA
struct HandleArray {
    ~HandleArray() throw() {
        FUN_14007afa0(this, true);
        FUN_141b10fc0(&count);
    }
    uint64_t slot00;
    uint64_t slot08;
    uint64_t slot10;
    uint64_t slot18;
    uint64_t slot20;
    uint64_t slot28;
    uint64_t slot30;
    uint32_t count;
};

// // src: PC_PDB_2019 0x14007a890
struct QueuedCollection : QueuedFile, PostFlushNotify {
    __forceinline ~QueuedCollection() throw() {}
    HandleArray handles;
    uint32_t busyList;
};

static inline void HeapFree(void* block) {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}

// Destroys the queued collection and, when asked, returns its memory to the heap.
QueuedCollection* FUN_14007a890(QueuedCollection* self, unsigned int flags) {
    self->~QueuedCollection();
    if (flags & 1)
        HeapFree(self);
    return self;
}
}   // namespace f4m_14007a890

// @f4 0x14007a920
namespace f4m_14007a920 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_14006cda0(void* object);

void* FUN_14007a920(void* object, unsigned int flags)
{
    FUN_14006cda0(object);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14007a920

// @f4 0x14007a980
#pragma push_macro("MagicItemTraversalFunctor_DESTRUCTOR_DECLARED")
namespace f4m_14007a980 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef MagicItemTraversalFunctor_DESTRUCTOR_DECLARED
#define MagicItemTraversalFunctor_DESTRUCTOR_DECLARED
class MagicItemTraversalFunctor {
public:
    virtual ~MagicItemTraversalFunctor() {}
};
#endif

MagicItemTraversalFunctor* FUN_14007a980(MagicItemTraversalFunctor* object, unsigned int flags)
{
    object->MagicItemTraversalFunctor::~MagicItemTraversalFunctor();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14007a980
#pragma pop_macro("MagicItemTraversalFunctor_DESTRUCTOR_DECLARED")

// @f4 0x14007a9d0
#pragma push_macro("MagicItemTraversalFunctor_DESTRUCTOR_DECLARED")
namespace f4m_14007a9d0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef MagicItemTraversalFunctor_DESTRUCTOR_DECLARED
#define MagicItemTraversalFunctor_DESTRUCTOR_DECLARED
class MagicItemTraversalFunctor {
public:
    virtual ~MagicItemTraversalFunctor() {}
};
#endif

MagicItemTraversalFunctor* FUN_14007a9d0(MagicItemTraversalFunctor* object, unsigned int flags)
{
    object->MagicItemTraversalFunctor::~MagicItemTraversalFunctor();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14007a9d0
#pragma pop_macro("MagicItemTraversalFunctor_DESTRUCTOR_DECLARED")

// @f4 0x14007aa20
#pragma push_macro("MagicItemTraversalFunctor_DESTRUCTOR_DECLARED")
namespace f4m_14007aa20 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef MagicItemTraversalFunctor_DESTRUCTOR_DECLARED
#define MagicItemTraversalFunctor_DESTRUCTOR_DECLARED
class MagicItemTraversalFunctor {
public:
    virtual ~MagicItemTraversalFunctor() {}
};
#endif

MagicItemTraversalFunctor* FUN_14007aa20(MagicItemTraversalFunctor* object, unsigned int flags)
{
    object->MagicItemTraversalFunctor::~MagicItemTraversalFunctor();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14007aa20
#pragma pop_macro("MagicItemTraversalFunctor_DESTRUCTOR_DECLARED")

// @f4 0x14007aa70
namespace f4m_14007aa70 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_14007a390(void* object);

void* FUN_14007aa70(void* object, unsigned int flags)
{
    FUN_14007a390(object);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14007aa70

// @f4 0x14007aad0
#pragma push_macro("MagicItemTraversalFunctor_DESTRUCTOR_DECLARED")
namespace f4m_14007aad0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef MagicItemTraversalFunctor_DESTRUCTOR_DECLARED
#define MagicItemTraversalFunctor_DESTRUCTOR_DECLARED
class MagicItemTraversalFunctor {
public:
    virtual ~MagicItemTraversalFunctor() {}
};
#endif

MagicItemTraversalFunctor* FUN_14007aad0(MagicItemTraversalFunctor* object, unsigned int flags)
{
    object->MagicItemTraversalFunctor::~MagicItemTraversalFunctor();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14007aad0
#pragma pop_macro("MagicItemTraversalFunctor_DESTRUCTOR_DECLARED")

// @f4 0x14007ab20
#pragma push_macro("MagicItemTraversalFunctor_DESTRUCTOR_DECLARED")
namespace f4m_14007ab20 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef MagicItemTraversalFunctor_DESTRUCTOR_DECLARED
#define MagicItemTraversalFunctor_DESTRUCTOR_DECLARED
class MagicItemTraversalFunctor {
public:
    virtual ~MagicItemTraversalFunctor() {}
};
#endif

MagicItemTraversalFunctor* FUN_14007ab20(MagicItemTraversalFunctor* object, unsigned int flags)
{
    object->MagicItemTraversalFunctor::~MagicItemTraversalFunctor();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14007ab20
#pragma pop_macro("MagicItemTraversalFunctor_DESTRUCTOR_DECLARED")

// @f4 0x14007ab70
namespace f4m_14007ab70 {
class MagicItem {
public:
    void* FUN_14007ab70(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140077740(void* object);

void* MagicItem::FUN_14007ab70(unsigned int flags)
{
    FUN_140077740(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14007ab70

// @f4 0x14007abd0
#pragma push_macro("MagicItemTraversalFunctor_DESTRUCTOR_DECLARED")
namespace f4m_14007abd0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef MagicItemTraversalFunctor_DESTRUCTOR_DECLARED
#define MagicItemTraversalFunctor_DESTRUCTOR_DECLARED
class MagicItemTraversalFunctor {
public:
    virtual ~MagicItemTraversalFunctor() {}
};
#endif

MagicItemTraversalFunctor* FUN_14007abd0(MagicItemTraversalFunctor* object, unsigned int flags)
{
    object->MagicItemTraversalFunctor::~MagicItemTraversalFunctor();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14007abd0
#pragma pop_macro("MagicItemTraversalFunctor_DESTRUCTOR_DECLARED")

// @f4 0x14007ac20
#pragma push_macro("MagicItemTraversalFunctor_DESTRUCTOR_DECLARED")
namespace f4m_14007ac20 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef MagicItemTraversalFunctor_DESTRUCTOR_DECLARED
#define MagicItemTraversalFunctor_DESTRUCTOR_DECLARED
class MagicItemTraversalFunctor {
public:
    virtual ~MagicItemTraversalFunctor() {}
};
#endif

MagicItemTraversalFunctor* FUN_14007ac20(MagicItemTraversalFunctor* object, unsigned int flags)
{
    object->MagicItemTraversalFunctor::~MagicItemTraversalFunctor();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14007ac20
#pragma pop_macro("MagicItemTraversalFunctor_DESTRUCTOR_DECLARED")

// @f4 0x14007ac70
namespace f4m_14007ac70 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

class MagicItemTraversalFunctor
{
public:
    virtual ~MagicItemTraversalFunctor() {}
    virtual bool Visit(void* effect);
};

MagicItemTraversalFunctor* FUN_14007ac70(MagicItemTraversalFunctor* functor, uint32_t flags)
{
    functor->MagicItemTraversalFunctor::~MagicItemTraversalFunctor();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, functor, false);
    }
    return functor;
}
}   // namespace f4m_14007ac70

// @f4 0x14007acc0
namespace f4m_14007acc0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_141c8e4a0(void* object);

void* FUN_14007acc0(void* object, unsigned int flags)
{
    FUN_141c8e4a0(object);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14007acc0

// @f4 0x14007ad20
namespace f4m_14007ad20 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142c4fc68[];
extern uint8_t DAT_142c4fd20[];
void FUN_141c8e4a0(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_14007ad20(void** self, uint32_t flags) {
    self[0] = DAT_142c4fc68;
    self[0x60 / 8] = DAT_142c4fd20;
    FUN_141c8e4a0(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14007ad20

// @f4 0x14007ad90
namespace f4m_14007ad90 {
extern "C" void FUN_141c8e4a0(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" void* DAT_142c4fc68;
extern "C" void* DAT_142c4fd20;
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct TESQueuedHandles_14007ad90 {
    void* vtable;
    uint64_t unk08[11];
    void* vtable60;
};

extern "C" TESQueuedHandles_14007ad90* FUN_14007ad90(TESQueuedHandles_14007ad90* self, uint32_t flags)
{
    self->vtable = &DAT_142c4fc68;
    self->vtable60 = &DAT_142c4fd20;
    FUN_141c8e4a0(self);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_14007ad90

// @f4 0x14007ae00
namespace f4m_14007ae00 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initFlag);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// TESModelDB_TESQueuedHandles (src: RTTI)
struct TESModelDB_TESQueuedHandles {
    const void* const* vtable;
    char unknown08[0x58];
    const void* const* vtablePostFlushNotify;
};

// src: RTTI vtable ??_7TESQueuedHandles@TESModelDB@@6B@
extern const void* const DAT_142c4fc68[];
// src: RTTI vtable ??_7TESQueuedHandles@TESModelDB@@6BPostFlushNotify@IEntryDB@BSResource@@@
extern const void* const DAT_142c4fd20[];
void FUN_141c8e4a0(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the TESModelDB_TESQueuedHandles vtable)
TESModelDB_TESQueuedHandles* TESModelDB_TESQueuedHandles_ScalarDeletingDestructor_14007ae00(TESModelDB_TESQueuedHandles* object, uint32_t flags)
{
    object->vtable = DAT_142c4fc68;
    object->vtablePostFlushNotify = DAT_142c4fd20;
    FUN_141c8e4a0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14007ae00

// @f4 0x14007aea0
namespace f4m_14007aea0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_14007aea0(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_14007aea0

// @f4 0x14007af00
namespace f4m_14007af00 {
struct EffectItem;  // EffectItem

// BSTArray<EffectItem*, BSTArrayHeapAllocator>
struct EffectItemPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t EffectItemPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(EffectItem*));
}
}   // namespace f4m_14007af00

// @f4 0x14007af70
namespace f4m_14007af70 {
struct EffectItem;  // EffectItem

// BSTArray<EffectItem*, BSTArrayHeapAllocator>
struct EffectItemPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void EffectItemPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14007af70
