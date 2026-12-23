// src/f4staging/f4blk_140c00000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140c02020
namespace f4m_140c02020 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140c02020(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c02020

// @f4 0x140c02040
namespace f4m_140c02040 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void FUN_140004050(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140c02040(EventSink* sink)
{
    FUN_140004050(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140c02040

// @f4 0x140c02090
namespace f4m_140c02090 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c02090(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140c02090

// @f4 0x140c020e0
namespace f4m_140c020e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c020e0(ManagedObject* const& object)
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
}   // namespace f4m_140c020e0

// @f4 0x140c02140
namespace f4m_140c02140 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c02140 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c02140 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c02140* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry140c02140* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140c02140(void* context, Entry140c02140** item)
{
    EntryManager140c02140* manager = DAT_1458cd0a0;
    Entry140c02140* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c02140

// @f4 0x140c02190
namespace f4m_140c02190 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c02190(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140c02190

// @f4 0x140c02c10
namespace f4m_140c02c10 {
struct Ref_140c02c10 {
    virtual ~Ref_140c02c10() {}
    volatile long refCount;
    uint32_t unk0c;
    uint64_t val;

    void DecRef() {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }
};

struct A1_140c02c10 {
    uint64_t unk00;
    Ref_140c02c10* ref;
};

struct A3_140c02c10 {
    virtual void V0() {}
    virtual bool V1(uint32_t, void*) { return false; }
    virtual void V2() {}
    virtual void V3() {}
    virtual void V4() {}
    virtual void V5() {}
    virtual void* V6() { return 0; }
    virtual void* V7(uint32_t, void*) { return 0; }
};

struct A4_140c02c10 {
    virtual void V0() {}
    virtual void V1() {}
    virtual void V2() {}
    virtual void V3() {}
    virtual void V4() {}
    virtual void V5() {}
    virtual void V6() {}
    virtual void V7() {}
    virtual void V8() {}
    virtual void V9() {}
    virtual void V10() {}
    virtual void V11() {}
    virtual bool V12(void*, uint32_t*) { return false; }
    virtual void V13() {}
    virtual void V14() {}
    virtual void V15() {}
    virtual void V16() {}
    virtual void V17() {}
    virtual void V18() {}
    virtual void V19() {}
    virtual void V20() {}
    virtual void V21() {}
    virtual void V22() {}
    virtual void V23() {}
    virtual void V24() {}
    virtual void V25() {}
    virtual void V26() {}
    virtual void V27() {}
    virtual void V28() {}
    virtual void V29() {}
    virtual void V30() {}
    virtual void V31() {}
    virtual void V32() {}
    virtual void V33() {}
    virtual void V34() {}
    virtual void V35() {}
    virtual void V36() {}
    virtual void V37() {}
    virtual void V38() {}
    virtual void V39() {}
    virtual void V40() {}
    virtual void V41() {}
    virtual void V42() {}
    virtual void V43() {}
    virtual void V44() {}
    virtual void V45() {}
    virtual void V46() {}
    virtual void V47() {}
    virtual void V48() {}
    virtual void V49() {}
    virtual void V50() {}
    virtual void V51() {}
    virtual void V52() {}
    virtual void* V53() { return 0; }
};

extern void FUN_1426e3bc0(void* obj, A1_140c02c10** a1, void* p);

void FUN_140c02c10(A1_140c02c10** a1, void* a2, A3_140c02c10* a3, A4_140c02c10* a4) {
    Ref_140c02c10* sp = 0;
    uint32_t tmp = 0;
    if ((*a1)->ref) {
        sp = (*a1)->ref;
        _InterlockedIncrement(&sp->refCount);
    }
    if (a4->V12(&sp->val, &tmp)) {
        void* p = a3->V7(0x6b, a2);
        if (a3->V1(tmp, p) || p == a3->V6()) {
            FUN_1426e3bc0(a4->V53(), a1, p);
        }
    }
    if (sp) {
        sp->DecRef();
    }
}
}   // namespace f4m_140c02c10

// @f4 0x140c02d00
namespace f4m_140c02d00 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140c02d00(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* value2 = *reinterpret_cast<char**>(value1);
    char* value3 = *reinterpret_cast<char**>((value2 + 0x50));
    uint8_t result4 = (*reinterpret_cast<uint8_t (***)(char*, char*, uint32_t)>((value2 + 0x50)))[1]((value2 + 0x50), arg1, 0);
    if (result4 != 0) {
        char* value5 = *reinterpret_cast<char**>((arg0 + 0x8));
        *reinterpret_cast<uint8_t*>(value5) = 1;
    }
    char* value7 = *reinterpret_cast<char**>((arg0 + 0x8));
    uint8_t value8 = *reinterpret_cast<uint8_t*>(value7);
    bool value9 = value8 == 0;
    return value9;
}
}   // namespace f4m_140c02d00

// @f4 0x140c02d60
namespace f4m_140c02d60 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140c02d60(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* value2 = *reinterpret_cast<char**>(value1);
    char* value3 = *reinterpret_cast<char**>((value2 + 0x50));
    uint8_t result4 = (*reinterpret_cast<uint8_t (***)(char*, char*, uint32_t)>((value2 + 0x50)))[1]((value2 + 0x50), arg1, 0);
    if (result4 != 0) {
        char* value5 = *reinterpret_cast<char**>((arg0 + 0x8));
        *reinterpret_cast<uint8_t*>(value5) = 1;
    }
    char* value7 = *reinterpret_cast<char**>((arg0 + 0x8));
    uint8_t value8 = *reinterpret_cast<uint8_t*>(value7);
    bool value9 = value8 == 0;
    return value9;
}
}   // namespace f4m_140c02d60

// @f4 0x140c02fa0
namespace f4m_140c02fa0 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140c02fa0(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* value2 = *reinterpret_cast<char**>(value1);
    char* value3 = *reinterpret_cast<char**>((value2 + 0x50));
    uint8_t result4 = (*reinterpret_cast<uint8_t (***)(char*, char*, uint32_t)>((value2 + 0x50)))[1]((value2 + 0x50), arg1, 0);
    if (result4 != 0) {
        char* value5 = *reinterpret_cast<char**>((arg0 + 0x8));
        *reinterpret_cast<uint8_t*>(value5) = 1;
    }
    char* value7 = *reinterpret_cast<char**>((arg0 + 0x8));
    uint8_t value8 = *reinterpret_cast<uint8_t*>(value7);
    bool value9 = value8 == 0;
    return value9;
}
}   // namespace f4m_140c02fa0
