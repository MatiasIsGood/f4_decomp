// src/f4staging/f4blk_141280000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x141289180
namespace f4m_141289180 {
extern "C" {
void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_140a2b060(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    FUN_1400244d0(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void FUN_141289180(BSTEventSink* sink);
};

void BSTEventSource::FUN_141289180(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            FUN_140a2b060(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_141289180

// @f4 0x141289320
namespace f4m_141289320 {
extern "C" {
void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_140a343a0(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    FUN_1400244d0(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void FUN_141289320(BSTEventSink* sink);
};

void BSTEventSource::FUN_141289320(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            FUN_140a343a0(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_141289320

// @f4 0x1412894c0
namespace f4m_1412894c0 {
void FUN_1400244d0(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

void FUN_140ad2df0(SinkArray* list, uint32_t index, uint32_t count);

// Removes a sink (or queues the removal while an event is being sent) and drops it from the pending additions.
void FUN_1412894c0(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    FUN_1400244d0(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingUnregisters;
        if (source->pendingUnregisters.Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        uint32_t found = list->Find(sink);
        if (found != 0xFFFFFFFF)
            FUN_140ad2df0(list, found, 1);
    }
    uint32_t index = source->pendingRegisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingRegisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace f4m_1412894c0

// @f4 0x141289aa0
namespace f4m_141289aa0 {
struct Deletable
{
	virtual void* Dtor(unsigned int auiFlags);
};

void FUN_141289aa0(Deletable** apThis, Deletable* apObject)
{
	if (apObject != *apThis)
	{
		if (*apThis)
			(*apThis)->Dtor(1);
		*apThis = apObject;
	}
}
}   // namespace f4m_141289aa0

// @f4 0x141289b70
namespace f4m_141289b70 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458cd0a0;

void FUN_14000eea0(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_141289b70(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_14000eea0((char*)DAT_1458cd0a0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_141289b70

// @f4 0x141289c00
namespace f4m_141289c00 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry141289c00 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager141289c00 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager141289c00* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry141289c00* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_141289c00(void* context, Entry141289c00** item)
{
    EntryManager141289c00* manager = DAT_1458cd0a0;
    Entry141289c00* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_141289c00

// @f4 0x141289c70
namespace f4m_141289c70 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    int m28; // +0x28
    float m2c; // +0x2c
    void* m30; // +0x30
    int m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x1a];
    unsigned char m1a; // +0x1a
};

struct Object3
{
    Object4* m0; // +0x0
};

struct Object4
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


extern void* DAT_1458d0788;
unsigned char FUN_140153cc0(void*, void*, void*, void*);
void FUN_140d14a80(void*, void*);

void* FUN_141289c70(Object* apArg1, Object2* apArg2, void* apArg3, Object3* apArg4, float apArg5)
{
    apArg1->m0 = apArg2;
    if ((apArg2 != 0 && (FUN_140153cc0(apArg2, apArg2, apArg3, apArg4)) != 0) && apArg2->m1a == 0x30)
    {
        FUN_140d14a80(DAT_1458d0788, apArg2);
    }
    apArg1->m8 = apArg3;
    apArg1->m10 = apArg4->m0;
    void* value2 = apArg4->m0;
    if (apArg4->m0 != 0)
    {
        void* value = apArg4->m0;
        _InterlockedIncrement((long*)&apArg4->m0->m8);
        value2 = value;
    }
    apArg1->m10 = value2;
    apArg1->m18 = 0;
    apArg1->m20 = 0;
    apArg1->m30 = 0;
    (&apArg1->m2c)[0] = apArg5;
    apArg1->m38 = 0;
    apArg1->m28 = 0x7f7fffff;
    return apArg1;
}
}   // namespace f4m_141289c70

// @f4 0x141289d20
namespace f4m_141289d20 {
struct Object;
class Type1_8;
class Type2_10;
struct Type3_0;

struct Object
{
	Type3_0* p0;
	Type1_8* p8;
	Type2_10* p10;
};

class Type1_8
{

public:
	virtual void V0(unsigned int);
	char pad08[0x8];
	unsigned int u10;
};

class Type2_10
{

public:
	virtual void V0();
	virtual void V1();
	volatile long u8;
};

struct Type3_0
{
	char pad00[0x1a];
	unsigned char u1a;
};

extern unsigned __int64 DAT_1458d0788;
unsigned char FUN_140153cc0(Type3_0*);
void FUN_140d14c30(unsigned __int64, Type3_0*);

void FUN_141289d20(Object* apThis)
{
	Type1_8* v0 = apThis->p8;
	if (v0)
	{
	if (((unsigned char)(v0->u10 >> 0xe) & 1))
	{
	v0->V0(1);
	}
	}
	Type2_10* v1 = apThis->p10;
	if (v1)
	{
	if (!_InterlockedDecrement(&v1->u8))
	{
	v1->V1();
	}
	}
	Type3_0* v2 = apThis->p0;
	if (v2)
	{
	unsigned char r2 = FUN_140153cc0(v2);
	if ((unsigned char)r2)
	{
	if (v2->u1a == 0x30)
	{
	FUN_140d14c30(DAT_1458d0788, v2);
	return;
	}
	}
	}
}
}   // namespace f4m_141289d20

// @f4 0x141289dc0
namespace f4m_141289dc0 {
class NiNode;
class MemoryManager
{
    friend class NiNode;
protected:
    static void UpdateInitState(char* manager, uint32_t* fence) throw();
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

class TESForm;
class TESBoundObject;
class NiAVObject;
class NiCamera;

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

// src: RTTI (class name)
class NiNode
{
public:
    NiNode(unsigned int capacity) throw();
    virtual ~NiNode();

    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            MemoryManager::UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438cc980.Allocate(size, 0x10, true);
    }

    char pad08[0x140 - 0x8];
};

class BaseLoadedInventoryModel
{
public:
    BaseLoadedInventoryModel(TESForm* apItemBase, TESBoundObject* apModelObj, NiPointer<NiAVObject>& aspModel, float afBoundRadius) throw();

    char pad00[0x40];
};

struct Interpolator_141289dc0
{
    Interpolator_141289dc0() throw()
    {
        elapsed = 0;
        duration = 0;
        finished = true;
    }

    char pad00[0x3c];
    uint32_t elapsed;   // 0x7c
    uint32_t duration;  // 0x80
    bool finished;      // 0x84
    char pad45[3];
};

class LoadedInventoryModel : public BaseLoadedInventoryModel
{
public:
    LoadedInventoryModel(TESForm* apItemBase, TESBoundObject* apModelObj, NiPointer<NiAVObject>& aspModel, float afBoundRadius, unsigned __int64 hash, NiCamera* apRenderCamera);

    Interpolator_141289dc0 LocationRotationInterp;  // 0x40
    NiNode* pLightOffsetNode;                       // 0x88
    unsigned __int64 ItemHash;                      // 0x90
    NiCamera* pRenderCamera;                        // 0x98
};

// src: PC_PDB_2019 0x141289dc0
LoadedInventoryModel::LoadedInventoryModel(TESForm* apItemBase, TESBoundObject* apModelObj, NiPointer<NiAVObject>& aspModel, float afBoundRadius, unsigned __int64 hash, NiCamera* apRenderCamera)
    : BaseLoadedInventoryModel(apItemBase, apModelObj, aspModel, afBoundRadius)
    , ItemHash(hash)
    , pRenderCamera(apRenderCamera)
{
    pLightOffsetNode = new NiNode(0);
}
}   // namespace f4m_141289dc0

// @f4 0x141289e70
namespace f4m_141289e70 {
struct NiPoint3 { float x, y, z; NiPoint3& operator=(const NiPoint3& r) { x = r.x; y = r.y; z = r.z; return *this; } };
class NiMatrix3 { public: float m[12]; };
struct NiQuaternion
{
    float w, x, y, z;
    void ToRotation(NiMatrix3& rot) const;
};
struct NiTransform
{
    NiMatrix3 rotate;       // 0x00
    NiPoint3 translate;     // 0x30
    float scale;
};
class NiCamera;
class NiUpdateData
{
public:
    NiUpdateData(NiCamera* cam) { flags = 0; renderObjects = 0; fadeNodeDepth = 0; camera = cam; time = 0.0f; }
    float time;
    NiCamera* camera;
    unsigned int flags;
    unsigned int renderObjects;
    unsigned int fadeNodeDepth;
};
class NiAVObject
{
public:
    char pad[0x30];
    NiTransform m_kLocal;       // 0x30
    char pad2[0x108 - 0x30 - sizeof(NiTransform)];
    unsigned __int64 m_uFlags;  // 0x108
    void Update(NiUpdateData& data);
};
typedef NiAVObject NiNode;

struct RotationPositionInfo
{
    NiPoint3 position;
    NiQuaternion rotation;
};

class EaseInEaseOutInterpolator {};
class GetCurrentRotationPositionFunctor {};
template <class T, class I, class F>
struct BSTInterpolator
{
    char data[0x44];
    void GetCurrent(T& out);
};

struct BaseLoadedInventoryModel
{
    void* vtbl;
    NiNode* pModelNode;     // 0x08?
};

struct LoadedInventoryModel
{
    void* pad00;
    void* pad08;
    NiNode* pModel;                 // 0x10 (via base)
    char pad18[0x40 - 0x18];
    BSTInterpolator<RotationPositionInfo, EaseInEaseOutInterpolator, GetCurrentRotationPositionFunctor> LocationRotationInterp; // 0x40
    bool update;                    // 0x84
    char pad85[3];
    NiNode* pLightOffsetNode;       // 0x88
    unsigned __int64 ItemHash;      // 0x90
    NiCamera* pRenderCamera;        // 0x98
    void Update();
};

// src: PC_PDB_2019 0x141289e70
void LoadedInventoryModel::Update()
{
    RotationPositionInfo currPos;
    if (!update)
    {
        LocationRotationInterp.GetCurrent(currPos);
        float x = currPos.position.x;
        float y = currPos.position.y;
        NiNode* model = pModel;
        float z = currPos.position.z;
        model->m_kLocal.translate.x = x;
        model->m_kLocal.translate.y = y;
        model->m_kLocal.translate.z = z;
        NiNode* light = pLightOffsetNode;
        light->m_kLocal.translate.x = x;
        light->m_kLocal.translate.y = y;
        light->m_kLocal.translate.z = z;
        currPos.rotation.ToRotation(pModel->m_kLocal.rotate);
    }
    else if (!(pModel->m_uFlags & 1))
    {
        LocationRotationInterp.GetCurrent(currPos);
    }
    NiUpdateData data(pRenderCamera);
    pModel->Update(data);
}
}   // namespace f4m_141289e70
