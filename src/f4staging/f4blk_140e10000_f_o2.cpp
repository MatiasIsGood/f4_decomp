// src/f4staging/f4blk_140e10000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <atomic>
#include "BaseFormComponent.h"
#include <intrin.h>

// @f4 0x140e1f180
namespace f4m_140e1f180 {
// Each element is tested against two values carried by the caller's context.
int FUN_140e1f8e0(void* element, void* first, void* second);

struct MatchContext {
    void* first;
    void* second;
};

struct PointerList {
    void** entries;
    uint64_t allocator;
    uint32_t count;

    void** begin() const { return count == 0 ? 0 : entries; }
    void** end() const { return count == 0 ? 0 : entries + count; }
};

// Returns the failing test result, or 1 when every entry passed.
int FUN_140e1f180(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = FUN_140e1f8e0(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140e1f180

// @f4 0x140e1f200
namespace f4m_140e1f200 {
class EquippedItem { public: char data[0x28]; };

class PlayerCharacter
{
public:
    void AddLastOneHandItem(const EquippedItem& item);
};
extern PlayerCharacter* DAT_145aa4388;

struct ScrapArray
{
    void* heap;
    EquippedItem* data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;

    EquippedItem* begin() { return size == 0 ? 0 : data; }
    EquippedItem* end() { return size == 0 ? 0 : data + size; }
};

struct ForEachFunctor {};

// src: PC_PDB_2019 0x140e1f200
int FUN_140e1f200(ScrapArray* arr, const ForEachFunctor& functor)
{
    EquippedItem* it = arr->begin();
    EquippedItem* last = arr->end();
    for (; it != last; ++it)
        DAT_145aa4388->AddLastOneHandItem(*it);
    return 1;
}
}   // namespace f4m_140e1f200

// @f4 0x140e1f260
namespace f4m_140e1f260 {
// addr: 0x140e1f260
// src: reasoned from PC_PDB_2019 0x140e1f260

class TESForm_140e1f260;
class TBO_InstanceData_140e1f260;
class BGSEquipSlot_140e1f260;

enum ForEachResult_140e1f260 {
    kStop_140e1f260 = 0,
    kContinue_140e1f260 = 1
};

struct BGSObjectInstance_140e1f260 {
    bool operator==(const BGSObjectInstance_140e1f260& arRhs) const {
        return pObject == arRhs.pObject && pInstanceData == arRhs.pInstanceData;
    }

    TESForm_140e1f260* pObject;                   // +0x00
    TBO_InstanceData_140e1f260* pInstanceData;    // +0x08
};

struct EquippedItem_140e1f260 {
    BGSObjectInstance_140e1f260 item;             // +0x00
    const BGSEquipSlot_140e1f260* pEquipSlot;     // +0x10
    char rest[0x10];                              // +0x18
};

// Records the equip slot of the entry holding the wanted item. An entry also
// counts when the wanted item carries no instance data and the base object agrees.
struct SlotFinder_140e1f260 {
    ForEachResult_140e1f260 operator()(EquippedItem_140e1f260& arEntry) const {
        if (rWanted == arEntry.item)
            rpSlot = arEntry.pEquipSlot;
        else if (!rWanted.pInstanceData && arEntry.item.pObject == rWanted.pObject)
            rpSlot = arEntry.pEquipSlot;
        return kContinue_140e1f260;
    }

    const BGSObjectInstance_140e1f260& rWanted;   // +0x00
    const BGSEquipSlot_140e1f260*& rpSlot;        // +0x08
};

class BSTArray_140e1f260 {
public:
    // ForEach
    ForEachResult_140e1f260 FUN_140e1f260(SlotFinder_140e1f260& arFunctor);

private:
    EquippedItem_140e1f260* pData;                // +0x00
    unsigned int uiCapacity;                      // +0x08
    unsigned int uiPad;                           // +0x0c
    unsigned int uiSize;                          // +0x10
};

ForEachResult_140e1f260 BSTArray_140e1f260::FUN_140e1f260(SlotFinder_140e1f260& arFunctor)
{
    EquippedItem_140e1f260* pIter;
    EquippedItem_140e1f260* pEnd;
    if (uiSize == 0) pIter = 0; else pIter = pData;
    if (uiSize == 0) pEnd = 0; else pEnd = pData + uiSize;
    for (; pIter != pEnd; ++pIter)
        arFunctor(*pIter);
    return kContinue_140e1f260;
}
}   // namespace f4m_140e1f260

// @f4 0x140e1f2d0
namespace f4m_140e1f2d0 {
struct BGSObjectInstance_140e1d4d0
{
    int unused;
};

struct Entry_140e1f2d0
{
    void* object;
    uint8_t pad8[0x8];
    void* slot;
    uint8_t pad18[0x8];
    uint64_t pad;
};

struct Functor_140e1f2d0
{
    void* actor;
    void** spell;
    bool* flag;
};

struct Array_140e1f2d0
{
    void* heap;
    Entry_140e1f2d0* data;
    uint32_t capacity;
    uint8_t pad14[0x4];
    uint32_t count;

    Entry_140e1f2d0* begin() const
    {
        return !count ? 0 : data;
    }

    Entry_140e1f2d0* end() const
    {
        if (!count)
            return 0;
        return data + count;
    }

    int FUN_140e1f2d0(const Functor_140e1f2d0& functor) const;
};

extern "C" void FUN_140e1c270(void* actor, void* spell, void* object, const void* slot);
extern "C" bool FUN_140e1c0b0(void* actor, void* spell, const BGSObjectInstance_140e1d4d0& item, uint32_t arg4, const void* slot, uint32_t arg6, bool flag, bool arg8, bool arg9, bool arg10, const void* arg11);

int Array_140e1f2d0::FUN_140e1f2d0(const Functor_140e1f2d0& functor) const
{
    Entry_140e1f2d0* it = this->begin();
    Entry_140e1f2d0* end = this->end();
    for (; it != end; ++it)
    {
        bool* flagSlot = functor.flag;
        void* actor = functor.actor;
        bool flag = *flagSlot;
        void* spell = *functor.spell;
        if (spell != 0)
        {
            void* object = it->object;
            if (*(uint8_t*)((uint8_t*)object + 0x1a) == 0x19)
            {
                FUN_140e1c270(actor, spell, object, it->slot);
            }
            else
            {
                void* slot = it->slot;
                FUN_140e1c0b0(actor, spell, *(BGSObjectInstance_140e1d4d0*)it, 0xffffffff, slot, 0xffffffff, flag, true, false, false, 0);
            }
        }
    }
    return 1;
}
}   // namespace f4m_140e1f2d0

// @f4 0x140e1f3a0
namespace f4m_140e1f3a0 {
// Each element is tested against two values carried by the caller's context.
int FUN_140e1fab0(void* element, void* first, void* second);

struct MatchContext {
    void* first;
    void* second;
};

struct PointerList {
    void** entries;
    uint64_t allocator;
    uint32_t count;

    void** begin() const { return count == 0 ? 0 : entries; }
    void** end() const { return count == 0 ? 0 : entries + count; }
};

// Returns the failing test result, or 1 when every entry passed.
int FUN_140e1f3a0(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = FUN_140e1fab0(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140e1f3a0

// @f4 0x140e1f420
namespace f4m_140e1f420 {
struct Item
{
    uint8_t data[0x28];
};

struct ItemList
{
    uint64_t pad0;
    Item* items;                // 0x08
    uint32_t capacity;          // 0x10
    uint32_t pad14;
    uint32_t size;              // 0x18

    Item* begin() { return size == 0 ? 0 : items; }
    Item* end() { return size == 0 ? 0 : items + size; }
};

struct Manager;
extern Manager* DAT_145aa4388;

void FUN_140effa60(Manager* mgr, Item* item);

int FUN_140e1f420(ItemList* list)
{
    Item* it = list->begin();
    Item* last = list->end();
    for (; it != last; ++it)
        FUN_140effa60(DAT_145aa4388, it);
    return 1;
}
}   // namespace f4m_140e1f420

// @f4 0x140e1f480
namespace f4m_140e1f480 {
// Each element is tested against two values carried by the caller's context.
int FUN_140e1f9b0(void* element, void* first, void* second);

struct MatchContext {
    void* first;
    void* second;
};

struct PointerList {
    void** entries;
    uint64_t allocator;
    uint32_t count;

    void** begin() const { return count == 0 ? 0 : entries; }
    void** end() const { return count == 0 ? 0 : entries + count; }
};

// Returns the failing test result, or 1 when every entry passed.
int FUN_140e1f480(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = FUN_140e1f9b0(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140e1f480

// @f4 0x140e1f500
namespace f4m_140e1f500 {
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
extern int FUN_140e20840(void* context, Element* element);

inline int Visit(Element* element, void** context) {
    if (FUN_1401a6c20(element, 0)) {
        return FUN_140e20840(*context, element);
    }
    return 1;
}

// Visits each element; stops at the first result other than 1.
int FUN_140e1f500(ElementList* list, void** context) {
    int result = 1;
    for (Element& element : *list) {
        result = Visit(&element, context);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_140e1f500

// @f4 0x140e1f590
namespace f4m_140e1f590 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock140e1f590 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock140e1f590* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock140e1f590* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard140e1f590 {
    explicit ReadLockGuard140e1f590(ReadWriteLock140e1f590* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard140e1f590() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock140e1f590* lock;
};

struct Collection140e1f590 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock140e1f590 lock;  // 78

    void FUN_140e1f590(void* argument);
};
// Work on the items with `argument`.
void FUN_140e1f500(void* items, void* argument) throw();

// Run FUN_140e1f500 on the items under the read lock.
void Collection140e1f590::FUN_140e1f590(void* argument)
{
    ReadLockGuard140e1f590 guard(&lock);
    FUN_140e1f500(items, argument);
}
}   // namespace f4m_140e1f590

// @f4 0x140e1f5e0
namespace f4m_140e1f5e0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x8];
    void* m8;
    uint8_t pad10[0x8];
    int m18;
};

struct Object2
{
    Object3* m0;
    Object5* m8;
};

struct Object3
{
    unsigned char m0;
};

struct Object4
{
    uint8_t pad0[0x10];
    void* m10;
};

struct Object5
{
    void* m0;
};

extern "C" unsigned char FUN_1403fb640(void*, void*, void*);

int FUN_140e1f5e0(Object* apArg1, Object2* apArg2)
{
    void* value;
    if (apArg1->m18 == 0)
    {
        value = 0;
    }
    else
    {
        value = apArg1->m8;
    }
    void* value3;
    if (apArg1->m18 == 0)
    {
        value3 = 0;
    }
    else
    {
        value3 = (uint8_t*)apArg1->m8 + (((unsigned __int64)(unsigned int)apArg1->m18) * 5) * 8;
    }
    int result = 1;
    if ((void*)value != (void*)value3)
    {
        Object4* cur = (Object4*)value;
        do
        {
            int value5;
            if (apArg2->m0->m0 != 0 && (FUN_1403fb640(apArg2->m8->m0, cur, cur->m10)) != 0)
            {
                value5 = 1;
            }
            else
            {
                value5 = 0;
            }
            apArg2->m0->m0 = (unsigned char)value5;
            result = (apArg2->m0->m0 != 0);
            if (result != 1)
            {
                break;
            }
            cur = (Object4*)((uint8_t*)cur + 0x28);
        } while (((void*)(cur)) != (void*)value3);
    }
    return result;
}
}   // namespace f4m_140e1f5e0

// @f4 0x140e1f690
namespace f4m_140e1f690 {
struct Element_140e1f690
{
    char pad00[0x10];
    void* value;                // 0x10
    char pad18[0x10];
};

bool FUN_1403fb640(void* context, Element_140e1f690* element, void* value);

struct AllVisitor_140e1f690
{
    bool* result;               // 0x00
    void** context;             // 0x08

    int operator()(Element_140e1f690& element)
    {
        *result = *result && FUN_1403fb640(*context, &element, element.value);
        return *result ? 1 : 0;
    }
};

struct ElementArray_140e1f690
{
    char pad00[0x8];
    Element_140e1f690* data;    // 0x08
    uint32_t capacity;          // 0x10
    uint32_t pad14;
    uint32_t size;              // 0x18

    Element_140e1f690* begin() { return size == 0 ? 0 : data; }
    Element_140e1f690* end() { return size == 0 ? 0 : data + size; }

    int FUN_140e1f690(AllVisitor_140e1f690& visit);
};

// ForEach for the all-of visitor (the result flag stays true while FUN_1403fb640 accepts every element):
// stops at the first visitor result other than 1 and returns it.
int ElementArray_140e1f690::FUN_140e1f690(AllVisitor_140e1f690& visit)
{
    Element_140e1f690* it = begin();
    Element_140e1f690* last = end();
    int result = 1;
    for (; it != last; ++it)
    {
        result = visit(*it);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140e1f690

// @f4 0x140e1f740
namespace f4m_140e1f740 {
// src: PC_PDB_2019 0x140e1f740
struct TESObjectREFR;
struct EquippedItem { char instance[0x10]; const void* slot; char pad[0x10]; };
struct EquipArray { void* pad; EquippedItem* data; char pad2[8]; unsigned int size; };
struct Holder { TESObjectREFR* ref; };
struct Lambda { Holder* h; };
bool FUN_1403fb640(TESObjectREFR* self, const void* inst, const void* slot);
int FUN_140e1f740(EquipArray* arr, const Lambda* f) {
    EquippedItem* it;
    EquippedItem* end;
    if (arr->size == 0) it = 0; else it = arr->data;
    if (arr->size == 0) end = 0; else end = arr->data + arr->size;
    int r = 1;
    for (; it != end; ++it) {
        r = FUN_1403fb640(f->h->ref, it, it->slot) ? 1 : 0;
        if (r != 1) break;
    }
    return r;
}
}   // namespace f4m_140e1f740

// @f4 0x140e1f7d0
namespace f4m_140e1f7d0 {
bool HasIndexedStackActivity(const void* stack, uint32_t index);

struct Elem_140e1f7d0 {
    void* key;
    void* extra;
};

struct Target_140e1f7d0 {
    virtual void v0() {}
    virtual void v1() {}
    virtual void v2() {}
    virtual void v3() {}
    virtual void v4() {}
    virtual void v5() {}
    virtual void v6() {}
    virtual void v7() {}
    virtual void v8() {}
    virtual void v9() {}
    virtual void v10() {}
    virtual void v11() {}
    virtual void v12() {}
    virtual void v13() {}
    virtual void v14() {}
    virtual void v15() {}
    virtual void v16() {}
    virtual void v17() {}
    virtual void v18() {}
    virtual void v19() {}
    virtual void v20() {}
    virtual void v21() {}
    virtual void v22() {}
    virtual void v23() {}
    virtual void v24() {}
    virtual void v25() {}
    virtual void v26() {}
    virtual void v27() {}
    virtual void v28() {}
    virtual void v29() {}
    virtual void v30() {}
    virtual void v31() {}
    virtual void v32() {}
    virtual void v33() {}
    virtual void v34() {}
    virtual void v35() {}
    virtual void v36() {}
    virtual void v37() {}
    virtual void v38() {}
    virtual void v39() {}
    virtual void v40() {}
    virtual void v41() {}
    virtual void v42() {}
    virtual void v43() {}
    virtual void v44() {}
    virtual void v45() {}
    virtual void v46() {}
    virtual void v47() {}
    virtual void v48() {}
    virtual void v49() {}
    virtual void v50() {}
    virtual void v51() {}
    virtual void v52() {}
    virtual void v53() {}
    virtual void v54() {}
    virtual void v55() {}
    virtual void v56() {}
    virtual void v57() {}
    virtual void v58() {}
    virtual void v59() {}
    virtual void v60() {}
    virtual void v61() {}
    virtual void v62() {}
    virtual void v63() {}
    virtual void v64() {}
    virtual void v65() {}
    virtual void v66() {}
    virtual void v67() {}
    virtual void v68() {}
    virtual void v69() {}
    virtual void v70() {}
    virtual void v71() {}
    virtual void v72() {}
    virtual void v73() {}
    virtual void v74() {}
    virtual void v75() {}
    virtual void v76() {}
    virtual void v77() {}
    virtual void v78() {}
    virtual void v79() {}
    virtual void v80() {}
    virtual void v81() {}
    virtual void v82() {}
    virtual void v83() {}
    virtual void v84() {}
    virtual void v85() {}
    virtual void v86() {}
    virtual void v87() {}
    virtual void v88() {}
    virtual void v89() {}
    virtual void v90() {}
    virtual void v91() {}
    virtual void v92() {}
    virtual void v93() {}
    virtual void v94() {}
    virtual void v95() {}
    virtual void v96() {}
    virtual void v97() {}
    virtual void v98() {}
    virtual void v99() {}
    virtual void v100() {}
    virtual void v101() {}
    virtual void v102() {}
    virtual void v103() {}
    virtual void v104() {}
    virtual void v105() {}
    virtual void v106() {}
    virtual void v107() {}
    virtual void v108() {}
    virtual void v109() {}
    virtual void v110() {}
    virtual void v111() {}
    virtual void v112() {}
    virtual void v113() {}
    virtual void Notify(void* key, uint8_t flag);
};

struct Ctx_140e1f7d0 {
    void** match;
    Target_140e1f7d0** target;
    uint8_t* flag;
};

struct Array_140e1f7d0 {
    Elem_140e1f7d0* data;
    uint32_t pad;
    uint32_t pad2;
    uint32_t size;

    Elem_140e1f7d0* begin() { return size == 0 ? 0 : data; }
    Elem_140e1f7d0* end() { return size == 0 ? 0 : data + size; }

    int FUN_140e1f7d0(Ctx_140e1f7d0* ctx);
};

int Array_140e1f7d0::FUN_140e1f7d0(Ctx_140e1f7d0* ctx)
{
    Elem_140e1f7d0* it = begin();
    Elem_140e1f7d0* last = end();
    int result = 1;
    for (; it != last; ++it) {
        int r = 1;
        if (it->key == *ctx->match && HasIndexedStackActivity(it, 0)) {
            (*ctx->target)->Notify(*ctx->match, *ctx->flag);
            r = 0;
        }
        result = r;
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140e1f7d0

// @f4 0x140e1f890
namespace f4m_140e1f890 {
void FUN_141b10930(BSSpinLock* lock) throw();
void FUN_141b10bf0(BSSpinLock* lock) throw();

struct AutoLock_140e1f890 {
    explicit AutoLock_140e1f890(BSSpinLock* lock) throw() : lock(lock) { FUN_141b10930(lock); }
    ~AutoLock_140e1f890() throw() { if (lock) FUN_141b10bf0(lock); }
    BSSpinLock* lock;
};

struct Inner_140e1f890 {
    void FUN_140e1f7d0(void* arg) throw();
};

struct Owner_140e1f890 {
    void FUN_140e1f890(void* arg);

    char pad00[0x58];
    Inner_140e1f890 inner;      // 0x58
    char pad59[0x78 - 0x58 - 1];
    BSSpinLock lock;            // 0x78
};

void Owner_140e1f890::FUN_140e1f890(void* arg)
{
    AutoLock_140e1f890 guard(&lock);
    inner.FUN_140e1f7d0(arg);
}
}   // namespace f4m_140e1f890

// @f4 0x140e1f8e0
namespace f4m_140e1f8e0 {
struct ItemList;
struct Key;

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ItemList** begin() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data); }
    ItemList** end() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data) + base.size; }
};

struct ItemList {
    void* field_00[4];
    ItemArray entries;
    uint32_t flags;
    uint32_t field_3c;
    Key* key;

    bool IsNotFlagged() const { return ((~(flags >> 1)) & 1) != 0; }
};

// Checks each child recursively until one returns something other than 1.
uint32_t FUN_140e1f8e0(ItemList* list, void* arg, Key** keyRef)
{
    if (list->entries.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (ItemList* item : list->entries) {
                result = FUN_140e1f8e0(item, arg, keyRef);
                if (result != 1)
                    break;
            }
            return result;
        }
        return 1;
    }
    return list->key != *reinterpret_cast<Key**>(*keyRef);
}
}   // namespace f4m_140e1f8e0

// @f4 0x140e1f9b0
namespace f4m_140e1f9b0 {
bool FUN_140ca6ce0(__int64);
unsigned char FUN_140df7870(__int64, __int64);

struct BA_cee7 { struct E { char b[8]; }; E* data; __int64 pad; unsigned int size; E* begin() { return size == 0 ? 0 : data; } E* end() { return size == 0 ? 0 : data + size; } }; int FUN_140e1f9b0(__int64 a0, __int64 a1, __int64 a2)
{
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    unsigned int v1008;
    unsigned int v1009;
    unsigned char v1010;
    __int64 v1011;
    __int64 v1012;
    unsigned int v1013;
    __int64 v1014;
    ;
    __int64 v1016;
    __int64 v1017;
    __int64 v1018;
    unsigned int v1023;
    unsigned int v1032;
    unsigned int v1037;
    __int64 v1041;
    unsigned int v1042;
    __int64 v1043;

    unsigned char v1049;
    __int64 v1058;

    unsigned char v1064;
    unsigned int v1073;
    __int64 v1074;
    __int64 v1076;
    unsigned int v1078;
    unsigned int v1079;
    unsigned char t2;
    ;
    v1005 = (__int64)((__int64)(a2));
    v1006 = (__int64)((__int64)(a1));
    v1007 = (__int64)((__int64)(a0));
    if ((int)*(int*)((char*)((__int64)(a0)) + 48) != (int)0) {
        v1008 = (unsigned int)(*(int*)((char*)((__int64)(a0)) + 56));
        v1009 = (unsigned int)(v1008 >> (int)1);
        v1010 = (unsigned char)(~(unsigned char)(v1009));
        t2 = (unsigned char)(v1010 & (unsigned char)1);
        if (t2 != (unsigned char)0) {
            v1011 = (unsigned int)(*(int*)((char*)((__int64)(a0)) + 48));
            ;
            v1013 = (unsigned int)((int)1);
            ;
            v1014 = (__int64)(((BA_cee7*)((char*)((__int64)(a0)) + 32))->begin()); v1012 = (__int64)(((BA_cee7*)((char*)((__int64)(a0)) + 32))->end());
            ;
            ;
            ;
            ;
            ;
            ;
            if (v1014 != v1012) {
                L140e1fa10:;
                v1016 = (__int64)(*(__int64*)((char*)(v1014)));
                v1017 = (__int64)(v1005);
                v1018 = (__int64)(v1006);
                v1023 = (int)FUN_140e1f9b0((__int64)(v1016), (__int64)(v1018), (__int64)(v1017));
                v1013 = (unsigned int)(v1023);
                if (v1023 == (unsigned int)1) {
                    v1014 = (__int64)(v1014 + (__int64)8);
                    if (v1014 != v1012) goto L140e1fa10;
                }
            }
            v1032 = (unsigned int)(v1013);
            return (int)((int)(v1032));
        }
        v1037 = (unsigned int)((int)1);
        return (int)((int)(v1037));
    }
    v1041 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 64));
    v1042 = (unsigned int)((unsigned int)0);
    if (v1041 != (__int64)0) {
        v1043 = (__int64)(*(__int64*)((char*)((__int64)(a2)) + 8));

        v1049 = (unsigned char)FUN_140df7870((__int64)(((__int64)(*(__int64*)((char*)(v1043))))), (__int64)(v1041));
        if (v1049 != (unsigned char)0) {
            v1058 = (__int64)(*(__int64*)((char*)(v1005) + 8));

            v1064 = (unsigned char)FUN_140ca6ce0((__int64)(((__int64)(*(__int64*)((char*)(v1058))))));
            std::atomic_signal_fence(std::memory_order_seq_cst); v1073 = (unsigned int)(v1042 + (unsigned int)1);
            if (v1064 == (unsigned char)0) goto L140e1fa8e;
        }
    }
    v1073 = (unsigned int)(v1042);
    L140e1fa8e:;
    v1074 = (__int64)(*(__int64*)((char*)(v1005)));
    *(unsigned char*)((char*)(v1074)) = (unsigned char)((unsigned char)(v1073));
    v1076 = (__int64)(*(__int64*)((char*)(v1005)));
    v1078 = (unsigned int)((unsigned char)*(unsigned char*)((char*)(v1076)) == (unsigned char)(v1042));
    v1079 = (unsigned int)(v1078);
    return (int)((int)(v1079));
}
}   // namespace f4m_140e1f9b0

// @f4 0x140e1fab0
namespace f4m_140e1fab0 {
bool FUN_140ca6ce0(__int64);
unsigned char FUN_140df7870(__int64, __int64);

struct BA_cee7 { struct E { char b[8]; }; E* data; __int64 pad; unsigned int size; E* begin() { return size == 0 ? 0 : data; } E* end() { return size == 0 ? 0 : data + size; } }; int FUN_140e1fab0(__int64 a0, __int64 a1, __int64 a2)
{
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    unsigned int v1008;
    unsigned int v1009;
    unsigned char v1010;
    __int64 v1011;
    __int64 v1012;
    unsigned int v1013;
    __int64 v1014;
    ;
    __int64 v1016;
    __int64 v1017;
    __int64 v1018;
    unsigned int v1023;
    unsigned int v1032;
    unsigned int v1037;
    __int64 v1041;
    unsigned int v1042;
    __int64 v1043;

    unsigned char v1049;
    __int64 v1058;

    unsigned char v1064;
    unsigned int v1073;
    __int64 v1074;
    __int64 v1076;
    unsigned int v1078;
    unsigned int v1079;
    unsigned char t2;
    ;
    v1005 = (__int64)((__int64)(a2));
    v1006 = (__int64)((__int64)(a1));
    v1007 = (__int64)((__int64)(a0));
    if ((int)*(int*)((char*)((__int64)(a0)) + 48) != (int)0) {
        v1008 = (unsigned int)(*(int*)((char*)((__int64)(a0)) + 56));
        v1009 = (unsigned int)(v1008 >> (int)1);
        v1010 = (unsigned char)(~(unsigned char)(v1009));
        t2 = (unsigned char)(v1010 & (unsigned char)1);
        if (t2 != (unsigned char)0) {
            v1011 = (unsigned int)(*(int*)((char*)((__int64)(a0)) + 48));
            ;
            v1013 = (unsigned int)((int)1);
            ;
            v1014 = (__int64)(((BA_cee7*)((char*)((__int64)(a0)) + 32))->begin()); v1012 = (__int64)(((BA_cee7*)((char*)((__int64)(a0)) + 32))->end());
            ;
            ;
            ;
            ;
            ;
            ;
            if (v1014 != v1012) {
                L140e1fa10:;
                v1016 = (__int64)(*(__int64*)((char*)(v1014)));
                v1017 = (__int64)(v1005);
                v1018 = (__int64)(v1006);
                v1023 = (int)FUN_140e1fab0((__int64)(v1016), (__int64)(v1018), (__int64)(v1017));
                v1013 = (unsigned int)(v1023);
                if (v1023 == (unsigned int)1) {
                    v1014 = (__int64)(v1014 + (__int64)8);
                    if (v1014 != v1012) goto L140e1fa10;
                }
            }
            v1032 = (unsigned int)(v1013);
            return (int)((int)(v1032));
        }
        v1037 = (unsigned int)((int)1);
        return (int)((int)(v1037));
    }
    v1041 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 64));
    v1042 = (unsigned int)((unsigned int)0);
    if (v1041 != (__int64)0) {
        v1043 = (__int64)(*(__int64*)((char*)((__int64)(a2)) + 8));

        v1049 = (unsigned char)FUN_140df7870((__int64)(((__int64)(*(__int64*)((char*)(v1043))))), (__int64)(v1041));
        if (v1049 != (unsigned char)0) {
            v1058 = (__int64)(*(__int64*)((char*)(v1005) + 8));

            v1064 = (unsigned char)FUN_140ca6ce0((__int64)(((__int64)(*(__int64*)((char*)(v1058))))));
            std::atomic_signal_fence(std::memory_order_seq_cst); v1073 = (unsigned int)(v1042 + (unsigned int)1);
            if (v1064 == (unsigned char)0) goto L140e1fa8e;
        }
    }
    v1073 = (unsigned int)(v1042);
    L140e1fa8e:;
    v1074 = (__int64)(*(__int64*)((char*)(v1005)));
    *(unsigned char*)((char*)(v1074)) = (unsigned char)((unsigned char)(v1073));
    v1076 = (__int64)(*(__int64*)((char*)(v1005)));
    v1078 = (unsigned int)((unsigned char)*(unsigned char*)((char*)(v1076)) == (unsigned char)(v1042));
    v1079 = (unsigned int)(v1078);
    return (int)((int)(v1079));
}
}   // namespace f4m_140e1fab0

// @f4 0x140e1fbb0
namespace f4m_140e1fbb0 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

class TESBoundObject;

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes; a stack's count at 0x20)
class BGSInventoryItem
{
public:
    struct Stack
    {
        char cData[0x20];
        unsigned int iCount;
    };

    bool FUN_1401a6c20(unsigned int auiStackID) const;   // BGSInventoryItem::IsEquipped

    TESBoundObject* pObject;
    Stack* pStackData;
};

// src: PC_PDB_2019 (ContainerObject: the count, then the object)
struct ContainerObject
{
    unsigned int uiCount;
    TESBoundObject* pObject;
};

// src: PC_PDB_2019 (TESContainer, 24 bytes)
class TESContainer : public BaseFormComponent
{
public:
    template <class F>
    BSContainer::ForEachResult ForEachContainerObject(const F& arFunc);

    ContainerObject** pContainerObjectsA;
    unsigned int uiNumContainerObjects;
};

// src: PC_PDB_2019 (Actor: SetEquipStateLocked in vtable slot 114)
class Actor
{
public:
    virtual ~Actor();
    virtual void unresolved_vfunc_1();   // slot 1 (+0x8)
    virtual void unresolved_vfunc_2();   // slot 2 (+0x10)
    virtual void unresolved_vfunc_3();   // slot 3 (+0x18)
    virtual void unresolved_vfunc_4();   // slot 4 (+0x20)
    virtual void unresolved_vfunc_5();   // slot 5 (+0x28)
    virtual void unresolved_vfunc_6();   // slot 6 (+0x30)
    virtual void unresolved_vfunc_7();   // slot 7 (+0x38)
    virtual void unresolved_vfunc_8();   // slot 8 (+0x40)
    virtual void unresolved_vfunc_9();   // slot 9 (+0x48)
    virtual void unresolved_vfunc_10();   // slot 10 (+0x50)
    virtual void unresolved_vfunc_11();   // slot 11 (+0x58)
    virtual void unresolved_vfunc_12();   // slot 12 (+0x60)
    virtual void unresolved_vfunc_13();   // slot 13 (+0x68)
    virtual void unresolved_vfunc_14();   // slot 14 (+0x70)
    virtual void unresolved_vfunc_15();   // slot 15 (+0x78)
    virtual void unresolved_vfunc_16();   // slot 16 (+0x80)
    virtual void unresolved_vfunc_17();   // slot 17 (+0x88)
    virtual void unresolved_vfunc_18();   // slot 18 (+0x90)
    virtual void unresolved_vfunc_19();   // slot 19 (+0x98)
    virtual void unresolved_vfunc_20();   // slot 20 (+0xa0)
    virtual void unresolved_vfunc_21();   // slot 21 (+0xa8)
    virtual void unresolved_vfunc_22();   // slot 22 (+0xb0)
    virtual void unresolved_vfunc_23();   // slot 23 (+0xb8)
    virtual void unresolved_vfunc_24();   // slot 24 (+0xc0)
    virtual void unresolved_vfunc_25();   // slot 25 (+0xc8)
    virtual void unresolved_vfunc_26();   // slot 26 (+0xd0)
    virtual void unresolved_vfunc_27();   // slot 27 (+0xd8)
    virtual void unresolved_vfunc_28();   // slot 28 (+0xe0)
    virtual void unresolved_vfunc_29();   // slot 29 (+0xe8)
    virtual void unresolved_vfunc_30();   // slot 30 (+0xf0)
    virtual void unresolved_vfunc_31();   // slot 31 (+0xf8)
    virtual void unresolved_vfunc_32();   // slot 32 (+0x100)
    virtual void unresolved_vfunc_33();   // slot 33 (+0x108)
    virtual void unresolved_vfunc_34();   // slot 34 (+0x110)
    virtual void unresolved_vfunc_35();   // slot 35 (+0x118)
    virtual void unresolved_vfunc_36();   // slot 36 (+0x120)
    virtual void unresolved_vfunc_37();   // slot 37 (+0x128)
    virtual void unresolved_vfunc_38();   // slot 38 (+0x130)
    virtual void unresolved_vfunc_39();   // slot 39 (+0x138)
    virtual void unresolved_vfunc_40();   // slot 40 (+0x140)
    virtual void unresolved_vfunc_41();   // slot 41 (+0x148)
    virtual void unresolved_vfunc_42();   // slot 42 (+0x150)
    virtual void unresolved_vfunc_43();   // slot 43 (+0x158)
    virtual void unresolved_vfunc_44();   // slot 44 (+0x160)
    virtual void unresolved_vfunc_45();   // slot 45 (+0x168)
    virtual void unresolved_vfunc_46();   // slot 46 (+0x170)
    virtual void unresolved_vfunc_47();   // slot 47 (+0x178)
    virtual void unresolved_vfunc_48();   // slot 48 (+0x180)
    virtual void unresolved_vfunc_49();   // slot 49 (+0x188)
    virtual void unresolved_vfunc_50();   // slot 50 (+0x190)
    virtual void unresolved_vfunc_51();   // slot 51 (+0x198)
    virtual void unresolved_vfunc_52();   // slot 52 (+0x1a0)
    virtual void unresolved_vfunc_53();   // slot 53 (+0x1a8)
    virtual void unresolved_vfunc_54();   // slot 54 (+0x1b0)
    virtual void unresolved_vfunc_55();   // slot 55 (+0x1b8)
    virtual void unresolved_vfunc_56();   // slot 56 (+0x1c0)
    virtual void unresolved_vfunc_57();   // slot 57 (+0x1c8)
    virtual void unresolved_vfunc_58();   // slot 58 (+0x1d0)
    virtual void unresolved_vfunc_59();   // slot 59 (+0x1d8)
    virtual void unresolved_vfunc_60();   // slot 60 (+0x1e0)
    virtual void unresolved_vfunc_61();   // slot 61 (+0x1e8)
    virtual void unresolved_vfunc_62();   // slot 62 (+0x1f0)
    virtual void unresolved_vfunc_63();   // slot 63 (+0x1f8)
    virtual void unresolved_vfunc_64();   // slot 64 (+0x200)
    virtual void unresolved_vfunc_65();   // slot 65 (+0x208)
    virtual void unresolved_vfunc_66();   // slot 66 (+0x210)
    virtual void unresolved_vfunc_67();   // slot 67 (+0x218)
    virtual void unresolved_vfunc_68();   // slot 68 (+0x220)
    virtual void unresolved_vfunc_69();   // slot 69 (+0x228)
    virtual void unresolved_vfunc_70();   // slot 70 (+0x230)
    virtual void unresolved_vfunc_71();   // slot 71 (+0x238)
    virtual void unresolved_vfunc_72();   // slot 72 (+0x240)
    virtual void unresolved_vfunc_73();   // slot 73 (+0x248)
    virtual void unresolved_vfunc_74();   // slot 74 (+0x250)
    virtual void unresolved_vfunc_75();   // slot 75 (+0x258)
    virtual void unresolved_vfunc_76();   // slot 76 (+0x260)
    virtual void unresolved_vfunc_77();   // slot 77 (+0x268)
    virtual void unresolved_vfunc_78();   // slot 78 (+0x270)
    virtual void unresolved_vfunc_79();   // slot 79 (+0x278)
    virtual void unresolved_vfunc_80();   // slot 80 (+0x280)
    virtual void unresolved_vfunc_81();   // slot 81 (+0x288)
    virtual void unresolved_vfunc_82();   // slot 82 (+0x290)
    virtual void unresolved_vfunc_83();   // slot 83 (+0x298)
    virtual void unresolved_vfunc_84();   // slot 84 (+0x2a0)
    virtual void unresolved_vfunc_85();   // slot 85 (+0x2a8)
    virtual void unresolved_vfunc_86();   // slot 86 (+0x2b0)
    virtual void unresolved_vfunc_87();   // slot 87 (+0x2b8)
    virtual void unresolved_vfunc_88();   // slot 88 (+0x2c0)
    virtual void unresolved_vfunc_89();   // slot 89 (+0x2c8)
    virtual void unresolved_vfunc_90();   // slot 90 (+0x2d0)
    virtual void unresolved_vfunc_91();   // slot 91 (+0x2d8)
    virtual void unresolved_vfunc_92();   // slot 92 (+0x2e0)
    virtual void unresolved_vfunc_93();   // slot 93 (+0x2e8)
    virtual void unresolved_vfunc_94();   // slot 94 (+0x2f0)
    virtual void unresolved_vfunc_95();   // slot 95 (+0x2f8)
    virtual void unresolved_vfunc_96();   // slot 96 (+0x300)
    virtual void unresolved_vfunc_97();   // slot 97 (+0x308)
    virtual void unresolved_vfunc_98();   // slot 98 (+0x310)
    virtual void unresolved_vfunc_99();   // slot 99 (+0x318)
    virtual void unresolved_vfunc_100();   // slot 100 (+0x320)
    virtual void unresolved_vfunc_101();   // slot 101 (+0x328)
    virtual void unresolved_vfunc_102();   // slot 102 (+0x330)
    virtual void unresolved_vfunc_103();   // slot 103 (+0x338)
    virtual void unresolved_vfunc_104();   // slot 104 (+0x340)
    virtual void unresolved_vfunc_105();   // slot 105 (+0x348)
    virtual void unresolved_vfunc_106();   // slot 106 (+0x350)
    virtual void unresolved_vfunc_107();   // slot 107 (+0x358)
    virtual void unresolved_vfunc_108();   // slot 108 (+0x360)
    virtual void unresolved_vfunc_109();   // slot 109 (+0x368)
    virtual void unresolved_vfunc_110();   // slot 110 (+0x370)
    virtual void unresolved_vfunc_111();   // slot 111 (+0x378)
    virtual void unresolved_vfunc_112();   // slot 112 (+0x380)
    virtual void unresolved_vfunc_113();   // slot 113 (+0x388)
    virtual void SetEquipStateLocked(TESBoundObject* apObject, bool abLocked);   // slot 114 (+0x390)
};

// The lambda in ActorEquipManager.cpp that locks or unlocks the equip state of the object when it is equipped.
struct LockEquipStateFunctor
{
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        if (arItem.pObject == rpObject && arItem.FUN_1401a6c20(0))
        {
            rpActor->SetEquipStateLocked(rpObject, rbLocked);
            eResult = BSContainer::Stop;
        }
        return eResult;
    }

    TESBoundObject*& rpObject;
    Actor*& rpActor;
    bool& rbLocked;
};

// The container lambda: loads a base container entry into the scratch item and hands it to the functor.
class lambda_49ed00ed86db59c26d0ea940226bf5e2
{
public:
    BSContainer::ForEachResult operator()(const ContainerObject* apObject) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        if (apObject)
        {
            BGSInventoryItem& rItem = rScratchItem;
            const unsigned int uiCount = apObject->uiCount;
            rItem.pObject = apObject->pObject;
            if (rItem.pStackData)
                rItem.pStackData->iCount = uiCount < 1 ? 1 : uiCount;
            eResult = rFunctor(rScratchItem);
        }
        return eResult;
    }

    BGSInventoryItem& rScratchItem;
    const LockEquipStateFunctor& rFunctor;
};

// Hands every object of the container to the functor until it stops.
// src: PC_PDB_2019 0x140e1fbb0
template <class F>
BSContainer::ForEachResult TESContainer::ForEachContainerObject(const F& arFunc)
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (unsigned int i = 0; i < uiNumContainerObjects; ++i)
    {
        eResult = arFunc(pContainerObjectsA[i]);
        if (eResult != BSContainer::Continue)
            i = uiNumContainerObjects;
    }
    return eResult;
}

template BSContainer::ForEachResult TESContainer::ForEachContainerObject<lambda_49ed00ed86db59c26d0ea940226bf5e2>(const lambda_49ed00ed86db59c26d0ea940226bf5e2& arFunc);
}   // namespace f4m_140e1fbb0

// @f4 0x140e1fc90
namespace f4m_140e1fc90 {
struct Source_FUN_140e1fc90 {
    void* unk00;
};

struct Context_FUN_140e1fc90 {
    void* target;
    void** second;
    void* third;
    uint32_t* count;
    Source_FUN_140e1fc90** source;
    uint8_t* mode;
};

void* FUN_1405643b0(Source_FUN_140e1fc90* source, uint32_t index);
void FUN_140e1c0b0(void* target, void* second, void* third, uint32_t count, void* item, int32_t slot, uint8_t mode, uint8_t flagA, uint8_t flagB, uint8_t flagC, void* extra);

int FUN_140e1fc90(uint32_t* flags, Context_FUN_140e1fc90* ctx) {
    for (uint32_t i = 0; i < 3; ++i) {
        if (*flags & (1 << i)) {
            uint8_t* mode = ctx->mode;
            void* item = FUN_1405643b0(*ctx->source, i);
            FUN_140e1c0b0(ctx->target, *ctx->second, ctx->third, *ctx->count, item, -1, *mode, 0, 1, 0, 0);
        }
    }
    return 1;
}
}   // namespace f4m_140e1fc90

// @f4 0x140e1fde0
namespace f4m_140e1fde0 {
// Read lock taken around the walk.  src: reasoned (lock/unlock pair on +0x78)
struct EntryLock140e1fde0 {
    uint32_t words[2];
};

void FUN_141b10930(EntryLock140e1fde0* lock) throw();
void FUN_141b10bf0(EntryLock140e1fde0* lock) throw();

struct ReadLockGuard140e1fde0 {
    EntryLock140e1fde0* lock;
    ReadLockGuard140e1fde0(EntryLock140e1fde0* target) : lock(target) { FUN_141b10930(lock); }
    ~ReadLockGuard140e1fde0()
    {
        if (lock)
            FUN_141b10bf0(lock);
    }
};

// 16-byte entry.  src: reasoned layout
struct Entry140e1fde0 {
    void* first;
    void* second;
};

// Entry list: array data at +0x58, count at +0x68, lock at +0x78.  src: reasoned layout
struct EntryList140e1fde0 {
    uint8_t unk00[0x58];
    Entry140e1fde0* entries;
    uint32_t capacity;
    uint32_t pad64;
    uint32_t count;
    uint8_t unk6C[0xc];
    EntryLock140e1fde0 lock;

    inline Entry140e1fde0* Begin() { return !count ? 0 : entries; }
    inline Entry140e1fde0* End() { return !count ? 0 : entries + count; }
};

struct EntryOwner140e1fde0 {
    uint8_t unk00[0xf8];
    EntryList140e1fde0* list;
};

struct EntryVisitor140e1fde0;

bool FUN_1401a6c20(Entry140e1fde0* entry, void* filter) throw();
uint32_t FUN_140e20840(EntryVisitor140e1fde0* visitor, Entry140e1fde0* entry) throw();

// src: reasoned name (under the list's read lock, passes every accepted entry to the visitor until it stops)
void EntryOwner_VisitEntries_140e1fde0(EntryOwner140e1fde0* owner, EntryVisitor140e1fde0* visitor)
{
    EntryList140e1fde0* list = owner->list;
    if (!list)
        return;
    ReadLockGuard140e1fde0 guard(&list->lock);
    struct { Entry140e1fde0* p; } it;
    it.p = list->Begin();
    Entry140e1fde0* end = list->End();
    for (; it.p != end; ++it.p) {
        if (FUN_1401a6c20(it.p, 0)) {
            if (FUN_140e20840(visitor, it.p) != 1)
                break;
        }
    }
}
}   // namespace f4m_140e1fde0

// @f4 0x140e1ff20
namespace f4m_140e1ff20 {
// An empty tag object.
struct Tag140e1ff20 {
};
void FUN_140e1f9b0(void* a, const Tag140e1ff20& tag, void* b);

void FUN_140e1ff20(void* a, void* b)
{
    FUN_140e1f9b0(a, Tag140e1ff20(), b);
}
}   // namespace f4m_140e1ff20

// @f4 0x140e1ff40
namespace f4m_140e1ff40 {
// An empty tag object.
struct Tag140e1ff40 {
};
void FUN_140e1fab0(void* a, const Tag140e1ff40& tag, void* b);

void FUN_140e1ff40(void* a, void* b)
{
    FUN_140e1fab0(a, Tag140e1ff40(), b);
}
}   // namespace f4m_140e1ff40

// @f4 0x140e1ff60
namespace f4m_140e1ff60 {
struct SearchNode
{
    void* value;
    void* unknown08;
    SearchNode* next;
};

struct SearchData
{
    void** value;
    int* count;
};

struct SearchList
{
    void* unknown00;
    SearchNode* head;
};

extern bool FUN_1401a5900(SearchNode* node, void* value);

int FUN_140e1ff60(SearchList* list, SearchData* search)
{
    SearchNode* node = list->head;
    int missing = 1;
    while (missing == 1 && node)
    {
        void* value = *search->value;
        bool found = FUN_1401a5900(node, value);
        if (!found)
        {
            ++*search->count;
        }
        node = node->next;
        missing = !found;
    }
    return missing;
}
}   // namespace f4m_140e1ff60

// @f4 0x140e1ffd0
namespace f4m_140e1ffd0 {
// src: PC_PDB_2019 0x140e1ffd0
struct TBO_InstanceData { virtual ~TBO_InstanceData(); volatile long refCount; };
struct BGSObjectInstanceT { void* field00; TBO_InstanceData* instance; };
struct ObjectEquipParams { const TBO_InstanceData* GetInstanceData(const BGSObjectInstanceT& aEquipItem); };
struct P { TBO_InstanceData* ptr; };
const TBO_InstanceData* ObjectEquipParams::GetInstanceData(const BGSObjectInstanceT& aEquipItem)
{
    P h = { aEquipItem.instance };
    if (h.ptr != nullptr && _InterlockedDecrement(&h.ptr->refCount) == 0) delete h.ptr;
    return h.ptr;
}
}   // namespace f4m_140e1ffd0
