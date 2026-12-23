// src/f4staging/f4blk_140b70000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include "BSSpinLock.h"

// @f4 0x140b7c160
namespace f4m_140b7c160 {
class DynamicMemoryManagementPol;
template<class C, int Max, class Policy> class BSStringT;
typedef BSStringT<char, -1, DynamicMemoryManagementPol> ButtonText;
extern bool FUN_140044040(ButtonText*, const char*, size_t);

template<> class BSStringT<char, -1, DynamicMemoryManagementPol> {
public:
    const char* c_str() const { return pString ? pString : ""; }
    BSStringT(const BSStringT& other) : pString(0), sLen(0), sMaxLen(0) {
        FUN_140044040(this, other.c_str(), 0);
    }
    char* pString;
    unsigned short sLen, sMaxLen;
};

class IMultiActivateUser {
public:
    virtual ~IMultiActivateUser();
    long refCount;
};
class BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy> class BSTSmartPointer {
public:
    T* pPtr;
    BSTSmartPointer(const BSTSmartPointer& other) : pPtr(other.pPtr) {
        if (other.pPtr)
            _InterlockedIncrement(&other.pPtr->refCount);
    }
};
class MultiActivateManager {
public:
    struct ButtonInfo {
        ButtonText TextStr;
        BSTSmartPointer<IMultiActivateUser, BSTSmartPointerIntrusiveRefCount> spCallbackObj;
        unsigned eButtonIndex;
        bool IsEnabled;
    };
};
template<unsigned N> class BSTSmallArrayHeapAllocator {
public:
    unsigned capacity;
    union { void* heap; unsigned char local[N]; };
    void* GetData() { return capacity & 0x80000000 ? static_cast<void*>(local) : heap; }
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    template<class Arg> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, Arg aP0);
};

typedef MultiActivateManager::ButtonInfo Button;

template<> template<>
// src: PC_PDB_2019 0x140b7c160
void BSTArray<Button, BSTSmallArrayHeapAllocator<128> >::ConstructItems<const Button&>(
    unsigned aiStartIndex, unsigned aiCount, const Button& aP0) {
    Button* next = static_cast<Button*>(GetData()) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) Button(aP0);
}
}   // namespace f4m_140b7c160

// @f4 0x140b7c910
namespace f4m_140b7c910 {
template <class T>
struct BSTOptional {
    BSTOptional() : hasValue(false) {}
    explicit BSTOptional(const T& a_value) : hasValue(false) { *this = a_value; }
    BSTOptional& operator=(const T& a_value)
    {
        if (hasValue) {
            value = a_value;
        } else {
            value = a_value;
            hasValue = true;
        }
        return *this;
    }

    T value;
    bool hasValue;
};

template <class E>
class BSTValueRequestEvent;

template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual int ProcessEvent(const T& a_event, void* a_source) = 0;
};

template <class T>
class BSTEventSource {
public:
    void RegisterSink(BSTEventSink<T>* a_sink);
};

namespace BSTGlobalEvent {
template <class T>
class EventSource {
public:
    explicit EventSource(void* a_owner);
    void* operator new(size_t, void* a_where) { return a_where; }
    void operator delete(void*, void*) {}

    uint8_t unk00[0x10];
    BSTEventSource<T> source;   // +0x10
};
}

class CompanionMenuEnabled;

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<CompanionMenuEnabled> >* DAT_145a66378;
extern uint8_t DAT_145a666c0[];
extern uint8_t* DAT_1458cec18;

template <class E>
inline BSTEventSource<BSTValueRequestEvent<E> >* GetValueRequestSource();

template <>
inline BSTEventSource<BSTValueRequestEvent<CompanionMenuEnabled> >* GetValueRequestSource<CompanionMenuEnabled>()
{
    if (!DAT_145a66378) {
        DAT_145a66378 = new (DAT_145a666c0) BSTGlobalEvent::EventSource<BSTValueRequestEvent<CompanionMenuEnabled> >(DAT_1458cec18 + 0x10);
    }
    return &DAT_145a66378->source;
}

template <class E>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<E> > {
public:
    explicit BSTValueEventSource(const bool& arValue) : OptionalValue(arValue)
    {
        DataLock.owningThread = 0;
        DataLock.lockCount = 0;
        DataLock;   // the game reads the new lock back once (its count is volatile)
        GetValueRequestSource<E>()->RegisterSink(this);
        BroadcastEvent();
    }
    virtual int ProcessEvent(const BSTValueRequestEvent<E>& a_event, void* a_source);
    void BroadcastEvent();

    BSTOptional<bool> OptionalValue;   // +0x08
    BSSpinLock DataLock;               // +0x0c
};

struct BSIntrusiveRefCounted {
    BSIntrusiveRefCounted() : refCount(0) {}
    uint32_t refCount;
};

class IMultiActivateUser : public BSIntrusiveRefCounted {
public:
    virtual ~IMultiActivateUser() {}
};

class CompanionListener : public IMultiActivateUser {
public:
    CompanionListener();
    virtual ~CompanionListener();

    const char* pCommandText;                            // +0x10
    BSTValueEventSource<CompanionMenuEnabled> _IsEnabled;  // +0x18
};

// src: PC_PDB_2019 0x140b7c910
// No command text yet; the "companion menu enabled" value starts as false and is broadcast at once.
CompanionListener::CompanionListener() : pCommandText(0), _IsEnabled(false)
{
}
}   // namespace f4m_140b7c910

// @f4 0x140b7ccd0
namespace f4m_140b7ccd0 {
// src: PC_PDB_2019 0x140b7ccd0

void FUN_141b10fc0(BSTArrayBase* array);

// Small-buffer allocator: the high bit of the capacity word marks the inline buffer as in use.
class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();

    void* GetData() { return (capacity & 0x80000000) ? (void*)&heapData : heapData; }

    uint32_t capacity;
    union {
        void* heapData;
        void* localData[4];
    };
};

class BGSEntryPointFunctionDataActivateChoice;

// BSTSmallArray<BGSEntryPointFunctionDataActivateChoice*, 4>
struct ActivateChoiceArray : BSTSmallArrayHeapAllocatorCore, BSTArrayBase {
    ~ActivateChoiceArray()
    {
        if (GetData()) {
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }
};

class IMultiActivateUser {
public:
    virtual ~IMultiActivateUser() {}
    void* activateTarget;
};

class ActivateChoiceListener : public IMultiActivateUser {
public:
    virtual ~ActivateChoiceListener();

    ActivateChoiceArray ActivateChoiceListA;
    float SkipDefaultChoice;
};

ActivateChoiceListener::~ActivateChoiceListener()
{
}
}   // namespace f4m_140b7ccd0
