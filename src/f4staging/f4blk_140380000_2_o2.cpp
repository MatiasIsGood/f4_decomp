// src/f4staging/f4blk_140380000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "TESForm.h"
#include "BSReadWriteLock.h"
#include <atomic>

// @f4 0x140382070
namespace f4m_140382070 {
class TESForm;
class BGSKeyword;
class BGSLocationRefType;

class BGSSaveGameBuffer {
public:
  virtual ~BGSSaveGameBuffer();
  void SaveVariableSizedValue(unsigned aiVariableValue);
  void SaveFormID(const TESForm *apForm, unsigned aiUnusuedMetaDataArg);
  void SaveFormID(unsigned aiFormID, unsigned aiUnusuedMetaDataArg);
  template <class T> void Write(T aValue) {
    unsigned end = uiBufferPosition + sizeof(T);
    if (end > uiBufferSize)
      ExpandBuffer(end);
    *reinterpret_cast<T *>(pBuffer + uiBufferPosition) = aValue;
    uiBufferPosition = end;
  }

protected:
  void ExpandBuffer(unsigned auiMinSize);

public:
  char *pBuffer;
  unsigned uiBufferSize;
  unsigned uiBufferPosition;
};

#pragma pack(push, 1)
class BGSSaveFormBuffer : public BGSSaveGameBuffer {
public:
  unsigned char formID[3];
  unsigned changeFlags;
  bool GetFlag(unsigned bit) const { return (changeFlags >> bit) & 1; }
};
#pragma pack(pop)

template <class T, class A> class BSTArray : public A, public BSTArrayBase {
public:
  T *entries() const { return static_cast<T *>(data); }
};

template <class K, class V> struct BSTTuple {
  K first;
  V second;
};

class TESForm {
public:
  virtual void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer);
  char formData[0x18];
};

class BGSLocation : public TESForm {
public:
  struct KEYWORD_DATA {
    BGSKeyword *pKeyword;
    float fValue;
  };
  virtual void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer);
  char baseData[0x98];
  BSTArray<unsigned int, BSTArrayHeapAllocator> NewUnloadedRefsA;
  BSTArray<BSTTuple<BGSLocationRefType *, unsigned int>, BSTArrayHeapAllocator>
      NewSpecialRefsA;
  char promoteData[0x28];
  BSTArray<KEYWORD_DATA, BSTArrayHeapAllocator> KeywordDataA;
  char lockData[0x8];
  unsigned uiLastChecked;
  bool bCleared;
  bool bEverCleared;
};

// src: PC_PDB_2019 0x140382070
void BGSLocation::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) {
  TESForm::SaveGame(apSaveGameBuffer);
  if (apSaveGameBuffer->changeFlags & 0x80000000) {
    apSaveGameBuffer->Write(bCleared);
    apSaveGameBuffer->Write(bEverCleared);
  }
  if (apSaveGameBuffer->GetFlag(30)) {
    const BSTArray<KEYWORD_DATA, BSTArrayHeapAllocator> &rArray = KeywordDataA;
    const BSTArray<KEYWORD_DATA, BSTArrayHeapAllocator> *pArray = &rArray;
    unsigned uiCount = pArray ? KeywordDataA.size : 0;
    apSaveGameBuffer->SaveVariableSizedValue(uiCount);
    for (unsigned i = 0; i < uiCount; ++i) {
      const KEYWORD_DATA &rData = pArray->entries()[i];
      apSaveGameBuffer->SaveFormID(
          reinterpret_cast<const TESForm *>(rData.pKeyword), 0);
      apSaveGameBuffer->Write(rData.fValue);
    }
  }
  if (apSaveGameBuffer->GetFlag(29)) {
    const BSTArray<unsigned int, BSTArrayHeapAllocator> &rArray =
        NewUnloadedRefsA;
    const BSTArray<unsigned int, BSTArrayHeapAllocator> *pArray = &rArray;
    unsigned uiCount = pArray ? NewUnloadedRefsA.size : 0;
    apSaveGameBuffer->SaveVariableSizedValue(uiCount);
    for (unsigned i = 0; i < uiCount; ++i)
      apSaveGameBuffer->SaveFormID(pArray->entries()[i], 0);
  }
  if (apSaveGameBuffer->GetFlag(28)) {
    const BSTArray<BSTTuple<BGSLocationRefType *, unsigned int>,
                   BSTArrayHeapAllocator> &rArray = NewSpecialRefsA;
    const BSTArray<BSTTuple<BGSLocationRefType *, unsigned int>,
                   BSTArrayHeapAllocator> *pArray = &rArray;
    unsigned uiCount = pArray ? NewSpecialRefsA.size : 0;
    apSaveGameBuffer->SaveVariableSizedValue(uiCount);
    for (unsigned i = 0; i < uiCount; ++i) {
      const BSTTuple<BGSLocationRefType *, unsigned int> &rData =
          pArray->entries()[i];
      apSaveGameBuffer->SaveFormID(
          reinterpret_cast<const TESForm *>(rData.first), 0);
      apSaveGameBuffer->SaveFormID(rData.second, 0);
    }
  }
}
}   // namespace f4m_140382070

// @f4 0x140382260
namespace f4m_140382260 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;  // memory context of this thread

// src: reasoned name (sets the thread's memory context form type, restored by hand)
struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(DAT_146a8c9c0) { DAT_146a8c9c0 = type; }
    void Restore() { DAT_146a8c9c0 = m_saved; }
    uint32_t m_saved;
};

// src: symbol map (BSTArrayHeapAllocator::Allocate)
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// src: symbol map (BSTArrayHeapAllocator::Reallocate)
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// src: symbol map (BSTArray<T, BSTArrayHeapAllocator>::SetSize)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t count)
    {
        if (count == 0) {
            if (data)
                size = 0;
        } else if (count != size && count > capacity) {
            bool allocated;
            if (capacity == 0)
                allocated = FUN_141b10ff0(this, count, sizeof(T));
            else
                allocated = FUN_141b11070(this, count, size, 0, 0, sizeof(T));
            if (!allocated)
                return false;
        }
        size = count;
        return true;
    }

    T& operator[](uint32_t index) const { return static_cast<T*>(data)[index]; }
};

// src: symbol map (BSTTuple<T1, T2>)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

// out of line in the game (symbol map)
template <>
bool BSTArray<uint32_t, BSTArrayHeapAllocator>::SetSize(uint32_t count);

// src: PC_PDB_2019 (BGSLoadGameBuffer)
class BGSLoadGameBuffer
{
public:
    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
    uint32_t LoadVariableSizedValue();
    bool LoadFormID(uint32_t& formID);

    uint8_t pad00[0x28];
};

// src: PC_PDB_2019 (BGSLoadFormData)
class BGSLoadFormData
{
public:
    // src: reasoned name (bit of the change flags saved with the form)
    bool GetChangeFlag(uint32_t bit) const { return (uiChangeFlags >> bit) & 1; }

    uint8_t pad00[0x18];
    uint32_t uiChangeFlags;     // 18
    uint8_t pad1c[0x28 - 0x1c];
};

// src: PC_PDB_2019 (BGSLoadFormBuffer)
class BGSLoadFormBuffer : public BGSLoadGameBuffer, public BGSLoadFormData
{
};

class TESForm
{
public:
    virtual ~TESForm();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);    // slot 18

    // src: symbol map (TESForm::GetFormByNumericID)
    static TESForm* FUN_140152c90(uint32_t formID);

    uint8_t pad08[0x20 - 0x08];
};

class BGSKeyword : public TESForm
{
};

class BGSLocationRefType : public TESForm
{
};

class BGSLocation : public TESForm
{
public:
    // src: PC_PDB_2019 (BGSLocation::KEYWORD_DATA)
    struct KEYWORD_DATA
    {
        BGSKeyword* pKeyword;   // 00
        float fData;            // 08
    };

    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    uint8_t pad20[0xb8 - 0x20];
    BSTArray<uint32_t, BSTArrayHeapAllocator> NewUnloadedRefsA;                                  // b8
    BSTArray<BSTTuple<BGSLocationRefType*, uint32_t>, BSTArrayHeapAllocator> NewSpecialRefsA;   // d0
    uint8_t padE8[0x110 - 0xe8];
    BSTArray<KEYWORD_DATA, BSTArrayHeapAllocator> KeywordDataA;                                  // 110
    uint8_t pad128[0x134 - 0x128];
    bool bCleared;              // 134
    bool bEverCleared;          // 135
    uint8_t pad136[0x140 - 0x136];
};

// out of line in the game (symbol map)
template <>
bool BSTArray<BGSLocation::KEYWORD_DATA, BSTArrayHeapAllocator>::SetSize(uint32_t count);

// src: PC_PDB_2019 0x140382260
void BGSLocation::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    FormTypeScope scope(0x68);
    TESForm::LoadGame(apLoadGameBuffer);
    if ((apLoadGameBuffer->uiChangeFlags & 0x80000000) != 0) {
        apLoadGameBuffer->LoadDataEndian(&bCleared, 1, 1);
        apLoadGameBuffer->LoadDataEndian(&bEverCleared, 1, 1);
    }
    if (apLoadGameBuffer->GetChangeFlag(30)) {
        const uint32_t count = apLoadGameBuffer->LoadVariableSizedValue();
        KeywordDataA.SetSize(count);
        for (uint32_t i = 0; i < count; ++i) {
            KEYWORD_DATA& data = KeywordDataA[i];
            uint32_t formID = 0;
            apLoadGameBuffer->LoadFormID(formID);
            data.pKeyword = dynamic_cast<BGSKeyword*>(FUN_140152c90(formID));
            apLoadGameBuffer->LoadDataEndian(&data.fData, 4, 4);
        }
    }
    if (apLoadGameBuffer->GetChangeFlag(29)) {
        const uint32_t count = apLoadGameBuffer->LoadVariableSizedValue();
        NewUnloadedRefsA.SetSize(count);
        for (uint32_t i = 0; i < count; ++i)
            apLoadGameBuffer->LoadFormID(NewUnloadedRefsA[i]);
    }
    if (apLoadGameBuffer->GetChangeFlag(28)) {
        const uint32_t count = apLoadGameBuffer->LoadVariableSizedValue();
        NewSpecialRefsA.SetSize(count);
        for (uint32_t i = 0; i < count; ++i) {
            BSTTuple<BGSLocationRefType*, uint32_t>& data = NewSpecialRefsA[i];
            uint32_t formID = 0;
            apLoadGameBuffer->LoadFormID(formID);
            data.first = dynamic_cast<BGSLocationRefType*>(FUN_140152c90(formID));
            apLoadGameBuffer->LoadFormID(data.second);
        }
    }
    scope.Restore();
}
}   // namespace f4m_140382260

// @f4 0x1403825c0
namespace f4m_1403825c0 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int FUN_1403825c0(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_1403825c0

// @f4 0x1403825f0
namespace f4m_1403825f0 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int FUN_1403825f0(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_1403825f0

// @f4 0x140382620
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140382620 {
extern void FUN_141b10d00(BSTArrayBase* array);

extern void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1459d6560;
extern uint32_t DAT_1459d65b8;
extern void FUN_142b68360();
extern int FUN_142936bcc(void (*cleanup)());

EventSourceState* FUN_140382620()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d65b8 & initialized) == 0) {
        DAT_1459d65b8 |= initialized;
        DAT_1459d6560.Initialize();
        FUN_142936bcc(&FUN_142b68360);
    }
    return &DAT_1459d6560;
}
}   // namespace f4m_140382620
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1403826c0
namespace f4m_1403826c0 {
struct Manager;

// The scratch value the call fills in.  src: reasoned name
struct Scratch {
    void* value;
};

Manager* FUN_140382620();
void FUN_14038a6f0(Manager* manager, Scratch* scratch);

// Runs the step on the current manager.
void FUN_1403826c0()
{
    Scratch scratch;
    FUN_14038a6f0(FUN_140382620(), &scratch);
}
}   // namespace f4m_1403826c0

// @f4 0x1403826f0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_1403826f0 {
extern void FUN_141b10d00(BSTArrayBase* array);

extern void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1459d65c0;
extern uint32_t DAT_1459d6618;
extern void FUN_142b68450();
extern int FUN_142936bcc(void (*cleanup)());

EventSourceState* FUN_1403826f0()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d6618 & initialized) == 0) {
        DAT_1459d6618 |= initialized;
        DAT_1459d65c0.Initialize();
        FUN_142936bcc(&FUN_142b68450);
    }
    return &DAT_1459d65c0;
}
}   // namespace f4m_1403826f0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140382790
namespace f4m_140382790 {
// Returns the shared dispatch table.  src: reasoned name
void* FUN_1403826f0();

// Dispatches a call with the packed argument block.  src: reasoned name
void FUN_14038a9f0(void* table, void* arguments);

// Argument block passed to the dispatcher.  src: reasoned name
struct CallArguments {
    void* first;    // +0
    void* second;   // +8
    void* third;    // +0x10
    uint8_t flag;   // +0x18
};

// Packs the arguments and dispatches the call.  src: reasoned name
void FUN_140382790(void* first, void* second, void* third, uint8_t flag)
{
    CallArguments arguments;
    arguments.first = first;
    arguments.second = second;
    arguments.third = third;
    arguments.flag = flag;
    FUN_14038a9f0(FUN_1403826f0(), &arguments);
}
}   // namespace f4m_140382790

// @f4 0x1403827f0
namespace f4m_1403827f0 {
class TESFile;

class TESForm
{
public:
    TESFile* GetFile(int index);
    static void AddCompileIndex(uint32_t& formId, TESFile* file);

    virtual ~TESForm();
};

struct Lambda_1403827f0
{
    TESForm** form;
    bool* changed;
    uint32_t* original;
    bool FUN_1403827f0(uint64_t id);
};
bool Lambda_1403827f0::FUN_1403827f0(uint64_t id)
{
    uint32_t formId = (uint32_t)id;
    TESForm::AddCompileIndex(formId, (*form)->GetFile(-1));
    *changed = formId != *original;
    return *changed != 0;
}
}   // namespace f4m_1403827f0

// @f4 0x140382860
namespace f4m_140382860 {
typedef uint64_t (*StoredCallback1)(uint64_t);
extern uint64_t DAT_1458d0888;
extern uint64_t DAT_145a73360;
uint64_t FUN_140152c90(uint64_t);
void FUN_140cdc9b0(uint64_t, uint64_t);
void FUN_14018bf80(uint64_t, uint64_t, uint64_t);

uint64_t FUN_140382860(int64_t *argument1,uint32_t argument2)

{
  int64_t *value1;
  int64_t value2;
  
  value1 = (int64_t *)FUN_140152c90((uint64_t)(argument2));
  if (value1 == (int64_t *)0x0) {
    FUN_140cdc9b0((uint64_t)(DAT_145a73360),(uint64_t)(argument2));
    value1 = (int64_t *)FUN_140152c90((uint64_t)(argument2));
    if (value1 == (int64_t *)0x0) {
      return 1;
    }
  }
  value2 = (*reinterpret_cast<const StoredCallback1*>((*value1 + 0x198)))((uint64_t)(value1));
  if (value2 != 0) {
    FUN_14018bf80((uint64_t)(DAT_1458d0888),(uint64_t)(value1),(uint64_t)(*(uint64_t *)(*argument1 + 0x78)));
  }
  return 1;
}
}   // namespace f4m_140382860

// @f4 0x140382900
namespace f4m_140382900 {
// Applies the change to the object.  src: reasoned name
extern "C" void FUN_1405d6600(void* aObject, bool aFlag);

// The owner.  src: reasoned name
struct Self
{
    void* m_p0;  // 0x00
};

// The object being changed.  src: reasoned name
struct Object
{
    char pad000[0xd8];
    void* m_pD8;  // 0xD8
};

// Applies the default change when the object belongs to the owner.
// src: reasoned name
int FUN_140382900(Self* self, Object* obj)
{
    if (obj != NULL && obj->m_pD8 == self->m_p0)
        FUN_1405d6600(obj, false);

    return 1;
}
}   // namespace f4m_140382900

// @f4 0x140382950
namespace f4m_140382950 {
extern "C" void* FUN_140152c90(uint32_t id);
extern "C" void FUN_14018c160(void* a, void* b, void* c, void* d);
extern "C" void* DAT_1458d0888;

extern "C" uint32_t FUN_140382950(void** self, uint32_t id)
{
    void* obj = FUN_140152c90(id);
    if (obj != nullptr) {
        void** vtable = *reinterpret_cast<void***>(obj);
        typedef void* (*Fn)(void*);
        void* result = reinterpret_cast<Fn>(vtable[0x198 / 8])(obj);
        if (result != nullptr) {
            void* a = *self;
            void* b = DAT_1458d0888;
            FUN_14018c160(b, obj, a, nullptr);
        }
    }
    return 1;
}
}   // namespace f4m_140382950

// @f4 0x1403829c0
namespace f4m_1403829c0 {
// Applies the change to the object.  src: reasoned name
extern "C" void FUN_1405d6600(void* aObject, bool aFlag);

// The owner.  src: reasoned name
struct Self
{
    void* m_p0;  // 0x00
};

// The object being changed.  src: reasoned name
struct Object
{
    char pad000[0xd8];
    void* m_pD8;  // 0xD8
};

// Applies the flagged change when the object belongs to the owner.
// src: reasoned name
int FUN_1403829c0(Self* self, Object* obj)
{
    if (obj != NULL && obj->m_pD8 == self->m_p0)
        FUN_1405d6600(obj, true);

    return 1;
}
}   // namespace f4m_1403829c0

// @f4 0x140382a20
namespace f4m_140382a20 {
bool FUN_1405dbd90(uint32_t id);
bool FUN_140380600(uint32_t id);
bool FUN_140380820(uint32_t id);

struct KeyedEntry
{
    uint64_t key;
    uint32_t id;
};

struct MatchVisitor
{
    const uint64_t* key;
    bool* found;
    int** counter;

    int FUN_140382a20(const KeyedEntry& entry);
};

int MatchVisitor::FUN_140382a20(const KeyedEntry& entry)
{
    if (entry.key == *key)
    {
        uint32_t id = entry.id;
        if (!FUN_1405dbd90(id) && !FUN_140380600(id) && !FUN_140380820(id))
            *found = true;
        if (*counter)
            ++**counter;
    }
    if (*found && !*counter)
        return 0;
    return 1;
}
}   // namespace f4m_140382a20

// @f4 0x140382ad0
namespace f4m_140382ad0 {
struct Form {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Container {
    bool FUN_140480d10(Form* form);
};

// Looks through forms for one of type 5 that the container accepts.
struct FindAcceptedForm {
    uint32_t FUN_140382ad0(Form* form);

    bool* found;
    Container* container;
};

// Checks one form and records whether it is the one looked for. Returns 1 to go on while it is not.
uint32_t FindAcceptedForm::FUN_140382ad0(Form* form)
{
    *found = form && form->formType == 5 && container->FUN_140480d10(form);
    return *found == false;
}
}   // namespace f4m_140382ad0

// @f4 0x140382b40
namespace f4m_140382b40 {
uint64_t FUN_140385660(uint64_t, uint64_t);

uint32_t FUN_140382b40(uint64_t arg1, uint64_t arg2)
{
    uint64_t localRecord1;
    struct LocalRecord2 {
        uint64_t value0;
        uint64_t value8;
        uint64_t value10;
    };
    LocalRecord2 localRecord2;
    uint8_t localRecord3;
    uint32_t localRecord4;
    uint64_t localRecord5;
    if (!(arg2 == 0)) {
        const uint8_t value161 = *reinterpret_cast<const uint8_t*>(arg2 + 0x1a);
        if (!(value161 != 5)) {
            const uint64_t value221 = *reinterpret_cast<const uint64_t*>(arg1);
            localRecord5 = arg2;
            localRecord1 = reinterpret_cast<uintptr_t>(&localRecord4);
            localRecord2.value0 = reinterpret_cast<uintptr_t>(&localRecord5);
            localRecord3 = 0;
            localRecord2.value8 = reinterpret_cast<uintptr_t>(&localRecord3);
            localRecord4 = 0;
            localRecord2.value10 = reinterpret_cast<uintptr_t>(&localRecord1);
            FUN_140385660(value221, reinterpret_cast<uintptr_t>(&localRecord2));
            const uint64_t value831 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
            const uint32_t value871 = localRecord4;
            *reinterpret_cast<uint32_t*>(value831) = (*reinterpret_cast<const uint32_t*>(value831) + value871);
        }
    }
    return 1;
}
}   // namespace f4m_140382b40

// @f4 0x140382ce0
namespace f4m_140382ce0 {
// src: PC_PDB_2019 0x140382ce0

class BGSListForm;
class Calendar;
class ConsoleLog
{
public:
    void PrintLine(const char* format, ...);
};

extern "C" const char DAT_142c4bb83[];
extern "C" const char DAT_142c50118[];

extern Calendar* DAT_1458d0ac0;
extern ConsoleLog* DAT_1458e0ae0;
extern BGSListForm* DAT_1459d6520;
extern BSReadWriteLock DAT_1459d6538;

void FUN_140044040(void* status, const char* text, unsigned int length);
void* FUN_14006e150(void* status, const char* text);
unsigned char FUN_140380600(unsigned int refID);
unsigned char FUN_1403bc4e0(unsigned int hoursPassed, unsigned int lastSeenTime, bool reset);
int FUN_1404b07c0(BGSListForm* listForm, TESForm* form);
unsigned int FUN_140d1db40(Calendar* calendar);
void FUN_141b107a0(unsigned int& crc, unsigned int value, unsigned int initialCRC);

struct SpecialRefMetaData
{
    enum FLAG
    {
        DEAD = 0,
        DISABLED = 1,
        DESTROYED = 2,
    };

    SpecialRefMetaData() : uiFlags(0), uiLastSeenTime(0) {}
    const SpecialRefMetaData& operator=(const SpecialRefMetaData& other)
    {
        uiFlags = other.uiFlags;
        uiLastSeenTime = other.uiLastSeenTime;
        return *this;
    }
    bool GetFlag(FLAG flag) const { return (uiFlags >> flag) & 1; }

    unsigned int uiFlags;
    unsigned int uiLastSeenTime;
};

struct StatusString
{
    char* pString;
    unsigned int sLen;
    unsigned int sMaxLen;
};

struct SpecialRefData
{
    TESForm* form;
    unsigned int refID;
};

template <class T0, class T1>
struct BSTDefaultScatterTable
{
};

template <class TKey, class TValue, template <class, class> class TTable>
class BSTHashMap
{
public:
    struct Entry
    {
        TKey Key;
        TValue Value;
        unsigned char unknown00c[4];
        Entry* pNext;
    };

    bool GetAt(const TKey& key, TValue& value) const
    {
        unsigned int hash;
        FUN_141b107a0(hash, key, 0);
        const Entry* result = 0;
        const Entry* entry = pTable ? &pTable[(uiSize - 1) & hash] : 0;
        if (entry && entry->pNext)
        {
            const Entry* terminator = pTerminator;
            do
            {
                if (entry->Key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->pNext;
            } while (entry && entry != terminator);
        }
        bool bFound = result != 0;
        if (bFound)
            value = result->Value;
        return bFound;
    }

    unsigned char unknown000[0xC];
    unsigned int uiSize;
    unsigned char unknown010[4];
    Entry* pTerminator;
    unsigned char unknown020[8];
    Entry* pTable;
};

extern BSTHashMap<unsigned int, SpecialRefMetaData, BSTDefaultScatterTable> DAT_1436e8d40;

int FUN_140382ce0(void* capture, SpecialRefData* arData)
{
    (void)capture;
    unsigned int uiFlags = 0;
    StatusString status;
    status.pString = 0;
    status.sLen = 0;
    FUN_140044040(&status, DAT_142c50118, 0);
    if (FUN_140380600(arData->refID) != 0)
        FUN_14006e150(&status, "Disabled  ");

    unsigned int refID = arData->refID;
    SpecialRefMetaData metadata;
    unsigned int uiLastSeenTime = 0;
    DAT_1459d6538.LockForRead();
    bool found = DAT_1436e8d40.GetAt(refID, metadata);
    if (found)
    {
        uiFlags = metadata.uiFlags;
        uiLastSeenTime = metadata.uiLastSeenTime;
        metadata.uiFlags = uiFlags;
    }
    DAT_1459d6538.UnlockRead();

    if (found)
    {
        if (metadata.GetFlag(SpecialRefMetaData::DEAD))
        {
            FUN_14006e150(&status, "Dead");
            if (uiLastSeenTime == 0xFFFFFFFFu)
            {
                FUN_14006e150(&status, "[NR]  ");
            }
            else
            {
                unsigned int hoursPassed = FUN_140d1db40(DAT_1458d0ac0);
                if (FUN_1403bc4e0(hoursPassed, uiLastSeenTime, true) != 0)
                    FUN_14006e150(&status, "[R]  ");
                else
                    FUN_14006e150(&status, "  ");
            }
        }
        if (metadata.GetFlag(SpecialRefMetaData::DESTROYED))
            FUN_14006e150(&status, "Destroyed  ");
    }

    const char* statusText = DAT_142c4bb83;
    const char* bossMarker = DAT_142c4bb83;
    if (DAT_1459d6520 != 0)
    {
        int itemIndex = FUN_1404b07c0(DAT_1459d6520, arData->form);
        bossMarker = itemIndex < 0 ? statusText : "[B]";
    }

    TESForm* form = arData->form;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    char* pString = status.pString;
    ConsoleLog* consoleLog = DAT_1458e0ae0;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    if (pString != 0)
        statusText = pString;
    consoleLog->PrintLine("%s%s:  (%08X) %s", form->GetFormEditorID(), bossMarker, arData->refID, statusText);

    if (pString != 0)
        MemoryManager::Instance().Deallocate(pString, false);

    return 1;
}
}   // namespace f4m_140382ce0

// @f4 0x140382f30
namespace f4m_140382f30 {
struct FUN_140382f30_Ref
{
    uint8_t unk00[0x28];
    void*   owner; // 0x28
};

void FUN_140372c90(FUN_140382f30_Ref* ref, int32_t value);

// Reasoned: functor; resets references owned by the owner; continues.
struct FUN_140382f30_Functor
{
    int32_t FUN_140382f30(FUN_140382f30_Ref* ref);
    void* owner; // 0x00
};

int32_t FUN_140382f30_Functor::FUN_140382f30(FUN_140382f30_Ref* ref)
{
    if (ref->owner == owner)
        FUN_140372c90(ref, -1);
    return 1;
}
}   // namespace f4m_140382f30

// @f4 0x140382f70
namespace f4m_140382f70 {
struct Target_140382f70
{
    void* current;      // 0x00

    int FUN_140382f70(void* object);
};

void* FUN_1403af4d0(void* object);
void FUN_1403b32d0(void* object, int a, int b);

int Target_140382f70::FUN_140382f70(void* object)
{
    if (FUN_1403af4d0(object) == current)
        FUN_1403b32d0(object, -1, 0);
    return 1;
}
}   // namespace f4m_140382f70
