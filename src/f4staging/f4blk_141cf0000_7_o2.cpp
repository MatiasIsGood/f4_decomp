// src/f4staging/f4blk_141cf0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <windows.h>
#include "NiPoint3.h"

// @f4 0x141cf7030
namespace f4m_141cf7030 {
class NiRTTI;
class BSProceduralLightningController;
extern const NiRTTI DAT_14609bd48;

// src: RTTI identifies the receiver of FUN_141cf7030. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSProceduralLightningController_GetRTTI(const BSProceduralLightningController*)
{
    return &DAT_14609bd48;
}
}   // namespace f4m_141cf7030

// @f4 0x141cf7040
namespace f4m_141cf7040 {
struct RefCounted_141cf7040
{
    virtual void Unk00();
    virtual void Release();
    long refCount;              
};

struct Holder_141cf7040
{
    uint8_t unk00[0x90];
    RefCounted_141cf7040* object;   
};

void FUN_141cf7040(Holder_141cf7040* holder, RefCounted_141cf7040** slot)
{
    RefCounted_141cf7040* previous = *slot;
    RefCounted_141cf7040* incoming = holder->object;

    if (previous != incoming)
    {
        if (incoming != 0)
            _InterlockedIncrement(&incoming->refCount);

        *slot = incoming;

        if (previous != 0 && _InterlockedDecrement(&previous->refCount) == 0)
            previous->Release();
    }
}
}   // namespace f4m_141cf7040

// @f4 0x141cf7080
namespace f4m_141cf7080 {
struct Object_141cf7080 {
    char unk00[0xbc];
    volatile long refCount;  // bc
};

// src: reasoned; atomically increments the +0xbc count and returns the new value. Name unknown.
long FUN_141cf7080(Object_141cf7080* object)
{
    return _InterlockedIncrement(&object->refCount);
}
}   // namespace f4m_141cf7080

// @f4 0x141cf7090
namespace f4m_141cf7090 {
struct JobberDispatch;
struct JobberStorage {
    const JobberDispatch* dispatch;
};

extern JobberStorage* DAT_14609bd58;
extern JobberStorage DAT_14609bd60;
extern const JobberDispatch DAT_142e33a60;

void FUN_141b60b70(JobberStorage* storage, void* context, uint32_t capacity);

void FUN_141cf7090()
{
    if (!DAT_14609bd58) {
        JobberStorage* storage = &DAT_14609bd60;
        FUN_141b60b70(storage, 0, 0x20);
        DAT_14609bd58 = storage;
        storage->dispatch = &DAT_142e33a60;
    }
}
}   // namespace f4m_141cf7090

// @f4 0x141cf70e0
namespace f4m_141cf70e0 {
extern "C" void FUN_141b60b70(void* self, uint32_t a, uint32_t b);
extern "C" void* DAT_142e33a60;
extern "C" void* DAT_14609bd58;
extern "C" void* DAT_14609bd60;

extern "C" void FUN_141cf70e0()
{
    if (DAT_14609bd58 == nullptr) {
        void** obj = &DAT_14609bd60;
        FUN_141b60b70(obj, 0, 0x20);
        DAT_14609bd58 = obj;
        DAT_14609bd60 = &DAT_142e33a60;
    }
}
}   // namespace f4m_141cf70e0

// @f4 0x141cf7130
namespace f4m_141cf7130 {
// src: modding community (Gamebryo NiRTTI: name, then the base class's RTTI)
struct LightningRTTI {
    const char* name;
    const LightningRTTI* base;
};

extern LightningRTTI DAT_145c0b938;  // the exact interpolator class for the first two targets
extern LightningRTTI DAT_145c0a880;  // NiFloatInterpolator::ms_RTTI

// src: modding community (Gamebryo NiObject: GetRTTI is vtable slot 2)
class LightningInterpolator {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual const LightningRTTI* GetRTTI();  // slot 2
};

// src: modding community (Gamebryo NiIsKindOf, inlined)
inline bool IsKindOf(const LightningRTTI* rtti, LightningInterpolator* object)
{
    if (!object) {
        return false;
    }
    for (const LightningRTTI* r = object->GetRTTI(); r; r = r->base) {
        if (r == rtti) {
            return true;
        }
    }
    return false;
}

// src: modding community (Gamebryo NiIsExactKindOf, inlined)
inline bool IsExactKindOf(const LightningRTTI* rtti, LightningInterpolator* object)
{
    if (!object) {
        return false;
    }
    return object->GetRTTI() == rtti;
}

class BSProceduralLightningController;

// src: modding community (NiInterpController::InterpolatorIsCorrectType(interpolator, index), slot 62, overridden by
// BSProceduralLightningController) and RTTI. Targets 0 and 1 take one exact interpolator class, 2 to 8 any float
// interpolator.
bool InterpolatorIsCorrectType(BSProceduralLightningController* controller, LightningInterpolator* interpolator, unsigned short index)
{
    switch (index) {
    case 0:
    case 1:
        return IsExactKindOf(&DAT_145c0b938, interpolator);
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
        return IsKindOf(&DAT_145c0a880, interpolator);
    default:
        return false;
    }
}
}   // namespace f4m_141cf7130

// @f4 0x141cf71a0
namespace f4m_141cf71a0 {
class SingletonObject141cf71a0
{
public:
    virtual ~SingletonObject141cf71a0();
};

extern SingletonObject141cf71a0* DAT_14609bd58;

// src: reasoned name (destroys the singleton in place and clears its pointer)
void FUN_141cf71a0()
{
    if (DAT_14609bd58) {
        DAT_14609bd58->~SingletonObject141cf71a0();
        DAT_14609bd58 = 0;
    }
}
}   // namespace f4m_141cf71a0

// @f4 0x141cf71d0
namespace f4m_141cf71d0 {
// `anonymous_namespace'::Jobber: the singleton object (destroyed through its virtual destructor).
class Anonymous_namespace_Jobber {
public:
    virtual ~Anonymous_namespace_Jobber();
};

extern Anonymous_namespace_Jobber* g_14609bd58;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<`anonymous_namespace'::Jobber,BSTSingletonSDMOpStaticBuffer<`anonymous_namespace'::Jobber>>>
struct Anonymous_namespace_JobberSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void Anonymous_namespace_JobberSDMBase::KillSDM()
{
    if (g_14609bd58) {
        g_14609bd58->~Anonymous_namespace_Jobber();
        g_14609bd58 = nullptr;
    }
}
}   // namespace f4m_141cf71d0

// @f4 0x141cf7200
namespace f4m_141cf7200 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown141cf7200Functor {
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
        Unknown141cf7200Functor functor;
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

class UnknownEvent141cf7200;
class Unknown141cf7200;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink141cf7200 {
public:
    virtual ~UnknownSink141cf7200();
    virtual int ProcessEvent(const UnknownEvent141cf7200* event, Unknown141cf7200* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown141cf7200 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink141cf7200*> sinks;
    BSTArray<UnknownSink141cf7200*> pendingRegisters;
    BSTArray<UnknownSink141cf7200*> pendingUnregisters;
    int8_t notifying;

    void FUN_141cf7200(const UnknownEvent141cf7200* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown141cf7200::FUN_141cf7200(const UnknownEvent141cf7200* event)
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
}   // namespace f4m_141cf7200

// @f4 0x141cf7710
namespace f4m_141cf7710 {
struct RegistryValue_141cf7710
{
    uint64_t unk00;              
    uint64_t data;               
    const char* name;            
};

struct RegistryKey_141cf7710
{
    virtual void unk00_141cf7710();
    virtual void unk08_141cf7710();
    virtual void unk10_141cf7710();
    virtual void unk18_141cf7710();
    virtual void unk20_141cf7710();
    virtual void open_141cf7710(bool open);
    virtual void close_141cf7710();

    uint64_t unk08;              
    uint64_t unk10;              
    uint64_t unk18;              
    uint64_t unk20;              
    uint64_t unk28;              
    uint64_t unk30;              
    uint64_t unk38;              
    uint64_t unk40;              
    uint64_t unk48;              
    uint64_t unk50;              
    uint64_t unk58;              
    uint64_t unk60;              
    uint64_t unk68;              
    uint64_t unk70;              
    uint64_t unk78;              
    uint64_t unk80;              
    uint64_t unk88;              
    uint64_t unk90;              
    uint64_t unk98;              
    uint64_t unkA0;              
    uint64_t unkA8;              
    uint64_t unkB0;              
    uint64_t unkB8;              
    uint64_t unkC0;              
    uint64_t unkC8;              
    uint64_t unkD0;              
    uint64_t unkD8;              
    uint64_t unkE0;              
    uint64_t unkE8;              
    uint64_t unkF0;              
    uint64_t unkF8;              
    uint64_t unk100;             
    uint64_t unk108;             
    HKEY key;                    
};

uint32_t FUN_141c920e0(RegistryValue_141cf7710* value);
uint32_t FUN_141c92180(const char* name);

bool FUN_141cf7710(RegistryKey_141cf7710* keyObj, RegistryValue_141cf7710* value)
{
    const char* name = value->name;
    bool succeeded = false;

    if (name != 0)
    {
        bool needsOpen = (keyObj->key == 0);
        if (needsOpen)
            keyObj->open_141cf7710(true);

        if (keyObj->key != 0)
        {
            uint32_t dataSize = FUN_141c920e0(value);
            uint32_t type = FUN_141c92180(name);
            if (type == 1)
            {
                char buffer[64];
                strcpy_s(buffer, sizeof(buffer), name);
                buffer[0] = 's';
                name = buffer;
            }
            succeeded = RegSetValueExA(keyObj->key, name, 0, type, (const BYTE*)&value->data, dataSize) == ERROR_SUCCESS;
        }

        if (needsOpen)
            keyObj->close_141cf7710();
    }

    return succeeded;
}
}   // namespace f4m_141cf7710

// @f4 0x141cf7950
namespace f4m_141cf7950 {
struct RegSettingCollection {
    void* vtable;
    char keyName[264];
    HKEY handle;
    bool FUN_141cf7950(bool create);
};
bool RegSettingCollection::FUN_141cf7950(bool create)
{
    DWORD disposition;
    bool result = false;
    if (create)
        result = RegCreateKeyExA(HKEY_LOCAL_MACHINE, keyName, 0, 0, 0, KEY_ALL_ACCESS, 0, &handle, &disposition) == 0;
    else
        result = RegOpenKeyExA(HKEY_LOCAL_MACHINE, keyName, 0, KEY_ALL_ACCESS, &handle) == 0;
    return result;
}
}   // namespace f4m_141cf7950

// @f4 0x141cf79d0
namespace f4m_141cf79d0 {
extern "C" __declspec(dllimport) long __stdcall RegCloseKey(void* hkey);
extern "C" void* DAT_142c17028;

struct Cls_141cf79d0 {
    uint8_t unk00[0x110];
    void* regKey;
};

extern "C" bool FUN_141cf79d0(Cls_141cf79d0* self) {
    void* key = self->regKey;
    if (key != nullptr) {
        bool success = (RegCloseKey(key) == 0);
        self->regKey = nullptr;
        return success;
    }

    return true;
}
}   // namespace f4m_141cf79d0

// @f4 0x141cf7a10
namespace f4m_141cf7a10 {
struct Request;

int FUN_141c92180(Request* request);

struct RequestHandle
{
    uint8_t unk00[0x10];
    Request* request;  // 0x10

    int FUN_141cf7a10();
};

// Maps the request's state: 3 when idle, 1 when finished (state 6), 4 otherwise.
int RequestHandle::FUN_141cf7a10()
{
    int state = FUN_141c92180(request);
    if (state)
        return state != 6 ? 4 : 1;
    return 3;
}
}   // namespace f4m_141cf7a10

// @f4 0x141cf7a60
namespace f4m_141cf7a60 {
// addr: 0x141cf7a60
// src: reasoned from BSTArray pair layout and callee store widths;
//      byte-identical twin of verified 0x140124340

extern void FUN_141b10d00(BSTArrayBase* self);
extern void FUN_141b10fd0(BSTArrayHeapAllocator* self);

struct ArrayPairMember141cf7a60
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase          base;

    void Init()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }
};

struct PairedArrays141cf7a60
{
    ArrayPairMember141cf7a60 first;
    ArrayPairMember141cf7a60 second;

    PairedArrays141cf7a60* FUN_141cf7a60();
};

PairedArrays141cf7a60* PairedArrays141cf7a60::FUN_141cf7a60()
{
    first.Init();
    second.Init();
    return this;
}
}   // namespace f4m_141cf7a60

// @f4 0x141cf7ab0
namespace f4m_141cf7ab0 {
struct Object;

struct Member18_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x18];
	Member18_Object k18;
};

void FUN_141cf86e0(unsigned __int64, unsigned int, Object*, void*, Object*);

void FUN_141cf7ab0(Object* apThis, unsigned __int64 auiArg1, unsigned int auiArg2)
{
	FUN_141cf86e0(auiArg1, (unsigned int)auiArg2, apThis, &apThis->k18, apThis);
}
}   // namespace f4m_141cf7ab0

// @f4 0x141cf7ae0
namespace f4m_141cf7ae0 {
struct Object;

struct Member18_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x18];
	Member18_Object k18;
};

void FUN_141cf8440(unsigned __int64, unsigned int, Object*, void*, Object*);

void FUN_141cf7ae0(Object* apThis, unsigned __int64 auiArg1, unsigned int auiArg2)
{
	FUN_141cf8440(auiArg1, (unsigned int)auiArg2, apThis, &apThis->k18, apThis);
}
}   // namespace f4m_141cf7ae0

// @f4 0x141cf7b10
namespace f4m_141cf7b10 {
struct HeapArray_141cf7b10 : BSTArrayHeapAllocator, BSTArrayBase { void Clear() { if (data) { Deallocate(); size = 0; } } };
struct ArrayPair_141cf7b10 { HeapArray_141cf7b10 first; HeapArray_141cf7b10 second; void Clear(); };
void ArrayPair_141cf7b10::Clear() { first.Clear(); second.Clear(); }
}   // namespace f4m_141cf7b10

// @f4 0x141cf7e00
namespace f4m_141cf7e00 {
struct Object2_141cf7e00
{
    float x;
    float y;
    float z;
    float time;
};

struct Object_141cf7e00
{
    uint8_t unk00[0x18];
    Object2_141cf7e00* points;
    uint8_t unk20[0x8];
    uint32_t count;
};

struct Delta_141cf7e00
{
    float x;
    float y;
    float z;
};

void FUN_141cf7e00(Object_141cf7e00* object, float value, Delta_141cf7e00* out)
{
    uint32_t count = object->count;
    float limit = 0.0f;
    if (count != 0)
        limit = object->points[count - 1].time;

    if (value > limit)
        value = limit;
    else if (!(value >= 0.0f))
        value = 0.0f;

    uint32_t index = 1;
    if (count <= 1)
        return;

    Object2_141cf7e00* point = &object->points[1];
    while (index < count)
    {
        if (value > point->time)
        {
            ++index;
            ++point;
            continue;
        }
        Delta_141cf7e00 delta;
        delta.x = point->x - object->points[index - 1].x;
        delta.y = point->y - object->points[index - 1].y;
        delta.z = point->z - object->points[index - 1].z;
        *out = delta;
        return;
    }
}
}   // namespace f4m_141cf7e00

// @f4 0x141cf7ea0
namespace f4m_141cf7ea0 {
// src: PDB 1.10.155
struct BSBezierCurveSample
{
    NiPoint3 Position;
    float fApproximateDistance;
};

template <class T, class Allocator>
struct BSTArray : Allocator, BSTArrayBase
{
};

// src: PDB 1.10.155
struct BSBezierCurve
{
    BSTArray<NiPoint3, BSTArrayHeapAllocator> PointsA;
    BSTArray<BSBezierCurveSample, BSTArrayHeapAllocator> SamplesA;
};

// BSBezierCurve::QApproximateLength  // src: PDB 1.10.155
float FUN_141cf7ea0(BSBezierCurve* curve)
{
    if (curve->SamplesA.size != 0)
        return ((BSBezierCurveSample*)curve->SamplesA.data)[curve->SamplesA.size - 1].fApproximateDistance;

    return 0.0f;
}
}   // namespace f4m_141cf7ea0
