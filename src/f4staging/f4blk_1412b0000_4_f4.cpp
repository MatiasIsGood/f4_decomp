// src/f4staging/f4blk_1412b0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>
#include <ctype.h>

// @f4 0x1412b41e0
namespace f4m_1412b41e0 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSTArrayIterator<T>: a pointer to the element)
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apItem) : pItem(apItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arRhs) const { return pItem != arRhs.pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    T& operator*() const { return *pItem; }

    T* pItem;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }

    void Remove(uint32_t auiIndex, uint32_t auiCount);

    // Removes elements by moving the last ones into their place (the order is not kept).
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        const uint32_t uiTail = size - auiIndex - auiCount;
        const uint32_t uiMove = uiTail < auiCount ? uiTail : auiCount;
        for (uint32_t i = 0; i < auiCount; ++i)
            static_cast<T*>(Allocator::data)[auiIndex + i].~T();
        MoveItems(Allocator::data, auiIndex, size - uiMove, uiMove, sizeof(T));
        size -= auiCount;
    }

    // The iterator forms: remove the element and return an iterator to the element now in its place.
    BSTArrayIterator<T> RemoveAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        Remove(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }
    BSTArrayIterator<T> RemoveFastAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        RemoveFast(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }

    template <class F>
    void ConditionalRemove(const F& aFunctor, bool abRemoveFast);
};

// src: PC_PDB_2019 (BSFixedStringCS, a case-sensitive pooled string)
class BSFixedStringCS
{
public:
    ~BSFixedStringCS();

    void* pData;
};

// src: PC_PDB_2019 (SubtitleInfo, 32 bytes: the text at 0x8; the time left at 0x18, name assumed)
struct SubtitleInfo
{
    char cData00[0x8];          // not read here
    BSFixedStringCS strText;    // 0x08
    char cData10[0x8];          // not read here
    int iTimeLeft;              // 0x18
    unsigned int uiPad1C;
};

// The lambda that marks subtitles whose time is up.
class lambda_dccd8e42b8d94ce7b3629da014785319
{
public:
    BSContainer::ForEachResult operator()(const SubtitleInfo& arInfo, bool& rbRemove) const
    {
        if (arInfo.iTimeLeft <= 0)
            rbRemove = true;
        return BSContainer::Continue;
    }
};

// Removes the elements the functor marks, until the functor stops.
// src: PC_PDB_2019 0x1412b41e0
template <class T, class Allocator>
template <class F>
void BSTArray<T, Allocator>::ConditionalRemove(const F& aFunctor, bool abRemoveFast)
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    BSTArrayIterator<T> it = begin();
    while (it != end() && eResult == BSContainer::Continue)
    {
        bool bRemove = false;
        eResult = aFunctor(*it, bRemove);
        if (bRemove)
        {
            if (abRemoveFast)
                it = RemoveFastAt(it);
            else
                it = RemoveAt(it);
        }
        else
            ++it;
    }
}

template void BSTArray<SubtitleInfo>::ConditionalRemove<lambda_dccd8e42b8d94ce7b3629da014785319>(
    const lambda_dccd8e42b8d94ce7b3629da014785319& aFunctor, bool abRemoveFast);
}   // namespace f4m_1412b41e0

// @f4 0x1412b4310
namespace f4m_1412b4310 {
struct BSFixedString
{
    const char* data;

    BSFixedString(const BSFixedString& other) { FUN_141b42770(other); }

    void FUN_141b42770(const BSFixedString& other);
};

struct NamedEntry
{
    uint32_t key;
    BSFixedString name;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t unk1C;

    NamedEntry(const NamedEntry& other)
        : key(other.key), name(other.name), unk10(other.unk10), unk18(other.unk18), unk1C(other.unk1C)
    {
    }
};

struct NamedEntryArray
{
    NamedEntry* data;
    uint32_t capacity;
    uint32_t unk0C;
    uint32_t size;

    void FUN_1412b4310(uint32_t index, uint32_t count, const NamedEntry& value);
};

// Copy-constructs count entries from value, starting at index.
void NamedEntryArray::FUN_1412b4310(uint32_t index, uint32_t count, const NamedEntry& value)
{
    NamedEntry* entry = data + index;
    for (uint32_t i = 0; i < count; ++i)
    {
        new (entry) NamedEntry(value);
        ++entry;
    }
}
}   // namespace f4m_1412b4310

// @f4 0x1412b4650
namespace f4m_1412b4650 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1412b4650Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class TESTopicInfo;

// A case-sensitive pooled string.  src: f4decomp_symbols.json (BSFixedStringCS)
class BSFixedStringCS {
public:
    BSFixedStringCS(const BSFixedStringCS& arString);
    ~BSFixedStringCS();

    const char* pData;
};

// A handle to a reference.  src: PC_PDB_2019 BSPointerHandle<TESObjectREFR> (layout)
struct Unknown1412b4650Handle {
    uint32_t uiHandle;
};

// How urgent a subtitle is.  src: PC_PDB_2019 SUBTITLE_PRIORITY
enum SUBTITLE_PRIORITY {
    SUBTITLE_PRIORITY_LOW = 0
};

// One subtitle on screen.  src: PC_PDB_2019 SubtitleInfo
struct SubtitleInfo {
    Unknown1412b4650Handle hSpeaker;
    BSFixedStringCS strSubtitleText;
    TESTopicInfo* pTopicInfo;
    SUBTITLE_PRIORITY ePriority;
    float fDistFromPlayer;
};

// BSTArray<SubtitleInfo, BSTArrayHeapAllocator>.  src: PC_PDB_2019 0x1412b4650
class Unknown1412b4650 : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // Add: appends a copy of aValue and returns its index.  src: PC_PDB_2019 0x1412b4650
    uint32_t FUN_1412b4650(const SubtitleInfo& aValue);
};

uint32_t Unknown1412b4650::FUN_1412b4650(const SubtitleInfo& aValue)
{
    Unknown1412b4650Functor functor;
    functor.vtable = DAT_142c4a948;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(SubtitleInfo));
    functor.vtable = DAT_142c496c8;
    if (index != 0xffffffff) {
        SubtitleInfo* slot = static_cast<SubtitleInfo*>(data) + index;
        if (slot) {
            new (slot) SubtitleInfo(aValue);
        }
    }
    return index;
}
}   // namespace f4m_1412b4650

// @f4 0x1412b4740
namespace f4m_1412b4740 {
// BSSpinLock::Lock  // src: modding community (Buffout 4 PDB)
void FUN_1400244d0(BSSpinLock* lock, const char* name);

// Holds a spin lock for its lifetime.  src: modding community (CommonLibF4)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock& spinLock) : lock(&spinLock) { FUN_1400244d0(lock, 0); }
    ~BSAutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }

    BSSpinLock* lock;
};

// A value that may be absent.  src: modding community (Buffout 4 PDB)
template <class T>
struct BSTOptional {
    BSTOptional() : hasValue(false) {}
    ~BSTOptional()
    {
        if (hasValue) {
            GetValue().~T();
        }
    }

    bool operator==(const T& other) const { return HasValue() && GetValue() == other; }
    bool HasValue() const { return hasValue; }

    BSTOptional& operator=(T& other)
    {
        if (HasValue()) {
            GetValue() = other;
        } else {
            new (storage) T(other);
            hasValue = true;
        }
        return *this;
    }

    // Destroys the value, if any.  src: modding community (CommonLibF4)
    void Reset()
    {
        if (hasValue) {
            GetValue().~T();
            hasValue = false;
        }
    }

    T& GetValue() { return *reinterpret_cast<T*>(storage); }
    const T& GetValue() const { return *reinterpret_cast<const T*>(storage); }

    // The value's storage (a T only while hasValue is set).  src: reasoned
    union {
        uint8_t storage[sizeof(T)];
        void* alignment;
    };
    bool hasValue;
};

// src: modding community (Buffout 4 PDB)
class HUDSubtitleDisplayEvent;
template <class Event>
struct BSTValueRequestEvent;

// The value type an event carries.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEventValue;
// A shared, reference-counted string.  src: modding community (Buffout 4 PDB)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    BSFixedString& operator=(const BSFixedString& other) { return FUN_141b41ed0(other); }

    // BSFixedString::operator=(BSFixedString&)  // src: modding community (Buffout 4 PDB)
    BSFixedString& FUN_141b41ed0(const BSFixedString& other);

    void* data;
};
// A case-sensitive shared string.  src: modding community (Buffout 4 PDB)
class BSFixedStringCS {
public:
    BSFixedStringCS(BSFixedStringCS& other) { FUN_141b42770(other); }
    ~BSFixedStringCS() { FUN_141b427e0(); }
    BSFixedStringCS& operator=(BSFixedStringCS& other) { return FUN_141b42850(other); }

    // BSFixedStringCS::operator=(BSFixedStringCS&)  // src: modding community (Buffout 4 PDB)
    BSFixedStringCS& FUN_141b42850(BSFixedStringCS& other);

    // BSFixedStringCS::BSFixedStringCS(BSFixedStringCS&)  // src: modding community (Buffout 4 PDB)
    void FUN_141b42770(BSFixedStringCS& other);
    // BSFixedStringCS::~BSFixedStringCS  // src: modding community (Buffout 4 PDB)
    void FUN_141b427e0();

    void* data;
};

// The value of HUDSubtitleDisplayEvent: two strings.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (a
// BSFixedStringCS, then a BSFixedStringCS)
struct HUDSubtitleDisplayData {
    BSFixedStringCS first;
    BSFixedStringCS second;
};
template <>
struct BSTValueEventValue<HUDSubtitleDisplayEvent> {
    typedef HUDSubtitleDisplayData Type;
};

// The event a value source sends: the value, or none.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEvent {
    typedef typename BSTValueEventValue<Event>::Type ValueType;

    BSTValueEvent() {}
    explicit BSTValueEvent(ValueType& value) { optionalValue = value; }

    BSTOptional<ValueType> optionalValue;
};

// What a sink tells the source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    kContinue = 0,
    kStop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// Asks a value source for its value: the sink to send it to.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueRequestEvent {
    BSTEventSink<BSTValueEvent<Event> >* requester;
};

// Keeps the latest value of an event and sends it to whoever asks.  src: RTTI
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event> > {
public:
    typedef typename BSTValueEventValue<Event>::Type ValueType;

    BSEventNotifyControl ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event> >* source);
    void ClearValueIfHasValue();
    // BSTValueEventSource<HUDSubtitleDisplayEvent>::BroadcastEvent  // src: modding community (Buffout 4 PDB)
    void FUN_140d4b150();

    BSTOptional<ValueType> optionalValue;
    BSSpinLock dataLock;
};

// Drops the held value and announces it, when there is one.  src: modding community (Buffout 4 PDB)
template <>
void BSTValueEventSource<HUDSubtitleDisplayEvent>::ClearValueIfHasValue()
{
    BSAutoLock locker(dataLock);
    if (optionalValue.HasValue()) {
        optionalValue.Reset();
        FUN_140d4b150();
    }
}
}   // namespace f4m_1412b4740

// @f4 0x1412b4b20
namespace f4m_1412b4b20 {
// BSSpinLock::Lock  // src: modding community (Buffout 4 PDB)
void FUN_1400244d0(BSSpinLock* lock, const char* name);

// Holds a spin lock for its lifetime.  src: modding community (CommonLibF4)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock& spinLock) : lock(&spinLock) { FUN_1400244d0(lock, 0); }
    ~BSAutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }

    BSSpinLock* lock;
};

// A value that may be absent.  src: modding community (Buffout 4 PDB)
template <class T>
struct BSTOptional {
    BSTOptional() : hasValue(false) {}
    ~BSTOptional()
    {
        if (hasValue) {
            GetValue().~T();
        }
    }

    bool operator==(const T& other) const { return HasValue() && GetValue() == other; }
    bool HasValue() const { return hasValue; }

    BSTOptional& operator=(T& other)
    {
        if (HasValue()) {
            GetValue() = other;
        } else {
            new (storage) T(other);
            hasValue = true;
        }
        return *this;
    }

    // BSTOptional<HUDSubtitleDisplayData>::SetValueIfDifferent  // src: modding community (Buffout 4 PDB)
    bool FUN_1412b4a80(T& other);

    // Destroys the value, if any.  src: modding community (CommonLibF4)
    void Reset()
    {
        if (hasValue) {
            GetValue().~T();
            hasValue = false;
        }
    }

    T& GetValue() { return *reinterpret_cast<T*>(storage); }
    const T& GetValue() const { return *reinterpret_cast<const T*>(storage); }

    // The value's storage (a T only while hasValue is set).  src: reasoned
    union {
        uint8_t storage[sizeof(T)];
        void* alignment;
    };
    bool hasValue;
};

// src: modding community (Buffout 4 PDB)
class HUDSubtitleDisplayEvent;
template <class Event>
struct BSTValueRequestEvent;

// The value type an event carries.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEventValue;
// A shared, reference-counted string.  src: modding community (Buffout 4 PDB)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    BSFixedString& operator=(const BSFixedString& other) { return FUN_141b41ed0(other); }

    // BSFixedString::operator=(BSFixedString&)  // src: modding community (Buffout 4 PDB)
    BSFixedString& FUN_141b41ed0(const BSFixedString& other);

    void* data;
};
// A case-sensitive shared string.  src: modding community (Buffout 4 PDB)
class BSFixedStringCS {
public:
    BSFixedStringCS(BSFixedStringCS& other) { FUN_141b42770(other); }
    ~BSFixedStringCS() { FUN_141b427e0(); }
    BSFixedStringCS& operator=(BSFixedStringCS& other) { return FUN_141b42850(other); }

    // BSFixedStringCS::operator=(BSFixedStringCS&)  // src: modding community (Buffout 4 PDB)
    BSFixedStringCS& FUN_141b42850(BSFixedStringCS& other);

    // BSFixedStringCS::BSFixedStringCS(BSFixedStringCS&)  // src: modding community (Buffout 4 PDB)
    void FUN_141b42770(BSFixedStringCS& other);
    // BSFixedStringCS::~BSFixedStringCS  // src: modding community (Buffout 4 PDB)
    void FUN_141b427e0();

    void* data;
};

// The value of HUDSubtitleDisplayEvent: two strings.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (a
// BSFixedStringCS, then a BSFixedStringCS)
struct HUDSubtitleDisplayData {
    BSFixedStringCS first;
    BSFixedStringCS second;
};
template <>
struct BSTValueEventValue<HUDSubtitleDisplayEvent> {
    typedef HUDSubtitleDisplayData Type;
};

// The event a value source sends: the value, or none.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEvent {
    typedef typename BSTValueEventValue<Event>::Type ValueType;

    BSTValueEvent() {}
    explicit BSTValueEvent(ValueType& value) { optionalValue = value; }

    BSTOptional<ValueType> optionalValue;
};

// What a sink tells the source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    kContinue = 0,
    kStop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// Asks a value source for its value: the sink to send it to.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueRequestEvent {
    BSTEventSink<BSTValueEvent<Event> >* requester;
};

// Keeps the latest value of an event and sends it to whoever asks.  src: RTTI
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event> > {
public:
    typedef typename BSTValueEventValue<Event>::Type ValueType;

    BSEventNotifyControl ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event> >* source);
    bool SetValueIfDifferent(ValueType& value);
    // BSTValueEventSource<HUDSubtitleDisplayEvent>::BroadcastEvent  // src: modding community (Buffout 4 PDB)
    void FUN_140d4b150();

    BSTOptional<ValueType> optionalValue;
    BSSpinLock dataLock;
};

// Stores the value and sends it when it differs from the one held; true when it did.  src: modding community (Buffout 4 PDB)
template <>
bool BSTValueEventSource<HUDSubtitleDisplayEvent>::SetValueIfDifferent(ValueType& value)
{
    BSAutoLock locker(dataLock);
    bool changed = optionalValue.FUN_1412b4a80(value);
    if (changed) {
        FUN_140d4b150();
    }
    return changed;
}
}   // namespace f4m_1412b4b20

// @f4 0x1412b4ce0
namespace f4m_1412b4ce0 {
class BSFixedString {
public:
    const char* QString() const;

private:
    const char* data;
};

namespace Scaleform {
namespace GFx {
class Movie {
public:
    bool IsAvailable(const char* path) const;
};

class Value {
    enum ValueType { Undefined = 0, Managed = 0x40 };
public:
    explicit Value(ValueType valueType = Undefined) : objectInterface(nullptr), type(valueType) {}
    ~Value() {
        if (IsManaged())
            ReleaseManagedValue();
    }

    bool GotoAndPlay(unsigned int frame) { return objectInterface->GotoAndPlay(object, frame, false); }

private:
    bool IsManaged() const { return (type & Managed) == Managed; }
    void ReleaseManagedValue() {
        objectInterface->ObjectRelease(this, object);
        objectInterface = nullptr;
    }
    class ObjectInterface {
    public:
        void ObjectRelease(Value* value, void* object);
        bool GotoAndPlay(void* object, unsigned int frame, bool stop);
    };
    ObjectInterface* objectInterface;
    ValueType type;
    void* object;
    void* auxiliaryData;
};
static_assert(sizeof(Value) == 0x20, "GFx value layout");
}
}

extern "C" bool FUN_142101df0(const Scaleform::GFx::Movie& movie, Scaleform::GFx::Value* value,
                              const char* path);
int FormatTextBuffer(char* buffer, size_t capacity, const char* format, ...);

inline void Lowercase(char* text, unsigned int capacity) {
    for (unsigned int index = 0; text[index]; ++index) {
        if (index >= capacity)
            break;
        text[index] = static_cast<char>(tolower(text[index]));
    }
}

enum UI_MESSAGE_TYPE { kUpdate = 0 };
enum UI_MESSAGE_RESULTS { kHandled = 0, kPassOn = 2 };

class UIMessage {
public:
    virtual ~UIMessage();
    virtual void* GetData();
    virtual const void* GetData() const;

    BSFixedString menuName;
    UI_MESSAGE_TYPE type;
};

class BSUIMessageData : public UIMessage {
public:
    void* argument;
    BSFixedString string;
};

class IMenu {
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& message);

protected:
    unsigned char menuState[0x38];
    Scaleform::GFx::Movie* movie;
};

class TitleSequenceMenu : public IMenu {
public:
    UI_MESSAGE_RESULTS ProcessMessage(UIMessage& message) override;
};

// src: PC_PDB_2019 0x1412b4ce0
UI_MESSAGE_RESULTS TitleSequenceMenu::ProcessMessage(UIMessage& message) {
    UI_MESSAGE_RESULTS result = kPassOn;
    if (message.type == kUpdate && message.GetData()) {
        result = kHandled;
        Scaleform::GFx::Value clip;
        const BSUIMessageData& data = *static_cast<const BSUIMessageData*>(message.GetData());
        char path[260];
        FormatTextBuffer(path, sizeof(path), "_root.%s", data.string.QString());
        Lowercase(path, sizeof(path));

        if (movie->IsAvailable(path)) {
            FUN_142101df0(*movie, &clip, path);
            clip.GotoAndPlay(1);
        }
    }
    return result;
}
}   // namespace f4m_1412b4ce0

// @f4 0x1412b4e20
namespace f4m_1412b4e20 {
// A pooled, case-insensitive game string.  class key unknown (no RTTI)
class BSFixedString;

// What a UI message asks a menu to do.  src: modding community (CommonLibF4)
enum UI_MESSAGE_TYPE {
    kUpdate = 0,
    kShow = 1,
    kReshow = 2,
    kHide = 3,
    kForceHide = 4
};

// The queue of messages for the menus.  class key unknown (no RTTI)
class UIMessageQueue {
public:
    // UIMessageQueue::AddMessage  // src: modding community (Buffout 4 PDB)
    void FUN_14204cb90(BSFixedString& menu, UI_MESSAGE_TYPE type);
};

// The UIMessageQueue singleton.  src: reasoned
extern UIMessageQueue* DAT_1458d0ac8;

// The menus' names.  src: modding community (Buffout 4 PDB)
namespace InterfaceStrings {
    // InterfaceStrings::QTitleSequenceMenu  // src: modding community (Buffout 4 PDB)
    BSFixedString& FUN_14204c6f0();
}

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// src: RTTI
class TitleSequenceMenu {
public:
    static void ShowTitleSequenceMenu();
};

// Asks the Title Sequence Menu to open.  src: modding community (Buffout 4 PDB)
void TitleSequenceMenu::ShowTitleSequenceMenu()
{
    MemoryContextScope context(66);
    UIMessageQueue* queue = DAT_1458d0ac8;
    queue->FUN_14204cb90(InterfaceStrings::FUN_14204c6f0(), kShow);
}
}   // namespace f4m_1412b4e20

// @f4 0x1412b4e90
namespace f4m_1412b4e90 {
// A pooled, case-insensitive game string.  class key unknown (no RTTI)
class BSFixedString;

// What a UI message asks a menu to do.  src: modding community (CommonLibF4)
enum UI_MESSAGE_TYPE {
    kUpdate = 0,
    kShow = 1,
    kReshow = 2,
    kHide = 3,
    kForceHide = 4
};

// The queue of messages for the menus.  class key unknown (no RTTI)
class UIMessageQueue {
public:
    // UIMessageQueue::AddMessage  // src: modding community (Buffout 4 PDB)
    void FUN_14204cb90(BSFixedString& menu, UI_MESSAGE_TYPE type);
};

// The UIMessageQueue singleton.  src: reasoned
extern UIMessageQueue* DAT_1458d0ac8;

// The menus' names.  src: modding community (Buffout 4 PDB)
namespace InterfaceStrings {
    // InterfaceStrings::QTitleSequenceMenu  // src: modding community (Buffout 4 PDB)
    BSFixedString& FUN_14204c6f0();
}

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// src: RTTI
class TitleSequenceMenu {
public:
    static void HideTitleSequenceMenu();
};

// Asks the Title Sequence Menu to close.  src: modding community (Buffout 4 PDB)
void TitleSequenceMenu::HideTitleSequenceMenu()
{
    MemoryContextScope context(66);
    UIMessageQueue* queue = DAT_1458d0ac8;
    queue->FUN_14204cb90(InterfaceStrings::FUN_14204c6f0(), kHide);
}
}   // namespace f4m_1412b4e90

// @f4 0x1412b4f60
namespace f4m_1412b4f60 {
// A pooled, case-insensitive game string.  class key unknown (no RTTI)
class BSFixedString;

// What a UI message asks a menu to do.  src: modding community (CommonLibF4)
enum UI_MESSAGE_TYPE {
    kUpdate = 0,
    kShow = 1,
    kReshow = 2,
    kHide = 3,
    kForceHide = 4
};

// The queue of messages for the menus.  class key unknown (no RTTI)
class UIMessageQueue {
public:
    // UIMessageQueue::AddMessage  // src: modding community (Buffout 4 PDB)
    void FUN_14204cb90(BSFixedString& menu, UI_MESSAGE_TYPE type);
};

// The UIMessageQueue singleton.  src: reasoned
extern UIMessageQueue* DAT_1458d0ac8;

// The menus' names.  src: modding community (Buffout 4 PDB)
namespace InterfaceStrings {
    // InterfaceStrings::QTitleSequenceMenu  // src: modding community (Buffout 4 PDB)
    BSFixedString& FUN_14204c6f0();
}

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

namespace TitleSequenceMenuUtils {

// Asks the Title Sequence Menu to open.  src: modding community (Buffout 4 PDB)
void ShowTitleSequenceMenu()
{
    MemoryContextScope context(66);
    UIMessageQueue* queue = DAT_1458d0ac8;
    queue->FUN_14204cb90(InterfaceStrings::FUN_14204c6f0(), kShow);
}
}
}   // namespace f4m_1412b4f60

// @f4 0x1412b4fd0
namespace f4m_1412b4fd0 {
// A pooled, case-insensitive game string.  class key unknown (no RTTI)
class BSFixedString;

// What a UI message asks a menu to do.  src: modding community (CommonLibF4)
enum UI_MESSAGE_TYPE {
    kUpdate = 0,
    kShow = 1,
    kReshow = 2,
    kHide = 3,
    kForceHide = 4
};

// The queue of messages for the menus.  class key unknown (no RTTI)
class UIMessageQueue {
public:
    // UIMessageQueue::AddMessage  // src: modding community (Buffout 4 PDB)
    void FUN_14204cb90(BSFixedString& menu, UI_MESSAGE_TYPE type);
};

// The UIMessageQueue singleton.  src: reasoned
extern UIMessageQueue* DAT_1458d0ac8;

// The menus' names.  src: modding community (Buffout 4 PDB)
namespace InterfaceStrings {
    // InterfaceStrings::QTitleSequenceMenu  // src: modding community (Buffout 4 PDB)
    BSFixedString& FUN_14204c6f0();
}

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

namespace TitleSequenceMenuUtils {

// Asks the Title Sequence Menu to close.  src: modding community (Buffout 4 PDB)
void HideTitleSequenceMenu()
{
    MemoryContextScope context(66);
    UIMessageQueue* queue = DAT_1458d0ac8;
    queue->FUN_14204cb90(InterfaceStrings::FUN_14204c6f0(), kHide);
}
}
}   // namespace f4m_1412b4fd0
