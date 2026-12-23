// src/f4staging/f4blk_141ef0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <time.h>
#include "BSTArray.h"

// @f4 0x141ef70e0
namespace f4m_141ef70e0 {
extern "C" bool FUN_141ef6ed0(const char* s);
extern "C" int FUN_141654aa0(const char* text, int radix);
extern "C" int FUN_141654a60(const char* text, int radix);

class hkUuid
{
public:
    hkResult* setFromString(hkResult* result, const char* uuidString);
    unsigned char m_data[16];
};

// src: PC_PDB_2019 0x141ef70e0
hkResult* hkUuid::setFromString(hkResult* result, char const* uuidString)
{
    char uuidStringCopy[43];
    uint8_t uuid[16];

    if (!FUN_141ef6ed0(uuidString))
    {
        result->m_enum = HK_FAILURE;
        return result;
    }

    for (int i = 0; i < 36; ++i)
        uuidStringCopy[i] = uuidString[i];
    uuidStringCopy[42] = 0;
    uuidStringCopy[39] = 0;
    uuidStringCopy[36] = 0;
    uuidStringCopy[18] = 0;
    uuidStringCopy[13] = 0;
    uuidStringCopy[8] = 0;
    uuidStringCopy[41] = uuidStringCopy[35];
    uuidStringCopy[40] = uuidStringCopy[34];
    uuidStringCopy[38] = uuidStringCopy[33];
    uuidStringCopy[33] = 0;
    uuidStringCopy[37] = uuidStringCopy[32];
    uuidStringCopy[35] = uuidStringCopy[31];
    uuidStringCopy[34] = uuidStringCopy[30];
    uuidStringCopy[30] = 0;
    uuidStringCopy[32] = uuidStringCopy[29];
    uuidStringCopy[31] = uuidStringCopy[28];
    uuidStringCopy[29] = uuidStringCopy[27];
    uuidStringCopy[27] = 0;
    uuidStringCopy[28] = uuidStringCopy[26];
    uuidStringCopy[26] = uuidStringCopy[25];
    uuidStringCopy[25] = uuidStringCopy[24];
    uuidStringCopy[24] = 0;
    uuidStringCopy[23] = uuidStringCopy[22];
    uuidStringCopy[22] = uuidStringCopy[21];
    uuidStringCopy[21] = 0;

    *(uint32_t*)uuid = (uint32_t)FUN_141654aa0(uuidStringCopy, 16);
    *(uint16_t*)(uuid + 4) = (uint16_t)FUN_141654a60(uuidStringCopy + 9, 16);
    *(uint16_t*)(uuid + 6) = (uint16_t)FUN_141654a60(uuidStringCopy + 14, 16);
    uuid[8] = (uint8_t)FUN_141654a60(uuidStringCopy + 19, 16);
    uuid[9] = (uint8_t)FUN_141654a60(uuidStringCopy + 22, 16);
    uuid[10] = (uint8_t)FUN_141654a60(uuidStringCopy + 25, 16);
    uuid[11] = (uint8_t)FUN_141654a60(uuidStringCopy + 28, 16);
    uuid[12] = (uint8_t)FUN_141654a60(uuidStringCopy + 31, 16);
    uuid[13] = (uint8_t)FUN_141654a60(uuidStringCopy + 34, 16);
    uuid[14] = (uint8_t)FUN_141654a60(uuidStringCopy + 37, 16);
    uuid[15] = (uint8_t)FUN_141654a60(uuidStringCopy + 40, 16);

    result->m_enum = HK_SUCCESS;
    memcpy(m_data, uuid, 16);
    return result;
}
}   // namespace f4m_141ef70e0

// @f4 0x141ef72c0
namespace f4m_141ef72c0 {
// Havok 2014.1 hkUuid.h
class hkUuid
{
public:
	void setCombination(const hkUuid& uuid1, const hkUuid& uuid2);

protected:
	hkUint32 m_data[4];
};

// RFC-4122 field view of the 128 bits
struct hkUuidFields
{
	hkUint32 m_timeLow;
	hkUint16 m_timeMid;
	hkUint16 m_timeHiAndVersion;
	hkUint8 m_node[8];
};
union hkUuidView
{
	hkUint64 m_quad[2];
	hkUuidFields m_fields;
};

// src: PC_PDB_2019 0x141ef72c0
void hkUuid::setCombination(const hkUuid& uuid1, const hkUuid& uuid2)
{
	hkUuidView a = *reinterpret_cast<const hkUuidView*>(uuid1.m_data);
	hkUuidView b = *reinterpret_cast<const hkUuidView*>(uuid2.m_data);
	hkUuidView r;
	const hkUuidFields& fb = b.m_fields;
	const hkUuidFields& fa = a.m_fields;
	hkUuidFields& fr = r.m_fields;
	fr.m_timeLow = fa.m_timeLow ^ fb.m_timeLow;
	fr.m_timeMid = fa.m_timeMid ^ fb.m_timeMid;
	fr.m_timeHiAndVersion = fa.m_timeHiAndVersion ^ fb.m_timeHiAndVersion;
	for (int i = 0; i < 8; i++)
	{
		fr.m_node[i] = fa.m_node[i] ^ fb.m_node[i];
	}
	// RFC-4122 variant bits
	fr.m_node[0] = (fr.m_node[0] & 0x3f) | 0x80;
	// RFC-4122 version 4
	fr.m_timeHiAndVersion = (fr.m_timeHiAndVersion & 0x0fff) | 0x4000;
	*reinterpret_cast<hkUuidView*>(m_data) = r;
}
}   // namespace f4m_141ef72c0

// @f4 0x141ef7390
namespace f4m_141ef7390 {
// src: PC_PDB_2019 0x141ef7390
struct hkUuid {
  unsigned long long m_lo;
  unsigned long long m_hi;
  void setCombination(const hkUuid& srcUuid, const char* combineString);
};
void hkUuid::setCombination(const hkUuid& srcUuid, const char* combineString)
{
  hkUuid tmp = srcUuid;
  unsigned char* bytes = (unsigned char*)&tmp;
  int i = 0;
  while (*combineString) {
    bytes[10 + i] ^= (unsigned char)*combineString;
    combineString++;
    i = (i + 1) % 6;
  }
  *this = tmp;
}
}   // namespace f4m_141ef7390

// @f4 0x141ef7400
namespace f4m_141ef7400 {
// src: UUID format string referenced by toString.
extern const char DAT_142ea1238[];

// src: PC_PDB_2019 0x141ef7400
class hkUuid
{
public:
    const char* toString(hkStringBuf& sbuf) const;

private:
    unsigned int m_data[4];
};

// src: PC_PDB_2019 0x141ef7400
const char* hkUuid::toString(hkStringBuf& sbuf) const
{
    // src: reasoned name for the local copy of the UUID's storage.
    hkUint64 uuid[2];
    // Q14: Copy the storage in two halves before reading the text groups.
    hkMemUtil::memCpyOneAligned<sizeof(uuid), sizeof(hkUint64)>(uuid, m_data);
    // src: reasoned names for the word and byte views of the UUID.
    const uint16_t* words = reinterpret_cast<const uint16_t*>(uuid);
    const uint8_t* bytes = reinterpret_cast<const uint8_t*>(uuid);
    sbuf.printf(DAT_142ea1238, static_cast<hkUint32>(uuid[0]), words[2], words[3], bytes[8],
                bytes[9], bytes[10], bytes[11], bytes[12], bytes[13], bytes[14], bytes[15]);
    return sbuf.cString();
}
}   // namespace f4m_141ef7400

// @f4 0x141ef74d0
namespace f4m_141ef74d0 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void FUN_141ef7560(uint64_t);

void FUN_141ef74d0(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x20));
  if (value1 == 0) {
    return;
  }
  FUN_141ef7560((uint64_t)(value1));
  return;
}
}   // namespace f4m_141ef74d0

// @f4 0x141ef7560
namespace f4m_141ef7560 {
extern void* DAT_142ea11f8;
extern __time64_t (*DAT_142c17a10)(__time64_t*);
extern clock_t (*DAT_142c17c10)();

void FUN_141fd4c20(void* state);
void FUN_141fd4c90(void* state, uint32_t seed);

struct Object_141ef7560
{
    void* vtable;              
    uint32_t unk08;            
    uint32_t unk0c;            
    uint64_t state;            
};

Object_141ef7560* FUN_141ef7560(Object_141ef7560* generator)
{
    void* vtable = &DAT_142ea11f8;
    generator->unk08 = 0xffff0001;
    generator->vtable = vtable;
    FUN_141fd4c20(&generator->state);

    __time64_t seconds = DAT_142c17a10(0);
    clock_t ticks = DAT_142c17c10();
    uint32_t seed = (uint32_t)seconds ^ (uint32_t)ticks;
    FUN_141fd4c90(&generator->state, seed);

    return generator;
}
}   // namespace f4m_141ef7560

// @f4 0x141ef75c0
namespace f4m_141ef75c0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

extern unsigned char DAT_142c4a7c0[];
void FUN_141fd4c40(void*);

void* FUN_141ef75c0(Object* apArg1)
{
    FUN_141fd4c40(&apArg1->m10);
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141ef75c0

// @f4 0x141ef75f0
namespace f4m_141ef75f0 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void FUN_141ef75f0(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141ef75f0

// @f4 0x141ef7620
namespace f4m_141ef7620 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_141ef7620(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141ef7620

// @f4 0x141ef7940
namespace f4m_141ef7940 {
class hkStringBuf;
class hkResourceMap;
class hkResourceHandle;

// Havok 2014.1 hkResourceHandle.h
class hkResourceBase : public hkReferencedObject
{
public:
	enum Type
	{
		TYPE_RESOURCE,
		TYPE_CONTAINER
	};

	virtual Type getType() const = 0;
	virtual const char* getName(hkStringBuf& buffer) const = 0;
};

// Havok 2014.1 hkResourceHandle.h
class hkResourceContainer : public hkResourceBase
{
public:
	virtual Type getType() const { return TYPE_RESOURCE; }
	virtual hkResourceHandle* createResource(const char* name, void* object, const hkClass* klass) = 0;
	virtual void destroyResource(hkResourceHandle* handle) = 0;
	virtual int getNumResources() = 0;
	virtual hkResourceHandle* findResourceByName(const char* resourceName, const hkClass* klass = nullptr, const hkResourceHandle* prevObject = nullptr) const = 0;

	void findAllResourceRecursively(hkArray<hkResourceHandle*>& resourcesOut);

	virtual hkResourceContainer* getParent() = 0;
	virtual hkResourceContainer* createContainer(const char* path) = 0;
	virtual void destroyContainer(hkResourceContainer* container) = 0;
	virtual int getNumContainers() = 0;
	virtual hkResourceContainer* findContainerByName(const char* containerName, const hkResourceContainer* prevContainer = nullptr) const = 0;
};

// src: PC_PDB_2019 0x141ef7940
void hkResourceContainer::findAllResourceRecursively(hkArray<hkResourceHandle*>& resourcesOut)
{
	for (hkResourceContainer* container = findContainerByName(nullptr); container; container = findContainerByName(nullptr, container))
	{
		container->findAllResourceRecursively(resourcesOut);
	}

	for (hkResourceHandle* handle = findResourceByName(nullptr); handle; handle = findResourceByName(nullptr, nullptr, handle))
	{
		resourcesOut.pushBack(handle);
	}
}
}   // namespace f4m_141ef7940

// @f4 0x141ef7a10
namespace f4m_141ef7a10 {
class hkStringBuf;
class hkResourceMap;
class hkResourceHandle;

// Havok 2014.1 hkResourceHandle.h
class hkResourceBase : public hkReferencedObject
{
public:
	enum Type
	{
		TYPE_RESOURCE,
		TYPE_CONTAINER
	};

	virtual Type getType() const = 0;
	virtual const char* getName(hkStringBuf& buffer) const = 0;
};

// Havok 2014.1 hkResourceHandle.h
class hkResourceContainer : public hkResourceBase
{
public:
	virtual Type getType() const { return TYPE_RESOURCE; }
	virtual hkResourceHandle* createResource(const char* name, void* object, const hkClass* klass) = 0;
	virtual void destroyResource(hkResourceHandle* handle) = 0;
	virtual int getNumResources() = 0;
	virtual hkResourceHandle* findResourceByName(const char* resourceName, const hkClass* klass = nullptr, const hkResourceHandle* prevObject = nullptr) const = 0;

	void findAllContainersRecursively(hkArray<hkResourceContainer*>& resourcesOut);

	virtual hkResourceContainer* getParent() = 0;
	virtual hkResourceContainer* createContainer(const char* path) = 0;
	virtual void destroyContainer(hkResourceContainer* container) = 0;
	virtual int getNumContainers() = 0;
	virtual hkResourceContainer* findContainerByName(const char* containerName, const hkResourceContainer* prevContainer = nullptr) const = 0;
};

// src: PC_PDB_2019 0x141ef7a10
void hkResourceContainer::findAllContainersRecursively(hkArray<hkResourceContainer*>& resourcesOut)
{
	resourcesOut.pushBack(this);

	for (hkResourceContainer* container = findContainerByName(nullptr); container; container = findContainerByName(nullptr, container))
	{
		container->findAllContainersRecursively(resourcesOut);
	}
}
}   // namespace f4m_141ef7a10

// @f4 0x141ef7ab0
namespace f4m_141ef7ab0 {
struct Object_141ef7ab0
{
    uint8_t unk00[0x80];                
};

struct Request_141ef7ab0
{
    Object_141ef7ab0* buffer;           
    uint32_t count;                     
    uint32_t flags;                     
    Object_141ef7ab0 data;              
};

struct Node_141ef7ab0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void* unk28(Request_141ef7ab0* request);
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual Node_141ef7ab0* unk50();
};

struct VTable_141ef7ab0
{
    void* unk00;                        
    void* unk08;                        
    void* unk10;                        
    void* unk18;                        
    void (*unk20)(void* self, Object_141ef7ab0* buffer, uint32_t flags);  
};

struct Dispatch_141ef7ab0
{
    VTable_141ef7ab0* vtable;           
};

extern uint8_t DAT_142d38368;
extern Dispatch_141ef7ab0 DAT_14382a4c8;

void FUN_14175c4a0(void* target, void* value);

void FUN_141ef7ab0(Node_141ef7ab0* node, void* target)
{
    Node_141ef7ab0* child = node->unk50();
    if (child != 0)
        FUN_141ef7ab0(child, target);

    Request_141ef7ab0 request;
    request.buffer = &request.data;
    request.flags = 0x80000080;
    request.count = 1;
    request.data.unk00[0] = 0;

    void* result = node->unk28(&request);

    FUN_14175c4a0(target, &DAT_142d38368);
    FUN_14175c4a0(target, result);

    uint32_t flags = request.flags;
    request.count = 0;
    if ((int32_t)flags >= 0)
    {
        VTable_141ef7ab0* vtable = DAT_14382a4c8.vtable;
        vtable->unk20(&DAT_14382a4c8, request.buffer, flags & 0x3fffffff);
    }
}
}   // namespace f4m_141ef7ab0

// @f4 0x141ef7b70
namespace f4m_141ef7b70 {
class Allocator_141ef7b70 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t size);
};

struct Element_141ef7b70 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70(void* arg);
};

struct Object_141ef7b70 {
    Element_141ef7b70** data;   
    uint32_t size;              
    uint32_t capacity;          
};

extern uint8_t DAT_14382a4d0;

void FUN_141ef7940(void* source, Object_141ef7b70* array);

void FUN_141ef7b70(void* source, void* arg)
{
    Object_141ef7b70 array;
    array.data = 0;
    array.size = 0;
    array.capacity = 0x80000000;

    FUN_141ef7940(source, &array);

    for (int index = 0; index < (int)array.size; ++index) {
        Element_141ef7b70* element = array.data[index];
        element->unk70(arg);
    }

    uint32_t capacity = array.capacity;
    array.size = 0;
    if ((int)capacity >= 0) {
        Allocator_141ef7b70* allocator = reinterpret_cast<Allocator_141ef7b70*>(reinterpret_cast<uint8_t*>(&DAT_14382a4d0));
        allocator->unk20(array.data, (capacity & 0x3fffffff) * 8);
    }
}
}   // namespace f4m_141ef7b70

// @f4 0x141ef7c30
namespace f4m_141ef7c30 {
extern uint8_t DAT_142ea13e8[];
extern void FUN_1414b0100(uint64_t);

uint64_t * FUN_141ef7c30(uint64_t *argument1)
{
  *(uint32_t *)(argument1 + 1) = 0xffff0001;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ea13e8);
  argument1[2] = 0;
  FUN_1414b0100((uint64_t)(argument1 + 3));
  argument1[4] = 0;
  *(uint32_t *)(argument1 + 5) = 0;
  *(uint32_t *)((int64_t)argument1 + 0x2c) = 0x80000000;
  return argument1;
}
}   // namespace f4m_141ef7c30

// @f4 0x141ef7da0
namespace f4m_141ef7da0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkStringBuf;

class hkMemoryResourceHandle
{
public:
    uint8_t unknown008[0x10];
    uint64_t unknown018;
    virtual char const* getName(hkStringBuf& string) const;
};

char const* FUN_141ef7da0(hkMemoryResourceHandle const* object, hkStringBuf& string)
{
    uint64_t name = object->unknown018 & 0xfffffffffffffffeull;
    if (name != 0)
        return (char const*)name;
    return "null";
}
}   // namespace f4m_141ef7da0

// @f4 0x141ef7dc0
namespace f4m_141ef7dc0 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

void FUN_1414b01e0(void*);

void FUN_141ef7dc0(Object* apArg1)
{
    FUN_1414b01e0(&apArg1->m18);
}
}   // namespace f4m_141ef7dc0

// @f4 0x141ef7dd0
namespace f4m_141ef7dd0 {
// FUN_141ef7dd0: returns the 64-bit value stored at offset 0x10 of its object.
struct FUN_14231e9c0_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t FUN_141ef7dd0(FUN_14231e9c0_Object *object)
{
    return object->unk10;
}
}   // namespace f4m_141ef7dd0

// @f4 0x141ef7de0
namespace f4m_141ef7de0 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void FUN_1418e1fd0(void*);

void FUN_141ef7de0(Object* apArg1)
{
    FUN_1418e1fd0(&apArg1->m10);
}
}   // namespace f4m_141ef7de0

// @f4 0x141ef7df0
namespace f4m_141ef7df0 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void FUN_1418e1f40(void*);

void FUN_141ef7df0(Object* apArg1)
{
    FUN_1418e1f40(&apArg1->m10);
}
}   // namespace f4m_141ef7df0

// @f4 0x141ef7e00
namespace f4m_141ef7e00 {
struct PairEntryArray_141efa740;

struct PairEntry_141ef7e00
{
    uint64_t unk00;
    uint64_t unk08;
};

struct PairArray_141ef7e00
{
    PairEntry_141ef7e00* data;
    int32_t size;
    uint32_t capacityBits;
};

struct Owner_141ef7e00
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    PairArray_141ef7e00 array;
};

extern uint8_t DAT_14382a4d0;
void FUN_1414d7200(void*,PairEntryArray_141efa740*,uint32_t);
void FUN_1414b0100(void* dst);
void FUN_1414b01e0(void*,const char*);

void FUN_141ef7e00(Owner_141ef7e00* owner, const void* first, const void* second)
{
    PairArray_141ef7e00* array = &owner->array;

    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, (PairEntryArray_141efa740*)array, 0x10);

    PairEntry_141ef7e00* slot = array->data + array->size;
    if (slot != 0)
    {
        FUN_1414b0100(&slot->unk00);
        FUN_1414b0100(&slot->unk08);
    }

    PairEntry_141ef7e00* entry = array->data + array->size;
    array->size++;
    FUN_1414b01e0(&entry->unk00, (const char*)first);
    FUN_1414b01e0(&entry->unk08, (const char*)second);
}
}   // namespace f4m_141ef7e00
