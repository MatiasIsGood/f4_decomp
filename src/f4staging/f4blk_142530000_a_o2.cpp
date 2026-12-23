// src/f4staging/f4blk_142530000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <new>
#include "BSTArray.h"

// @f4 0x14253a030
namespace f4m_14253a030 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_1424ef0d0(void* object);

// src: RTTI (IMovementDeltaStore, vtable slot 0 is its scalar deleting destructor)
class IMovementDeltaStore
{
public:
	virtual ~IMovementDeltaStore() { FUN_1424ef0d0(this); }

	void* FUN_14253a030(unsigned int flags);
};

void* IMovementDeltaStore::FUN_14253a030(unsigned int flags)
{
	this->IMovementDeltaStore::~IMovementDeltaStore();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14253a030

// @f4 0x14253a090
namespace f4m_14253a090 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_1424ef0d0(void* object);

// src: RTTI (IMovementQueryDeltas, vtable slot 0 is its scalar deleting destructor)
class IMovementQueryDeltas
{
public:
	virtual ~IMovementQueryDeltas() { FUN_1424ef0d0(this); }

	void* FUN_14253a090(unsigned int flags);
};

void* IMovementQueryDeltas::FUN_14253a090(unsigned int flags)
{
	this->IMovementQueryDeltas::~IMovementQueryDeltas();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14253a090

// @f4 0x14253a0f0
namespace f4m_14253a0f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1425392a0(void*, int);

void* FUN_14253a0f0(void* apArg1, int apArg2)
{
    FUN_1425392a0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14253a0f0

// @f4 0x14253a1b0
namespace f4m_14253a1b0 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class MovementArbiter;

class MovementPostUpdateArbiter;

template <class TDerived, class TBase> struct BSTDerivedCreator;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
MovementArbiter* FUN_142539210(void* memory);  // MovementPostUpdateArbiter's constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<MovementPostUpdateArbiter, MovementArbiter>'s vtable, shared by the factory classes built on it). Makes a new MovementPostUpdateArbiter on the
// engine heap for this creator.
MovementArbiter* Create(BSTDerivedCreator<MovementPostUpdateArbiter, MovementArbiter>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0xb0, 0, false);
    if (memory) {
        return FUN_142539210(memory);
    }
    return 0;
}
}   // namespace f4m_14253a1b0

// @f4 0x14253a200
#pragma push_macro("MovementArbiter_DESTRUCTOR_DECLARED")
namespace f4m_14253a200 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementArbiter_DESTRUCTOR_DECLARED
#define MovementArbiter_DESTRUCTOR_DECLARED
class MovementArbiter {
public:
    virtual ~MovementArbiter();
};
#endif

void FUN_14253a200(void*, MovementArbiter* product)
{
    delete product;
}
}   // namespace f4m_14253a200
#pragma pop_macro("MovementArbiter_DESTRUCTOR_DECLARED")

// @f4 0x14253a220
namespace f4m_14253a220 {
class Stream_14253a220
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void WriteUInt32(uint32_t value);
};

struct Pair_14253a220
{
    void FUN_14253a220(Stream_14253a220* stream);

    uint32_t first;
    uint32_t second;
};

void Pair_14253a220::FUN_14253a220(Stream_14253a220* stream)
{
    stream->WriteUInt32(first);
    stream->WriteUInt32(second);
}
}   // namespace f4m_14253a220

// @f4 0x14253a260
namespace f4m_14253a260 {
struct Stream_14253a260 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Write(void* value);
};

// Writes the object's first two 32-bit members to the stream, one after the other (its fifth virtual function).
void FUN_14253a260(uint32_t* object, Stream_14253a260* stream)
{
    stream->Write(object);
    stream->Write(object + 1);
}
}   // namespace f4m_14253a260

// @f4 0x14253a2b0
namespace f4m_14253a2b0 {
// The state of no movement.  src: modding community (Buffout 4 PDB)
class NullMovementState {
public:
    // BSTSingletonImplicit<NullMovementState>::QInstance  // src: modding community (Buffout 4 PDB)
    static NullMovementState* FUN_1424e7950();
};

// A reference count kept in the object.  src: modding community (Buffout 4 PDB)
class BSIntrusiveRefCounted {
public:
    BSIntrusiveRefCounted() : refCount(0) {}

    uint32_t refCount;
};

// Chooses the movement to use.  src: modding community (Buffout 4 PDB)
class MovementArbiter : public BSIntrusiveRefCounted {
public:
    MovementArbiter();
    virtual ~MovementArbiter();

    NullMovementState* state;  // src: reasoned
};

// Starts in the null movement state.  src: modding community (Buffout 4 PDB)
MovementArbiter::MovementArbiter() : state(NullMovementState::FUN_1424e7950())
{
}
}   // namespace f4m_14253a2b0

// @f4 0x14253a2f0
namespace f4m_14253a2f0 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_143033558[];
}

void FUN_14253a2f0(void* self)
{
    *(void**)self = DAT_143033558;
}
}   // namespace f4m_14253a2f0

// @f4 0x14253a310
namespace f4m_14253a310 {
class MovementArbiter;

void FUN_14253a310(MovementArbiter*)
{
}
}   // namespace f4m_14253a310

// @f4 0x14253a320
namespace f4m_14253a320 {
class MovementHandlerArbiter;

int FUN_14253a320(const MovementHandlerArbiter*)
{
    return 0;
}
}   // namespace f4m_14253a320

// @f4 0x14253a330
namespace f4m_14253a330 {
class MovementPostUpdateArbiter;

void FUN_14253a330(MovementPostUpdateArbiter*)
{
}
}   // namespace f4m_14253a330

// @f4 0x14253a340
namespace f4m_14253a340 {
class MovementPathManagerArbiter;

void FUN_14253a340(MovementPathManagerArbiter*)
{
}
}   // namespace f4m_14253a340

// @f4 0x14253a350
namespace f4m_14253a350 {
class MovementHandlerArbiter;

void FUN_14253a350(MovementHandlerArbiter*)
{
}
}   // namespace f4m_14253a350

// @f4 0x14253a360
namespace f4m_14253a360 {
class MovementHandlerArbiter;

void FUN_14253a360(MovementHandlerArbiter*)
{
}
}   // namespace f4m_14253a360

// @f4 0x14253a370
namespace f4m_14253a370 {
class MovementArbiter;

void FUN_14253a370(MovementArbiter*)
{
}
}   // namespace f4m_14253a370

// @f4 0x14253a380
namespace f4m_14253a380 {
class MovementArbiter;

void FUN_14253a380(MovementArbiter*)
{
}
}   // namespace f4m_14253a380

// @f4 0x14253a390
namespace f4m_14253a390 {
class MovementArbiter;

void FUN_14253a390(MovementArbiter*)
{
}
}   // namespace f4m_14253a390

// @f4 0x14253a3a0
namespace f4m_14253a3a0 {
class MovementPostUpdateArbiter;

bool FUN_14253a3a0(const MovementPostUpdateArbiter*)
{
    return false;
}
}   // namespace f4m_14253a3a0

// @f4 0x14253a3b0
namespace f4m_14253a3b0 {
class MovementPostUpdateArbiter;

bool FUN_14253a3b0(const MovementPostUpdateArbiter*)
{
    return false;
}
}   // namespace f4m_14253a3b0

// @f4 0x14253a3c0
namespace f4m_14253a3c0 {
class MovementPostUpdateArbiter;

void FUN_14253a3c0(MovementPostUpdateArbiter*)
{
}
}   // namespace f4m_14253a3c0

// @f4 0x14253a3d0
namespace f4m_14253a3d0 {
extern int32_t DAT_146594b54;
extern uint32_t DAT_146594c28;
extern uint8_t DAT_1438a92f0[];
extern char DAT_146594b48[];
extern void* DAT_146594b4c;
extern void* __restrict DAT_146594b58;
extern void* __restrict DAT_146594c20;
void* FUN_14253af40(void*, void*, void*) throw();
void* FUN_142936bcc(void (*)(), void*);
void FUN_142c032c0();

void FUN_14253a3d0(char apArg1, void* apArg2)
{
    if ((DAT_146594c28 & 0x1) == 0)
    {
        DAT_146594b4c = 0;
        DAT_146594b54 = 0;
        DAT_146594c28 = DAT_146594c28 | 1u;
        DAT_146594b58 = DAT_1438a92f0;
        DAT_146594c20 = 0;
        FUN_142936bcc(FUN_142c032c0, apArg2);
    }
    FUN_14253af40(DAT_146594b48, &apArg1, apArg2);
}
}   // namespace f4m_14253a3d0

// @f4 0x14253a440
namespace f4m_14253a440 {
extern int32_t DAT_146594b54;
extern uint32_t DAT_146594c28;
extern uint8_t DAT_1438a92f0[];
extern char DAT_146594b48[];
extern void* DAT_146594b4c;
extern void* __restrict DAT_146594b58;
extern void* __restrict DAT_146594c20;
void* FUN_14253ab80(void*, void*, void*) throw();
void* FUN_142936bcc(void (*)(), void*);
void FUN_142c032c0();

void FUN_14253a440(char apArg1, void* apArg2)
{
    if ((DAT_146594c28 & 0x1) == 0)
    {
        DAT_146594b4c = 0;
        DAT_146594b54 = 0;
        DAT_146594c28 = DAT_146594c28 | 1u;
        DAT_146594b58 = DAT_1438a92f0;
        DAT_146594c20 = 0;
        FUN_142936bcc(FUN_142c032c0, apArg2);
    }
    FUN_14253ab80(DAT_146594b48, &apArg1, apArg2);
}
}   // namespace f4m_14253a440

// @f4 0x14253a4b0
namespace f4m_14253a4b0 {
extern uint32_t DAT_146594c28;
extern uint64_t DAT_146594b4c;
extern uint32_t DAT_146594b54;
extern uint64_t DAT_146594c20;
extern void* DAT_146594b58;
extern uint8_t DAT_146594b40;
extern uint8_t DAT_1438a92f0;
extern uint8_t DAT_142c032c0;

void FUN_142936bcc(void* arg);

void* FUN_14253a4b0()
{
    if ((DAT_146594c28 & 1) == 0)
    {
        DAT_146594b4c = 0;
        DAT_146594b54 = 0;
        DAT_146594c20 = 0;
        DAT_146594c28 |= 1;
        DAT_146594b58 = &DAT_1438a92f0;
        FUN_142936bcc(&DAT_142c032c0);
    }
    return &DAT_146594b40;
}
}   // namespace f4m_14253a4b0

// @f4 0x14253a510
namespace f4m_14253a510 {
struct HashEntry
{
    uint8_t key;
    uint8_t unknown001[7];
    uint8_t unknown008;
    uint8_t unknown009[7];
    HashEntry* next;
};

struct HashTable
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    HashEntry* endEntry;
};

void FUN_141b41ed0(void* context, void* value);

bool FUN_14253a510(HashTable* table, HashEntry* entries, uint32_t hash, const uint8_t* key, void* context)
{
    HashEntry* found = NULL;
    if (entries != NULL)
    {
        uint32_t index = (table->capacity - 1) & hash;
        HashEntry* entry = &entries[index];
        if (entry != NULL && entry->next != NULL)
        {
            uint8_t wanted = *key;
            HashEntry* current = entry;
            do
            {
                if (current->key == wanted)
                {
                    found = current;
                    break;
                }
                current = current->next;
            } while (current != NULL && current != table->endEntry);
        }
    }

    bool matched = (found != NULL);
    if (matched)
        FUN_141b41ed0(context, &found->unknown008);
    return matched;
}
}   // namespace f4m_14253a510

// @f4 0x14253a580
namespace f4m_14253a580 {
extern "C" void FUN_141b41e60(void* self);

struct Cls_14253a580 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0xc8];
    void* unk_d8;
};

struct Elem_14253a580 {
    uint8_t unk00[8];
    void* unk08;
};

extern "C" void FUN_14253a580(Cls_14253a580* self, void (*callback)(void*, void*), uint8_t flag)
{
    void* rdi = self->unk_d8;
    if (rdi != nullptr) {
        uint32_t esi = self->unk04;
        if (esi != 0) {
            Elem_14253a580* rbx = reinterpret_cast<Elem_14253a580*>(reinterpret_cast<uint8_t*>(rdi) + 8);
            do {
                --esi;
                if (rbx->unk08 != nullptr) {
                    callback(rdi, rbx);
                    rbx->unk08 = nullptr;
                    FUN_141b41e60(rbx);
                }
                rdi = reinterpret_cast<uint8_t*>(rdi) + 0x18;
                rbx = reinterpret_cast<Elem_14253a580*>(reinterpret_cast<uint8_t*>(rbx) + 0x18);
            } while (esi != 0);
        }
        if (flag != 0) {
            self->unk04 = 0;
            self->unk_d8 = nullptr;
        }
    } else {
        self->unk04 = 0;
    }
    uint32_t eax = self->unk04;
    self->unk08 = eax;
    self->unk0c = eax;
}
}   // namespace f4m_14253a580

// @f4 0x14253a630
namespace f4m_14253a630 {
struct FixedStr_14253a630 { const void* pData; };
extern "C" {
void FUN_141b41d70(FixedStr_14253a630* dst, const FixedStr_14253a630* src);
void FUN_141b41ed0(FixedStr_14253a630* dst, const FixedStr_14253a630* src);
}
struct ScatterEntry_14253a630;
struct ScatterTable_14253a630;

extern "C" {
void FUN_14253aaa0(ScatterEntry_14253a630* dst, ScatterEntry_14253a630* next, const uint8_t* key, const FixedStr_14253a630* value);
}
extern ScatterEntry_14253a630* FUN_14253ac30(ScatterTable_14253a630* table, ScatterEntry_14253a630* entries);
extern void FUN_141b10740(uint32_t* outHash, const void* data, uint32_t len, uint32_t seed);

struct ScatterEntry_14253a630 {
    uint8_t key;
    FixedStr_14253a630 value;
    ScatterEntry_14253a630* next;

    __forceinline ScatterEntry_14253a630(ScatterEntry_14253a630* nextEntry, const uint8_t& newKey, const FixedStr_14253a630& newValue) {
        key = newKey; FUN_141b41d70(&value, &newValue); next = nextEntry;
    }
};

struct ScatterTable_14253a630 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_14253a630* sentinel;

    bool SetAt(ScatterEntry_14253a630* entries, uint32_t hash, const uint8_t* key, const FixedStr_14253a630* value);
};

// src: PC_PDB_2019 0x14253a630
bool ScatterTable_14253a630::SetAt(ScatterEntry_14253a630* entries, uint32_t hash, const uint8_t* key, const FixedStr_14253a630* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_14253a630* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_14253a630(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_14253a630* cur = entry;
            do {
                if (cur->key == *key) {
                    FUN_141b41ed0(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_14253a630* freeEntry = FUN_14253ac30(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10740(&existingHash, &entry->key, 1, 0);
                    ScatterEntry_14253a630* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        FUN_14253aaa0(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_14253a630), entry, sizeof(ScatterEntry_14253a630));
                        home->next = freeEntry;
                        FUN_14253aaa0(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14253a630

// @f4 0x14253a7a0
namespace f4m_14253a7a0 {
void FUN_141b10740(uint32_t* hash, const void* key, uint32_t length, uint32_t seed);

__forceinline uint32_t CalcHash(const void* key) {
    uint32_t hash;
    FUN_141b10740(&hash, key, 1, 0);
    return hash;
}

struct NameTable {
    bool FUN_14253a630(void* entries, uint32_t hash, const void* key, void* value, void* inserted);
    void FUN_14253ad20();
    void FUN_14253a7a0(const void* key, void* value, void* inserted);

    uint8_t unk00[0xd8];
    void* entries;
};

// Inserts key, growing the table until it fits.
void NameTable::FUN_14253a7a0(const void* key, void* value, void* inserted) {
    uint32_t hash = CalcHash(key);
    while (!FUN_14253a630(entries, hash, key, value, inserted)) {
        FUN_14253ad20();
    }
}
}   // namespace f4m_14253a7a0

// @f4 0x14253a950
namespace f4m_14253a950 {
class BSFixedString {
public:
    ~BSFixedString();
    const char* data;
};

struct Entry {
    void* key;           // 00
    BSFixedString name;  // 08
    void* value;         // 10
};

struct Table {
    uint32_t unk00;
    uint32_t count;      // 04
    uint32_t used;       // 08
    uint32_t unk0c;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unka0;
    void* unka8;
    void* unkb0;
    void* unkb8;
    void* unkc0;
    void* unkc8;
    void* unkd0;
    Entry* entries;      // d8
};

void FUN_14253ad00(Entry* entry, BSFixedString* name) throw();

void FUN_14253a950(Table* self)
{
    Entry* e = self->entries;
    if (e) {
        uint32_t n = self->count;
        if (n) {
            do {
                --n;
                if (e->value) {
                    FUN_14253ad00(e, &e->name);
                    e->value = 0;
                    e->name.~BSFixedString();
                }
                ++e;
            } while (n);
        }
        self->count = 0;
        self->used = 0;
        self->entries = 0;
        self->unk0c = 0;
    } else {
        self->count = 0;
        self->used = 0;
        self->unk0c = 0;
    }
}
}   // namespace f4m_14253a950

// @f4 0x14253aa40
namespace f4m_14253aa40 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (MovementArbiter, vtable slot 0 is its scalar deleting destructor)
class MovementArbiter
{
public:
	virtual ~MovementArbiter() {}

	void* FUN_14253aa40(unsigned int flags);
};

void* MovementArbiter::FUN_14253aa40(unsigned int flags)
{
	this->MovementArbiter::~MovementArbiter();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14253aa40

// @f4 0x14253ab20
namespace f4m_14253ab20 {
struct Entry_1424e7740 {
    uint8_t key;
    uint8_t unk01[0x0F];
    Entry_1424e7740* next;
};

struct Table_1424e7740 {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Entry_1424e7740* sentinel;
};

Entry_1424e7740* FUN_14253ab20(Table_1424e7740* self, Entry_1424e7740* items, uint32_t hash, const uint8_t& key) {
    Entry_1424e7740* found = nullptr;
    if (items) {
        Entry_1424e7740* e = &items[(self->capacity - 1) & hash];
        if (e && e->next != nullptr) {
            do {
                if (e->key == key) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != self->sentinel);
        }
    }
    return found;
}
}   // namespace f4m_14253ab20

// @f4 0x14253ab80
namespace f4m_14253ab80 {
struct InternedStringValue { const char* value; };
struct ByteStringMapEntry {
    uint8_t key;
    InternedStringValue value;
    ByteStringMapEntry* next;
};

struct ByteStringMap {
    uint32_t size;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ByteStringMapEntry* sentinel;
    ByteStringMapEntry inlineEntries[8];
    ByteStringMapEntry* entries;
    bool FindString(const uint8_t& key, InternedStringValue& output) const;
};

extern void FUN_141b10740(uint32_t* result, const void* bytes, uint32_t length, uint32_t seed);
extern InternedStringValue& FUN_141b41ed0(InternedStringValue* destination, const InternedStringValue* source);

// src: reasoned name; hashes a byte key and copies its interned string when present.
bool ByteStringMap::FindString(const uint8_t& key, InternedStringValue& output) const
{
    uint32_t hash;
    FUN_141b10740(&hash, &key, 1, 0);
    ByteStringMapEntry* result = 0;
    if (entries) {
        ByteStringMapEntry* entry = entries + ((capacity - 1) & hash);
        if (entry && entry->next) {
            do {
                if (entry->key == key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    bool found = result != 0;
    if (found)
        FUN_141b41ed0(&output, &result->value);
    return found;
}
}   // namespace f4m_14253ab80

// @f4 0x14253ac30
namespace f4m_14253ac30 {
// BSTScatterTableEntry<uchar, BSFixedString>: one slot of the hash table.
struct UcharBSFixedStringEntry {
    uint8_t key;
    void* value;
    UcharBSFixedStringEntry* next;
};

// BSTScatterTableKernel for keys uchar and values BSFixedString: the counts of a hash table.
struct UcharBSFixedStringEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UcharBSFixedStringEntry* FUN_14253ac30(UcharBSFixedStringEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UcharBSFixedStringEntry* UcharBSFixedStringEntryKernel::FUN_14253ac30(UcharBSFixedStringEntry* entries)
{
    UcharBSFixedStringEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_14253ac30

// @f4 0x14253ad00
namespace f4m_14253ad00 {
// Does nothing (an empty override or callback).
void FUN_14253ad00()
{
}
}   // namespace f4m_14253ad00

// @f4 0x14253ad10
namespace f4m_14253ad10 {
extern char DAT_1438a92f0;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_14253ad10() const;
};

const void* BGSProcedureRangeExecState::FUN_14253ad10() const
{
    return &DAT_1438a92f0;
}
}   // namespace f4m_14253ad10

// @f4 0x14253ad20
namespace f4m_14253ad20 {
void FUN_141b10740(uint32_t* result, void* argument, uint32_t a, uint32_t b);

struct Entry_14253ad20
{
    uint64_t key;
    uint64_t value;
    uint64_t used;
};

struct InlineEntries_14253ad20
{
    Entry_14253ad20 entries[8];
};

struct Header_14253ad20
{
    uint32_t pad0;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t limit;
    uint64_t pad10;
};

struct Table_14253ad20 : public Header_14253ad20, public InlineEntries_14253ad20
{
    Entry_14253ad20* data;
};

void FUN_14253ade0(Table_14253ad20* table, Entry_14253ad20* data, uint32_t hash, Entry_14253ad20* entry);

void FUN_14253ad20(Table_14253ad20* table)
{
    uint32_t oldCapacity = table->capacity;
    Entry_14253ad20* oldData = table->data;
    uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
    InlineEntries_14253ad20* storage = table;
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->data = storage->entries;
    table->limit = newCapacity;
    if (storage && newCapacity)
    {
        Entry_14253ad20* entry = storage->entries;
        uint32_t remainingNew = newCapacity;
        do
        {
            entry->used = 0;
            ++entry;
        } while (--remainingNew);
    }
    if (oldData && oldCapacity)
    {
        int32_t remaining = oldCapacity;
        do
        {
            --remaining;
            if (oldData->used)
            {
                uint32_t hash;
                FUN_141b10740(&hash, oldData, 1, 0);
                FUN_14253ade0(table, table->data, hash, oldData);
            }
            ++oldData;
        } while (remaining);
    }
}
}   // namespace f4m_14253ad20

// @f4 0x14253ade0
namespace f4m_14253ade0 {
struct ScatterEntry_14253ade0 {
    uint8_t payload[0x10];
    ScatterEntry_14253ade0* next;
};

struct ScatterTable_14253ade0;
extern ScatterEntry_14253ade0* FUN_14253ac30(ScatterTable_14253ade0* table, ScatterEntry_14253ade0* entries);
extern void FUN_141b10740(uint32_t* outHash, const void* key, uint32_t keySize, uint32_t seed);

struct ScatterTable_14253ade0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_14253ade0* sentinel;

    // src: reasoned name (insert pre-packed scatter table entry without growing)
    bool InsertEntry(ScatterEntry_14253ade0* entries, uint32_t hash, const ScatterEntry_14253ade0* entry);
};

bool ScatterTable_14253ade0::InsertEntry(ScatterEntry_14253ade0* entries, uint32_t hash, const ScatterEntry_14253ade0* entry) {
    bool result = false;
    if (entries) {
        ScatterEntry_14253ade0* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(ScatterEntry_14253ade0), entry, sizeof(ScatterEntry_14253ade0));
            bucket->next = sentinel;
            --freeCount;
        } else {
            ScatterEntry_14253ade0* freeSlot = FUN_14253ac30(this, entries);
            uint32_t existingHash;
            FUN_141b10740(&existingHash, bucket, 0x1, 0);
            ScatterEntry_14253ade0* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(ScatterEntry_14253ade0), entry, sizeof(ScatterEntry_14253ade0));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(ScatterEntry_14253ade0), bucket, sizeof(ScatterEntry_14253ade0));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(ScatterEntry_14253ade0), entry, sizeof(ScatterEntry_14253ade0));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace f4m_14253ade0

// @f4 0x14253af40
namespace f4m_14253af40 {
void FUN_141b10740(uint32_t* result, const void* argument, uint32_t a, uint32_t b);

struct Entry_14253af40
{
    uint64_t key;
    uint64_t value;
    uint64_t used;
};

struct Table_14253af40
{
    uint32_t pad0;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t limit;
    uint64_t pad10;
    Entry_14253af40 entries[8];
    Entry_14253af40* data;          // 0xd8
};

bool FUN_14253a630(Table_14253af40* table, Entry_14253af40* data, uint32_t hash, const uint8_t* key,
                   const uint64_t* value, bool* found);
void FUN_14253ad20(Table_14253af40* table);

// Inserts (key, value), growing the table until the insert succeeds.
void FUN_14253af40(Table_14253af40* table, const uint8_t* key, const uint64_t* value)
{
    uint32_t hashValue;
    FUN_141b10740(&hashValue, key, 1, 0);
    uint32_t hash = hashValue;
    bool found;
    while (!FUN_14253a630(table, table->data, hash, key, value, &found))
        FUN_14253ad20(table);
}
}   // namespace f4m_14253af40

// @f4 0x14253afe0
namespace f4m_14253afe0 {
class MovementArbiter;
class MovementPlannerArbiter;
struct MovementPlannerManager;

extern const void* DAT_143033648[];
extern const void* DAT_1430336e8[];

MovementArbiter* FUN_14253a2b0(MovementPlannerArbiter* self);
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);
MovementPlannerManager* FUN_14253ed80();

struct ArbitrationState
{
    uint32_t count;
    bool enabled;

    void Init()
    {
        count = 0;
        enabled = true;
    }
};

struct PlannerArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void Construct()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }
};

// MovementArbiter base at +0x00, IMovementPlannerSetArbitration interface at +0x18.
class MovementPlannerArbiter
{
public:
    const void* const* vtable;
    uint32_t unk08;
    void* unk10;
    const void* const* arbitrationVtable;
    ArbitrationState state;
    uint32_t unk28;
    PlannerArray planners;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    MovementPlannerManager* manager;

    MovementPlannerArbiter* FUN_14253afe0();
};

// Constructor: builds the MovementArbiter base, installs both vtables, clears the
// state and the planner array, and caches the planner manager singleton.
MovementPlannerArbiter* MovementPlannerArbiter::FUN_14253afe0()
{
    FUN_14253a2b0(this);
    vtable = DAT_143033648;
    arbitrationVtable = DAT_1430336e8;
    state.Init();
    unk28 = 0;
    planners.Construct();
    unk48 = 0;
    unk50 = 0;
    unk58 = 0;
    unk60 = 0;
    manager = FUN_14253ed80();
    return this;
}
}   // namespace f4m_14253afe0
