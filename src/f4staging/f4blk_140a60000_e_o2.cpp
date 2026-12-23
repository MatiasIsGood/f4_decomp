// src/f4staging/f4blk_140a60000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"

// @f4 0x140a6e030
namespace f4m_140a6e030 {
// _lambda_8228188a208cfa56238c454f2b1538a0_: computes the value (its type has no name in C++).
struct Calculation8228188a208cfa56238c454f2b1538a0 {
    void* owner;  // the captured object

    // _lambda_8228188a208cfa56238c454f2b1538a0_::operator()  // src: modding community (Buffout 4 PDB)
    bool FUN_140a678a0();
};

// BSTCachedCalculation<_lambda_8228188a208cfa56238c454f2b1538a0_>: a value computed on first use.
struct CachedCalculation8228188a208cfa56238c454f2b1538a0 {
    bool value;
    bool cached;
    Calculation8228188a208cfa56238c454f2b1538a0 calculation;

    // BSTCachedCalculation::operator()  // src: modding community (Buffout 4 PDB)
    bool& FUN_140a6e030();
};

// Computes the value the first time and returns it.
bool& CachedCalculation8228188a208cfa56238c454f2b1538a0::FUN_140a6e030()
{
    if (!cached) {
        value = calculation.FUN_140a678a0();
        if (!cached) {
            cached = true;
        }
    }
    return value;
}
}   // namespace f4m_140a6e030

// @f4 0x140a6e0b0
namespace f4m_140a6e0b0 {
// _lambda_a798ac73dd199e8f73b89c7c69881aa7_: computes the value (its type has no name in C++).
struct Calculationa798ac73dd199e8f73b89c7c69881aa7 {
    void* owner;  // the captured object

    // _lambda_a798ac73dd199e8f73b89c7c69881aa7_::operator()  // src: modding community (Buffout 4 PDB)
    bool FUN_140a67320();
};

// BSTCachedCalculation<_lambda_a798ac73dd199e8f73b89c7c69881aa7_>: a value computed on first use.
struct CachedCalculationa798ac73dd199e8f73b89c7c69881aa7 {
    bool value;
    bool cached;
    Calculationa798ac73dd199e8f73b89c7c69881aa7 calculation;

    // BSTCachedCalculation::operator()  // src: modding community (Buffout 4 PDB)
    bool& FUN_140a6e0b0();
};

// Computes the value the first time and returns it.
bool& CachedCalculationa798ac73dd199e8f73b89c7c69881aa7::FUN_140a6e0b0()
{
    if (!cached) {
        value = calculation.FUN_140a67320();
        if (!cached) {
            cached = true;
        }
    }
    return value;
}
}   // namespace f4m_140a6e0b0

// @f4 0x140a6e0f0
namespace f4m_140a6e0f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    void* m10; // +0x10
};

void FUN_141b41d70(void*, void*);
void FUN_141b41e40(Object*, void*);
void FUN_141b41e60(void*);
void FUN_141b41fc0(Object*, void*);

Object* FUN_140a6e0f0(Object* apArg1)
{
    __int64 tmp;
    if (apArg1->m8 == 0)
    {
        FUN_141b41d70(&tmp, apArg1->m10);
        if (apArg1->m8 != 0)
        {
            FUN_141b41fc0(apArg1, &tmp);
            FUN_141b41e60(&tmp);
            return apArg1;
        }
        FUN_141b41e40(apArg1, &tmp);
        apArg1->m8 = 1;
        FUN_141b41e60(&tmp);
    }
    return apArg1;
}
}   // namespace f4m_140a6e0f0

// @f4 0x140a6e1b0
namespace f4m_140a6e1b0 {
// _lambda_e1192457b1dfb72cbbede24aeed85ccc_: computes the value (its type has no name in C++).
struct Calculatione1192457b1dfb72cbbede24aeed85ccc {
    void* owner;  // the captured object

    // _lambda_e1192457b1dfb72cbbede24aeed85ccc_::operator()  // src: modding community (Buffout 4 PDB)
    bool FUN_140a676c0();
};

// BSTCachedCalculation<_lambda_e1192457b1dfb72cbbede24aeed85ccc_>: a value computed on first use.
struct CachedCalculatione1192457b1dfb72cbbede24aeed85ccc {
    bool value;
    bool cached;
    Calculatione1192457b1dfb72cbbede24aeed85ccc calculation;

    // BSTCachedCalculation::operator()  // src: modding community (Buffout 4 PDB)
    bool& FUN_140a6e1b0();
};

// Computes the value the first time and returns it.
bool& CachedCalculatione1192457b1dfb72cbbede24aeed85ccc::FUN_140a6e1b0()
{
    if (!cached) {
        value = calculation.FUN_140a676c0();
        if (!cached) {
            cached = true;
        }
    }
    return value;
}
}   // namespace f4m_140a6e1b0

// @f4 0x140a6e1f0
namespace f4m_140a6e1f0 {
// _lambda_f313a7d94a8e69c7603a027283ca3c4a_: computes the value (its type has no name in C++).
struct Calculationf313a7d94a8e69c7603a027283ca3c4a {
    void* owner;  // the captured object

    // _lambda_f313a7d94a8e69c7603a027283ca3c4a_::operator()  // src: modding community (Buffout 4 PDB)
    bool FUN_140a67130();
};

// BSTCachedCalculation<_lambda_f313a7d94a8e69c7603a027283ca3c4a_>: a value computed on first use.
struct CachedCalculationf313a7d94a8e69c7603a027283ca3c4a {
    bool value;
    bool cached;
    Calculationf313a7d94a8e69c7603a027283ca3c4a calculation;

    // BSTCachedCalculation::operator()  // src: modding community (Buffout 4 PDB)
    bool& FUN_140a6e1f0();
};

// Computes the value the first time and returns it.
bool& CachedCalculationf313a7d94a8e69c7603a027283ca3c4a::FUN_140a6e1f0()
{
    if (!cached) {
        value = calculation.FUN_140a67130();
        if (!cached) {
            cached = true;
        }
    }
    return value;
}
}   // namespace f4m_140a6e1f0

// @f4 0x140a6e230
namespace f4m_140a6e230 {
// _lambda_f9bdea5afe0439879a1da2862c6abb1f_: computes the value (its type has no name in C++).
struct Calculationf9bdea5afe0439879a1da2862c6abb1f {
    void* owner;  // the captured object

    // _lambda_f9bdea5afe0439879a1da2862c6abb1f_::operator()  // src: modding community (Buffout 4 PDB)
    bool FUN_140a675f0();
};

// BSTCachedCalculation<_lambda_f9bdea5afe0439879a1da2862c6abb1f_>: a value computed on first use.
struct CachedCalculationf9bdea5afe0439879a1da2862c6abb1f {
    bool value;
    bool cached;
    Calculationf9bdea5afe0439879a1da2862c6abb1f calculation;

    // BSTCachedCalculation::operator()  // src: modding community (Buffout 4 PDB)
    bool& FUN_140a6e230();
};

// Computes the value the first time and returns it.
bool& CachedCalculationf9bdea5afe0439879a1da2862c6abb1f::FUN_140a6e230()
{
    if (!cached) {
        value = calculation.FUN_140a675f0();
        if (!cached) {
            cached = true;
        }
    }
    return value;
}
}   // namespace f4m_140a6e230

// @f4 0x140a6e280
namespace f4m_140a6e280 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

struct HUDNotificationEvent;

// src: RTTI (BSTEventSink<HUDNotificationEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_140a6e280(unsigned int flags);
};

template <>
void* BSTEventSink<HUDNotificationEvent>::FUN_140a6e280(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140a6e280

// @f4 0x140a6e2d0
namespace f4m_140a6e2d0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d177a8[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140a6e2d0(void** self, uint32_t flags) {
    *self = DAT_142d177a8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140a6e2d0

// @f4 0x140a6e320
namespace f4m_140a6e320 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d17718[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140a6e320(void** self, uint32_t flags) {
    *self = DAT_142d17718;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140a6e320

// @f4 0x140a6e370
namespace f4m_140a6e370 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d176b8[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140a6e370(void** self, uint32_t flags) {
    *self = DAT_142d176b8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140a6e370

// @f4 0x140a6e3c0
namespace f4m_140a6e3c0 {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const DAT_142d176e8[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
// Initialise the heap singleton.
void FUN_141b0f450(void* heap, int* state);
// Free a block: heap, block, aligned.
void FUN_141b0f2e0(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink140a6e3c0 {
    const void* const* vftable;

    EventSink140a6e3c0* FUN_140a6e3c0(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink140a6e3c0* EventSink140a6e3c0::FUN_140a6e3c0(uint32_t flags)
{
    vftable = DAT_142d176e8;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140a6e3c0

// @f4 0x140a6e410
namespace f4m_140a6e410 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d17688[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140a6e410(void** self, uint32_t flags) {
    *self = DAT_142d17688;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140a6e410

// @f4 0x140a6e460
namespace f4m_140a6e460 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d17748[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140a6e460(void** self, uint32_t flags) {
    *self = DAT_142d17748;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140a6e460

// @f4 0x140a6e4b0
namespace f4m_140a6e4b0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class CanDisplayNextHUDObjective;

// src: RTTI (BSTEventSink<CanDisplayNextHUDObjective>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_140a6e4b0(unsigned int flags);
};

template <>
void* BSTEventSink<CanDisplayNextHUDObjective>::FUN_140a6e4b0(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140a6e4b0

// @f4 0x140a6e500
namespace f4m_140a6e500 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class HUDExperienceUpdateEvent;

// src: RTTI (BSTEventSink<HUDExperienceUpdateEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_140a6e500(unsigned int flags);
};

template <>
void* BSTEventSink<HUDExperienceUpdateEvent>::FUN_140a6e500(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140a6e500

// @f4 0x140a6e550
namespace f4m_140a6e550 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

template <class Event> class BSTEventSource;

// src: RTTI (BSTEventSink<Event>): receives events of one type.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: reasoned name. The singleton that sends a value event (its event source is at +0x10).
template <class Event>
class BSTValueEventSourceSingleton {
public:
    char unk00[0x10];
    char eventSource[8];  // 10
};

// src: RTTI (BSTValueEventSink<Event>, a BSTEventSink<Event>): a sink that keeps the latest value it was sent and
// takes itself off the value source when destroyed (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSink : public BSTEventSink<Event> {
public:
    ~BSTValueEventSink();
    uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source);

    Event value;    // 08
    bool hasValue;  // 09
};

// src: RTTI (CanDisplayNextHUDObjective): the event; its value is one byte.
class CanDisplayNextHUDObjective {
public:
    uint8_t value;
};

extern BSTValueEventSourceSingleton<CanDisplayNextHUDObjective>* DAT_145a64c18;  // the event's value source

void FUN_140a75ec0(void* eventSource, void* sink) throw();  // removes the sink from the event source

// Takes the sink off the value source and forgets the value it holds.
template <>
inline BSTValueEventSink<CanDisplayNextHUDObjective>::~BSTValueEventSink()
{
    if (DAT_145a64c18) {
        FUN_140a75ec0(DAT_145a64c18->eventSource, this);
    }
    if (hasValue) {
        hasValue = false;
    }
}

// src: RTTI (slot 0 of BSTValueEventSink<CanDisplayNextHUDObjective>'s vtable: its scalar deleting destructor, written out).
// Destroys the sink and returns its memory to the engine heap when bit 0 of flags is set.
BSTValueEventSink<CanDisplayNextHUDObjective>* FUN_140a6e550(BSTValueEventSink<CanDisplayNextHUDObjective>* sink, uint32_t flags)
{
    sink->BSTValueEventSink<CanDisplayNextHUDObjective>::~BSTValueEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(sink, false);
    }
    return sink;
}
}   // namespace f4m_140a6e550

// @f4 0x140a6e5e0
namespace f4m_140a6e5e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140a6d480(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140a6e5e0(void* apArg1, int apArg2)
{
    FUN_140a6d480(apArg1, apArg2);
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
}   // namespace f4m_140a6e5e0

// @f4 0x140a6e640
namespace f4m_140a6e640 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140a6d510(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140a6e640(void* apArg1, int apArg2)
{
    FUN_140a6d510(apArg1, apArg2);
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
}   // namespace f4m_140a6e640

// @f4 0x140a6e8b0
namespace f4m_140a6e8b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140a6d6a0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140a6e8b0(void* apArg1, int apArg2)
{
    FUN_140a6d6a0(apArg1, apArg2);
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
}   // namespace f4m_140a6e8b0

// @f4 0x140a6e910
namespace f4m_140a6e910 {
extern void* DAT_145a64bf0;
extern const void* const DAT_142c4b900[];
void FUN_140a6c8a0(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfHUDNotificationEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfHUDNotificationEvent(void* object, uint32_t flags) {
    FUN_140a6c8a0(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a64bf0 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a6e910

// @f4 0x140a6e980
namespace f4m_140a6e980 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void FUN_141b0f2e0(void* heap, void* block, bool aligned);

// The event source's singleton pointer.
extern void* DAT_145a64c20;

struct EventSource140a6e980 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10 (BSTEventSource)

    EventSource140a6e980* FUN_140a6e980(uint32_t flags);
};
// BSTEventSource destructor.
void FUN_140a6c940(void* source);

// src: RTTI - BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >, virtual function
// slot 0: scalar deleting destructor; clears the singleton.
EventSource140a6e980* EventSource140a6e980::FUN_140a6e980(uint32_t flags)
{
    FUN_140a6c940(source);
    vftable = DAT_142c4b900;
    DAT_145a64c20 = NULL;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140a6e980

// @f4 0x140a6e9f0
namespace f4m_140a6e9f0 {
extern void* DAT_145a64c08;
extern const void* const DAT_142c4b900[];
void FUN_140a6c9e0(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI BSTGlobalEventEventSourceBSTValueRequestEventHUDNotificationDisplayEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTGlobalEventEventSourceBSTValueRequestEventHUDNotificationDisplayEvent(void* object, uint32_t flags) {
    FUN_140a6c9e0(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a64c08 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a6e9f0

// @f4 0x140a6ea60
namespace f4m_140a6ea60 {
extern void* DAT_145a64c00;
extern const void* const DAT_142c4b900[];
void FUN_140a6ca80(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI BSTGlobalEventEventSourceBSTValueRequestEventHUDObjectiveDisplayEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTGlobalEventEventSourceBSTValueRequestEventHUDObjectiveDisplayEvent(void* object, uint32_t flags) {
    FUN_140a6ca80(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a64c00 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a6ea60

// @f4 0x140a6ead0
namespace f4m_140a6ead0 {
extern void* DAT_145a64bf8;
extern const void* const DAT_142c4b900[];
void FUN_140a6cb20(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI BSTGlobalEventEventSourceBSTValueRequestEventHUDTutorialTextEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTGlobalEventEventSourceBSTValueRequestEventHUDTutorialTextEvent(void* object, uint32_t flags) {
    FUN_140a6cb20(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a64bf8 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a6ead0

// @f4 0x140a6eb40
namespace f4m_140a6eb40 {
extern void* DAT_145a64c10;
extern const void* const DAT_142c4b900[];
void FUN_140a6cbc0(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI BSTGlobalEventEventSourceBSTValueRequestEventShowingExperienceEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTGlobalEventEventSourceBSTValueRequestEventShowingExperienceEvent(void* object, uint32_t flags) {
    FUN_140a6cbc0(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a64c10 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a6eb40

// @f4 0x140a6ebb0
namespace f4m_140a6ebb0 {
extern void* DAT_145a64c18;
extern const void* const DAT_142c4b900[];
void FUN_140a6cc60(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfCanDisplayNextHUDObjective; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfCanDisplayNextHUDObjective(void* object, uint32_t flags) {
    FUN_140a6cc60(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a64c18 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a6ebb0

// @f4 0x140a6ec20
namespace f4m_140a6ec20 {
extern void* DAT_145a64be8;
extern const void* const DAT_142c4b900[];
void FUN_140a6cd00(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfHUDExperienceUpdateEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfHUDExperienceUpdateEvent(void* object, uint32_t flags) {
    FUN_140a6cd00(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a64be8 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a6ec20

// @f4 0x140a6ec90
namespace f4m_140a6ec90 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void FUN_141b0f2e0(void* heap, void* block, bool aligned);

// The event source's singleton pointer.
extern void* DAT_145a64c38;

struct EventSource140a6ec90 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10 (BSTEventSource)

    EventSource140a6ec90* FUN_140a6ec90(uint32_t flags);
};
// BSTEventSource destructor.
void FUN_140a6cda0(void* source);

// src: RTTI - BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >, virtual function
// slot 0: scalar deleting destructor; clears the singleton.
EventSource140a6ec90* EventSource140a6ec90::FUN_140a6ec90(uint32_t flags)
{
    FUN_140a6cda0(source);
    vftable = DAT_142c4b900;
    DAT_145a64c38 = NULL;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140a6ec90

// @f4 0x140a6ed00
namespace f4m_140a6ed00 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void FUN_141b0f2e0(void* heap, void* block, bool aligned);

// The event source's singleton pointer.
extern void* DAT_145a64c30;

struct EventSource140a6ed00 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10 (BSTEventSource)

    EventSource140a6ed00* FUN_140a6ed00(uint32_t flags);
};
// BSTEventSource destructor.
void FUN_140a6ce40(void* source);

// src: RTTI - BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >, virtual function
// slot 0: scalar deleting destructor; clears the singleton.
EventSource140a6ed00* EventSource140a6ed00::FUN_140a6ed00(uint32_t flags)
{
    FUN_140a6ce40(source);
    vftable = DAT_142c4b900;
    DAT_145a64c30 = NULL;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140a6ed00

// @f4 0x140a6ed70
namespace f4m_140a6ed70 {
extern void* DAT_145a64c28;
extern const void* const DAT_142c4b900[];
void FUN_140a6cee0(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfHUDTutorialTextEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfHUDTutorialTextEvent(void* object, uint32_t flags) {
    FUN_140a6cee0(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a64c28 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a6ed70

// @f4 0x140a6ede0
namespace f4m_140a6ede0 {
extern void* DAT_145a64c40;
extern const void* const DAT_142c4b900[];
void FUN_140a6cf80(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfShowingExperienceEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfShowingExperienceEvent(void* object, uint32_t flags) {
    FUN_140a6cf80(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a64c40 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a6ede0

// @f4 0x140a6ee50
namespace f4m_140a6ee50 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b427e0(void* ptr);
void FUN_141b427e0(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140a6ee50(uint8_t* self, uint32_t flags) {
    FUN_141b427e0(self + 8);
    FUN_141b427e0(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140a6ee50

// @f4 0x140a6eec0
namespace f4m_140a6eec0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140a64ff0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140a6eec0(void* apArg1, int apArg2)
{
    FUN_140a64ff0(apArg1, apArg2);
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
}   // namespace f4m_140a6eec0

// @f4 0x140a6ef20
namespace f4m_140a6ef20 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140a6da70(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140a6ef20(void* apArg1, int apArg2)
{
    FUN_140a6da70(apArg1, apArg2);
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
}   // namespace f4m_140a6ef20

// @f4 0x140a6ef80
namespace f4m_140a6ef80 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b427e0(void*, int);

void* FUN_140a6ef80(void* apArg1, int apArg2)
{
    FUN_141b427e0(apArg1, apArg2);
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
}   // namespace f4m_140a6ef80

// @f4 0x140a6efe0
namespace f4m_140a6efe0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140a6efe0(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140a6efe0
