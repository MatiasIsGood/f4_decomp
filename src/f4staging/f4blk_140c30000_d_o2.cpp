// src/f4staging/f4blk_140c30000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include "BSScrapArray.h"

// @f4 0x140c3d450
namespace f4m_140c3d450 {
namespace BSCRC32 { void GenerateCRC(unsigned int& crc, unsigned __int64 data, unsigned int seed); }

struct BSFixedString {
    const char* data;
    bool operator==(const BSFixedString& o) const { return data == o.data; }
};
extern BSFixedString DAT_145a699b0;

class TESObjectREFR { public: unsigned int GetGoldAmount() const; };
extern TESObjectREFR* DAT_145aa4388;

struct PipboyValue {
    virtual ~PipboyValue();
    virtual void V1(); virtual void V2(); virtual void V3(); virtual void V4();
    virtual void SetDirty();
    char pad[0x10];
    unsigned int value;
};

struct Entry { BSFixedString key; PipboyValue* value; Entry* next; };

struct Map {
    char pad0[0xc];
    unsigned int capacity;
    char pad10[8];
    Entry* sentinel;
    char pad20[8];
    Entry* entries;

    __forceinline Entry* Find(const BSFixedString& key) const {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, (unsigned __int64)key.data, 0);
        Entry* pResult = 0;
        if (entries) {
            Entry* e = &entries[crc & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { pResult = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return pResult;
    }
};

struct PipboyObject { char pad[0x18]; Map members; };

class PipboyPlayerInfoData {
public:
    void FUN_140c05110();
    void FUN_140c05130();
    void UpdateGoldData();
    char pad[0x100];
    PipboyObject& rPlayerInfoObject;
};

// src: PC_PDB_2019 0x140c3d450
void PipboyPlayerInfoData::UpdateGoldData()
{
    FUN_140c05110();
    TESObjectREFR* player = DAT_145aa4388;
    PipboyValue* v = 0;
    Entry* e = rPlayerInfoObject.members.Find(DAT_145a699b0);
    if (e) v = e->value;
    const unsigned int gold = player->GetGoldAmount();
    if (v->value != gold) {
        v->value = gold;
        v->SetDirty();
    }
    FUN_140c05130();
}
}   // namespace f4m_140c3d450

// @f4 0x140c3d600
namespace f4m_140c3d600 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSTTuple)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

// src: PC_PDB_2019 (BSScrapArray: 0x20 bytes)
template <class T>
class BSScrapArray
{
public:
    char cData[0x20];
};

// src: PC_PDB_2019 (TESForm: the form type at 0x1a)
class TESForm
{
public:
    char cData00[0x1a];
    unsigned char cFormType;   // 0x1a
};

class TESObjectARMO : public TESForm
{
};

enum
{
    FORM_TYPE_ARMO = 0x1d,
};

// src: PC_PDB_2019 (BGSInventoryItem)
class BGSInventoryItem
{
public:
    class Stack;

    unsigned int GetEquippedStackID() const;
    const Stack* GetStackAt(unsigned int auiIndex) const;

    TESForm* pObject;
    Stack* pStackData;
};

namespace PipboyInventoryUtils
{
    unsigned int GetNumSlotMatches(const TESObjectARMO* apArmor);
    bool MatchesSlot(const TESObjectARMO* apArmor, unsigned int auiSlot);
    void FillResistTypeInfo(const BGSInventoryItem& arItem, const BGSInventoryItem::Stack* apStack,
        BSScrapArray<BSTTuple<unsigned int, float> >& arResists, float afScale);
}

// The lambda in PipboyPlayerInfoData.cpp that adds each equipped armor's resistances to the per-slot lists, shared among the slots it covers.
class lambda_f660576b5ebea5e87e1331fefea895a5
{
public:
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const;

    BSScrapArray<BSTTuple<unsigned int, float> >* pSlotResists;   // nine lists, one per slot
};

// src: PC_PDB_2019 0x140c3d600
BSContainer::ForEachResult lambda_f660576b5ebea5e87e1331fefea895a5::operator()(const BGSInventoryItem& arItem) const
{
    if (arItem.pObject->cFormType == FORM_TYPE_ARMO)
    {
        const unsigned int uiStackID = arItem.GetEquippedStackID();
        const TESObjectARMO* pArmor = static_cast<const TESObjectARMO*>(arItem.pObject);
        const unsigned int uiMatches = PipboyInventoryUtils::GetNumSlotMatches(pArmor);
        for (unsigned int uiSlot = 0; uiMatches && uiSlot < 9; ++uiSlot)
        {
            if (PipboyInventoryUtils::MatchesSlot(static_cast<const TESObjectARMO*>(arItem.pObject), uiSlot))
                PipboyInventoryUtils::FillResistTypeInfo(arItem, arItem.GetStackAt(uiStackID), pSlotResists[uiSlot],
                    1.0f / uiMatches);
        }
    }
    return BSContainer::Continue;
}
}   // namespace f4m_140c3d600

// @f4 0x140c3d890
namespace f4m_140c3d890 {
struct Handle {
    void* entry;
};

int FUN_1401a6cd0(void* h);
void* FUN_1401a7c70(void* h, int x);
int FUN_140c0c4a0(void* e, void* y);
void FUN_140c0ac70(void* h, void* y, void* arr);

int FUN_140c3d890(void** a, void* b)
{
    Handle* hb = (Handle*)b;
    int x = FUN_1401a6cd0(b);
    void* y = FUN_1401a7c70(b, x);
    int r = FUN_140c0c4a0(hb->entry, y);
    __annotation(L"");
    unsigned char kind = ((const unsigned char*)hb->entry)[0x1a];
    unsigned char isPlus = (kind == 0x2b);
    unsigned char* pIsPlus = &isPlus;
    unsigned int rangeVal = (unsigned int)(r - 0x1e);
    if (rangeVal > 0xa && *pIsPlus)
    {
        FUN_140c0ac70(b, y, *a);
    }
    return 1;
}
}   // namespace f4m_140c3d890

// @f4 0x140c3d920
namespace f4m_140c3d920 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c3d920(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c3d920

// @f4 0x140c3d9a0
namespace f4m_140c3d9a0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c3d9a0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c3d9a0

// @f4 0x140c3da30
namespace f4m_140c3da30 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140c3da30(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c3da30

// @f4 0x140c3da50
namespace f4m_140c3da50 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void FUN_140004050(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140c3da50(EventSink* sink)
{
    FUN_140004050(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140c3da50

// @f4 0x140c3daa0
namespace f4m_140c3daa0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c3daa0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c3daa0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c3daa0* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry140c3daa0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140c3daa0(void* context, Entry140c3daa0** item)
{
    EntryManager140c3daa0* manager = DAT_1438ccfd0;
    Entry140c3daa0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c3daa0

// @f4 0x140c3daf0
namespace f4m_140c3daf0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c3daf0(ManagedObject* const& object)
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
}   // namespace f4m_140c3daf0

// @f4 0x140c3db60
namespace f4m_140c3db60 {
extern "C" bool FUN_1401a6c20(void*, int);
extern "C" int FUN_140c3d600(void*, void*);
int FUN_140c3db60(void** self, void* arg2) {
    if (FUN_1401a6c20(arg2, 0)) {
        return FUN_140c3d600(*self, arg2);
    }
    return 1;
}
}   // namespace f4m_140c3db60

// @f4 0x140c3dc20
namespace f4m_140c3dc20 {
extern "C" bool FUN_1401a6c20(void*, int);
extern "C" int FUN_140c3d890(void*, void*);
int FUN_140c3dc20(void** self, void* arg2) {
    if (FUN_1401a6c20(arg2, 0)) {
        return FUN_140c3d890(*self, arg2);
    }
    return 1;
}
}   // namespace f4m_140c3dc20

// @f4 0x140c3dc70
namespace f4m_140c3dc70 {
struct Entry_140c3dc70
{
    Entry_140c3dc70(uint32_t i, float v) : id(i), value(v) {}

    uint32_t id;
    float value;
};

class BSScrapArrayAllocator
{
public:
    void* heap;                 // 0x00
    Entry_140c3dc70* data;      // 0x08
    uint32_t capacity;          // 0x10
};

class ScrapArray_140c3dc70 : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;          // 0x18
};

uint32_t FUN_140c3dc70(ScrapArray_140c3dc70* array, uint32_t id, float value)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    uint32_t index = array->base.AddUninitialized(functor, array->capacity, sizeof(Entry_140c3dc70));
    if (index != 0xffffffff)
    {
        new (&array->data[index]) Entry_140c3dc70(id, value);
    }
    return index;
}
}   // namespace f4m_140c3dc70

// @f4 0x140c3dd50
namespace f4m_140c3dd50 {
extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_141b0f450(void*, void*);
unsigned __int64 FUN_140c04160(unsigned __int64, unsigned __int64);
void FUN_140c045c0(unsigned __int64, unsigned __int64);

unsigned __int64 FUN_140c3dd50(unsigned __int64 auiArg0)
{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	unsigned __int64 r1 = (unsigned __int64)DAT_1438cc980.Allocate(0x80, 0, false);
	unsigned __int64 v0;
	if (r1)
	{
	unsigned __int64 r2 = FUN_140c04160(r1, auiArg0);
	v0 = r2;
	}
	else
	{
	v0 = 0;
	}
	FUN_140c045c0(auiArg0, v0);
	return v0;
}
}   // namespace f4m_140c3dd50

// @f4 0x140c3ddc0
namespace f4m_140c3ddc0 {
struct Arg2;
struct Result1;

struct Arg2
{
	unsigned char u0;
};

struct Result1
{
	void** pVtable;
	char pad08[0x10];
	unsigned char u18;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142d2c060[];
void FUN_141b0f450(void*, void*);
void FUN_140c47ac0(Result1*, unsigned __int64);
void FUN_140c31a60(unsigned __int64, unsigned __int64, Result1*);

Result1* FUN_140c3ddc0(unsigned __int64 auiArg0, unsigned __int64 auiArg1, Arg2* apArg2)
{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x20, 0, false));
	Result1* v1;
	if (r1)
	{
	unsigned char v0 = apArg2->u0;
	FUN_140c47ac0(r1, auiArg0);
	r1->u18 = (unsigned char)v0;
	r1->pVtable = DAT_142d2c060;
	v1 = r1;
	}
	else
	{
	v1 = 0;
	}
	FUN_140c31a60(auiArg0, auiArg1, v1);
	return v1;
}
}   // namespace f4m_140c3ddc0

// @f4 0x140c3de60
namespace f4m_140c3de60 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140c3de60(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140c3de60

// @f4 0x140c3deb0
namespace f4m_140c3deb0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140c3deb0(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140c3deb0

// @f4 0x140c3df00
namespace f4m_140c3df00 {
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
extern int FUN_140c3d600(void* context, Element* element);

inline int Visit(Element* element, void** context) {
    if (FUN_1401a6c20(element, 0)) {
        return FUN_140c3d600(*context, element);
    }
    return 1;
}

// Visits each element; stops at the first result other than 1.
int FUN_140c3df00(ElementList* list, void** context) {
    int result = 1;
    for (Element& element : *list) {
        result = Visit(&element, context);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_140c3df00

// @f4 0x140c3df90
namespace f4m_140c3df90 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock140c3df90 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock140c3df90* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock140c3df90* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard140c3df90 {
    explicit ReadLockGuard140c3df90(ReadWriteLock140c3df90* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard140c3df90() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock140c3df90* lock;
};

struct Collection140c3df90 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock140c3df90 lock;  // 78

    void FUN_140c3df90(void* argument);
};
// Work on the items with `argument`.
void FUN_140c3df00(void* items, void* argument) throw();

// Run FUN_140c3df00 on the items under the read lock.
void Collection140c3df90::FUN_140c3df90(void* argument)
{
    ReadLockGuard140c3df90 guard(&lock);
    FUN_140c3df00(items, argument);
}
}   // namespace f4m_140c3df90

// @f4 0x140c3dfe0
namespace f4m_140c3dfe0 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        const_iterator(const T* ptr) : current(ptr) {}
        const T& operator*() const { return *current; }
        const_iterator& operator++()
        {
            ++current;
            return *this;
        }
        bool operator!=(const const_iterator& other) const { return current != other.current; }

        const T* current;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : (const T*)data); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : (const T*)data + size); }

    template <class Functor>
    BSContainer::ForEachResult ForEach(const Functor& functor) const;
};

template <class T0, class T1>
struct BSTTuple
{
    T0 first;
    T1 second;
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

class TESForm
{
public:
    unsigned char pad00[0x1a];
    unsigned char formType;
};

class BGSInventoryItem
{
public:
    class Stack;

    bool IsEquipped(unsigned int auiStackIndex) const;
    unsigned int GetEquippedStackID() const;
    const Stack* GetStackAt(unsigned int auiStackID) const;

    TESForm* pObject;
    void* pStackData;
};

class PipboyInventoryData
{
public:
    enum ITEM_ICON_ID
    {
        ICON_AMMO_FIRST = 30,
        ICON_AMMO_LAST = 40
    };

    static ITEM_ICON_ID GetItemIconID(TESForm* apForm, const BGSInventoryItem::Stack* apStack);
};

namespace PipboyInventoryUtils
{
    void FillDamageTypeInfo(const BGSInventoryItem& arItem, const BGSInventoryItem::Stack* apStack, BSScrapArray<BSTTuple<unsigned int, float> >& arDamageTypes);
}

typedef BSScrapArray<BSTTuple<unsigned int, float> > DamageTypeArray;

// The lambda in PipboyPlayerInfoData: adds the damage types of each equipped weapon (not ammo) to the list.
struct CollectEquippedWeaponDamageFunctor
{
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const
    {
        if (arItem.IsEquipped(0))
        {
            DamageTypeArray*& rpArray = rpDamageTypes;
            const BGSInventoryItem::Stack* pStack = arItem.GetStackAt(arItem.GetEquippedStackID());
            PipboyInventoryData::ITEM_ICON_ID eIcon = PipboyInventoryData::GetItemIconID(arItem.pObject, pStack);
            bool bIsWeapon = arItem.pObject->formType == 0x2b;
            if ((eIcon < PipboyInventoryData::ICON_AMMO_FIRST || eIcon > PipboyInventoryData::ICON_AMMO_LAST) && bIsWeapon)
                PipboyInventoryUtils::FillDamageTypeInfo(arItem, pStack, *rpArray);
        }
        return BSContainer::kContinue;
    }

    DamageTypeArray*& rpDamageTypes;
};

// src: PC_PDB_2019 0x140c3dfe0
template <>
template <>
BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<CollectEquippedWeaponDamageFunctor>(const CollectEquippedWeaponDamageFunctor& functor) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::kContinue)
            break;
    }
    return eResult;
}
}   // namespace f4m_140c3dfe0
