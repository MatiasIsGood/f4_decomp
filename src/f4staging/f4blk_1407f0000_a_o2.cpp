// src/f4staging/f4blk_1407f0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>

// @f4 0x1407fa5a0
namespace f4m_1407fa5a0 {
struct OwnedObject;
struct UnkEventQueue_1407f61e0;

extern __declspec(thread) int32_t DAT_146a8c9c0;
extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;
extern UnkEventQueue_1407f61e0* DAT_1458d32f8;
void FUN_141b0f450(uint64_t*,int*);
void FUN_141b0f2e0(uint64_t*,OwnedObject*,int);
void FUN_141b10fc0(void*);
void FUN_141b11250(void*);
void FUN_1407eebb0(void* storyManager);

struct AllocationContextScope_1407fa5a0
{
    int32_t previous;                  

    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }

    void Leave()
    {
        DAT_146a8c9c0 = previous;
    }
};

struct Object_1407fa5a0
{
    BSTArrayHeapAllocator allocator;   
    BSTArrayBase base;                 
};

static inline void ClearArray_1407fa5a0(Object_1407fa5a0* array)
{
    if (array->allocator.data != 0)
    {
        array->allocator.Deallocate();
        array->base.size = 0;
    }
}

struct Object2_1407fa5a0
{
    uint64_t unk00;                    
    Object_1407fa5a0* object;           
    uint64_t unk10;                    
};

struct StoryTeller_1407fa5a0
{
    uint8_t unk00[0x10];               
    Object_1407fa5a0 array1;            
    Object_1407fa5a0 array2;            
    Object_1407fa5a0 array3;            
    Object_1407fa5a0 array4;            
    Object_1407fa5a0 array5;            
    Object_1407fa5a0 array6;            
    Object_1407fa5a0 array7;            
    Object_1407fa5a0 array8;            
    uint8_t changed;                   
    uint8_t unkD1[0x13];               
    uint32_t count;                    
    uint32_t countCopy1;               
    uint32_t countCopy2;               
    uint8_t unkF0[0x10];               
    Object2_1407fa5a0* entries;          
};

void FUN_1407fa5a0(StoryTeller_1407fa5a0* storyTeller, void* buffer)
{
    AllocationContextScope_1407fa5a0 scope;
    scope.Enter(0x6c);

    ClearArray_1407fa5a0(&storyTeller->array1);
    ClearArray_1407fa5a0(&storyTeller->array2);
    ClearArray_1407fa5a0(&storyTeller->array3);
    ClearArray_1407fa5a0(&storyTeller->array4);
    ClearArray_1407fa5a0(&storyTeller->array5);
    ClearArray_1407fa5a0(&storyTeller->array6);

    if (storyTeller->entries != 0)
    {
        uint32_t remaining = storyTeller->count;
        if (remaining != 0)
        {
            Object2_1407fa5a0* entry = storyTeller->entries;
            while (remaining--)
            {
                if (entry->unk10 != 0)
                {
                    Object_1407fa5a0* object = entry->object;
                    if (object != 0)
                    {
                        ClearArray_1407fa5a0(object);
                        FUN_141b10fc0((void*)&object->base);
                        FUN_141b11250((void*)&object->allocator);
                        if (DAT_1438cce00 != 2)
                            FUN_141b0f450((uint64_t*)&DAT_1438cc980, &DAT_1438cce00);
                        FUN_141b0f2e0((uint64_t*)&DAT_1438cc980, (OwnedObject*)object, 0);
                    }
                    entry->unk10 = 0;
                }
                ++entry;
            }
        }
    }
    else
    {
        storyTeller->count = 0;
    }

    uint32_t finalCount = storyTeller->count;
    storyTeller->countCopy1 = finalCount;
    storyTeller->countCopy2 = finalCount;
    storyTeller->changed = 0;

    ClearArray_1407fa5a0(&storyTeller->array7);
    ClearArray_1407fa5a0(&storyTeller->array8);

    FUN_1407eebb0((*reinterpret_cast<void**>(&DAT_1458d32f8)));
    scope.Leave();
}
}   // namespace f4m_1407fa5a0

// @f4 0x1407fa810
namespace f4m_1407fa810 {
struct Object;
struct Local8;

struct Object
{
	char pad00[0xd0];
	unsigned char ud0;
};

struct Local8
{
	char pad00[0x8];
};

extern unsigned __int64 DAT_1458cf080;
void FUN_1407fc570(unsigned __int64, unsigned int, void*);

void FUN_1407fa810(Object* apThis)
{
	Local8 kLocal8;
	apThis->ud0 = 0;
	FUN_1407fc570(DAT_1458cf080, 0x50, &kLocal8);
	apThis->ud0 = 1;
}
}   // namespace f4m_1407fa810

// @f4 0x1407fa850
namespace f4m_1407fa850 {
class TESQuest;

bool FUN_1405df6f0(TESQuest* arQuest);
void FUN_1405de630(TESQuest* arQuest, bool abFlag);

struct QuestArray : BSTArrayHeapAllocator {
    BSTArrayBase base;
};

class BGSStoryTeller {
public:
    void HandleGoDormant(TESQuest& arQuest);

    uint8_t immediateEventsA[0x88];
    QuestArray infoClearQuestsA;
};

void BGSStoryTeller::HandleGoDormant(TESQuest& arQuest)
{
    if (FUN_1405df6f0(&arQuest)) {
        FUN_1405de630(&arQuest, false);
        return;
    }

    QuestArray* arr = &infoClearQuestsA;
    uint64_t index = arr->base.AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(arr), arr->capacity, 8);
    TESQuest** slot = (TESQuest**)arr->data + index;
    if (slot) {
        *slot = &arQuest;
    }
}
}   // namespace f4m_1407fa850

// @f4 0x1407fada0
namespace f4m_1407fada0 {
// src: PC_PDB_2019 0x1407fada0
struct TESQuest
{
    uint8_t pad0[0xf4];
    uint16_t usFlags;
};

struct QuestArray_1407fada0
{
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    __forceinline void Add(TESQuest* quest)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&heap);
        uint32_t index = base.AddUninitialized(functor, heap.capacity, sizeof(TESQuest*));
        TESQuest** slot = (TESQuest**)heap.data + index;
        if (slot)
            *slot = quest;
    }
};

struct BGSStoryTeller
{
    uint8_t pad0[0x70];
    QuestArray_1407fada0 queuedStopQuests;
    uint8_t pad88[0x18];
    QuestArray_1407fada0 helloTopicQuests;
    QuestArray_1407fada0 greetingTopicQuests;

    void ShutDownQuestHelper(TESQuest& arQuest);
};

void FUN_1405d6fa0(TESQuest* quest);

void BGSStoryTeller::ShutDownQuestHelper(TESQuest& arQuest)
{
    arQuest.usFlags |= 0x80u;
    FUN_1405d6fa0(&arQuest);

    queuedStopQuests.Add(&arQuest);

    uint32_t index = 0;
    uint32_t auiCount;
    {
        QuestArray_1407fada0& list = greetingTopicQuests;
        uint32_t count = list.base.size;
        uint32_t found = 0xFFFFFFFFu;
        uint32_t i = index;
        auiCount = index + 1;
        for (; i < count && found == 0xFFFFFFFFu; ++i)
        {
            if (static_cast<TESQuest**>(list.heap.data)[i] == &arQuest)
                found = i;
        }
        if (found != 0xFFFFFFFFu)
        {
            uint32_t moveCount = auiCount;
            uint32_t tail = count - found - 1;
            if (tail < moveCount)
                moveCount = tail;
            list.base.MoveItems(list.heap.data, found, count - moveCount, moveCount, sizeof(TESQuest*));
            --list.base.size;
        }
    }
    {
        QuestArray_1407fada0& list = helloTopicQuests;
        uint32_t count = list.base.size;
        uint32_t found = 0xFFFFFFFFu;
        for (; index < count && found == 0xFFFFFFFFu; ++index)
        {
            if (static_cast<TESQuest**>(list.heap.data)[index] == &arQuest)
                found = index;
        }
        if (found != 0xFFFFFFFFu)
        {
            uint32_t tail = count - found - 1;
            if (tail < auiCount)
                auiCount = tail;
            list.base.MoveItems(list.heap.data, found, count - auiCount, auiCount, sizeof(TESQuest*));
            --list.base.size;
        }
    }
}
}   // namespace f4m_1407fada0

// @f4 0x1407faf20
namespace f4m_1407faf20 {
struct Arg1;
struct Object;
struct Value2;

void FUN_141b107a0(unsigned int*, unsigned int, unsigned int);

struct HashEntry0
{
	unsigned int key;
	Value2* value;
	HashEntry0* next;
};

struct HashTable0
{
	char pad00[0xc];
	unsigned int capacity;
	char pad10[0x8];
	HashEntry0* sentinel;
	char pad20[0x8];
	HashEntry0* entries;
};

struct HashIter0
{
	HashEntry0* entry;
	bool operator!=(const HashIter0& aOther) const { return entry != aOther.entry; }
	HashEntry0* operator->() const { return entry; }
};

inline HashIter0 Find(HashTable0& aTable, const unsigned int& arKey)
{
	unsigned int hash;
	FUN_141b107a0(&hash, arKey, 0);
	HashEntry0* result = 0;
	if (aTable.entries)
	{
		HashEntry0* entry = &aTable.entries[hash & (aTable.capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == arKey)
				{
					result = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != aTable.sentinel);
		}
	}
	HashIter0 it = { result };
	return it;
}

inline bool Get(HashTable0& aTable, const unsigned int& arKey, Value2*& arValue)
{
	HashIter0 it = Find(aTable, arKey);
	HashIter0 end = { 0 };
	const bool found = it != end;
	if (found)
		arValue = it->value;
	return found;
}

struct Arg1
{
	char pad00[0x14];
	unsigned int u14;
};

#pragma pack(push, 1)
struct Object
{
	char pad00[0xd8];
	HashTable0 kd8;
};
#pragma pack(pop)

struct Value2
{
	char pad00[0x10];
	unsigned int u10;
};



unsigned char FUN_1407faf20(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apArg1->u14;
	Value2* hv0;
	bool r0 = Get(apThis->kd8, v0, hv0);
	if (r0)
	{
	if (hv0)
	{
	if (hv0->u10)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace f4m_1407faf20

// @f4 0x1407fafd0
namespace f4m_1407fafd0 {
extern void FUN_141b107a0(unsigned &aiCRC, unsigned auiData,
                          unsigned aInitialValue);

template <class T1, class T2> struct BSTTuple {
  T1 first;
  T2 second;
};

template <class T> class BSTArray {
public:
  BSTArrayHeapAllocator alloc;
  BSTArrayBase base;
  unsigned size() const { return base.size; }
  T &operator[](unsigned i) { return static_cast<T *>(alloc.data)[i]; }
};
typedef BSTArray<BSTTuple<unsigned, unsigned> > WaitArray;
extern void FUN_14038b790(WaitArray *self, unsigned aiIndex,
                          unsigned aiHowMany);
extern void *FUN_140388be0(WaitArray *self, unsigned arg0);

template <class Key, class Value> struct BSTHashMap {
  struct Entry {
    Key key;
    Value value;
    Entry *next;
  };
  void *allocatorState;
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
};
class BGSStoryTeller {
  void *vtable;
  void *singleton;
  char questArrays[0xd8 - 0x10];
  BSTHashMap<unsigned, WaitArray *> QuestStageWaitMap;

protected:
  void RemoveWaitingStageForQuest(unsigned auiQuestID, unsigned auiStageID, unsigned auiStageItemID);
};

// src: PC_PDB_2019 0x1407fafd0
void BGSStoryTeller::RemoveWaitingStageForQuest(unsigned auiQuestID, unsigned auiStageID, unsigned auiStageItemID) {
  typedef BSTHashMap<unsigned, WaitArray *>::Entry Entry;
  unsigned hash;
  FUN_141b107a0(hash, auiQuestID, 0);
  Entry *found = 0;
  if (QuestStageWaitMap.entries) {
    Entry *cursor = QuestStageWaitMap.entries + ((QuestStageWaitMap.capacity - 1) & size_t(hash));
    if (cursor && cursor->next) {
      do {
        if (cursor->key == auiQuestID) {
          found = cursor;
          break;
        }
        cursor = cursor->next;
      } while (cursor && cursor != QuestStageWaitMap.sentinel);
    }
  }
  bool hit = found != 0;
  WaitArray *pArray;
  if (hit)
    pArray = found->value;
  if (hit && pArray) {
    unsigned uiIndex = (unsigned)-1;
    for (unsigned i = 0; i < pArray->size() && uiIndex == (unsigned)-1; ++i) {
      if ((*pArray)[i].first == auiStageID && (*pArray)[i].second == auiStageItemID)
        uiIndex = i;
    }
    if (uiIndex != (unsigned)-1) {
      FUN_14038b790(pArray, uiIndex, 1);
      if (pArray->size() == 0) {
        unsigned eraseHash;
        FUN_141b107a0(eraseHash, auiQuestID, 0);
        if (QuestStageWaitMap.entries) {
          Entry *entry = QuestStageWaitMap.entries + ((QuestStageWaitMap.capacity - 1) & size_t(eraseHash));
          if (entry->next) {
            Entry *previous = 0;
            do {
              if (entry->key == auiQuestID) {
                Entry *next = entry->next;
                if (next == QuestStageWaitMap.sentinel) {
                  if (previous)
                    previous->next = QuestStageWaitMap.sentinel;
                  entry->next = 0;
                } else {
                  entry->next = 0;
                  memcpy_s(entry, sizeof(Entry), next, sizeof(Entry));
                  next->next = 0;
                }
                ++QuestStageWaitMap.freeCount;
                break;
              }
              previous = entry;
              entry = entry->next;
            } while (entry != QuestStageWaitMap.sentinel);
          }
        }
        FUN_140388be0(pArray, 1);
      }
    }
  }
}
}   // namespace f4m_1407fafd0
