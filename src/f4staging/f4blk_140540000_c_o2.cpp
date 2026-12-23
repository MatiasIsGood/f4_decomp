// src/f4staging/f4blk_140540000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "TESForm.h"
#include <string.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include <functional>

// @f4 0x14054c120
namespace f4m_14054c120 {
struct Setting;
struct SettingDispatch
{
    const void* inheritedFormMethods[58];
    const char* (*GetName)(Setting* setting);
};

struct Setting
{
    const SettingDispatch* dispatch;
    void* owner;
    uint32_t formFlags;
    uint32_t formId;
    const char* editorId;
    const char* displayName;
    void* valueSource;
    float value;
};

struct SettingFilter
{
    const char* name;
};

struct Console;
extern Console* DAT_1458e0ae0;
const char* FUN_140053f30(const char* name, const char* filter);
void FUN_141262e90(Console* console, const char* format, ...);

uint32_t FUN_14054c120(const SettingFilter* filter, Setting* setting)
{
    const char* nameFilter = filter->name;
    if (nameFilter && FUN_140053f30(setting->dispatch->GetName(setting), nameFilter))
    {
        Console* console = DAT_1458e0ae0;
        const double value = setting->value;
        const char* name = setting->dispatch->GetName(setting);
        FUN_141262e90(console, "%s = %0.2f", name, value);
    }
    return 1;
}
}   // namespace f4m_14054c120

// @f4 0x14054c1a0
namespace f4m_14054c1a0 {
namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

class ConsoleLog;
extern ConsoleLog* DAT_1458e0ae0;      // the console log singleton

// src: PC_PDB_2019 (ConsoleLog::PrintLine 0x141262e90)
class ConsoleLog
{
public:
    void PrintLine(const char* apFormat, ...);
    // src: reasoned name (the singleton accessor; the caller reads the pointer before evaluating the arguments)
    static ConsoleLog* GetSingleton() { return DAT_1458e0ae0; }
};

extern const char DAT_142c9e668[];     // the quest line format (takes the editor ID)
extern const char DAT_142c9e680[];     // the target count line format

// src: PC_PDB_2019 (TESQuest : BGSStoryManagerTreeForm : TESForm; only the form's virtuals are used here)
class TESQuest : public TESForm
{
};

template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }

    // Calls the functor on every element until it says stop.
    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor)
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = functor(*it);
            if (eResult != BSContainer::kContinue)
                break;
        }
        return eResult;
    }
};

// src: reasoned layout (a quest target's own target list at 0x20)
class TESQuestTarget
{
public:
    char unk00[0x20];
    BSTArray<TESQuestTarget*> SubTargetsA;   // 0x20
};

// src: PC_PDB_2019 (QuestTargetArray : BSTArray<TESQuestTarget *,BSTArrayHeapAllocator>, 0x20)
class QuestTargetArray : public BSTArray<TESQuestTarget*>
{
public:
    unsigned __int64 uiNextRepath;   // 0x18
};

// src: PC_PDB_2019 (<lambda_f10b88618cc2265bb8643bf0b2249100>, TESScriptFunctions_Console.cpp: prints one target and
// counts it; its operator() is out of line at 0x1405353a0)
struct lambda_f10b88618cc2265bb8643bf0b2249100
{
    explicit lambda_f10b88618cc2265bb8643bf0b2249100(int& ariTargetCount) : riTargetCount(ariTargetCount) {}

    BSContainer::ForEachResult FUN_1405353a0(TESQuestTarget* apTarget) const;
    BSContainer::ForEachResult operator()(TESQuestTarget* apTarget) const { return FUN_1405353a0(apTarget); }

    int& riTargetCount;
};

namespace
{
class ShowQuestTargetsFunctor
{
public:
    BSContainer::ForEachResult operator()(TESQuest* const& arQuest, QuestTargetArray* arpTargetList);
};
}

// src: PC_PDB_2019 0x14054c1a0
BSContainer::ForEachResult ShowQuestTargetsFunctor::operator()(TESQuest* const& arQuest, QuestTargetArray* arpTargetList)
{
    if (arpTargetList)
    {
        ConsoleLog::GetSingleton()->PrintLine(DAT_142c9e668, arQuest->GetFormEditorID());
        ConsoleLog::GetSingleton()->PrintLine(DAT_142c9e680, arpTargetList->size);
        int iTargetCount = 1;
        QuestTargetArray::iterator it = arpTargetList->begin();
        QuestTargetArray::iterator itEnd = arpTargetList->end();
        // Q14: guarded do/while with the printing lambda made once inside the guard (the game builds the lambda after
        // the empty test and before the loop; a for loop with a per-iteration lambda keeps its store inside the loop,
        // a lambda made before the begin/end reads stores it too early)
        if (it != itEnd)
        {
            lambda_f10b88618cc2265bb8643bf0b2249100 kPrint(iTargetCount);
            do
            {
                (*it)->SubTargetsA.ForEach(kPrint);
                ++it;
            } while (it != itEnd);
        }
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_14054c1a0

// @f4 0x14054c2b0
namespace f4m_14054c2b0 {
void FUN_14054c2f0(void* apThis);

void* FUN_14054c2b0(void* apThis)
{
	FUN_14054c2f0(apThis);
	return apThis;
}
}   // namespace f4m_14054c2b0

// @f4 0x14054c2d0
namespace f4m_14054c2d0 {
void FUN_14054c480(void* apThis);

void* FUN_14054c2d0(void* apThis)
{
	FUN_14054c480(apThis);
	return apThis;
}
}   // namespace f4m_14054c2d0

// @f4 0x14054c2f0
namespace f4m_14054c2f0 {
// A string with a 512-byte inline buffer: the text pointer, a cached length (0xFFFF when not known) and the
// capacity.
struct BufferedString {
    char buffer[0x200];   // 000
    char* text;           // 200
    uint16_t length;      // 208
    uint16_t capacity;    // 20A
};

void FUN_140550bd0(BufferedString* string, const char* text, size_t size);  // sets the text with room for a size

// The string's length (counted when not cached).
inline uint32_t BufferedLength(const BufferedString* string)
{
    return string->length == 0xFFFF ? static_cast<uint32_t>(strlen(string->text)) : string->length;
}

// src: reasoned name (appends to a buffered string; the real name is not known yet).
// Appends text: grows the string when the result does not fit (cutting it to the new capacity), copies the text in
// (with an overlap-safe move when the text lies inside the string) and caches the new length. Returns the string.
BufferedString* FUN_14054c2f0(BufferedString* string, const char* text)
{
    if (text) {
        size_t count = strlen(text);
        size_t total = BufferedLength(string) + count;
        size_t capacity = string->capacity;
        if (total >= capacity) {
            FUN_140550bd0(string, string->text, total);
            capacity = string->capacity;
            const size_t last = capacity - 1;
            total = total < last ? total : last;
            count = total - BufferedLength(string);
        }
        if (string->text) {
            const uint32_t length = BufferedLength(string);
            char* end = string->text + length;
            const size_t room = capacity - length;
            const size_t copied = room < count ? room : count;
            if (text + count > end && string->text + copied > text) {
                memmove_s(end, copied, text, count);
            } else {
                memcpy_s(end, copied, text, count);
            }
            string->text[total] = 0;
            string->length = static_cast<uint16_t>(total <= 0xFFFF ? total : 0xFFFF);
        } else {
            FUN_140550bd0(string, text, 0);
        }
    }
    return string;
}
}   // namespace f4m_14054c2f0

// @f4 0x14054c480
namespace f4m_14054c480 {
// A string with a 1024-byte inline buffer: the text pointer, a cached length (0xFFFF when not known) and the
// capacity.
struct BufferedString1024 {
    char buffer[0x400];   // 000
    char* text;           // 400
    uint16_t length;      // 408
    uint16_t capacity;    // 40A
};

void FUN_140550cf0(BufferedString1024* string, const char* text, size_t size);  // sets the text with room for a size

// The string's length (counted when not cached).
inline uint32_t BufferedLength1024(const BufferedString1024* string)
{
    return string->length == 0xFFFF ? static_cast<uint32_t>(strlen(string->text)) : string->length;
}

// src: reasoned name (appends to a 1024-byte buffered string; the real name is not known yet).
// Appends text: grows the string when the result does not fit (cutting it to the new capacity), copies the text in
// (with an overlap-safe move when the text lies inside the string) and caches the new length. Returns the string.
BufferedString1024* FUN_14054c480(BufferedString1024* string, const char* text)
{
    if (text) {
        size_t count = strlen(text);
        size_t total = BufferedLength1024(string) + count;
        size_t capacity = string->capacity;
        if (total >= capacity) {
            FUN_140550cf0(string, string->text, total);
            capacity = string->capacity;
            const size_t last = capacity - 1;
            total = total < last ? total : last;
            count = total - BufferedLength1024(string);
        }
        if (string->text) {
            const uint32_t length = BufferedLength1024(string);
            char* end = string->text + length;
            const size_t room = capacity - length;
            const size_t copied = room < count ? room : count;
            if (text + count > end && string->text + copied > text) {
                memmove_s(end, copied, text, count);
            } else {
                memcpy_s(end, copied, text, count);
            }
            string->text[total] = 0;
            string->length = static_cast<uint16_t>(total <= 0xFFFF ? total : 0xFFFF);
        } else {
            FUN_140550cf0(string, text, 0);
        }
    }
    return string;
}
}   // namespace f4m_14054c480

// @f4 0x14054c610
namespace f4m_14054c610 {
namespace std {
template <class T> struct char_traits;
template <> struct char_traits<char> {};
template <class C, class T>
class __declspec(dllimport) basic_ios
{
public:
    virtual ~basic_ios() throw();
    char data[0x48];
};
}

typedef std::basic_ios<char, std::char_traits<char> > Ios_14054c610;

void FUN_14054ab30(Ios_14054c610* ios) throw();

struct Stream_14054c610
{
    char pad00[0x98];
    Ios_14054c610 ios;      // 0x98

    void FUN_14054c610() throw();
};

void Stream_14054c610::FUN_14054c610() throw()
{
    FUN_14054ab30(&ios);
    ios.std::basic_ios<char, std::char_traits<char> >::~basic_ios();
}
}   // namespace f4m_14054c610

// @f4 0x14054c634
namespace f4m_14054c634 {
void FUN_14054d270(void* p);

void FUN_14054c634(void* p)
{
    int offset = *(int*)((uint8_t*)p - 4);
    FUN_14054d270((uint8_t*)p - offset);
}
}   // namespace f4m_14054c634

// @f4 0x14054c650
namespace f4m_14054c650 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;

typedef void (*FUN_VTABLE_DTOR_140108ae0)(void*);

struct RefCounted_140108ae0 {
    void** vtable;
    volatile long refCount;
};

struct FUN_140108ae0_Struct {
    RefCounted_140108ae0* ptr;
};

extern "C" FUN_140108ae0_Struct* FUN_14054c650(FUN_140108ae0_Struct* self, int flags)
{
    RefCounted_140108ae0* obj = self->ptr;
    if (obj != nullptr) {
        RefCounted_140108ae0* base = reinterpret_cast<RefCounted_140108ae0*>(
            reinterpret_cast<uint8_t*>(obj) + 0x20);
        long prev = _InterlockedExchangeAdd(&base->refCount, -1);
        if (((prev - 1) & 0x3ff) == 0) {
            FUN_VTABLE_DTOR_140108ae0 dtor =
                reinterpret_cast<FUN_VTABLE_DTOR_140108ae0>(base->vtable[1]);
            dtor(base);
        }
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_14054c650

// @f4 0x14054c6d0
namespace f4m_14054c6d0 {
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern void FUN_141b0f450(BSSpinLock*, int*);
extern void FUN_141b0f2e0(BSSpinLock*, void*, int);
extern void FUN_140550860(void*, int, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls14054c6d0 {
public:
    void* vtbl;             // +0x00 (unused here; shape-compatible)

    Cls14054c6d0* FUN_14054c6d0(int flags);
};

Cls14054c6d0* Cls14054c6d0::FUN_14054c6d0(int flags)
{
    FUN_140550860(this, 0, 0);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_14054c6d0

// @f4 0x14054c730
namespace f4m_14054c730 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14054a150(void*, int);

void* FUN_14054c730(void* apArg1, int apArg2)
{
    FUN_14054a150((char*)apArg1 + 8, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14054c730

// @f4 0x14054c790
namespace f4m_14054c790 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_14054c790(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14054c790

// @f4 0x14054c7e0
namespace f4m_14054c7e0 {
struct FixedString
{
    const char* text;
};

struct NamedRecord
{
    FixedString name;
    void* record;
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b41e60(FixedString* name);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

NamedRecord* FUN_14054c7e0(NamedRecord* record, uint32_t flags)
{
    record->record = 0;
    FUN_141b41e60(&record->name);
    const uint32_t releaseStorage = 1;
    if (flags & releaseStorage)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, record, false);
    }
    return record;
}
}   // namespace f4m_14054c7e0

// @f4 0x14054c840
namespace f4m_14054c840 {
// Releases the object held by a smart pointer and reports the release to the
// allocation tracker.  The tracker is bypassed while its state is 2.

extern "C" {
void FUN_14054afd0(void* ptr);
void FUN_141b0f450(void* tracker, void* state);
void FUN_141b0f2e0(void* tracker, void* ptr, void* tag);
extern int DAT_1438cce00;
extern char DAT_1438cc980;
}

extern "C" long _InterlockedDecrement(volatile long* value);

struct RefCounted {
    long refCount;
};

struct ManagedPointer {
    RefCounted* object;

    ManagedPointer* FUN_14054c840(unsigned int flags);
};

ManagedPointer* ManagedPointer::FUN_14054c840(unsigned int flags) {
    RefCounted* object = this->object;
    if (object) {
        if (_InterlockedDecrement(&object->refCount) == 0) {
            FUN_14054afd0(object);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, object, 0);
        }
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_14054c840

// @f4 0x14054c8e0
namespace f4m_14054c8e0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b6d030(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_14054c8e0(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[4]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    FUN_141b6d030(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14054c8e0

// @f4 0x14054c950
namespace f4m_14054c950 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142ca21e8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_14054c950(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142ca21e8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_14054c950

// @f4 0x14054c9a0
namespace f4m_14054c9a0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142ca1fe8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_14054c9a0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142ca1fe8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_14054c9a0

// @f4 0x14054c9f0
namespace f4m_14054c9f0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142ca2028;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_14054c9f0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142ca2028;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_14054c9f0

// @f4 0x14054ca40
namespace f4m_14054ca40 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c9c048;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_14054ca40(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c9c048;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_14054ca40

// @f4 0x14054ca90
namespace f4m_14054ca90 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142ca2068;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_14054ca90(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142ca2068;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_14054ca90

// @f4 0x14054cae0
namespace f4m_14054cae0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142ca2068;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_14054cae0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142ca2068;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_14054cae0

// @f4 0x14054cb30
namespace f4m_14054cb30 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142ca21e8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_14054cb30(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142ca21e8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_14054cb30

// @f4 0x14054cb80
namespace f4m_14054cb80 {
// The function object's virtual table base; its slot 5 is the deleting destructor.
// src: RTTI (std::_Func_base<BSContainer::ForEachResult, BSScript::Object *, ...>)
namespace BSContainer {
enum ForEachResult {
    ForEachResult_Continue,
    ForEachResult_Stop
};
}

namespace BSScript {
class Object;
}

typedef std::_Func_base<BSContainer::ForEachResult, BSScript::Object *,
    std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil> FuncBase;

// The engine scratch-heap the function object was allocated from.
extern char DAT_1438cc980[];
extern int DAT_1438cce00;

void FUN_141b0f450(void *heap, void *lock);
void FUN_141b0f2e0(void *heap, void *memory, char aligned);

// src: RTTI (the std::function implementation object)
struct FuncImpl : FuncBase {
    FuncImpl *FUN_14054cb80(unsigned char dealloc);
};

FuncImpl *FuncImpl::FUN_14054cb80(unsigned char dealloc)
{
    this->FuncImpl::~FuncImpl();
    if (dealloc & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_14054cb80

// @f4 0x14054cbd0
namespace f4m_14054cbd0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142ca2068;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_14054cbd0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142ca2068;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_14054cbd0

// @f4 0x14054cc20
namespace f4m_14054cc20 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142ca21e8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_14054cc20(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142ca21e8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_14054cc20

// @f4 0x14054cc70
namespace f4m_14054cc70 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142ca21e8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_14054cc70(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142ca21e8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_14054cc70

// @f4 0x14054ccc0
namespace f4m_14054ccc0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c972f8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_14054ccc0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c972f8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_14054ccc0

// @f4 0x14054cd10
namespace f4m_14054cd10 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142ca1fe8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_14054cd10(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142ca1fe8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_14054cd10

// @f4 0x14054cd60
namespace f4m_14054cd60 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142ca21e8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_14054cd60(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142ca21e8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_14054cd60

// @f4 0x14054cdb0
namespace f4m_14054cdb0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142ca21e8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_14054cdb0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142ca21e8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_14054cdb0

// @f4 0x14054ce00
namespace f4m_14054ce00 {
struct MemoryManager;
struct CallableBase
{
    const void* vtable;
};

extern const void* DAT_142c9c048[];
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

CallableBase* FUN_14054ce00(CallableBase* callable, uint32_t flags)
{
    callable->vtable = DAT_142c9c048;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, callable, false);
    }
    return callable;
}
}   // namespace f4m_14054ce00

// @f4 0x14054ce50
namespace f4m_14054ce50 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142ca21e8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_14054ce50(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142ca21e8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_14054ce50

// @f4 0x14054cea0
namespace f4m_14054cea0 {
struct HeapManager;

extern HeapManager DAT_1438cc980;
extern int DAT_1438cce00;
// std::_Func_base<BSContainer::ForEachResult, unsigned int, float, ...> vtable.  src: RTTI
extern const void* DAT_142ca21e8[];

void FUN_141b0f450(HeapManager* heap, int* state);
void FUN_141b0f2e0(HeapManager* heap, void* block, bool aligned);

// A std::function target holding a BSContainer::ForEach lambda, allocated from the scrap heap.  src: RTTI
struct ForEachFunctionImpl {
    const void* const* vtable;

    ForEachFunctionImpl* FUN_14054cea0(uint32_t flags);
};

// Scalar deleting destructor: restores the base vtable and frees the object when bit 0 is set.
ForEachFunctionImpl* ForEachFunctionImpl::FUN_14054cea0(uint32_t flags) {
    vtable = DAT_142ca21e8;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14054cea0

// @f4 0x14054cef0
namespace f4m_14054cef0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142ca21e8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_14054cef0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142ca21e8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_14054cef0

// @f4 0x14054cf40
namespace f4m_14054cf40 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);

inline void FreeAllocation(void* allocation)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, allocation, false);
}

extern const void* DAT_142c972f8[];

struct ScriptObjectVisitorFunction
{
    const void* dispatch;
    ScriptObjectVisitorFunction* FUN_14054cf40(uint32_t flags);
};

ScriptObjectVisitorFunction* ScriptObjectVisitorFunction::FUN_14054cf40(uint32_t flags)
{
    dispatch = DAT_142c972f8;
    if (flags & 1)
        FreeAllocation(this);
    return this;
}
}   // namespace f4m_14054cf40

// @f4 0x14054cf90
namespace f4m_14054cf90 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142ca2028;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_14054cf90(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142ca2028;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_14054cf90

// @f4 0x14054cfe0
namespace f4m_14054cfe0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142ca21e8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_14054cfe0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142ca21e8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_14054cfe0
