// src/f4staging/f4blk_141ad0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new>

// @f4 0x141ad7040
namespace f4m_141ad7040 {
namespace BSContainer {
    enum ForEachResult {
        Stop,
        Continue
    };
}

// src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

private:
    T* pCurrent;
};

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

extern char DAT_1438cc980[];          // MemoryManager cbuffer
extern unsigned int DAT_1438cce00;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* pBlock, bool alignedBlock);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

namespace BSContainer {
    // Deletes each element it visits.  src: PC_PDB_2019 (class name)
    template <class T>
    struct ArrayElementDeleter {
        ForEachResult operator()(T*& arpElement)
        {
            delete arpElement;
            return Continue;
        }
    };
}

// BSTArrayBase::~BSTArrayBase (shared code, called by placeholder as BSTArray.h says)
void FUN_141b10fc0(BSTArrayBase* apBase);

// src: PC_PDB_2019 (class and member names)
class BSTSmallArrayHeapAllocatorCore {
public:
    enum {
        kLocal = 0x80000000
    };

    void Deallocate();
    void* GetData() const { return (uiCapacity & kLocal) ? const_cast<void**>(&pHeapData) : pHeapData; }

    unsigned int uiCapacity;
    void* pHeapData;
};

// src: PC_PDB_2019 (class name)
template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocatorCore, public BSTArrayBase {
public:
    ~BSTSmallArray()
    {
        if (GetData()) {
            BSTSmallArrayHeapAllocatorCore::Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }

    static void operator delete(void* pvMem) { MemoryManager::GetSingleton().Deallocate(pvMem, false); }
};

// src: PC_PDB_2019 0x141ad7040
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor)
{
    auto current = begin();
    const auto last = end();
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (; current != last; ++current) {
        result = functor(*current);
        if (result != BSContainer::Continue) {
            break;
        }
    }
    return result;
}

template BSContainer::ForEachResult BSTArray<BSTSmallArray<unsigned int, 2>*, BSTArrayHeapAllocator>::ForEach(BSContainer::ArrayElementDeleter<BSTSmallArray<unsigned int, 2> >&);
}   // namespace f4m_141ad7040

// @f4 0x141ad7140
namespace f4m_141ad7140 {
struct Manager;
struct Source;

struct Instance {
    uint8_t unk00[0x38];
    uint32_t id;
};

Instance* FUN_141ad1eb0(Manager* manager, Source* source);
int FUN_141ace260(Manager* manager, Instance* instance);
void FUN_141ad1f60(Manager* manager, Instance* instance);

struct BuildContext {
    Manager* manager;
    Source** source;
};

struct IdArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t* begin() {
        uint32_t* first = 0;
        if (size) first = static_cast<uint32_t*>(data);
        return first;
    }
    uint32_t* end() {
        uint32_t* last = 0;
        if (size) last = static_cast<uint32_t*>(data) + size;
        return last;
    }
};

struct IdList {
    void* unk00;
    IdArray ids;

    int FUN_141ad7140(BuildContext& context);
};

// Creates one instance per id and registers each that is not already handled.
int IdList::FUN_141ad7140(BuildContext& context) {
    for (uint32_t id : ids) {
        Instance* instance = FUN_141ad1eb0(context.manager, *context.source);
        instance->id = id;
        if (FUN_141ace260(context.manager, instance) != 1) FUN_141ad1f60(context.manager, instance);
    }
    return 1;
}
}   // namespace f4m_141ad7140

// @f4 0x141ad7260
namespace f4m_141ad7260 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// The heap or local block of a BSTSmallArray: the top bit of the first word says the local buffer is in use.
// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage)
template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    void* QBuffer() { return bLocal ? static_cast<void*>(cLocal) : pHeap; }

    unsigned int uiAllocSize : 31;
    unsigned int bLocal : 1;
    unsigned int uiPad04;
    union
    {
        void* pHeap;
        char cLocal[N];
    };
};

// The buffer of an allocator, read inline.
inline void* QAllocatorBuffer(BSTArrayHeapAllocator& arAllocator)
{
    return arAllocator.data;
}

template <unsigned int N>
inline void* QAllocatorBuffer(BSTSmallArrayHeapAllocator<N>& arAllocator)
{
    return arAllocator.QBuffer();
}

// src: modding community (BSTArray over an allocator and the shared base)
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

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(QAllocatorBuffer(*this))); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(QAllocatorBuffer(*this)) + size); }

    unsigned int GetSize() const { return size; }
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(QAllocatorBuffer(*this))[auiIndex]; }

    // The index of the first element equal to arItem, or -1.
    unsigned int GetItemIndex(const T& arItem)
    {
        unsigned int uiIndex = (unsigned int)-1;
        for (unsigned int i = 0; i < GetSize() && uiIndex == (unsigned int)-1; ++i)
        {
            if ((*this)[i] == arItem)
                uiIndex = i;
        }
        return uiIndex;
    }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor);
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>: N elements in the local buffer)
template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

// The lambda in SyncedPlaybackManager::GetSyncFamily that finds the family holding a sound.
class lambda_5c0da07845efcd8ae3b243489e475e74
{
public:
    BSContainer::ForEachResult operator()(BSTSmallArray<unsigned int, 2>* apFamily) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        if (apFamily->GetItemIndex(uiSoundID) != (unsigned int)-1)
        {
            rpFamily = apFamily;
            eResult = BSContainer::Stop;
        }
        return eResult;
    }

    BSTSmallArray<unsigned int, 2>*& rpFamily;
    unsigned int uiSoundID;
};

// Visits the elements until the functor stops.
// src: PC_PDB_2019 0x141ad7260
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(const F& functor)
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::Continue)
            break;
    }
    return eResult;
}

template BSContainer::ForEachResult BSTArray<BSTSmallArray<unsigned int, 2>*>::ForEach<lambda_5c0da07845efcd8ae3b243489e475e74>(
    const lambda_5c0da07845efcd8ae3b243489e475e74& functor);
}   // namespace f4m_141ad7260

// @f4 0x141ad7350
namespace f4m_141ad7350 {
typedef void (*Callback)(__int64, int, __int64, int);
extern __int64 DAT_142c18048;
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_1438cce00[];
void FUN_141add660(__int64);
void FUN_141b0f2e0(__int64, __int64, int);
void FUN_141b0f450(__int64, __int64);
void FUN_141b107a0(__int64, int, int);

int FUN_141ad7350(__int64 obj, __int64 obj2)
{
    __int64 ptr;
    unsigned int count;
    __int64 cursor;
    __int64 value;
    unsigned int value2;
    __int64 ptr2;
    __int64 value3;
    __int64 value4;
    unsigned int value5;
    __int64 ptr3;
    __int64 ptr4;
    __int64 value6;
    __int64 value7;
    __int64 ptr5;
    __int64 ptr6;
    __int64 ptr7;
    __int64 value8;
    __int64 value9;
    ptr = *(__int64*)((char*)obj + 8);
    count = *(int*)((char*)obj + 0x38);
    cursor = *(__int64*)((char*)obj + 0x30);
    value = ptr + 128;
    if (count != 0) {
        do {
            value2 = *(int*)cursor;
            ptr2 = *(__int64*)obj2;
            value3 = (__int64)&value4;
            value5 = value2;
            --count;
            ptr3 = ptr2 + 288;
            FUN_141b107a0(value3, value5, 0);
            ptr4 = *(__int64*)((char*)ptr3 + 0x20);
            if (ptr4 != 0) {
                value6 = ((unsigned int)*(int*)((char*)ptr3 + 4) - 1) & (__int64)(unsigned int)(int)value4;
                value7 = value6 + (value6 << 1);
                ptr5 = ptr4 + (value7 << 3);
                if (*(__int64*)((char*)ptr4 + value7 * 8 + 16) != 0) {
                    ptr6 = 0;
                    again:
                    if (*(int*)ptr5 != (int)value2) {
                        ptr6 = ptr5;
                        ptr5 = *(__int64*)((char*)ptr5 + 0x10);
                        if (ptr5 != *(__int64*)((char*)ptr3 + 0x10)) goto again;
                        goto done;
                    }
                    ptr7 = *(__int64*)((char*)ptr5 + 0x10);
                    value8 = *(__int64*)((char*)ptr3 + 0x10);
                    value9 = *(__int64*)((char*)ptr5 + 8);
                    if (ptr7 == value8) {
                        if (ptr6 != 0) {
                            *(__int64*)((char*)ptr6 + 0x10) = value8;
                        }
                        *(__int64*)((char*)ptr5 + 0x10) = 0;
                    } else {
                        *(__int64*)((char*)ptr5 + 0x10) = 0;
                        ((Callback)DAT_142c18048)(ptr5, 24, ptr7, 24);
                        *(__int64*)((char*)ptr7 + 0x10) = 0;
                    }
                    *(int*)((char*)ptr3 + 8) += 1;
                    if (value9 != 0) {
                        FUN_141add660(value9);
                        if (*(int*)DAT_1438cce00 != 2) {
                            FUN_141b0f450((__int64)DAT_1438cc980, (__int64)DAT_1438cce00);
                        }
                        FUN_141b0f2e0((__int64)DAT_1438cc980, value9, 0);
                    }
                }
            }
            done:
            cursor += 4;
            if ((unsigned __int64)cursor >= (unsigned __int64)value) {
                ptr = *(__int64*)((char*)ptr + 0x80);
                if (ptr != 0) {
                    cursor = ptr;
                    value = ptr + 128;
                }
            }
        } while (count != 0);
    }
    return 1;
}
}   // namespace f4m_141ad7350

// @f4 0x141ad74c0
namespace f4m_141ad74c0 {
extern "C" int FUN_141ad8920(void* self, void* arg);
extern "C" void FUN_141aef530(void* self, float value);

struct Cls_141ad74c0 {
    uint8_t unk00[0x10];
    uint8_t* unk10;
};

struct Sub_141ad74c0 {
    uint8_t unk00[0x30];
    void* unk30;
    uint8_t unk38[0x30];
    uint32_t unk68;
};

struct Inner_141ad74c0 {
    uint8_t unk00[0xa4];
    float unk_a4;
};

extern "C" void FUN_141ad74c0(Cls_141ad74c0* self, void* arg)
{
    Sub_141ad74c0* sub = reinterpret_cast<Sub_141ad74c0*>(self->unk10);
    void* argHome = arg;
    if (sub == nullptr) {
        return;
    }
    uint32_t count = sub->unk68;
    if (count == 0) {
        return;
    }
    uint8_t* base = reinterpret_cast<uint8_t*>(sub);
    uint8_t* rbx = base + 0x30;
    ptrdiff_t delta = base - rbx;
    do {
        void* rcx = *reinterpret_cast<void**>(rbx);
        if (rcx != nullptr) {
            if (FUN_141ad8920(rcx, &argHome) != 1) {
                return;
            }
        }
        Inner_141ad74c0* inner = *reinterpret_cast<Inner_141ad74c0**>(rbx + delta);
        FUN_141aef530(inner, inner->unk_a4);
        rbx += 8;
        --count;
    } while (count != 0);
    void* rcx = *reinterpret_cast<void**>(rbx);
    if (rcx != nullptr) {
        FUN_141ad8920(rcx, &argHome);
    }
}
}   // namespace f4m_141ad74c0

// @f4 0x141ad7570
namespace f4m_141ad7570 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace BSContainer
{
    enum ForEachResult
    {
        Continue = 1
    };
}

class Visitor
{
public:
    BSContainer::ForEachResult FUN_141ad4ec0(uint32_t value) const;
};

class BSTArray
{
public:
    BSContainer::ForEachResult FUN_141ad7570(const Visitor& functor);

    uint8_t unknown000[0x8];
    uint32_t* data;
    uint8_t unknown010[0x8];
    uint32_t count;
};

BSContainer::ForEachResult BSTArray::FUN_141ad7570(const Visitor& functor)
{
    BSContainer::ForEachResult result = BSContainer::Continue;
    uint32_t* begin = count == 0 ? 0 : data;
    uint32_t* end = count == 0 ? 0 : data + count;
    for (uint32_t* element = begin; element != end; ++element)
    {
        uint32_t value = *element;
        result = functor.FUN_141ad4ec0(value);
        if (result != BSContainer::Continue)
            break;
    }
    return result;
}
}   // namespace f4m_141ad7570

// @f4 0x141ad7600
namespace f4m_141ad7600 {
namespace BSContainer
{
    enum ForEachResult
    {
        kContinue = 0,
        kStop = 1,
    };
}

// src: PC_PDB_2019 (BSGameSound: its state flags at 0x98)
class BSGameSound
{
public:
    void Stop(bool abImmediate);

    char cData00[0x98];
    unsigned int uiFlagsLow : 10;   // 0x98
    unsigned int bStopped : 1;
    unsigned int bPlaying : 1;
};

struct BSTScatterTableDefaultKVStorage;
template <class Key> struct BSTScatterTableDefaultHashPolicy;
template <class Key, class Value, class Storage> struct BSTScatterTableEntry;
template <class Entry> struct BSTScatterTableHeapAllocator;
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int MinSize> struct BSTScatterTableTraits;

namespace
{
    // Stops every sound in the table at once and marks it stopped.
    // src: PC_PDB_2019 (anonymous SoundKiller)
    struct SoundKiller
    {
        BSContainer::ForEachResult operator()(const unsigned int& arKey, BSGameSound* apSound) const
        {
            apSound->Stop(true);
            apSound->bStopped = 1;
            apSound->bPlaying = 0;
            return BSContainer::kContinue;
        }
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
// src: PC_PDB_2019 0x141ad7600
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

template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSGameSound*, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSGameSound*, BSTScatterTableDefaultKVStorage> >, 8> >::ForEachImpl<SoundKiller>(const SoundKiller& aFunctor) const;
}   // namespace f4m_141ad7600

// @f4 0x141ad76b0
namespace f4m_141ad76b0 {
struct Entry {
    int key;
    void* value;
    void* link;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && !current->link; }

struct EntryIterator {
    Entry* current;
    Entry* limit;

    void SkipEmpty()
    {
        while (IsEmpty(current, limit))
            ++current;
    }

    void Advance()
    {
        do {
            ++current;
        } while (current < limit && !current->link);
    }
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

struct Visitor {
    uint64_t field_00;
};

int FUN_141ad4880(Visitor* visitor, int key, void* value);

// Visits each entry that has a link until the callee returns something other than 1.
int FUN_141ad76b0(EntryTable* table, Visitor* visitor)
{
    Entry* last = 0;
    EntryIterator it = { 0, 0 };
    if (table->entries) {
        it.current = table->entries;
        it.limit = table->entries + table->count;
        it.SkipEmpty();
    }
    if (table->entries)
        last = table->entries + table->count;
    int result = 1;
    while (it.current != last && result == 1) {
        result = FUN_141ad4880(visitor, it.current->key, it.current->value);
        it.Advance();
    }
    return result;
}
}   // namespace f4m_141ad76b0

// @f4 0x141ad7750
namespace f4m_141ad7750 {
class BSISoundCategory;

class BSGameSound {
public:
    bool IsInCategory(const BSISoundCategory* category, bool flag) const;
};

class BSSoundMessage {
public:
    uint8_t pad00[0x38];
    uint32_t soundID;
};

enum PROCESS_AUDIO_MESSAGE_RESULT {
    PROCESS_AUDIO_MESSAGE_HANDLED = 1
};

struct Table_141ad7750;
struct Visitor_141ad7750;

class BSAudioManager {
    friend struct Table_141ad7750;
protected:
    BSSoundMessage* GetFreeMessage(BSSoundMessage* msg);
    PROCESS_AUDIO_MESSAGE_RESULT ProcessMessage(BSSoundMessage* msg);
    void FreeMessage(BSSoundMessage* msg);
};

struct Entry_141ad7750 {
    uint32_t soundID;
    BSGameSound* sound;
    Entry_141ad7750* next;
};

// Q14: Single-pointer aggregate wrappers preserve original callee-saved register priority {rbx, rdi, rsi, rbp, r14, r15}.
struct EntryCursor_141ad7750 {
    Entry_141ad7750* ptr;
};

struct SoundMessageRef_141ad7750 {
    BSSoundMessage* ptr;
};

struct Visitor_141ad7750 {
    const BSISoundCategory** pCategory;
    BSAudioManager* pAudioMgr;
    BSSoundMessage** pMsg;
};

struct Table_141ad7750 {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    Entry_141ad7750* entries;

    Entry_141ad7750* End() const {
        return entries ? entries + cap : 0;
    }

    // Iterates occupied hash-table entries, checks sound category, and processes audio messages.
    // src: PC_PDB_2019 0x141ad7750
    void ForEachImpl_141ad7750(Visitor_141ad7750* vis) const;
};

void Table_141ad7750::ForEachImpl_141ad7750(Visitor_141ad7750* vis) const {
    EntryCursor_141ad7750 cur = { 0 };
    EntryCursor_141ad7750 scanEnd = { 0 };
    if (entries) {
        cur.ptr = entries;
        scanEnd.ptr = entries + cap;
        bool searching = true;
        while (searching) {
            if (cur.ptr >= scanEnd.ptr || cur.ptr->next) {
                searching = false;
            } else {
                ++cur.ptr;
            }
        }
    }
    Entry_141ad7750* end = End();
    while (cur.ptr != end) {
        BSGameSound* sound = cur.ptr->sound;
        uint32_t soundID = cur.ptr->soundID;
        if (sound->IsInCategory(*vis->pCategory, false)) {
            SoundMessageRef_141ad7750 msg = { vis->pAudioMgr->GetFreeMessage(*vis->pMsg) };
            msg.ptr->soundID = soundID;
            PROCESS_AUDIO_MESSAGE_RESULT result = vis->pAudioMgr->ProcessMessage(msg.ptr);
            if (result != PROCESS_AUDIO_MESSAGE_HANDLED) {
                vis->pAudioMgr->FreeMessage(msg.ptr);
            }
        }
        do {
            ++cur.ptr;
        } while (cur.ptr < scanEnd.ptr && !cur.ptr->next);
    }
}
}   // namespace f4m_141ad7750

// @f4 0x141ad7830
namespace f4m_141ad7830 {
struct Entry {
    int key;
    void* value;
    void* link;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && !current->link; }

struct EntryIterator {
    Entry* current;
    Entry* limit;

    void SkipEmpty()
    {
        while (IsEmpty(current, limit))
            ++current;
    }

    void Advance()
    {
        do {
            ++current;
        } while (current < limit && !current->link);
    }
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

struct Visitor {
    uint64_t field_00;
};

int FUN_141ad4b60(Visitor* visitor, int key, void* value);

// Visits each entry that has a link until the callee returns something other than 1.
int FUN_141ad7830(EntryTable* table, Visitor* visitor)
{
    Entry* last = 0;
    EntryIterator it = { 0, 0 };
    if (table->entries) {
        it.current = table->entries;
        it.limit = table->entries + table->count;
        it.SkipEmpty();
    }
    if (table->entries)
        last = table->entries + table->count;
    int result = 1;
    while (it.current != last && result == 1) {
        result = FUN_141ad4b60(visitor, it.current->key, it.current->value);
        it.Advance();
    }
    return result;
}
}   // namespace f4m_141ad7830

// @f4 0x141ad78d0
namespace f4m_141ad78d0 {
class BSISoundCategory;
class BSGameSoundSet;

// src: PC_PDB_2019 (BSGameSound), the functions used here
class BSGameSound
{
public:
    bool IsInCategory(const BSISoundCategory* apCategory, bool abRecursive) const;
    void Pause(bool abFade);
    void UnPause(bool abFade);
};

// BSTBTreePolicy<BSGameSound*, BSGameSound*, BSTScrapSet<BSGameSound*>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::SetAtImpl
bool FUN_141aea010(BSGameSoundSet* apSet, BSGameSound* const& akKey, BSGameSound* const& akValue);

// src: PC_PDB_2019 (BSTScatterTableEntry<unsigned int, BSGameSound*, BSTScatterTableDefaultKVStorage>)
struct SoundEntry
{
    unsigned int uiKey;     // 00
    BSGameSound* pValue;    // 08
    SoundEntry*  pNext;     // 10
};

// src: PC_PDB_2019 (BSTScatterTableBase<... unsigned int -> BSGameSound* ...>), the fields used here
struct SoundTable
{
    unsigned int uiPad;      // 00
    unsigned int uiSize;     // 04
    unsigned int uiFree;     // 08
    unsigned int uiLastFree; // 0c
    SoundEntry*  pTerminator;// 10
    void*        pAllocator; // 18
    SoundEntry*  pTable;     // 20
};

// The captures of the lambda in BSAudioManager.cpp that pauses or resumes the sounds of one category.
struct PauseCategoryFunctor
{
    const BSISoundCategory* const& pCategory;
    const bool& bRecursive;
    const bool& bUnPause;
    BSGameSoundSet& kSounds;
    const bool& bPause;

    void operator()(BSGameSound* apSound) const
    {
        if (apSound && apSound->IsInCategory(pCategory, bRecursive))
        {
            if (bUnPause)
                apSound->UnPause(true);
            FUN_141aea010(&kSounds, apSound, apSound);
            if (bPause)
                apSound->Pause(true);
        }
    }
};

// src: PC_PDB_2019 0x141ad78d0 (BSTScatterTableBase<...>::ForEachImpl<lambda>): calls the functor on every value.
void FUN_141ad78d0(const SoundTable* apTable, const PauseCategoryFunctor& aFunctor)
{
    SoundEntry* pEntry = 0;
    SoundEntry* pTableEnd = 0;
    if (apTable->pTable)
    {
        pEntry = apTable->pTable;
        pTableEnd = apTable->pTable + apTable->uiSize;
        bool bFound = false;
        while (!bFound && pEntry < pTableEnd)
        {
            if (pEntry->pNext)
                bFound = true;
            else
                ++pEntry;
        }
    }
    SoundEntry* pEnd = apTable->pTable ? apTable->pTable + apTable->uiSize : 0;
    while (pEntry != pEnd)
    {
        aFunctor(pEntry->pValue);
        do
            ++pEntry;
        while (pEntry < pTableEnd && !pEntry->pNext);
    }
}
}   // namespace f4m_141ad78d0

// @f4 0x141ad79c0
namespace f4m_141ad79c0 {
struct Entry_141ad79c0 {
    uint32_t key;
    uint32_t padKey;
    void* val;
    Entry_141ad79c0* next;
};

struct Iter_141ad79c0 {
    Entry_141ad79c0* cur;
    Entry_141ad79c0* end;

    Iter_141ad79c0(Entry_141ad79c0* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct Table_141ad79c0 {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    Entry_141ad79c0* entries;

    Iter_141ad79c0 Begin() const {
        return Iter_141ad79c0(entries, cap);
    }

    Entry_141ad79c0* End() const {
        return entries ? entries + cap : 0;
    }
};

struct Visitor_141ad79c0 {
    void** pTarget;
    void* f08;
    void* f10;
};
extern "C" void __fastcall FUN_141ad17c0(void* f08, uint32_t key, void* f10);

// Iterates occupied hash-table entries and invokes the entry visitor.
// src: PC_PDB_2019 0x141ad79c0
void Traverse_141ad79c0(Table_141ad79c0* table, Visitor_141ad79c0* vis) {
    Iter_141ad79c0 it = table->Begin();
    Entry_141ad79c0* end = table->End();
    while (it.cur != end) {
        if (*vis->pTarget == it.cur->val) {
            FUN_141ad17c0(vis->f08, it.cur->key, vis->f10);
        }
        it.Advance();
    }
}
}   // namespace f4m_141ad79c0

// @f4 0x141ad7a70
namespace f4m_141ad7a70 {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

public:
    // Visit every value until the functor stops.
    template <class F>
    __forceinline void ForEachImpl(const F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};


// src: reasoned names (only the id halves at +0x48/+0x50 and the flags at +0x98 are used here)
class BSGameSound
{
public:
    char cSoundData[0x48];
    unsigned int uiIDLow;
    unsigned int uiPad4C;
    unsigned int uiIDHigh;
    char cStateData[0x44];
    unsigned int uiFlags;
};

// The lambda passed to ForEach (captures the id and the result by reference): find the first live sound with that id.
struct FindSoundByIDFunctor
{
    BSContainer::ForEachResult operator()(const unsigned int&, BSGameSound* const& arpSound) const
    {
        const unsigned __int64 uiID = (static_cast<unsigned __int64>(arpSound->uiIDHigh) << 32) | arpSound->uiIDLow;
        if (uiID == ruiID && !(arpSound->uiFlags & 1))
            rpFound = arpSound;
        return rpFound ? BSContainer::kStop : BSContainer::kContinue;
    }
    const unsigned __int64& ruiID;
    BSGameSound*& rpFound;
};

typedef BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSGameSound*, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSGameSound*, BSTScatterTableDefaultKVStorage> >, 8> > TargetTable;

// BSTScatterTableBase<...>::ForEachImpl<FindSoundByIDFunctor>; the functor type cannot be named in a matching symbol
// (lambda or anonymous namespace), so the instantiation is written out here.
// src: PC_PDB_2019 0x141ad7a70
void FUN_141ad7a70(const TargetTable* apTable, const FindSoundByIDFunctor& aFunctor)
{
    apTable->ForEachImpl(aFunctor);
}
}   // namespace f4m_141ad7a70

// @f4 0x141ad7b20
namespace f4m_141ad7b20 {
int FUN_141ad52d0(void* context, uint32_t id, void* value);
struct ListEntry { uint32_t id; uint32_t hint; void* value; void* owner; };
class EntryTable { public:
    uint32_t flag; uint32_t count; uint64_t reserved08; uint64_t reserved10; uint64_t reserved18; ListEntry* entries; };
struct Iter { ListEntry* cur; ListEntry* end;
  bool atEmpty() const { return cur < end && cur->owner == 0; } };
int FUN_141ad7b20(EntryTable* table, void* context)
{
    ListEntry* it = 0; ListEntry* end = 0;
    if (table->entries) {
        Iter i; i.cur = table->entries; i.end = i.cur + table->count;
        while (i.atEmpty()) ++i.cur;
        it = i.cur; end = i.end;
    }

    ListEntry* stop = 0;
    if (table->entries)
        stop = table->entries + table->count;
    int result = 1;
    while (it != stop) {
        if (result != 1)
            break;
        result = FUN_141ad52d0(context, it->id, &it->value);
        do {
            ++it;
        } while (it < end && it->owner == 0);
    }
    return result;
}
}   // namespace f4m_141ad7b20

// @f4 0x141ad7bc0
namespace f4m_141ad7bc0 {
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

// A playing sound.  src: RTTI; layout src: reasoned (volume at +0xa4)
class BSGameSound {
public:
    // BSGameSound::SetVolume  // src: modding community (Buffout 4 PDB)
    void FUN_141aef530(float volume);

    uint8_t pad00[0xa4];
    float volume;
};

// A hash table: sound ids to sounds.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class SoundTable {
public:
    struct Entry {
        uint32_t key;
        BSGameSound* value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_9a9c7dadf79dd0104f410385252f1103_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void FUN_141ad7bc0(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_9a9c7dadf79dd0104f410385252f1103_: sets each sound's volume again (its type has no name in C++).
struct ResetVolumes9a9c7dad {
    BSContainer::ForEachResult operator()(uint32_t& id, BSGameSound*& sound)
    {
        sound->FUN_141aef530(sound->volume);
        return BSContainer::kContinue;
    }
};

// Calls the functor on each used entry until it says to stop.
template <>
void SoundTable::FUN_141ad7bc0<ResetVolumes9a9c7dad>(ResetVolumes9a9c7dad& functor)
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
}   // namespace f4m_141ad7bc0

// @f4 0x141ad7c60
namespace f4m_141ad7c60 {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

public:
    // Visit every value until the functor stops.
    template <class F>
    __forceinline void ForEachImpl(const F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};


// src: reasoned names (only the owner at +0x78 and the flags at +0x98 are used here)
class BSGameSound
{
public:
    char cSoundData[0x78];
    const void* pOwner;
    char cStateData[0x18];
    unsigned int uiFlags;
};

// The lambda passed to ForEach (captures the owner by reference): flag every sound of that owner.
struct FlagSoundsOfOwnerFunctor
{
    BSContainer::ForEachResult operator()(const unsigned int&, BSGameSound* const& arpSound) const
    {
        if (arpSound->pOwner == rpOwner)
            arpSound->uiFlags |= 0x8000;
        return BSContainer::kContinue;
    }
    const void* const& rpOwner;
};

typedef BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSGameSound*, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSGameSound*, BSTScatterTableDefaultKVStorage> >, 8> > TargetTable;

// BSTScatterTableBase<...>::ForEachImpl<FlagSoundsOfOwnerFunctor>; the functor type cannot be named in a matching symbol
// (lambda or anonymous namespace), so the instantiation is written out here.
// src: PC_PDB_2019 0x141ad7c60
void FUN_141ad7c60(const TargetTable* apTable, const FlagSoundsOfOwnerFunctor& aFunctor)
{
    apTable->ForEachImpl(aFunctor);
}
}   // namespace f4m_141ad7c60

// @f4 0x141ad7cf0
namespace f4m_141ad7cf0 {
struct Part;
void FUN_141ad8920(Part* part);

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void FUN_141ad7cf0();
};

// Hands the part on when there is one.
void Owner::FUN_141ad7cf0()
{
    if (part)
        FUN_141ad8920(part);
}
}   // namespace f4m_141ad7cf0

// @f4 0x141ad7d00
namespace f4m_141ad7d00 {
struct Entry {
    void* key;
    void* value;
    Entry* next;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && !current->next; }

struct Iterator {
    Entry* current;
    Entry* limit;

    void Skip()
    {
        while (IsEmpty(current, limit))
            current++;
    }
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint8_t pad[0x18];
    Entry* entries;

    Iterator begin()
    {
        Iterator it = { 0, 0 };
        if (entries) {
            it.current = entries;
            it.limit = entries + count;
            it.Skip();
        }
        return it;
    }

    Entry* end()
    {
        if (entries)
            return entries + count;
        return 0;
    }
};

extern int FUN_141ae0280(void* visitor, Entry* entry, void* value);

// Calls a visitor on each used entry of a hash table until it returns something other than 1.
void FUN_141ad7d00(Table* table, void* visitor)
{
    Iterator it = table->begin();
    Entry* end = table->end();
    int result = 1;
    while (it.current != end && result == 1) {
        result = FUN_141ae0280(visitor, it.current, it.current->value);
        do {
            it.current++;
        } while (it.current < it.limit && !it.current->next);
    }
}
}   // namespace f4m_141ad7d00

// @f4 0x141ad7e00
namespace f4m_141ad7e00 {
// src: PDB 1.10.155
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSGameSound *, BSTScatterTableDefaultKVStorage,
// BSTScatterTableDefaultHashPolicy<unsigned int>,
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSGameSound *, BSTScatterTableDefaultKVStorage> >,
// 8> >::GetAt<BSGameSound *>

struct BSGameSound;

struct SoundEntry
{
  unsigned int Key;    // 0x00
  BSGameSound* Value;  // 0x08
  SoundEntry* pNext;   // 0x10
};

struct SoundTable
{
  char gap0;                // 0x00
  unsigned int uiSize;      // 0x04
  unsigned int uiFree;      // 0x08
  unsigned int uiLastFree;  // 0x0c
  SoundEntry* pTerminator;  // 0x10
};

bool FUN_141ad7e00(SoundTable* table, const SoundEntry* apTable, unsigned int auiHashValue,
                   const unsigned int* aKey, BSGameSound** aValue)
{
  const SoundEntry* found = nullptr;
  if (apTable != nullptr)
  {
    const SoundEntry* entry = &apTable[auiHashValue & (table->uiSize - 1)];
    if (entry != nullptr && entry->pNext != nullptr)
    {
    checkEntry:
      if (entry->Key == *aKey)
        goto foundEntry;
      entry = entry->pNext;
      if (entry == nullptr)
        goto done;
      if (entry != table->pTerminator)
        goto checkEntry;
      goto done;
    foundEntry:
      found = entry;
    }
  }
done:

  const bool result = found != nullptr;
  if (result)
    *aValue = found->Value;
  return result;
}
}   // namespace f4m_141ad7e00

// @f4 0x141ad7e70
namespace f4m_141ad7e70 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool FUN_141ad7e70(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace f4m_141ad7e70

// @f4 0x141ad7ee0
namespace f4m_141ad7ee0 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool FUN_141ad7ee0(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace f4m_141ad7ee0

// @f4 0x141ad7f50
namespace f4m_141ad7f50 {
// Hash lookup: walks one bucket chain of 24-byte entries and hands back the
// value of the entry whose key matches.
// src: reasoned name (hash bucket lookup)

struct HashEntry {
    void* key;        // 0x00
    void* value;      // 0x08
    HashEntry* next;  // 0x10
};

struct HashTable {
    uint32_t unk00;       // 0x00
    uint32_t bucketCount; // 0x04
    uint32_t unk08;       // 0x08
    uint32_t unk0c;       // 0x0c
    HashEntry* end;       // 0x10
};

bool FUN_141ad7f50(HashTable* table, HashEntry* buckets, uint32_t hash, void** key, void** out)
{
    HashEntry* found = 0;
    if (buckets != 0) {
        HashEntry* entry = &buckets[(table->bucketCount - 1) & hash];
        if (entry != 0 && entry->next != 0) {
            void* wanted = *key;
            do {
                if (entry->key == wanted) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != 0 && entry != table->end);
        }
    }
    bool ok = found != 0;
    if (ok)
        *out = found->value;
    return ok;
}
}   // namespace f4m_141ad7f50

// @f4 0x141ad7fc0
namespace f4m_141ad7fc0 {
struct BucketNode {
    unsigned long long key;                   // +0x00
    unsigned long long value;                 // +0x08
    BucketNode* next;                         // +0x10
};

struct HashMapCtl {
    unsigned int f0;                          // +0x00
    unsigned int bucketCount;                 // +0x04
    unsigned int pad0;                        // +0x08
    unsigned int pad1;                        // +0x0c
    BucketNode* end;                          // +0x10
};

bool FUN_141ad7fc0(HashMapCtl* map, BucketNode** table, unsigned int want,
                   const unsigned long long* keyp, unsigned long long* outValue)
{
    BucketNode* hit = NULL;
    if (table != NULL) {
        unsigned int m = map->bucketCount - 1;
        unsigned long long idx = (unsigned long long)(m & want);
        BucketNode* nd = (BucketNode*)((unsigned char*)table + idx * 3ULL * 8ULL);
        if (nd != NULL && nd->next != NULL) {
            unsigned long long key = *keyp;
            do {
                if (nd->key == key) {
                    hit = nd;
                    break;
                }
                nd = nd->next;
            } while (nd != NULL && nd != map->end);
        }
    }
    bool found = (hit != NULL);
    if (found) {
        *outValue = hit->value;
    }
    return found;
}
}   // namespace f4m_141ad7fc0
