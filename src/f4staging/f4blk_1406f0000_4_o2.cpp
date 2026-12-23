// src/f4staging/f4blk_1406f0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <intrin.h>

// @f4 0x1406f40b0
namespace f4m_1406f40b0 {
class BGSProcedureSandbox; // src: RTTI
class IProcedure;          // src: RTTI

class BSFixedString // src: RTTI
{
public:
    uint64_t data;

    void Assign( const char* text );
};

template <class Derived, class Base>
struct BSTDerivedCreator {}; // src: RTTI

struct ProcedureFactoryTable; // src: reasoned

extern "C" BSFixedString* FUN_141b41d40( BSFixedString* outStr, const char* text );
extern "C" void           FUN_141b41fc0( BSFixedString* dst, const BSFixedString* src );
extern "C" void           FUN_141b41e60( BSFixedString* str );
extern "C" void           FUN_141b10830( uint32_t* outHash, uint64_t key, uint32_t seed );
extern "C" bool           FUN_140010200(
    ProcedureFactoryTable* table,
    void*                  entries,
    uint32_t               hash,
    const BSFixedString*   key,
    void* const*           value,
    bool*                  existingOut );
extern "C" void FUN_140012400( ProcedureFactoryTable* table );
extern "C" int  FUN_142936bcc( void ( *func )() );

inline void BSFixedString::Assign( const char* text )
{
    BSFixedString temp;
    FUN_141b41fc0( this, FUN_141b41d40( &temp, text ) );
    FUN_141b41e60( &temp );
}

struct ProcedureFactoryTable // src: reasoned
{
    uint8_t headerBytes[0x1818];
    void*   entries;
};

template <class Key, class Base, unsigned int Capacity>
class BSTCreateFactoryManager // src: RTTI
{
public:
    uint64_t              headerWord00;
    ProcedureFactoryTable table;
};

typedef BSTCreateFactoryManager<BSFixedString, IProcedure, 256> ProcedureFactoryManager;
typedef BSTDerivedCreator<BGSProcedureSandbox, IProcedure>      ProcedureSandboxCreator;

extern "C" ProcedureFactoryManager* FUN_140012080();

extern "C" BSFixedString DAT_1459da1c0;
extern "C" uint64_t      DAT_145a057d0;
extern "C" uint32_t      DAT_145a057d8;
extern "C" void          DAT_142bbb780();

template <class Creator, class FactoryManager>
class AutoRegisterFactory // src: RTTI
{
public:
    AutoRegisterFactory() {}
    virtual void Create() {}
};

template <class Product, class FactoryManager>
class AutoRegisterCreator // src: RTTI
    : public AutoRegisterFactory<BSTDerivedCreator<Product, IProcedure>, FactoryManager>
{
public:
    AutoRegisterCreator() {}
};

void RegisterProcedureSandboxFactory() // src: RTTI
{
    DAT_1459da1c0.Assign( "Sandbox" );

    if ( ( DAT_145a057d8 & 1 ) == 0 )
    {
        DAT_145a057d8 |= 1;
        void* self = new ( &DAT_145a057d0 )
            AutoRegisterFactory<ProcedureSandboxCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &FUN_140012080()->table;
        uint32_t               crc;
        FUN_141b10830( &crc, DAT_1459da1c0.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !FUN_140010200( table, table->entries, hash, &DAT_1459da1c0, &self, &existing ) )
        {
            FUN_140012400( table );
        }
        new ( &DAT_145a057d0 ) AutoRegisterCreator<BGSProcedureSandbox, ProcedureFactoryManager>();
        FUN_142936bcc( &DAT_142bbb780 );
    }
}
}   // namespace f4m_1406f40b0

// @f4 0x1406f4490
namespace f4m_1406f4490 {
uint64_t FUN_14002a010(uint64_t, uint64_t);
class DispatchInterface1406f4490_2e {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
uint64_t FUN_140e37870(uint64_t, uint32_t);

extern uint64_t DAT_145a057e0;

uint64_t FUN_1406f4490(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t value2 = DAT_145a057e0;
    const uint64_t callResult1 = FUN_14002a010(value2, value1);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x70);
    if (value4 == 0) {
        return callResult1;
    }
    reinterpret_cast<DispatchInterface1406f4490_2e*>(value4)->Invoke(arg2);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t value8 = *reinterpret_cast<const uint64_t*>(value7 + 0x300);
    if (value8 == 0) {
        return value7;
    }
    const uint64_t callResult3 = FUN_140e37870(value8, 0);
    return callResult3;
}
}   // namespace f4m_1406f4490

// @f4 0x1406f44f0
namespace f4m_1406f44f0 {
// An object handed back to the shared handler registry: slot 23 (vtable offset 0xB8) gives its key.
class SandboxExecObjectVirtuals23 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void* GetHandlerKey();  // 23
};

// An object handed back to the procedure handler registry: slot 5 (vtable offset 0x28) gives its key.
class SandboxExecProcedureObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void* GetHandlerKey();  // 5
};

// A handler: slot 2 releases an object.
class SandboxExecHandler {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Release(void* object);  // 2
};

// A reference-counted object (count at +0x08; slot 0 deletes it).
class SandboxExecRefCounted {
public:
    virtual void DeleteThis(uint32_t flags);  // 0
    volatile long refCount;  // 08
};

// An intrusively counted block (count at +0x00).
struct SandboxExecShared {
    volatile long refCount;  // 00
};

// One 0x50-byte sandbox entry: a counted object at +0x08.
struct SandboxExecEntry {
    void* unk00;                   // 00
    SandboxExecRefCounted* item;   // 08
    char unk10[0x40];              // 10
};

// A growable array: its data, capacity and size.
struct SandboxExecArray {
    void* data;         // 00
    uint64_t capacity;  // 08
    uint32_t size;      // 10
};

// The sandbox procedure's running state.
struct SandboxExecState {
    void* vtable;                              // 00
    uint32_t phase;                            // 08
    char unk0C[0x04];                          // 0C
    SandboxExecArray points;                   // 10
    SandboxExecArray entries;                  // 28
    SandboxExecObjectVirtuals23* object40;     // 40
    char unk48[0x10];                          // 48
    SandboxExecShared* shared;                 // 58
    uint32_t unk60;                            // 60
    char unk64[0x0C];                          // 64
    SandboxExecProcedureObject* object70;      // 70
};

void FUN_1406fa940(SandboxExecState* state);                       // resets the base state
void FUN_141b111f0(SandboxExecArray* array);                       // frees an array's storage
void* FUN_1406bf130();                                             // the procedure handler registry
SandboxExecHandler* FUN_1406beae0(void* registry, void* key);      // a procedure handler, or NULL
void* FUN_140005480();                                             // the shared handler registry
SandboxExecHandler* FUN_140004370(void* registry, void* key);      // a shared handler, or NULL
void FUN_14000da30(SandboxExecShared* shared, uint32_t flags);     // deletes the block

// Frees an array's storage, if it has any, and empties it.
inline void SandboxExecClear(SandboxExecArray& array)
{
    if (array.data) {
        FUN_141b111f0(&array);
        array.size = 0;
    }
}

// Drops the reference on a shared block and forgets it.
inline void SandboxExecReset(SandboxExecShared*& shared)
{
    SandboxExecShared* block = shared;
    if (block) {
        shared = NULL;
        if (_InterlockedDecrement(&block->refCount) == 0) {
            FUN_14000da30(block, 1);
        }
    }
}

// src: RTTI .?AVBGSProcedureSandboxExecState@@, virtual function slot 2; the real name is not known yet.
// Clears the state: resets the base, frees its point list and its entries (dropping each entry's object), hands both
// held objects back to their handlers, drops the shared block and puts a finished phase (4) back to 1.
void FUN_1406f44f0(SandboxExecState* state)
{
    FUN_1406fa940(state);
    SandboxExecClear(state->points);
    SandboxExecEntry* entries = static_cast<SandboxExecEntry*>(state->entries.data);
    if (entries) {
        const uint32_t count = state->entries.size;
        for (uint32_t i = 0; i < count; ++i) {
            SandboxExecRefCounted* item = entries[i].item;
            if (item && _InterlockedDecrement(&item->refCount) == 0) {
                item->DeleteThis(1);
            }
        }
        FUN_141b111f0(&state->entries);
        state->entries.size = 0;
    }
    if (state->phase == 4) {
        state->phase = 1;
    }
    SandboxExecProcedureObject* procedureObject = state->object70;
    if (procedureObject) {
        SandboxExecHandler* handler = FUN_1406beae0(FUN_1406bf130(), procedureObject->GetHandlerKey());
        if (handler) {
            handler->Release(procedureObject);
        }
    }
    SandboxExecObjectVirtuals23* object = state->object40;
    state->object70 = NULL;
    if (object) {
        SandboxExecHandler* handler = FUN_140004370(FUN_140005480(), object->GetHandlerKey());
        if (handler) {
            handler->Release(object);
        }
    }
    state->object40 = NULL;
    SandboxExecReset(state->shared);
    state->unk60 = 0;
    if (state->phase == 4) {
        state->phase = 1;
    }
}
}   // namespace f4m_1406f44f0

// @f4 0x1406f4640
namespace f4m_1406f4640 {
struct Process_1406f4640;

struct Actor_1406f4640
{
    uint8_t            unk000[0x300];
    Process_1406f4640* process; // 0x300
};

void     FUN_140e2a2a0(Process_1406f4640* process, Actor_1406f4640* actor, const int32_t& value);
uint32_t FUN_140db8920(Actor_1406f4640* actor); // the actor's state

struct Handler_1406f4640
{
    void FUN_1406f4640(Actor_1406f4640** const* actor);
    void FUN_1406f46d0(Actor_1406f4640** const* actor); // handles state 0
    void FUN_1406f5ad0(Actor_1406f4640** const* actor); // handles states 1 to 3

    uint8_t  unk00[0xB8];
    uint32_t value; // 0xB8
};

// Passes the value to the actor's process, then handles the actor by its state.
void Handler_1406f4640::FUN_1406f4640(Actor_1406f4640** const* actor)
{
    Actor_1406f4640* a = **actor;
    if (a->process)
    {
        FUN_140e2a2a0(a->process, a, value);
        switch (FUN_140db8920(a))
        {
        case 0:
            FUN_1406f46d0(actor);
            break;
        case 1:
        case 2:
        case 3:
            return FUN_1406f5ad0(actor);
        }
    }
}
}   // namespace f4m_1406f4640
