// src/f4staging/f4blk_1400c0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <new>
#include <string.h>

// @f4 0x1400c0050
namespace f4m_1400c0050 {
class BGSKeyword;

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    uint32_t writerThread;
    uint32_t lockCount;
};

class BSAutoReadLock {
public:
    BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

class BGSRefAlias {
public:
    bool HasKeyword(const BGSKeyword* apKeyword) const;
};

struct BGSRefAliasInstanceData {
    void* pQuest;
    const BGSRefAlias* pAlias;
    void* pInstancedPackages;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T* begin() const
    {
        const T* p = 0;
        if (this->size)
            p = static_cast<const T*>(this->data);
        return p;
    }

    const T* end() const
    {
        if (!this->size)
            return 0;
        return static_cast<const T*>(this->data) + this->size;
    }
};

class BSExtraData {
public:
    virtual ~BSExtraData();

    BSExtraData* pNext;
    uint64_t unk010;
};

class ExtraAliasInstanceArray : public BSExtraData {
public:
    BSTArray<BGSRefAliasInstanceData, BSTArrayHeapAllocator> pAliasArrayA;
    mutable BSReadWriteLock AliasArrayLock;

    bool HasKeyWord(const BGSKeyword* apKeyword) const;
};

// src: PC_PDB_2019 0x1400c0050
bool ExtraAliasInstanceArray::HasKeyWord(const BGSKeyword* apKeyword) const
{
    BSAutoReadLock lock(&AliasArrayLock);
    bool found = false;
    const BGSRefAliasInstanceData* end = pAliasArrayA.end();
    for (const BGSRefAliasInstanceData* it = pAliasArrayA.begin(); it != end && !found; ++it) {
        if (it->pAlias)
            found = it->pAlias->HasKeyword(apKeyword);
    }
    return found;
}
}   // namespace f4m_1400c0050

// @f4 0x1400c0470
namespace f4m_1400c0470 {
void FUN_141b10fd0(void*);
void FUN_141b10d00(void*);
struct A1 : BSTArrayHeapAllocator { A1() { FUN_141b10fd0(this); } };
struct B1 : BSTArrayBase { B1() { FUN_141b10d00(this); } };
struct Arr : A1, B1 {};
struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraPromotedRef : BSExtraData { Arr arr; ExtraPromotedRef(); virtual ~ExtraPromotedRef(); };
ExtraPromotedRef::ExtraPromotedRef() : BSExtraData(0x8c) {}
}   // namespace f4m_1400c0470

// @f4 0x1400c04c0
namespace f4m_1400c04c0 {
extern __declspec(thread) int32_t DAT_146a8c9c0;
extern BSSpinLock DAT_1458d06f0;
class TESForm;
struct AllocationScope {
    int32_t previous;
    AllocationScope(int32_t context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~AllocationScope() { DAT_146a8c9c0 = previous; }
};
struct OwnerArray : BSTArrayHeapAllocator, BSTArrayBase {
    int find(TESForm* owner) const {
        int index = -1;
        for (uint32_t i = 0; i < size && index == -1; ++i) {
            if (static_cast<TESForm**>(data)[i] == owner)
                index = i;
        }
        return index;
    }
};
struct ExtraPromotedRef {
    char extraData[0x18];
    OwnerArray owners;
    bool IsOwner(TESForm* owner) const;
};
// src: PC_PDB_2019 0x1400c04c0
bool ExtraPromotedRef::IsOwner(TESForm* owner) const {
    AllocationScope context(0x5e);
    BSAutoLock<BSSpinLock> lock(DAT_1458d06f0);
    return owners.find(owner) != -1;
}
}   // namespace f4m_1400c04c0

// @f4 0x1400c0640
namespace f4m_1400c0640 {
extern __declspec(thread) uint32_t DAT_146a8c9c0; // the calling thread's current memory context
extern BSSpinLock DAT_1458d06f0;                  // guards the shared table

void FUN_1400244d0(BSSpinLock* lock, const char* name) throw(); // lock

// Switches the thread's memory context for the scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = previous; }

    uint32_t previous;
};

// Holds the shared table lock until the scope ends.
struct TableLocker_1400c0640
{
    TableLocker_1400c0640() { FUN_1400244d0(&DAT_1458d06f0, NULL); }
    ~TableLocker_1400c0640()
    {
        uint32_t count = DAT_1458d06f0.lockCount;
        uint32_t remaining = count - 1;
        if (remaining == 0)
        {
            DAT_1458d06f0.owningThread = remaining;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&DAT_1458d06f0.lockCount, remaining, count);
        }
        else
        {
            _InterlockedDecrement((long*)&DAT_1458d06f0.lockCount);
        }
    }
};

// src: reasoned (a BSTArray of pointers at 0x18)
struct Owner_1400c0640
{
    void FUN_1400c0640(void* item);

    uint8_t               unk00[0x18];
    BSTArrayHeapAllocator allocator; // 0x18
    BSTArrayBase          base;      // 0x28
};

// In memory context 0x5E and under the shared lock, removes the item from the array (the last entry fills its slot).
void Owner_1400c0640::FUN_1400c0640(void* item)
{
    MemoryContextScope    context(0x5E);
    TableLocker_1400c0640 locker;
    uint32_t size = base.size;
    uint32_t index = 0xFFFFFFFF;
    for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
    {
        if (static_cast<void**>(allocator.data)[i] == item)
            index = i;
    }
    if (index != 0xFFFFFFFF)
    {
        uint32_t tail = size - index - 1;
        uint32_t count = tail < 1 ? tail : 1;
        base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
        --base.size;
    }
}
}   // namespace f4m_1400c0640

// @f4 0x1400c07f0
namespace f4m_1400c07f0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* a_manager, int* a_state);

struct DoorTeleportData;
void FUN_14016adf0(DoorTeleportData* a_data);

class BSExtraData
{
public:
    virtual ~BSExtraData() {}

    BSExtraData* next;
    unsigned char type;
};

class ExtraAnimationSequencer : public BSExtraData
{
public:
    virtual ~ExtraAnimationSequencer();

    DoorTeleportData* teleportData;
};

ExtraAnimationSequencer::~ExtraAnimationSequencer()
{
    DoorTeleportData* data = teleportData;
    if (data) {
        FUN_14016adf0(data);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(data, false);
    }
}
}   // namespace f4m_1400c07f0

// @f4 0x1400c0cd0
namespace f4m_1400c0cd0 {
class MemoryManager {
public:
    void* Allocate(size_t, unsigned, bool);
    void FUN_141b0f450(unsigned*);
};
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;

class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& other);

    const char* data;
};

class TESForm;

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct TextPairFunctor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

struct TextPair {
    BSFixedString first;
    TESForm* second;
};

extern void FUN_141b10fd0(BSTArrayHeapAllocator* self);
extern void FUN_141b10d00(BSTArrayBase* self);

class TextPairArray {
public:
    TextPairArray() {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }
    static void* operator new(size_t size) throw() {
        if (DAT_1438cce00 != 2)
            DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);
        return DAT_1438cc980.Allocate(size, 0, false);
    }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class ExtraTextDisplayData {
public:
    void SetTextPair(const BSFixedString& arString, TESForm* apForm);

    char pad00[0x38];
    TextPairArray* pTextPairA;
};

// src: PC_PDB_2019 0x1400c0cd0
void ExtraTextDisplayData::SetTextPair(const BSFixedString& arString, TESForm* apForm)
{
    TextPairArray* array = pTextPairA;
    if (!array) {
        pTextPairA = new TextPairArray;
    } else {
        TextPair* end = 0;
        TextPair* begin = 0;
        if (array->base.size) {
            begin = static_cast<TextPair*>(array->allocator.data);
            end = begin + array->base.size;
        }
        for (TextPair* it = begin; it != end; ++it) {
            if (it->first.data == arString.data) {
                it->second = apForm;
                return;
            }
        }
    }
    TextPair pair;
    pair.first = arString;
    pair.second = apForm;
    array = pTextPairA;
    uint32_t capacity = array->allocator.capacity;
    BSTArrayBase* base = &array->base;
    TextPairFunctor functor;
    functor.vtable = DAT_142c4a948;
    functor.allocator = &array->allocator;
    uint32_t index = base->AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, 16);
    functor.vtable = DAT_142c496c8;
    if (index != 0xffffffff) {
        TextPair* slot = &static_cast<TextPair*>(array->allocator.data)[index];
        if (slot) {
            new (&slot->first) BSFixedString(pair.first);
            slot->second = pair.second;
        }
    }
}
}   // namespace f4m_1400c0cd0

// @f4 0x1400c0e80
namespace f4m_1400c0e80 {
// The engine heap.  src: f4decomp_symbols.json (MemoryManager members)
class MemoryManager {
public:
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apManager, uint32_t* apState);

public:
    static void* GlobalAllocate(size_t auiSize);
};

// The engine heap and its initialization state.
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

inline void* MemoryManager::GlobalAllocate(size_t auiSize)
{
    if (DAT_1438cce00 != 2) {
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(auiSize, 0, false);
}

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1400c0e80Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

void** AssignStringHandle(void** apHandle, const char* apString);

// The engine's pooled string handle.  src: f4decomp_symbols.json
class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    BSFixedString& operator=(const char* apString);
    uint32_t QLength() const;

    void* pHandle;
};

// The case-sensitive pooled string handle.  src: f4decomp_symbols.json
class BSFixedStringCS {
public:
    static const BSFixedStringCS& QEmptyString();
    BSFixedStringCS& operator=(const BSFixedStringCS& other);
    BSFixedStringCS& operator=(const char* apString)
    {
        AssignStringHandle(&pHandle, apString);
        return *this;
    }
    const char* QString() const;

    void* pHandle;
};

// A form.  src: f4decomp_symbols.json (TESForm)
class TESForm {
public:
    virtual ~TESForm();

    static TESForm* GetFormByNumericID(uint32_t auiFormID);
};

class BGSMessage : public TESForm {
};

class TESQuest : public TESForm {
};

// A save game being read.  src: f4decomp_symbols.json (BGSLoadGameBuffer members)
class BGSLoadGameBuffer {
public:
    bool LoadFormID(uint32_t& arFormID);
    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiElementSize);
    char* LoadStringA(char* apBuffer);
    uint32_t LoadVariableSizedValue();
};

// The save game buffer of one form.  src: PC_PDB_2019 0x1400c0e80 (parameter type)
class BGSLoadFormBuffer : public BGSLoadGameBuffer {
};

// A pair of values.  src: PC_PDB_2019 BSTTuple<BSFixedString,TESForm*>
template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

// The engine's dynamic array.  src: PC_PDB_2019 (layout), f4decomp_symbols.json (constructor)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    static void* operator new(size_t auiSize) throw() { return MemoryManager::GlobalAllocate(auiSize); }

    BSTArray(uint32_t auiInitialSize);

    void Add(const T& aValue)
    {
        Unknown1400c0e80Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), this->capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<T*>(this->data) + index) T(aValue);
        }
    }
};

// The base of every extra data entry.  src: PC_PDB_2019 BSExtraData (layout)
class BSExtraData {
public:
    virtual ~BSExtraData();

    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t cEtype;
};

// src: PC_PDB_2019 ExtraTextDisplayData (layout)
class ExtraTextDisplayData : public BSExtraData {
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    BSFixedStringCS DisplayName;
    BGSMessage* pDisplayNameText;
    TESQuest* pOwnerQuest;
    uint32_t uiOwnerInstance;
    BSTArray<BSTTuple<BSFixedString, TESForm*>, BSTArrayHeapAllocator>* pTextPairA;
    uint16_t usCustomNameLength;
};

// Reads the display name, its message or owning quest and the text replacement pairs from a save game.
// src: PC_PDB_2019 0x1400c0e80
void ExtraTextDisplayData::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    char buffer[1024];
    uint32_t formID = 0;
    apLoadGameBuffer->LoadFormID(formID);
    pDisplayNameText = dynamic_cast<BGSMessage*>(TESForm::GetFormByNumericID(formID));
    formID = 0;
    apLoadGameBuffer->LoadFormID(formID);
    pOwnerQuest = dynamic_cast<TESQuest*>(TESForm::GetFormByNumericID(formID));
    apLoadGameBuffer->LoadDataEndian(&uiOwnerInstance, 4, 4);
    uint16_t uiflags = 0;
    apLoadGameBuffer->LoadDataEndian(&uiflags, 2, 2);
    usFlags |= uiflags;
    if (!pDisplayNameText && !pOwnerQuest && uiOwnerInstance == 0xfffffffe) {
        apLoadGameBuffer->LoadStringA(buffer);
        DisplayName = buffer;
        const char* name = DisplayName.QString();
        if (!pDisplayNameText && !pOwnerQuest) {
            DisplayName = name;
            usCustomNameLength = static_cast<uint16_t>(strlen(name));
            uiOwnerInstance = 0xfffffffe;
        }
    } else if (pDisplayNameText || pOwnerQuest) {
        DisplayName = BSFixedStringCS::QEmptyString();
    }
    uint32_t count = apLoadGameBuffer->LoadVariableSizedValue();
    if (count) {
        pTextPairA = new BSTArray<BSTTuple<BSFixedString, TESForm*>, BSTArrayHeapAllocator>(count);
        while (count--) {
            BSTTuple<BSFixedString, TESForm*> pair;
            apLoadGameBuffer->LoadStringA(buffer);
            pair.first = buffer;
            formID = 0;
            apLoadGameBuffer->LoadFormID(formID);
            pair.second = TESForm::GetFormByNumericID(formID);
            if (pair.first.QLength() && pair.second) {
                pTextPairA->Add(pair);
            }
        }
    }
}
}   // namespace f4m_1400c0e80
