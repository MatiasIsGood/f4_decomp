// src/f4staging/f4blk_1400c0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "Actor.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"
#include <xmmintrin.h>

// @f4 0x1400c3780
namespace f4m_1400c3780 {
// BGSLoadGameBuffer::LoadDataEndian
void FUN_140d06e20(void* apLoadGameBuffer, void* apData, unsigned int auiDataSize, unsigned int auiElementSize);

enum PATH_TYPE  // src: PDB 1.10.155
{
    PATH_TYPE_Path = 0,
    PATH_TYPE_Rotate = 1
};

struct ExtraRefrPath  // src: PDB 1.10.155
{
    unsigned char base[0x18];  // BSExtraData
    NiPoint3 StartPos;         // src: PDB 1.10.155
    NiPoint3 StartTangent;     // src: PDB 1.10.155
    NiPoint3 StartEuler;       // src: PDB 1.10.155
    NiPoint3 GoalPos;          // src: PDB 1.10.155
    NiPoint3 GoalTangent;      // src: PDB 1.10.155
    NiPoint3 GoalEuler;        // src: PDB 1.10.155
    float fSpeed;              // src: PDB 1.10.155
    float fMaxRotSpeed;        // src: PDB 1.10.155
    float fCurrentParameter;   // src: PDB 1.10.155
    PATH_TYPE eType;           // src: PDB 1.10.155

    void LoadGame(void* apLoadGameBuffer);
};

// ExtraRefrPath::LoadGame  // src: PDB 1.10.155
// Restores the reference path from a save-game buffer.
void ExtraRefrPath::LoadGame(void* apLoadGameBuffer)
{
    ExtraRefrPath* apThis = this;
    unsigned int itype;

    FUN_140d06e20(apLoadGameBuffer, &apThis->StartPos, sizeof(apThis->StartPos), sizeof(float));
    FUN_140d06e20(apLoadGameBuffer, &apThis->StartTangent, sizeof(apThis->StartTangent), sizeof(float));
    FUN_140d06e20(apLoadGameBuffer, &apThis->StartEuler, sizeof(apThis->StartEuler), sizeof(float));
    FUN_140d06e20(apLoadGameBuffer, &apThis->GoalPos, sizeof(apThis->GoalPos), sizeof(float));
    FUN_140d06e20(apLoadGameBuffer, &apThis->GoalTangent, sizeof(apThis->GoalTangent), sizeof(float));
    FUN_140d06e20(apLoadGameBuffer, &apThis->GoalEuler, sizeof(apThis->GoalEuler), sizeof(float));
    FUN_140d06e20(apLoadGameBuffer, &apThis->fSpeed, sizeof(apThis->fSpeed), sizeof(float));
    FUN_140d06e20(apLoadGameBuffer, &apThis->fMaxRotSpeed, sizeof(apThis->fMaxRotSpeed), sizeof(float));
    FUN_140d06e20(apLoadGameBuffer, &apThis->fCurrentParameter, sizeof(apThis->fCurrentParameter), sizeof(float));
    FUN_140d06e20(apLoadGameBuffer, &itype, sizeof(itype), sizeof(float));
    apThis->eType = (PATH_TYPE)itype;
}
}   // namespace f4m_1400c3780

// @f4 0x1400c3890
namespace f4m_1400c3890 {
// src: symbol map (BSPointerHandle<Actor>)
struct ActorHandle
{
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
bool FUN_140023740(ActorHandle& handle, Actor*& actor);

// src: reasoned name (counted actor pointer returned by a handle lookup)
struct ActorPointer
{
    Actor* m_pointer;
};

// src: reasoned name (resolves an actor handle to a counted pointer)
inline ActorPointer LookupActor(const ActorHandle& h)
{
    ActorHandle handle = h;
    ActorPointer actor;
    actor.m_pointer = 0;
    FUN_140023740(handle, actor.m_pointer);
    return actor;
}

// src: symbol map (BSPointerHandle<TESObjectREFR>)
struct ObjectRefHandle
{
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
bool FUN_14000ab60(ObjectRefHandle& handle, TESObjectREFR*& ref);

// src: reasoned name (counted reference pointer returned by a handle lookup)
struct RefPointer
{
    TESObjectREFR* m_pointer;
};

// src: reasoned name (resolves a reference handle to a counted pointer)
inline RefPointer LookupRef(const ObjectRefHandle& h)
{
    ObjectRefHandle handle = h;
    RefPointer ref;
    ref.m_pointer = 0;
    FUN_14000ab60(handle, ref.m_pointer);
    return ref;
}

// src: PC_PDB_2019 (NiPoint3)
struct NiPoint3
{
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3& operator=(const NiPoint3& other) { x = other.x; y = other.y; z = other.z; return *this; }

    float x, y, z;
};

// src: PC_PDB_2019 (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveVariableSizedValue(uint32_t value);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(value);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T value)
    {
        const uint32_t size = m_size + sizeof(T);
        if (size > m_capacity)
            ExpandBuffer(size);
        *(T*)(m_buffer + m_size) = value;
        m_size = size;
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};


// src: PC_PDB_2019 (BGSSaveFormBuffer)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    uint8_t Header[0x10];   // 18
    TESForm* pForm;         // 28
};

// src: RTTI (BSExtraData)
class BSExtraData
{
public:
    virtual ~BSExtraData();

    BSExtraData* pNext;     // 08
    uint8_t ucType;         // 10
    uint8_t pad11[0x18 - 0x11];
};

// src: PC_PDB_2019 (ExtraRefrPath)
class ExtraRefrPath : public BSExtraData
{
public:
    // src: PC_PDB_2019 (ExtraRefrPath::PATH_TYPE)
    enum PATH_TYPE
    {
    };

    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;

    NiPoint3 StartPos;          // 18
    NiPoint3 StartTangent;      // 24
    NiPoint3 StartEuler;        // 30
    NiPoint3 GoalPos;           // 3c
    NiPoint3 GoalTangent;       // 48
    NiPoint3 GoalEuler;         // 54
    float fSpeed;               // 60
    float fMaxRotSpeed;         // 64
    float fCurrentParameter;    // 68
    PATH_TYPE eType;            // 6c
};

// src: PC_PDB_2019 0x1400c3890
void ExtraRefrPath::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const
{
    apSaveGameBuffer->Write(StartPos);
    apSaveGameBuffer->Write(StartTangent);
    apSaveGameBuffer->Write(StartEuler);
    apSaveGameBuffer->Write(GoalPos);
    apSaveGameBuffer->Write(GoalTangent);
    apSaveGameBuffer->Write(GoalEuler);
    apSaveGameBuffer->Write(fSpeed);
    apSaveGameBuffer->Write(fMaxRotSpeed);
    apSaveGameBuffer->Write(fCurrentParameter);
    int32_t itype = eType;
    apSaveGameBuffer->Write(itype);
}
}   // namespace f4m_1400c3890

// @f4 0x1400c3ae0
namespace f4m_1400c3ae0 {
struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraDecalGroup : BSExtraData { void* group; ExtraDecalGroup(); virtual ~ExtraDecalGroup(); };
ExtraDecalGroup::ExtraDecalGroup() : BSExtraData(0xa2), group(0) {}
}   // namespace f4m_1400c3ae0

// @f4 0x1400c3ba0
namespace f4m_1400c3ba0 {
// src: reasoned name

void* FUN_140169230(void*, void*);

void* FUN_1400c3ba0(char* rcx, char* rdx)
{
    return FUN_140169230(rcx + 24, rdx + 24);
}
}   // namespace f4m_1400c3ba0

// @f4 0x1400c3c20
namespace f4m_1400c3c20 {
extern "C" {
extern unsigned char DAT_142c53a30[];
extern unsigned char DAT_142c4a948[];
void* FUN_141b10fd0(void*, const void*);
void* FUN_141b10d00(void*);
uint32_t FUN_141b10d80(void*, void*, uint32_t, uint32_t);
}

struct BSTSmartPointerIntrusiveRefCount {};

struct RefrInteraction {
    uint8_t pad0[8];
    volatile long refCount;
};

template <class T, class Policy>
struct BSTSmartPointer {
    T* ptr;

    BSTSmartPointer& operator=(const BSTSmartPointer& other) {
        ptr = other.ptr;
        if (other.ptr != nullptr)
            _InterlockedIncrement(&other.ptr->refCount);
        return *this;
    }
};

struct InteractionArray : public BSTArrayHeapAllocator, public BSTArrayBase {};

struct Functor {
    void* vtable;
    void* allocator;
};

struct ExtraInteraction {
    void* vtable;
    void* field8;
    uint16_t field10;
    uint8_t field12;
    uint8_t pad13[5];
    InteractionArray InteractionsA;
};

ExtraInteraction* FUN_1400c3c20(ExtraInteraction* thisPtr, const BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount>& arspInteraction)
{
    InteractionArray* interactions = (InteractionArray*)((uint8_t*)thisPtr + 0x18);
    thisPtr->field8 = nullptr;
    thisPtr->field10 = 0;
    thisPtr->field12 = 0xa9;
    thisPtr->vtable = DAT_142c53a30;

    FUN_141b10fd0(interactions, &arspInteraction);
    FUN_141b10d00(&interactions->size);

    uint32_t capacity = interactions->capacity;
    Functor functor;
    functor.vtable = DAT_142c4a948;
    functor.allocator = interactions;

    uint32_t index = FUN_141b10d80(&interactions->size, &functor, capacity, (uint32_t)sizeof(BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount>));
    if (index != 0xffffffffu)
    {
        BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount>* slot =
            ((BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount>*)interactions->data) + index;
        if (slot != nullptr)
        {
            *slot = arspInteraction;
        }
    }
    return thisPtr;
}
}   // namespace f4m_1400c3c20

// @f4 0x1400c3ce0
namespace f4m_1400c3ce0 {
struct Localm18;
struct Object;
struct Local18;

struct Localm18
{
	void* p0;
	void* p8;
};

struct Member18_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x18];
	Member18_Object k18;
};

struct Local18
{
	unsigned char u0;
};

void FUN_1400ce230(void*, void*);

unsigned char FUN_1400c3ce0(Object* apThis, unsigned __int64 auiArg1)
{
	Localm18 kLocalm18;
	Local18 kLocal18;
	if (auiArg1)
	{
	kLocalm18.p0 = &auiArg1;
	kLocal18.u0 = 1;
	kLocalm18.p8 = &kLocal18;
	FUN_1400ce230(&apThis->k18, &kLocalm18);
	return (unsigned char)kLocal18.u0;
	}
	return 0;
}
}   // namespace f4m_1400c3ce0

// @f4 0x1400c3d30
namespace f4m_1400c3d30 {
uint64_t FUN_140f1c7f0(uint64_t);

void FUN_1400c3d30(uint64_t arg1)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x28);
    if (!(value1 <= 0)) {
        const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
        const uint64_t value101 = *reinterpret_cast<const uint64_t*>(value61);
        FUN_140f1c7f0(value101);
    }
}
}   // namespace f4m_1400c3d30

// @f4 0x1400c3d50
namespace f4m_1400c3d50 {
extern "C" void FUN_140f1d3f0(void* buffer);
// src: PC_PDB_2019 0x1400c3d50
void FUN_1400c3d50(void* buffer) { FUN_140f1d3f0(buffer); }
}   // namespace f4m_1400c3d50

// @f4 0x1400c3d60
namespace f4m_1400c3d60 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

struct Context_1400c3d60;

struct Item_1400c3d60
{
    virtual void DeleteThis(int flags);
    volatile long refCount;     // 0x08
    uint32_t pad;
    uint32_t id;                // 0x10
};

uint32_t* FUN_140d89690(Context_1400c3d60* context, uint32_t* out);
void FUN_140f1c920(Item_1400c3d60* item);

struct List_1400c3d60
{
    char pad00[0x18];
    Item_1400c3d60** items;     // 0x18
    char pad20[8];
    uint32_t count;             // 0x28

    void FUN_1400c3d60(Context_1400c3d60* context);
};

void List_1400c3d60::FUN_1400c3d60(Context_1400c3d60* context)
{
    if (count > 0) {
        Item_1400c3d60* item = items[0];
        if (item)
            _InterlockedIncrement(&item->refCount);
        if (context && item) {
            uint32_t tmp;
            uint32_t id = item->id;
            if (*FUN_140d89690(context, &tmp) == id)
                FUN_140f1c920(item);
        }
        if (item && AtomicDecrement(&item->refCount) == 0)
            item->DeleteThis(1);
    }
}
}   // namespace f4m_1400c3d60

// @f4 0x1400c3df0
namespace f4m_1400c3df0 {
// src: reasoned name
bool CompareArrayEntryMismatches(const uint8_t* left, const uint8_t* right)
{
    const BSTArrayBase* leftArray = reinterpret_cast<const BSTArrayBase*>(left + 0x28);
    const BSTArrayBase* rightArray = reinterpret_cast<const BSTArrayBase*>(right + 0x28);
    const uint32_t count = leftArray->size;

    if (count == rightArray->size) {
        const BSTArrayHeapAllocator* leftAllocator =
            reinterpret_cast<const BSTArrayHeapAllocator*>(left + 0x18);
        const BSTArrayHeapAllocator* rightAllocator =
            reinterpret_cast<const BSTArrayHeapAllocator*>(right + 0x18);

        bool different = true;
        for (uint32_t i = 0; i < count; ++i) {
            if (!different)
                break;

            const uint64_t* rightItems = static_cast<const uint64_t*>(rightAllocator->data);
            const uint64_t* leftItems = static_cast<const uint64_t*>(leftAllocator->data);
            different = leftItems[i] != rightItems[i];
        }
        return different;
    }

    return false;
}
}   // namespace f4m_1400c3df0

// @f4 0x1400c3e40
namespace f4m_1400c3e40 {
class RefTarget_1400c3e40
{
public:
    virtual ~RefTarget_1400c3e40() throw();
    volatile long refCount;
};

class Block_1400c3e40;

template <class T>
class NiPointer_1400c3e40
{
public:
    NiPointer_1400c3e40(T* p) throw() : object(p) { if (object) _InterlockedIncrement((long*)&object->refCount); }
    ~NiPointer_1400c3e40() throw();
    T* object;
};

class BSExtraData
{
public:
    BSExtraData(uint8_t t) throw() : next(0), flags(0), type(t) {}
    virtual ~BSExtraData() throw() {}

    BSExtraData* next;      // 0x08
    uint16_t flags;         // 0x10
    uint8_t type;           // 0x12
};

// src: RTTI (class name)
class ExtraWaterData : public BSExtraData
{
public:
    ExtraWaterData(RefTarget_1400c3e40* water) throw();
    virtual ~ExtraWaterData() throw();

    NiPointer_1400c3e40<RefTarget_1400c3e40> ref;      // 0x18
    Block_1400c3e40* block;        // 0x20
};

ExtraWaterData::ExtraWaterData(RefTarget_1400c3e40* water) throw()
    : BSExtraData(0xaa), ref(water), block(0)
{
}
}   // namespace f4m_1400c3e40

// @f4 0x1400c3e80
namespace f4m_1400c3e80 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);

class RefTarget_1400c3e80
{
public:
	virtual ~RefTarget_1400c3e80() throw();
	volatile long refCount;
};

// Stand-in for the owned block; its destructor is FUN_141ca9a00.
class Block_FUN_141ca9a00
{
public:
	~Block_FUN_141ca9a00() throw();

	static void operator delete(void* memory)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		((MemoryManager*)&DAT_1438cc980)->Deallocate(memory, false);
	}

	char data[16];
};

class BSExtraData
{
public:
	virtual ~BSExtraData() throw() {}
	char pad08[0x18 - 8];
};

// src: RTTI (class name)
class ExtraWaterData : public BSExtraData
{
public:
	virtual ~ExtraWaterData() throw();

	RefTarget_1400c3e80* ref;      // 0x18
	Block_FUN_141ca9a00* block;    // 0x20
};

ExtraWaterData::~ExtraWaterData() throw()
{
	delete block;
	RefTarget_1400c3e80* r = ref;
	if (r && _InterlockedDecrement((long*)&r->refCount) == 0)
		delete r;
}
}   // namespace f4m_1400c3e80

// @f4 0x1400c3f10
namespace f4m_1400c3f10 {
// src: PC_PDB_2019 0x1400c3f10

// The water-current actions of a cell: a block of 16-byte vectors, the block's capacity and its element count.
struct WaterActionArray {
    __m128* pData;         // 0x00
    uint32_t uiCapacity;   // 0x08
    uint32_t uiSize;       // 0x0c
};

class BSExtraData {
public:
    virtual ~BSExtraData();
    virtual bool CompareImpl(const BSExtraData& arCompare) const;
    BSExtraData* pNext;        // 0x08
    uint16_t usFlags;          // 0x10
    uint8_t cEtype;            // 0x12
};

class ExtraWaterData : public BSExtraData {
private:
    virtual bool CompareImpl(const BSExtraData& arCompare) const;
public:
    void* spWater;                        // 0x18 (BSTSmartPointer<BGSWaterUpdateI>)
    WaterActionArray* pCurrentArray;      // 0x20
};

// True when the two components hold different water currents: no array on one side only, a different element
// count, or any action vector whose bytes differ.
bool ExtraWaterData::CompareImpl(const BSExtraData& arCompare) const
{
    const ExtraWaterData& other = (const ExtraWaterData&)arCompare;
    bool bDiff = false;
    if (!pCurrentArray || !other.pCurrentArray) {
        if (pCurrentArray || other.pCurrentArray)
            bDiff = true;
    } else if (pCurrentArray->uiSize != other.pCurrentArray->uiSize) {
        bDiff = true;
    } else {
        for (uint32_t i = 0; !bDiff && i < pCurrentArray->uiSize; ++i) {
            __m128 vcomp = pCurrentArray->pData[i];
            __m128 vec = other.pCurrentArray->pData[i];
            bDiff = memcmp(&vcomp, &vec, sizeof(vcomp)) ? 1 : bDiff;
        }
    }
    return bDiff;
}
}   // namespace f4m_1400c3f10
