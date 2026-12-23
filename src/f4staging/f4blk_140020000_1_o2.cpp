// src/f4staging/f4blk_140020000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>

// @f4 0x140021080
namespace f4m_140021080 {
// src: PC_PDB_2019 0x140021080

extern "C" char DAT_1438cc980[];        // cbuffer
extern unsigned int DAT_1438cce00;      // uiinitFence

struct NiAVObject
{
    void** vtbl;
    volatile long m_uiRefCount;
};

template <class T>
struct NiPointer
{
    T* m_pObject;
};

struct NiPointerArrayCookie
{
    int count;
    uint32_t alignment;
};

class MemoryManager
{
protected:
    static void UpdateInitState(char* buf, unsigned int* fence);

public:
    void Deallocate(void* p, bool b);

    static void FreeBlock(void* block)
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)DAT_1438cc980)->Deallocate(block, false);
    }
};

static inline void Release(NiAVObject* o)
{
    if (o)
    {
        long r = _InterlockedDecrement(&o->m_uiRefCount);
        if (!r)
        {
            void** vt = o->vtbl;
            ((void (*)(NiAVObject*))vt[1])(o);
        }
    }
}

void* DestroyNiAVObjectPointers(NiPointer<NiAVObject>* self, unsigned int flags)
{
    if (flags & 2)
    {
        NiPointerArrayCookie* header = reinterpret_cast<NiPointerArrayCookie*>(self) - 1;
        int count = header->count;
        NiPointer<NiAVObject>* p = self + count;
        while (--count >= 0)
            Release((--p)->m_pObject);
        if (flags & 1)
            MemoryManager::FreeBlock(header);
        return header;
    }
    Release(self->m_pObject);
    if (flags & 1)
        MemoryManager::FreeBlock(self);
    return self;
}
}   // namespace f4m_140021080

// @f4 0x140021180
#pragma push_macro("IBST_CREATOR_DECLARED")
namespace f4m_140021180 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

class IProcedure;
#ifndef IBST_CREATOR_DECLARED
#define IBST_CREATOR_DECLARED
template<class Product>
class IBSTCreator {
public:
    virtual ~IBSTCreator() {}
};
#endif

IBSTCreator<IProcedure>* FUN_140021180(IBSTCreator<IProcedure>* object, unsigned int flags)
{
    object->IBSTCreator<IProcedure>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140021180
#pragma pop_macro("IBST_CREATOR_DECLARED")

// @f4 0x1400211d0
#pragma push_macro("IBST_CREATOR_DECLARED")
namespace f4m_1400211d0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

class IProcedure;
#ifndef IBST_CREATOR_DECLARED
#define IBST_CREATOR_DECLARED
template<class Product>
class IBSTCreator {
public:
    virtual ~IBSTCreator() {}
};
#endif

IBSTCreator<IProcedure>* FUN_1400211d0(IBSTCreator<IProcedure>* object, unsigned int flags)
{
    object->IBSTCreator<IProcedure>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400211d0
#pragma pop_macro("IBST_CREATOR_DECLARED")

// @f4 0x140021220
#pragma push_macro("IPackageDataTypeCheck_DESTRUCTOR_DECLARED")
namespace f4m_140021220 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef IPackageDataTypeCheck_DESTRUCTOR_DECLARED
#define IPackageDataTypeCheck_DESTRUCTOR_DECLARED
class IPackageDataTypeCheck {
public:
    virtual ~IPackageDataTypeCheck() {}
};
#endif

IPackageDataTypeCheck* FUN_140021220(IPackageDataTypeCheck* object, unsigned int flags)
{
    object->IPackageDataTypeCheck::~IPackageDataTypeCheck();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140021220
#pragma pop_macro("IPackageDataTypeCheck_DESTRUCTOR_DECLARED")

// @f4 0x140021270
namespace f4m_140021270 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140010cf0(void* object);

void* FUN_140021270(void* object, unsigned int flags)
{
    FUN_140010cf0(object);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140021270

// @f4 0x1400212d0
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace f4m_1400212d0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState() {}
};
#endif

IProcedureTreeExecState* FUN_1400212d0(IProcedureTreeExecState* object, unsigned int flags)
{
    object->IProcedureTreeExecState::~IProcedureTreeExecState();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400212d0
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x140021320
namespace f4m_140021320 {
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern void FUN_141b0f450(BSSpinLock*, int*);
extern void FUN_141b0f2e0(BSSpinLock*, void*, int);
extern void FUN_140025760(void*, int, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls140021320 {
public:
    void* vtbl;             // +0x00 (unused here; shape-compatible)

    Cls140021320* FUN_140021320(int flags);
};

Cls140021320* Cls140021320::FUN_140021320(int flags)
{
    FUN_140025760(this, 0, 0);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_140021320

// @f4 0x140021380
namespace f4m_140021380 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c496c8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_140021380(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c496c8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140021380

// @f4 0x1400213d0
#pragma push_macro("IBST_CREATOR_DECLARED")
namespace f4m_1400213d0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

class IProcedure;
#ifndef IBST_CREATOR_DECLARED
#define IBST_CREATOR_DECLARED
template<class Product>
class IBSTCreator {
public:
    virtual ~IBSTCreator() {}
};
#endif

IBSTCreator<IProcedure>* FUN_1400213d0(IBSTCreator<IProcedure>* object, unsigned int flags)
{
    object->IBSTCreator<IProcedure>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400213d0
#pragma pop_macro("IBST_CREATOR_DECLARED")

// @f4 0x140021420
namespace f4m_140021420 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c4ac78;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_140021420(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c4ac78;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140021420

// @f4 0x140021470
namespace f4m_140021470 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b0f2e0(void* block, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>, RangeFollowerInfo*>: one slot of the hash table.
struct BSPointerHandleActorBSUntypedPointerHandle215RangeFollowerInfoEntry {
    uint32_t key;
    void* value;
    BSPointerHandleActorBSUntypedPointerHandle215RangeFollowerInfoEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    BSPointerHandleActorBSUntypedPointerHandle215RangeFollowerInfoEntry* FUN_140021470(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
BSPointerHandleActorBSUntypedPointerHandle215RangeFollowerInfoEntry* BSPointerHandleActorBSUntypedPointerHandle215RangeFollowerInfoEntry::FUN_140021470(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().FUN_141b0f2e0(this, false);
    }
    return this;
}
}   // namespace f4m_140021470

// @f4 0x1400214c0
namespace f4m_1400214c0 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b0f2e0(void* block, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>, RangeLeaderInfo*>: one slot of the hash table.
struct BSPointerHandleActorBSUntypedPointerHandle215RangeLeaderInfoEntry {
    uint32_t key;
    void* value;
    BSPointerHandleActorBSUntypedPointerHandle215RangeLeaderInfoEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    BSPointerHandleActorBSUntypedPointerHandle215RangeLeaderInfoEntry* FUN_1400214c0(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
BSPointerHandleActorBSUntypedPointerHandle215RangeLeaderInfoEntry* BSPointerHandleActorBSUntypedPointerHandle215RangeLeaderInfoEntry::FUN_1400214c0(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().FUN_141b0f2e0(this, false);
    }
    return this;
}
}   // namespace f4m_1400214c0

// @f4 0x140021510
namespace f4m_140021510 {
// Destroys a holder of one counted reference (releasing it) and, when bit 0 of the flags is set, frees the holder to
// the game heap; returns the holder.

class CountedObject
{
public:
	virtual void* DeleteThis(uint32_t a_flags);  // slot 0: deleting destructor

	long refCount;  // 08
};

struct MemoryManager
{
	void FUN_141b0f450(int32_t* a_state);
	void FUN_141b0f2e0(void* a_memory, bool a_aligned);
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

struct RefHolder
{
	RefHolder* FUN_140021510(uint32_t a_flags);

	CountedObject* object;  // 00
};

RefHolder* RefHolder::FUN_140021510(uint32_t a_flags)
{
	CountedObject* held = object;
	if (held && _InterlockedDecrement(&held->refCount) == 0)
		held->DeleteThis(1);
	if (a_flags & 1) {
		if (DAT_1438cce00 != 2)
			DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);
		DAT_1438cc980.FUN_141b0f2e0(this, false);
	}
	return this;
}
}   // namespace f4m_140021510

// @f4 0x140021580
namespace f4m_140021580 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c4a6a8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_140021580(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c4a6a8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140021580

// @f4 0x1400215d0
namespace f4m_1400215d0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_1400200d0(void* object);

void* FUN_1400215d0(void* object, unsigned int flags)
{
    FUN_1400200d0(object);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400215d0

// @f4 0x140021630
namespace f4m_140021630 {
extern "C" {
void FUN_14001fd70(void* self);
void FUN_141b0f450(void* a, void* b);
void FUN_141b0f2e0(void* a, void* b, int c);
}

extern int DAT_1438cce00;
extern char DAT_1438cc980[];

class Setting { public: virtual void f(); };
template<class T> class SettingCollection { public: virtual void f(); };
template<class T> class SettingCollectionMap { public: virtual void f(); };

void* FUN_140021630(void* self, int flag)
{
    ((SettingCollectionMap<Setting>*)self)->SettingCollectionMap<Setting>::SettingCollectionMap();
    FUN_14001fd70((char*)self + 0x120);
    ((SettingCollection<Setting>*)self)->SettingCollection<Setting>::SettingCollection();
    if (flag & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_140021630

// @f4 0x1400216b0
namespace f4m_1400216b0 {
extern "C" {
void FUN_1400240b0(void* self);
void FUN_141c91ef0(void* self);
void FUN_141b0f450(void* a, void* b);
void FUN_141b0f2e0(void* a, void* b, int c);
}

extern int DAT_1438cce00;
extern char DAT_1438cc980[];

class GameSettingCollection { public: virtual void f(); };
template<class T> class SettingT { public: virtual void f(); virtual void g(); virtual void h(); };

struct VT { void* pad[2]; void (*fn)(void*, void*); };
struct Global { VT* vtable; };
extern Global* DAT_1458e1030;

void* FUN_1400216b0(void* self, int flag)
{
    ((SettingT<GameSettingCollection>*)self)->SettingT::SettingT();
    FUN_1400240b0(self);
    Global* g = DAT_1458e1030;
    g->vtable->fn(g, self);
    FUN_141c91ef0(self);
    if (flag & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_1400216b0

// @f4 0x140021730
namespace f4m_140021730 {
extern "C" {
void FUN_140024120(void* self);
void FUN_141c91ef0(void* self);
void FUN_141b0f450(void* a, void* b);
void FUN_141b0f2e0(void* a, void* b, int c);
}

extern int DAT_1438cce00;
extern char DAT_1438cc980[];

class INISettingCollection { public: virtual void f(); };
template<class T> class SettingT { public: virtual void f(); virtual void g(); virtual void h(); };

struct VT { void* pad[2]; void (*fn)(void*, void*); };
struct Global { VT* vtable; };
extern Global* DAT_145edb528;

void* FUN_140021730(void* self, int flag)
{
    ((SettingT<INISettingCollection>*)self)->SettingT::SettingT();
    FUN_140024120(self);
    Global* g = DAT_145edb528;
    g->vtable->fn(g, self);
    FUN_141c91ef0(self);
    if (flag & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_140021730

// @f4 0x1400217b0
namespace f4m_1400217b0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_140010cf0(void* object);

// src: RTTI (BGSProcedureRange, vtable slot 0 is its scalar deleting destructor)
class BGSProcedureRange
{
public:
	virtual ~BGSProcedureRange() { FUN_140010cf0(this); }

	void* FUN_1400217b0(unsigned int flags);
};

void* BGSProcedureRange::FUN_1400217b0(unsigned int flags)
{
	this->BGSProcedureRange::~BGSProcedureRange();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1400217b0

// @f4 0x140021810
namespace f4m_140021810 {
class BGSProcedureRangeExecState {
public:
    void* FUN_140021810(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140017e00(void* object);

void* BGSProcedureRangeExecState::FUN_140021810(unsigned int flags)
{
    FUN_140017e00(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140021810

// @f4 0x140021870
namespace f4m_140021870 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_141b41e60(void* object);

void* FUN_140021870(void* object, unsigned int flags)
{
    FUN_141b41e60(object);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140021870

// @f4 0x1400218d0
namespace f4m_1400218d0 {
extern "C" {
void FUN_14001fd70(void* self);
void FUN_141b0f450(void* a, void* b);
void FUN_141b0f2e0(void* a, void* b, int c);
}

extern int DAT_1438cce00;
extern char DAT_1438cc980[];

class Setting { public: virtual void f(); };
template<class T> class SettingCollection { public: virtual void f(); };
template<class T> class SettingCollectionMap { public: virtual void f(); };

void* FUN_1400218d0(void* self, int flag)
{
    ((SettingCollectionMap<Setting>*)self)->SettingCollectionMap<Setting>::SettingCollectionMap();
    FUN_14001fd70((char*)self + 0x120);
    ((SettingCollection<Setting>*)self)->SettingCollection<Setting>::SettingCollection();
    if (flag & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_1400218d0

// @f4 0x140021950
#pragma push_macro("IMovementParameters_DESTRUCTOR_DECLARED")
namespace f4m_140021950 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef IMovementParameters_DESTRUCTOR_DECLARED
#define IMovementParameters_DESTRUCTOR_DECLARED
class IMovementParameters {
public:
    virtual ~IMovementParameters() {}
};
#endif

IMovementParameters* FUN_140021950(IMovementParameters* object, unsigned int flags)
{
    object->IMovementParameters::~IMovementParameters();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140021950
#pragma pop_macro("IMovementParameters_DESTRUCTOR_DECLARED")

// @f4 0x1400219a0
namespace f4m_1400219a0 {
class INISettingCollection {
public:
    void* FUN_1400219a0(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_1400200d0(void* object);

void* INISettingCollection::FUN_1400219a0(unsigned int flags)
{
    FUN_1400200d0(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1400219a0

// @f4 0x140021a00
#pragma push_macro("IMovementParameters_DESTRUCTOR_DECLARED")
namespace f4m_140021a00 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef IMovementParameters_DESTRUCTOR_DECLARED
#define IMovementParameters_DESTRUCTOR_DECLARED
class IMovementParameters {
public:
    virtual ~IMovementParameters() {}
};
#endif

IMovementParameters* FUN_140021a00(IMovementParameters* object, unsigned int flags)
{
    object->IMovementParameters::~IMovementParameters();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140021a00
#pragma pop_macro("IMovementParameters_DESTRUCTOR_DECLARED")

// @f4 0x140021a50
namespace f4m_140021a50 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

// Stand-ins for destructors that have no shared declaration yet.
class BSTArrayHeapAllocator_FUN_141b11250 : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_FUN_141b11250() throw();
};

struct BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

template <class T>
class BSTArray_140021a50 : public BSTArrayHeapAllocator_FUN_141b11250, public BSTArrayBase_FUN_141b10fc0
{
public:
    ~BSTArray_140021a50() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

class Holder_140021a50
{
public:
    void* FUN_140021a50(uint32_t flags);

    static void operator delete(void* memory) throw()
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, false);
    }

    void* unknown00;                    // 0x00
    BSTArray_140021a50<void*> items;    // 0x08
};

void* Holder_140021a50::FUN_140021a50(uint32_t flags)
{
    this->Holder_140021a50::~Holder_140021a50();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_140021a50

// @f4 0x140021ae0
namespace f4m_140021ae0 {
class Setting {
public:
    void* FUN_140021ae0(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_141c91ef0(void* object);

void* Setting::FUN_140021ae0(unsigned int flags)
{
    FUN_141c91ef0(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140021ae0

// @f4 0x140021b40
namespace f4m_140021b40 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

Object* FUN_140021b40(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return apArg1;
}
}   // namespace f4m_140021b40

// @f4 0x140021b50
namespace f4m_140021b50 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_142c4a7c0[];
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * FUN_140021b50(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(DAT_142c4a7c0);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x90));
  }
  return argument1;
}
}   // namespace f4m_140021b50

// @f4 0x140021b90
namespace f4m_140021b90 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_142c4a7c0[];
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * FUN_140021b90(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(DAT_142c4a7c0);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x20));
  }
  return argument1;
}
}   // namespace f4m_140021b90

// @f4 0x140021bd0
namespace f4m_140021bd0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140021bd0(void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140021bd0

// @f4 0x140021c40
namespace f4m_140021c40 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140021c40(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140021c40

// @f4 0x140021ca0
namespace f4m_140021ca0 {
struct Outer {
    uint64_t* data;
    uint32_t count;
    uint32_t f12;
    BSTArrayBase array;
};

struct Item {
    uint32_t a, b, c, d, e;
    uint16_t f;
    uint16_t pad;
    uint32_t g;
};

uint32_t FUN_140021ca0(Outer* self, Item* src)
{
    uint32_t count = self->count;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> f((BSTArrayHeapAllocator*)self);
    uint32_t idx = self->array.AddUninitialized(f, count, 0x1c);
    if (idx != 0xFFFFFFFFu) {
        Item* slot = &((Item*)self->data)[idx];
        if (slot) {
            slot->a = src->a;
            slot->b = src->b;
            slot->c = src->c;
            slot->d = src->d;
            slot->e = src->e;
            slot->f = src->f;
            slot->g = src->g;
        }
    }
    return idx;
}
}   // namespace f4m_140021ca0

// @f4 0x140021d30
namespace f4m_140021d30 {
struct UInt32Array
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t PushBack(const uint32_t& item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(uint32_t));
		if (index != 0xFFFFFFFF)
			new (&static_cast<uint32_t*>(allocator.data)[index]) uint32_t(item);
		return index;
	}
};

// Appends one value to the array, growing it through the heap allocator when needed; returns the new index.
uint32_t FUN_140021d30(UInt32Array* array, const uint32_t* value)
{
	return array->PushBack(*value);
}
}   // namespace f4m_140021d30
