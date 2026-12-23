// src/f4staging/f4blk_142540000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "NiMatrix3.h"
#include "NiTransform.h"
#include "IMovementInterface.h"
#include <DirectXMath.h>

// @f4 0x14254d020
namespace f4m_14254d020 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_142503be0(void*, int);

void* FUN_14254d020(void* apArg1, int apArg2)
{
    FUN_142503be0(apArg1, apArg2);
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
}   // namespace f4m_14254d020

// @f4 0x14254d080
namespace f4m_14254d080 {
class BSFixedString;
class FactoryManager_14254d080;

class FactoryCreator_14254d080
{
public:
    virtual ~FactoryCreator_14254d080();
    virtual void* Create();
};

FactoryManager_14254d080* FUN_14077afb0();
FactoryCreator_14254d080* FUN_14254d240(FactoryManager_14254d080* manager, const BSFixedString& name);

// src: reasoned name (singleton creator table lookup by name, then the creator's Create slot)
void* CreateByName_14254d080(const BSFixedString& name)
{
    void* result = 0;
    FactoryCreator_14254d080* creator = FUN_14254d240(FUN_14077afb0(), name);
    if (creator)
        result = creator->Create();
    return result;
}
}   // namespace f4m_14254d080

// @f4 0x14254d0c0
namespace f4m_14254d0c0 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class MovementAgent;

class MovementPathManagerAgentAvoidBox;

template <class TDerived, class TBase> struct BSTDerivedCreator;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
MovementAgent* FUN_14254b210(void* memory);  // MovementPathManagerAgentAvoidBox's constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<MovementPathManagerAgentAvoidBox, MovementAgent>'s vtable, shared by the factory classes built on it). Makes a new MovementPathManagerAgentAvoidBox on the
// engine heap for this creator.
MovementAgent* Create(BSTDerivedCreator<MovementPathManagerAgentAvoidBox, MovementAgent>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0xb8, 0, false);
    if (memory) {
        return FUN_14254b210(memory);
    }
    return 0;
}
}   // namespace f4m_14254d0c0

// @f4 0x14254d110
#pragma push_macro("MovementAgent_DESTRUCTOR_DECLARED")
namespace f4m_14254d110 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementAgent_DESTRUCTOR_DECLARED
#define MovementAgent_DESTRUCTOR_DECLARED
class MovementAgent {
public:
    virtual ~MovementAgent();
};
#endif

void FUN_14254d110(void*, MovementAgent* product)
{
    delete product;
}
}   // namespace f4m_14254d110
#pragma pop_macro("MovementAgent_DESTRUCTOR_DECLARED")

// @f4 0x14254d130
namespace f4m_14254d130 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_14254d1a0(void*);

void FUN_14254d130(Object* apArg1)
{
    FUN_14254d1a0(&apArg1->m8);
}
}   // namespace f4m_14254d130

// @f4 0x14254d140
namespace f4m_14254d140 {
// One entry of the hash map: key, value, chain link.
struct Entry14254d140 {
    uint32_t key;            // 00
    void* value;             // 08
    Entry14254d140* next;    // 10 (null when the slot is empty)
};

// A BSTScatterTable keyed by uint32_t.
struct ScatterTable14254d140 {
    char pad00[4];
    uint32_t capacity;          // 04
    char pad08[8];
    Entry14254d140* sentinel;   // 10 (end of chain)

    Entry14254d140* FUN_14254d140(Entry14254d140* entries, uint32_t hash, const uint32_t& key);
};

// BSTScatterTable::find: the entry for `key` in the chain of its bucket, or null.
Entry14254d140* ScatterTable14254d140::FUN_14254d140(Entry14254d140* entries, uint32_t hash, const uint32_t& key)
{
    Entry14254d140* result = NULL;
    if (entries != NULL)
    {
        Entry14254d140* entry = &entries[hash & (capacity - 1)];
        if (entry != NULL && entry->next != NULL)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != NULL && entry != sentinel);
        }
    }
    return result;
}
}   // namespace f4m_14254d140

// @f4 0x14254d1a0
namespace f4m_14254d1a0 {
extern "C" void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

struct Entry_14254d1a0 { uint32_t key; void* value; Entry_14254d1a0* next; };

struct Table_14254d1a0 {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry_14254d1a0* sentinel;
    uint8_t pad18[0x600];
    Entry_14254d1a0* entries;

    __forceinline Entry_14254d1a0* find(const uint32_t& key)
    {
        uint32_t hash;
        FUN_141b107a0(&hash, key, 0);
        Entry_14254d1a0* result = 0;
        if (entries) {
            Entry_14254d1a0* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

// src: reasoned name (hash-table get: copies the mapped value out when the key is present)
bool ScatterTableGet_14254d1a0(Table_14254d1a0* table, const uint32_t& key, void*& value)
{
    Entry_14254d1a0* entry = table->find(key);
    bool found = entry != 0;
    if (found)
        value = entry->value;
    return found;
}
}   // namespace f4m_14254d1a0

// @f4 0x14254d240
namespace f4m_14254d240 {
extern "C" void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

struct ScatterEntry_14254d240 { uint32_t key; void* value; ScatterEntry_14254d240* next; };

struct ScatterTable_14254d240 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_14254d240* sentinel;
    uint8_t pad18[0x600];
    ScatterEntry_14254d240* entries;

    __forceinline ScatterEntry_14254d240* find(const uint32_t& key)
    {
        uint32_t hash;
        FUN_141b107a0(&hash, key, 0);
        ScatterEntry_14254d240* result = 0;
        if (entries) {
            ScatterEntry_14254d240* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_14254d240 {
    uint8_t pad0[0x8];
    ScatterTable_14254d240 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_14254d240(Owner_14254d240* self, const uint32_t& key)
{
    void* value = 0;
    ScatterEntry_14254d240* e = self->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_14254d240

// @f4 0x14254d320
namespace f4m_14254d320 {
struct BSStream_14254d320 {
    void (**vtbl)(void);
    __forceinline void ReadU32(uint32_t& out) {
        ((void (*)(BSStream_14254d320*, uint32_t&))vtbl[4])(this, out);
    }
};

struct PathingObj_14254d320 {
    void (**vtbl)(void);
    volatile long refCount;

    __forceinline void Read(BSStream_14254d320* stream) {
        ((void (*)(PathingObj_14254d320*, BSStream_14254d320*))vtbl[6])(this, stream);
    }
    __forceinline void Delete() {
        ((void (*)(PathingObj_14254d320*, int32_t))vtbl[0])(this, 1);
    }
};

struct Creator_14254d320 {
    void (**vtbl)(void);
    __forceinline PathingObj_14254d320* Create() {
        return ((PathingObj_14254d320* (*)(Creator_14254d320*))vtbl[1])(this);
    }
};

struct FactoryEntry_14254d320 {
    uint32_t key;
    uint32_t unk04;
    Creator_14254d320* creator;
    FactoryEntry_14254d320* next;
};

struct FactoryManager_14254d320 {
    uint8_t unk00[0x0c];
    uint32_t capacity;
    uint8_t unk10[0x08];
    FactoryEntry_14254d320* sentinel;
    uint8_t unk20[0x600];
    FactoryEntry_14254d320* entries;

    __forceinline FactoryEntry_14254d320* Find(uint32_t key, uint32_t hash) {
        FactoryEntry_14254d320* found = 0;
        if (entries != 0) {
            FactoryEntry_14254d320* e = &entries[hash & (capacity - 1)];
            if (e != 0 && e->next != 0) {
                do {
                    if (e->key == key) {
                        found = e;
                        break;
                    }
                    e = e->next;
                } while (e != 0 && e != sentinel);
            }
        }
        return found;
    }
};

struct SmartPtr_14254d320 {
    PathingObj_14254d320* ptr;

    __forceinline void Assign(PathingObj_14254d320* p) {
        PathingObj_14254d320* old = ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old) {
                if (_InterlockedDecrement(&old->refCount) == 0) {
                    old->Delete();
                }
            }
        }
    }

    __forceinline void Clear() {
        if (ptr != 0) {
            PathingObj_14254d320* old = ptr;
            ptr = 0;
            if (old && (_InterlockedExchangeAdd(&old->refCount, -1) - 1) == 0) {
                old->Delete();
            }
        }
    }
};

extern "C" {
FactoryManager_14254d320& FUN_14077afb0();
void FUN_141b107a0(uint32_t& outCrc, uint32_t val, uint32_t seed);
}

// src: PC_PDB_2019 0x14254d320
bool Read_14254d320(BSStream_14254d320* stream, SmartPtr_14254d320& outPtr) {
    uint32_t typeId;
    stream->ReadU32(typeId);
    if (typeId != 0) {
        PathingObj_14254d320* created = 0;
        FactoryManager_14254d320& mgr = FUN_14077afb0();
        uint32_t crc;
        FUN_141b107a0(crc, typeId, 0);
        FactoryEntry_14254d320* e = mgr.Find(typeId, crc);
        if (e != 0 && e->creator != 0) {
            created = e->creator->Create();
        }
        outPtr.Assign(created);
        outPtr.ptr->Read(stream);
    } else {
        outPtr.Clear();
    }
    return true;
}
}   // namespace f4m_14254d320

// @f4 0x14254d460
namespace f4m_14254d460 {
// A reference-counted object whose first virtual slot destroys it.  src: reasoned name
struct RefCounted {
    virtual void DeleteThis(uint32_t flags);
    int32_t refCount;   // +0x08
};

// A slot carrying a small id and a reference-counted object.  src: reasoned name
struct Slot {
    uint32_t id;            // +0x00
    uint32_t pad04;         // +0x04
    RefCounted* object;     // +0x08
};

// The source slot also owns the hand-off state word.  src: reasoned name
struct SourceSlot {
    uint32_t id;            // +0x00
    uint32_t pad04;         // +0x04
    RefCounted* object;     // +0x08
    uint32_t state;         // +0x10
};

// Copies the slot while its state word is free, returning whether it did.
// src: reasoned name
bool FUN_14254d460(SourceSlot* self, Slot* result)
{
    bool taken = _InterlockedCompareExchange((long*)&self->state, -1, 1) == 1;

    if (taken) {
        result->id = self->id;

        RefCounted* object = self->object;
        RefCounted* previous = result->object;
        if (object != previous) {
            if (object != NULL)
                _InterlockedIncrement((long*)&object->refCount);

            result->object = object;

            if (previous != NULL && _InterlockedDecrement((long*)&previous->refCount) == 0)
                previous->DeleteThis(1);
        }

        _InterlockedExchange((long*)&self->state, 0);
    }

    return taken;
}
}   // namespace f4m_14254d460

// @f4 0x14254d630
namespace f4m_14254d630 {
class Stream_14254d630
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void WriteCount(uint32_t count);   // 0x20
    bool FUN_14254d630(class Item_14254d630** item);
};

class Item_14254d630
{
public:
    virtual void v0();
    virtual uint32_t GetCount();               // 0x08
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void Save(Stream_14254d630* stream);   // 0x28
};

bool Stream_14254d630::FUN_14254d630(Item_14254d630** item)
{
    if (*item)
    {
        uint32_t count = (*item)->GetCount();
        WriteCount(count);
        (*item)->Save(this);
        return true;
    }
    WriteCount(0);
    return true;
}
}   // namespace f4m_14254d630

// @f4 0x14254d690
namespace f4m_14254d690 {
// MovementStateTweener: primary vtable at +0, MovementStateTransformOverride interface vtable at +0x18.  src: RTTI
struct MovementStateTweener {
    const void* const* vtable;
    uint8_t unk08[0x10];
    const void* const* interfaceVtable;
    void* unk20;
};

// vtables of MovementStateTweener and of its MovementStateTransformOverride subobject (src: RTTI)
extern const void* const DAT_1430351e8[];
extern const void* const DAT_143035268[];
// base-class constructor
void FUN_1424e6cc0(MovementStateTweener* object);

// src: RTTI: constructor of MovementStateTweener
MovementStateTweener* ConstructMovementStateTweener(MovementStateTweener* object)
{
    FUN_1424e6cc0(object);
    object->vtable = DAT_1430351e8;
    object->interfaceVtable = DAT_143035268;
    object->unk20 = nullptr;
    return object;
}
}   // namespace f4m_14254d690

// @f4 0x14254d6d0
namespace f4m_14254d6d0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    Object2* m20; // +0x20
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(void*);
};

extern int DAT_146594ed8;
extern unsigned char DAT_142d3f208[];
extern unsigned char DAT_1430351e8[];
extern unsigned char DAT_143035268[];
extern unsigned char DAT_146594ed0[];
void* FUN_141b41d40(void*, const char*);
void FUN_1424e6d00(Object*);
void* FUN_1424ef0d0(void*);
void* FUN_142936bcc(void (*)());
void FUN_142c03c30();

void FUN_14254d6d0(Object* apArg1)
{
    apArg1->m0 = DAT_1430351e8;
    apArg1->m18 = DAT_143035268;
    if (apArg1->m20 != 0)
    {
        if ((DAT_146594ed8 & 1) == 0)
        {
            DAT_146594ed8 = DAT_146594ed8 | 1;
            FUN_141b41d40(DAT_146594ed0, "Untweened Movement State");
            FUN_142936bcc(FUN_142c03c30);
        }
        apArg1->m20->vf4(DAT_146594ed0);
        apArg1->m20 = 0;
    }
    apArg1->m18 = DAT_142d3f208;
    FUN_1424ef0d0(&apArg1->m18);
    FUN_1424e6d00(apArg1);
}
}   // namespace f4m_14254d6d0

// @f4 0x14254d770
namespace f4m_14254d770 {
extern int DAT_146594ed8;
extern unsigned char DAT_146594ed0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c03c30();

void* FUN_14254d770()
{
    if ((DAT_146594ed8 & 1) == 0)
    {
        DAT_146594ed8 = DAT_146594ed8 | 1;
        FUN_141b41d40(DAT_146594ed0, "Untweened Movement State");
        FUN_142936bcc(FUN_142c03c30);
    }
    return DAT_146594ed0;
}
}   // namespace f4m_14254d770

// @f4 0x14254d7d0
namespace f4m_14254d7d0 {
extern int DAT_146594ed8;
extern unsigned char DAT_146594ed0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c03c30();

void* FUN_14254d7d0()
{
    if ((DAT_146594ed8 & 1) == 0)
    {
        DAT_146594ed8 = DAT_146594ed8 | 1;
        FUN_141b41d40(DAT_146594ed0, "Untweened Movement State");
        FUN_142936bcc(FUN_142c03c30);
    }
    return DAT_146594ed0;
}
}   // namespace f4m_14254d7d0

// @f4 0x14254d830
namespace f4m_14254d830 {
class MovementStateTweener;

bool FUN_14254d830(const MovementStateTweener*)
{
    return true;
}
}   // namespace f4m_14254d830

// @f4 0x14254d840
namespace f4m_14254d840 {
// Always true (a trivial override).
bool FUN_14254d840()
{
    return true;
}
}   // namespace f4m_14254d840

// @f4 0x14254d850
namespace f4m_14254d850 {
class MovementStateTweener;

int FUN_14254d850(const MovementStateTweener*)
{
    return 0;
}
}   // namespace f4m_14254d850

// @f4 0x14254d860
namespace f4m_14254d860 {
struct Object_14254e890
{
    void* unk00;                     
};

struct MovementState_14254e890
{
    virtual void unk00();                                                   
    virtual void unk08(Object_14254e890* name, void* outParam); 
};

struct Event_14254e890
{
    uint64_t unk00;                  
    uint64_t unk08;                  
    uint64_t unk10;                  
    void* outParam;                  
    MovementState_14254e890* state;  
};

extern Object_14254e890 DAT_146594ed0;
extern uint32_t DAT_146594ed8;
extern char DAT_1430353f8[];
extern uint8_t DAT_142c03c30;

void FUN_141b41d40(Object_14254e890* self, const char* text);
void FUN_142936bcc(void* target);

void FUN_14254e890(Event_14254e890* __restrict event, MovementState_14254e890* state)
{
    event->state = state;
    void* outParam = &event->outParam;
    uint32_t flags = DAT_146594ed8;
    if ((flags & 1) == 0)
    {
        DAT_146594ed8 = flags | 1;
        FUN_141b41d40(&DAT_146594ed0, DAT_1430353f8);
        FUN_142936bcc(&DAT_142c03c30);
    }
    state->unk08(&DAT_146594ed0, outParam);
}
}   // namespace f4m_14254d860

// @f4 0x14254d8d0
namespace f4m_14254d8d0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(void*);
};

extern int DAT_146594ed8;
extern unsigned char DAT_146594ed0[];
void* FUN_141b41d40(void*, const char*);
void* FUN_142936bcc(void (*)());
void FUN_142c03c30();

void FUN_14254d8d0(Object* apArg1)
{
    if (apArg1->m20 != 0)
    {
        if ((DAT_146594ed8 & 1) == 0)
        {
            DAT_146594ed8 = DAT_146594ed8 | 1;
            FUN_141b41d40(DAT_146594ed0, "Untweened Movement State");
            FUN_142936bcc(FUN_142c03c30);
        }
        apArg1->m20->vf4(DAT_146594ed0);
        apArg1->m20 = 0;
    }
}
}   // namespace f4m_14254d8d0

// @f4 0x14254d940
namespace f4m_14254d940 {
void* FUN_14254d940(void* self) {
    return *(void**)((char*)self - 8);
}
}   // namespace f4m_14254d940

// @f4 0x14254dc00
namespace f4m_14254dc00 {
class BSFixedString;

// The interface name the movement query tweener registers under (set up by InitializeIMovementQueryTweenerFixedString).
extern BSFixedString DAT_146594740;

// The tween interface a movement controller publishes; GetTransform is the slot after IMovementInterface's destructor.
class IMovementQueryTweener : public IMovementInterface {
public:
    virtual void GetTransform(NiTransform& arTransform) const = 0;
};

// The controller's registration interface: destructor, RegisterInterface, GetInterface, GetMutableInterface.
class IMovementControllerRegisterInterface {
public:
    virtual ~IMovementControllerRegisterInterface();
    virtual void RegisterInterface(const BSFixedString& arInterfaceName, IMovementInterface* apInterface) = 0;
    virtual const IMovementInterface* GetInterface(const BSFixedString& arInterfaceName) const = 0;
    virtual IMovementInterface* GetMutableInterface(const BSFixedString& arInterfaceName) = 0;
};

// The movement state as the tweener reads it: GetRotation is a plain member function, DoGetEulerAngles is vtable slot 4
// (slots 1 and 2 have no known name; the tweener overrides them).
struct IMovementState {
    void GetRotation(NiMatrix3& arRotation) const;
    virtual ~IMovementState();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void DoGetLocation(NiPoint3& arLocation) const = 0;
    virtual void DoGetEulerAngles(NiPoint3& arEulerAngles) const = 0;
};

class MovementAgent {
protected:
    virtual ~MovementAgent();
    unsigned int uiUnknown08; // meaning unknown
    IMovementState* pMovementState;
};

struct MovementStateTransformOverride : IMovementState {};

class MovementStateTweener : public MovementAgent, public MovementStateTransformOverride {
    IMovementControllerRegisterInterface* pRegisterInterface;
    virtual void DoGetEulerAngles(NiPoint3& arRetEulerAngles) const;
};

// Q14: the inline NiMatrix3::Transpose(), shaped like its kept copy 0x14013f260: DirectX's 4x4 transpose of the three rows
// and g_XMIdentityR3; the fourth row is not stored.
static inline NiMatrix3 TransposeNiMatrix3(const NiMatrix3& arMat)
{
    __m128 r0 = _mm_load_ps(arMat.m_pEntry[0].m_pt);
    __m128 r1 = _mm_load_ps(arMat.m_pEntry[1].m_pt);
    __m128 r2 = _mm_load_ps(arMat.m_pEntry[2].m_pt);
    __m128 r3 = DirectX::g_XMIdentityR3;
    _MM_TRANSPOSE4_PS(r0, r1, r2, r3);
    NiMatrix3 result;
    _mm_store_ps(result.m_pEntry[0].m_pt, r0);
    _mm_store_ps(result.m_pEntry[1].m_pt, r1);
    _mm_store_ps(result.m_pEntry[2].m_pt, r2);
    return result;
}

// Q14: the inline NiMatrix3::operator*(const NiMatrix3&), shaped like its kept copy 0x14013e380: row i of the result
// combines the rows of arLhs with the elements of arRhs's row i (arRhs * arLhs). The row loads are staged as the original
// stages them.
static inline NiMatrix3 MultiplyNiMatrix3(const NiMatrix3& arLhs, const NiMatrix3& arRhs)
{
    NiMatrix3 result;
    __m128 a0 = _mm_load_ps(arLhs.m_pEntry[0].m_pt);
    __m128 a1 = _mm_load_ps(arLhs.m_pEntry[1].m_pt);
    __m128 a2 = _mm_load_ps(arLhs.m_pEntry[2].m_pt);
    __m128 b0 = _mm_load_ps(arRhs.m_pEntry[0].m_pt);
    __m128 b1 = _mm_load_ps(arRhs.m_pEntry[1].m_pt);
    _mm_store_ps(result.m_pEntry[0].m_pt, _mm_add_ps(_mm_add_ps(
        _mm_mul_ps(_mm_shuffle_ps(b0, b0, 0x00), a0),
        _mm_mul_ps(_mm_shuffle_ps(b0, b0, 0x55), a1)),
        _mm_mul_ps(_mm_shuffle_ps(b0, b0, 0xAA), a2)));
    __m128 b2 = _mm_load_ps(arRhs.m_pEntry[2].m_pt);
    _mm_store_ps(result.m_pEntry[1].m_pt, _mm_add_ps(_mm_add_ps(
        _mm_mul_ps(_mm_shuffle_ps(b1, b1, 0x00), a0),
        _mm_mul_ps(_mm_shuffle_ps(b1, b1, 0x55), a1)),
        _mm_mul_ps(_mm_shuffle_ps(b1, b1, 0xAA), a2)));
    _mm_store_ps(result.m_pEntry[2].m_pt, _mm_add_ps(_mm_add_ps(
        _mm_mul_ps(_mm_shuffle_ps(b2, b2, 0x00), a0),
        _mm_mul_ps(_mm_shuffle_ps(b2, b2, 0x55), a1)),
        _mm_mul_ps(_mm_shuffle_ps(b2, b2, 0xAA), a2)));
    return result;
}

// src: PC_PDB_2019 0x14254dc00

void MovementStateTweener::DoGetEulerAngles(NiPoint3& arRetEulerAngles) const
{
    if (pRegisterInterface) {
        const IMovementQueryTweener* pQueryTweener = static_cast<const IMovementQueryTweener*>(
            pRegisterInterface->GetMutableInterface(DAT_146594740));
        if (pQueryTweener) {
            NiMatrix3 actorRot;
            pMovementState->GetRotation(actorRot);

            NiTransform tweenerXForm;
            tweenerXForm.m_fScale = 1.0f;
            pQueryTweener->GetTransform(tweenerXForm);

            // the actor's rotation with the tween's rotation undone
            NiMatrix3 untweenedRot = MultiplyNiMatrix3(TransposeNiMatrix3(tweenerXForm.m_Rotate), actorRot);
            untweenedRot.ToEulerAnglesZXY(arRetEulerAngles.z, arRetEulerAngles.x, arRetEulerAngles.y);
            return;
        }
    }
    pMovementState->DoGetEulerAngles(arRetEulerAngles);
}
}   // namespace f4m_14254dc00

// @f4 0x14254df90
namespace f4m_14254df90 {
struct ContainerAllocatorFunctor_14254df90 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
};

struct BSTArrayHeapAllocator_14254df90;

void FUN_14254df90(BSTArrayHeapAllocator_14254df90* allocator)
{
    ContainerAllocatorFunctor_14254df90* functor = *(ContainerAllocatorFunctor_14254df90**)((uint8_t*)allocator - 8);
    functor->unk30();
}
}   // namespace f4m_14254df90

// @f4 0x14254dfb0
namespace f4m_14254dfb0 {
// An object with at least eight virtual functions.
struct VirtualOwner {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
};

// FUN_14254dfb0: forwards to the object whose pointer sits just before this sub-object.  src: reasoned name (placeholder kept)
void FUN_14254dfb0(char* self)
{
    VirtualOwner* owner = *(VirtualOwner**)(self - 8);
    owner->unk38();
}
}   // namespace f4m_14254dfb0

// @f4 0x14254dfd0
namespace f4m_14254dfd0 {
struct Point3
{
    float x;
    float y;
    float z;

    Point3() {}
    Point3(const Point3& other) : x(other.x), y(other.y), z(other.z) {}

    Point3& operator=(const Point3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};

class MovementState
{
public:
    virtual ~MovementState();
    virtual void Reset();
    virtual void Update();
    virtual void GetVelocity(Point3& velocity, float& blend);
};

class MovementStateProvider
{
public:
    virtual ~MovementStateProvider();
    virtual void Reset();
    virtual void Update();
    virtual MovementState* FindState(uint32_t& typeId);
};

struct MovementSource;

struct MovementSourceDispatch
{
    void (*sourceOperations[8])();
    void (*getVelocity)(MovementSource*, Point3&);
};

struct MovementSource
{
    MovementSourceDispatch* dispatch;
};

struct MovementStateTweener
{
    const void* dispatch;
    MovementStateProvider* provider;
};

struct MovementStateOwner
{
    MovementSource* source;
    MovementStateTweener tweener;
};

extern Point3 DAT_145c08da0;
extern uint32_t DAT_146594740;

void FUN_14254dfd0(MovementStateTweener* tweener, Point3& velocity)
{
    MovementStateProvider* provider = tweener->provider;
    MovementState* state = provider ? provider->FindState(DAT_146594740) : 0;
    velocity = DAT_145c08da0;
    MovementStateOwner* owner = reinterpret_cast<MovementStateOwner*>(
        reinterpret_cast<char*>(tweener) - offsetof(MovementStateOwner, tweener));
    if (state) {
        Point3 previous(DAT_145c08da0);
        float blend = 0.0f;
        state->GetVelocity(previous, blend);
        Point3 current;
        owner->source->dispatch->getVelocity(owner->source, current);
        velocity = current;
    } else {
        owner->source->dispatch->getVelocity(owner->source, velocity);
    }
}
}   // namespace f4m_14254dfd0
