// src/f4staging/f4blk_1405e0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSimpleList.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "TESForm.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <new>
#include "BSFixedString.h"

// @f4 0x1405e9070
namespace f4m_1405e9070 {
struct GridEntry_1405e9070
{
    void* vtable_00;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
    void* field_28;
    void* field_30;
    void* field_38;
    unsigned int field_40;
    unsigned char kind_44;
};

struct Grid
{
    void* field_00;
    void* field_08;
    unsigned int size_10;
};

GridEntry_1405e9070** FUN_1401d2d00(Grid* grid, unsigned int x, unsigned int y);
int FUN_1405ea7c0(GridEntry_1405e9070* entry, void* target);

int FUN_1405e9070(Grid* grid, void** target, GridEntry_1405e9070* only)
{
    int ok = 1;
    for (unsigned int x = 0; x < grid->size_10 && ok == 1; ++x)
    {
        for (unsigned int y = 0; y < grid->size_10 && ok == 1; ++y)
        {
            GridEntry_1405e9070* entry = *FUN_1401d2d00(grid, x, y);
            if (entry && entry->kind_44 == 8)
            {
                if (only)
                {
                    if (only != entry)
                        continue;
                    only = 0;
                }
                ok = FUN_1405ea7c0(entry, *target);
            }
        }
    }
    return ok;
}
}   // namespace f4m_1405e9070

// @f4 0x1405e9120
namespace f4m_1405e9120 {
// FUN_1405e9120

// src: PC_PDB_2019 (BSScrapArray<T> = BSTArray<T, BSScrapArrayAllocator>)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    T& operator[](uint32_t auiIndex)
    {
        return static_cast<T*>(data)[auiIndex];
    }
};

// src: PC_PDB_2019 (0x140130540 ?IsCompiledFile@TESFile@@QEBA_NXZ)
class TESFile {
public:
    bool IsCompiledFile() const;
};

// src: PC_PDB_2019 (0x1405de450 ?LoadAllChildDataFromFile@TESQuest@@QEAAXPEAVTESFile@@AEAV?$BSScrapArray@PEAVTESForm@@@@@Z)
class TESQuest {
public:
    uint8_t pad_00[0xF4];
    uint16_t flags;

    void LoadAllChildDataFromFile(TESFile* apFile, BSScrapArray<TESForm*>& arForms);
};

// src: reasoned name (TESDataHandler compiled file list slice)
class TESDataHandler {
public:
    uint8_t pad_00[0xFA8];
    TESFile* activeFile;
    BSSimpleList<TESFile*> files;
};

// src: reasoned name (functor holding quest and form scrap arrays)
struct QuestChildLoadFunctor {
    BSScrapArray<TESQuest*>* quests;
    BSScrapArray<TESForm*>* forms;
};

extern "C" int FUN_1405e4390(QuestChildLoadFunctor* apFunctor, TESFile* apFile);

// Iterate compiled files in TESDataHandler, loading quest child data for each non-active compiled file,
// then dispatch the active file through FUN_1405e4390 if present.
// src: reasoned name
int LoadQuestChildDataFromCompiledFiles(TESDataHandler* apDataHandler, QuestChildLoadFunctor* apFunctor)
{
    int iResult = 1;
    BSSimpleList<TESFile*>* pNode = &apDataHandler->files;
    while (pNode && (pNode->m_pkNext || pNode->m_item))
    {
        TESFile* pFile = pNode->m_item;
        pNode = pNode->m_pkNext;
        if (pFile->IsCompiledFile() && pFile != apDataHandler->activeFile)
        {
            for (uint32_t i = 0; i < apFunctor->quests->size; ++i)
            {
                TESQuest* pQuest = (*apFunctor->quests)[i];
                pQuest->LoadAllChildDataFromFile(pFile, *apFunctor->forms);
                pQuest->flags |= 0x8000;
            }
            iResult = 1;
        }
    }

    if (apDataHandler->activeFile)
    {
        iResult = FUN_1405e4390(apFunctor, apDataHandler->activeFile);
    }
    return iResult;
}
}   // namespace f4m_1405e9120

// @f4 0x1405e9220
namespace f4m_1405e9220 {
class TESObjectREFR;
template <class T> struct BSTArrayIterator {
  T *ptr;
  template <class A> BSTArrayIterator(const A &array, unsigned index) {
    if (array.size == 0)
      ptr = 0;
    else
      ptr = static_cast<T *>(array.data) + index;
  }
  T &operator*() const { return *ptr; }
  bool operator!=(const BSTArrayIterator &other) const {
    return ptr != other.ptr;
  }
  BSTArrayIterator &operator++() {
    ++ptr;
    return *this;
  }
};
struct RefArray : BSTArrayHeapAllocator, BSTArrayBase {
  BSTArrayIterator<TESObjectREFR *> begin() const {
    return BSTArrayIterator<TESObjectREFR *>(*this, 0);
  }
  BSTArrayIterator<TESObjectREFR *> end() const {
    return BSTArrayIterator<TESObjectREFR *>(*this, size);
  }
};
extern void FUN_141b107a0(unsigned &, unsigned, unsigned);
struct PersistentRefMap {
  struct Entry {
    unsigned key;
    RefArray *refs;
    Entry *next;
  };
  void *policy;
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  bool Get(unsigned key, RefArray *&out) const {
    unsigned hash;
    FUN_141b107a0(hash, key, 0);
    Entry *found = 0;
    if (entries) {
      Entry *slot = entries + (size_t(hash) & (capacity - 1));
      if (slot && slot->next)
        do {
          if (slot->key == key) {
            found = slot;
            break;
          }
          slot = slot->next;
        } while (slot && slot != sentinel);
    }
    bool exists = found != 0;
    if (exists)
      out = found->refs;
    return exists;
  }
};
extern BSSpinLock DAT_1459d97e0;
namespace BSContainer {
enum ForEachResult { Stop, Continue };
}
namespace {
class CheckRefAgainstConditionsFunc {
public:
  BSContainer::ForEachResult FUN_1405f02a0(TESObjectREFR *);
};
} // namespace
class TESWorldSpace {
  char worldData[0x98];
  PersistentRefMap fixedPersistentRefMap;

public:
  void FUN_140492e90(int &, int &);
  void FUN_140492f00(int &, int &);
  template <class F>
  BSContainer::ForEachResult ForEachFixedPersistentRef(F &aFunc,
                                                       unsigned auiStartKey);
};
// src: PC_PDB_2019 0x1405e9220
template <>
BSContainer::ForEachResult
TESWorldSpace::ForEachFixedPersistentRef(CheckRefAgainstConditionsFunc &aFunc,
                                         unsigned auiStartKey) {
  using namespace BSContainer;
  DAT_1459d97e0.Lock();
  int istartx, istarty, iendx, iendy;
  FUN_140492e90(istartx, istarty);
  FUN_140492f00(iendx, iendy);
  int y;
  if (auiStartKey != 0x7fff7fff) {
    istartx = static_cast<short>(auiStartKey >> 16);
    y = static_cast<short>(auiStartKey);
  } else
    y = istarty;
  ForEachResult result = Continue;
  for (int x = istartx; x < iendx && result == Continue; ++x, y = istarty) {
    for (; y < iendy && result == Continue; ++y) {
      unsigned key = (unsigned(x) << 16) | static_cast<unsigned short>(y);
      RefArray *refs = 0;
      if (fixedPersistentRefMap.Get(key, refs) && refs) {
        result = Continue;
        auto &&it = refs->begin();
        auto end = refs->end();
        if (it != end) {
          do {
            result = aFunc.FUN_1405f02a0(*it);
            if (result != Continue)
              goto nextCell;
          } while (++it != end);
        }
      }
    nextCell:
      continue;
    }
  }
  DAT_1459d97e0.Unlock();
  return result;
}
}   // namespace f4m_1405e9220

// @f4 0x1405e9440
namespace f4m_1405e9440 {
namespace BSContainer {enum ForEachResult { Stop,Continue };}
enum ENUM_FORM_ID { FORM_NONE=0 };
namespace {class CheckRefAgainstConditionsFunc;}
class TESWorldSpace:public TESForm {
public:
 BSContainer::ForEachResult FUN_1405e9220(CheckRefAgainstConditionsFunc&,unsigned int);
 BSContainer::ForEachResult FUN_1405ea560(CheckRefAgainstConditionsFunc&);
};
template <class T>
class BSTArrayConstIterator {
public:
    BSTArrayConstIterator() : item(nullptr) {}
    explicit BSTArrayConstIterator(const T* item) : item(item) {}
    const T& operator*() const { return *item; }
    bool operator!=(const T* end) const { return item != end; }
    BSTArrayConstIterator& operator++() {
        ++item;
        return *this;
    }

private:
    const T* item;
};

// src: PC_PDB_2019, array bases and iteration over occupied elements
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayConstIterator<T> begin() const {
        if (size == 0)
            return BSTArrayConstIterator<T>();
        return BSTArrayConstIterator<T>(static_cast<const T*>(this->data));
    }

    const T* EndPointer() const {
        if (size == 0)
            return nullptr;
        return static_cast<const T*>(this->data) + size;
    }
    T operator[](uint32_t index) const { return static_cast<const T*>(this->data)[index]; }

};


namespace {
// Field meanings inferred from the current packet's continuation protocol.
template<class F>class ForEachWorldSpaceFunctor {
public:
 unsigned int currentKey,resumeKey;BSContainer::ForEachResult result;F& function;
 TESWorldSpace* startingWorld;bool started;
 BSContainer::ForEachResult operator()(TESForm* form) {
  TESWorldSpace* world=static_cast<TESWorldSpace*>(form);
  if(!started) {if(!startingWorld||startingWorld==world)started=true;}
  if(started) {
   if(currentKey==resumeKey)result=world->FUN_1405ea560(function);
   if(result==BSContainer::Continue) {result=world->FUN_1405e9220(function,currentKey);currentKey=resumeKey;}
  }
  return result;
 }
};
}
class TESDataHandler {
public:
 unsigned char precedingFields[104];BSTArray<TESForm*> pFormArrayA[159];
 template<class F>void ForEachFormOfType(ENUM_FORM_ID aeType,F& arFunc);
};
// src: PC_PDB_2019 0x1405e9440
template<>void TESDataHandler::ForEachFormOfType<ForEachWorldSpaceFunctor<CheckRefAgainstConditionsFunc> >(ENUM_FORM_ID aeType,ForEachWorldSpaceFunctor<CheckRefAgainstConditionsFunc>& arFunc) {
 const BSTArray<TESForm*>& forms=pFormArrayA[aeType];
 BSTArrayConstIterator<TESForm*> it=forms.begin();
 TESForm* const* last=forms.EndPointer();
 for(;it!=last;++it) {
  if(*it && arFunc(*it)==BSContainer::Stop)break;
 }
}
}   // namespace f4m_1405e9440

// @f4 0x1405e9500
namespace f4m_1405e9500 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct ListOwner {
    uint8_t field_00[0x68];
    PointerArray lists[1];
};

int FUN_1405f0450(void* context, void* item);

void FUN_1405e9500(ListOwner* owner, int index, void* context)
{    PointerArray& list = owner->lists[index];
    for (void* item : list) {
        if (item != nullptr && FUN_1405f0450(context, item) == 0) {
            break;
        }
    }
}
}   // namespace f4m_1405e9500

// @f4 0x1405e9570
namespace f4m_1405e9570 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct ListOwner {
    uint8_t field_00[0x68];
    PointerArray lists[1];
};

int FUN_1405f08a0(void* context, void* item);

void FUN_1405e9570(ListOwner* owner, int index, void* context)
{    PointerArray& list = owner->lists[index];
    for (void* item : list) {
        if (item != nullptr && FUN_1405f08a0(context, item) == 0) {
            break;
        }
    }
}
}   // namespace f4m_1405e9570

// @f4 0x1405e95e0
namespace f4m_1405e95e0 {
struct FormRecord;
struct FormVisitor;
int32_t FUN_1405f0ac0(FormVisitor* visitor, FormRecord* record);

struct FormArray
{
    FormRecord** entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;

};

struct FormRegistry
{
    unsigned char registryState[0x68];
    FormArray groups[1];

    void FUN_1405e95e0(int32_t group, FormVisitor* visitor);
};

void FormRegistry::FUN_1405e95e0(int32_t group, FormVisitor* visitor)
{
    const FormArray& forms = groups[group];
    FormRecord** cursor = 0;
    if (forms.count)
        cursor = forms.entries;
    FormRecord** end = 0;
    if (forms.count)
        end = forms.entries + forms.count;
    for (; cursor != end; ++cursor)
    {
        FormRecord* record = *cursor;
        if (record && FUN_1405f0ac0(visitor, record) == 0)
            break;
    }
}
}   // namespace f4m_1405e95e0

// @f4 0x1405e9650
namespace f4m_1405e9650 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A form.  src: RTTI; layout src: modding community (TESForm, form type at +0x1a)
class TESForm {
public:
    uint8_t pad00[0x1a];
    uint8_t formType;
    uint8_t pad1B[0x5];
};

// Form types.  src: modding community (CommonLibF4 ENUM_FORM_ID values)
enum ENUM_FORM_ID {
    kRACE = 0x11,
    kLCTN = 0x6b
};

// A quest.  src: RTTI; layout src: reasoned (flags at +0xf4)
class TESQuest : public TESForm {
public:
    // TESQuest::FreeAllChildData  // src: modding community (Buffout 4 PDB)
    void FUN_1405de630(bool force);

    bool IsFlag8000() const { return (flags & 0x8000) != 0; }
    bool IsFlag4000() const { return (flags & 0x4000) != 0; }

    uint8_t pad20[0xd4];
    uint16_t flags;
};

// The story manager.  src: RTTI
class BGSStoryTeller {
public:
    // BGSStoryTeller::GetIsQuestStarted  // src: modding community (Buffout 4 PDB)
    bool FUN_1400d9f10(TESQuest* quest);
};

// The story manager.  src: reasoned
extern BGSStoryTeller* DAT_1458d0778;

// _lambda_2c04837f51d7f4466d1e8aeddc1a2de5_: frees the child data of the quests that are not running (its type has no
// name in C++).
struct FreeQuestData2c04837f {
    BSContainer::ForEachResult operator()(TESForm* form)
    {
        TESQuest* quest = static_cast<TESQuest*>(form);
        if (quest->IsFlag8000() && (quest->IsFlag4000() || !DAT_1458d0778->FUN_1400d9f10(quest))) {
            quest->FUN_1405de630(false);
        }
        return BSContainer::kContinue;
    }
};

// The game's form tables.  src: RTTI; layout src: reasoned (one array of forms per form type at +0x68)
class TESDataHandler {
public:
    // TESDataHandler::ForEachFormOfType<_lambda_2c04837f51d7f4466d1e8aeddc1a2de5_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void FUN_1405e9650(ENUM_FORM_ID type, F& functor);

    uint8_t pad00[0x68];
    BSTArray<TESForm*, BSTArrayHeapAllocator> formArrays[0x9f];
};

// Calls the functor on each form of one type until it says to stop.
template <>
void TESDataHandler::FUN_1405e9650<FreeQuestData2c04837f>(ENUM_FORM_ID type, FreeQuestData2c04837f& functor)
{
    for (TESForm*& form : formArrays[type]) {
        if (form && functor(form) == BSContainer::kStop) {
            break;
        }
    }
}
}   // namespace f4m_1405e9650

// @f4 0x1405e96e0
namespace f4m_1405e96e0 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct ListOwner {
    uint8_t field_00[0x68];
    PointerArray lists[1];
};

int FUN_1405e42c0(void* context, void* item);

void FUN_1405e96e0(ListOwner* owner, int index, void* context)
{    PointerArray& list = owner->lists[index];
    for (void* item : list) {
        if (item != nullptr && FUN_1405e42c0(context, item) == 0) {
            break;
        }
    }
}
}   // namespace f4m_1405e96e0

// @f4 0x1405e98a0
namespace f4m_1405e98a0 {

class BGSDialogueBranch;
class TESQuest;
// src: RTTI for the form type and its TESForm base.
class TESTopicInfo : public TESForm {};

// src: RTTI for the component and base classes, reasoned name for the localized text.
class TESFullName : public BaseFormComponent {
public:
    BSFixedString fullName;
};

// src: RTTI for the form and its bases, reasoned names for the dialogue fields.
class TESTopic : public TESForm, public TESFullName {
public:
    uint32_t GetTopicInfoCount() const { return topicInfos.size; }
    TESTopicInfo* GetTopicInfo(uint32_t index) const
    {
        return static_cast<TESTopicInfo* const*>(topicInfos.data)[index];
    }

    uint32_t dialogueData;
    float priority;
    BGSDialogueBranch* ownerBranch;
    TESQuest* ownerQuest;
    BSFixedString formEditorID;
    BSTArray<TESTopicInfo*, BSTArrayHeapAllocator> topicInfos;
};

class BGSSaveLoadGame {
public:
    // src: PC_PDB_2019 0x140cdc9d0
    void UnloadForm(TESForm* form, bool remove);
};

// src: reasoned name for the save/load manager singleton.
extern BGSSaveLoadGame* DAT_145a73360;

namespace BSContainer {
    // src: PC_PDB_2019 for the enum, reasoned name for the continue value.
    enum ForEachResult : int { kContinue = 1 };
}

// src: reasoned names for the map's occupied entries and its allocator state.
typedef BSTArray<TESTopic*, BSTArrayHeapAllocator> DialogueTopics;

struct TopicIter {
    explicit TopicIter(TESTopic* const* position) : ptr(position) {}
    TESTopic* const* ptr;
};

struct DialogueBranchEntry {
    BGSDialogueBranch* branch;
    DialogueTopics* topics;
    DialogueBranchEntry* next;
};

struct UnloadTopicInfos;

struct DialogueBranchTable {
    void ForEachImpl(const UnloadTopicInfos& aFunctor) const;

    uint32_t firstFree;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const DialogueBranchEntry* sentinel;
    void* allocatorContext;
    const DialogueBranchEntry* entries;
};

// src: reasoned name for the closure that unloads each topic's info forms.
struct UnloadTopicInfos {
    BSContainer::ForEachResult& result;
};

// src: PC_PDB_2019 0x1405e98a0
void DialogueBranchTable::ForEachImpl(const UnloadTopicInfos& aFunctor) const
{
    const DialogueBranchEntry* bucketStorage = entries;
    const DialogueBranchEntry* current = nullptr;
    const DialogueBranchEntry* limit = nullptr;
    // Q14: Keep the initial scan and the end lookup in traversal order.
    if (bucketStorage != nullptr) {
        current = bucketStorage;
        limit = bucketStorage + capacity;
        while (current < limit ? current->next == nullptr : false) {
            ++current;
        }
    }
    const DialogueBranchEntry* end = entries ? entries + capacity : nullptr;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (; current != end && result == BSContainer::kContinue;) {
        const DialogueTopics* topics = current->topics;
        if (topics) {
            BSContainer::ForEachResult& topicResult = aFunctor.result;
            TopicIter start(topics->size == 0 ? nullptr :
                static_cast<TESTopic* const*>(topics->data));
            TopicIter finish(topics->size == 0 ? nullptr :
                static_cast<TESTopic* const*>(topics->data) + topics->size);

            const auto unloadTopic = [&topicResult](const TESTopic* topic) {
                uint32_t index = 0;
                const uint32_t& infoCount = topic->topicInfos.size;
                // Q14: Preserve the bounds check at the start of each iteration.
                while (index < infoCount ? index != infoCount : false) {
                    TESTopicInfo* info = topic->GetTopicInfo(index);
                    DAT_145a73360->UnloadForm(info, false);
                    ++index;
                }
                topicResult = BSContainer::kContinue;
            };

            for (; start.ptr != finish.ptr; ++start.ptr) {
                unloadTopic(*start.ptr);
            }
        }
        result = aFunctor.result;
        do {
            ++current;
        } while (current < limit && !current->next);
    }
}
}   // namespace f4m_1405e98a0

// @f4 0x1405e99e0
namespace f4m_1405e99e0 {
class BGSLocation : public TESForm {};

class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();
    void SaveFormID(const TESForm* apForm, unsigned auiVersion);
    void SaveDataEndian(const void* apData, unsigned auiLength, unsigned auiSize, unsigned auiVersion);
    void SaveData(const unsigned* apValues, unsigned auiLength, unsigned auiVersion)
    {
        if (auiLength == 1) {
            unsigned uiValue = *apValues;
            unsigned uiEnd = uiPosition + sizeof(uiValue);
            if (uiEnd > uiCapacity)
                ExpandBuffer(uiEnd);
            *reinterpret_cast<unsigned*>(pBuffer + uiPosition) = uiValue;
            uiPosition = uiEnd;
        } else {
            SaveDataEndian(apValues, auiLength, sizeof(unsigned), auiVersion);
        }
    }

protected:
    void ExpandBuffer(unsigned auiSize);
    // Field names inferred from the buffer operations.
    unsigned char* pBuffer;
    unsigned uiCapacity;
    unsigned uiPosition;
};

struct lambda_5b4d7653ebb31ef07cbd58b968724462
{
    BGSSaveGameBuffer* pBuffer; // name inferred

    void operator()(unsigned key, BGSLocation* location) const
    {
        pBuffer->SaveData(&key, 1, 0);
        pBuffer->SaveFormID(location, 0);
    }
};

template <class K, class V> struct BSTScatterTableDefaultKVStorage
{
    K key;
    V value;
};
template <class K, class V, template <class, class> class S>
struct BSTScatterTableEntry : S<K,V> { BSTScatterTableEntry* pNext; };
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class E> struct BSTScatterTableHeapAllocator {};
template <class K, class V, template <class, class> class S, class Hash, class Alloc, unsigned N>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<K,V,S> entry_type;
    typedef Hash hash_policy_type;
    typedef Alloc allocator_type;
};
template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    unsigned uiSize;
    unsigned uiFree;
    unsigned uiLastFree;
    typename Traits::entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    typedef typename Traits::entry_type Entry;
    Entry* pTable;

    struct Iterator
    {
        const Entry* current;
        const Entry* limit;

        bool IsFree() const
        {
            return current < limit ? current->pNext == 0 : false;
        }

        void operator++()
        {
            do { ++current; } while (IsFree());
        }

        Iterator(const Entry* end) : current(end), limit(end) {}
        bool operator!=(const Iterator& other) const { return current != other.current; }

        Iterator(const BSTScatterTableBase& table) : current(0), limit(0)
        {
            if (table.pTable)
            {
                limit = table.pTable + table.uiSize;
                current = table.pTable;
                while (IsFree())
                    ++current;
            }
        }
    };

    Iterator begin() const { return Iterator(*this); }
    Iterator end() const { return Iterator(pTable ? pTable + this->uiSize : 0); }

    // src: PC_PDB_2019 0x1405e99e0
    template <class F> void ForEachImpl(const F& aFunctor) const
    {
        Iterator it = begin();
        Iterator last = end();
        for (; it != last; ++it)
            aFunctor(it.current->key, it.current->value);
    }

};

typedef BSTScatterTableEntry<unsigned, BGSLocation*, BSTScatterTableDefaultKVStorage> LocationEntry;
typedef BSTScatterTableTraits<unsigned, BGSLocation*, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned>, BSTScatterTableHeapAllocator<LocationEntry>, 8> LocationTraits;
template void BSTScatterTableBase<LocationTraits>::ForEachImpl(const lambda_5b4d7653ebb31ef07cbd58b968724462&) const;
}   // namespace f4m_1405e99e0

// @f4 0x1405e9c20
namespace f4m_1405e9c20 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// The buffer a save game is written to.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (the
// data at +8, its capacity at +0x10, the bytes written at +0x14)
class BGSSaveGameBuffer {
public:
    // BGSSaveGameBuffer::SaveFormID  // src: modding community (Buffout 4 PDB)
    void FUN_140d09a20(uint32_t formID, uint32_t flags);
    // BGSSaveGameBuffer::SaveFormID  // src: modding community (Buffout 4 PDB)
    void FUN_140d09aa0(TESForm* form, uint32_t flags);
    // BGSSaveGameBuffer::ExpandBuffer  // src: modding community (Buffout 4 PDB)
    void FUN_140d0a110(uint32_t size);

    // Writes one value.  src: modding community (Buffout 4 PDB, name)
    template <class T>
    void SaveSimpleData(T value)
    {
        uint32_t newSize = size + sizeof(T);
        if (newSize > capacity) {
            FUN_140d0a110(newSize);
        }
        *reinterpret_cast<T*>(data + size) = value;
        size = newSize;
    }

    uint64_t pad00;
    char* data;
    uint32_t capacity;
    uint32_t size;
};

// A hash table: form ids to counts.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class CountTable {
public:
    struct Entry {
        uint32_t key;
        uint32_t value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_cfce860408249e45e758144a5a413bba_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void FUN_1405e9c20(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_cfce860408249e45e758144a5a413bba_: saves each key with its count (its type has no name in C++).
struct SaveCounts {
    BSContainer::ForEachResult operator()(uint32_t& key, uint32_t& count)
    {
        buffer->FUN_140d09a20(key, 0);
        buffer->SaveSimpleData(count);
        return BSContainer::kContinue;
    }

    BGSSaveGameBuffer*& buffer;
};

// Calls the functor on each used entry until it says to stop.
template <>
void CountTable::FUN_1405e9c20<SaveCounts>(SaveCounts& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_1405e9c20

// @f4 0x1405e9d10
namespace f4m_1405e9d10 {
class BGSDialogueBranch;

class TESTopic
{
public:
    void ClearSaidOnceInfos();
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator
    {
        T* p;
        const_iterator(T* ap) : p(ap) {}
        T& operator*() const { return *p; }
        const_iterator& operator++() { ++p; return *this; }
        bool operator!=(const const_iterator& o) const { return p != o.p; }
    };

    const_iterator begin() const
    {
        return const_iterator(!size ? 0 : static_cast<T*>(data));
    }

    const_iterator end() const
    {
        return const_iterator(!size ? 0 : static_cast<T*>(data) + size);
    }
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
    uint64_t uiHeader;
    Entry* pEntries;
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value mapped_type;
    typedef Allocator allocator_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
};

class TESQuest
{
public:
    class ClearAllSaidOnceInfosFunctor
    {
    public:
        void operator()(TESTopic* apTopic) const
        {
            apTopic->ClearSaidOnceInfos();
        }
    };

    template <class Functor>
    class ForEachTopicFunctor
    {
    public:
        const Functor& rFunctor;

        void operator()(const BSTScatterTableEntry<BGSDialogueBranch*, BSTArray<TESTopic*>*, BSTScatterTableDefaultKVStorage>& arEntry) const
        {
            BSTArray<TESTopic*>* pTopics = arEntry.value;
            if (pTopics)
            {
                for (BSTArray<TESTopic*>::const_iterator pIt = pTopics->begin(), pEnd = pTopics->end(); pIt != pEnd; ++pIt)
                {
                    rFunctor(*pIt);
                }
            }
        }
    };
};

template <class Traits>
struct BSTScatterTableBase
{
    typedef typename Traits::entry_type entry_type;
    typedef typename Traits::allocator_type allocator_type;

    struct const_iterator
    {
        const entry_type* pCur;
        const entry_type* pEnd;

        const_iterator() : pCur(0), pEnd(0) {}

        const_iterator(const entry_type* apStart, const entry_type* apEnd) : pCur(apStart), pEnd(apEnd) {}

        void AdvanceToValid()
        {
            while (pCur < pEnd ? pCur->pNext == 0 : false)
                ++pCur;
        }

        const entry_type& operator*() const { return *pCur; }

        const_iterator& operator++()
        {
            do
            {
                ++pCur;
            } while (pCur < pEnd && !pCur->pNext);
            return *this;
        }

        bool operator!=(const const_iterator& arOther) const { return pCur != arOther.pCur; }
    };

    uint32_t uiFlags;
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiLastFree;
    entry_type* pSentinel;
    allocator_type kAllocator;

    const_iterator begin() const
    {
        const_iterator it;
        const entry_type* pEntries = kAllocator.pEntries;
        if (pEntries)
        {
            it.pCur = pEntries;
            it.pEnd = pEntries + uiSize;
            it.AdvanceToValid();
        }
        return it;
    }

    const_iterator end() const
    {
        const entry_type* pEntries = kAllocator.pEntries;
        const entry_type* pEnd = pEntries ? (pEntries + uiSize) : 0;
        return const_iterator(pEnd, pEnd);
    }

protected:
    template <class Functor>
    void ForEachImpl(const Functor& aFunctor) const;
};

typedef BSTScatterTableTraits<
    BGSDialogueBranch*,
    BSTArray<TESTopic*, BSTArrayHeapAllocator>*,
    BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<BGSDialogueBranch*>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSDialogueBranch*, BSTArray<TESTopic*, BSTArrayHeapAllocator>*, BSTScatterTableDefaultKVStorage> >,
    8>
    BranchTopicTableTraits;

// src: PC_PDB_2019 0x1405e9d10
template <>
template <>
void BSTScatterTableBase<BranchTopicTableTraits>::ForEachImpl<TESQuest::ForEachTopicFunctor<TESQuest::ClearAllSaidOnceInfosFunctor> >(
    const TESQuest::ForEachTopicFunctor<TESQuest::ClearAllSaidOnceInfosFunctor>& aFunctor) const
{
    const_iterator it = begin();
    const_iterator endIt = end();
    for (; it != endIt; ++it)
    {
        aFunctor(*it);
    }
}
}   // namespace f4m_1405e9d10

// @f4 0x1405e9df0
namespace f4m_1405e9df0 {
class BGSDialogueBranch;  // src: RTTI

// src: RTTI
class TESFullName {
public:
    virtual ~TESFullName();

    const char* fullName;  // src: reasoned name
};

// src: RTTI. Field names describe dialogue topic data.
class TESTopic : public TESForm, public TESFullName {
public:
    uint8_t topicFlags;
    uint8_t dialogueType;
    uint16_t subtype;
    uint32_t subtypeName;
    BGSDialogueBranch* ownerBranch;
};

// src: modding community
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin() { return size == 0 ? 0 : static_cast<T*>(this->data); }
    T* end() { return size == 0 ? 0 : static_cast<T*>(this->data) + size; }

    template <class Functor>
    void ForEach(Functor& aFunctor)
    {
        T* current = begin();
        T* last = end();
        for (; current != last; ++current) {
            if (!aFunctor(*current))
                break;
        }
    }
};

// src: PC_PDB_2019
class TESQuest {
public:
    class ContainsDialogueOfSubtypeFunctor {
    public:
        TESTopic* topic;  // src: reasoned name
        BGSDialogueBranch* branch;  // src: reasoned name
        uint32_t subtype;  // src: reasoned name

        bool operator()(TESTopic* aTopic)
        {
            if ((!branch || aTopic->ownerBranch == branch) && aTopic->subtype == subtype)
                topic = aTopic;
            return topic == 0;
        }
    };

    template <class Functor>
    class ForEachTopicFunctor {
    public:
        Functor& rFunctor;

        void operator()(BGSDialogueBranch*, BSTArray<TESTopic*, BSTArrayHeapAllocator>* aTopics) const
        {
            if (aTopics)
                aTopics->ForEach(rFunctor);
        }
    };
};

// src: PC_PDB_2019
struct BSTScatterTableDefaultKVStorage;

template <class Key>
struct BSTScatterTableDefaultHashPolicy;

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

template <class Entry>
struct BSTScatterTableHeapAllocator {
    uint64_t allocationState;  // src: reasoned name
    Entry* entries;  // src: reasoned name
};

template <class Key, class Value, class Storage, class Hash, class Allocator, unsigned Alignment>
struct BSTScatterTableTraits {
    typedef BSTScatterTableEntry<Key, Value, Storage> Entry;
    typedef Allocator EntryAllocator;
};

template <class Traits>
class BSTScatterTableBase {
    typedef typename Traits::Entry Entry;

    // src: reasoned names for the hash table state
    uint32_t hashShift;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;
    typename Traits::EntryAllocator allocator;

    // src: reasoned name
    class ConstIterator {
    public:
        ConstIterator() : current(0), last(0) {}
        explicit ConstIterator(const Entry* aLast) : current(aLast), last(aLast) {}

        void Reset(const Entry* aCurrent, const Entry* aLast)
        {
            last = aLast;
            current = aCurrent;
            const Entry*& entry = current;
            while (entry < aLast ? entry->next == 0 : false)
                ++entry;
        }

        void operator++()
        {
            do {
                ++current;
            } while (current < last && !current->next);
        }

        bool operator!=(const ConstIterator& other) const { return current != other.current; }

        const Entry* operator->() const { return current; }

    private:
        const Entry* current;
        const Entry* last;
    };

    ConstIterator begin() const
    {
        const Entry* entries = allocator.entries;
        ConstIterator iter;
        if (entries)
            iter.Reset(entries, entries + capacity);
        return iter;
    }

    ConstIterator end() const
    {
        const Entry* entries = allocator.entries;
        if (entries)
            return ConstIterator(entries + capacity);
        return ConstIterator();
    }

protected:
    template <class Functor>
    void ForEachImpl(const Functor& aFunctor) const;
};

typedef BSTArray<TESTopic*, BSTArrayHeapAllocator>* TopicArrayPtr;  // src: reasoned name
typedef BSTScatterTableTraits<
    BGSDialogueBranch*, TopicArrayPtr, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<BGSDialogueBranch*>,
    BSTScatterTableHeapAllocator<
        BSTScatterTableEntry<BGSDialogueBranch*, TopicArrayPtr, BSTScatterTableDefaultKVStorage> >,
    8> BranchTopicTraits;  // src: reasoned name

// src: PC_PDB_2019 0x1405e9df0
template <>
template <>
void BSTScatterTableBase<BranchTopicTraits>::ForEachImpl(
    const TESQuest::ForEachTopicFunctor<TESQuest::ContainsDialogueOfSubtypeFunctor>& aFunctor) const
{
    ConstIterator current = begin();
    ConstIterator last = end();
    for (; current != last; ++current)
        aFunctor(current->key, current->value);
}
}   // namespace f4m_1405e9df0

// @f4 0x1405e9ee0
namespace f4m_1405e9ee0 {
namespace BSContainer
{
    enum ForEachResult
    {
        kContinue = 0,
        kStop = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        explicit iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& arRhs) const { return pItem != arRhs.pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        T& operator*() const { return *pItem; }

        T* pItem;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    // Calls the functor on every element until it asks to stop.
    template <class Functor>
    BSContainer::ForEachResult ForEach(Functor& arFunctor)
    {
        for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            if (arFunctor(*it) == BSContainer::kStop)
                return BSContainer::kStop;
        }
        return BSContainer::kContinue;
    }
};

class BGSDialogueBranch;
class BGSKeyword;

// src: PC_PDB_2019 (TESTopic: the subtype at 0x32, the owning branch at 0x38, the keyword at 0x48)
class TESTopic : public TESForm
{
public:
    char cData20[0x32 - 0x20];
    unsigned short usSubtype;            // 0x32
    char cData34[0x38 - 0x34];
    BGSDialogueBranch* pOwnerBranch;     // 0x38
    char cData40[0x48 - 0x40];
    BGSKeyword* pKeyword;                // 0x48
};

struct BSTScatterTableDefaultKVStorage;
template <class Key> struct BSTScatterTableDefaultHashPolicy;
template <class Key, class Value, class Storage> struct BSTScatterTableEntry;
template <class Entry> struct BSTScatterTableHeapAllocator;
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int MinSize> struct BSTScatterTableTraits;

// src: PC_PDB_2019 (TESQuest: walks its topics branch by branch)
class TESQuest : public TESForm
{
public:
    // Hands every topic of a branch's topic array to a topic functor.
    template <class Functor>
    class ForEachTopicFunctor
    {
    public:
        BSContainer::ForEachResult operator()(BGSDialogueBranch* const& arpBranch, BSTArray<TESTopic*>* const& arpTopics) const
        {
            if (arpTopics)
                arpTopics->ForEach(rFunctor);
            return BSContainer::kContinue;
        }

        Functor& rFunctor;
    };
};

namespace
{
    // Finds the first topic of a branch (any branch when none is set) with the keyword (subtype 0) or, without a
    // keyword, any subtype 2 topic.
    // src: PC_PDB_2019 (anonymous ContainsKeywordDialogueFunctor)
    class ContainsKeywordDialogueFunctor
    {
    public:
        BSContainer::ForEachResult operator()(TESTopic* apTopic)
        {
            if (!pBranch || apTopic->pOwnerBranch == pBranch)
            {
                switch (apTopic->usSubtype)
                {
                case 0:
                    if (pKeyword == apTopic->pKeyword)
                        pFound = apTopic;
                    break;
                case 2:
                    if (!pKeyword)
                        pFound = apTopic;
                    break;
                }
            }
            return pFound ? BSContainer::kStop : BSContainer::kContinue;
        }

        TESTopic* pFound;                // 0x00
        BGSKeyword* pKeyword;            // 0x08
        BGSDialogueBranch* pBranch;      // 0x10
    };
}

// src: PC_PDB_2019 (BSTScatterTableBase: the capacity at 0x04, the entries at 0x20; entry = key, value, next)
template <class Traits>
class BSTScatterTableBase;

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
class BSTScatterTableBase<BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, MinSize> >
{
public:
    struct Entry
    {
        Key kKey;          // 0x00
        Value kValue;      // 0x08
        Entry* pNext;      // 0x10
    };

    class iterator
    {
    public:
        iterator() : pEntry(0), pEnd(0) {}
        void SkipEmpty()
        {
            while (!IsValid())
                ++pEntry;
        }
        bool IsValid() const { return pEntry >= pEnd || pEntry->pNext; }
        bool operator!=(const iterator& arRhs) const { return pEntry != arRhs.pEntry; }
        iterator& operator++()
        {
            ++pEntry;
            while (!IsValid())
                ++pEntry;
            return *this;
        }
        Entry* operator->() const { return pEntry; }

        Entry* pEntry;
        Entry* pEnd;
    };

    iterator begin() const
    {
        iterator it;
        if (pEntries)
        {
            it.pEnd = pEntries + uiCapacity;
            it.pEntry = pEntries;
            it.SkipEmpty();
        }
        return it;
    }
    iterator end() const
    {
        iterator it;
        it.pEntry = pEntries ? pEntries + uiCapacity : 0;
        return it;
    }

protected:
    template <class Functor>
    void ForEachImpl(const Functor& aFunctor) const;

    uint32_t uiPad00;
    uint32_t uiCapacity;    // 0x04
    char cTableData[0x18];
    Entry* pEntries;        // 0x20
};

// Calls the functor on every entry until it asks to stop.
// src: PC_PDB_2019 0x1405e9ee0
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
template <class Functor>
void BSTScatterTableBase<BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, MinSize> >::ForEachImpl(const Functor& aFunctor) const
{
    for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        if (aFunctor(it->kKey, it->kValue) == BSContainer::kStop)
            break;
    }
}

template void BSTScatterTableBase<BSTScatterTableTraits<BGSDialogueBranch*, BSTArray<TESTopic*>*, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDialogueBranch*>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSDialogueBranch*, BSTArray<TESTopic*>*, BSTScatterTableDefaultKVStorage> >, 8> >::ForEachImpl<TESQuest::ForEachTopicFunctor<ContainsKeywordDialogueFunctor> >(
    const TESQuest::ForEachTopicFunctor<ContainsKeywordDialogueFunctor>& aFunctor) const;
}   // namespace f4m_1405e9ee0

// @f4 0x1405e9fe0
namespace f4m_1405e9fe0 {
// BSTScatterTableBase<..BGSDialogueBranch*, BSTArray<TESTopic*>*..>::ForEachImpl<TESQuest::ForEachTopicFunctor<TESQuest::GetAllMatchingInfosFunctor>>
// src: PC_PDB_2019 0x1405e9fe0

namespace BSContainer
{
	enum ForEachResult
	{
		kStop = 0,
		kContinue = 1
	};
}

template <class T, class Allocator>
class BSTArray;

namespace BSContainer
{
	template <class Container, class Functor>
	ForEachResult ForEach(Container& arContainer, Functor& arFunctor)
	{
		ForEachResult eResult = kContinue;
		for (typename Container::iterator it = arContainer.begin(), itEnd = arContainer.end(); it != itEnd; ++it)
		{
			eResult = arFunctor(*it);
			if (eResult != kContinue)
				break;
		}
		return eResult;
	}
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	class iterator
	{
	public:
		iterator(T* apItem) : pItem(apItem) {}
		T& operator*() const { return *pItem; }
		iterator& operator++() { ++pItem; return *this; }
		bool operator!=(const iterator& aRHS) const { return pItem != aRHS.pItem; }
		T* pItem;
	};
	bool empty() const { return size == 0; }
	iterator begin() const { return iterator(empty() ? 0 : static_cast<T*>(Allocator::data)); }
	iterator end() const { return iterator(empty() ? 0 : static_cast<T*>(Allocator::data) + size); }
};

class BGSDialogueBranch;
class TESTopic;

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
	Key key;
	Value value;
	BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
	unsigned __int64 uiPad;
	Entry* pEntries;
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
	typedef Key KeyType;
	typedef Value ValueType;
	typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
	typedef Allocator AllocatorType;
};

template <class Traits>
class BSTScatterTableBase
{
public:
	typedef typename Traits::EntryType Entry;

	static bool IsEndOrValid(const Entry* p, const Entry* e) { return p >= e || p->pNext != 0; }

protected:
	template <class Functor>
	void ForEachImpl(const Functor& aFunctor) const;

public:
	unsigned int uiPad08;
	unsigned int uiCapacity;
	unsigned int uiFree;
	unsigned int uiGood;
	const Entry* pSentinel;
	typename Traits::AllocatorType kAllocator;
};

class TESQuest
{
public:
	class GetAllMatchingInfosFunctor
	{
	public:
		BSContainer::ForEachResult operator()(TESTopic* apTopic);
	};

	template <class F>
	class ForEachTopicFunctor
	{
	public:
		template <class Entry>
		BSContainer::ForEachResult operator()(const Entry& arEntry) const
		{
			if (arEntry.value)
				BSContainer::ForEach(*arEntry.value, rFunctor);
			return BSContainer::kContinue;
		}

		F& rFunctor;
	};
};

typedef BSTScatterTableEntry<BGSDialogueBranch*, BSTArray<TESTopic*, BSTArrayHeapAllocator>*, BSTScatterTableDefaultKVStorage> TopicEntry;
typedef BSTScatterTableTraits<BGSDialogueBranch*, BSTArray<TESTopic*, BSTArrayHeapAllocator>*, BSTScatterTableDefaultKVStorage,
	BSTScatterTableDefaultHashPolicy<BGSDialogueBranch*>, BSTScatterTableHeapAllocator<TopicEntry>, 8> TopicTraits;

template <>
template <>
void BSTScatterTableBase<TopicTraits>::ForEachImpl<TESQuest::ForEachTopicFunctor<TESQuest::GetAllMatchingInfosFunctor> >(
	const TESQuest::ForEachTopicFunctor<TESQuest::GetAllMatchingInfosFunctor>& aFunctor) const
{
	const Entry* pCurrent = 0;
	const Entry* pEnd = 0;
	if (kAllocator.pEntries)
	{
		pCurrent = kAllocator.pEntries;
		pEnd = kAllocator.pEntries + uiCapacity;
		while (!IsEndOrValid(pCurrent, pEnd))
			++pCurrent;
	}
	const Entry* pStop = kAllocator.pEntries ? kAllocator.pEntries + uiCapacity : 0;
	while (pCurrent != pStop)
	{
		if (aFunctor(*pCurrent) != BSContainer::kContinue)
			break;
		do
		{
			++pCurrent;
		} while (pCurrent < pEnd && !pCurrent->pNext);
	}
}
}   // namespace f4m_1405e9fe0
