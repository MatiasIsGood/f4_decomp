// src/f4staging/f4blk_1411d0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "Setting.h"
#include <intrin.h>

// @f4 0x1411de1e0
namespace f4m_1411de1e0 {
class TESForm;
class TESObjectREFR;

// An untyped handle to a reference: an index and an age.  src: PC_PDB_2019 BSUntypedPointerHandle
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t iHandle;
};

// A handle to a reference of type T.  src: PC_PDB_2019 BSPointerHandle
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

// A save game being read.  src: PC_PDB_2019 BGSLoadGameBuffer
class BGSLoadGameBuffer {
public:
    uint32_t LoadVariableSizedValue();
    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiEndianSize);

    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& arHandle);
};

// A point in a cell or worldspace.  src: PC_PDB_2019 BGSWorldLocation
class BGSWorldLocation {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    NiPoint3 Point;
    TESForm* pSpace;
};

// A timer on the combat AI clock.  src: PC_PDB_2019 AITimer
class AITimer {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    float fStartTime;
    float fTargetTime;
};

// A pair of values.  src: PC_PDB_2019 BSTTuple
template <class T1, class T2>
class BSTTuple {
public:
    T1 first;
    T2 second;
};

typedef BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, float> Unknown1411de1e0RefEntry;

// A BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR>, float>, BSTArrayHeapAllocator>.  src: PC_PDB_2019 BSTArray
class Unknown1411de1e0RefArray {
public:
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The array's SetSize.  src: f4decomp_symbols.json (Array_1411e2470::Resize), PC_PDB_2019 0x1411e2470 (BSTArray::SetSize)
class Array_1411e2470 : public Unknown1411de1e0RefArray {
public:
    bool Resize(uint32_t aiNewSize);
};

// The destination of a combat path.  src: PC_PDB_2019 CombatPathDestination
class CombatPathDestination {
};

// A destination at a location.  src: PC_PDB_2019 CombatPathDestinationLocation
class CombatPathDestinationLocation : public CombatPathDestination {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        Destination.LoadGame(apLoadGameBuffer);
        apLoadGameBuffer->LoadDataEndian(&fRadius, sizeof(fRadius), sizeof(fRadius));
    }

    BGSWorldLocation Destination;
    float fRadius;
};

// A destination at a reference.  src: PC_PDB_2019 CombatPathDestinationRef
class CombatPathDestinationRef : public CombatPathDestinationLocation {
public:
    virtual ~CombatPathDestinationRef();

    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        CombatPathDestinationLocation::LoadGame(apLoadGameBuffer);
        apLoadGameBuffer->LoadFormID(hRef);
        UpdateRefTimer.LoadGame(apLoadGameBuffer);
    }

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;
    AITimer UpdateRefTimer;
};

// A destination at any of several references.  src: PC_PDB_2019 CombatPathDestinationRefs
class CombatPathDestinationRefs : public CombatPathDestinationRef {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    Unknown1411de1e0RefArray ReferenceArray;
};

// Reads the base destination, then the references and their weights, from a save game.  src: PC_PDB_2019 0x1411de1e0
void CombatPathDestinationRefs::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    CombatPathDestinationRef::LoadGame(apLoadGameBuffer);
    uint32_t uiCount = apLoadGameBuffer->LoadVariableSizedValue();
    static_cast<Array_1411e2470&>(ReferenceArray).Resize(uiCount);
    for (uint32_t i = 0; i < uiCount; ++i) {
        Unknown1411de1e0RefEntry& entry = static_cast<Unknown1411de1e0RefEntry*>(ReferenceArray.allocator.data)[i];
        apLoadGameBuffer->LoadFormID(entry.first);
        apLoadGameBuffer->LoadDataEndian(&entry.second, sizeof(entry.second), sizeof(entry.second));
    }
}
}   // namespace f4m_1411de1e0

// @f4 0x1411de2b0
namespace f4m_1411de2b0 {
extern "C" void FUN_1411dd830(void* self, void* arg);
extern "C" float FUN_140d866a0(void* self);
extern "C" void* DAT_142d08f98;

struct CombatPathDestinationActor_1411de2b0 {
    void* vtable;
    uint64_t unk08[6];
    float unk38;
};

extern "C" CombatPathDestinationActor_1411de2b0* FUN_1411de2b0(CombatPathDestinationActor_1411de2b0* self, void* arg)
{
    FUN_1411dd830(self, arg);
    self->vtable = &DAT_142d08f98;
    float value = FUN_140d866a0(arg);
    self->unk38 = value;
    return self;
}
}   // namespace f4m_1411de2b0

// @f4 0x1411de2f0
namespace f4m_1411de2f0 {
extern "C" void FUN_1411dd8d0(void* self);

extern "C" void FUN_1411de2f0(void* self, void* obj)
{
    FUN_1411dd8d0(self);
    void** vtable = *reinterpret_cast<void***>(obj);
    typedef void* (__fastcall *Fn)(void*);
    void* result = reinterpret_cast<Fn>(vtable[0x88 / 8])(obj);
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(result) + 0x148) = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x38);
}
}   // namespace f4m_1411de2f0

// @f4 0x1411de330
namespace f4m_1411de330 {
void FUN_1411ddaf0(void*);
void FUN_140d0a110(void*, uint32_t);

struct FloatBuffer {
    uint64_t unk00;
    char* data;
    uint32_t capacity;
    uint32_t size;
};

struct Owner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    float value;
};

void FUN_1411de330(Owner* self, FloatBuffer* arr)
{
    FUN_1411ddaf0(self);
    float value = self->value;
    uint32_t need = arr->size + 4;
    if (need > arr->capacity)
        FUN_140d0a110(arr, need);
    *(float*)(arr->data + arr->size) = value;
    arr->size = need;
}
}   // namespace f4m_1411de330

// @f4 0x1411de390
namespace f4m_1411de390 {
struct Stream_1411de390;

void FUN_140390fa0(void* self, Stream_1411de390* stream);
void FUN_140d06e20(Stream_1411de390* stream, void* data, uint32_t size, uint32_t count);
void FUN_140009f10(Stream_1411de390* stream, void* data);
void FUN_140e8f110(void* self, Stream_1411de390* stream);

struct Part1
{
    char base[0x18];            // 0x08
    uint32_t a;                 // 0x20
    void Load(Stream_1411de390* stream)
    {
        FUN_140390fa0(base, stream);
        FUN_140d06e20(stream, &a, 4, 4);
    }
};

struct Part2
{
    char b[4];                  // 0x28
    char c[0xc];                // 0x2c
    uint32_t d;                 // 0x38
    void Load(Stream_1411de390* stream)
    {
        FUN_140009f10(stream, b);
        FUN_140e8f110(c, stream);
        FUN_140d06e20(stream, &d, 4, 4);
    }
};

struct Record_1411de390
{
    char pad00[8];
    Part1 p1;                   // 0x08
    uint32_t pad24;
    Part2 p2;                   // 0x28

    void FUN_1411de390(Stream_1411de390* stream);
};

void Record_1411de390::FUN_1411de390(Stream_1411de390* stream)
{
    p1.Load(stream);
    p2.Load(stream);
}
}   // namespace f4m_1411de390

// @f4 0x1411de410
namespace f4m_1411de410 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x1a];
    unsigned char m1a; // +0x1a
};

struct Object2
{
    uint8_t pad0[0x328];
    Object4* m328; // +0x328
    uint8_t pad330[0x50];
    int m380; // +0x380
};

struct Object3
{
    int m0; // +0x0
};

struct Object4
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
    Object5* m48; // +0x48
};

struct Object5
{
    uint8_t pad0[0x22];
    unsigned char m22; // +0x22
};

Object3* FUN_140d89690(Object*, void*, Object*);
unsigned char FUN_141028950(void*, Object*, void*, float);
void FUN_1411de4b0(void*, Object*, void*);

void FUN_1411de410(void* apArg1, Object2* apArg2, Object* apArg3, void* apArg4)
{
    __int64 tmp;
    Object* value3 = (Object*)(apArg3->m1a == 0x41 ? apArg3 : 0);
    if ((apArg3->m1a == 0x41 ? apArg3 : 0) != 0)
    {
        Object* value = (Object*)(apArg3->m1a == 0x41 ? apArg3 : 0);
        int value2 = apArg2->m380;
        if (((FUN_140d89690((apArg3->m1a == 0x41 ? apArg3 : 0), &tmp, apArg3))->m0) == value2 && apArg2->m328->m48->m22 == 0)
        {
            if ((FUN_141028950(apArg2->m328->m40, value, apArg4, 3.402823466e+38f)) != 0)
            {
                return;
            }
        }
        FUN_1411de4b0(apArg1, value, apArg4);
        value3 = value;
    }
}
}   // namespace f4m_1411de410

// @f4 0x1411de4b0
namespace f4m_1411de4b0 {
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3(const NiPoint3& pt) : x(pt.x), y(pt.y), z(pt.z) {}
    NiPoint3& operator=(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; return *this; }
    NiPoint3 operator-(const NiPoint3& pt) const { return NiPoint3(x - pt.x, y - pt.y, z - pt.z); }

    float x, y, z;
};

class TESForm;
class Actor;
class CombatPath;

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t uiHandle;   // name is a guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

class TESObjectREFR
{
public:
    TESForm* GetSpace() const;
};

class Actor : public TESObjectREFR
{
public:
    float GetFloatHeight() const;
    bool IsOnCeiling() const;
};

class BGSWorldLocation
{
public:
    NiPoint3 Point;
    TESForm* pSpace;
};

class CombatUtilities
{
public:
    static void CalculateAnticipatedLocation(TESObjectREFR* apRef, float afTime, NiPoint3& arLocation);
};

extern SettingT<GameSettingCollection> fCombatAnticipateTime;
extern SettingT<GameSettingCollection> fCombatPathingFloatHeightOffset;
extern const NiPoint3 DAT_145c08da0;   // a zero NiPoint3 (likely NiPoint3::ZERO)

class CombatPathDestinationLocation
{
public:
    BGSWorldLocation Location;   // name is a guess
    uint64_t uiUnknown18;        // meaning unknown
};

class AITimer
{
public:
    float fStartTime;   // name is a guess
    float fDuration;    // name is a guess
};

class CombatPathDestinationRef : public CombatPathDestinationLocation
{
protected:
    virtual void CalculateRefLocation(const Actor& arActor, TESObjectREFR& arRef, BGSWorldLocation& arLocation);
    virtual bool UpdateRef(CombatPath* apPath, TESObjectREFR& arRef);

public:
    BSPointerHandle<TESObjectREFR> hRef;   // +0x28
    AITimer UpdateRefTimer;                // +0x2C
};

class CombatPathDestinationActor : public CombatPathDestinationRef
{
protected:
    void CalculateActorLocation(Actor& arActor, BGSWorldLocation& arActorWorldLoc);

    float fHeight;   // +0x38
};

// src: PC_PDB_2019 0x1411de4b0
void CombatPathDestinationActor::CalculateActorLocation(Actor& arActor, BGSWorldLocation& arActorWorldLoc)
{
    NiPoint3 anticipatedLocation;
    CombatUtilities::CalculateAnticipatedLocation(&arActor, fCombatAnticipateTime.uValue.f, anticipatedLocation);
    NiPoint3 location = anticipatedLocation - (arActor.GetFloatHeight() > 0.0f
        ? NiPoint3(0.0f, 0.0f, fCombatPathingFloatHeightOffset.uValue.f)
        : (arActor.IsOnCeiling() ? NiPoint3(0.0f, 0.0f, fHeight) : DAT_145c08da0));
    arActorWorldLoc.pSpace = arActor.GetSpace();
    arActorWorldLoc.Point = location;
}
}   // namespace f4m_1411de4b0

// @f4 0x1411de600
namespace f4m_1411de600 {
extern "C" void FUN_1411dd830(void* self, void* arg);
extern "C" float FUN_140d866a0(void* self);
extern "C" float FUN_140db6ec0(void* self);
extern "C" void* DAT_142d08f98;
extern "C" void* DAT_142d79ad0;

struct CombatPathDestinationFollowActor_1411de600 {
    void* vtable;
    uint8_t unk08[0x30];
    float f38;
    uint8_t unk3c[0x4];
    float f40;
};

extern "C" CombatPathDestinationFollowActor_1411de600* FUN_1411de600(CombatPathDestinationFollowActor_1411de600* self, void* arg)
{
    FUN_1411dd830(self, arg);
    self->vtable = &DAT_142d08f98;
    float a = FUN_140d866a0(arg);
    self->vtable = &DAT_142d79ad0;
    self->f38 = a;
    float b = FUN_140db6ec0(arg);
    self->f40 = b;
    return self;
}
}   // namespace f4m_1411de600

// @f4 0x1411de660
namespace f4m_1411de660 {
// src: reasoned layout from these functions: the save buffer (data at +8, capacity at +0x10, size at +0x14)
struct TwoFloatSaveBuffer {
    void* vtable;
    char* data;         // 08
    uint32_t capacity;  // 10
    uint32_t size;      // 14
};

void FUN_140d0a110(TwoFloatSaveBuffer* buffer, uint32_t size);  // grows the buffer to at least the size

// src: reasoned name: appends one value to the buffer, growing it first when needed
template <class T>
inline void TwoFloatSaveWrite(TwoFloatSaveBuffer* buffer, T value)
{
    uint32_t size = buffer->size + sizeof(T);
    if (size > buffer->capacity) {
        FUN_140d0a110(buffer, size);
    }
    *reinterpret_cast<T*>(buffer->data + buffer->size) = value;
    buffer->size = size;
}

// src: reasoned layout from this function: the saved object (two floats at +0x38 and +0x40)
struct TwoFloatSaveView {
    uint8_t unk000[0x38];
    float unk038;  // 38
    uint32_t unk03C;  // 3C
    float unk040;  // 40
};

void FUN_1411ddaf0(TwoFloatSaveView* object, TwoFloatSaveBuffer* buffer);  // the base object's save

// src: the function's name is not known (vtable slot; the owner's RTTI is not known). Saves the base object, then
// its two floats at +0x38 and +0x40.
void FUN_1411de660(TwoFloatSaveView* object, TwoFloatSaveBuffer* buffer)
{
    FUN_1411ddaf0(object, buffer);
    TwoFloatSaveWrite(buffer, object->unk038);
    TwoFloatSaveWrite(buffer, object->unk040);
}
}   // namespace f4m_1411de660

// @f4 0x1411de6f0
namespace f4m_1411de6f0 {
struct Object;

struct Member40_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x40];
	Member40_Object k40;
};

void FUN_1411de390();
void FUN_140d06e20(unsigned __int64, void*, unsigned int, unsigned int);

void FUN_1411de6f0(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_1411de390();
	FUN_140d06e20(auiArg1, &apThis->k40, 4, 4);
}
}   // namespace f4m_1411de6f0

// @f4 0x1411de730
namespace f4m_1411de730 {
class Object;

void FUN_1411de4b0(void* context, Object* target, void* extra);

class Object {
public:
    uint8_t pad0[0x1a];
    uint8_t type;
};

void FUN_1411de730(void* context, void* owner, Object* obj, void* extra)
{
    Object* target = (obj->type == 0x41) ? obj : nullptr;
    if (target) {
        FUN_1411de4b0(context, target, extra);
    }
}
}   // namespace f4m_1411de730

// @f4 0x1411de750
namespace f4m_1411de750 {
extern float DAT_145ada510;

float FUN_1406c7d90(float a, float b);
float FUN_140db6ec0(void* form);

struct Form_1411de750
{
    char pad00[0x1a];
    uint8_t type;               // 0x1a
};

class CombatPathDestinationFollowActor_1411de750
{
public:
    virtual void v00();
    virtual bool FUN_1411de750(void* unused, Form_1411de750* form);    // slot 1

    bool FUN_1411ddc90();

    char pad08[0x38];
    float value;                // 0x40
};

bool CombatPathDestinationFollowActor_1411de750::FUN_1411de750(void* unused, Form_1411de750* form)
{
    float previous = value;
    bool result = FUN_1411ddc90();
    Form_1411de750* actor = form->type == 0x41 ? form : 0;
    value = actor ? FUN_140db6ec0(actor) : 0.0f;
    if (!result)
    {
        float delta = FUN_1406c7d90(value, previous);
        float absDelta = delta < 0.0f ? -delta : delta;
        if (absDelta > DAT_145ada510)
            result = true;
    }
    return result;
}
}   // namespace f4m_1411de750

// @f4 0x1411de7e0
namespace f4m_1411de7e0 {
extern "C" {
    void FUN_14108be50(void* param);
    void FUN_14108bbf0(void* param1, void* param2);
}

void FUN_1411de7e0(void* param_rcx, void* param_rdx) {
    FUN_14108be50(param_rcx);
    void* arg_rdx = *(void**)((uint8_t*)param_rcx + 0x10);
    FUN_14108bbf0(param_rdx, arg_rdx);
}
}   // namespace f4m_1411de7e0

// @f4 0x1411de820
namespace f4m_1411de820 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	void IncRefCount() { _InterlockedIncrement(&m_refCount); }

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	NiPointer& operator=(T* a_object)
	{
		T* old = m_object;
		if (old != a_object) {
			if (a_object) {
				a_object->IncRefCount();
			}
			m_object = a_object;
			if (old) {
				old->DecRefCount();
			}
		}
		return *this;
	}

	T* m_object;
};

struct LoadSource;

NiRefObject* FUN_14108b190(LoadSource* a_source);

class LoadedObject_1411de820;

void FUN_14108b4c0(LoadedObject_1411de820* a_object, LoadSource* a_source);

// Loads the first part through FUN_14108b4c0, then the object pointer at +0x10 from the source.
class LoadedObject_1411de820
{
public:
	void FUN_1411de820(LoadSource* a_source);

	void*                  unk00;     // 00
	void*                  unk08;     // 08
	NiPointer<NiRefObject> m_object;  // 10
};

void LoadedObject_1411de820::FUN_1411de820(LoadSource* a_source)
{
	FUN_14108b4c0(this, a_source);
	m_object = FUN_14108b190(a_source);
}
}   // namespace f4m_1411de820

// @f4 0x1411de880
namespace f4m_1411de880 {
class CombatPath;
class CombatPathManager;
extern "C" CombatPathManager* DAT_145a5c770;

template <class T> struct BSTSingletonSDMOpStaticBuffer {};
template <class T, class Policy> struct BSTSDMTraits { typedef Policy Storage; };
template <class Traits> struct BSTSingletonSDMBase : Traits, Traits::Storage {};
template <class T> class BSTSingletonSDM
    : BSTSingletonSDMBase<BSTSDMTraits<T, BSTSingletonSDMOpStaticBuffer<T>>> {
protected:
    BSTSingletonSDM() { Instance() = static_cast<T*>(this); }

private:
    static T*& Instance();
};

template <> inline CombatPathManager*& BSTSingletonSDM<CombatPathManager>::Instance()
{
    return DAT_145a5c770;
}

class BSReadWriteLock {
    uint32_t writerThread;
    volatile uint32_t lockState;

public:
    BSReadWriteLock();
};

template <class Key, class Value> struct BSTScatterTableEntry;
template <class Key, class Value> struct BSTScatterTableTraits {};
template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

template <class Key, class Value> class BSTScatterTableKernel
    : BSTScatterTableTraits<Key, Value>, BSTScatterTableDefaultHashPolicy<Key> {
    typedef BSTScatterTableEntry<Key, Value> Entry;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    const Entry* terminator;

protected:
    explicit BSTScatterTableKernel(const Entry* endEntry)
        : uiSize(0), uiFree(0), uiLastFree(0), terminator(endEntry) {}
};

template <class Key, class Value> class BSTDefaultScatterTable : BSTScatterTableKernel<Key, Value> {
    typedef BSTScatterTableEntry<Key, Value> Entry;
    BSTScatterTableHeapAllocator<Entry> allocator;
    Entry* entries;

protected:
    explicit BSTDefaultScatterTable(const Entry* endEntry)
        : BSTScatterTableKernel<Key, Value>(endEntry), entries(nullptr) {}
};

template <class Key, class Value> struct BSTHashMapTraits {};
template <class Key, class Value> class BSTHashMap
    : BSTHashMapTraits<Key, Value>, BSTDefaultScatterTable<Key, Value> {
public:
    explicit BSTHashMap(const BSTScatterTableEntry<Key, Value>* terminator)
        : BSTDefaultScatterTable<Key, Value>(terminator) {}
};

class CombatPathManager : public BSTSingletonSDM<CombatPathManager> {
public:
    struct QueuedPathData;
    CombatPathManager();

private:
    BSTHashMap<const CombatPath*, QueuedPathData> paths;
    BSReadWriteLock lock;
};

extern "C" const BSTScatterTableEntry<const CombatPath*, CombatPathManager::QueuedPathData> DAT_1437efd68;

// src: PC_PDB_2019 0x1411de880
CombatPathManager::CombatPathManager()
    : paths(&DAT_1437efd68), lock(BSReadWriteLock())
{
    static_assert(offsetof(CombatPathManager, lock) == 0x38, "path manager lock layout");
}
}   // namespace f4m_1411de880

// @f4 0x1411de8d0
namespace f4m_1411de8d0 {
extern "C" {
    void FUN_1411e0ee0(void* param_rcx);
    extern uint64_t DAT_145a5c770;
}

void FUN_1411de8d0(void* param_rcx)
{
    void* param_rcx_adj = (void*)((uint8_t*)param_rcx + 0x10);
    FUN_1411e0ee0(param_rcx_adj);
    DAT_145a5c770 = 0;
}
}   // namespace f4m_1411de8d0

// @f4 0x1411de900
namespace f4m_1411de900 {
class BSPathingRequest;
namespace BSPathingAvoidNode {
enum AVOID_NODE_TYPE {};
}
bool FUN_1411de900(uint8_t *self,uint8_t *a1, uint8_t *a2);
class BSPathingRequest {
public:
    void RemoveAvoidNodes(BSPathingAvoidNode::AVOID_NODE_TYPE);
};

extern uint8_t DAT_146594830;
bool FUN_140023740(uint8_t *, uint8_t *);
uint8_t * FUN_140dadbf0(uint8_t *);
bool FUN_1411de9e0(uint8_t *, uint8_t *, uint8_t *);

// Drops one reference of a reference-counted object and deletes it when none are left.
static __forceinline void DecRefCount(uint8_t *obj)
{
    if ((_InterlockedExchangeAdd((long *)(obj + 8), -1) - 1U & 0x3ff) == 0) {
        (*(void (**)(uint8_t *))(*(int64_t *)obj + 8))(obj);
    }
}

bool FUN_1411de900(uint8_t *self,uint8_t *a1, uint8_t *a2)
{
    uint8_t *v2;
    bool v5;
    uint8_t *v6;
    int64_t *v7;
    uint32_t home_10;
    uint8_t *s28 [2];

    home_10 = *(uint32_t *)(a1 + 0x10);
    v5 = false;
    s28[0] = (uint8_t *)0x0;
    FUN_140023740((uint8_t *)&home_10, (uint8_t *)s28);
    v2 = s28[0];
    if (s28[0] != (uint8_t *)0x0) {
        v6 = FUN_140dadbf0(s28[0]);
        v7 = (int64_t *)(*(uint64_t (**)(int64_t *, uint8_t *))(**(int64_t **)v6 + 0x18))(*(int64_t **)v6,&DAT_146594830);
        if (v7 != (int64_t *)0x0) {
            ((BSPathingRequest *)(*(uint8_t **)a2))->RemoveAvoidNodes((BSPathingAvoidNode::AVOID_NODE_TYPE)(2));
            (*(void (**)(int64_t *, uint8_t *))(*v7 + 0x10))(v7,a2);
            v5 = FUN_1411de9e0(self,a1,a2);
        }
        DecRefCount(v2 + 0x20);
    }
    return v5;
}
}   // namespace f4m_1411de900

// @f4 0x1411de9e0
namespace f4m_1411de9e0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct VolQword;

struct Object
{
    volatile int m0;
    uint8_t pad4[0x4];
    unsigned int m8;
    uint8_t padc[0x1c];
    unsigned char m28;
    uint8_t pad29[0x7];
    volatile unsigned int m30; // +0x30
    volatile unsigned int m34; // +0x34
};

struct VolQword
{
    volatile uint64_t value; // +0x0
};

struct Object2
{
    int m0;
};

struct Object3
{
    Object4* m0;
};

struct Object4
{
    uint8_t pad0[0x8];
    int m8;
};

struct Object5
{
    int m0;
};

struct Object6
{
    virtual void* vf0(int);
    int m8;
};

struct Object7
{
    int m0;
};

struct StackObj20
{
    Object7* m0;
    Object6* m8;
    Object5* m10;
};

extern int DAT_1438cce00;
extern int DAT_1458cd0c8;
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_1458cd0a8[];
extern unsigned char DAT_142b51850[];

extern "C" void* FUN_14000da30(void*, int);
extern "C" void* FUN_1411df200(void*, void*, void*);
extern "C" Object* FUN_141b0efd0(void*, int, int, int);
extern "C" void FUN_141b0f2e0(void*, void*, int);
extern "C" void FUN_141b0f450(void*, void*);
extern "C" void FUN_141b10d00(void*);
extern "C" void FUN_14249c4f0(void*);
extern "C" void* FUN_1424a4830(void*);
extern "C" bool FUN_1424a4ab0(void*, void*, void*, bool);

bool FUN_1411de9e0(void* apArg1, void* apArg2, Object3* apArg3)
{
    Object2* tmp;
    StackObj20 tmp2;
    bool result = false;
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    Object* result2 = (Object*)(FUN_141b0efd0(DAT_1438cc980, 0x38, 0, 0));
    Object* value5;
    if (result2 != 0)
    {
        (&result2->m0)[0] = 0;
        (&result2->m8)[0] = 0x80000000;
        FUN_141b10d00(&result2->m28);
        (&result2->m30)[0] = 0;
        (&result2->m34)[0] = 0;
        (*(VolQword*)((uint8_t*)result2 + 0x30)).value;
        value5 = result2;
    }
    else
    {
        value5 = 0;
    }
    tmp = (Object2*)value5;
    if (value5 != 0)
    {
        _InterlockedIncrement((long*)&value5->m0);
    }
    if ((DAT_1458cd0c8 & 1) == 0)
    {
        DAT_1458cd0c8 = DAT_1458cd0c8 | 1;
        FUN_1424a4830((void*)((uint64_t)DAT_1458cd0a8));
        atexit((void (__cdecl *)(void))(void*)DAT_142b51850);
    }
    bool buildResult = FUN_1424a4ab0(DAT_1458cd0a8, apArg3, &tmp, true);
    if (buildResult)
    {
        tmp2.m0 = 0;
        tmp2.m8 = 0;
        tmp2.m10 = 0;
        Object2* queue = tmp;
        if (queue != 0)
        {
            _InterlockedIncrement((long*)&queue->m0);
            tmp2.m0 = (Object7*)queue;
        }
        if (apArg3->m0 != 0)
        {
            Object4* value9 = apArg3->m0;
            _InterlockedIncrement((long*)&value9->m8);
            tmp2.m8 = (Object6*)value9;
        }
        FUN_1411df200(apArg1, apArg2, &tmp2);
        result = true;
        if (tmp2.m10 != 0)
        {
            long old = _InterlockedExchangeAdd((long*)&tmp2.m10->m0, -1);
            if ((old - 1) == 0)
            {
                Object5* value12 = tmp2.m10;
                FUN_14249c4f0(value12);
                if (DAT_1438cce00 != 2)
                {
                    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                }
                FUN_141b0f2e0(DAT_1438cc980, value12, 0);
            }
        }
        if (tmp2.m8 != 0)
        {
            long old = _InterlockedExchangeAdd((long*)&tmp2.m8->m8, -1);
            if ((old - 1) == 0)
            {
                tmp2.m8->vf0(1);
            }
        }
        if (tmp2.m0 != 0)
        {
            long old = _InterlockedExchangeAdd((long*)&tmp2.m0->m0, -1);
            if ((old - 1) == 0)
            {
                FUN_14000da30(tmp2.m0, 1);
            }
        }
    }
    Object2* last = tmp;
    if (last != 0)
    {
        if (_InterlockedDecrement((long*)&last->m0) == 0)
        {
            FUN_14000da30(last, 1);
        }
    }
    return result;
}
}   // namespace f4m_1411de9e0

// @f4 0x1411debe0
namespace f4m_1411debe0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev
struct Object_1411debe0;
struct Object2_1411debe0;
struct Object3_1411debe0;
struct Object4_1411debe0;
struct Object5_1411debe0;
struct Object6_1411debe0;
struct Object7_1411debe0;

struct Object_1411debe0
{
    Object2_1411debe0* m0; // +0x0
};

struct Object2_1411debe0
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object3_1411debe0
{
    Object4_1411debe0* m0; // +0x0
};

struct Object4_1411debe0
{
    int m0; // +0x0
};

struct Object5_1411debe0
{
    int m0; // +0x0
};

struct Object6_1411debe0
{
    virtual void* vf0(int);
    int m8; // +0x8
};

struct Object7_1411debe0
{
    int m0; // +0x0
};

struct StackObj20_1411debe0
{
    Object7_1411debe0* m0; // +0x0
    Object6_1411debe0* m8; // +0x8
    Object5_1411debe0* m10; // +0x10
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_14000da30(void*, int);
void* FUN_1411df200(void*, void*, void*, Object3_1411debe0*);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_14249c4f0(void*);

struct CombatPathManager
{
    bool SetPath(void* apPath, Object_1411debe0* arspRequest, Object3_1411debe0* arspPath);
};

// src: PC_PDB_2019 0x1411debe0
bool CombatPathManager::SetPath(void* apPath, Object_1411debe0* arspRequest, Object3_1411debe0* arspPath)
{
    StackObj20_1411debe0 tmp;
    tmp.m0 = 0;
    tmp.m8 = 0;
    tmp.m10 = 0;
    if (arspRequest->m0 != 0)
    {
        void* value = arspRequest->m0;
        _InterlockedIncrement((long*)&arspRequest->m0->m8);
        tmp.m8 = (Object6_1411debe0*)value;
    }
    if (arspPath->m0 != 0)
    {
        void* value2 = arspPath->m0;
        _InterlockedIncrement((long*)&arspPath->m0->m0);
        tmp.m10 = (Object5_1411debe0*)value2;
    }
    FUN_1411df200(this, apPath, &tmp, arspPath);
    if (tmp.m10 != 0)
    {
        if (_InterlockedDecrement((long*)&tmp.m10->m0) == 0)
        {
            FUN_14249c4f0(tmp.m10);
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, tmp.m10, 0);
        }
    }
    if (tmp.m8 != 0)
    {
        if (_InterlockedDecrement((long*)&tmp.m8->m8) == 0)
        {
            tmp.m8->vf0(1);
        }
    }
    if (tmp.m0 != 0)
    {
        if (_InterlockedDecrement((long*)&tmp.m0->m0) == 0)
        {
            FUN_14000da30(tmp.m0, 1);
        }
    }
    return true;
}
}   // namespace f4m_1411debe0

// @f4 0x1411decc0
namespace f4m_1411decc0 {
// A reference-counted object; slot 0 is its deleting destructor.
struct RefCounted1411decc0 {
    virtual void DeleteThis(uint32_t flags);
    long refCount;  // 08
};

// NiPointer<RefCounted>.
struct Pointer1411decc0 {
    void Release()
    {
        if (object != NULL && _InterlockedDecrement(&object->refCount) == 0)
        {
            object->DeleteThis(1);
        }
    }
    RefCounted1411decc0* object;
};

// Build the result for (first, second, context) into `*result` (a smart pointer).
bool FUN_1411ded10(void* first, void* second, Pointer1411decc0* result, void* context);

// Whether FUN_1411ded10 succeeds; the object it produces is released again.
bool FUN_1411decc0(void* first, void* second, void* context)
{
    Pointer1411decc0 result;
    result.object = NULL;
    bool succeeded = FUN_1411ded10(first, second, &result, context);
    result.Release();
    return succeeded;
}
}   // namespace f4m_1411decc0
