// src/f4staging/f4blk_1409e0000_a_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "TESForm.h"

// @f4 0x1409ea780
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1409ea780 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class TESBoundObject : public TESForm {};
void FUN_141b109b0(void*);
void FUN_141b10c00(void*);
bool FUN_1400804c0(void*, uint8_t);
struct WriteGuard {
    void* held;
    WriteGuard(void* lock) : held(lock) { FUN_141b109b0(held); }
    ~WriteGuard() { if (held) FUN_141b10c00(held); }
};
struct ExtraDataList {
    void remove(uint8_t kind) { WriteGuard guard(lock()); FUN_1400804c0(entries(), kind); }
    void* entries() { return (uint8_t*)this + 8; }
    void* lock() { return (uint8_t*)this + 0x20; }
};
struct Actor {
    TESBoundObject* object() { return *(TESBoundObject**)((uint8_t*)this + 0xe0); }
    ExtraDataList* extra() { return *(ExtraDataList**)((uint8_t*)this + 0x100); }
};
struct FormList : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    TESForm** begin() const { return empty() ? 0 : static_cast<TESForm**>(data); }
    TESForm** end() const { return empty() ? 0 : static_cast<TESForm**>(data) + size; }
};
struct InstanceData {
    FormList* items() { return *(FormList**)((uint8_t*)this + 0x10); }
};
template<class T> struct BSScrapArray : BSScrapArrayAllocator, BSTArrayBase {
    ~BSScrapArray() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
    T* appendSlot() {
        uint32_t index = AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), capacity, sizeof(T));
        if (index != 0xffffffffu) {
            T* slot = static_cast<T*>(data) + index;
            return slot;
        }
        return 0;
    }
};
typedef BSScrapArray<TESBoundObject*> ItemArray;
struct Visitor {
    TESForm** item;
    ItemArray* array;
    bool* found;
};
extern uint8_t DAT_143759af8[];
extern uint8_t DAT_145a5f8a7;
extern uint8_t DAT_145a5f8db;
extern void* DAT_145a5f988;
extern void* DAT_145a5f990;
extern uint32_t DAT_145a5f998;
extern void* DAT_145a5f9a0;
bool FUN_1400804c0(void*, uint8_t);
InstanceData* FUN_14008a260(ExtraDataList*, TESBoundObject*, bool);
InstanceData* FUN_14008a430(ExtraDataList*);
bool FUN_14014f2a0(const TESForm*);
void FUN_1403fd150(Actor*);
void FUN_1409ea9d0(Actor&);
bool FUN_1409ed760(const Actor&);
void FUN_1409ef290(ItemArray*, Actor**);
void FUN_1409f0190(void*, Visitor**);
void FUN_141b109b0(void*);
void FUN_141b10c00(void*);
void FUN_141b14580(void*, void*);

void FUN_1409ea780(Actor& arRobot) {
    bool hadOrderHint = FUN_1409ed760(arRobot);
    FUN_1409ea9d0(arRobot);
    arRobot.extra()->remove(0xba);
    FUN_14008a260(arRobot.extra(), arRobot.object(), true);
    FUN_1403fd150(&arRobot);
    InstanceData* instance = FUN_14008a430(arRobot.extra());
    if (!instance || !instance->items()) return;
    FormList* list = instance->items();
    ItemArray forcedInvItemA;
    for (TESForm* item : *list) {
        if (item && FUN_14014f2a0(item)) {
            bool found = false;
            if (item->cFormType == 0x2b) {
                Visitor visit = { &item, &forcedInvItemA, &found };
                Visitor* visitor = &visit;
                FUN_1409f0190(DAT_143759af8, &visitor);
                if (found) continue;
            }
            TESBoundObject** slot = forcedInvItemA.appendSlot();
            if (slot) *slot = static_cast<TESBoundObject*>(item);
        }
    }
    {
        Actor* actor = &arRobot;
        FUN_1409ef290(&forcedInvItemA, &actor);
    }
    if (hadOrderHint != FUN_1409ed760(arRobot)) {
        DAT_145a5f8db = 1;
        FUN_141b14580(DAT_145a5f990, DAT_145a5f988);
        DAT_145a5f988 = 0;
        DAT_145a5f990 = 0;
        DAT_145a5f998 = 0;
        DAT_145a5f9a0 = 0;
        DAT_145a5f8a7 = 0;
    }
}
}   // namespace f4m_1409ea780
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
