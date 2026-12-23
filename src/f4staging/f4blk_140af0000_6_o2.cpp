// src/f4staging/f4blk_140af0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"

// @f4 0x140af6060
namespace f4m_140af6060 {
// Read lock taken around the walk.  src: reasoned (lock/unlock pair on +0x78)
struct EntryLock140af6060 {
    uint32_t words[2];
};

void FUN_141b10930(EntryLock140af6060* lock) throw();
void FUN_141b10bf0(EntryLock140af6060* lock) throw();

struct ReadLockGuard140af6060 {
    EntryLock140af6060* lock;
    ReadLockGuard140af6060(EntryLock140af6060* target) : lock(target) { FUN_141b10930(lock); }
    ~ReadLockGuard140af6060()
    {
        if (lock)
            FUN_141b10bf0(lock);
    }
};

// 16-byte entry.  src: reasoned layout
struct Entry140af6060 {
    void* first;
    void* second;
};

// Entry list: array data at +0x58, count at +0x68, lock at +0x78.  src: reasoned layout
struct EntryList140af6060 {
    uint8_t unk00[0x58];
    Entry140af6060* entries;
    uint32_t capacity;
    uint32_t pad64;
    uint32_t count;
    uint8_t unk6C[0xc];
    EntryLock140af6060 lock;

    inline Entry140af6060* Begin() { return !count ? 0 : entries; }
    inline Entry140af6060* End() { return !count ? 0 : entries + count; }
};

struct EntryOwner140af6060 {
    uint8_t unk00[0xf8];
    EntryList140af6060* list;
};

struct EntryVisitor140af6060;

bool FUN_1401a6c20(Entry140af6060* entry, void* filter) throw();
uint32_t FUN_140af2c70(EntryVisitor140af6060* visitor, Entry140af6060* entry) throw();

// src: reasoned name (under the list's read lock, passes every accepted entry to the visitor until it stops)
void EntryOwner_VisitEntries_140af6060(EntryOwner140af6060* owner, EntryVisitor140af6060* visitor)
{
    EntryList140af6060* list = owner->list;
    if (!list)
        return;
    ReadLockGuard140af6060 guard(&list->lock);
    struct { Entry140af6060* p; } it;
    it.p = list->Begin();
    Entry140af6060* end = list->End();
    for (; it.p != end; ++it.p) {
        if (FUN_1401a6c20(it.p, 0)) {
            if (FUN_140af2c70(visitor, it.p) != 1)
                break;
        }
    }
}
}   // namespace f4m_140af6060

// @f4 0x140af6380
namespace f4m_140af6380 {
extern "C" int FUN_140af2080(void* self, void* a, uint32_t b);
struct Pair {
    void* first;
    uint32_t second;
};
struct Arr {
    Pair* data;
    uint32_t cap;
    uint32_t unk;
    uint32_t size;
};
void FUN_140af6380(void* self, Arr* arr) {
    if (!arr) return;
    Pair* end = 0;
    Pair* begin = 0;
    uint32_t n = arr->size;
    if (n) {
        begin = arr->data;
        end = begin + n;
    }
    for (Pair* it = begin; it != end; ++it) {
        if (!FUN_140af2080(self, it->first, it->second)) break;
    }
}
}   // namespace f4m_140af6380

// @f4 0x140af63f0
namespace f4m_140af63f0 {
extern "C" int FUN_140af2240(void* self, void* a, uint32_t b);
struct Pair {
    void* first;
    uint32_t second;
};
struct Arr {
    Pair* data;
    uint32_t cap;
    uint32_t unk;
    uint32_t size;
};
void FUN_140af63f0(void* self, Arr* arr) {
    if (!arr) return;
    Pair* end = 0;
    Pair* begin = 0;
    uint32_t n = arr->size;
    if (n) {
        begin = arr->data;
        end = begin + n;
    }
    for (Pair* it = begin; it != end; ++it) {
        if (!FUN_140af2240(self, it->first, it->second)) break;
    }
}
}   // namespace f4m_140af63f0

// @f4 0x140af66d0
namespace f4m_140af66d0 {
struct Text_140af66d0
{
    char pad00[8];
    uint32_t flags;             // 0x08
    uint32_t pad0c;
    union { uint16_t inlineData[4]; uint16_t* heapData; };   // 0x10
    uint32_t length;            // 0x18
    uint32_t length18() const { return length; }
    const uint16_t* data() const { return (flags & 0x80000000) ? inlineData : heapData; }
};

struct Info_140af66d0
{
    void* first;
    uint8_t* second;
};

struct Cursor_140af66d0
{
    Text_140af66d0* text;       // 0x00
    uint32_t* index;                 // 0x08
    uint32_t* target;                // 0x10
    Info_140af66d0* info;       // 0x18
};

struct Node_140af66d0
{
    char pad00[0x10];
    Node_140af66d0* next;       // 0x10
};

extern void* DAT_1458d4980;
void FUN_1401a3e50(void* manager, void* a, uint32_t ch, unsigned b);

struct List_140af66d0
{
    char pad00[8];
    Node_140af66d0* head;       // 0x08
    int FUN_140af66d0(Cursor_140af66d0* cursor);
};

int List_140af66d0::FUN_140af66d0(Cursor_140af66d0* cursor)
{
    int result = 1;
    Node_140af66d0* node = head;
    do
    {
        if (!node)
            break;
        result = 1;
        const uint16_t* chars = cursor->text->data();
        uint32_t target = *cursor->target;
        if (chars[*cursor->index] == target)
        {
            FUN_1401a3e50(DAT_1458d4980, cursor->info->first, target, *cursor->info->second);
            ++*cursor->index;
            result = 1;
            if (*cursor->index == cursor->text->length)
                result = 0;
        }
        ++*cursor->target;
        node = node->next;
    } while (result == 1);
    return result;
}
}   // namespace f4m_140af66d0

// @f4 0x140af6790
namespace f4m_140af6790 {
// addr: 0x140b01300
// src: public symbol name, PC_PDB_2019 0x140b01300

enum ForEachResult_140b01300 { kStop_140b01300 = 0, kContinue_140b01300 = 1 };

struct Stack_140b01300 {
	char pad00[0x10];
	Stack_140b01300* spNextStack; // +0x10
};

struct SmallArrayUInt16_140b01300 {
	uint32_t uiAllocSize : 31;
	uint32_t uiUsingInternalBuffer : 1;
	union {
		uint16_t InternalA[4];
		uint16_t* pExternal;
	} Buffer;
	uint32_t size;
};

struct Entry_140b01300 {
	char pad00[8];
	SmallArrayUInt16_140b01300 usStackIndexA;
};

struct ItemFunctor_140b01300;
extern "C" ForEachResult_140b01300 FUN_140af1aa0(const ItemFunctor_140b01300* apThis, Stack_140b01300& arStack, uint32_t auiStackID);

struct ItemFunctor_140b01300 {
	char pad00[1];
};

// captures of the barter menu stack lambda, all by reference
struct Lambda_140b01300 {
	const Entry_140b01300& entry;
	uint32_t& uiourStackID;
	uint32_t& uiitemStackID;
	const ItemFunctor_140b01300& functor;
};

struct BGSInventoryItem_140b01300 {
	void* pObject;
	Stack_140b01300* spStackData;
};

// BGSInventoryItem::ForEachStack with the barter menu stack lambda
ForEachResult_140b01300 FUN_140af6790(const BGSInventoryItem_140b01300* apItem, const Lambda_140b01300& arFunctor)
{
	ForEachResult_140b01300 result = kContinue_140b01300;
	Stack_140b01300* s = apItem->spStackData;
	do {
		if (!s) break;
		ForEachResult_140b01300 res = kContinue_140b01300;
		const SmallArrayUInt16_140b01300& indices = arFunctor.entry.usStackIndexA;
		const uint16_t* pIndex = indices.uiUsingInternalBuffer ? indices.Buffer.InternalA : indices.Buffer.pExternal;
		if (pIndex[arFunctor.uiourStackID] == arFunctor.uiitemStackID) {
			res = FUN_140af1aa0(&arFunctor.functor, *s, arFunctor.uiitemStackID);
			++arFunctor.uiourStackID;
			if (res == kContinue_140b01300 && arFunctor.uiourStackID == arFunctor.entry.usStackIndexA.size)
				res = kStop_140b01300;
		}
		++arFunctor.uiitemStackID;
		result = res;
		s = s->spNextStack;
	} while (result == kContinue_140b01300);
	return result;
}
}   // namespace f4m_140af6790

// @f4 0x140af6840
namespace f4m_140af6840 {
struct TESObjectREFR_140af6840;
struct ExtraDataList_140af6840;
struct NiPointerREFR_140af6840
{
    TESObjectREFR_140af6840* m_pObject;
};

// InventoryUserUIUtils::FindDroppedItemReference
extern "C" bool FUN_140af0250(TESObjectREFR_140af6840& arRef, const ExtraDataList_140af6840& arExtra, NiPointerREFR_140af6840& arResult);

enum ForEachResult_140af6840
{
    kStop_140af6840 = 0,
    kContinue_140af6840 = 1
};

struct Stack_140af6840
{
    char pad00[0x10];
    Stack_140af6840* spNextStack;    // +0x10
    ExtraDataList_140af6840* spExtra;          // +0x18
};

struct SmallArrayUInt16_140af6840
{
    uint32_t uiAllocSize : 31;
    uint32_t uiUsingInternalBuffer : 1;
    union
    {
        uint16_t InternalA[4];
        uint16_t* pExternal;
    } Buffer;
    uint32_t size;
};

struct Entry_140af6840
{
    char pad00[8];
    SmallArrayUInt16_140af6840 usStackIndexA;
};

struct DropCapture_140af6840
{
    TESObjectREFR_140af6840& rRef;
    NiPointerREFR_140af6840& rResult;
};

// captures of the dropped item stack lambda, all by reference
struct Lambda_140af6840
{
    const Entry_140af6840& entry;
    uint32_t& uiourStackID;
    uint32_t& uiitemStackID;
    const DropCapture_140af6840& drop;
};

struct BGSInventoryItem_140af6840
{
    void* pObject;
    Stack_140af6840* spStackData;
};

// addr: 0x140af6840
// src: public symbol name, PC_PDB_2019 0x140af6840
// BGSInventoryItem::ForEachStack with the dropped item stack lambda
ForEachResult_140af6840 FUN_140af6840(const BGSInventoryItem_140af6840* apItem, const Lambda_140af6840& arFunctor)
{
    ForEachResult_140af6840 result = kContinue_140af6840;
    Stack_140af6840* s = apItem->spStackData;
    do
    {
        if (!s)
            break;
        ForEachResult_140af6840 res = kContinue_140af6840;
        const SmallArrayUInt16_140af6840& indices = arFunctor.entry.usStackIndexA;
        const uint16_t* pIndex = indices.uiUsingInternalBuffer ? indices.Buffer.InternalA : indices.Buffer.pExternal;
        if (pIndex[arFunctor.uiourStackID] == arFunctor.uiitemStackID)
        {
            res = FUN_140af0250(arFunctor.drop.rRef, *s->spExtra, arFunctor.drop.rResult) ? kStop_140af6840 : kContinue_140af6840;
            ++arFunctor.uiourStackID;
            if (res == kContinue_140af6840 && arFunctor.uiourStackID == arFunctor.entry.usStackIndexA.size)
                res = kStop_140af6840;
        }
        ++arFunctor.uiitemStackID;
        result = res;
        s = s->spNextStack;
    } while (result == kContinue_140af6840);
    return result;
}
}   // namespace f4m_140af6840

// @f4 0x140af6c80
namespace f4m_140af6c80 {
// addr: 0x140b01300
// src: public symbol name, PC_PDB_2019 0x140b01300

enum ForEachResult_140b01300 { kStop_140b01300 = 0, kContinue_140b01300 = 1 };

struct Stack_140b01300 {
	char pad00[0x10];
	Stack_140b01300* spNextStack; // +0x10
};

struct SmallArrayUInt16_140b01300 {
	uint32_t uiAllocSize : 31;
	uint32_t uiUsingInternalBuffer : 1;
	union {
		uint16_t InternalA[4];
		uint16_t* pExternal;
	} Buffer;
	uint32_t size;
};

struct Entry_140b01300 {
	char pad00[8];
	SmallArrayUInt16_140b01300 usStackIndexA;
};

struct ItemFunctor_140b01300;
extern "C" ForEachResult_140b01300 FUN_140af1b30(const ItemFunctor_140b01300* apThis, Stack_140b01300& arStack, uint32_t auiStackID);

struct ItemFunctor_140b01300 {
	char pad00[1];
};

// captures of the barter menu stack lambda, all by reference
struct Lambda_140b01300 {
	const Entry_140b01300& entry;
	uint32_t& uiourStackID;
	uint32_t& uiitemStackID;
	const ItemFunctor_140b01300& functor;
};

struct BGSInventoryItem_140b01300 {
	void* pObject;
	Stack_140b01300* spStackData;
};

// BGSInventoryItem::ForEachStack with the barter menu stack lambda
ForEachResult_140b01300 FUN_140af6c80(const BGSInventoryItem_140b01300* apItem, const Lambda_140b01300& arFunctor)
{
	ForEachResult_140b01300 result = kContinue_140b01300;
	Stack_140b01300* s = apItem->spStackData;
	do {
		if (!s) break;
		ForEachResult_140b01300 res = kContinue_140b01300;
		const SmallArrayUInt16_140b01300& indices = arFunctor.entry.usStackIndexA;
		const uint16_t* pIndex = indices.uiUsingInternalBuffer ? indices.Buffer.InternalA : indices.Buffer.pExternal;
		if (pIndex[arFunctor.uiourStackID] == arFunctor.uiitemStackID) {
			res = FUN_140af1b30(&arFunctor.functor, *s, arFunctor.uiitemStackID);
			++arFunctor.uiourStackID;
			if (res == kContinue_140b01300 && arFunctor.uiourStackID == arFunctor.entry.usStackIndexA.size)
				res = kStop_140b01300;
		}
		++arFunctor.uiitemStackID;
		result = res;
		s = s->spNextStack;
	} while (result == kContinue_140b01300);
	return result;
}
}   // namespace f4m_140af6c80

// @f4 0x140af6d50
namespace f4m_140af6d50 {
struct TESObjectREFR;

// src: PDB 1.10.155
struct InvInterfaceStateChangeEvent {
    uint32_t type;
    uint32_t value;
};

// src: PDB 1.10.155
struct InventoryUserUIInterfaceEntry {
    uint8_t data[0x20];
};

// src: PDB 1.10.155
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin() const
    {
        return size == 0 ? nullptr : (T*)data;
    }

    T* end() const
    {
        return size == 0 ? nullptr : (T*)data + size;
    }
};

extern "C" unsigned __int64 DAT_1458d4980;

extern "C" {
void* FUN_1401a3740(void* self, const void* handle);
void FUN_140aa25e0(void* self, const InvInterfaceStateChangeEvent* event);
void FUN_140af80e0(void* self, uint32_t index, uint32_t count);
}

// src: PDB 1.10.155
struct RemovalFunctor {
    bool operator()(const void* handle) const
    {
        return FUN_1401a3740((void*)DAT_1458d4980, handle) == nullptr;
    }
};

// src: PDB 1.10.155
struct InventoryUserUIInterface {
    uint8_t pad58[0x58];
    void* hInventoryRef;
    BSTArray<InventoryUserUIInterfaceEntry, BSTArrayHeapAllocator> StackedEntriesA;
    bool bEntriesInvalid;

    void RemoveEntries(const RemovalFunctor& arRemovalFunc);
};

// src: PC_PDB_2019 0x140af6d50
void InventoryUserUIInterface::RemoveEntries(const RemovalFunctor& arRemovalFunc)
{
    int flag = 0;
    uint32_t removedCount = 0;
    InvInterfaceStateChangeEvent event;
    event.type = 0;
    bool cond;
    const RemovalFunctor* funcPtr = &arRemovalFunc;

    InventoryUserUIInterfaceEntry* current = this->StackedEntriesA.begin();
    for (;;)
    {
        flag |= 1;
        InventoryUserUIInterfaceEntry* end = this->StackedEntriesA.end();
        cond = current != end;
        if ((flag & 1) != 0) {
            flag &= ~1;
        }
        if (!cond) {
            break;
        }

        bool* pCond = &cond;
        *pCond = (*funcPtr)(current);
        if (cond)
        {
            event.type = 1;
            event.value = removedCount;
            FUN_140aa25e0(this, &event);

            uint32_t index = (uint32_t)(((char*)current - (char*)this->StackedEntriesA.data) >> 5);
            FUN_140af80e0(&this->StackedEntriesA, index, 1);
            if (this->StackedEntriesA.size == 0) {
                current = nullptr;
            } else {
                current = (InventoryUserUIInterfaceEntry*)this->StackedEntriesA.data + index;
            }
        }
        else
        {
            ++removedCount;
            ++current;
        }
    }
}
}   // namespace f4m_140af6d50

// @f4 0x140af6e30
namespace f4m_140af6e30 {
// src: reasoned name. An object with a list at +0x60.
struct ListOwner60 {
    char unk00[0x60];
    char list[8];  // 60
};

// src: reasoned name. What the walk is given: the subject, where to count and the owner.
struct CountContext {
    void* subject;       // 00
    uint32_t* count;     // 08
    ListOwner60* owner;  // 10
};

void FUN_140af4d80(void* list, CountContext* context, uint32_t start);  // the walk

// src: reasoned name. Walks the owner's list for the subject, counting into a local.
void FUN_140af6e30(ListOwner60* owner, void* subject)
{
    uint32_t count = 0;
    CountContext context = {subject, &count, owner};
    FUN_140af4d80(owner->list, &context, 0);
}
}   // namespace f4m_140af6e30

// @f4 0x140af6e70
namespace f4m_140af6e70 {
extern "C" void FUN_140aa1470(void* self, uint8_t flag);
extern "C" void FUN_140af4ac0(void* self, void* a, void* b);

extern "C" void FUN_140af6e70(void* self, void* a, void* b)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    FUN_140aa1470(p + 0x60, 1);
    FUN_140af4ac0(self, a, b);
    p[0x78] = 0;
}
}   // namespace f4m_140af6e70

// @f4 0x140af6ec0
namespace f4m_140af6ec0 {
// InventoryUserUIInterface::UpdateInventory_Partial<<lambda_0589...>,InventoryUserUIUtils::ItemSorter> (src: PC_PDB_2019 0x140af6ec0)
class TESForm
{
public:
    char pad[0x1a];
    unsigned char formType;   // +0x1a
};

template <class T> class FormArray_140af6ec0
{
public:
    T* begin() const { return size == 0 ? NULL : data; }
    T* end() const { return size == 0 ? NULL : data + size; }
    T* data;
    unsigned int capacity;
    unsigned int pad0c;
    unsigned int size;
};

namespace InventoryUserUIUtils { class ItemSorter { public: char data[0xa0]; }; }

struct Caller_140af6ec0 { char data[8]; };

struct RemoveLambda_140af6ec0 { };

struct FormFlags_140af6ec0
{
    const FormArray_140af6ec0<TESForm*>* pForms;
    bool* pbWeapon;
    bool* pbArmor;
};

class InventoryUserUIInterface;

struct ConditionalRemoveLambda_140af6ec0
{
    ConditionalRemoveLambda_140af6ec0(FormFlags_140af6ec0& arFlags, int& arCount, InventoryUserUIInterface* apThis) : pFlags(&arFlags), piCount(&arCount), pThis(apThis) {}
    FormFlags_140af6ec0* pFlags;
    int* piCount;
    InventoryUserUIInterface* pThis;
};

struct AddLambda_140af6ec0
{
    AddLambda_140af6ec0(const FormArray_140af6ec0<TESForm*>& arForms, bool& arWeapon, bool& arArmor, Caller_140af6ec0& arCaller) : pForms(&arForms), pbWeapon(&arWeapon), pbArmor(&arArmor), pCaller(&arCaller) {}
    const FormArray_140af6ec0<TESForm*>* pForms;
    bool* pbWeapon;
    bool* pbArmor;
    Caller_140af6ec0* pCaller;
};

class EntryArray_140af6ec0
{
public:
    // BSTArray<InventoryUserUIInterfaceEntry,BSTArrayHeapAllocator>::ConditionalRemove<lambda>
    void FUN_140af4d80(const ConditionalRemoveLambda_140af6ec0& arFunc, unsigned int auiStart);
    char data[0x18];
};

class InventoryUserUIInterface
{
public:
    void FUN_140af6ec0(const FormArray_140af6ec0<TESForm*>& arForms, Caller_140af6ec0& arCaller, InventoryUserUIUtils::ItemSorter& arSorter);
    void FUN_140af6d50(const RemoveLambda_140af6ec0& arFunc); // RemoveEntries<lambda>
    void FUN_140af49d0(const AddLambda_140af6ec0& arFunc, InventoryUserUIUtils::ItemSorter& arSorter); // AddEntries<lambda,ItemSorter>
    char pad00[0x60];
    EntryArray_140af6ec0 kEntries;   // +0x60
    bool bDirty;                     // +0x78
};

void InventoryUserUIInterface::FUN_140af6ec0(const FormArray_140af6ec0<TESForm*>& arForms, Caller_140af6ec0& arCaller, InventoryUserUIUtils::ItemSorter& arSorter)
{
    bool shouldUpdateWeaponData = false;
    bool shouldUpdateArmorData = false;
    for (TESForm* const* it = arForms.begin(), * const* last = arForms.end(); it != last; ++it)
    {
        if (*it)
        {
            shouldUpdateWeaponData = shouldUpdateWeaponData || (*it)->formType == 0x2b || (*it)->formType == 0x1d;
            shouldUpdateArmorData = shouldUpdateArmorData || (*it)->formType == 0x1d;
        }
    }
    FUN_140af6d50(RemoveLambda_140af6ec0());
    {
        FormFlags_140af6ec0 kFlags = { &arForms, &shouldUpdateWeaponData, &shouldUpdateArmorData };
        int iCount = 0;
        kEntries.FUN_140af4d80(ConditionalRemoveLambda_140af6ec0(kFlags, iCount, this), 0);
    }
    FUN_140af49d0(AddLambda_140af6ec0(arForms, shouldUpdateWeaponData, shouldUpdateArmorData, arCaller), arSorter);
    bDirty = false;
}
}   // namespace f4m_140af6ec0

// @f4 0x140af6ff0
namespace f4m_140af6ff0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls140af6ff0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls140af6ff0* FUN_140af6ff0();
};

extern void FUN_141b10d00(void*);

Cls140af6ff0* Cls140af6ff0::FUN_140af6ff0()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_140af6ff0
