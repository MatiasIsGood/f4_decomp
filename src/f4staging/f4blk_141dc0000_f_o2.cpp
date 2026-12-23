// src/f4staging/f4blk_141dc0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x141dcf0e0
namespace f4m_141dcf0e0 {
struct MessageObject_141dcf0e0 {
    uint64_t unk00;
    uint64_t unk08;
};

struct HookState_141dcf0e0 {
    void* target;
    uint32_t mode;
    void* handler;
    void* context;
};

union Storage_141dcf0e0 {
    MessageObject_141dcf0e0 object;
    HookState_141dcf0e0 state;
};

extern uint32_t DAT_142e44c60;
extern void* DAT_146565570;
extern void* DAT_146565578;
extern uint8_t DAT_141dd0be0;

void FUN_1416de070(MessageObject_141dcf0e0* obj, char* buffer, uint32_t size);
void FUN_14174d030(MessageObject_141dcf0e0* obj, uint32_t* data);
void FUN_1416ddfb0(uint32_t code, char* buffer, const char* file, uint32_t line);
void FUN_1416de130(MessageObject_141dcf0e0* obj);
void FUN_141dd0b40();
void FUN_141e1ffc0();
void FUN_141e20360();
void FUN_1418efe80(void* arg, uint32_t size, HookState_141dcf0e0 state);

void FUN_141dcf0e0(void* arg)
{
    Storage_141dcf0e0 storage;

    if (arg == 0) {
        char buffer[512];
        FUN_1416de070(&storage.object, buffer, 512);
        FUN_14174d030(&storage.object, &DAT_142e44c60);
        FUN_1416ddfb0(0x7ffecf64, buffer, "World\\hclWorld.cpp", 0x79);
        FUN_1416de130(&storage.object);
    } else {
        storage.state.mode = 2;
        storage.state.context = &DAT_141dd0be0;
        storage.state.handler = (void*)FUN_141dd0b40;
        storage.state.target = &DAT_146565570;

        DAT_146565570 = (void*)FUN_141e1ffc0;
        DAT_146565578 = (void*)FUN_141e20360;

        FUN_1418efe80(arg, 8, storage.state);
    }
}
}   // namespace f4m_141dcf0e0

// @f4 0x141dcf1c0
namespace f4m_141dcf1c0 {
class hclCollidable;
class hclAction;
class hclSimClothInstance { public: const hkArray<hclCollidable*>& getCollidables() const { return *reinterpret_cast<const hkArray<hclCollidable*>*>(reinterpret_cast<const char*>(this)+0xd0); } };
class hclClothInstance : public hkReferencedObject { public: const void* m_clothData; unsigned m_currentState; float m_stateTiming; hkArray<hclSimClothInstance*> m_simClothInstances; };
class hclWorldListener { public: virtual ~hclWorldListener(); virtual void clothInstanceAdded(hclClothInstance*)=0; virtual void clothInstanceRemoved(hclClothInstance*)=0; virtual void collidableAdded(hclCollidable*)=0; };
class hclWorld : public hkReferencedObject {
    hkArray<hclClothInstance*> m_clothInstances;
    hkArray<const hclCollidable*> m_worldCollidables;
    hkArray<const hclAction*> m_actions;
    hkArray<hclWorldListener*> m_worldListeners;
public: void addClothInstance(hclClothInstance*);
};
// src: PC_PDB_2019 0x141dcf1c0
void hclWorld::addClothInstance(hclClothInstance* clothInstance) {
    clothInstance->addReference();
    m_clothInstances.pushBack(clothInstance);
    for (int i=0;i<clothInstance->m_simClothInstances.getSize();++i) {
        const hclSimClothInstance* sim=clothInstance->m_simClothInstances[i];
        for (int j=0;j<sim->getCollidables().getSize();++j)
            for (int k=0;k<m_worldListeners.getSize();++k)
                m_worldListeners[k]->collidableAdded(sim->getCollidables()[j]);
    }
    for (int i=0;i<m_worldListeners.getSize();++i)
        m_worldListeners[i]->clothInstanceAdded(clothInstance);
}
}   // namespace f4m_141dcf1c0

// @f4 0x141dcf340
namespace f4m_141dcf340 {
class hclClothData;
class hclCollidable;
class hclAction;
class hclBuffer;
class hclTransformSet;

class hclSimClothInstance : public hkReferencedObject
{
public:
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
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    hkArray<const hclCollidable*, hkContainerHeapAllocator> m_collidables;  // +0xd0
};

class hclClothInstance : public hkReferencedObject
{
public:
    const hclClothData* m_clothData;
    hkUint32 m_currentState;
    hkReal m_stateTiming;
    hkArray<hclSimClothInstance*, hkContainerHeapAllocator> m_simClothInstances;
    hkArray<hclBuffer*, hkContainerHeapAllocator> m_buffers;
    hkArray<hclTransformSet*, hkContainerHeapAllocator> m_transformSets;
    hkArray<const hclAction*, hkContainerHeapAllocator> m_actions;
};

class hclWorldListener
{
public:
    virtual ~hclWorldListener();
    virtual void clothInstanceAddedCallback(hclClothInstance* clothInstance);
    virtual void clothInstanceRemovedCallback(hclClothInstance* clothInstance);
    virtual void collidableAddedCallback(const hclCollidable* collidable);
    virtual void collidableRemovedCallback(const hclCollidable* collidable);
};

class hclWorld : public hkReferencedObject
{
public:
    void removeClothInstance(hclClothInstance* clothInstance);

    hkArray<hclClothInstance*, hkContainerHeapAllocator> m_clothInstances;
    hkArray<const hclCollidable*, hkContainerHeapAllocator> m_worldCollidables;
    hkArray<const hclAction*, hkContainerHeapAllocator> m_actions;
    hkArray<hclWorldListener*, hkContainerHeapAllocator> m_worldListeners;
};

// src: PC_PDB_2019 0x141dcf340
void hclWorld::removeClothInstance(hclClothInstance* clothInstance)
{
    const int index = m_clothInstances.indexOf(clothInstance);
    m_clothInstances.removeAt(index);

    for (int i = 0; i < m_worldListeners.getSize(); i++)
    {
        m_worldListeners[i]->clothInstanceRemovedCallback(clothInstance);
    }

    for (int s = 0; s < clothInstance->m_simClothInstances.getSize(); s++)
    {
        hclSimClothInstance* simClothInstance = clothInstance->m_simClothInstances[s];
        for (int c = 0; c < simClothInstance->m_collidables.getSize(); c++)
        {
            for (int i = 0; i < m_worldListeners.getSize(); i++)
            {
                m_worldListeners[i]->collidableRemovedCallback(simClothInstance->m_collidables[c]);
            }
        }
    }

    clothInstance->removeReference();
}
}   // namespace f4m_141dcf340

// @f4 0x141dcf4f0
namespace f4m_141dcf4f0 {
// Havok's reference-counted base: the reference count in the low 16 bits, the memory size in the high 16 bits.
class hkReferencedObject
{
public:
	virtual ~hkReferencedObject();

	uint16_t getMemorySizeAndFlags() const { return m_memSizeAndFlags; }

	void addReference() const
	{
		if (getMemorySizeAndFlags() != 0) {
			long oldValue;
			long newValue;
			do {
				oldValue = m_memSizeAndRefCount;
				newValue = (oldValue & 0xFFFF0000) | ((oldValue + 1) & 0xFFFF);
			} while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
		}
	}

	union {
		mutable volatile long m_memSizeAndRefCount;  // 08
		struct {
			uint16_t m_referenceCount;   // 08
			uint16_t m_memSizeAndFlags;  // 0A
		};
	};
};

struct hkContainerHeapAllocator;
extern hkContainerHeapAllocator DAT_14382a4d0;
void FUN_1414d7200(hkContainerHeapAllocator* a_allocator, void* a_array, int a_elementSize);

// Havok's dynamic array.
template <class T>
struct hkArray
{
	enum { CAPACITY_MASK = 0x3FFFFFFF };

	int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

	int indexOf(const T& a_value) const
	{
		for (int i = 0; i < m_size; ++i) {
			if (m_data[i] == a_value) {
				return i;
			}
		}
		return -1;
	}

	void pushBack(const T& a_value)
	{
		if (m_size == getCapacity()) {
			FUN_1414d7200(&DAT_14382a4d0, this, sizeof(T));
		}
		m_data[m_size] = a_value;
		m_size++;
	}

	T* m_data;               // 00
	int m_size;              // 08
	int m_capacityAndFlags;  // 0C
};

class hkObjectListener
{
public:
	virtual ~hkObjectListener();
	virtual void unk08();
	virtual void unk10();
	virtual void objectAdded(hkReferencedObject* a_object);
};

class hkObjectSet
{
public:
	virtual ~hkObjectSet();

	void FUN_141dcf4f0(hkReferencedObject* a_object);

	uint64_t unk08;                         // 08
	uint64_t unk10;                         // 10
	uint64_t unk18;                         // 18
	hkArray<hkReferencedObject*> m_objects;  // 20
	uint64_t unk30;                         // 30
	uint64_t unk38;                         // 38
	hkArray<hkObjectListener*> m_listeners;  // 40
};

void hkObjectSet::FUN_141dcf4f0(hkReferencedObject* a_object)
{
	if (m_objects.indexOf(a_object) >= 0) {
		return;
	}
	a_object->addReference();
	m_objects.pushBack(a_object);
	for (int i = 0; i < m_listeners.m_size; ++i) {
		m_listeners.m_data[i]->objectAdded(a_object);
	}
}
}   // namespace f4m_141dcf4f0

// @f4 0x141dcf5e0
namespace f4m_141dcf5e0 {
// A reference-counted object: the word at 08 holds the reference count (low half) and the memory size (high half);
// objects with no memory size are not counted.
struct CountedEntry {
    virtual ~CountedEntry();
    virtual void unk08();
    virtual void unk10();
    virtual void DeleteThis();  // 18

    union RefWord {
        uint32_t raw;
        struct {
            uint32_t referenceCount : 16;
            uint32_t memSize : 16;
        } bits;
    };

    void RemoveReference()
    {
        if (refWord.bits.memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = static_cast<long>(refWord.raw);
                RefWord word;
                word.raw = static_cast<uint32_t>(oldValue);
                word.bits.referenceCount = word.bits.referenceCount - 1;
                newValue = static_cast<long>(word.raw);
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&refWord.raw), newValue, oldValue) != oldValue);
            if (static_cast<uint16_t>(newValue) == 0) {
                DeleteThis();
            }
        }
    }

    RefWord refWord;  // 08
};

// Told about every entry its owner drops.
struct EntryListener {
    virtual ~EntryListener();
    virtual void unk08();
    virtual void unk10();
    virtual void OnEntryAdded(CountedEntry* entry);    // 18
    virtual void OnEntryRemoved(CountedEntry* entry);  // 20
};

// A growable array: data, size, and the capacity with two flag bits on top.
template <typename T>
struct PointerArray {
    T* data;                   // 00
    int32_t size;              // 08
    int32_t capacityAndFlags;  // 0C

    int32_t IndexOf(const T& item, int32_t start = 0, int32_t end = -1) const
    {
        if (end < 0) {
            end = size;
        }
        for (int32_t i = start; i < end; ++i) {
            if (data[i] == item) {
                return i;
            }
        }
        return -1;
    }

    // Removes the element at index; the last element takes its place.
    void RemoveAt(int32_t index)
    {
        --size;
        if (size != index) {
            CopyOne(data + index, data + size);
        }
    }

    static void CopyOne(void* dst, const void* src)
    {
        const uint64_t* from = static_cast<const uint64_t*>(src);
        uint64_t* to = static_cast<uint64_t*>(dst);
        for (int32_t i = 0; i < 1; ++i) {
            to[i] = from[i];
        }
    }
};

struct EntryOwner {
    void* unk00;                            // 00
    void* unk08;                            // 08
    void* unk10;                            // 10
    void* unk18;                            // 18
    PointerArray<CountedEntry*> entries;    // 20
    void* unk30;                            // 30
    void* unk38;                            // 38
    PointerArray<EntryListener*> listeners; // 40

    void FUN_141dcf5e0(CountedEntry* entry);
};

// Drops the entry (the last one takes its slot), tells every listener, then releases the owner's reference.
void EntryOwner::FUN_141dcf5e0(CountedEntry* entry)
{
    int32_t index = entries.IndexOf(entry);
    if (index >= 0) {
        entries.RemoveAt(index);
        for (int32_t i = 0; i < listeners.size; ++i) {
            listeners.data[i]->OnEntryRemoved(entry);
        }
        entry->RemoveReference();
    }
}
}   // namespace f4m_141dcf5e0

// @f4 0x141dcf6e0
namespace f4m_141dcf6e0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8;
    uint8_t pad10[0x8];
    void* m18;
};

struct Object2
{
    const char* m0;
    int m8;
    uint8_t padc[0x4];
    unsigned char m10;
};

struct Object3
{
    uint8_t pad0[0x40];
    void* m40;
    int m48;
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void* vf5(void*, float);
};

extern int DAT_145b02f18;
extern unsigned char DAT_142c630d0[];
extern unsigned char DAT_142e44ce8[];
extern unsigned char DAT_142e44d00[];
extern unsigned char DAT_142e44d20[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

void FUN_141dd0400(Object3*, void*, int);
void FUN_141dd0700(Object3*, void*, float, bool, void*, void*);

void FUN_141dcf6e0(Object3* apArg1, void* apArg2, int apArg3, float apArg4, void* apArg5, void* apArg6)
{
    Object* result = (Object*)TlsGetValue((unsigned long)DAT_145b02f18);
    if ((void*)result->m8 < (void*)result->m18)
    {
        Object2* value2 = result->m8;
        (&value2->m0)[0] = (const char*)DAT_142e44ce8;
        (&value2->m8)[0] = (int)__rdtsc();
        result->m8 = (Object2*)&value2->m10;
    }
    FUN_141dd0400(apArg1, apArg5, apArg3);
    Object* result3 = (Object*)TlsGetValue((unsigned long)DAT_145b02f18);
    if ((void*)result3->m8 < (void*)result3->m18)
    {
        Object2* value5 = result3->m8;
        (&value5->m0)[0] = (const char*)DAT_142e44d00;
        (&value5->m8)[0] = (int)__rdtsc();
        result3->m8 = (Object2*)&value5->m10;
    }
    int i = 0;
    if (apArg1->m48 > i)
    {
        uint8_t* offset = 0;
        do
        {
            Object4* sub = (Object4*)(*(void**)((uint8_t*)apArg1->m40 + (uint64_t)(intptr_t)offset));
            sub->vf5(apArg1, apArg4);
            offset = offset + 8;
            i = i + 1;
        } while (i < apArg1->m48);
    }
    Object* result5 = (Object*)TlsGetValue((unsigned long)DAT_145b02f18);
    const char* et = (const char*)DAT_142c630d0;
    if ((void*)result5->m8 < (void*)result5->m18)
    {
        Object2* value12 = result5->m8;
        (&value12->m0)[0] = et;
        (&value12->m8)[0] = (int)__rdtsc();
        result5->m8 = (Object2*)&value12->m10;
    }
    Object* result6 = (Object*)TlsGetValue((unsigned long)DAT_145b02f18);
    if ((void*)result6->m8 < (void*)result6->m18)
    {
        Object2* value14 = result6->m8;
        (&value14->m0)[0] = (const char*)DAT_142e44d20;
        (&value14->m8)[0] = (int)__rdtsc();
        result6->m8 = (Object2*)&value14->m10;
    }
    FUN_141dd0700(apArg1, apArg2, apArg4, false, apArg5, apArg6);
    Object* result7 = (Object*)TlsGetValue((unsigned long)DAT_145b02f18);
    if ((void*)result7->m8 < (void*)result7->m18)
    {
        Object2* value16 = result7->m8;
        (&value16->m0)[0] = et;
        (&value16->m8)[0] = (int)__rdtsc();
        result7->m8 = (Object2*)&value16->m10;
    }
    Object* result8 = (Object*)TlsGetValue((unsigned long)DAT_145b02f18);
    if ((void*)result8->m8 < (void*)result8->m18)
    {
        Object2* value18 = result8->m8;
        (&value18->m0)[0] = et;
        (&value18->m8)[0] = (int)__rdtsc();
        result8->m8 = (Object2*)&value18->m10;
    }
}
}   // namespace f4m_141dcf6e0

// @f4 0x141dcf8e0
namespace f4m_141dcf8e0 {
extern "C" {
extern uint32_t DAT_145b02f18;
extern const char DAT_142c630d0[];
extern const char DAT_142e44ce8[];
extern const char DAT_142e44d00[];
extern const char DAT_142e44d20[];
extern void* (*DAT_142c175d0)(uint32_t index);
}

struct TraceEntry_141dcf8e0
{
    const char* name;             
    uint32_t stamp;               
};

struct TraceBuffer_141dcf8e0
{
    void* unk00;                  
    TraceEntry_141dcf8e0* cursor; 
    void* unk10;                  
    TraceEntry_141dcf8e0* limit;  
};

static inline void AddTrace_141dcf8e0(const char* name)
{
    TraceBuffer_141dcf8e0* buffer = (TraceBuffer_141dcf8e0*)DAT_142c175d0(DAT_145b02f18);
    TraceEntry_141dcf8e0* entry = buffer->cursor;
    if (entry < buffer->limit)
    {
        entry->name = name;
        entry->stamp = (uint32_t)__rdtsc();
        buffer->cursor = entry + 1;
    }
}

static inline void AddTraceMid_141dcf8e0(const char* name)
{
    TraceBuffer_141dcf8e0* buffer = (TraceBuffer_141dcf8e0*)DAT_142c175d0(DAT_145b02f18);
    TraceEntry_141dcf8e0* entry = buffer->cursor;
    if (entry < buffer->limit)
    {
        entry->name = name;
        uint32_t stamp = (uint32_t)__rdtsc();
        entry->stamp = stamp;
        buffer->cursor = entry + 1;
    }
}

struct HclWorld_141dcf8e0;

struct Job_141dcf8e0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28(HclWorld_141dcf8e0* world, float value);
};

struct HclWorld_141dcf8e0
{
    uint8_t unk00[0x40];          
    Job_141dcf8e0** jobs;         
    int32_t jobCount;             
};

extern "C" void FUN_141dd0400(HclWorld_141dcf8e0* world, void* context, int32_t count);
extern "C" void FUN_141dd0700(HclWorld_141dcf8e0* world, void* queue, float value, bool flag, void* context, void* array);

void FUN_141dcf8e0(HclWorld_141dcf8e0* world, void* queue, int32_t count, float value, void* context)
{
    AddTrace_141dcf8e0(DAT_142e44ce8);
    FUN_141dd0400(world, context, count);
    AddTrace_141dcf8e0(DAT_142e44d00);

    for (int32_t i = 0; i < world->jobCount; ++i)
        world->jobs[i]->unk28(world, value);

    const char* repeatedName = DAT_142c630d0;
    AddTraceMid_141dcf8e0(repeatedName);
    AddTrace_141dcf8e0(DAT_142e44d20);
    FUN_141dd0700(world, queue, value, true, context, 0);
    AddTrace_141dcf8e0(repeatedName);
    AddTrace_141dcf8e0(repeatedName);
}
}   // namespace f4m_141dcf8e0

// @f4 0x141dcfae0
namespace f4m_141dcfae0 {
// Steps every cloth instance of the world on the calling thread: pre-simulate callbacks, then for each instance
// whose current state has operators, run the pre-execute step, every operator and the post-execute step, with
// Havok timer marks around each phase; finishes with the post-simulate callback.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long DAT_145b02f18;     // thread slot of the monitor stream
extern const char DAT_142e3d85c[];      // timer label of the per-instance begin mark
extern const char DAT_142c630d0[];      // timer end label

struct TimerEvent
{
    const char* label;
    uint32_t cycle;

    void SetTime() { cycle = static_cast<uint32_t>(__rdtsc()); }
};

struct ObjectTimerEvent : TimerEvent
{
    uintptr_t object;
};

struct MonitorStream
{
    char* start;
    char* next;
    char* end;
    char* limit;

    bool MemoryAvailable() const { return next < limit; }
    char* GetEnd() const { return next; }
    void SetEnd(char* position) { next = position; }

    static MonitorStream* Get() { return static_cast<MonitorStream*>(TlsGetValue(DAT_145b02f18)); }

    void Mark(const char* label)
    {
        if (MemoryAvailable()) {
            TimerEvent* event = reinterpret_cast<TimerEvent*>(GetEnd());
            event->label = label;
            event->SetTime();
            SetEnd(reinterpret_cast<char*>(event + 1));
        }
    }
};

struct hclOperator;
struct hclWorld;
struct hclClothInstance;

struct hclClothState
{
    char data00[0x18];
    int32_t* operatorIndices;   // 0x18
    int32_t operatorCount;      // 0x20
};

struct hclClothData
{
    char data00[0x10];
    uintptr_t name;             // 0x10 string pointer, low bit flags ownership
    char data18[0x30];
    hclOperator** operators;    // 0x48
    int32_t operatorCount;      // 0x50
    hclClothState** states;     // 0x58
};

struct hclOperatorExecutionData
{
    float timestep;                 // 0x00
    hclWorld* world;                // 0x08
    hclClothInstance* instance;     // 0x10
    void* buffer;                   // 0x18
    bool simulateOnly;              // 0x20
    int32_t operatorOffset;         // 0x24
};

struct hclOperatorDispatcher
{
    static void FUN_141dd9500(const hclOperator* op, const hclOperatorExecutionData& data);
};

struct hclClothInstance
{
    void* vtable;                   // 0x00
    uint64_t data08;                // 0x08
    hclClothData* clothData;        // 0x10
    int32_t currentState;           // 0x18

    void FUN_141ddcd00(hclOperatorExecutionData& data);   // pre-execute
    void FUN_141ddd090(hclOperatorExecutionData& data);   // post-execute
};

struct hclWorldStepListener
{
    virtual ~hclWorldStepListener();
    virtual void Unused08();
    virtual void Unused10();
    virtual void Unused18();
    virtual void Unused20();
    virtual void PreSimulate(hclWorld* world, float timestep);
};

struct hclWorld
{
    void* vtable;                           // 0x00
    uint64_t data08;                        // 0x08
    hclClothInstance** instances;           // 0x10
    int32_t instanceCount;                  // 0x18
    char data1c[0x24];
    hclWorldStepListener** listeners;       // 0x40
    int32_t listenerCount;                  // 0x48
    char data4c[0x4d];
    bool simulateOnly;                      // 0x99

    void FUN_141dd0400(void* buffer, int32_t threadCount);   // allocate buffers
    void* FUN_141dd02c0();                                  // next available buffer
    void FUN_141dd0240(float timestep);                     // fire post-simulate callback
    void FUN_141dcfae0(float timestep, void* buffer);
};

void hclWorld::FUN_141dcfae0(float timestep, void* buffer)
{
    FUN_141dd0400(buffer, 1);
    for (int32_t i = 0; i < listenerCount; ++i)
        listeners[i]->PreSimulate(this, timestep);

    const int32_t count = instanceCount;
    for (int64_t index = 0; index < count; ++index) {
        hclClothInstance* instance = instances[index];
        if (instance->clothData->states[instance->currentState]->operatorCount == 0)
            continue;

        hclOperatorExecutionData data;
        data.timestep = timestep;
        data.operatorOffset = 0;
        data.instance = instance;
        data.world = this;
        data.buffer = FUN_141dd02c0();
        data.simulateOnly = simulateOnly;

        hclClothData* cloth = instance->clothData;
        const hclClothState* state = cloth->states[instance->currentState];
        if (MonitorStream::Get()->MemoryAvailable()) {
            ObjectTimerEvent* event = reinterpret_cast<ObjectTimerEvent*>(MonitorStream::Get()->GetEnd());
            event->label = DAT_142e3d85c;
            event->object = instance->clothData->name & ~static_cast<uintptr_t>(1);
            const uint64_t ticks = __rdtsc();
            const unsigned long slot = DAT_145b02f18;
            event->cycle = static_cast<uint32_t>(ticks);
            static_cast<MonitorStream*>(TlsGetValue(slot))->SetEnd(reinterpret_cast<char*>(event + 1));
        }
        instance->FUN_141ddcd00(data);

        MonitorStream::Get()->Mark("TtExecute Operators");
        for (int32_t op = 0; op < state->operatorCount; ++op)
            hclOperatorDispatcher::FUN_141dd9500(cloth->operators[state->operatorIndices[op]], data);
        MonitorStream* stream = MonitorStream::Get();
        if (stream->MemoryAvailable()) {
            TimerEvent* event = reinterpret_cast<TimerEvent*>(stream->GetEnd());
            event->label = DAT_142c630d0;
            const uint32_t cycle = static_cast<uint32_t>(__rdtsc());
            stream->SetEnd(reinterpret_cast<char*>(event + 1));
            event->cycle = cycle;
        }

        instance->FUN_141ddd090(data);
        MonitorStream::Get()->Mark(DAT_142c630d0);
    }
    return FUN_141dd0240(timestep);
}
}   // namespace f4m_141dcfae0

// @f4 0x141dcfd70
namespace f4m_141dcfd70 {
void FUN_141dcf6e0();

void FUN_141dcfd70(void)
{
    FUN_141dcf6e0();
    return;
}
}   // namespace f4m_141dcfd70

// @f4 0x141dcfd80
namespace f4m_141dcfd80 {
void FUN_141dd0240();

void FUN_141dcfd80(void)
{
    FUN_141dd0240();
    return;
}
}   // namespace f4m_141dcfd80

// @f4 0x141dcfd90
namespace f4m_141dcfd90 {
// The cloth world.  src: Havok (hclWorld)
class hclWorld {
public:
    int calcStepBufferSize(int numThreads);

    // hclWorld::_calcBufferStrategy  // src: modding community (Buffout 4 PDB)
    void FUN_141dd0940(int numThreads, bool& singleBuffer, uint32_t& bufferSize);
};

// The buffer size a step needs.  src: modding community (Buffout 4 PDB, name); body src: reasoned
int hclWorld::calcStepBufferSize(int numThreads)
{
    bool singleBuffer;
    uint32_t bufferSize;
    FUN_141dd0940(numThreads, singleBuffer, bufferSize);
    return bufferSize;
}
}   // namespace f4m_141dcfd90

// @f4 0x141dcfdc0
namespace f4m_141dcfdc0 {
struct PushArray {
    void** data;
    int32_t count;
    uint32_t capacity;
};

struct Owner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    PushArray arr;
};

extern "C" void FUN_1414d7200(void* a, void* b, uint32_t c);
extern "C" char DAT_14382a4d0;

void FUN_141dcfdc0(Owner* self, void* value) {
    PushArray* arr = &self->arr;
    if (arr->count == (int32_t)(arr->capacity & 0x3fffffff)) {
        FUN_1414d7200(&DAT_14382a4d0, arr, 8);
    }
    arr->data[arr->count] = value;
    ++arr->count;
}
}   // namespace f4m_141dcfdc0

// @f4 0x141dcfec0
namespace f4m_141dcfec0 {
extern "C" void FUN_1414d7200(void* aTable, void* aSelf, unsigned int aStride);
extern "C" char DAT_14382a4d0[];

// A key object with a 16-bit reference count beside a flag word.
// src: reasoned name
struct Entry
{
    char pad0[8];
    volatile long m_uiRefAndFlags;  // +0x08 (low 16 bits are the count)
};

// A counted array of entries.  src: reasoned name
struct EntryArray
{
    Entry** m_pData;            // +0x00
    int m_iCount;               // +0x08
    unsigned int m_uiCapacity;  // +0x0C (low 30 bits are the capacity)
};

// The owner of the array.  src: reasoned name
struct ArrayOwner
{
    char pad0[0x30];
    EntryArray m_array;  // +0x30
};

// Raises the low 16-bit count without touching the flag half.
// src: reasoned name
static __forceinline void AddRef16(volatile long* aValue)
{
    long oldValue;
    long newValue;
    do {
        oldValue = *aValue;
        newValue = (oldValue + 1) ^ oldValue;
        newValue = (newValue & 0xFFFF) ^ oldValue;
    } while (_InterlockedCompareExchange(aValue, newValue, oldValue) != oldValue);
}

// Keeps the entry alive and appends it to the owner's array.
// src: reasoned name
void FUN_141dcfec0(ArrayOwner* self, Entry* aEntry)
{
    if (*(unsigned short*)((char*)aEntry + 0x0A) != 0)
        AddRef16(&aEntry->m_uiRefAndFlags);

    EntryArray* array = &self->m_array;
    if (array->m_iCount == (int)(array->m_uiCapacity & 0x3FFFFFFF))
        FUN_1414d7200(DAT_14382a4d0, array, 8);
    array->m_pData[array->m_iCount] = aEntry;
    ++array->m_iCount;
}
}   // namespace f4m_141dcfec0
