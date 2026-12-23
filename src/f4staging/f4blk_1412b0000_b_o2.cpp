// src/f4staging/f4blk_1412b0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x1412bb000
namespace f4m_1412bb000 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    int m18; // +0x18
    uint8_t pad1c[0x4];
    void* m20; // +0x20
};

extern int DAT_1438cce00;
extern int DAT_1438cce04;
extern unsigned char DAT_142d1a928[];
extern unsigned char DAT_1438cc980[];
Object2* FUN_141b0efd0(void*, int, int32_t, int);
void* FUN_141b0f450(void*, void*);
void* FUN_1420502b0(Object2*);

void* FUN_1412bb000(Object* __restrict apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    Object2* result2;
    result2 = (Object2*)(FUN_141b0efd0(DAT_1438cc980, 0 + 0x28, 0, 0));
    if (0 != result2)
    {
        FUN_1420502b0(result2);
        (&apArg1->m0)[0] = result2;
        result2->m0 = DAT_142d1a928;
        (&result2->m18)[0] = DAT_1438cce04;
        result2->m20 = 0;
        return apArg1;
    }
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace f4m_1412bb000

// @f4 0x1412bb090
namespace f4m_1412bb090 {
struct MemoryManager;
struct FixedString
{
    const char* text;
};
struct UIMessage
{
    const void* vtable;
    FixedString menuName;
    uint32_t type;
};
struct LoadingMenuData
{
    UIMessage message;
    FixedString loadingText;
    uint64_t payload;
    uint64_t payloadState;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const void* DAT_142d8d4c8[];
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
UIMessage* FUN_1420502b0(UIMessage* message);
FixedString* FUN_141b41ca0(FixedString* string);

inline LoadingMenuData* InitializeLoadingMenuData(LoadingMenuData* data)
{
    FUN_1420502b0(&data->message);
    data->message.vtable = DAT_142d8d4c8;
    FUN_141b41ca0(&data->loadingText);
    return data;
}

LoadingMenuData** FUN_1412bb090(LoadingMenuData** result)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    LoadingMenuData* data = static_cast<LoadingMenuData*>(
        FUN_141b0efd0(&DAT_1438cc980, sizeof(LoadingMenuData), 0, false));
    *result = data ? InitializeLoadingMenuData(data) : 0;
    return result;
}
}   // namespace f4m_1412bb090

// @f4 0x1412bb120
namespace f4m_1412bb120 {
struct ConstructedObject;

extern const void* const DAT_142d8d488[];

extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

// src: RTTI
struct RefHandleUIData
{
    const void* const* vtable; 
    uint64_t unk08;
    uint64_t unk10;
    int unk18;                 
};

void FUN_141b0f450(uint64_t* heap, int* state);
void* FUN_141b0efd0(uint64_t* heap, size_t size, int alignment, int flags);
void FUN_1420502b0(ConstructedObject*);

RefHandleUIData** FUN_1412bb120(RefHandleUIData** out)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    RefHandleUIData* data = (RefHandleUIData*)FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, 0);
    if (data)
    {
        FUN_1420502b0((ConstructedObject*)data);
        *out = data;
        data->vtable = DAT_142d8d488;
        data->unk18 = 0;
    }
    else
    {
        *out = 0;
    }

    return out;
}
}   // namespace f4m_1412bb120

// @f4 0x1412bb1b0
namespace f4m_1412bb1b0 {
// src: PC_PDB_2019 0x1412bb1b0
extern const char DAT_142d8d4a8;
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct TESFormUIData_1412bb1b0
{
    const void* const* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};
struct ConstructedObject;

void FUN_141b0f450(uint64_t* heap, int* state);
void* FUN_141b0efd0(uint64_t* heap, size_t size, int alignment, int flags);
void FUN_1420502b0(ConstructedObject* data);

TESFormUIData_1412bb1b0** FUN_1412bb1b0(TESFormUIData_1412bb1b0** out)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    TESFormUIData_1412bb1b0* data = (TESFormUIData_1412bb1b0*)FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, 0);
    if (data)
    {
        FUN_1420502b0((ConstructedObject*)data);
        *out = data;
        data->vtable = (const void* const*)&DAT_142d8d4a8;
    }
    else
    {
        *out = 0;
    }

    return out;
}
}   // namespace f4m_1412bb1b0

// @f4 0x1412bb230
namespace f4m_1412bb230 {
struct Registry {
    void FUN_1412bbb70(void* item);
};

struct Holder {
    uint64_t unk00;
    uint64_t unk08;
    Registry registry;
};

struct Settings {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t name;
};

struct HolderTable;
extern HolderTable DAT_145a66730;
extern Settings* DAT_1458cec18;
extern Holder* DAT_145a66380;

Holder* FUN_140ac3380(HolderTable* table, uint64_t* name);

// The shared holder, looked up by the settings' name on first use.
inline Holder* GetHolder()
{
    if (!DAT_145a66380) {
        DAT_145a66380 = FUN_140ac3380(&DAT_145a66730, &DAT_1458cec18->name);
    }
    return DAT_145a66380;
}

// Passes the item on to the shared holder's registry.
void FUN_1412bb230(void* item)
{
    GetHolder()->registry.FUN_1412bbb70(item);
}
}   // namespace f4m_1412bb230

// @f4 0x1412bb4e0
namespace f4m_1412bb4e0 {
class UIMessage {
protected:
    UIMessage();

public:
    virtual ~UIMessage();

    BSFixedString menu;
    uint32_t type;
};

class IUIMessageData : public UIMessage {
};

class IFadeDoneCallback;

template <class T>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}

    T* pObject;
};

struct FaderData : public IUIMessageData {
    FaderData();

    BSTSmartPointer<IFadeDoneCallback> spCallback;
    uint32_t DataFlags;
    float fMinSeconds;
    float fFadeDurationSecs;
    uint8_t ucFaderDepth;
    bool bFadeOut;
    bool bBlackFade;
    bool bRemainVisible;
    bool bFreezeFrame;
    bool bBlockPlayerInput;
};

// src: PC_PDB_2019 0x1412bb4e0
FaderData::FaderData()
    : DataFlags(0), fMinSeconds(0.0f), fFadeDurationSecs(1.0f), ucFaderDepth(6), bFadeOut(true), bBlackFade(true), bRemainVisible(false), bFreezeFrame(false), bBlockPlayerInput(true)
{
}
}   // namespace f4m_1412bb4e0

// @f4 0x1412bb530
namespace f4m_1412bb530 {
struct Member18
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x10];
	Member18 k18;
};
void FUN_1420502b0(Object* apThis);
extern void* DAT_142d8d4c8[];
void FUN_141b41ca0(void* apThis);

Object* FUN_1412bb530(Object* apThis)
{
	FUN_1420502b0(apThis);
	apThis->pVtable = DAT_142d8d4c8;
	FUN_141b41ca0(&apThis->k18);
	return apThis;
}
}   // namespace f4m_1412bb530

// @f4 0x1412bb560
namespace f4m_1412bb560 {
struct Object
{
	void** pVtable;
	char pad08[0x10];
	volatile unsigned int uiValue;
};
extern void* DAT_142d8d488[];
void FUN_1420502b0(Object* apThis);

Object* FUN_1412bb560(Object* apThis)
{
	FUN_1420502b0(apThis);
	apThis->pVtable = DAT_142d8d488;
	apThis->uiValue = 0;
	return apThis;
}
}   // namespace f4m_1412bb560

// @f4 0x1412bb590
namespace f4m_1412bb590 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void FUN_1420502b0(ConstructedObject* object);

extern const char DAT_142d8d4a8;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* FUN_1412bb590(ConstructedObject* object)
{
    FUN_1420502b0(object);
    object->vtable = &DAT_142d8d4a8;
    return object;
}
}   // namespace f4m_1412bb590

// @f4 0x1412bb680
namespace f4m_1412bb680 {
struct BSFixedString { void* data; ~BSFixedString(); };
struct PoolState { int state; };
struct MemoryManager { unsigned char pad[0x10]; void Deallocate(void*, bool); };
extern MemoryManager DAT_1438cc980;
extern PoolState DAT_1438cce00;
void FUN_141b0f450(MemoryManager*, PoolState*);
class IUIMessageData {
public:
    virtual ~IUIMessageData() {}
    char pad[0x18];
};
void FUN_142050260(IUIMessageData*);
class NameMessage : public IUIMessageData {
public:
    void* buffer; char pad2[8]; BSFixedString name;
    void FUN_1412bb680();
};
void NameMessage::FUN_1412bb680() {
    name.~BSFixedString();
    void* p = buffer;
    if (p) {
        if (DAT_1438cce00.state != 2) FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(p, false);
        buffer = 0;
    }
    this->IUIMessageData::~IUIMessageData();
    FUN_142050260(this);
}
}   // namespace f4m_1412bb680

// @f4 0x1412bb700
namespace f4m_1412bb700 {
void FUN_142050260(char*);
extern char DAT_142c9c110[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_1412bb700(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x18));
    if (value1 != 0) {
        long value2 = _InterlockedDecrement(reinterpret_cast<long*>((value1 + 0x8)));
        if (value2 == 0) {
            char* value3 = *reinterpret_cast<char**>(value1);
            (*reinterpret_cast<void (***)(char*, uint32_t)>(value1))[0](value1, 1);
        }
    }
    *reinterpret_cast<char**>(arg0) = DAT_142c9c110;
    FUN_142050260(arg0);
}
}   // namespace f4m_1412bb700

// @f4 0x1412bb750
namespace f4m_1412bb750 {
extern "C" {
    void FUN_141b41e60(void* param);
    void FUN_142050260(void* param);
}

extern "C" {
    const void* DAT_142c9c110[];
}

void FUN_1412bb750(void* param) {
    FUN_141b41e60((uint8_t*)param + 0x18);
    *(const void**)param = DAT_142c9c110;
    FUN_142050260(param);
}
}   // namespace f4m_1412bb750

// @f4 0x1412bb910
namespace f4m_1412bb910 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1412bb680(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1412bb910(void* apArg1, int apArg2)
{
    FUN_1412bb680(apArg1, apArg2);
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
}   // namespace f4m_1412bb910

// @f4 0x1412bb970
namespace f4m_1412bb970 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    Object2* m18; // +0x18
};

struct Object2
{
    virtual void* vf0(int);
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_142c9c110[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_142050260(void*);

void* FUN_1412bb970(Object* apArg1, int apArg2)
{
    if (apArg1->m18 != 0)
    {
        Object2* value = apArg1->m18;
        if (_InterlockedDecrement((long*)&apArg1->m18->m8) == 0)
        {
            value->vf0(1);
        }
    }
    apArg1->m0 = DAT_142c9c110;
    FUN_142050260(apArg1);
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
}   // namespace f4m_1412bb970

// @f4 0x1412bb9f0
namespace f4m_1412bb9f0 {
class IUIMessageData;
struct BSFixedString;

void FUN_141b41e60(BSFixedString* str) throw();
void FUN_142050260(IUIMessageData* data) throw();
void FUN_141b0f450(void* pool, int32_t* initFlag);
void FUN_141b0f2e0(void* pool, void* block, int32_t alignment);

extern int32_t DAT_1438cce00;
extern char DAT_1438cc980[];

// Interned engine string handle.  src: modding community
struct BSFixedString {
    const char* data;
    ~BSFixedString() { FUN_141b41e60(this); }
};

// Payload attached to a UI message.  src: RTTI
class IUIMessageData {
public:
    virtual ~IUIMessageData() { FUN_142050260(this); }

    uint64_t type;
    uint64_t unknown10;
};

// UI message data carrying one string.  src: RTTI (BSUIMessageData layout)
class StringUIMessageData : public IUIMessageData {
public:
    BSFixedString text;
};

// Scalar deleting destructor of a UI message data object that carries one string.  src: reasoned name
StringUIMessageData* FUN_1412bb9f0(StringUIMessageData* data, uint32_t flags)
{
    data->StringUIMessageData::~StringUIMessageData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, data, 0);
    }
    return data;
}
}   // namespace f4m_1412bb9f0

// @f4 0x1412bba60
namespace f4m_1412bba60 {
class IUIMessageData {
public:
    virtual ~IUIMessageData() {}
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_142050260(IUIMessageData*);
void FUN_141b0f450(void*, void*);
void FUN_141b0f2e0(void*, IUIMessageData*, int);

IUIMessageData* FUN_1412bba60(IUIMessageData* self, uint32_t flags)
{
    self->IUIMessageData::IUIMessageData();
    FUN_142050260(self);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_1412bba60

// @f4 0x1412bbac0
namespace f4m_1412bbac0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_142050260(void* object);

// src: RTTI (IUIMessageData, vtable slot 0 is its scalar deleting destructor)
class IUIMessageData
{
public:
	virtual ~IUIMessageData() { FUN_142050260(this); }

	void* FUN_1412bbac0(unsigned int flags);
};

void* IUIMessageData::FUN_1412bbac0(unsigned int flags)
{
	this->IUIMessageData::~IUIMessageData();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1412bbac0

// @f4 0x1412bbb20
namespace f4m_1412bbb20 {
// src: reasoned (a reference-counted object, deleting destructor in slot 0)
struct Object_1412bbb20
{
    virtual void DeleteThis(uint32_t free); // slot 0

    volatile long refCount; // 0x08
};

// src: reasoned
struct Settings_1412bbb20
{
    void FUN_1412bbb20();

    uint8_t           unk00[0x18];
    Object_1412bbb20* object; // 0x18
    void*             unk20;  // 0x20
    float             scale;  // 0x28
    uint8_t           mode;   // 0x2C
    bool              flag2D; // 0x2D
    bool              flag2E; // 0x2E
    bool              flag2F; // 0x2F
    bool              flag30; // 0x30
    bool              flag31; // 0x31
};

// Resets the settings to their defaults and drops the object.
void Settings_1412bbb20::FUN_1412bbb20()
{
    Object_1412bbb20* old = object;
    if (old)
    {
        object = NULL;
        if (_InterlockedDecrement(&old->refCount) == 0)
            old->DeleteThis(1);
    }
    unk20 = NULL;
    scale = 1.0f;
    mode = 6;
    flag2D = true;
    flag2E = true;
    flag2F = false;
    flag30 = false;
    flag31 = true;
}
}   // namespace f4m_1412bbb20

// @f4 0x1412bbb70
namespace f4m_1412bbb70 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1412bbb70Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown1412bbb70Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent1412bbb70;
class Unknown1412bbb70;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink1412bbb70 {
public:
    virtual ~UnknownSink1412bbb70();
    virtual int ProcessEvent(const UnknownEvent1412bbb70* event, Unknown1412bbb70* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown1412bbb70 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink1412bbb70*> sinks;
    BSTArray<UnknownSink1412bbb70*> pendingRegisters;
    BSTArray<UnknownSink1412bbb70*> pendingUnregisters;
    int8_t notifying;

    void FUN_1412bbb70(const UnknownEvent1412bbb70* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown1412bbb70::FUN_1412bbb70(const UnknownEvent1412bbb70* event)
{
    FUN_1400244d0(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_1412bbb70
