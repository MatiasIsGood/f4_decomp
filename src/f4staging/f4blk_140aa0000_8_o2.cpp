// src/f4staging/f4blk_140aa0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>

// @f4 0x140aa8060
namespace f4m_140aa8060 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140aa8060(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140aa8060

// @f4 0x140aa8080
namespace f4m_140aa8080 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140aa8080(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140aa8080

// @f4 0x140aa80d0
namespace f4m_140aa80d0 {
// The array halves' constructors.  src: BSTArray.h note
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        FUN_141b10fd0(&heap);
        FUN_141b10d00(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140AA80D0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140AA80D0();
};

// Starts unlocked with empty lists.
LockedLists140AA80D0::LockedLists140AA80D0() : flag(false)
{
}
}   // namespace f4m_140aa80d0

// @f4 0x140aa8140
namespace f4m_140aa8140 {
// The array halves' constructors.  src: BSTArray.h note
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        FUN_141b10fd0(&heap);
        FUN_141b10d00(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140AA8140 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140AA8140();
};

// Starts unlocked with empty lists.
LockedLists140AA8140::LockedLists140AA8140() : flag(false)
{
}
}   // namespace f4m_140aa8140

// @f4 0x140aa8290
namespace f4m_140aa8290 {
// Value event CurrentRadsDisplayMagnitude.  src: RTTI
struct CurrentRadsDisplayMagnitude {
    int value;
};

// Request sent to the value source asking it to resend its current value.  src: RTTI
template <class T>
class BSTValueRequestEvent {
public:
    void* sink;
};

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual int ProcessEvent(const T& event, void* source) = 0;
};

// Spin lock guarding the cached value.
struct ValueLock {
    ValueLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

// The cached value and whether it is set.
template <class T>
struct BSTValueState {
    BSTValueState() : hasValue(false) {}

    T value;
    bool hasValue;
};

// Sink that caches the latest value of a value event.  src: RTTI
template <class T>
class BSTValueEventSink : public BSTEventSink<T> {
public:
    BSTValueEventSink();
    virtual int ProcessEvent(const T& event, void* source);

    BSTValueState<T> state;
    bool requested;
    ValueLock lock;
};

// The global event source holder: a header followed by the event source itself.
struct GlobalEventSourceHolder {
    void* vtable;
    void* owner;
    char source[1];
};

extern GlobalEventSourceHolder* DAT_145a65ed8;
extern GlobalEventSourceHolder* DAT_145a65ed0;
extern char DAT_145a65f50[];
extern char DAT_145a65ee0[];
extern char* DAT_1458cec18;

GlobalEventSourceHolder* FUN_140aa8350(void* buffer, void* manager);
GlobalEventSourceHolder* FUN_140aa8400(void* buffer, void* manager);
void FUN_140aa9610(void* source, BSTEventSink<CurrentRadsDisplayMagnitude>* sink);
void FUN_140aa90e0(void* source, BSTValueRequestEvent<CurrentRadsDisplayMagnitude>* event);

template <>
BSTValueEventSink<CurrentRadsDisplayMagnitude>::BSTValueEventSink() : requested(false)
{
    GlobalEventSourceHolder* holder = DAT_145a65ed8;
    if (!holder) {
        holder = FUN_140aa8350(DAT_145a65f50, DAT_1458cec18 + 0x10);
        DAT_145a65ed8 = holder;
    }
    FUN_140aa9610(holder->source, this);

    BSTValueRequestEvent<CurrentRadsDisplayMagnitude> request;
    request.sink = this;
    GlobalEventSourceHolder* requestHolder = DAT_145a65ed0;
    if (!requestHolder) {
        requestHolder = FUN_140aa8400(DAT_145a65ee0, DAT_1458cec18 + 0x10);
        DAT_145a65ed0 = requestHolder;
    }
    FUN_140aa90e0(requestHolder->source, &request);
}
}   // namespace f4m_140aa8290

// @f4 0x140aa8530
namespace f4m_140aa8530 {
struct BSTEventSinkCurrentRadsDisplayMagnitude;  // BSTEventSink<CurrentRadsDisplayMagnitude>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<CurrentRadsDisplayMagnitude>*, BSTArrayHeapAllocator>
struct BSTEventSinkCurrentRadsDisplayMagnitudePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140aa8530();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkCurrentRadsDisplayMagnitudePtrArray::FUN_140aa8530()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140aa8530

// @f4 0x140aa8570
namespace f4m_140aa8570 {
struct BSTEventSinkBSTValueRequestEventCurrentRadsDisplayMagnitude;  // BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventCurrentRadsDisplayMagnitudePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140aa8570();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventCurrentRadsDisplayMagnitudePtrArray::FUN_140aa8570()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140aa8570

// @f4 0x140aa85e0
namespace f4m_140aa85e0 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void FUN_140aa85e0(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }
}
}   // namespace f4m_140aa85e0

// @f4 0x140aa8680
namespace f4m_140aa8680 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void FUN_140aa8680(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }
}
}   // namespace f4m_140aa8680

// @f4 0x140aa8780
namespace f4m_140aa8780 {
// The current-radiation-magnitude value event sink.  src: RTTI
struct CurrentRadsSink {
    void* volatile vfptr;  // 0x00
    int unk08;             // 0x08
    bool flag;             // 0x0c
};

// The two vftables this sink switches between.  src: RTTI
extern "C" char DAT_142d18d80[];  // BSTValueEventSink<CurrentRadsDisplayMagnitude> vftable
extern "C" char DAT_142d18d68[];  // BSTEventSink<CurrentRadsDisplayMagnitude> vftable

// The global dispatcher that owns the registered sink array.  src: sibling registration routine
extern CurrentRadsSink* DAT_145a65ed8;

// Removes a sink from a dispatcher's sink array.  src: this function's call site
extern "C" void FUN_140aa9af0(void* dispatcher, CurrentRadsSink* sink);

// Destroys the value event sink: detaches it from the global dispatcher,
// clears its registration flag and restores the base vftable.
void FUN_140aa8780(CurrentRadsSink* sink)
{
    sink->vfptr = DAT_142d18d80;
    CurrentRadsSink* dispatcher = DAT_145a65ed8;
    if (dispatcher) {
        FUN_140aa9af0((char*)dispatcher + 0x10, sink);
    }
    if (sink->flag) {
        sink->flag = false;
    }
    sink->vfptr = DAT_142d18d68;
}
}   // namespace f4m_140aa8780

// @f4 0x140aa87d0
namespace f4m_140aa87d0 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a65ed8;

struct EventSource140aa87d0 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void FUN_140aa87d0();
};
// BSTEventSource destructor.
void FUN_140aa85e0(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140aa87d0::FUN_140aa87d0()
{
    FUN_140aa85e0(source);
    vftable = DAT_142c4b900;
    DAT_145a65ed8 = NULL;
}
}   // namespace f4m_140aa87d0

// @f4 0x140aa8800
namespace f4m_140aa8800 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a65ed0;

struct EventSource140aa8800 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void FUN_140aa8800();
};
// BSTEventSource destructor.
void FUN_140aa8680(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140aa8800::FUN_140aa8800()
{
    FUN_140aa8680(source);
    vftable = DAT_142c4b900;
    DAT_145a65ed0 = NULL;
}
}   // namespace f4m_140aa8800

// @f4 0x140aa8850
namespace f4m_140aa8850 {
// addr: 0x140aa8850
// src: PC_PDB_2019 0x140aa8850
// src: RTTI HUDRadiationMeter::~HUDRadiationMeter


// Types not in shared headers (flagged Q5, accepted) // src: PC_PDB_2019 0x140aa8850

struct HUDComponentBase_140aa8850 { // src: PC_PDB_2019 0x140aa8850
    void* vtable;
    char pad_8[0xf0];
};

struct BSGFxShaderFXTarget_140aa8850 { // src: PC_PDB_2019 0x140aa8850
    void* vtable;
    char pad_8[0xa8];
};

struct BSTEventSink_ShowingWideSubtitleEvent_140aa8850 { // src: PC_PDB_2019 0x140aa8850
    void* __vftable;
};

struct BSTValueEventSink_ShowingWideSubtitleEvent_140aa8850 : BSTEventSink_ShowingWideSubtitleEvent_140aa8850 { // src: PC_PDB_2019 0x140aa8850
    struct {
        struct {
            char AlignedBuffer;
            bool hasValue;
        } OptionalValue;
        bool EventReceived;
    } EventDataStruct;
    BSSpinLock DataLock;
};

struct BSTEventSink_CurrentRadsDisplayMagnitude_140aa8850 { // src: PC_PDB_2019 0x140aa8850
    void* __vftable;
};

struct BSTValueEventSink_CurrentRadsDisplayMagnitude_140aa8850 : BSTEventSink_CurrentRadsDisplayMagnitude_140aa8850 { // src: PC_PDB_2019 0x140aa8850
    struct __declspec(align(4)) {
        struct __declspec(align(4)) {
            char AlignedBuffer[4];
            bool hasValue;
        } OptionalValue;
        bool EventReceived;
    } EventDataStruct;
    BSSpinLock DataLock;
};

struct BSStaticStringT_16_140aa8850 { // src: PC_PDB_2019 0x140aa8850
    char pMemberString[16];
    char* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

struct __declspec(novtable) HUDRadiationMeter_140aa8850 : HUDComponentBase_140aa8850 { // src: PC_PDB_2019 0x140aa8850
    BSGFxShaderFXTarget_140aa8850 RadsNumber_tf;
    BSGFxShaderFXTarget_140aa8850 RADS_tf;
    BSGFxShaderFXTarget_140aa8850 RadsIcon_mc;
    BSStaticStringT_16_140aa8850 CurrentRadsText;
    BSTValueEventSink_CurrentRadsDisplayMagnitude_140aa8850 RadsCount;
    BSTValueEventSink_ShowingWideSubtitleEvent_140aa8850 ShowingWideSubtitle;

    ~HUDRadiationMeter_140aa8850();
};

extern "C" {
    void FUN_140a04fa0(HUDRadiationMeter_140aa8850* thisPtr);
    void FUN_140a06860(void* a, void* b);
    void FUN_140aa9af0(void* a, void* b);
    void FUN_1420f16d0(void* thisPtr);
}

extern const unsigned char DAT_142d136a0[];
extern const unsigned char DAT_142d136b8[];
extern const unsigned char DAT_142d18d68[];
extern const unsigned char DAT_142d18d80[];
extern unsigned __int64 DAT_145a601c0;
extern unsigned __int64 DAT_145a65ed8;

HUDRadiationMeter_140aa8850::~HUDRadiationMeter_140aa8850() // src: PC_PDB_2019 0x140aa8850
{
    this->ShowingWideSubtitle.__vftable = (void*)DAT_142d136b8;
    if (DAT_145a601c0 != 0) {
        FUN_140a06860((void*)(DAT_145a601c0 + 0x10), &this->ShowingWideSubtitle);
    }
    if (this->ShowingWideSubtitle.EventDataStruct.OptionalValue.hasValue) {
        this->ShowingWideSubtitle.EventDataStruct.OptionalValue.hasValue = false;
    }
    this->ShowingWideSubtitle.__vftable = (void*)DAT_142d136a0;
    this->RadsCount.__vftable = (void*)DAT_142d18d80;
    if (DAT_145a65ed8 != 0) {
        FUN_140aa9af0((void*)(DAT_145a65ed8 + 0x10), &this->RadsCount);
    }
    if (this->RadsCount.EventDataStruct.OptionalValue.hasValue) {
        this->RadsCount.EventDataStruct.OptionalValue.hasValue = false;
    }
    this->RadsCount.__vftable = (void*)DAT_142d18d68;
    char** ppString = &this->CurrentRadsText.pString;
    if (*ppString != nullptr) {
        *ppString = nullptr;
    }
    FUN_1420f16d0(&this->RadsIcon_mc);
    FUN_1420f16d0(&this->RADS_tf);
    FUN_1420f16d0(&this->RadsNumber_tf);
    FUN_140a04fa0(this);
}
}   // namespace f4m_140aa8850

// @f4 0x140aa8940
namespace f4m_140aa8940 {
extern const char DAT_142c4bb83[];  // the empty text

void FUN_140aa98d0(void* object, const char* text, uint32_t flags);  // sets the text

// src: reasoned name. A source with an optional text at +0x10.
struct TextSource940 {
    char unk00[0x10];
    const char* text;  // 10
};

// src: reasoned name (a constructor, written out). Sets the object up from the source's text (or the empty text)
// and returns it.
void* FUN_140aa8940(void* object, const TextSource940* source)
{
    const char* text = source->text;
    const char* used = DAT_142c4bb83;
    if (text) {
        used = text;
    }
    FUN_140aa98d0(object, used, 0);
    return object;
}
}   // namespace f4m_140aa8940

// @f4 0x140aa8970
namespace f4m_140aa8970 {
// src: PC_PDB_2019 0x140aa8970
// BSStringT<char,16,FixedLengthMemoryManagementPol>::operator==

struct FixedLengthMemoryManagementPol;

extern const char DAT_142c4bb83;

extern "C" __declspec(dllimport) int __cdecl _stricmp(const char* a, const char* b);

template <class T, int N, class P>
class BSStringT {
public:
    char inlineBuf[16];      // base FixedLengthMemoryManagementPol<char,16> storage, +0x00
    char* pString;           // +0x10
    unsigned short sLen;     // +0x18
    unsigned short sMaxLen;  // +0x1A


    bool operator==(BSStringT const& arString) const;
};

bool BSStringT<char, 16, FixedLengthMemoryManagementPol>::operator==(BSStringT const& arString) const {
    const char* rhs = arString.pString ? arString.pString : &DAT_142c4bb83;
    const char* lhs = pString ? pString : &DAT_142c4bb83;
    int result;
    if (rhs)
        result = _stricmp(lhs, rhs);
    else
        result = pString != 0;
    return result == 0;
}
}   // namespace f4m_140aa8970

// @f4 0x140aa89d0
namespace f4m_140aa89d0 {
struct NamedObject_140aa89d0
{
    char pad00[0x10];
    const char* name;       // 0x10

    int Compare(const char* other) const
    {
        const char* mine = name ? name : "";
        if (other)
            return _stricmp(mine, other);
        return name != 0;
    }

    bool FUN_140aa89d0(const NamedObject_140aa89d0* other) const;
};

bool NamedObject_140aa89d0::FUN_140aa89d0(const NamedObject_140aa89d0* other) const
{
    const char* theirs = other->name ? other->name : "";
    return Compare(theirs) != 0;
}
}   // namespace f4m_140aa89d0

// @f4 0x140aa8ab0
namespace f4m_140aa8ab0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

struct CurrentRadsDisplayMagnitude;

// src: RTTI (BSTEventSink<CurrentRadsDisplayMagnitude>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_140aa8ab0(unsigned int flags);
};

template <>
void* BSTEventSink<CurrentRadsDisplayMagnitude>::FUN_140aa8ab0(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140aa8ab0

// @f4 0x140aa8b00
namespace f4m_140aa8b00 {
struct MemoryManager;
struct RadDisplaySink;

struct RadDisplayDispatcher
{
    const void* vtable;
    void* cachedValue;
    struct List
    {
        void* entries;
    } sinks;
};

struct RadDisplaySink
{
    const void* vtable;
    float magnitude;
    bool hasValue;
};

extern const void* DAT_142d18d80;
extern const void* DAT_142d18d68;
extern RadDisplayDispatcher* DAT_145a65ed8;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_140aa9af0(RadDisplayDispatcher::List* listeners, RadDisplaySink* sink);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);

RadDisplaySink* FUN_140aa8b00(RadDisplaySink* sink, uint32_t flags)
{
    sink->vtable = &DAT_142d18d80;
    if (DAT_145a65ed8)
        FUN_140aa9af0(&DAT_145a65ed8->sinks, sink);
    if (sink->hasValue)
        sink->hasValue = false;
    sink->vtable = &DAT_142d18d68;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, sink, false);
    }
    return sink;
}
}   // namespace f4m_140aa8b00

// @f4 0x140aa8b90
namespace f4m_140aa8b90 {
extern void* DAT_145a65ed8;
extern const void* const DAT_142c4b900[];
void FUN_140aa85e0(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfCurrentRadsDisplayMagnitude; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfCurrentRadsDisplayMagnitude(void* object, uint32_t flags) {
    FUN_140aa85e0(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a65ed8 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140aa8b90

// @f4 0x140aa8c00
namespace f4m_140aa8c00 {
extern void* DAT_145a65ed0;
extern const void* const DAT_142c4b900[];
void FUN_140aa8680(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI BSTGlobalEventEventSourceBSTValueRequestEventCurrentRadsDisplayMagnitude; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTGlobalEventEventSourceBSTValueRequestEventCurrentRadsDisplayMagnitude(void* object, uint32_t flags) {
    FUN_140aa8680(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a65ed0 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140aa8c00

// @f4 0x140aa8c70
namespace f4m_140aa8c70 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140aa8850(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140aa8c70(void* apArg1, int apArg2)
{
    FUN_140aa8850(apArg1, apArg2);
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
}   // namespace f4m_140aa8c70

// @f4 0x140aa8cd0
namespace f4m_140aa8cd0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140aa8cd0(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140aa8cd0

// @f4 0x140aa8d30
namespace f4m_140aa8d30 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140aa8d30(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140aa8d30

// @f4 0x140aa8d90
namespace f4m_140aa8d90 {
struct BSTEventSinkCurrentRadsDisplayMagnitude;  // BSTEventSink<CurrentRadsDisplayMagnitude>

// BSTArray<BSTEventSink<CurrentRadsDisplayMagnitude>*, BSTArrayHeapAllocator>
struct BSTEventSinkCurrentRadsDisplayMagnitudePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkCurrentRadsDisplayMagnitudePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkCurrentRadsDisplayMagnitude*));
}
}   // namespace f4m_140aa8d90

// @f4 0x140aa8dd0
namespace f4m_140aa8dd0 {
struct BSTEventSinkBSTValueRequestEventCurrentRadsDisplayMagnitude;  // BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventCurrentRadsDisplayMagnitudePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventCurrentRadsDisplayMagnitudePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventCurrentRadsDisplayMagnitude*));
}
}   // namespace f4m_140aa8dd0

// @f4 0x140aa8e20
namespace f4m_140aa8e20 {
struct BSTEventSinkCurrentRadsDisplayMagnitude;  // BSTEventSink<CurrentRadsDisplayMagnitude>

// BSTArray<BSTEventSink<CurrentRadsDisplayMagnitude>*, BSTArrayHeapAllocator>
struct BSTEventSinkCurrentRadsDisplayMagnitudePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkCurrentRadsDisplayMagnitudePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140aa8e20

// @f4 0x140aa8e50
namespace f4m_140aa8e50 {
struct BSTEventSinkBSTValueRequestEventCurrentRadsDisplayMagnitude;  // BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventCurrentRadsDisplayMagnitudePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventCurrentRadsDisplayMagnitudePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140aa8e50

// @f4 0x140aa8fc0
namespace f4m_140aa8fc0 {
extern unsigned __int64 DAT_145a65ed8;

// The static instance pointer holds an event sink whose lifetime is managed
// through its polymorphic interface; slot 0 of its vtable is the scalar
// deleting destructor.
class SinkDtorVTable // src: reasoned (private stand-in for BSTEventSink<KillSDMEvent>, not in include/)
{
public:
	virtual ~SinkDtorVTable();
};

// BSTSingletonSDM<BSTGlobalEvent::EventSource<CurrentRadsDisplayMagnitude>,
//                 BSTSingletonSDMOpStaticBuffer>::KillSDM // src: PDB 1.10.155
void FUN_140aa8fc0()
{
	if (DAT_145a65ed8) {
		SinkDtorVTable* instance = (SinkDtorVTable*)DAT_145a65ed8;
		instance->~SinkDtorVTable();
		DAT_145a65ed8 = 0;
	}
}
}   // namespace f4m_140aa8fc0

// @f4 0x140aa8ff0
namespace f4m_140aa8ff0 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventCurrentRadsDisplayMagnitude {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventCurrentRadsDisplayMagnitude();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventCurrentRadsDisplayMagnitude* g_145a65ed0;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventCurrentRadsDisplayMagnitudeSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventCurrentRadsDisplayMagnitudeSDM::KillSDM()
{
    if (g_145a65ed0) {
        g_145a65ed0->~BSTGlobalEvent_EventSourceBSTValueRequestEventCurrentRadsDisplayMagnitude();
        g_145a65ed0 = nullptr;
    }
}
}   // namespace f4m_140aa8ff0
