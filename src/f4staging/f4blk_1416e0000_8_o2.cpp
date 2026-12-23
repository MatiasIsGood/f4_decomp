// src/f4staging/f4blk_1416e0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <new>
#include "BSTArray.h"
#include <stdlib.h>

// @f4 0x1416e8040
namespace f4m_1416e8040 {
struct Arg_1416e8040 { uint16_t v; };

struct SignalSlot_1416e8040 {
    union {
        uintptr_t next;
        uint8_t flags;
    };

    virtual ~SignalSlot_1416e8040() {}
    virtual void pad1() = 0;
    virtual void Call(Arg_1416e8040 arg) = 0;
};

struct Signal_1416e8040 {
    uintptr_t slots;

    void Fire(Arg_1416e8040 arg);
};

// Fires a Havok signal, invoking active slots and unlinking/deleting marked ones.
// src: PC_PDB_2019 0x1416e8040
void Signal_1416e8040::Fire(Arg_1416e8040 arg) {
    slots &= ~2ull;
    slots |= 1ull;
    uintptr_t* prev = &slots;
    SignalSlot_1416e8040* cur = reinterpret_cast<SignalSlot_1416e8040*>(slots & ~3ull);
    while (cur) {
        SignalSlot_1416e8040* next = reinterpret_cast<SignalSlot_1416e8040*>(cur->next & ~3ull);
        if (cur->flags & 3) {
            delete cur;
            *prev = (static_cast<uint32_t>(*prev) & 3u) | reinterpret_cast<uintptr_t>(next);
        } else {
            cur->Call(arg);
            if (cur->flags & 3) {
                delete cur;
                *prev = (static_cast<uint32_t>(*prev) & 3u) | reinterpret_cast<uintptr_t>(next);
            } else {
                prev = &cur->next;
            }
        }
        cur = next;
    }
    slots &= ~3ull;
}
}   // namespace f4m_1416e8040

// @f4 0x1416e8130
namespace f4m_1416e8130 {
extern "C" void FUN_1414d7140(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);
struct hkArray8 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
int32_t* FUN_1416e8130(hkArray8* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        FUN_1414d7140(res, alloc, self, numElem, 0x40);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_1416e8130

// @f4 0x1416e8180
namespace f4m_1416e8180 {
// src: PC_PDB_2019 0x1416e8180 (types)
struct hknpMotionPropertiesIdBaseDiscriminant
{
};

template <class T, T INVALID, class Discriminant>
struct hkHandle
{
    hkHandle() {}
    explicit hkHandle(int value) { m_value = static_cast<T>(value); }
    T value() const { return m_value; }

    T m_value;
};

struct hknpMotionPropertiesId : hkHandle<unsigned short, 65535, hknpMotionPropertiesIdBaseDiscriminant>
{
    hknpMotionPropertiesId() {}
    explicit hknpMotionPropertiesId(int index) : hkHandle<unsigned short, 65535, hknpMotionPropertiesIdBaseDiscriminant>(index) {}
};

class __declspec(align(16)) hknpMotionProperties
{
public:
    struct FreeListArrayOperations;

    unsigned int m_isExclusive;                         // 00
    unsigned int m_flags;                               // 04
    float m_gravityFactor;                              // 08
    float m_timeFactor;                                 // 0C
    float m_maxLinearSpeed;                             // 10
    float m_maxAngularSpeed;                            // 14
    float m_linearDamping;                              // 18
    float m_angularDamping;                             // 1C
    float m_solverStabilizationSpeedThreshold;          // 20
    float m_solverStabilizationSpeedReduction;          // 24
    float m_maxDistSqrd;                                // 28
    float m_maxRotSqrd;                                 // 2C
    float m_invBlockSize;                               // 30
    short m_pathingUpperThreshold;                      // 34
    short m_pathingLowerThreshold;                      // 36
    unsigned char m_numDeactivationFrequencyPasses;     // 38
    unsigned char m_deactivationVelocityScaleSquare;    // 39
    unsigned char m_minimumPathingVelocityScaleSquare;  // 3A
    unsigned char m_spikingVelocityScaleThresholdSquared;   // 3B
    unsigned char m_minimumSpikingVelocityScaleSquared; // 3C
};

struct hknpMotionProperties::FreeListArrayOperations
{
};

template <class T>
struct hkFreeListArrayElement
{
    T m_value;
};

struct hkContainerHeapAllocator
{
};

template <class T, class Allocator>
class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Id, int GROWTH, class Operations>
struct hkFreeListArray
{
    hkArray<hkFreeListArrayElement<T>, hkContainerHeapAllocator> m_elements;   // 00
    int m_firstFree;                                                            // 10

    void grow(int growth);
    Id allocate(const T& valueToCopy);
};

// src: PC_PDB_2019 0x1416e8180
template <>
hknpMotionPropertiesId hkFreeListArray<hknpMotionProperties, hknpMotionPropertiesId, 8, hknpMotionProperties::FreeListArrayOperations>::allocate(const hknpMotionProperties& valueToCopy)
{
    if (m_firstFree < 0)
        grow(8);
    int index = m_firstFree;
    hkFreeListArrayElement<hknpMotionProperties>* element = &m_elements.m_data[static_cast<unsigned short>(index)];
    m_firstFree = *reinterpret_cast<int*>(element);
    new (&element->m_value) hknpMotionProperties(valueToCopy);
    return hknpMotionPropertiesId(index);
}
}   // namespace f4m_1416e8180

// @f4 0x1416e8200
namespace f4m_1416e8200 {
// src: reasoned layout: a counted array of 32-bit values
struct Array_1416e8200 {
    unsigned int* data;  // 00
    int count;           // 08
};

// src: reasoned; fills every element with the negated value. Name unknown.
void FUN_1416e8200(Array_1416e8200* array, unsigned int value)
{
    unsigned int* p = array->data;
    for (int i = array->count - 1; i >= 0; --i) {
        *p++ = 0u - value;
    }
}
}   // namespace f4m_1416e8200

// @f4 0x1416e8260
namespace f4m_1416e8260 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* DAT_14382a4d0;

// src: REASONED; Frees owned physics array storage and resets the header.
void FUN_1416e8260(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        DAT_14382a4d0[4](&DAT_14382a4d0, array->data, (capacityAndFlags & 0x3fffffffu) * 64);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_1416e8260

// @f4 0x1416e8370
namespace f4m_1416e8370 {
struct Object;

struct Member330_Object
{
	char data[0x360];
};

struct Member690_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x330];
	Member330_Object k330;
	Member690_Object k690;
};

void FUN_1414b2500(void*);
void FUN_1414b2640(void*);

void* FUN_1416e8370(Object* apThis)
{
	FUN_1414b2500(&apThis->k690);
	FUN_1414b2640(&apThis->k690);
	return &apThis->k330;
}
}   // namespace f4m_1416e8370

// @f4 0x1416e84d0
namespace f4m_1416e84d0 {
struct Block_1416e84d0
{
    uint32_t words[16];
};

struct BlockArray_1416e84d0
{
    Block_1416e84d0* data;
    int count;

    int FUN_1416e84d0(const Block_1416e84d0* key, int start, int end) const;
};

int BlockArray_1416e84d0::FUN_1416e84d0(const Block_1416e84d0* key, int start, int end) const
{
    if (end < 0)
        end = count;
    for (int i = start; i < end; ++i)
    {
        bool equal = true;
        for (int w = 0; w < 16; ++w)
        {
            if (data[i].words[w] - key->words[w] != 0)
            {
                equal = false;
                break;
            }
        }
        if (equal)
            return i;
    }
    return -1;
}
}   // namespace f4m_1416e84d0

// @f4 0x1416e8690
namespace f4m_1416e8690 {
// A Havok array header: data, element count, then capacity with flag bits.
// src: reasoned name (hkArray layout)
struct GrowArray {
    void* data;       // +0x00
    int32_t size;     // +0x08
    int32_t capacity; // +0x0c
};

// The heap allocator object the engine grows arrays with.  src: RTTI (hkMemoryAllocator)
extern "C" uint8_t DAT_14382a4d0[];

// Grows an array to hold the requested number of 0x40-byte elements.
extern "C" void* FUN_1414d7140(void* result, void* allocator, void* array, int32_t count, int32_t elementSize);

// Reports whether the array can hold count elements, growing it through the
// engine's array helper when it cannot.  src: reasoned name
void* EnsureCapacity(GrowArray* array, uint32_t* result, int32_t count)
{
    if ((array->capacity & 0x3fffffff) < count) {
        FUN_1414d7140(result, DAT_14382a4d0, array, count, 0x40);
        return result;
    }

    *result = 0;
    return result;
}
}   // namespace f4m_1416e8690

// @f4 0x1416e8700
namespace f4m_1416e8700 {
struct Obj_1416e8700 {
    uint32_t value;             // 0x00
    char pad04[0x34];
    uint8_t tag;                // 0x38

    void FUN_1416e8700(uint32_t newValue);
};

extern float DAT_142dbc0e0;
extern float DAT_142c48d60;
void FUN_1417bf070(Obj_1416e8700* obj, int mode, float a, float b) throw();

void Obj_1416e8700::FUN_1416e8700(uint32_t newValue)
{
//@@BODY
    if (this) {
        float b = DAT_142c48d60;
        float a = DAT_142dbc0e0;
        value = 0;
        FUN_1417bf070(this, 1, a, b);
    }
    tag = 0xff;
    value = newValue;
}
}   // namespace f4m_1416e8700

// @f4 0x1416e8770
namespace f4m_1416e8770 {
extern unsigned char DAT_145b03170[];
extern void* DAT_145b03168;
void* FUN_1416e8830(void*);

void FUN_1416e8770()
{
    if (DAT_145b03168 == 0)
    {
        DAT_145b03168 = FUN_1416e8830(DAT_145b03170);
    }
}
}   // namespace f4m_1416e8770

// @f4 0x1416e87a0
namespace f4m_1416e87a0 {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* DAT_145b03168;

// src: REASONED; Runs the virtual destructor and clears the static pointer.
void FUN_1416e87a0() {
    if (DAT_145b03168) {
        DAT_145b03168->Destroy(false);
        DAT_145b03168 = nullptr;
    }
}
}   // namespace f4m_1416e87a0

// @f4 0x1416e87d0
namespace f4m_1416e87d0 {
struct Manager;

extern Manager* DAT_145b03168;

void FUN_1416e8bc0(Manager* manager, void* first, void* second);

// Forwards both arguments to the global manager.
void FUN_1416e87d0(void* first, void* second)
{
    FUN_1416e8bc0(DAT_145b03168, first, second);
}
}   // namespace f4m_1416e87d0

// @f4 0x1416e87f0
namespace f4m_1416e87f0 {
extern void* DAT_145b03168;
void FUN_1416e8c80(void*, void*);

void FUN_1416e87f0(void* apArg1)
{
    FUN_1416e8c80(DAT_145b03168, apArg1);
}
}   // namespace f4m_1416e87f0

// @f4 0x1416e8810
namespace f4m_1416e8810 {
extern void* DAT_145b03168;
void FUN_1416e8d20(void*, void*);

void FUN_1416e8810(void* apArg1)
{
    FUN_1416e8d20(DAT_145b03168, apArg1);
}
}   // namespace f4m_1416e8810

// @f4 0x1416e8830
namespace f4m_1416e8830 {
struct EightBytes_1416e8830 {
    uint32_t unk00;   
    uint32_t unk04;   
};

struct SinkManager_1416e8830 {
    uint64_t unk00;     
    uint64_t unk08;     
    void* dispatcher;   
};

struct HelperObject_1416e8830 {
    void* setupSinkVtable;            
    void* cleanupSinkVtable;          
    EightBytes_1416e8830 unk10;       
    EightBytes_1416e8830 unk18;       
    uint32_t unk20;                   
    EightBytes_1416e8830 unk24;       
    uint32_t unk2c;                   
    void* dataPtr30;                  
    EightBytes_1416e8830 unk38;       
    EightBytes_1416e8830 unk40;       
    EightBytes_1416e8830 unk48;       
    uint32_t unk50;                   
    EightBytes_1416e8830 unk54;       
    uint32_t unk5c;                   
    void* dataPtr60;                  
    EightBytes_1416e8830 unk68;       
    EightBytes_1416e8830 unk70;       
};

static inline void zeroEight_1416e8830(EightBytes_1416e8830* field)
{
    *(uint64_t*)field = 0;
}

extern uint64_t DAT_142dc13f0;
extern uint64_t DAT_142dc1408;
extern uint64_t DAT_14382c9dc;
extern uint64_t DAT_14382c9e0;
extern void* DAT_145b03168;
extern uint8_t* DAT_1458cec18;
extern uint64_t DAT_1458cec90;
extern uint64_t DAT_1458ced00;
extern SinkManager_1416e8830* DAT_1458cec78;
extern SinkManager_1416e8830* DAT_1458cec80;

extern "C" SinkManager_1416e8830* FUN_14002d510(void* type, void* context);
extern "C" SinkManager_1416e8830* FUN_14002d460(void* type, void* context);
extern "C" void FUN_14002f310(void* dispatcher, void* sink);
extern "C" void FUN_14002f160(void* dispatcher, void* sink);

HelperObject_1416e8830* FUN_1416e8830(HelperObject_1416e8830* self)
{
    void* base = &self->unk10;
    if (base != 0)
        DAT_145b03168 = (char*)base - 0x10;
    else
        DAT_145b03168 = 0;

    self->setupSinkVtable = &DAT_142dc13f0;
    (&self->cleanupSinkVtable)[0] = &DAT_142dc1408;
    zeroEight_1416e8830(&self->unk24);
    self->unk2c = 0;
    zeroEight_1416e8830(&self->unk40);
    (&self->dataPtr30)[0] = &DAT_14382c9dc;
    zeroEight_1416e8830(&self->unk54);
    self->unk5c = 0;
    zeroEight_1416e8830(&self->unk70);
    (&self->dataPtr60)[0] = &DAT_14382c9e0;

    SinkManager_1416e8830* manager = DAT_1458cec78;
    if (manager == 0) {
        manager = FUN_14002d510(&DAT_1458cec90, DAT_1458cec18 + 0x10);
        DAT_1458cec78 = manager;
    }
    FUN_14002f310(&manager->dispatcher, self);

    SinkManager_1416e8830* manager2 = DAT_1458cec80;
    if (manager2 == 0) {
        manager2 = FUN_14002d460(&DAT_1458ced00, DAT_1458cec18 + 0x10);
        DAT_1458cec80 = manager2;
    }
    FUN_14002f160(&manager2->dispatcher, &self->cleanupSinkVtable);

    return self;
}
}   // namespace f4m_1416e8830

// @f4 0x1416e8a80
namespace f4m_1416e8a80 {
struct EventSource;
struct EventListener;
struct FixedString;
struct EventRegistry
{
    // Only the registry address is used here.
};

struct EventBinding
{
    EventSource* source;
    EventListener* listener;

    EventBinding(EventSource* eventSource, EventListener* eventListener)
        : source(eventSource), listener(eventListener) {}
};

struct StringView
{
    const char* text;
    uint32_t length;
};

struct Registration
{
    StringView key;
    EventBinding binding;

    Registration(EventSource* source, EventListener* listener) : binding(source, listener) {}
};

struct EventManager
{
    uint8_t managerHeader[0x100];
    EventRegistry registry;
};

extern FixedString DAT_145b03148;
extern EventManager* DAT_1438ccfd0;

EventSource* FUN_1414aeba0();
const char* FUN_141b41fe0(const FixedString* string);
StringView* FUN_141b6f0e0(StringView* view, const char* text);
void FUN_1416e9650(EventRegistry* registry, uint32_t key, const EventBinding& binding);

uint32_t FUN_1416e8a80(EventListener* listener)
{
    Registration registration(FUN_1414aeba0(), listener);
    const char* text = FUN_141b41fe0(&DAT_145b03148);
    StringView* key = FUN_141b6f0e0(&registration.key, text);
    FUN_1416e9650(&DAT_1438ccfd0->registry, key->length, registration.binding);
    return 0;
}
}   // namespace f4m_1416e8a80

// @f4 0x1416e8ae0
namespace f4m_1416e8ae0 {
uint8_t * FUN_1416ea530(uint8_t *, uint32_t);
void FUN_141b41e60(uint8_t *);

struct Pool_FUN_1416e8ae0 {
    uint32_t unk00;
    uint32_t count;
    uint32_t used;
    uint32_t free;
    uint8_t pad10[0x10];
    uint8_t *data;
};

static __forceinline void ClearA(Pool_FUN_1416e8ae0 *pool)
{
    uint8_t *item = pool->data;
    if (item != 0) {
        int n = pool->count;
        while (n != 0) {
            n = n - 1;
            if (*(int64_t *)(item + 0x10) != 0) {
                if (*(uint8_t **)(item + 8) != 0) {
                    FUN_1416ea530(*(uint8_t **)(item + 8), 1);
                }
                *(uint64_t *)(item + 0x10) = 0;
                FUN_141b41e60(item);
            }
            item = item + 0x18;
        }
    }
    else {
        pool->count = 0;
    }
    pool->used = pool->count;
    pool->free = pool->count;
}

static __forceinline void ClearB(Pool_FUN_1416e8ae0 *pool)
{
    if (pool->data != 0) {
        int n = pool->count;
        if (n != 0) {
            int64_t *v1 = (int64_t *)(pool->data + 0x10);
            do {
                n = n - 1;
                if (*v1 != 0) {
                    if ((uint8_t *)v1[-1] != 0) {
                        FUN_1416ea530((uint8_t *)v1[-1], 1);
                    }
                    *v1 = 0;
                }
                v1 = v1 + 3;
            } while (n != 0);
        }
    }
    else {
        pool->count = 0;
    }
    pool->used = pool->count;
    pool->free = pool->count;
}

uint64_t FUN_1416e8ae0(int64_t a1)
{
    ClearA((Pool_FUN_1416e8ae0 *)(a1 + 0x18));
    ClearB((Pool_FUN_1416e8ae0 *)(a1 + 0x48));
    return 0;
}
}   // namespace f4m_1416e8ae0

// @f4 0x1416e8bc0
namespace f4m_1416e8bc0 {
namespace BSStringPool
{
    class Entry;
}

// src: PC_PDB_2019 (BSFixedString: a pooled string, compared by its entry)
class BSFixedString
{
public:
    BSFixedString& operator=(const BSFixedString& arString);
    const char* QString() const;
    unsigned int QLength() const;
    bool operator==(const BSFixedString& arString) const { return pData == arString.pData; }

    BSStringPool::Entry* pData;   // 0x0
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiValue, unsigned int auiSeed);
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(data)[auiIndex]; }
};

// The behavior files of an animation project (its root behavior first).
typedef BSTArray<BSFixedString> BehaviorList;

namespace
{
    // src: PC_PDB_2019 (BSTHashMap<BSFixedString, BehaviorList*>: the capacity at 0x0c, the end marker at
    // 0x18, the entries at 0x28)
    class BehaviorListMap
    {
    public:
        struct Entry
        {
            BSFixedString kKey;                  // 0x00
            BehaviorList* pValue;   // 0x08
            Entry* pNext;                        // 0x10
        };

        const Entry* Find(const BSFixedString& arKey, unsigned int auiHash) const
        {
            const Entry* pFound = 0;
            if (pEntries)
            {
                const Entry* pEntry = &pEntries[auiHash & (uiCapacity - 1)];
                if (pEntry && pEntry->pNext)
                    do
                    {
                        if (pEntry->kKey == arKey)
                        {
                            pFound = pEntry;
                            break;
                        }
                        pEntry = pEntry->pNext;
                    } while (pEntry && pEntry != pEndMarker);
            }
            return pFound;
        }

        bool GetAt(const BSFixedString& arKey, BehaviorList*& arpValue) const
        {
            unsigned int uiHash;
            BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(arKey.pData), 0);
            const Entry* pEntry = Find(arKey, uiHash);
            const bool bFound = pEntry != 0;
            if (bFound)
                arpValue = pEntry->pValue;
            return bFound;
        }

        char cData00[0x0c];
        unsigned int uiCapacity;   // 0x0c
        char cData10[0x18 - 0x10];
        Entry* pEndMarker;         // 0x18
        char cData20[0x28 - 0x20];
        Entry* pEntries;           // 0x28
    };

    // src: PC_PDB_2019 (AnimationFileLookupSingletonHelper: the behavior files by project name at 0x18)
    class AnimationFileLookupSingletonHelper
    {
    public:
        bool GetProjectRootBehavior(const BSFixedString& arProject, BSFixedString& arRootBehavior);

        char cData00[0x18];
        BehaviorListMap kBehaviorsByProject;   // 0x18
    };
}

// Gives the root behavior of an animation project: the first of its behavior files.
// src: PC_PDB_2019 0x1416e8bc0
bool AnimationFileLookupSingletonHelper::GetProjectRootBehavior(const BSFixedString& arProject, BSFixedString& arRootBehavior)
{
    bool bFound = false;
    BehaviorList* pBehaviors;
    if (kBehaviorsByProject.GetAt(arProject, pBehaviors) && pBehaviors && pBehaviors->size)
    {
        arRootBehavior = (*pBehaviors)[0];
        bFound = true;
    }
    return bFound;
}
}   // namespace f4m_1416e8bc0

// @f4 0x1416e8c80
namespace f4m_1416e8c80 {
struct Arg1;
struct Object;

void FUN_141b10830(unsigned int*, unsigned __int64, unsigned int);

struct HashEntry0
{
	unsigned __int64 key;
	unsigned __int64 value;
	HashEntry0* next;
};

struct HashTable0
{
	char pad00[0xc];
	unsigned int capacity;
	char pad10[0x8];
	HashEntry0* sentinel;
	char pad20[0x8];
	HashEntry0* entries;
};

struct HashIter0
{
	HashEntry0* entry;
	bool operator!=(const HashIter0& aOther) const { return entry != aOther.entry; }
	HashEntry0* operator->() const { return entry; }
};

__forceinline HashIter0 Find(HashTable0& aTable, const unsigned __int64& arKey)
{
	unsigned int hash;
	FUN_141b10830(&hash, arKey, 0);
	HashEntry0* result = 0;
	if (aTable.entries)
	{
		HashEntry0* entry = &aTable.entries[hash & (aTable.capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == arKey)
				{
					result = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != aTable.sentinel);
		}
	}
	HashIter0 it = { result };
	return it;
}

__forceinline bool Get(HashTable0& aTable, const unsigned __int64& arKey, unsigned __int64& arValue)
{
	HashIter0 it = Find(aTable, arKey);
	HashIter0 end = { 0 };
	const bool found = it != end;
	if (found)
		arValue = it->value;
	return found;
}

struct Arg1
{
	unsigned __int64 u0;
};

#pragma pack(push, 1)
struct Object
{
	char pad00[0x18];
	HashTable0 k18;
};
#pragma pack(pop)

extern char DAT_145b03150[];

unsigned __int64 FUN_1416e8c80(Object* apThis, Arg1* apArg1)
{
	unsigned __int64 hv0;
	hv0 = 0;
	Get(apThis->k18, apArg1->u0, hv0);
	return hv0 ? hv0 : (unsigned __int64)DAT_145b03150;
}
}   // namespace f4m_1416e8c80

// @f4 0x1416e8d20
namespace f4m_1416e8d20 {
struct Entry_1416e8d20
{
    uint64_t key;                     // 0x00
    void* value;                      // 0x08
    Entry_1416e8d20* next;            // 0x10: null when the slot is empty
};

extern char DAT_145b03150[];

void FUN_141b10830(uint32_t* hash, uint64_t key, int arg) throw();

struct Table_1416e8d20
{
    uint32_t pad00;
    uint32_t capacity;                // 0x04
    uint32_t free;                    // 0x08
    uint32_t pad0c;
    Entry_1416e8d20* sentinel;        // 0x10
    uint64_t pad18;
    Entry_1416e8d20* entries;         // 0x20
};

inline Entry_1416e8d20* Find_1416e8d20(Table_1416e8d20* table, Entry_1416e8d20* entries, uint32_t hash, const uint64_t* key)
{
    Entry_1416e8d20* result = 0;
    if (entries)
    {
        Entry_1416e8d20* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == *key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}

inline bool Get_1416e8d20(Table_1416e8d20* table, const uint64_t& key, void*& out)
{
    uint32_t hash;
    FUN_141b10830(&hash, key, 0);
    Entry_1416e8d20* found = Find_1416e8d20(table, table->entries, hash, &key);
    if (found)
    {
        out = found->value;
        return true;
    }
    return false;
}

struct Owner_1416e8d20
{
    char pad00[0x50];
    Table_1416e8d20 table;            // 0x50

    void* FUN_1416e8d20(const uint64_t& key);
};

void* Owner_1416e8d20::FUN_1416e8d20(const uint64_t& key)
{
    void* value = 0;
    Get_1416e8d20(&table, key, value);
    return value ? value : DAT_145b03150;
}
}   // namespace f4m_1416e8d20

// @f4 0x1416e8dc0
namespace f4m_1416e8dc0 {
extern const unsigned char DAT_142c496c8[];  // BSTArrayBase::IAllocatorFunctor vftable  // src: PDB 1.10.155
extern const unsigned char DAT_142c4a948[];  // BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> vftable  // src: PDB 1.10.155

// src: PDB 1.10.155 - only the vtable slots this function calls are modelled.
class BSResourceNiBinaryStream {
public:
    virtual ~BSResourceNiBinaryStream() {}
    virtual operator bool();
};

// BSResourceNiBinaryStream::GetLine  // src: PDB 1.10.155
void FUN_141b93c40(BSResourceNiBinaryStream* stream, char* buffer, uint32_t size, uint32_t delimiter);

// BSStringUtilities::Rstrip  // src: PDB 1.10.155
char* FUN_141b13c20(char* text);

// BSTArrayBase::SetAllocSize  // src: PDB 1.10.155
bool FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor,
                   uint32_t uiAllocSize, uint32_t aiAllocSize, uint32_t itemSize);

// Constructs a fixed string from a C string.  // src: PDB 1.10.155
void FUN_141b41d40(void* aString, const char* aText);

// A fixed string held in one array slot.  // src: PDB 1.10.155
struct BSFixedStringSlot
{
    void* data;
};

// BSTArray<BSFixedString,BSTArrayHeapAllocator>: allocator at 0, common base at 0x10.  // src: PDB 1.10.155
struct FixedStringArray
{
    BSTArrayHeapAllocator allocator;  // 0x00
    BSTArrayBase base;                // 0x10
};

// Allocation callback passed to BSTArrayBase::AddUninitialized.  // src: PDB 1.10.155
struct HeapAllocatorFunctor
{
    const unsigned char* vftable;
    FixedStringArray* allocator;

    HeapAllocatorFunctor(FixedStringArray* a)
        : vftable(DAT_142c4a948), allocator(a) {}
};

// 'anonymous namespace'::ReadAnimiationFileData  // src: PDB 1.10.155
bool FUN_1416e8dc0(BSResourceNiBinaryStream* arGeneratorDataFile, uint32_t* arVersion,
                   FixedStringArray* arFilesInProjectA, bool* arbForSubgraph, char* aReadFilename)
{
    if (arGeneratorDataFile->operator bool())
    {
        char readData[1024];
        FUN_141b93c40(arGeneratorDataFile, readData, 0x400, 10);
        *arVersion = atoi(readData);
        if (*arVersion >= 2)
        {
            FUN_141b93c40(arGeneratorDataFile, readData, 0x400, 10);
            *arbForSubgraph = atoi(readData) > 0;
        }
        else
        {
            *arbForSubgraph = false;
        }
        if (*arVersion >= 3)
            FUN_141b93c40(arGeneratorDataFile, aReadFilename, 0x400, 10);
        FUN_141b93c40(arGeneratorDataFile, readData, 0x400, 10);
        unsigned int uiNumFiles = atoi(readData);

        {
            HeapAllocatorFunctor arFunctor(arFilesInProjectA);
            FUN_141b10f40(&arFilesInProjectA->base,
                          *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&arFunctor),
                          arFilesInProjectA->allocator.capacity, uiNumFiles, 8);
        }

        bool bResult = uiNumFiles != 0;
        if (uiNumFiles != 0)
        {
            int64_t iNumFiles = uiNumFiles;
            do
            {
                FUN_141b93c40(arGeneratorDataFile, readData, 0x400, 10);
                char* stripped = FUN_141b13c20(readData);
                HeapAllocatorFunctor functor(arFilesInProjectA);
                uint32_t index = arFilesInProjectA->base.AddUninitialized(
                    *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functor),
                    arFilesInProjectA->allocator.capacity, 8);
                functor.vftable = DAT_142c496c8;
                if (index != 0xFFFFFFFFu)
                {
                    BSFixedStringSlot* slot = reinterpret_cast<BSFixedStringSlot*>(arFilesInProjectA->allocator.data) + index;
                    if (slot != nullptr)
                        FUN_141b41d40(slot, stripped);
                }
            }
            while (--iNumFiles != 0);
            return bResult;
        }
        return bResult;
    }
    return false;
}
}   // namespace f4m_1416e8dc0
