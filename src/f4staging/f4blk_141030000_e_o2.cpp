// src/f4staging/f4blk_141030000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSTArray_inst.h"
#include <new>

// @f4 0x14103e1f0
namespace f4m_14103e1f0 {
void FUN_1400aae20(void*);
void FUN_14104a190(void*);
void FUN_14104a200(void*);
void FUN_14104a2f0(void*);
void FUN_141b10fc0(void*);
void FUN_141b111f0(void*);
void FUN_141b11250(void*);

struct Arr18 : public BSTArrayHeapAllocator, public BSTArrayBase
{
    ~Arr18()
    {
        if (data != 0)
        {
            if (size != 0)
            {
                uint8_t* item = (uint8_t*)data;
                uint64_t remaining = size;
                while (remaining != 0)
                {
                    void* ptr = *(void**)item;
                    if (ptr != 0)
                    {
                        long ref = _InterlockedDecrement((long*)((uint8_t*)ptr + 8));
                        if (ref == 0)
                        {
                            void* vtbl = *(void**)ptr;
                            ((void* (__stdcall*)(void*))(*(void**)((uint8_t*)vtbl + 8)))(ptr);
                        }
                    }
                    item += 8;
                    --remaining;
                }
            }
            FUN_141b111f0(this);
            size = 0;
        }
        FUN_141b10fc0(&size);
        FUN_141b11250(this);
    }
};

struct CombatInventory
{
    uint8_t pad0[0x8];
    Arr18 InventoryArray[7];
    unsigned char mb0;
    uint8_t padb1[0x17];
    void* mc8;
    uint8_t padd0[0x8];
    int md8;
    uint8_t paddc[0x14];
    unsigned char mf0;
    uint8_t padf1[0x27];
    unsigned char m118;
    uint8_t pad119[0x17];
    unsigned char m130;
    uint8_t pad131[0x2f];
    unsigned char m160;
    uint8_t pad161[0x2f];
    unsigned char m190;
};

__forceinline void DestroyInventoryArray(Arr18* arr, int count)
{
    Arr18* cur = arr + count;
    while (--count >= 0)
    {
        --cur;
        cur->~Arr18();
    }
}

void FUN_14103e1f0(CombatInventory* apThis)
{
    FUN_14104a200((uint8_t*)apThis + 0x190);
    FUN_14104a190((uint8_t*)apThis + 0x160);
    FUN_14104a190((uint8_t*)apThis + 0x130);
    FUN_1400aae20((uint8_t*)apThis + 0x118);
    FUN_14104a2f0((uint8_t*)apThis + 0xf0);
    void* zero = 0;
    if (*(void**)((uint8_t*)apThis + 0xc8) != zero)
    {
        FUN_141b111f0((uint8_t*)apThis + 0xc8);
        *(uint32_t*)((uint8_t*)apThis + 0xd8) = 0;
    }
    FUN_141b10fc0((uint8_t*)apThis + 0xd8);
    FUN_141b11250((uint8_t*)apThis + 0xc8);
    FUN_1400aae20((uint8_t*)apThis + 0xb0);
    DestroyInventoryArray(apThis->InventoryArray, 7);
}
}   // namespace f4m_14103e1f0

// @f4 0x14103e300
namespace f4m_14103e300 {
struct Counted {
    virtual void Dtor0();
    virtual void DeleteThis();
    uint32_t refCount;
};

struct PtrArray : BSTArrayHeapAllocator, BSTArrayBase {};

struct Elem8 {
    Counted* object;
};

struct Elem16 {
    Counted* object;
    void* extra;
};

struct SubObject_FUN_14103da00 {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* f28;
};
void FUN_14103da00(SubObject_FUN_14103da00* self);

struct Holder_FUN_14103e300 {
    void* unk000;
    PtrArray lists[7];
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    SubObject_FUN_14103da00 subA;
    SubObject_FUN_14103da00 subB;
    PtrArray pairs;
};

static inline void Release(Counted* c)
{
    if (c) {
        uint32_t remaining = _InterlockedDecrement((long*)&c->refCount);
        if (remaining == 0)
            c->DeleteThis();
    }
}

template <class E>
static inline void ClearElems(PtrArray* a)
{
    if (a->data) {
        uint32_t n = a->size;
        if (n) {
            E* p = (E*)a->data;
            size_t cnt = n;
            do {
                Release(p->object);
                ++p;
                --cnt;
            } while (cnt);
        }
        a->Deallocate();
        a->size = 0;
    }
}

void FUN_14103e300(Holder_FUN_14103e300* self)
{
    FUN_14103da00(&self->subA);
    FUN_14103da00(&self->subB);
    ClearElems<Elem16>(&self->pairs);
    size_t i = 0;
    do {
        ClearElems<Elem8>(&self->lists[i]);
        ++i;
    } while (i < 7);
}
}   // namespace f4m_14103e300

// @f4 0x14103e730
namespace f4m_14103e730 {
uint64_t FUN_14103e730(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0xe0);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x10);
    if (!(static_cast<uint32_t>(arg2) >= value2)) {
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value1);
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value3 + ((static_cast<uint64_t>(static_cast<uint32_t>(arg2)) + static_cast<uint64_t>(static_cast<uint32_t>(arg2))) * 8));
        return value4;
    }
    return static_cast<uint64_t>(0);
}
}   // namespace f4m_14103e730

// @f4 0x14103e760
namespace f4m_14103e760 {
extern "C" void FUN_1410483c0(void* a1, void* ctx);

uint64_t FUN_14103e760(void* a1, void* a2)
{
    struct Context
    {
        uint64_t* out;
        void* arg;
    } ctx;
    uint64_t result = 0;
    ctx.out = &result;
    ctx.arg = a2;
    FUN_1410483c0(a1, &ctx);
    return result;
}
}   // namespace f4m_14103e760

// @f4 0x14103e7a0
namespace f4m_14103e7a0 {
class TESForm;
class TBO_InstanceData;
class CombatController;

class BGSObjectInstance {
public:
    bool operator==(const BGSObjectInstance& arOther) const
    {
        return pObject == arOther.pObject && spInstanceData == arOther.spInstanceData;
    }

    TESForm* pObject;                    // 0x0
    TBO_InstanceData* spInstanceData;    // 0x8
};

class CombatInventoryItem;

// BSTArray<T, Allocator>::operator[]
template <class T, class Allocator>
inline const T& ArrayAt(const BSTArray<T, Allocator>& arArray, uint32_t auiIndex)
{
    const T* pData = static_cast<const T*>(arArray.data);
    return pData[auiIndex];
}

template <class T, class Allocator>
inline uint32_t Find(const BSTArray<T, Allocator>& arArray, const T& arItem, uint32_t auiStart)
{
    uint32_t uiIndex = 0xFFFFFFFF;
    const uint32_t uiSize = arArray.size;
    for (uint32_t i = auiStart; i < uiSize && uiIndex == 0xFFFFFFFF; ++i)
    {
        if (arItem == ArrayAt(arArray, i))
            uiIndex = i;
    }
    return uiIndex;
}

template <class T, class Allocator, class Key>
bool IsInArray(const BSTArray<T, Allocator>& arArray, const Key& aKey);

class CombatInventory;

// the closure of HasItem's lambda: [&pFoundItem, &arItem]
struct HasItemFunctor {
    CombatInventoryItem** ppFoundItem;    // 0x0
    const BGSObjectInstance* pItem;       // 0x8
};

// CombatInventory::ForEachItem<HasItem's lambda>
int FUN_1410483c0(const CombatInventory* apInventory, const HasItemFunctor& arFunctor);

class CombatInventory {
public:
    bool HasItem(const BGSObjectInstance& arItem) const;

    CombatController* pCombatController;                                        // 0x0
    BSTArray<void*, BSTArrayHeapAllocator> InventoryArray[7];                   // 0x8
    BSTArray<BGSObjectInstance, BSTArrayHeapAllocator> PrimaryItemArray;        // 0xb0
    BSTArray<TESForm*, BSTArrayHeapAllocator> SecondaryItemArray;               // 0xc8
};

// src: PC_PDB_2019 0x14103e7a0
bool CombatInventory::HasItem(const BGSObjectInstance& arItem) const
{
    bool bResult = false;
    CombatInventoryItem* pFoundItem = 0;
    const HasItemFunctor kFunctor = { &pFoundItem, &arItem };
    FUN_1410483c0(this, kFunctor);
    if (pFoundItem)
        bResult = true;
    else if (Find(PrimaryItemArray, arItem, 0) != 0xFFFFFFFF)
        bResult = true;
    else if (IsInArray(SecondaryItemArray, arItem))
        bResult = true;
    return bResult;
}
}   // namespace f4m_14103e7a0

// @f4 0x14103ea30
namespace f4m_14103ea30 {
class CombatController;
class CombatInventoryItem {
public:
  virtual ~CombatInventoryItem();
  virtual void Method01();
  virtual void Method02();
  virtual void Method03();
  virtual void Method04();
  virtual void Method05();
  virtual void Method06();
  virtual void Method07();
  virtual void Method08();
  virtual void Method09();
  virtual void Method10();
  virtual void Method11();
  virtual void Method12();
  virtual void Method13();
  virtual void Equip(CombatController *apCombatController);
  virtual void Unequip(CombatController *apCombatController);
  long refCount;   // 8
  char pad0c[0x30 - 0xc];
  unsigned short usEquipSlots;   // 30
};

extern float DAT_145ac7a08;

class CombatEquippedItem {
public:
  explicit CombatEquippedItem(CombatInventoryItem *apItem) : pItem(apItem) {
    if (pItem)
      _InterlockedIncrement(&pItem->refCount);
    fEquipTime = DAT_145ac7a08;
  }
  CombatInventoryItem *pItem;
  float fEquipTime;
  unsigned pad;
};

template <class T, class Allocator> class BSTArray;
template <> class BSTArray<CombatEquippedItem, BSTArrayHeapAllocator>
    : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  void Remove(unsigned int aiIndex, unsigned int aiHowMany);
  void Add(CombatInventoryItem *apItem) {
    unsigned index = AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(this), capacity, sizeof(CombatEquippedItem));
    if (index != 0xffffffff)
      new (static_cast<CombatEquippedItem *>(data) + index) CombatEquippedItem(apItem);
  }
  CombatEquippedItem &operator[](unsigned i) { return *reinterpret_cast<CombatEquippedItem *>(static_cast<char *>(data) + i * sizeof(CombatEquippedItem)); }
};

class CombatInventory {
public:
  CombatController *pCombatController;
  char pad08[0x190 - 0x8];
  BSTArray<CombatEquippedItem, BSTArrayHeapAllocator> EquippedItemArray;   // 190
  void Equip(unsigned auiSlot, CombatInventoryItem *apItem);
};

// src: PC_PDB_2019 0x14103ea30
void CombatInventory::Equip(unsigned auiSlot, CombatInventoryItem *apItem) {
  BSTArray<CombatEquippedItem, BSTArrayHeapAllocator> &arr = EquippedItemArray;
  unsigned idx = 0xffffffff;
  for (unsigned i = 0; i < arr.size; ++i) {
    if (idx != 0xffffffff)
      break;
    if (arr[i].pItem == apItem)
      idx = i;
  }
  if (idx != 0xffffffff)
    return;
  unsigned short usSlots = apItem ? apItem->usEquipSlots : 1 << auiSlot;
  for (unsigned i = 0; i < EquippedItemArray.size; ++i) {
    CombatEquippedItem &rItem = arr[i];
    if (rItem.pItem->usEquipSlots & usSlots) {
      rItem.pItem->Unequip(pCombatController);
      arr.Remove(i, 1);
      --i;
    }
  }
  if (apItem) {
    arr.Add(apItem);
    apItem->Equip(pCombatController);
  }
}
}   // namespace f4m_14103ea30

// @f4 0x14103eb80
namespace f4m_14103eb80 {
struct Cls_14103eb80 {
    uint8_t unk00[0x190];
    void** data;
    uint8_t unk198[0x8];
    uint32_t count;
};

extern "C" bool FUN_14103eb80(Cls_14103eb80* self, void* value)
{
    uint32_t count = self->count;
    uint32_t idx = 0xFFFFFFFF;
    uint32_t i = 0;
    if (count != 0) {
        uint64_t offset = 0;
        do {
            if (idx != 0xFFFFFFFF) {
                break;
            }
            if (*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self->data) + offset) == value) {
                idx = i;
            }
            ++i;
            offset += 0x10;
        } while (i < count);
    }
    return idx != 0xFFFFFFFF;
}
}   // namespace f4m_14103eb80

// @f4 0x14103ebe0
namespace f4m_14103ebe0 {
struct Table14103ebe0 {
    uint64_t value;
};
struct Owner14103ebe0 {
    uint8_t pad00[0x190];
    Table14103ebe0 table;   // 0x190
};
int FUN_1410475b0(Table14103ebe0* table, void* key, void* hint, void* out);

bool FUN_14103ebe0(Owner14103ebe0* owner, void* b, void* c)
{
    uint64_t out;
    return FUN_1410475b0(&owner->table, b, NULL, &out) != -1;
}
}   // namespace f4m_14103ebe0

// @f4 0x14103ed30
namespace f4m_14103ed30 {
class BGSObjectInstance;
class CombatInventory;


template <class T>
struct EquipSlotArray_14103ed30 : BSTArrayHeapAllocator, BSTArrayBase
{
    struct iterator { T* p; iterator(T* a) : p(a) {} bool operator!=(const iterator& o) const { return p != o.p; } void operator++() { ++p; } T& operator*() const { return *p; } };
    iterator begin() const { return iterator(!size ? 0 : static_cast<T*>(data)); }
    iterator end() const { return iterator(!size ? 0 : static_cast<T*>(data) + size); }
    bool empty() const { return size == 0; }
};

class BGSEquipSlot
{
public:
    char pad00[0x20];
    EquipSlotArray_14103ed30<BGSEquipSlot*> parentArray;
    unsigned int flags;
};

class BGSEquipType
{
public:
    static const BGSEquipSlot* GetEquipSlot(const BGSObjectInstance& arItem);
};

struct ForEachTag_14103ed30
{
    bool bValue;
};

struct CanEquipFunctor_14103ed30
{
    bool* pResult;
    const CombatInventory* pInventory;

    int FUN_141045a90(const BGSEquipSlot* apSlot) const;
};

int FUN_1410484e0(const BGSEquipSlot* apSlot, const ForEachTag_14103ed30& tag, CanEquipFunctor_14103ed30& f);

inline int ForEachLeafSlot_14103ed30(const BGSEquipSlot* apSlot, CanEquipFunctor_14103ed30& f)
{
    ForEachTag_14103ed30 tag = ForEachTag_14103ed30();
    if (!apSlot->parentArray.empty() && !(apSlot->flags & 1)) {
        int result = 1;
        
        for (BGSEquipSlot* p : apSlot->parentArray) {
            result = FUN_1410484e0(p, tag, f);
            if (result != 1)
                break;
        }
        return result;
    }
    return f.FUN_141045a90(apSlot);
}

class CombatInventory
{
public:
    bool CheckCanEquip(const BGSObjectInstance& arItem) const;
};

// src: PC_PDB_2019 0x14103ed30
bool CombatInventory::CheckCanEquip(const BGSObjectInstance& arItem) const
{
    bool bresult = false;
    const BGSEquipSlot* pSlot = BGSEquipType::GetEquipSlot(arItem);
    if (pSlot) {
        CanEquipFunctor_14103ed30 f = { &bresult, this };
        ForEachLeafSlot_14103ed30(pSlot, f);
    }
    return bresult;
}
}   // namespace f4m_14103ed30

// @f4 0x14103ede0
namespace f4m_14103ede0 {
extern float DAT_142c4b1f0;
extern float DAT_143722c10;

struct ObjectA_14103ede0
{
    char unk00[0x1a0];              
    uint32_t unk1a0;                
    char unk1a4[0x3c];              
    uint32_t unk1e0;                
};

struct ObjectB_14103ede0
{
    char unk00[0x20];               
    float unk20;                    
    int32_t unk24;                  
};

bool FUN_14103ec10(ObjectA_14103ede0* object, ObjectB_14103ede0* other);
bool FUN_141045050(ObjectA_14103ede0* object, ObjectB_14103ede0* other);
bool FUN_14103eb80(ObjectA_14103ede0* object, ObjectB_14103ede0* other);

float FUN_14103ede0(ObjectA_14103ede0* object, ObjectB_14103ede0* other)
{
    float result = DAT_142c4b1f0;
    if (FUN_14103ec10(object, other)) {
        uint32_t mask = 1u << ((other->unk24 >> 4) & 0xf);
        if ((mask & object->unk1e0) <= 0u) {
            if (FUN_141045050(object, other)) {
                result = other->unk20;
                result += (object->unk1a0 == 0 || FUN_14103eb80(object, other)) ? DAT_143722c10 : 0.0f;
            }
        }
    }
    return result;
}
}   // namespace f4m_14103ede0

// @f4 0x14103ee80
namespace f4m_14103ee80 {
struct ObjectA_14103ede0;
struct ObjectB_14103ede0;

extern float DAT_142c4b1f0;
extern float DAT_143722a48;
extern float DAT_143722a60;
extern float DAT_143722a78;
extern float DAT_143722a90;
extern float DAT_143722c10;

struct Target_14103ee80
{
    uint64_t unk00;    
    uint64_t unk08;    
    uint64_t unk10;    
    uint64_t unk18;    
    uint64_t unk20;    
    uint64_t unk28;    
    uint64_t unk30;    
    uint64_t unk38;    
    uint64_t unk40;    
    uint64_t unk48;    
    uint64_t unk50;    
    uint64_t unk58;    
    uint64_t unk60;    
    uint64_t unk68;    
    uint64_t unk70;    
    uint64_t unk78;    
    uint64_t unk80;    
    uint64_t unk88;    
    uint64_t unk90;    
    uint64_t unk98;    
    uint64_t unka0;    
    uint64_t unka8;    
    uint64_t unkb0;    
    uint64_t unkb8;    
    uint64_t unkc0;    
    uint64_t unkc8;    
    uint64_t unkd0;    
    uint64_t unkd8;    
    uint64_t unke0;    
    uint64_t unke8;    
    uint64_t unkf0;    
    uint64_t unkf8;    
    uint64_t unk100;   
    uint64_t unk108;   
    uint64_t unk110;   
    uint64_t unk118;   
    uint64_t unk120;   
    uint64_t unk128;   
    uint64_t unk130;   
    uint64_t unk138;   
    uint64_t unk140;   
    uint64_t unk148;   
    uint64_t unk150;   
    uint64_t unk158;   
    uint64_t unk160;   
    uint64_t unk168;   
    uint64_t unk170;   
    uint64_t unk178;   
    uint64_t unk180;   
    uint64_t unk188;   
    uint64_t unk190;   
    uint64_t unk198;   
    uint32_t field1a0; 
    uint32_t unk1a4;   
    uint64_t unk1a8;   
    uint64_t unk1b0;   
    uint32_t unk1b8;   
    float field1bc;    
    uint32_t unk1c0;   
    float field1c4;    
    float field1c8;    
    uint32_t unk1cc;   
    uint32_t unk1d0;   
    uint32_t unk1d4;   
    uint32_t unk1d8;   
    uint32_t unk1dc;   
    uint32_t field1e0; 
};

struct Source_14103ee80
{
    virtual void unk00();  
    virtual void unk08();  
    virtual void unk10();  
    virtual void unk18();  
    virtual void unk20();  
    virtual float unk28(); 
    virtual void unk30();  
    virtual void unk38();  
    virtual float unk40(); 

    uint64_t pad08;  
    uint64_t pad10;  
    uint64_t pad18;  
    float value;     
    int32_t flags;   
};
bool FUN_14103ec10(ObjectA_14103ede0*,ObjectB_14103ede0*);
bool FUN_141045050(ObjectA_14103ede0*,ObjectB_14103ede0*);
bool FUN_14103eb80(ObjectA_14103ede0*,ObjectB_14103ede0*);

float FUN_14103ee80(Target_14103ee80* target, Source_14103ee80* source)
{
    float result = DAT_142c4b1f0;

    if (!FUN_14103ec10((ObjectA_14103ede0*)target, (ObjectB_14103ede0*)source))
        goto done;

    uint32_t mask = 1u << ((source->flags >> 4) & 0xf);
    if ((target->field1e0 & mask) > 0)
        goto done;

    if (!FUN_141045050((ObjectA_14103ede0*)target, (ObjectB_14103ede0*)source))
        goto done;

    result = source->value;

    bool sil = (target->field1a0 == 0) || FUN_14103eb80((ObjectA_14103ede0*)target, (ObjectB_14103ede0*)source);

    float v = source->unk40();
    float sum = v + target->field1bc;

    float limit = (sil ? DAT_143722a60 : 0.0f) + sum;
    if (target->field1c4 > limit)
    {
        result *= (DAT_143722a78 * sum) / target->field1c4;
    }
    else
    {
        float v2 = source->unk28();
        if (v2 > 0.0f)
        {
            float t = (sil ? 0.0f : DAT_143722a48) + target->field1bc + v2;
            if (t > target->field1c8)
                result *= DAT_143722a90;
        }
    }

    result += (sil ? DAT_143722c10 : 0.0f);

done:
    return result;
}
}   // namespace f4m_14103ee80
