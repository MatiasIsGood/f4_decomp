// src/f4staging/f4blk_141270000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <intrin.h>

// @f4 0x141276800
namespace f4m_141276800 {
class BSFixedString {
public:
  const char *data;
  BSFixedString();
  BSFixedString(const BSFixedString &);
  ~BSFixedString();
};
class BGSMessage {
public:
  char formData[0x78];
  unsigned flags;
  bool TestFlag(unsigned bit) const { return ((flags >> bit) & 1) != 0; }
};
class BSInputEventReceiver {};
class BSInputEventQueue;
class BSInputDeviceManager;
class BSKeyboardDevice {
public:
  bool IsActive() {
    typedef bool (*Query)(BSKeyboardDevice *);
    return (*reinterpret_cast<Query **>(this))[11](this);
  }
};
class HelpMessageManager;
extern void FUN_141b2d3a0(BSInputEventQueue *self,
                          class BSInputEventReceiver &arReceiver);
extern unsigned int FUN_1404b59f0(BGSMessage const *self,
                                  class BSFixedString &arTextOUT);
extern class BSKeyboardDevice *FUN_141b2bfd0(BSInputDeviceManager *self);
extern void FUN_141277260(HelpMessageManager *self, unsigned int auiIndex);
extern bool DAT_143809ef0;
extern BSInputEventQueue *DAT_145a5fa60;
extern BSInputDeviceManager *DAT_145a5f668;
extern const float DAT_142c48d68;
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext {
  unsigned previous;
  MemoryContext() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x42; }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};
extern const char DAT_142c496c8;
class HelpMessageManager : public BSInputEventReceiver {
public:
  struct Data {
    const BGSMessage *pMessageForm;
    BSFixedString strEvent, strMsg, strContext;
    float fDuration, fInterval, fTimeElapsed;
    unsigned uiShowingsLeft;
    unsigned uiMessageConversionFailures;
    int iGroup;
    bool bActive, bGenerateCompletionEvent;
    Data(const BGSMessage *m, const BSFixedString &e, const BSFixedString &c,
         float d, float i, int max, int g)
        : pMessageForm(m), strEvent(e), strContext(c),
          fDuration(d > 0 ? d : DAT_142c48d68), fInterval(i), fTimeElapsed(0),
          uiShowingsLeft(max > 0 ? static_cast<unsigned>(max) : ~0u),
          uiMessageConversionFailures(0), iGroup(g), bActive(true),
          bGenerateCompletionEvent(true) {}
  };
  char receiverState[32];
  struct Array : BSTArrayHeapAllocator, BSTArrayBase {
    unsigned Find(const BSFixedString &value) const {
      unsigned found = ~0u;
      for (unsigned i = 0; i < size && found == ~0u; ++i)
        if (static_cast<Data *>(data)[i].strEvent.data == value.data)
          found = i;
      return found;
    }
    unsigned push(const Data &value) {
      struct Functor {
        const void *table;
        BSTArrayHeapAllocator *allocator;
      };
      extern const char DAT_142c4a948;
      Functor f = {&DAT_142c4a948, this};
      unsigned index = AddUninitialized(
          reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(f), capacity,
          sizeof(Data));
      f.table = &DAT_142c496c8;
      if (index != ~0u)
        new (static_cast<Data *>(data) + index) Data(value);
      return index;
    }
  } ActiveArray;
  unsigned uiCurrentMessageIndex;
  int iCurrentMessageGroup;
  BSSpinLock HelpMessageArrayLock;
  bool QueueRefreshDescriptions;
  void AddHelpMessage(const BGSMessage *, const BSFixedString &, float, float,
                      int, const BSFixedString &, int);
};
// src: PC_PDB_2019 0x141276800
void HelpMessageManager::AddHelpMessage(const BGSMessage *apMessage,
                                        const BSFixedString &arEvent,
                                        float afDuration, float afInterval,
                                        int aiMaxTimes,
                                        const BSFixedString &arContext,
                                        int aiGroup) {
  MemoryContext memoryContext;
  BSAutoLock<BSSpinLock> lock(HelpMessageArrayLock);
  if (!DAT_143809ef0)
    return;
  if (ActiveArray.Find(arEvent) != ~0u)
    return;
  if (!ActiveArray.size)
    FUN_141b2d3a0(DAT_145a5fa60, *this);
  Data toAdd(apMessage, arEvent, arContext, afDuration, afInterval, aiMaxTimes,
             aiGroup);
  if (toAdd.pMessageForm)
    toAdd.uiMessageConversionFailures =
        FUN_1404b59f0(toAdd.pMessageForm, toAdd.strMsg);
  bool keyboard =
      FUN_141b2bfd0(DAT_145a5f668) && FUN_141b2bfd0(DAT_145a5f668)->IsActive();
  unsigned index = ~0u;
  if (!toAdd.uiMessageConversionFailures || !keyboard) {
    index = ActiveArray.push(toAdd);
  }
  if (index < ActiveArray.size && (!apMessage || !apMessage->TestFlag(1)))
    FUN_141277260(this, index);
}
}   // namespace f4m_141276800

// @f4 0x141276f40
namespace f4m_141276f40 {
struct Item_141276f40 {
    char unk00[0x40];                    
};

struct ItemArray_141276f40 {
    Item_141276f40* data;                
};

struct Source_141276f40 {
    virtual void unk00();
    virtual uint8_t unk08();
};

struct Task_141276f40 {
    char unk00[0x20];                    
    ItemArray_141276f40 items;           
    char unk28[0x10];                    
    uint32_t unk38;                      
    uint32_t unk3c;                      
    BSSpinLock lock;                     
    uint8_t flag48;                      
};

uint32_t FUN_140d06dc0(Source_141276f40* source);
void FUN_1412781b0(ItemArray_141276f40* items, uint32_t count);
void FUN_1412777a0(Item_141276f40* item, Source_141276f40* source);
void FUN_140d06e20(Source_141276f40* source, uint32_t* value, uint32_t arg3, uint32_t arg4);

void FUN_141276f40(Task_141276f40* self, Source_141276f40* source)
{
    BSAutoLock<BSSpinLock> guard(self->lock);

    uint32_t count = FUN_140d06dc0(source);
    FUN_1412781b0(&self->items, count);

    for (uint32_t i = 0; i < count; ++i)
        FUN_1412777a0(&self->items.data[i], source);

    FUN_140d06e20(source, &self->unk38, 4, 4);
    if (source->unk08() >= 5)
        FUN_140d06e20(source, &self->unk3c, 4, 4);

    self->flag48 = 1;
}
}   // namespace f4m_141276f40
