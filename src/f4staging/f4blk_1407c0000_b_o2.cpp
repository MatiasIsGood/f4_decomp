// src/f4staging/f4blk_1407c0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1407cb050
namespace f4m_1407cb050 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1407cb050(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407cb050

// @f4 0x1407cb120
namespace f4m_1407cb120 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1407cb120(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1407cb120

// @f4 0x1407cb140
namespace f4m_1407cb140 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1407cb140(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1407cb140

// @f4 0x1407cb170
namespace f4m_1407cb170 {
void FUN_141cc5a20(unsigned __int64, unsigned __int64, unsigned int);

unsigned __int64 FUN_1407cb170(unsigned __int64 auiArg0, unsigned __int64 auiArg1)
{
	FUN_141cc5a20(auiArg0 + 8, auiArg1, 2);
	return auiArg0;
}
}   // namespace f4m_1407cb170

// @f4 0x1407cb1a0
namespace f4m_1407cb1a0 {
void* FUN_1407cb1a0(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_1407cb1a0

// @f4 0x1407cb1b0
namespace f4m_1407cb1b0 {
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

// MemoryManager's singleton allocator block and its initialization fence. // src: PDB 1.10.155
extern void FUN_141b0f450(unsigned char* aBuffer, unsigned* apFence);                  // MemoryManager::UpdateInitState
extern void* FUN_141b0efd0(void* aPool, unsigned aBytes, unsigned aFlags, bool aZero); // MemoryManager::Allocate
extern void* FUN_1407cb620(void* apDest, void* apSource);                             // BSBitField copy constructor

struct BSBitField; // BSBitField<BSBitFieldHeapAllocator> // src: PDB 1.10.155

struct BGSTerrainVisibilityData // src: PDB 1.10.155
{
    BSBitField* pVisData;
};

// BGSTerrainVisibilityData::BGSTerrainVisibilityData // src: PDB 1.10.155
BGSTerrainVisibilityData* FUN_1407cb1b0(BGSTerrainVisibilityData* apThis,
                                       BGSTerrainVisibilityData* apVisibilityData)
{
    if (apVisibilityData == nullptr || apVisibilityData->pVisData == nullptr)
    {
        *apThis = BGSTerrainVisibilityData();
        return apThis;
    }
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

    BSBitField* allocated = (BSBitField*)FUN_141b0efd0(DAT_1438cc980, 0x18, 0, false);
    apThis->pVisData = allocated
        ? (BSBitField*)FUN_1407cb620(allocated, apVisibilityData->pVisData)
        : allocated;
    return apThis;
}
}   // namespace f4m_1407cb1b0

// @f4 0x1407cb250
namespace f4m_1407cb250 {
// src: reasoned name
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980[];
extern "C" void FUN_141b0f450(void* manager, uint32_t* state);

// The heap-backed array that is released here.  src: reasoned name
struct HeapArray {
    BSTArrayHeapAllocator allocator;  // +0x00
    BSTArrayBase base;                // +0x10
};

// The owner of the optional array.  src: reasoned name
struct ArrayOwner {
    HeapArray* array;   // +0x00
};

// Frees the owner's array and its storage.
void FUN_1407cb250(ArrayOwner* self)
{
    HeapArray* array = self->array;
    if (array == NULL)
        return;

    if (array->base.size > 1) {
        void* data = array->allocator.data;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)DAT_1438cc980)->Deallocate(data, false);
        memset(&array->allocator, 0, sizeof(array->allocator));
    }

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    ((MemoryManager*)DAT_1438cc980)->Deallocate(array, false);
}
}   // namespace f4m_1407cb250

// @f4 0x1407cb2f0
namespace f4m_1407cb2f0 {
class BGSTerrainManager;
class BGSTerrainChunk;
class BGSDistantObjectBlock;
class BGSDistantTreeBlock;
namespace BGSBtrDB { struct DBTraits; }
namespace BGSBtoDB { struct DBTraits; }
namespace BGSBttDB { struct DBTraits; }

namespace BSResource {
template <class Traits> class EntryDB;
template <class Traits, class DB> struct EntryDBTraits { struct CArgs; };
template <class Resource, class Args> class Entry;
template <class EntryType, class DB> class RHandleType {
    EntryType* entry;
};
}

template <class Resource, class Traits> struct TerrainResource {
    typedef BSResource::EntryDB<Traits> DB;
    typedef typename BSResource::EntryDBTraits<Traits, DB>::CArgs Args;
    typedef BSResource::RHandleType<BSResource::Entry<Resource*, Args>, DB> Handle;
};
typedef TerrainResource<BGSTerrainChunk, BGSBtrDB::DBTraits>::Handle TerrainHandle;
typedef TerrainResource<BGSDistantObjectBlock, BGSBtoDB::DBTraits>::Handle ObjectHandle;
typedef TerrainResource<BGSDistantTreeBlock, BGSBttDB::DBTraits>::Handle TreeHandle;

class BGSTerrainNode {
public:
    enum NodeState {
        TerrainUnloaded = 0x2, TerrainAttached = 0x4,
        ObjectsUnloaded = 0x20, ObjectsAttached = 0x80, ObjectsMapOnly = 0x100
    };

    BGSTerrainManager* manager;
    TerrainHandle terrain;
    ObjectHandle objects;
    TreeHandle trees;
    TerrainHandle mapTerrain;
    ObjectHandle mapObjects;
    BGSTerrainNode* children;
    BGSTerrainNode* parent;
    unsigned int state;
    unsigned int visibilityIndex;
    short cellX;
    short cellY;
    float fade;

    BGSTerrainNode* GetChild(unsigned int index) const {
        return children ? &children[index] : 0;
    }
    bool HasState(NodeState flag) const { return (state & flag) != 0; }
};

class BSBitFieldHeapAllocator {
    unsigned int* allocation;
};

template <class Allocator> class BSBitField : private Allocator {
    union {
        unsigned int localWord;
        unsigned int* words;
    };
    unsigned int wordCount;
    unsigned int GetWord(unsigned int index) const {
        if (index < wordCount) {
            if (wordCount == 1)
                return localWord;
            return words[index];
        }
        return 0;
    }
public:
    bool Test(unsigned int index) const {
        unsigned int word = index / 32;
        unsigned int bit = index % 32;
        return (GetWord(word) & (1u << bit)) != 0;
    }
};

class BGSTerrainVisibilityData {
    BSBitField<BSBitFieldHeapAllocator>* visibleNodes;
public:
    bool QVisible(BGSTerrainNode* node) const;
};

// src: PC_PDB_2019 0x1407cb2f0
bool BGSTerrainVisibilityData::QVisible(BGSTerrainNode* node) const {
    if (visibleNodes)
        return visibleNodes->Test(node->visibilityIndex);
    return true;
}
}   // namespace f4m_1407cb2f0

// @f4 0x1407cb350
namespace f4m_1407cb350 {
struct BSBitField_1407cb350 {
    uint64_t unk00;
    union {
        uint32_t uiSingle;
        uint32_t* puiData;
    };
    uint32_t uiSize;
};

class BGSTerrainVisibilityData_1407cb350 {
public:
    void FUN_1407cb350(void* apNode, bool abVisible);
    BSBitField_1407cb350* pVisData;
};

void BGSTerrainVisibilityData_1407cb350::FUN_1407cb350(void* apNode, bool abVisible)
{
    BSBitField_1407cb350* vis = pVisData;
    if (vis) {
        uint32_t nodeID = *(uint32_t*)((char*)apNode + 0x44);
        uint32_t index = nodeID >> 5;
        uint32_t bit = nodeID & 0x1f;
        if (index < vis->uiSize) {
            uint32_t* bits;
            if (vis->uiSize == 1) {
                bits = &vis->uiSingle;
            } else {
                bits = &vis->puiData[index];
            }
            if (abVisible) {
                *bits |= 1u << bit;
            } else {
                *bits &= ~(1u << bit);
            }
        }
    }
}
}   // namespace f4m_1407cb350

// @f4 0x1407cb4a0
namespace f4m_1407cb4a0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1407cb4a0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407cb4a0

// @f4 0x1407cb590
namespace f4m_1407cb590 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1407cb590(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1407cb590

// @f4 0x1407cb5b0
namespace f4m_1407cb5b0 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1407cb5b0(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1407cb5b0

// @f4 0x1407cb620
namespace f4m_1407cb620 {
struct ArrayCopy_1407cb620 {
    void* unk00;                      
    union {
        void* data;                   
        uint32_t inlineValue;         
    };
    uint32_t count;                   
};

void FUN_1407cb820(ArrayCopy_1407cb620* array, uint32_t count);

ArrayCopy_1407cb620* FUN_1407cb620(ArrayCopy_1407cb620* dest, const ArrayCopy_1407cb620* source)
{
    dest->unk00 = 0;
    dest->data = 0;
    uint32_t count = source->count;
    dest->count = count;
    if (count > 1) {
        FUN_1407cb820(dest, count);
        void* buffer = dest->unk00;
        uint32_t byteCount = dest->count * 4;
        dest->data = buffer;
        memcpy_s(buffer, byteCount, source->data, byteCount);
        return dest;
    }
    dest->inlineValue = source->inlineValue;
    return dest;
}
}   // namespace f4m_1407cb620

// @f4 0x1407cb690
namespace f4m_1407cb690 {
uint64_t FUN_1407cb820(uint64_t, uint32_t);

uint64_t FUN_1407cb690(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint64_t*>(arg1) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = ((static_cast<uint32_t>(arg2) + 0x1f) >> 5);
    if (((static_cast<uint32_t>(arg2) + 0x1f) >> 5) <= 1) {
        return arg1;
    }
    FUN_1407cb820(arg1, ((static_cast<uint32_t>(arg2) + 0x1f) >> 5));
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = value5;
    return arg1;
}
}   // namespace f4m_1407cb690

// @f4 0x1407cb6e0
namespace f4m_1407cb6e0 {
struct Object;

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned int u10;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_141b0f450(void*, void*);

void FUN_1407cb6e0(Object* apThis)
{
	if (apThis->u10 > 1)
	{
	unsigned __int64 v0 = apThis->u0;
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)v0, false);
	apThis->u0 = 0;
	apThis->u8 = 0;
	}
}
}   // namespace f4m_1407cb6e0

// @f4 0x1407cb780
namespace f4m_1407cb780 {
extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(uint64_t* manager, int* state);

struct Holder_1407cb780 {
    void* data;          
    void* unk08;         
    uint32_t count;      
};

Holder_1407cb780* FUN_1407cb780(Holder_1407cb780* holder, uint32_t flags)
{
    if (holder->count > 1)
    {
        void* data = holder->data;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)&DAT_1438cc980)->Deallocate(data, false);
        holder->data = 0;
        holder->unk08 = 0;
    }
    if ((uint8_t)flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)&DAT_1438cc980)->Deallocate(holder, false);
    }
    return holder;
}
}   // namespace f4m_1407cb780

// @f4 0x1407cb910
namespace f4m_1407cb910 {
// src: PC_PDB_2019 0x1407cb910

class BSBitFieldHeapAllocator {
public:
    void* block;
    void Allocate(uint32_t count);
};

union BitFieldData {
    uint32_t bits[2];
    void* block;
};

template <class Allocator>
class BSBitField : public Allocator {
    BitFieldData data;
    uint32_t uiArraySize;

    void CopyArray(const BSBitField& arOther);
};

void BSBitField<BSBitFieldHeapAllocator>::CopyArray(const BSBitField& arOther) {
    const uint32_t count = arOther.uiArraySize;
    uiArraySize = count;
    if (count > 1) {
        Allocate(count);
        void* const dest = block;
        const uint32_t byteCount = uiArraySize * 4;
        data.block = dest;
        memcpy_s(dest, byteCount, arOther.data.block, byteCount);
    } else {
        data.bits[0] = arOther.data.bits[0];
    }
}
}   // namespace f4m_1407cb910

// @f4 0x1407cb970
namespace f4m_1407cb970 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_1407cb970(void* apArg1)
{
    void* lValue = *(void**)apArg1;
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, lValue, 0);
    *(void**)apArg1 = 0;
}
}   // namespace f4m_1407cb970

// @f4 0x1407cb9c0
namespace f4m_1407cb9c0 {
struct Object;

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned int u10;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_141b0f450(void*, void*);

void FUN_1407cb9c0(Object* apThis)
{
	if (apThis->u10 > 1)
	{
	unsigned __int64 v0 = apThis->u0;
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)v0, false);
	apThis->u0 = 0;
	apThis->u8 = 0;
	}
}
}   // namespace f4m_1407cb9c0

// @f4 0x1407cba20
namespace f4m_1407cba20 {
uint64_t FUN_1407cb820(uint64_t, uint32_t);

void FUN_1407cba20(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = ((static_cast<uint32_t>(arg2) + 0x1f) >> 5);
    if (((static_cast<uint32_t>(arg2) + 0x1f) >> 5) <= 1) {
        return;
    }
    FUN_1407cb820(arg1, ((static_cast<uint32_t>(arg2) + 0x1f) >> 5));
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = value3;
    return;
}
}   // namespace f4m_1407cba20

// @f4 0x1407cbca0
namespace f4m_1407cbca0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1407cb250(void*);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_1407cbca0(void* apArg1)
{
    void* obj = *(void**)apArg1;
    if (obj != nullptr)
    {
        FUN_1407cb250(obj);
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, obj, 0);
        *(void**)apArg1 = nullptr;
    }
    else
    {
        *(void**)apArg1 = nullptr;
    }
}
}   // namespace f4m_1407cbca0

// @f4 0x1407cbd20
namespace f4m_1407cbd20 {
// Returns a fixed byte-sized constant.
unsigned char FUN_1407cbd20() { return 1; }
}   // namespace f4m_1407cbd20

// @f4 0x1407cbdd0
namespace f4m_1407cbdd0 {
namespace BSResource {
class IEntryDB;
bool UnregisterDBExtension(unsigned int auiExtension, IEntryDB*& arpDB);
}

struct TerrainVisibilityRecord;
struct TerrainVisibilityQueue;

void FUN_1407cc830(TerrainVisibilityQueue* apQueue, TerrainVisibilityRecord** appRecords);

struct TerrainVisibilityDataStore {
    virtual ~TerrainVisibilityDataStore();
    virtual void Shutdown();
};

extern TerrainVisibilityDataStore* DAT_145a545b8;
extern unsigned int DAT_145a545ac;

namespace BGSTerrainVisibilityDataDB {

// src: PC_PDB_2019 0x1407cbdd0
void KillSDM()
{
    DAT_145a545b8->Shutdown();

    TerrainVisibilityRecord* pRecords =
        reinterpret_cast<TerrainVisibilityRecord*>(reinterpret_cast<char*>(DAT_145a545b8) + 0x100);
    TerrainVisibilityQueue* pQueue =
        reinterpret_cast<TerrainVisibilityQueue*>(reinterpret_cast<char*>(pRecords) + 0x2600);
    for (int i = 0; i < 128; ++i) {
        FUN_1407cc830(pQueue, &pRecords);
    }

    BSResource::IEntryDB* pDB;
    BSResource::UnregisterDBExtension(DAT_145a545ac, pDB);

    if (DAT_145a545b8) {
        DAT_145a545b8->~TerrainVisibilityDataStore();
        DAT_145a545b8 = 0;
    }
}

}
}   // namespace f4m_1407cbdd0

// @f4 0x1407cbe60
namespace f4m_1407cbe60 {
// Loads a resource by name: builds the path under the "vis" folder, finds the entry in the
// resource table, releases the caller's previous reference if it is the same entry and asks the
// loader to load it. Returns 1 when no entry exists.

namespace BSResource {
struct ID {
    ID(const char* name);
    uint32_t file;
    uint32_t ext;
    uint64_t dir;
};
}

struct ResourceManager {
    uint8_t unk000[0x100];
    uint8_t loader[0x80];  // +0x100
    uint8_t table[0x80];   // +0x180
};

extern ResourceManager* DAT_145a545b8;
extern void (*DAT_1436d8c38)();

char* FUN_141b7cd40(char* buffer, uint32_t size, const char* name, const char* folder);
void* FUN_1407cc070(void* table, const BSResource::ID& id, void* callback);
void FUN_1407cf1a0();
void FUN_1407cda10(void** holder, int flag);
int FUN_1407d04f0(void* loader, const char* name, void* entry, void** holder, int flag, void* arg);

// src: reasoned name from the "vis" folder string and the resource table calls
int FUN_1407cbe60(const char* path, void** holder, void* arg)
{
    struct Scratch {
        char buffer[260];
        char* name;
    } s;
    char* name = s.name = FUN_141b7cd40(s.buffer, 260, path, "vis\\");
    ResourceManager* manager = DAT_145a545b8;
    int result;
    void* entry = FUN_1407cc070(manager->table, BSResource::ID(name), (void*)FUN_1407cf1a0);
    if (entry) {
        if (*holder == entry)
            FUN_1407cda10(holder, 0);
        result = FUN_1407d04f0(manager->loader, name, entry, holder, 1, arg);
        if (result == 6)
            DAT_1436d8c38();
    } else
        result = 1;
    return result;
}
}   // namespace f4m_1407cbe60

// @f4 0x1407cbf50
namespace f4m_1407cbf50 {
extern unsigned char DAT_1407cf1a0[];
extern unsigned char DAT_142d023b0[];
extern __int64 DAT_145a545b8;
__int64 FUN_1407cc070(__int64, __int64, __int64);
void FUN_1407cda10(__int64, int);
__int64 FUN_1407ce8a0(__int64, __int64, __int64, __int64, __int64, unsigned char);
__int64 FUN_141b6f0e0(__int64, __int64);
__int64 FUN_141b7cd40(__int64, int, __int64, __int64);

__int64 FUN_1407cbf50(__int64 value, __int64 obj, __int64 value2)
{
    struct Locals {
        __int64 first;
        __int64 second;
        __int64 third;
        __int64 fourth;
        __int64 fifth;
        __int64 sixth;
        __int64 seventh;
        __int64 eighth;
        __int64 ninth;
        __int64 tenth;
        __int64 eleventh;
        __int64 twelfth;
        __int64 item13;
        __int64 item14;
        __int64 item15;
        __int64 item16;
        __int64 item17;
        __int64 item18;
        __int64 item19;
        __int64 item20;
        __int64 item21;
        __int64 item22;
        __int64 item23;
        __int64 item24;
        __int64 item25;
        __int64 item26;
        __int64 item27;
        __int64 item28;
        __int64 item29;
        __int64 item30;
        __int64 item31;
        __int64 item32;
        __int64 item33;
        __int64 item34;
        __int64 item35;
        __int64 item36;
    } locals;
    __int64 result;
    __int64 value3 = FUN_141b7cd40((__int64)&locals.third, 260, value, (__int64)DAT_142d023b0);
    __int64 value4 = DAT_145a545b8;
    __int64 value5 = (__int64)&locals;
    __int64 value6 = value3;
    __int64 value7 = value3;
    locals.item36 = value3;
    __int64 value8 = FUN_1407cc070(value4 + 384, FUN_141b6f0e0(value5, value6), (__int64)DAT_1407cf1a0);
    __int64 value9 = value8;
    if (value8 != 0) {
        if (*(__int64*)obj == value8) {
            FUN_1407cda10(obj, 0);
        }
        result = FUN_1407ce8a0(value4 + 256, value7, value9, obj, value2, 1);
    } else {
        result = 1;
    }
    return result;
}
}   // namespace f4m_1407cbf50
