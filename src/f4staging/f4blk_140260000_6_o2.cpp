// src/f4staging/f4blk_140260000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <string.h>
#include <new>

// @f4 0x1402660a0
namespace f4m_1402660a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140265cb0(void*, int);
void FUN_141b0f2e0(void*, void*, unsigned char);
void FUN_141b0f450(void*, void*);

void* FUN_1402660a0(void* apArg1, int apArg2)
{
    FUN_140265cb0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_1402660a0

// @f4 0x140266110
namespace f4m_140266110 {
class NiObject;
class NiRTTI;

extern "C" NiRTTI DAT_1458e1168;

// src: RTTI and class-name string, NVFlex::DebrisNode::GetRTTI, slot 2.
extern "C" const NiRTTI* FUN_140266110(const NiObject*)
{
    return &DAT_1458e1168;
}
}   // namespace f4m_140266110

// @f4 0x140266120
namespace f4m_140266120 {
extern void* DAT_1458e1160;

void* FUN_140266120()
{
    return DAT_1458e1160;
}
}   // namespace f4m_140266120

// @f4 0x140266130
namespace f4m_140266130 {
// A global singleton pointer.
extern void* DAT_1458e1160;

// Returns the singleton stored at DAT_1458e1160.
void* FUN_140266130()
{
    return DAT_1458e1160;
}
}   // namespace f4m_140266130

// @f4 0x140266140
namespace f4m_140266140 {
// FUN_140266140: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class Inner_140266140 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object_140266140 {
    uint64_t unk00;  // 00

    void FUN_140266140(Inner_140266140* a_object);
};

void Object_140266140::FUN_140266140(Inner_140266140* a_object)
{
    if (a_object && _InterlockedDecrement(&a_object->refCount) == 0) {
        a_object->Unk01();
    }
}
}   // namespace f4m_140266140

// @f4 0x140266160
namespace f4m_140266160 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_140266160(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_140266160

// @f4 0x140266180
namespace f4m_140266180 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_140266180(void **item);
};

bool HolderStub::FUN_140266180(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_140266180

// @f4 0x1402661c0
namespace f4m_1402661c0 {
// NiRefObject vtable.  src: RTTI (??_7NiRefObject@@6B@)
extern "C" char DAT_142c4cc38[];

// DebrisRenderer vtable.  src: RTTI (??_7DebrisRenderer@NVFlex@@6B@)
extern "C" char DAT_142c678f0[];

// The renderer's data table.  src: reasoned name
extern "C" char DAT_1436de2b8[];

// The global live-object counter.  src: reasoned name
extern "C" volatile long DAT_145c08e70;

#pragma pack(push, 4)
// The debris renderer.  src: RTTI (DebrisRenderer@NVFlex)
struct DebrisRenderer {
    void* m_pVTable;        // +0x00
    uint32_t m_uField08;    // +0x08
    uint8_t m_pad00c[0x10];
    uint64_t m_uField1c;    // +0x1c
    uint32_t m_uField24;    // +0x24
    void* m_pField28;       // +0x28
    uint8_t m_pad030[8];
    uint64_t m_uField38;    // +0x38
    void* m_pField40;       // +0x40
};
#pragma pack(pop)

// Constructs the debris renderer.  src: RTTI (DebrisRenderer@NVFlex)
DebrisRenderer* FUN_1402661c0(DebrisRenderer* self, void* pArg)
{
    void** pVTable = &self->m_pVTable;
    *pVTable = DAT_142c4cc38;
    self->m_uField08 = 0;
    _InterlockedIncrement(&DAT_145c08e70);

    *pVTable = DAT_142c678f0;
    self->m_uField1c = 0;

    void** pField28 = &self->m_pField28;
    *pField28 = DAT_1436de2b8;

    self->m_uField24 = 0;
    self->m_uField38 = 0;
    self->m_pField40 = pArg;
    return self;
}
}   // namespace f4m_1402661c0

// @f4 0x140266210
namespace f4m_140266210 {
struct vc0 {
    virtual void s0();
    virtual void s1();
};

extern unsigned char g_142c4cc38[];
extern unsigned char g_142c678f0[];
extern unsigned char g_1436de2a8[];
extern unsigned char g_1438cc980[];
extern unsigned char g_1438cce00[];
extern unsigned char g_1458d0aa8[];
extern unsigned char g_145ac64f0[];
extern unsigned char g_145c08e70[];
void FUN_140267230(__int64);
void FUN_140d58ae0(__int64, __int64);
void FUN_141b0f2e0(__int64, __int64, int);
void FUN_141b0f450(__int64, __int64);
void FUN_1427af590(__int64, __int64);

__int64 FUN_140266210(__int64 a0)
{
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    unsigned int v1009;
    __int64 v1010;
    __int64 v1011;
    __int64 v1012;
    __int64 v1026;
    __int64 v1027;
    __int64 v1041;
    __int64 v1056;
    __int64 v1058;
    __int64 v1059;
    __int64 v1073;
    unsigned int v1074;
    __int64 v1075;
    __int64 v1091;
    __int64 v1105;
    __int64 t11;
    int t13;
    __int64 t24;
    v1005 = (__int64)((__int64)g_142c678f0);
    v1006 = (__int64)((__int64)(a0));
    *(__int64*)((char*)((__int64)(a0))) = (__int64)(v1005);
    if ((unsigned char)(*(unsigned char*)g_1436de2a8) == (unsigned char)0) {
        v1007 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 56));
        v1008 = (unsigned int)((unsigned int)0);
        if (v1007 != (__int64)0) {
            v1009 = (unsigned int)(*(int*)((char*)((__int64)(a0)) + 28));
            if (v1009 != (unsigned int)0) {
                v1010 = (__int64)(v1007 + (__int64)8);
                do {
                    v1009 = (unsigned int)(v1009 - (unsigned int)1);
                    if ((__int64)*(__int64*)((char*)(v1010) + 8) != v1008) {
                        v1011 = (__int64)((__int64)(*(__int64*)g_1458d0aa8));
                        if (v1011 != (__int64)0) {
                            v1012 = (__int64)(*(__int64*)((char*)(v1010)));
                            FUN_1427af590((__int64)(v1011), (__int64)(v1012));
                        }
                        v1026 = (__int64)(*(__int64*)((char*)(v1010)));
                        v1027 = (__int64)((__int64)(*(__int64*)g_145ac64f0));
                        FUN_140d58ae0((__int64)(v1027), (__int64)(v1026));
                        v1041 = (__int64)(*(__int64*)((char*)(v1010)));
                        *(__int64*)((char*)(v1010) + 8) = (__int64)(v1008);
                        if (v1041 != (__int64)0) {
                            t11 = (__int64)((__int64)&*(int*)((char*)(v1041) + 8));
                            t13 = (int)_InterlockedDecrement((long*)(t11));
                            if (t13 == (int)0) {
                                (*(__int64*)((char*)(v1041)));
                                ((vc0*)(v1041))->s1();
                            }
                        }
                    }
                    v1010 = (__int64)(v1010 + (__int64)24);
                } while (v1009 != (unsigned int)0);
            }
            v1056 = (__int64)(*(__int64*)((char*)(v1006) + 56));
            if ((int)(*(int*)g_1438cce00) != (int)2) {
                v1058 = (__int64)((__int64)g_1438cce00);
                v1059 = (__int64)((__int64)g_1438cc980);
                FUN_141b0f450((__int64)(v1059), (__int64)(v1058));
            }
            v1073 = (__int64)((__int64)g_1438cc980);
            v1074 = (unsigned int)((unsigned int)0);
            v1075 = (__int64)(v1056);
            FUN_141b0f2e0((__int64)(v1073), (__int64)(v1075), (int)((int)(v1074)));
            *(int*)((char*)(v1006) + 28) = (int)((unsigned int)(v1008));
            *(__int64*)((char*)(v1006) + 56) = (__int64)(v1008);
        } else {
            *(int*)((char*)((__int64)(a0)) + 28) = (int)((unsigned int)(v1008));
        }
        *(int*)((char*)(v1006) + 32) = (int)0;
        *(int*)((char*)(v1006) + 36) = (int)0;
    }
    v1091 = (__int64)(v1006 + (__int64)24);
    FUN_140267230((__int64)(v1091));
    v1105 = (__int64)((__int64)g_142c4cc38);
    *(__int64*)((char*)(v1006)) = (__int64)(v1105);
    t24 = (__int64)((__int64)g_145c08e70);
    _InterlockedDecrement((long*)(t24));
    return (__int64)(v1105);
}
}   // namespace f4m_140266210

// @f4 0x140266330
namespace f4m_140266330 {
// Does nothing (an empty override or callback).
void FUN_140266330()
{
}
}   // namespace f4m_140266330

// @f4 0x140266760
namespace f4m_140266760 {
struct RuntimeType
{
    const char* name;
    const RuntimeType* parent;
};

struct SceneObject
{
    virtual void Destroy();
    virtual void Delete();
    virtual const RuntimeType* GetType() const;
};

struct ObjectEvent
{
    void* source;
    void* target;
    void* eventData;
    uint64_t eventId;
    uint64_t eventFlags;
    SceneObject* object;
};

extern const RuntimeType DAT_1458e1168;
void FUN_140265d90(SceneObject* object, ObjectEvent* event);

void FUN_140266760(void*, ObjectEvent* event)
{
    SceneObject* object = event->object;
    if (object)
    {
        for (const RuntimeType* type = object->GetType(); type; type = type->parent)
        {
            if (type == &DAT_1458e1168)
            {
                FUN_140265d90(object, event);
                break;
            }
        }
    }
}
}   // namespace f4m_140266760

// @f4 0x1402667d0
namespace f4m_1402667d0 {
// Does nothing (an empty override or callback).
void FUN_1402667d0()
{
}
}   // namespace f4m_1402667d0

// @f4 0x1402667e0
namespace f4m_1402667e0 {
struct Arg2;

struct Arg2
{
	unsigned __int64 u0;
};

extern unsigned __int64 DAT_1458d0aa8;
extern unsigned __int64 DAT_145ac64f0;
void FUN_1427af590(unsigned __int64, unsigned __int64);
void FUN_140d58ae0(unsigned __int64, unsigned __int64);

void FUN_1402667e0(void*, void*, Arg2* apArg2)
{
	unsigned __int64 v0 = DAT_1458d0aa8;
	if (v0)
	{
	FUN_1427af590(v0, apArg2->u0);
	}
	FUN_140d58ae0(DAT_145ac64f0, apArg2->u0);
}
}   // namespace f4m_1402667e0

// @f4 0x140266820
namespace f4m_140266820 {
struct Arg1;

struct Arg1
{
	unsigned __int64 u0;
};

extern unsigned __int64 DAT_1458d0aa8;
extern unsigned __int64 DAT_145ac64f0;
void FUN_1427af590(unsigned __int64, unsigned __int64);
void FUN_140d58ae0(unsigned __int64, unsigned __int64);

void FUN_140266820(void*, Arg1* apArg1)
{
	unsigned __int64 v0 = DAT_1458d0aa8;
	if (v0)
	{
	FUN_1427af590(v0, apArg1->u0);
	}
	FUN_140d58ae0(DAT_145ac64f0, apArg1->u0);
}
}   // namespace f4m_140266820

// @f4 0x140266880
namespace f4m_140266880 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140266880(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140266880

// @f4 0x140266900
namespace f4m_140266900 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140266900(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140266900

// @f4 0x140266990
namespace f4m_140266990 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140266990(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140266990

// @f4 0x1402669e0
namespace f4m_1402669e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1402669e0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1402669e0

// @f4 0x140266a60
namespace f4m_140266a60 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_140266a60(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140266a60

// @f4 0x140266a80
namespace f4m_140266a80 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140266a80(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140266a80

// @f4 0x140266af0
namespace f4m_140266af0 {
extern "C" {
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
}

// FUN_140266af0: hash a 64-bit value with the supplied seed.
uint32_t FUN_140266af0(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_140266af0

// @f4 0x140266b10
namespace f4m_140266b10 {
void FUN_141b10830(uint32_t*, uint64_t, uint32_t);

uint32_t FUN_140266b10(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    FUN_141b10830(&value, *source, scale);
    return value;
}
}   // namespace f4m_140266b10

// @f4 0x140266b50
namespace f4m_140266b50 {
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;
};

struct RefPtr_140266b50
{
    NiRefObject* object;

    RefPtr_140266b50& operator=(NiRefObject* rhs)
    {
        NiRefObject* old = object;
        if (old != rhs)
        {
            if (rhs)
                _InterlockedIncrement(&rhs->refCount);
            object = rhs;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                old->DeleteThis();
        }
        return *this;
    }
};

struct HashEntry
{
    unsigned __int64 key;
    NiRefObject* value;
    HashEntry* next;
};

struct HashTable
{
    unsigned int pad0;
    unsigned int capacity;
    unsigned __int64 free;
    HashEntry* eol;

    bool Get(HashEntry* entries, unsigned int hash, const unsigned __int64* key, RefPtr_140266b50& out);
};

bool HashTable::Get(HashEntry* entries, unsigned int hash, const unsigned __int64* key, RefPtr_140266b50& out)
{
    HashEntry* found = 0;
    if (entries)
    {
        HashEntry* entry = &entries[hash & (capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == *key)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != eol);
        }
    }
    bool result = found != 0;
    if (result)
        out = found->value;
    return result;
}
}   // namespace f4m_140266b50

// @f4 0x140266bf0
namespace f4m_140266bf0 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager*, uint32_t*) throw();

class SharedObject {
public:
    virtual void Slot0();
    virtual void DeleteThis();
    volatile long refCount;
};

struct Entry {
    void* key;
    SharedObject* shared;
    void* data;
};

typedef void (*EntryCallback)(Entry*, SharedObject**);

class EntryTable {
public:
    void FUN_140266bf0(EntryCallback callback, bool freeMemory);

    uint32_t pad0;
    uint32_t count;
    uint32_t used;
    uint32_t used2;
    char pad10[0x10];
    Entry* entries;
};

void EntryTable::FUN_140266bf0(EntryCallback callback, bool freeMemory)
{
    Entry* e = entries;
    if (e) {
        uint32_t i = count;
        if (i) {
            do {
                --i;
                if (e->data != 0) {
                    callback(e, &e->shared);
                    SharedObject* s = e->shared;
                    e->data = 0;
                    if (s && AtomicDecrement(&s->refCount) == 0)
                        s->DeleteThis();
                }
                ++e;
            } while (i != 0);
        }
        if (freeMemory) {
            Entry* block = entries;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(block, false);
            count = 0;
            entries = 0;
        }
    } else {
        count = 0;
    }
    uint32_t c = count;
    used = c;
    used2 = c;
}
}   // namespace f4m_140266bf0

// @f4 0x140266cc0
namespace f4m_140266cc0 {
class MemoryManager;
class NiAVObject;
namespace BSPrecomputedVisibility {
class MultiCellVisibilityData;
}
void FUN_140266cc0(int64_t a1,uint64_t a2,char a3);
namespace BSPrecomputedVisibility {
class MultiCellVisibilityData {
public:
    void UnregisterDynamicObject(NiAVObject *);
};
}
class MemoryManager {
    friend void FUN_140266cc0(int64_t a1,uint64_t a2,char a3);
public:
    void Deallocate(void *, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern uint8_t * DAT_1458d0aa8;
extern uint8_t * DAT_145ac64f0;
void FUN_140d58ae0(uint8_t *, uint8_t *);

inline uint32_t decref_21(int64_t * v1, int64_t * v2)
{
    uint32_t count = _InterlockedDecrement((long *)&*(int *)v1);
    if (count == 0) {
        (*(void (**)(int64_t *))(*v2 + 8))(v2);
    }
    return count;
}

void FUN_140266cc0(int64_t a1,uint64_t a2,char a3)
{
    int64_t *v1;
    int64_t *v2;
    uint8_t *v3;
    int64_t *v4;
    int v5;

    if (*(int64_t *)(a1 + 0x20) != 0) {
        v5 = *(int *)(a1 + 4);
        if (v5 != 0) {
            v4 = (int64_t *)(*(int64_t *)(a1 + 0x20) + 8);
            do {
                v5 = v5 + -1;
                if (v4[1] != 0) {
                    if (DAT_1458d0aa8 != (uint8_t *)0x0) {
                        ((BSPrecomputedVisibility::MultiCellVisibilityData *)(DAT_1458d0aa8))->UnregisterDynamicObject((NiAVObject *)((uint8_t *)*v4));
                    }
                    FUN_140d58ae0(DAT_145ac64f0,(uint8_t *)*v4);
                    v2 = (int64_t *)*v4;
                    v4[1] = 0;
                    if (v2 != (int64_t *)0x0) {
                        v1 = v2 + 1;
                        decref_21(v1, v2);
                    }
                }
                v4 = v4 + 3;
            } while (v5 != 0);
        }
        if (a3 != '\0') {
            v3 = *(uint8_t **)(a1 + 0x20);
            if (DAT_1438cce00 != 2) {
                MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
            }
            ((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Deallocate((void *)(v3), false);
            *(uint32_t *)(a1 + 4) = 0;
            *(uint64_t *)(a1 + 0x20) = 0;
        }
    }
    else {
        *(uint32_t *)(a1 + 4) = 0;
    }
    *(uint32_t *)(a1 + 8) = *(uint32_t *)(a1 + 4);
    *(uint32_t *)(a1 + 0xc) = *(uint32_t *)(a1 + 4);
    return;
}
}   // namespace f4m_140266cc0

// @f4 0x140266da0
namespace f4m_140266da0 {
struct NiRefObj_1402645c0 {
    virtual ~NiRefObj_1402645c0();
    virtual void DeleteThis();
    volatile long refCount;
};

struct NiPtr_1402645c0 {
    NiRefObj_1402645c0* ptr;

    __forceinline NiPtr_1402645c0& operator=(const NiPtr_1402645c0& other) {
        NiRefObj_1402645c0* old = ptr;
        NiRefObj_1402645c0* p = other.ptr;
        if (old != p) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                old->DeleteThis();
            }
        }
        return *this;
    }

    NiPtr_1402645c0(const NiPtr_1402645c0& other) : ptr(other.ptr) {
        NiRefObj_1402645c0* p = other.ptr;
        if (p) {
            _InterlockedIncrement(&p->refCount);
        }
        ptr = p;
    }
};

struct ScatterEntry_1402645c0 {
    uint64_t key;
    NiPtr_1402645c0 value;
    ScatterEntry_1402645c0* next;

    ScatterEntry_1402645c0(const uint64_t& newKey, const NiPtr_1402645c0& newValue, ScatterEntry_1402645c0* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_1402645c0;
extern ScatterEntry_1402645c0* FUN_140267770(ScatterTable_1402645c0* table, ScatterEntry_1402645c0* entries);
extern void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_1402645c0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1402645c0* sentinel;

    bool FUN_140266da0(ScatterEntry_1402645c0* entries, uint32_t hash, const uint64_t* key, const NiPtr_1402645c0* value);
};

// src: PC_PDB_2019 0x1402645c0
bool ScatterTable_1402645c0::FUN_140266da0(ScatterEntry_1402645c0* entries, uint32_t hash, const uint64_t* key, const NiPtr_1402645c0* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1402645c0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1402645c0(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1402645c0* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_1402645c0* freeEntry = FUN_140267770(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key, 0);
                    ScatterEntry_1402645c0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_1402645c0(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1402645c0), entry, sizeof(ScatterEntry_1402645c0));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_1402645c0(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140266da0

// @f4 0x140266f70
namespace f4m_140266f70 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_1402678c0(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_140266da0(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_140266f70(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140266da0(table, table->entries, keyHash, key, value, extra)) {
        FUN_1402678c0(table);
    }
}
}   // namespace f4m_140266f70
