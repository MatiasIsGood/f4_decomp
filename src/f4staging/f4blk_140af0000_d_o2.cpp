// src/f4staging/f4blk_140af0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdlib.h>
#include "BSUntypedPointerHandle_21_5.h"
#include "BSExtraData.h"

// @f4 0x140afd0e0
namespace f4m_140afd0e0 {
extern unsigned char DAT_1458d4980[];
__int64 FUN_1401a3650(__int64, __int64, __int64);
void FUN_140b01300(__int64, __int64);

int FUN_140afd0e0(__int64 a0, __int64 a1, __int64 a2)
{
    struct { __int64 q[7]; } lframe;
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    __int64 v1011;
    __int64 v1020;
    unsigned int v1021;
    __int64 v1022;
    __int64 v1023;
    __int64 v1024;
    __int64 v1025;
    __int64 v1030;
    __int64 v1039;
    __int64 v1040;
    int v_lh0;
    __int64 v1041;
    int v_lh1;
    __int64 v1042;
    __int64 v1043;
    __int64 v1057;
    __int64 v1058;
    __int64 v1059;
    unsigned int v1060;
    unsigned int v1061;
    __int64 v1062;
    __int64 v_l8;
    __int64 v_w_rsp;
    v1004 = (__int64)((__int64)(a0));
    v1005 = (__int64)((__int64)(*(__int64*)DAT_1458d4980));
    v1006 = (__int64)((__int64)(a1));
    v1011 = (__int64)FUN_1401a3650((__int64)(v1005), (__int64)((__int64)(a1)), (__int64)((__int64)(a2)));
    v1020 = (__int64)(*(__int64*)((char*)(v1004)));
    v1021 = (unsigned int)((unsigned int)0);
    if (v1011 == (__int64)*(__int64*)((char*)(v1020))) {
        v1022 = (__int64)(*(__int64*)((char*)(v1004) + 8));
        v1023 = (__int64)((__int64)(*(__int64*)DAT_1458d4980));
        v1024 = (__int64)(v1006);
        *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1022);
        v1025 = (__int64)(*(__int64*)((char*)(v1004) + 16));
        *(__int64*)((char*)((__int64)&lframe) + 16) = (__int64)(v1006);
        *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1025);
        v1030 = (__int64)FUN_1401a3650((__int64)(v1023), (__int64)(v1024), (__int64)(v1020));
        if (v1030 != (__int64)0) {
            v1039 = (__int64)((__int64)&v_lh0);
            v1040 = (__int64)((__int64)&lframe + (__int64)24);
            v_lh0 = (int)(v1021);
            *(__int64*)((char*)((__int64)&lframe) + 32) = (__int64)(v1039);
            v1041 = (__int64)((__int64)&v_lh1);
            v_lh1 = (int)(v1021);
            *(__int64*)((char*)((__int64)&lframe) + 40) = (__int64)(v1041);
            v1042 = (__int64)((__int64)&lframe);
            *(__int64*)((char*)((__int64)&lframe) + 24) = (__int64)(v1006);
            *(__int64*)((char*)((__int64)&lframe) + 48) = (__int64)(v1042);
            v1043 = (__int64)(v1030);
            FUN_140b01300((__int64)(v1043), (__int64)(v1040));
        }
    }
    v1057 = (__int64)(*(__int64*)((char*)(v1004) + 16));
    v1058 = (__int64)((__int64)&v_l8);
    v1059 = (__int64)(*(__int64*)((char*)(v1058) + 40));
    v1060 = (unsigned char)((unsigned char)*(unsigned char*)((char*)(v1057)) == (unsigned char)(v1021));
    v1061 = (unsigned int)(v1060);
    v1062 = (__int64)(*(__int64*)((char*)(v1058) + 32));
    v_w_rsp = (__int64)(v1058);
    return (int)((int)(v1061));
}
}   // namespace f4m_140afd0e0

// @f4 0x140afd210
namespace f4m_140afd210 {
class ExtraDataList;
class BSExtraData;
class TESBoundObject;
class TESObjectREFR;

template <class T, class U> class BSPointerHandle : public U {
public:
  BSPointerHandle() { this->iBits = 0; }
  BSPointerHandle(const BSPointerHandle &o) { this->iBits = o.iBits; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >
    ObjectHandle;

class TESObjectREFR {
public:
  ObjectHandle GetHandle();
};
class ExtraDataList {
public:
  ObjectHandle GetItemDropper() const;
};

template <class T> class NiPointer {
public:
  T *ptr;
};

class BGSInventoryItem {
public:
  class Stack {
  public:
    uint8_t pad[0x18];
    ExtraDataList *extra;
    uint32_t count;
  };
  const Stack *GetStackAt(unsigned auiIndex) const;
  int GetInventoryValue(unsigned auiStackID, bool abScale) const;
};

struct lambda_f3ce97426037ea9a8f185fc32aebff11;
int FUN_140afd210(const lambda_f3ce97426037ea9a8f185fc32aebff11 *self, uint16_t aStackID);
class ContainerMenuBase {
public:
  class ItemSorter {
  public:
    uint8_t pad[0x3c];
  };
protected:
  static bool GetPlayerOwnsItem(const BGSInventoryItem &arTestItem);
  friend int f4m_140afd210::FUN_140afd210(const lambda_f3ce97426037ea9a8f185fc32aebff11 *self, uint16_t aStackID);
};

class BarterMenuTentativeInventoryUIInterface {
public:
  void AddEntry(const BGSInventoryItem &arItem, ObjectHandle ahRealOwnerRef,
                TESBoundObject *apObj, unsigned aStackID,
                ContainerMenuBase::ItemSorter &arSorter);
  bool RemoveEntry(const BGSInventoryItem &arItem, unsigned aStackID);
};

extern TESObjectREFR *DAT_145aa4388;
extern void FUN_141b107a0(unsigned &aiCRC, unsigned auiData,
                          unsigned aInitialValue);
extern bool FUN_14000ac90(const ObjectHandle &aHandle, NiPointer<TESObjectREFR> &out);
extern BSExtraData *FUN_1400985c0(const ExtraDataList *self);

// Q14: the game passes both owner handles through this inline forwarder (argument load order).
__forceinline void Add(BarterMenuTentativeInventoryUIInterface &arList, const BGSInventoryItem &arItem, const ObjectHandle &ahOwner, TESBoundObject *apObj, unsigned aStackID, ContainerMenuBase::ItemSorter &arSorter) {
  arList.AddEntry(arItem, ahOwner, apObj, aStackID, arSorter);
}
struct CountEntry {
  unsigned key;
  int value;
  CountEntry *next;
};
struct NoOpPreviousValueFunctor {};
struct CountKernel;
extern bool FUN_140b01be0(CountKernel *self, CountEntry *apTable,
                          unsigned auiHashValue, unsigned const &aKey,
                          int const &aValue,
                          NoOpPreviousValueFunctor &arPreviousValueHandler);
extern void FUN_140b04250(CountKernel *self);

struct CountKernel {
  unsigned flags;
  unsigned capacity;
  unsigned freeCount;
  unsigned freeIdx;
  CountEntry *sentinel;
  void *allocator;
  CountEntry *entries;
  __forceinline CountEntry *Find(unsigned key) {
    unsigned hash;
    FUN_141b107a0(hash, key, 0);
    CountEntry *match = 0;
    if (entries) {
      CountEntry *e = &entries[hash & (capacity - 1)];
      if (e && e->next) {
        do {
          if (e->key == key) {
            match = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    return match;
  }
  __forceinline bool Get(unsigned key, int &out) {
    CountEntry *e = Find(key);
    bool hit = e != 0;
    if (hit)
      out = e->value;
    return hit;
  }
  static unsigned Hash(unsigned key) {
    unsigned h;
    FUN_141b107a0(h, key, 0);
    return h;
  }
  __forceinline void Set(unsigned key, int value) {
    unsigned hashValue = Hash(key);
    NoOpPreviousValueFunctor functor;
    while (!FUN_140b01be0(this, entries, hashValue, key, value, functor))
      FUN_140b04250(this);
  }
};

// BSTHashMap<unsigned int, int>: 8 bytes before the kernel.
struct CountMap {
  uint64_t pad;
  CountKernel kernel;
  __forceinline void Set(unsigned key, int value) { kernel.Set(key, value); }
  __forceinline bool Get(unsigned key, int &out) { return kernel.Get(key, out); }
};
struct StackCounts {
  CountMap table;
  int total;
};

class BarterMenu {
public:
  uint8_t pad00[0xf0];
  ContainerMenuBase::ItemSorter sellerSorter;
  ContainerMenuBase::ItemSorter playerSorter;
  uint8_t pad168[0x2c0];
  ObjectHandle vendorHandle;
  uint8_t pad42c[0x4c];
  BarterMenuTentativeInventoryUIInterface buyList;
  uint8_t pad479[0x7f];
  BarterMenuTentativeInventoryUIInterface sellList;
};

struct lambda_f3ce97426037ea9a8f185fc32aebff11 {
  BGSInventoryItem *&item;
  StackCounts *&counts;
  bool &removeFromTransfer;
  int &totalWanted;
  int &counter;
  bool &positive;
  BarterMenu *menu;
  bool &usePlayerHandle;
  TESBoundObject *&baseObject;
  bool &buyListChanged;
  bool &sellListChanged;
  NiPointer<TESObjectREFR> &ref;
  BSExtraData *&aliasInstances;
};

// src: PC_PDB_2019 0x140afd210
int FUN_140afd210(const lambda_f3ce97426037ea9a8f185fc32aebff11 *self, uint16_t aStackID) {
  const BGSInventoryItem::Stack *stack = self->item->GetStackAt(aStackID);
  if (stack) {
    int existing = 0;
    self->counts->table.Get(aStackID, existing);
    if (existing != 0 || !self->removeFromTransfer) {
      int remaining = self->totalWanted - abs(self->counter);
      int have = self->removeFromTransfer ? 0 : abs(existing);
      int totalGottenFromStack = stack->count - have;
      if (self->removeFromTransfer) {
        int e = abs(existing);
        if (totalGottenFromStack > e)
          totalGottenFromStack = e;
      }
      if (remaining < totalGottenFromStack)
        totalGottenFromStack = remaining;
      if (!self->positive)
        totalGottenFromStack = -totalGottenFromStack;
      self->counter += totalGottenFromStack;
      int newCount = existing + totalGottenFromStack;
      self->counts->table.Set(aStackID, newCount);
      const BGSInventoryItem &rItem = *self->item;
      int value = rItem.GetInventoryValue(aStackID, false);
      self->counts->total += value * totalGottenFromStack;
      if (newCount > 0) {
        if (!ContainerMenuBase::GetPlayerOwnsItem(*self->item)) {
          ContainerMenuBase::ItemSorter &sorter = self->usePlayerHandle ? self->menu->playerSorter : self->menu->sellerSorter;
          Add(self->menu->buyList, *self->item, self->usePlayerHandle ? DAT_145aa4388->GetHandle() : self->menu->vendorHandle, self->baseObject, aStackID, sorter);
          self->buyListChanged = true;
        }
      } else if (self->menu->buyList.RemoveEntry(*self->item, aStackID)) {
        self->buyListChanged = true;
      }
      if (newCount < 0) {
        if (ContainerMenuBase::GetPlayerOwnsItem(*self->item)) {
          ContainerMenuBase::ItemSorter &sorter = self->usePlayerHandle ? self->menu->playerSorter : self->menu->sellerSorter;
          Add(self->menu->sellList, *self->item, self->usePlayerHandle ? DAT_145aa4388->GetHandle() : self->menu->vendorHandle, self->baseObject, aStackID, sorter);
          self->sellListChanged = true;
        }
      } else if (self->menu->sellList.RemoveEntry(*self->item, aStackID)) {
        self->sellListChanged = true;
      }
      if (!self->ref.ptr) {
        FUN_14000ac90(stack->extra->GetItemDropper(), self->ref);
      }
      if (!self->aliasInstances)
        self->aliasInstances = FUN_1400985c0(stack->extra);
    }
  }
  return abs(self->counter) != self->totalWanted;
}
}   // namespace f4m_140afd210

// @f4 0x140afd650
namespace f4m_140afd650 {
class VisitedItem;

void FUN_140afc6a0(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t FUN_140afd650(VisitedItem* const& item)
{
    FUN_140afc6a0(item);
    return 1;
}
}   // namespace f4m_140afd650

// @f4 0x140afd690
namespace f4m_140afd690 {
// <lambda_14de808ac7286414d64d69972b5ccd23>::operator() (src: PC_PDB_2019 0x140afd690), bound by address
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

struct EntryHandle_140afd690
{
    const unsigned short* GetData() const { return (uiCapacityAndFlag & 0x80000000) ? (const unsigned short*)&pHeap : pHeap; }
    unsigned int uiHandle;            // +0x00
    unsigned int pad04;
    unsigned int uiCapacityAndFlag;   // +0x08
    unsigned int pad0c;
    unsigned short* pHeap;            // +0x10 (or inline data)
    unsigned int uiSize;              // +0x18
};

class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        char pad00[0x10];
        Stack* pNextStack;            // +0x10
    };
    template <class F> BSContainer::ForEachResult ForEachStack(const F& arFunc) const
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (Stack* pStack = pStackData; eResult == BSContainer::kContinue && pStack; pStack = pStack->pNextStack)
            eResult = arFunc(*pStack);
        return eResult;
    }
    void* pObject;
    Stack* pStackData;                // +0x08
};

class BGSInventoryInterface
{
public:
    const BGSInventoryItem* RequestInventoryItem(const unsigned int& arHandle) const;
};
extern BGSInventoryInterface* DAT_1458d4980; // BGSInventoryInterface::pinstance

struct StackLambda_140afd690
{
    const EntryHandle_140afd690* pEntry;
    const unsigned int* puiStackIndex;
    bool* pbFound;
    mutable unsigned int uiIndex;
    mutable unsigned int uiCount;
    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack&) const
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        if (pEntry->GetData()[uiIndex] == uiCount)
        {
            if (uiCount == *puiStackIndex)
                *pbFound = true;
            eResult = (BSContainer::ForEachResult)(*pbFound == false);
            ++uiIndex;
            if (eResult == BSContainer::kContinue && uiIndex == pEntry->uiSize)
                eResult = BSContainer::kStop;
        }
        ++uiCount;
        return eResult;
    }
};

struct Lambda_140afd690
{
    BSContainer::ForEachResult FUN_140afd690(void* apUnused, unsigned int auiStackIndex) const;
    const EntryHandle_140afd690** ppEntry;   // +0x00
    bool* pbFound;                           // +0x08
    const EntryHandle_140afd690* pNewEntry;  // +0x10
};

BSContainer::ForEachResult Lambda_140afd690::FUN_140afd690(void* apUnused, unsigned int auiStackIndex) const
{
    const EntryHandle_140afd690* pEntry = *ppEntry;
    bool* pbFoundLocal = pbFound;
    const BGSInventoryItem* pItem = DAT_1458d4980->RequestInventoryItem(pEntry->uiHandle);
    if (pItem)
    {
        StackLambda_140afd690 kStack = { pEntry, &auiStackIndex, pbFoundLocal, 0, 0 };
        pItem->ForEachStack(kStack);
    }
    if (*pbFound)
        *ppEntry = pNewEntry;
    return (BSContainer::ForEachResult)(*pbFound == false);
}
}   // namespace f4m_140afd690

// @f4 0x140afd7b0
namespace f4m_140afd7b0 {
// Filter for ExtraDataList::CompareList: false for the extra data types 0x20, 0x24 and 0x49, true for all others.
bool FUN_140afd7b0(const BSExtraData* extraData)
{
    switch (extraData->cEtype)
    {
    case 0x20:
    case 0x24:
    case 0x49:
        return false;
    }
    return true;
}
}   // namespace f4m_140afd7b0

// @f4 0x140afdb80
namespace f4m_140afdb80 {
// What the callback receives.
struct Arguments_140afdb80
{
    void*    value;
    int32_t* result;
};

void FUN_140b013b0(void* const* item, Arguments_140afdb80* arguments);

struct Visitor_140afdb80
{
    int FUN_140afdb80(void* const* item);

    void** target; // 0x00
    void*  value;  // 0x08
};

int Visitor_140afdb80::FUN_140afdb80(void* const* item)
{
    if (*item == *target)
    {
        int32_t result = 0;
        Arguments_140afdb80 arguments = { value, &result };
        FUN_140b013b0(item, &arguments);
    }
    return 1;
}
}   // namespace f4m_140afdb80

// @f4 0x140afdbf0
namespace f4m_140afdbf0 {
struct Inner {
    uint64_t f0;
    uint64_t f1;
    uint64_t f2;
    uint64_t f3;
    uint64_t x;
};

struct Outer {
    void* vtbl;
    Inner inner;
};

struct Holder {
    Outer* outer;
    uint32_t* p;
    uint32_t Run(uint32_t val, int unused);
};

void FUN_141b107a0(uint32_t* dst, uint32_t val, uint32_t flag);
uint8_t FUN_1400345a0(Inner* a, uint64_t x, uint32_t n, const uint32_t& k1, const uint32_t& k2, uint8_t* out);
void FUN_1400363d0(Inner* a);

uint32_t Holder::Run(uint32_t val, int unused)
{
    uint32_t orig = val;
    Inner* a = &outer->inner;
    uint8_t out;
    uint32_t v;
    FUN_141b107a0(&v, val, 0);
    uint32_t n = v;
    while (!FUN_1400345a0(a, a->x, n, val, val, &out))
    {
        FUN_1400363d0(a);
    }
    if (orig > *p)
    {
        *p = orig;
    }
    return 1;
}
}   // namespace f4m_140afdbf0
