// src/f4staging/f4blk_140510000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "Actor.h"
#include "TESObjectREFR.h"
#include <stdint.h>

// @f4 0x140517060
namespace f4m_140517060 {
extern "C" {
    uint32_t FUN_1416a60d0(void* param);
}

struct FUN_140517060_Param {
    uint8_t unk00[0x2a0];
};

bool FUN_140517060(FUN_140517060_Param* self) {
    FUN_140517060_Param* target = reinterpret_cast<FUN_140517060_Param*>(reinterpret_cast<uint8_t*>(self) + 0x2a0);
    uint32_t result = FUN_1416a60d0(target);
    return (result == 4);
}
}   // namespace f4m_140517060

// @f4 0x140517150
namespace f4m_140517150 {
// src: reasoned name. The actor base data a TESNPC carries; its flag setter dynamic-casts it to TESForm.
class TESActorBaseData {
public:
    void FUN_140149720(uint32_t flag, bool set, bool markChanged);  // sets or clears one actor base flag

    void FUN_140517150(bool essential);
};

// Marks the actor base essential or not. An essential actor is no longer only protected, so the
// protected flag (0x800) is cleared first.
void TESActorBaseData::FUN_140517150(bool essential)
{
    if (essential) {
        FUN_140149720(0x800, false, true);
    }
    FUN_140149720(2, essential, true);
}
}   // namespace f4m_140517150

// @f4 0x1405172f0
namespace f4m_1405172f0 {
typedef int (*Callback)(__int64, __int64);
extern __int64 DAT_142c18038;

int FUN_1405172f0(__int64 obj, __int64 obj2)
{
    __int64 ptr;
    __int64 ptr2;
    unsigned int cursor;
    __int64 index;
    __int64 cursor2;
    if (obj2 != 0) {
        ptr = *(__int64*)((char*)obj2 + 0xc8);
        if (ptr != 0) {
            ptr2 = *(__int64*)((char*)ptr + 0x68);
            if (ptr2 != 0) {
                cursor = 0;
                if (*(int*)((char*)ptr2 + 0x38) > (int)cursor) {
                    index = cursor;
                    cursor2 = cursor;
                    again:
                    if (*(int*)((char*)obj + 0x18) == -1) {
                        if ((unsigned int)((Callback)DAT_142c18038)(*(__int64*)((char*)cursor2 + *(__int64*)((char*)ptr2 + 0x30)) & -2, *(__int64*)((char*)obj + 0x20)) == 0) {
                            *(int*)((char*)obj + 0x18) = (unsigned int)*((char*)*(__int64*)((char*)*(__int64*)((char*)obj2 + 0xc8) + 0x20) + index + 4);
                        }
                        ++cursor;
                        cursor2 += 8;
                        index += 6;
                        if ((int)cursor < *(int*)((char*)ptr2 + 0x38)) goto again;
                    }
                    return 1;
                }
                return 1;
            }
        }
        return 1;
    }
    return 1;
}
}   // namespace f4m_1405172f0

// @f4 0x1405173e0
namespace f4m_1405173e0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_fad6a62d...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 0: _Copy (VS2012 <functional>: clone the empty lambda into the given storage or a fresh thread
// scrap heap block).

extern const void* DAT_142c9bd88;   // the _Func_impl vtable
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void* FUN_141b0e470(void* manager);
void* FUN_141b13f70(void* heap, size_t size, uint32_t alignment);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    void* allocate(size_t count)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b13f70(FUN_141b0e470(&DAT_1438cc980), count * 0x10, 8);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdafad6a62d
{
};

struct Lambdafad6a62dFuncImpl
{
    template <class Other>
    Lambdafad6a62dFuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&DAT_142c9bd88), callee(func), allocator(al)
    {
    }
    Lambdafad6a62dFuncImpl* _Copy(void* where);

    const void* vftable;
    Lambdafad6a62d callee;
    BSTThreadScrapSTLAllocator allocator;
};

Lambdafad6a62dFuncImpl* Lambdafad6a62dFuncImpl::_Copy(void* where)
{
    if (where == 0)
        where = allocator.allocate(1);
    new (where) Lambdafad6a62dFuncImpl(callee);
    return static_cast<Lambdafad6a62dFuncImpl*>(where);
}
}   // namespace f4m_1405173e0

// @f4 0x140517450
namespace f4m_140517450 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_fad6a62d...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void* FUN_141b0e470(void* manager);
void FUN_141b14580(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b14580(FUN_141b0e470(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdafad6a62dFuncImpl
{
    virtual Lambdafad6a62dFuncImpl* _Copy(void* where) = 0;
    virtual Lambdafad6a62dFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdafad6a62dFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdafad6a62dFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_140517450

// @f4 0x1405174b0
namespace f4m_1405174b0 {
void FUN_141b41e70(void*, const char*);

void FUN_1405174b0(void* apArg1, void* apArg2)
{
    FUN_141b41e70(apArg2, "console");
}
}   // namespace f4m_1405174b0

// @f4 0x1405174c0
namespace f4m_1405174c0 {
// Returns the object itself.
void* FUN_1405174c0(void* self) { return self; }
}   // namespace f4m_1405174c0

// @f4 0x1405174d0
namespace f4m_1405174d0 {
// Returns the object itself.
void* FUN_1405174d0(void* self) { return self; }
}   // namespace f4m_1405174d0

// @f4 0x1405174e0
namespace f4m_1405174e0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1405174e0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1405174e0

// @f4 0x1405174f0
namespace f4m_1405174f0 {
class NiPointer {
public:
    bool FUN_1405174f0();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::FUN_1405174f0()
{
    return pointer == this;
}
}   // namespace f4m_1405174f0

// @f4 0x140517500
namespace f4m_140517500 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_fad6a62d...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 1: _Move (VS2012 <functional>: clone the empty lambda into the given storage or a fresh thread
// scrap heap block).

extern const void* DAT_142c9bd88;   // the _Func_impl vtable
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void* FUN_141b0e470(void* manager);
void* FUN_141b13f70(void* heap, size_t size, uint32_t alignment);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    void* allocate(size_t count)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b13f70(FUN_141b0e470(&DAT_1438cc980), count * 0x10, 8);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdafad6a62d
{
};

struct Lambdafad6a62dFuncImpl
{
    template <class Other>
    Lambdafad6a62dFuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&DAT_142c9bd88), callee(func), allocator(al)
    {
    }
    Lambdafad6a62dFuncImpl* _Move(void* where);

    const void* vftable;
    Lambdafad6a62d callee;
    BSTThreadScrapSTLAllocator allocator;
};

Lambdafad6a62dFuncImpl* Lambdafad6a62dFuncImpl::_Move(void* where)
{
    if (where == 0)
        where = allocator.allocate(1);
    new (where) Lambdafad6a62dFuncImpl(callee);
    return static_cast<Lambdafad6a62dFuncImpl*>(where);
}
}   // namespace f4m_140517500

// @f4 0x140517580
namespace f4m_140517580 {
extern void* DAT_1436f0e80;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1436f0e80.
void* FUN_140517580()
{
    return &DAT_1436f0e80;
}
}   // namespace f4m_140517580

// @f4 0x140517590
namespace f4m_140517590 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void FUN_140517590(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_140517590

// @f4 0x1405175c0
namespace f4m_1405175c0 {
// The game's heap manager and its per-thread scrap heap; only the calls used here are declared.
class ScrapHeap {
public:
    void* FUN_141b13f70(size_t size, uint32_t alignment);  // ScrapHeap::Allocate (public modding-community name)
    void FUN_141b14580(void* block);  // ScrapHeap::Deallocate (public modding-community name)
};

class MemoryManager {
public:
    ScrapHeap* FUN_141b0e470();  // MemoryManager::GetThreadScrapHeap (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: public modding-community name. The allocator behind scrap-heap arrays; this instance serves arrays
// of 16-byte elements, and its deallocate twin follows it.
class BSScrapArrayAllocator {
public:
    void* FUN_1405175c0(size_t count);  // BSScrapArrayAllocator::Allocate
};

// Takes room for count 16-byte elements, 8-byte aligned, from the calling thread's scrap heap.
void* BSScrapArrayAllocator::FUN_1405175c0(size_t count)
{
    size_t size = count * 16;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.FUN_141b0e470()->FUN_141b13f70(size, 8);
}
}   // namespace f4m_1405175c0

// @f4 0x140517730
namespace f4m_140517730 {
// The game's heap manager and its per-thread scrap heap; only the calls used here are declared.
class ScrapHeap {
public:
    void FUN_141b14580(void* block);  // ScrapHeap::Deallocate (public modding-community name)
};

class MemoryManager {
public:
    ScrapHeap* FUN_141b0e470();  // MemoryManager::GetThreadScrapHeap (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: public modding-community name. The allocator behind scrap-heap arrays; its allocate twin sits just
// before this function and requests count * 16 bytes from the same scrap heap.
class BSScrapArrayAllocator {
public:
    void FUN_140517730(void* block);  // BSScrapArrayAllocator::Deallocate
};

// Returns an array buffer to the calling thread's scrap heap.
void BSScrapArrayAllocator::FUN_140517730(void* block)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    DAT_1438cc980.FUN_141b0e470()->FUN_141b14580(block);
}
}   // namespace f4m_140517730

// @f4 0x1405179d0
namespace f4m_1405179d0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1405179d0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1405179d0

// @f4 0x140517a40
namespace f4m_140517a40 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void FUN_14000e040(DispatchSink* sink, Record* record);

bool FUN_140517a40(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140517a40

// @f4 0x140517a90
namespace f4m_140517a90 {
// Always true (a trivial override).
bool FUN_140517a90()
{
    return true;
}
}   // namespace f4m_140517a90

// @f4 0x140517aa0
namespace f4m_140517aa0 {
// Always true (a trivial override).
bool FUN_140517aa0()
{
    return true;
}
}   // namespace f4m_140517aa0

// @f4 0x140517ab0
namespace f4m_140517ab0 {
struct SCRIPT_PARAMETER;
class TESObjectREFR;
class ScriptLocals;

namespace Rumble
{
enum RUMBLE_TYPE { RUMBLE_LEFT = 0, RUMBLE_RIGHT = 1 };
void AddDiscreteRumble(RUMBLE_TYPE type, float strength, float time) throw();
}

class Script
{
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* params, const char* compiled, unsigned int& offset,
                                TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                ScriptLocals* locals, ...) throw();

    // src: PC_PDB_2019 0x140517ab0
    static bool RumbleManager(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                              TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                              ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);
};

bool Script::RumbleManager(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                           TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                           ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    float fleftStrength = 0.0f;
    float frightStrength = 0.0f;
    float fleftTime = 0.0f;
    float frightTime = 0.0f;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript,
                         apScriptLocals, &fleftStrength, &frightStrength, &fleftTime, &frightTime))
        return false;
    Rumble::AddDiscreteRumble(Rumble::RUMBLE_RIGHT, fleftStrength, frightStrength);
    Rumble::AddDiscreteRumble(Rumble::RUMBLE_LEFT, fleftTime, frightTime);
    return true;
}
}   // namespace f4m_140517ab0

// @f4 0x140517b70
namespace f4m_140517b70 {
// Always true (a trivial override).
bool FUN_140517b70()
{
    return true;
}
}   // namespace f4m_140517b70

// @f4 0x140517b80
namespace f4m_140517b80 {
// Always true (a trivial override).
bool FUN_140517b80()
{
    return true;
}
}   // namespace f4m_140517b80

// @f4 0x140517b90
namespace f4m_140517b90 {
// Always true (a trivial override).
bool FUN_140517b90()
{
    return true;
}
}   // namespace f4m_140517b90

// @f4 0x140517ba0
namespace f4m_140517ba0 {
// Always true (a trivial override).
bool FUN_140517ba0()
{
    return true;
}
}   // namespace f4m_140517ba0

// @f4 0x140517bb0
namespace f4m_140517bb0 {
struct Form_140517bb0;

struct FormVtbl_140517bb0
{
    void* pad[0x67];
    uint32_t (*GetStatus)(Form_140517bb0* self);       // 0x338
};

struct Form_140517bb0
{
    FormVtbl_140517bb0* vtbl;

    uint32_t GetStatus() { return vtbl->GetStatus(this); }
};

struct FormList_140517bb0
{
    char pad00[0x2c0];
    Form_140517bb0** data;      // 0x2c0
    char pad2c8[8];
    uint32_t size;              // 0x2d0

    Form_140517bb0** begin() { return size == 0 ? 0 : data; }
    Form_140517bb0** end() { return size == 0 ? 0 : data + size; }
};

extern FormList_140517bb0* DAT_1458cf080;
extern void* DAT_145aa4388;
extern void* DAT_1458e0ae0;

bool FUN_140e10890(void* player, Form_140517bb0* form);
void FUN_141262e90(void* console, const char* fmt, uint32_t value);

bool FUN_140517bb0()
{
    uint32_t added = 0;
    FormList_140517bb0* list = DAT_1458cf080;
    Form_140517bb0** it = list->begin();
    Form_140517bb0** last = list->end();
    for (; it != last; ++it)
    {
        Form_140517bb0* form = *it;
        if (form)
        {
            uint32_t status = form->GetStatus();
            if ((status & ~3u) == 0 && status != 1 && FUN_140e10890(DAT_145aa4388, form))
                ++added;
        }
    }
    FUN_141262e90(DAT_1458e0ae0, "%u spells added to Player Character", added);
    return true;
}
}   // namespace f4m_140517bb0

// @f4 0x140517c70
namespace f4m_140517c70 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// The in-game console's message log.
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* DAT_1458e0ae0;  // the console log singleton
extern bool DAT_1459db488;         // whether the conversation statistics overlay is shown

// src: STRING "ToggleConversations" (short name "TCONV", help "Toggle conversation stats"), opcode 0x161;
// this is the command's execute function.
// Shows or hides the conversation statistics and reports the new state on the console.
bool FUN_140517c70(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                   TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                   uint32_t& offset)
{
    DAT_1459db488 = !DAT_1459db488;
    DAT_1458e0ae0->FUN_141262e90("Conversation stats %s", DAT_1459db488 ? "shown." : "hidden.");
    return true;
}
}   // namespace f4m_140517c70

// @f4 0x140517cc0
namespace f4m_140517cc0 {
// Always true (a trivial override).
bool FUN_140517cc0()
{
    return true;
}
}   // namespace f4m_140517cc0

// @f4 0x140517cd0
namespace f4m_140517cd0 {
extern void* DAT_1458e0ae0;
extern const char DAT_142c9c660[];
void FUN_141262e90(void*, const char*);

bool FUN_140517cd0()
{
    FUN_141262e90(DAT_1458e0ae0, DAT_142c9c660);
    return true;
}
}   // namespace f4m_140517cd0

// @f4 0x140517d00
namespace f4m_140517d00 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// The in-game console's message log.
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* DAT_1458e0ae0;  // the console log singleton

bool FUN_14007b8b0();            // whether the magic statistics overlay is shown
void FUN_14007b8a0(bool value);  // sets it

// src: STRING "ToggleMagicStats" (short name "TMS"), opcode 0x11a; this is the command's execute function.
// Shows or hides the magic statistics and reports the new state on the console.
bool FUN_140517d00(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                   TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                   uint32_t& offset)
{
    FUN_14007b8a0(!FUN_14007b8b0());
    ConsoleLog* console = DAT_1458e0ae0;
    console->FUN_141262e90("Magic stats %s", FUN_14007b8b0() ? "shown." : "hidden.");
    return true;
}
}   // namespace f4m_140517d00

// @f4 0x140517d60
namespace f4m_140517d60 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// The in-game console's message log.
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* DAT_1458e0ae0;  // the console log singleton

bool FUN_140ea3ba0();            // whether god mode is on
void FUN_140ea3b90(bool value);  // sets it

// src: STRING "ToggleGodMode" (short name "TGM", help "Toggle God mode"), opcode 0x15d; this is the command's execute function.
// Turns god mode on or off and reports the new state on the console.
bool FUN_140517d60(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                   TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                   uint32_t& offset)
{
    FUN_140ea3b90(!FUN_140ea3ba0());
    ConsoleLog* console = DAT_1458e0ae0;
    console->FUN_141262e90("God Mode %s", FUN_140ea3ba0() ? "enabled." : "disabled.");
    return true;
}
}   // namespace f4m_140517d60

// @f4 0x140517dc0
namespace f4m_140517dc0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// The in-game console's message log.
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* DAT_1458e0ae0;  // the console log singleton

bool FUN_140ea3c00();            // whether immortal mode is on
void FUN_140ea3bf0(bool value);  // sets it

// src: STRING "ToggleImmortalMode" (short name "TIM", help "Toggle Immortal mode"), opcode 0x24c; this is the command's execute function.
// Turns immortal mode on or off and reports the new state on the console.
bool FUN_140517dc0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                   TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                   uint32_t& offset)
{
    FUN_140ea3bf0(!FUN_140ea3c00());
    ConsoleLog* console = DAT_1458e0ae0;
    console->FUN_141262e90("Immortal Mode %s", FUN_140ea3c00() ? "enabled." : "disabled.");
    return true;
}
}   // namespace f4m_140517dc0

// @f4 0x140517e20
namespace f4m_140517e20 {
// Always true (a trivial override).
bool FUN_140517e20()
{
    return true;
}
}   // namespace f4m_140517e20

// @f4 0x140517e30
namespace f4m_140517e30 {
class ActorMode140517e30
{
public:
    char unk000[0x354];
    uint32_t mode;  // 354
};

ActorMode140517e30* FUN_140d73a00(Actor* actor);
void FUN_141d99080(ActorMode140517e30* target, uint32_t mode);

// src: reasoned name (toggles the reference actor's mode between 0 and 1, leaving other modes as they are)
bool ToggleActorMode(void* context, void* arguments, TESObjectREFR* ref)
{
    if (ref) {
        Actor* actor = dynamic_cast<Actor*>(ref);
        if (actor) {
            ActorMode140517e30* target = FUN_140d73a00(actor);
            if (target) {
                uint32_t mode = target->mode;
                if (mode == 0)
                    mode = 1;
                else if (mode == 1)
                    mode = 0;
                FUN_141d99080(target, mode);
            }
        }
    }
    return true;
}
}   // namespace f4m_140517e30

// @f4 0x140517ec0
namespace f4m_140517ec0 {
// Always true (a trivial override).
bool FUN_140517ec0()
{
    return true;
}
}   // namespace f4m_140517ec0

// @f4 0x140517ed0
namespace f4m_140517ed0 {
// Always true (a trivial override).
bool FUN_140517ed0()
{
    return true;
}
}   // namespace f4m_140517ed0

// @f4 0x140517ee0
namespace f4m_140517ee0 {
// Always true (a trivial override).
bool FUN_140517ee0()
{
    return true;
}
}   // namespace f4m_140517ee0

// @f4 0x140517ef0
namespace f4m_140517ef0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// src: reasoned name (public name of the game's world manager singleton).
class TES {
public:
    void FUN_1400f9840(const char* fileName);  // saves the current Havok world to a file
};

extern TES* DAT_145aa4288;  // the world manager

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SaveWorld" (help "Save hkWorld <filename>"), opcode 0x17b; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Saves the current Havok world under the given file name.
bool Cmd_SaveWorld_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                           TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                           uint32_t& offset)
{
    char fileName[512];
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, fileName)) {
        return false;
    }
    DAT_145aa4288->FUN_1400f9840(fileName);
    return true;
}
}   // namespace f4m_140517ef0

// @f4 0x140517f60
namespace f4m_140517f60 {
// src: PC_PDB_2019 0x140517f60
// Script::ToggleBordersFunction (Shared/TESForms/Gameplay/TESScriptFunctions_Console.cpp): the "tb" console
// command. It flips the land-border flag, tells the world about the new state and prints the result.

// The engine keeps the "echo console command results" switch in a thread-local byte (its .tls offset is 0x830).
extern "C" __declspec(thread) bool g_146a8c830;

// Land borders are on or off for everybody; the console command prints which way it went.
extern bool DAT_1459da1d0;

// The singleton of the TES (world) manager and of the console log.
class TES;
extern TES* DAT_145aa4288;
class ConsoleLog;
extern ConsoleLog* DAT_1458e0ae0;

class TESObjectREFR;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// The world manager: the console command asks it to show or hide the land borders.
class TES {
public:
    uint8_t unk00[0x58];
    void* pUnk58;   // 0x58

    void ShowLandBorders(bool abShow);
};

// The console log takes printf-style lines from the console commands.
class ConsoleLog {
public:
    void PrintLine(const char* apFormat, ...);
};

class Script {
public:
    static bool ToggleBordersFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                      TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                      ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);
};

bool Script::ToggleBordersFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                   TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                   ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    bool bShow = DAT_1459da1d0 ^ 1;
    TES* pTES = DAT_145aa4288;
    if (pTES->pUnk58)
    {
        DAT_1459da1d0 = bShow;
    }
    else
    {
        DAT_1459da1d0 = bShow;
        pTES->ShowLandBorders(bShow);
    }

    if (g_146a8c830)
        DAT_1458e0ae0->PrintLine("Borders -> %s", DAT_1459da1d0 ? "On" : "Off");

    return true;
}
}   // namespace f4m_140517f60

// @f4 0x140517ff0
namespace f4m_140517ff0 {
uint64_t FUN_140ae5bb0(bool);
uint64_t FUN_141262e90(uint64_t, uint64_t, uint64_t);

extern uint64_t DAT_1458d0898;
extern __declspec(thread) uint8_t DAT_146a8c830;
extern unsigned char DAT_142c9a4a0[];
extern unsigned char DAT_142c9a4a4[];
extern unsigned char DAT_142c9c6a0[];
extern uint64_t DAT_1458e0ae0;

uint8_t FUN_140517ff0()
{
    const uint64_t value41 = DAT_1458d0898;
    const uint8_t value111 = *reinterpret_cast<const uint8_t*>(value41 + 0x248);
    *reinterpret_cast<uint8_t*>(value41 + 0x248) = static_cast<uint8_t>(value111 == 0);
    const uint64_t value271 = DAT_1458d0898;
    const uint8_t value341 = *reinterpret_cast<const uint8_t*>(value271 + 0x248);
    FUN_140ae5bb0(value341 == 0);
    const uint8_t value731 = DAT_146a8c830;
    if (!(value731 == 0)) {
        const uint64_t value791 = DAT_1458d0898;
        const uint8_t value1001 = *reinterpret_cast<const uint8_t*>(value791 + 0x248);
        const uint64_t value1181 = DAT_1458e0ae0;
        FUN_141262e90(value1181, reinterpret_cast<uintptr_t>(DAT_142c9c6a0), (value1001 != 0) ? reinterpret_cast<uintptr_t>(DAT_142c9a4a0) : reinterpret_cast<uintptr_t>(DAT_142c9a4a4));
    }
    return 1;
}
}   // namespace f4m_140517ff0
