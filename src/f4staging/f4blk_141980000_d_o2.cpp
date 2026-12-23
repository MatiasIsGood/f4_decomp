// src/f4staging/f4blk_141980000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <cstdint>

// @f4 0x14198d0e0
namespace f4m_14198d0e0 {
struct LookupResult_14198cdd0;

struct Object_14198d0e0
{
    uint8_t unk00[0x78];             
    void* linkA;                     
    uint8_t unk80[0x8];              
    void* linkB;                     
    uint8_t unk90[0x30];             
    uint64_t active;                 
};

struct ChainA_14198d0e0
{
    uint8_t unk00[0x40];             
    void* next;                      
};

struct ChainB_14198d0e0
{
    uint8_t unk00[0xb0];             
    void* next;                      
};

struct ChainC_14198d0e0
{
    uint8_t unk00[0xc0];             
    uint64_t taggedValue;            
};

struct ChainD_14198d0e0
{
    uint8_t unk00[0x20];             
    void* next;                      
};

struct ChainE_14198d0e0
{
    uint8_t unk00[0x68];             
    uint64_t taggedValue;            
};

struct EventData_14198d0e0
{
    uint64_t first;                  
    uint64_t second;                 
    uint8_t unk10[0x28];             
    uint32_t code;                   
    uint64_t third;                  
    uint8_t unk48[0x8];              
};

struct Scratch_14198d0e0
{
    uint64_t result;                 
};

void FUN_14198c940(Object_14198d0e0* source, void* argument);
void FUN_1419f82c0(EventData_14198d0e0* data, void* argument);
uint64_t* FUN_14187e160(Object_14198d0e0* source, Scratch_14198d0e0* scratch);
void FUN_1414b01c0(LookupResult_14198cdd0*);
void FUN_1419f8440(EventData_14198d0e0* data, uint32_t first, uint32_t second);

void FUN_14198d0e0(Object_14198d0e0* source, void* argument)
{
    FUN_14198c940(source, argument);
    if (source->active == 0)
        return;

    EventData_14198d0e0 data;
    FUN_1419f82c0(&data, argument);

    uint64_t first = ((ChainC_14198d0e0*)((ChainB_14198d0e0*)((ChainA_14198d0e0*)source->linkA)->next)->next)->taggedValue;
    data.first = first & ~1ULL;

    ChainE_14198d0e0* chain = (ChainE_14198d0e0*)((ChainD_14198d0e0*)source->linkB)->next;
    Scratch_14198d0e0 scratch;
    uint64_t second = chain->taggedValue;
    data.code = 0x7344ee80;
    data.second = second & ~1ULL;

    uint64_t* result = FUN_14187e160(source, &scratch);
    data.third = *result & ~1ULL;

    FUN_1414b01c0((LookupResult_14198cdd0*)&scratch);
    FUN_1419f8440(&data, 0, 0);
}
}   // namespace f4m_14198d0e0

// @f4 0x14198d1a0
namespace f4m_14198d1a0 {
class hkbContext;
class hkbEvent;
class hkbGeneratorOutput;
class hkbLuaBase {
public:
    class LuaOptions {
    public:
        const char *m_script, *m_rootPath;
        const hkbContext *m_context;
        hkbGeneratorOutput *m_output;
        const hkbEvent *m_event;
        void *m_queryInterface;
        float m_timestep;
        int m_refId;
        unsigned m_internalData;
        const char *m_callerName;
        LuaOptions(const hkbContext *);
    };
    static int callLua(const LuaOptions *, bool, bool *);
};
struct hkbCharacterStringDataX { char pad[0xc8]; hkStringPtr m_script; };
struct hkbCharacterDataX { char pad[0xb0]; hkbCharacterStringDataX *m_stringData; };
struct hkbCharacterSetupX { char pad[0x40]; hkbCharacterDataX *m_data; };
struct hkbRoot2X { char pad[0x68]; hkStringPtr m_root; };
struct hkbBehaviorGraphX { char pad[0x20]; hkbRoot2X *m_next; };
class hkbCharacter {
public:
    char pad0[0x78];
    hkbCharacterSetupX *m_setup;
    char pad1[0x8];
    hkbBehaviorGraphX *m_graph;
    char pad2[0x30];
    void *m_world;
    hkStringPtr getName() const;
    void deactivateInternal(const hkbContext *context);
};

// src: PC_PDB_2019 0x14198d1a0
void hkbCharacter::deactivateInternal(const hkbContext *context)
{
    if (m_world) {
        hkbLuaBase::LuaOptions options(context);
        options.m_script = m_setup->m_data->m_stringData->m_script.cString();
        options.m_rootPath = m_graph->m_next->m_root.cString();
        options.m_internalData = 0x7344ee80;
        options.m_callerName = getName().cString();
        hkbLuaBase::callLua(&options, false, 0);
    }
}
}   // namespace f4m_14198d1a0

// @f4 0x14198d250
namespace f4m_14198d250 {
struct Element_14198d250 {
    uint8_t unk00[0x28];
    void* unk28;             
    uint8_t unk30[0x48 - 0x30];
};

struct ElementOwner_14198d250 {
    Element_14198d250* items; 
    int32_t count;            
};

struct Checkable_14198d250 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual bool unk28();     
};

bool FUN_14198d250(ElementOwner_14198d250* owner)
{
    if (owner == 0)
        return false;

    int index = 0;
    if (owner->count > 0)
    {
        do
        {
            Checkable_14198d250* item = (Checkable_14198d250*)owner->items[index].unk28;
            if (item != 0 && item->unk28())
                return true;
            ++index;
        } while (index < owner->count);
    }
    return false;
}
}   // namespace f4m_14198d250

// @f4 0x14198d2d0
namespace f4m_14198d2d0 {
void FUN_1414b0100(void*);

void* FUN_14198d2d0(void* apArg1)
{
    FUN_1414b0100(apArg1);
    return apArg1;
}
}   // namespace f4m_14198d2d0

// @f4 0x14198d340
namespace f4m_14198d340 {
extern uint64_t FUN_1417c8ad0(uint64_t, uint64_t);
extern void FUN_1417c90b0(uint64_t, uint64_t, uint64_t);

uint64_t FUN_14198d340(uint64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint64_t value1;

  value1 = FUN_1417c8ad0((uint64_t)(argument1), (uint64_t)(argument3));
  FUN_1417c90b0((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(value1));
  return argument2;
}
}   // namespace f4m_14198d340

// @f4 0x14198d7f0
namespace f4m_14198d7f0 {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline void addReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue + 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
        }
    }

    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    __forceinline void operator=(T* e)
    {
        if (e)
        {
            e->addReference();
        }
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = e;
    }

    T* m_pntr;
};

class hkbCharacterStringData : public hkReferencedObject
{
};

class hkbCharacterData : public hkReferencedObject
{
public:
    void setStringData(hkbCharacterStringData* stringData);

    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    hkRefPtr<hkbCharacterStringData> m_stringData;
};

// src: PC_PDB_2019 0x14198d7f0
void hkbCharacterData::setStringData(hkbCharacterStringData* stringData)
{
    m_stringData = stringData;
}
}   // namespace f4m_14198d7f0

// @f4 0x14198d880
namespace f4m_14198d880 {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline void addReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue + 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
        }
    }

    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    __forceinline void operator=(T* e)
    {
        if (e)
        {
            e->addReference();
        }
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = e;
    }

    T* m_pntr;
};

class hkbMirroredSkeletonInfo : public hkReferencedObject
{
};

class hkbCharacterData : public hkReferencedObject
{
public:
    void setMirroredSkeletonInfo(hkbMirroredSkeletonInfo* mirroredSkeletonInfo);

    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    hkRefPtr<hkbMirroredSkeletonInfo> m_mirroredSkeletonInfo;
};

// src: PC_PDB_2019 0x14198d880
void hkbCharacterData::setMirroredSkeletonInfo(hkbMirroredSkeletonInfo* mirroredSkeletonInfo)
{
    m_mirroredSkeletonInfo = mirroredSkeletonInfo;
}
}   // namespace f4m_14198d880

// @f4 0x14198db90
namespace f4m_14198db90 {
struct Inner_14198db90
{
    uint8_t unk00[0x28];
    int value;                       
};

struct Outer_14198db90
{
    uint8_t unk00[0xb0];
    Inner_14198db90* inner;          
    uint8_t unk_b8[0x10];
    int limit;                       
};

int FUN_14198db90(Outer_14198db90* outer)
{
    Inner_14198db90* inner = outer->inner;
    if (inner != 0)
    {
        int result = outer->limit;
        if (inner->value < result)
            result = inner->value;
        return result;
    }
    return 0;
}
}   // namespace f4m_14198db90

// @f4 0x14198dbc0
namespace f4m_14198dbc0 {
struct hkFinishLoadedObjectFlag { int m_finishing; };
struct hkStringPtr { const char* m_stringAndFlag; };
void FUN_1414b01b0(hkStringPtr* self, hkFinishLoadedObjectFlag flag);

// src: PC_PDB_2019 0x14198dbc0 hkbCharacterData::hkbCharacterData
class hkbCharacterData {
public:
  virtual ~hkbCharacterData();
  char pad0[0x18];
  hkStringPtr m_name;               // 0x20
  char pad1[0xe4 - 0x28];
  uint16_t m_memSizeAndFlags;       // 0xe4
  hkbCharacterData(hkFinishLoadedObjectFlag flag);
};
hkbCharacterData::hkbCharacterData(hkFinishLoadedObjectFlag flag)
{
  FUN_1414b01b0(&m_name, flag);
  if (flag.m_finishing) m_memSizeAndFlags = 2;
}
}   // namespace f4m_14198dbc0

// @f4 0x14198de10
namespace f4m_14198de10 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void FUN_1414b01b0(void*);

void* FUN_14198de10(Object* apArg1)
{
    FUN_1414b01b0(&apArg1->m10);
    return apArg1;
}
}   // namespace f4m_14198de10

// @f4 0x14198de30
namespace f4m_14198de30 {
extern void FUN_1414b0100(uint64_t);

uint32_t * FUN_14198de30(uint32_t *argument1)
{
  *argument1 = 1;
  *(uint8_t *)(argument1 + 1) = 0xff;
  argument1[2] = 0x3fd9999a;
  argument1[3] = 0x3ecccccd;
  FUN_1414b0100((uint64_t)(argument1 + 4));
  *(uint8_t *)(argument1 + 6) = 0;
  *(uint64_t *)(argument1 + 8) = 0;
  return argument1;
}
}   // namespace f4m_14198de30

// @f4 0x14198de70
namespace f4m_14198de70 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void FUN_1414b01b0(void*);

void* FUN_14198de70(Object* apArg1)
{
    FUN_1414b01b0(&apArg1->m10);
    return apArg1;
}
}   // namespace f4m_14198de70

// @f4 0x14198de90
namespace f4m_14198de90 {
extern void FUN_1414b0100(uint64_t);

uint32_t * FUN_14198de90(uint32_t *argument1)
{
  *argument1 = 1;
  *(uint8_t *)(argument1 + 1) = 0xff;
  argument1[2] = 0x3fd9999a;
  argument1[3] = 0x3ecccccd;
  FUN_1414b0100((uint64_t)(argument1 + 4));
  *(uint8_t *)(argument1 + 6) = 0;
  return argument1;
}
}   // namespace f4m_14198de90

// @f4 0x14198dee0
namespace f4m_14198dee0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1414b01b0(void*);

void* FUN_14198dee0(Object* apArg1)
{
    FUN_1414b01b0(&apArg1->m8);
    return apArg1;
}
}   // namespace f4m_14198dee0

// @f4 0x14198df00
namespace f4m_14198df00 {
struct Object;

struct Object
{
    int m0; // +0x0
    int m4; // +0x4
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    unsigned char m10; // +0x10
};

void FUN_1414b0100(void*);

void* FUN_14198df00(Object* apArg1)
{
    apArg1->m0 = 0x3fd9999a;
    apArg1->m4 = 0x3ecccccd;
    FUN_1414b0100(&apArg1->m8);
    apArg1->m10 = 0;
    return apArg1;
}
}   // namespace f4m_14198df00

// @f4 0x14198df40
namespace f4m_14198df40 {
// src: PC_PDB_2019 0x140060630 (twin 0x14198df40)

struct hkMemoryAllocator_14198df40 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_14198df40 {
    uint64_t f[8];
};

template <typename T>
struct hkArray_14198df40 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14198df40*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14198df40<Elem_14198df40>;
}   // namespace f4m_14198df40

// @f4 0x14198dfa0
namespace f4m_14198dfa0 {
// src: PC_PDB_2019 0x14198dfa0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator DAT_14382a4d0;

struct Elem_14198dfa0
{
	char m_pad[6];
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x14198dfa0
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = DAT_14382a4d0;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template hkArray<Elem_14198dfa0, hkContainerHeapAllocator>::~hkArray();
}   // namespace f4m_14198dfa0
