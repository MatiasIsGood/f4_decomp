// src/f4staging/f4blk_140ac0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x140ac9010
namespace f4m_140ac9010 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* FUN_140ac9010();
};

uint8_t FUN_140abb470(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::FUN_140ac9010()
{
    if (!ready) {
        value = FUN_140abb470(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140ac9010

// @f4 0x140ac9050
namespace f4m_140ac9050 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* FUN_140ac9050();
};

uint8_t FUN_140ab9470(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::FUN_140ac9050()
{
    if (!ready) {
        value = FUN_140ab9470(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140ac9050

// @f4 0x140ac9090
namespace f4m_140ac9090 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* FUN_140ac9090();
};

uint8_t FUN_140abb5d0(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::FUN_140ac9090()
{
    if (!ready) {
        value = FUN_140abb5d0(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140ac9090

// @f4 0x140ac90d0
namespace f4m_140ac90d0 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* FUN_140ac90d0();
};

uint8_t FUN_140abba20(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::FUN_140ac90d0()
{
    if (!ready) {
        value = FUN_140abba20(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140ac90d0

// @f4 0x140ac9140
namespace f4m_140ac9140 {
class LazyGlobalSource;

extern LazyGlobalSource* DAT_145aa4388;  // the object the value comes from

uint8_t FUN_140024370(LazyGlobalSource* source);  // computes the value

// src: reasoned name. A value computed once from the global source, and whether it has been.
struct LazyGlobalValue_u8_1 {
    uint8_t value;  // 00
    bool present;  // 1
};

// Stores the value, constructing it when the cache was empty (an optional-style assignment).
inline void AssignCached(LazyGlobalValue_u8_1* cache, uint8_t const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Computes the value the first time and returns the
// cache.
LazyGlobalValue_u8_1* FUN_140ac9140(LazyGlobalValue_u8_1* cache)
{
    if (!cache->present) {
        AssignCached(cache, FUN_140024370(DAT_145aa4388));
    }
    return cache;
}
}   // namespace f4m_140ac9140

// @f4 0x140ac9180
namespace f4m_140ac9180 {
class LazySource;
class LazyGlobalOwner;
extern LazyGlobalOwner* DAT_1458d0780;  // the object asked

bool FUN_141b20d70(LazyGlobalOwner* owner, uint32_t which);  // the test

// src: reasoned name. A value computed on first use, and whether it has been.
struct LazyFlag_1_b {
    bool value;  // 00
    bool present;  // 1
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(LazyFlag_1_b* cache, bool value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Computes the value the first time and returns the
// cache.
LazyFlag_1_b* FUN_140ac9180(LazyFlag_1_b* cache)
{
    if (!cache->present) {
        AssignCached(cache, FUN_141b20d70(DAT_1458d0780, 2));
    }
    return cache;
}
}   // namespace f4m_140ac9180

// @f4 0x140ac91c0
namespace f4m_140ac91c0 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* FUN_140ac91c0();
};

uint8_t FUN_140aba770(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::FUN_140ac91c0()
{
    if (!ready) {
        value = FUN_140aba770(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140ac91c0

// @f4 0x140ac9210
namespace f4m_140ac9210 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_140151790 {
    void* head;
};

extern "C" Cls_140151790* FUN_140ac9210(Cls_140151790* self, uint32_t flags)
{
    void* node = self->head;
    if (node != nullptr) {
        if (DAT_1438cce00 != 2U) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, node, false);
        self->head = nullptr;
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2U) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_140ac9210

// @f4 0x140ac92b0
namespace f4m_140ac92b0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

struct AutoLoadDoorRolloverEvent;

// src: RTTI (BSTEventSink<AutoLoadDoorRolloverEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_140ac92b0(unsigned int flags);
};

template <>
void* BSTEventSink<AutoLoadDoorRolloverEvent>::FUN_140ac92b0(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140ac92b0

// @f4 0x140ac9300
namespace f4m_140ac9300 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

struct HUDReinitializedEvent;

// src: RTTI (BSTEventSink<HUDReinitializedEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_140ac9300(unsigned int flags);
};

template <>
void* BSTEventSink<HUDReinitializedEvent>::FUN_140ac9300(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140ac9300

// @f4 0x140ac9350
namespace f4m_140ac9350 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

struct PickRefStateChangedEvent;

// src: RTTI (BSTEventSink<PickRefStateChangedEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_140ac9350(unsigned int flags);
};

template <>
void* BSTEventSink<PickRefStateChangedEvent>::FUN_140ac9350(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140ac9350

// @f4 0x140ac93a0
namespace f4m_140ac93a0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

struct TESCommandModeEnterEvent;

// src: RTTI (BSTEventSink<TESCommandModeEnterEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_140ac93a0(unsigned int flags);
};

template <>
void* BSTEventSink<TESCommandModeEnterEvent>::FUN_140ac93a0(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140ac93a0

// @f4 0x140ac93f0
namespace f4m_140ac93f0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

struct TESCommandModeExitEvent;

// src: RTTI (BSTEventSink<TESCommandModeExitEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_140ac93f0(unsigned int flags);
};

template <>
void* BSTEventSink<TESCommandModeExitEvent>::FUN_140ac93f0(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140ac93f0

// @f4 0x140ac9440
namespace f4m_140ac9440 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d197a0[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140ac9440(void** self, uint32_t flags) {
    *self = DAT_142d197a0;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140ac9440

// @f4 0x140ac9490
namespace f4m_140ac9490 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d19830[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140ac9490(void** self, uint32_t flags) {
    *self = DAT_142d19830;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140ac9490

// @f4 0x140ac94e0
namespace f4m_140ac94e0 {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const DAT_142d197d0[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
// Initialise the heap singleton.
void FUN_141b0f450(void* heap, int* state);
// Free a block: heap, block, aligned.
void FUN_141b0f2e0(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink140ac94e0 {
    const void* const* vftable;

    EventSink140ac94e0* FUN_140ac94e0(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink140ac94e0* EventSink140ac94e0::FUN_140ac94e0(uint32_t flags)
{
    vftable = DAT_142d197d0;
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
}   // namespace f4m_140ac94e0

// @f4 0x140ac9530
namespace f4m_140ac9530 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d19860[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140ac9530(void** self, uint32_t flags) {
    *self = DAT_142d19860;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140ac9530

// @f4 0x140ac9580
namespace f4m_140ac9580 {
extern const unsigned char DAT_142d19800[];
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

void FUN_141b0f2e0(unsigned char* cbuffer, void* block, bool aligned);  // MemoryManager::Deallocate  // src: PDB 1.10.155
void FUN_141b0f450(unsigned char* cbuffer, unsigned* fence);            // MemoryManager::UpdateInitState  // src: PDB 1.10.155

// BSTEventSink<BSTValueRequestEvent<PlayerCrosshairModeEvent>>  // src: PDB 1.10.155
struct BSTEventSinkPlayerCrosshairMode
{
    const unsigned char* vftable;  // +0x00
};

// `scalar deleting destructor'  // src: PDB 1.10.155
BSTEventSinkPlayerCrosshairMode* FUN_140ac9580(BSTEventSinkPlayerCrosshairMode* self, int flags)
{
    self->vftable = DAT_142d19800;
    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_140ac9580

// @f4 0x140ac95d0
namespace f4m_140ac95d0 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

class CompanionMenuEnabled;

// Receiver of events of one type.
template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
};

// Sink for companion-menu-enabled events, seen through its deleting destructor.
class CompanionMenuEnabledSink : public BSTEventSink<CompanionMenuEnabled>
{
public:
    CompanionMenuEnabledSink* FUN_140ac95d0(uint32_t flags);
};

// Deleting destructor: runs the sink destructor and frees the object when asked to.
CompanionMenuEnabledSink* CompanionMenuEnabledSink::FUN_140ac95d0(uint32_t flags)
{
    this->BSTEventSink<CompanionMenuEnabled>::~BSTEventSink();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_140ac95d0

// @f4 0x140ac9620
namespace f4m_140ac9620 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class InventoryUpdateEvent;

// src: RTTI (BSTEventSink<InventoryUpdateEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_140ac9620(unsigned int flags);
};

template <>
void* BSTEventSink<InventoryUpdateEvent>::FUN_140ac9620(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140ac9620

// @f4 0x140ac9670
namespace f4m_140ac9670 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class PlayerCommandTypeEvent;

// src: RTTI (BSTEventSink<PlayerCommandTypeEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_140ac9670(unsigned int flags);
};

template <>
void* BSTEventSink<PlayerCommandTypeEvent>::FUN_140ac9670(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140ac9670

// @f4 0x140ac96c0
namespace f4m_140ac96c0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class QuickContainerStateRequiresUpdate;

// src: RTTI (BSTEventSink<QuickContainerStateRequiresUpdate>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_140ac96c0(unsigned int flags);
};

template <>
void* BSTEventSink<QuickContainerStateRequiresUpdate>::FUN_140ac96c0(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140ac96c0

// @f4 0x140ac9710
namespace f4m_140ac9710 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class RolloverSuppressedEvent;

// src: RTTI (BSTEventSink<RolloverSuppressedEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_140ac9710(unsigned int flags);
};

template <>
void* BSTEventSink<RolloverSuppressedEvent>::FUN_140ac9710(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140ac9710

// @f4 0x140ac9760
namespace f4m_140ac9760 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, Object*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b427e0(Object*, int);

Object* FUN_140ac9760(Object* apArg1, int apArg2)
{
    if (apArg1->m8 != 0)
    {
        FUN_141b427e0(apArg1, apArg2);
        apArg1->m8 = 0;
    }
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
}   // namespace f4m_140ac9760

// @f4 0x140ac97c0
namespace f4m_140ac97c0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    unsigned char m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

extern Object2* DAT_1458e3c58;
extern int DAT_1438cce00;
extern unsigned char DAT_142d19680[];
extern unsigned char DAT_142d19698[];
extern unsigned char DAT_1438cc980[];
void* FUN_140ad3790(void*, void*);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b427e0(void*);

void* FUN_140ac97c0(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142d19698;
    if (DAT_1458e3c58 != 0)
    {
        FUN_140ad3790(&DAT_1458e3c58->m10, apArg1);
    }
    if (apArg1->m18 != 0)
    {
        FUN_141b427e0(&apArg1->m10);
        apArg1->m18 = 0;
    }
    apArg1->m0 = DAT_142d19680;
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
}   // namespace f4m_140ac97c0

// @f4 0x140ac9850
namespace f4m_140ac9850 {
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

// src: RTTI (HUDReinitializedEvent): the event; its value is one byte.
struct HUDReinitializedEvent {
    uint8_t value;
};

extern BSTValueEventSourceSingleton<HUDReinitializedEvent>* DAT_145a66358;  // the event's value source

void FUN_140ad3930(void* eventSource, void* sink) throw();  // removes the sink from the event source

// Takes the sink off the value source and forgets the value it holds.
template <>
inline BSTValueEventSink<HUDReinitializedEvent>::~BSTValueEventSink()
{
    if (DAT_145a66358) {
        FUN_140ad3930(DAT_145a66358->eventSource, this);
    }
    if (hasValue) {
        hasValue = false;
    }
}

// src: RTTI (slot 0 of BSTValueEventSink<HUDReinitializedEvent>'s vtable: its scalar deleting destructor, written out).
// Destroys the sink and returns its memory to the engine heap when bit 0 of flags is set.
BSTValueEventSink<HUDReinitializedEvent>* FUN_140ac9850(BSTValueEventSink<HUDReinitializedEvent>* sink, uint32_t flags)
{
    sink->BSTValueEventSink<HUDReinitializedEvent>::~BSTValueEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(sink, false);
    }
    return sink;
}
}   // namespace f4m_140ac9850

// @f4 0x140ac98e0
namespace f4m_140ac98e0 {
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

// src: RTTI (PickRefStateChangedEvent): the event; its value is one byte.
struct PickRefStateChangedEvent {
    uint8_t value;
};

extern BSTValueEventSourceSingleton<PickRefStateChangedEvent>* DAT_1458d42c0;  // the event's value source

void FUN_140ad3ad0(void* eventSource, void* sink) throw();  // removes the sink from the event source

// Takes the sink off the value source and forgets the value it holds.
template <>
inline BSTValueEventSink<PickRefStateChangedEvent>::~BSTValueEventSink()
{
    if (DAT_1458d42c0) {
        FUN_140ad3ad0(DAT_1458d42c0->eventSource, this);
    }
    if (hasValue) {
        hasValue = false;
    }
}

// src: RTTI (slot 0 of BSTValueEventSink<PickRefStateChangedEvent>'s vtable: its scalar deleting destructor, written out).
// Destroys the sink and returns its memory to the engine heap when bit 0 of flags is set.
BSTValueEventSink<PickRefStateChangedEvent>* FUN_140ac98e0(BSTValueEventSink<PickRefStateChangedEvent>* sink, uint32_t flags)
{
    sink->BSTValueEventSink<PickRefStateChangedEvent>::~BSTValueEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(sink, false);
    }
    return sink;
}
}   // namespace f4m_140ac98e0

// @f4 0x140ac9970
namespace f4m_140ac9970 {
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

// src: RTTI (CompanionMenuEnabled): the event; its value is one byte.
class CompanionMenuEnabled {
public:
    uint8_t value;
};

extern BSTValueEventSourceSingleton<CompanionMenuEnabled>* DAT_145a60070;  // the event's value source

void FUN_140ad4490(void* eventSource, void* sink) throw();  // removes the sink from the event source

// Takes the sink off the value source and forgets the value it holds.
template <>
inline BSTValueEventSink<CompanionMenuEnabled>::~BSTValueEventSink()
{
    if (DAT_145a60070) {
        FUN_140ad4490(DAT_145a60070->eventSource, this);
    }
    if (hasValue) {
        hasValue = false;
    }
}

// src: RTTI (slot 0 of BSTValueEventSink<CompanionMenuEnabled>'s vtable: its scalar deleting destructor, written out).
// Destroys the sink and returns its memory to the engine heap when bit 0 of flags is set.
BSTValueEventSink<CompanionMenuEnabled>* FUN_140ac9970(BSTValueEventSink<CompanionMenuEnabled>* sink, uint32_t flags)
{
    sink->BSTValueEventSink<CompanionMenuEnabled>::~BSTValueEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(sink, false);
    }
    return sink;
}
}   // namespace f4m_140ac9970

// @f4 0x140ac9a00
namespace f4m_140ac9a00 {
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

// src: RTTI (InventoryUpdateEvent): the event; its value is four bytes.
class InventoryUpdateEvent {
public:
    uint32_t value;
};

extern BSTValueEventSourceSingleton<InventoryUpdateEvent>* DAT_145a66380;  // the event's value source

void FUN_140ad4630(void* eventSource, void* sink) throw();  // removes the sink from the event source

// Takes the sink off the value source and forgets the value it holds.
template <>
inline BSTValueEventSink<InventoryUpdateEvent>::~BSTValueEventSink()
{
    if (DAT_145a66380) {
        FUN_140ad4630(DAT_145a66380->eventSource, this);
    }
    if (hasValue) {
        hasValue = false;
    }
}

// src: RTTI (slot 0 of BSTValueEventSink<InventoryUpdateEvent>'s vtable: its scalar deleting destructor, written out).
// Destroys the sink and returns its memory to the engine heap when bit 0 of flags is set.
BSTValueEventSink<InventoryUpdateEvent>* FUN_140ac9a00(BSTValueEventSink<InventoryUpdateEvent>* sink, uint32_t flags)
{
    sink->BSTValueEventSink<InventoryUpdateEvent>::~BSTValueEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(sink, false);
    }
    return sink;
}
}   // namespace f4m_140ac9a00

// @f4 0x140ac9a90
namespace f4m_140ac9a90 {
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

// src: RTTI (PlayerCommandTypeEvent): the event; its value is four bytes.
class PlayerCommandTypeEvent {
public:
    uint32_t value;
};

extern BSTValueEventSourceSingleton<PlayerCommandTypeEvent>* DAT_145a66370;  // the event's value source

void FUN_140ad47d0(void* eventSource, void* sink) throw();  // removes the sink from the event source

// Takes the sink off the value source and forgets the value it holds.
template <>
inline BSTValueEventSink<PlayerCommandTypeEvent>::~BSTValueEventSink()
{
    if (DAT_145a66370) {
        FUN_140ad47d0(DAT_145a66370->eventSource, this);
    }
    if (hasValue) {
        hasValue = false;
    }
}

// src: RTTI (slot 0 of BSTValueEventSink<PlayerCommandTypeEvent>'s vtable: its scalar deleting destructor, written out).
// Destroys the sink and returns its memory to the engine heap when bit 0 of flags is set.
BSTValueEventSink<PlayerCommandTypeEvent>* FUN_140ac9a90(BSTValueEventSink<PlayerCommandTypeEvent>* sink, uint32_t flags)
{
    sink->BSTValueEventSink<PlayerCommandTypeEvent>::~BSTValueEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(sink, false);
    }
    return sink;
}
}   // namespace f4m_140ac9a90

// @f4 0x140ac9b20
namespace f4m_140ac9b20 {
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

// src: RTTI (QuickContainerStateRequiresUpdate): the event; its value is one byte.
class QuickContainerStateRequiresUpdate {
public:
    uint8_t value;
};

extern BSTValueEventSourceSingleton<QuickContainerStateRequiresUpdate>* DAT_145a65b10;  // the event's value source

void FUN_140ad4970(void* eventSource, void* sink) throw();  // removes the sink from the event source

// Takes the sink off the value source and forgets the value it holds.
template <>
inline BSTValueEventSink<QuickContainerStateRequiresUpdate>::~BSTValueEventSink()
{
    if (DAT_145a65b10) {
        FUN_140ad4970(DAT_145a65b10->eventSource, this);
    }
    if (hasValue) {
        hasValue = false;
    }
}

// src: RTTI (slot 0 of BSTValueEventSink<QuickContainerStateRequiresUpdate>'s vtable: its scalar deleting destructor, written out).
// Destroys the sink and returns its memory to the engine heap when bit 0 of flags is set.
BSTValueEventSink<QuickContainerStateRequiresUpdate>* FUN_140ac9b20(BSTValueEventSink<QuickContainerStateRequiresUpdate>* sink, uint32_t flags)
{
    sink->BSTValueEventSink<QuickContainerStateRequiresUpdate>::~BSTValueEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(sink, false);
    }
    return sink;
}
}   // namespace f4m_140ac9b20

// @f4 0x140ac9bb0
namespace f4m_140ac9bb0 {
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

// src: RTTI (RolloverSuppressedEvent): the event; its value is one byte.
class RolloverSuppressedEvent {
public:
    uint8_t value;
};

extern BSTValueEventSourceSingleton<RolloverSuppressedEvent>* DAT_145a65b38;  // the event's value source

void FUN_140ad4b10(void* eventSource, void* sink) throw();  // removes the sink from the event source

// Takes the sink off the value source and forgets the value it holds.
template <>
inline BSTValueEventSink<RolloverSuppressedEvent>::~BSTValueEventSink()
{
    if (DAT_145a65b38) {
        FUN_140ad4b10(DAT_145a65b38->eventSource, this);
    }
    if (hasValue) {
        hasValue = false;
    }
}

// src: RTTI (slot 0 of BSTValueEventSink<RolloverSuppressedEvent>'s vtable: its scalar deleting destructor, written out).
// Destroys the sink and returns its memory to the engine heap when bit 0 of flags is set.
BSTValueEventSink<RolloverSuppressedEvent>* FUN_140ac9bb0(BSTValueEventSink<RolloverSuppressedEvent>* sink, uint32_t flags)
{
    sink->BSTValueEventSink<RolloverSuppressedEvent>::~BSTValueEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(sink, false);
    }
    return sink;
}
}   // namespace f4m_140ac9bb0

// @f4 0x140ac9c40
namespace f4m_140ac9c40 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140ac55e0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140ac9c40(void* apArg1, int apArg2)
{
    FUN_140ac55e0(apArg1, apArg2);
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
}   // namespace f4m_140ac9c40

// @f4 0x140ac9ca0
namespace f4m_140ac9ca0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140ac5670(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140ac9ca0(void* apArg1, int apArg2)
{
    FUN_140ac5670(apArg1, apArg2);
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
}   // namespace f4m_140ac9ca0

// @f4 0x140ac9d00
namespace f4m_140ac9d00 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140ac5700(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140ac9d00(void* apArg1, int apArg2)
{
    FUN_140ac5700(apArg1, apArg2);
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
}   // namespace f4m_140ac9d00

// @f4 0x140ac9d60
namespace f4m_140ac9d60 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140ac5780(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140ac9d60(void* apArg1, int apArg2)
{
    FUN_140ac5780(apArg1, apArg2);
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
}   // namespace f4m_140ac9d60

// @f4 0x140ac9dc0
namespace f4m_140ac9dc0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140ac5810(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140ac9dc0(void* apArg1, int apArg2)
{
    FUN_140ac5810(apArg1, apArg2);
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
}   // namespace f4m_140ac9dc0

// @f4 0x140ac9e20
namespace f4m_140ac9e20 {
extern void* DAT_145a663a0;
extern const void* const DAT_142c4b900[];
void FUN_140ac46d0(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfHUDCommmandModeEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfHUDCommmandModeEvent(void* object, uint32_t flags) {
    FUN_140ac46d0(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a663a0 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140ac9e20

// @f4 0x140ac9e90
namespace f4m_140ac9e90 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void FUN_141b0f2e0(void* heap, void* block, bool aligned);

// The event source's singleton pointer.
extern void* DAT_145a66358;

struct EventSource140ac9e90 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10 (BSTEventSource)

    EventSource140ac9e90* FUN_140ac9e90(uint32_t flags);
};
// BSTEventSource destructor.
void FUN_140ac4770(void* source);

// src: RTTI - BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >, virtual function
// slot 0: scalar deleting destructor; clears the singleton.
EventSource140ac9e90* EventSource140ac9e90::FUN_140ac9e90(uint32_t flags)
{
    FUN_140ac4770(source);
    vftable = DAT_142c4b900;
    DAT_145a66358 = NULL;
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
}   // namespace f4m_140ac9e90

// @f4 0x140ac9f00
namespace f4m_140ac9f00 {
extern void* DAT_145a66368;
extern const void* const DAT_142c4b900[];
void FUN_140ac4810(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI BSTGlobalEventEventSourceBSTValueRequestEventAutoLoadDoorRolloverEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTGlobalEventEventSourceBSTValueRequestEventAutoLoadDoorRolloverEvent(void* object, uint32_t flags) {
    FUN_140ac4810(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a66368 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140ac9f00

// @f4 0x140ac9f70
namespace f4m_140ac9f70 {
extern void* DAT_145a66398;
extern const void* const DAT_142c4b900[];
void FUN_140ac48b0(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI BSTGlobalEventEventSourceBSTValueRequestEventHUDCommmandModeEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTGlobalEventEventSourceBSTValueRequestEventHUDCommmandModeEvent(void* object, uint32_t flags) {
    FUN_140ac48b0(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a66398 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140ac9f70

// @f4 0x140ac9fe0
namespace f4m_140ac9fe0 {
extern void* DAT_145a66360;
extern const void* const DAT_142c4b900[];
void FUN_140ac4950(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI BSTGlobalEventEventSourceBSTValueRequestEventHUDReinitializedEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTGlobalEventEventSourceBSTValueRequestEventHUDReinitializedEvent(void* object, uint32_t flags) {
    FUN_140ac4950(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a66360 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140ac9fe0
