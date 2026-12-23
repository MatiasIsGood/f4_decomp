// src/f4staging/f4blk_141ce0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <stdint.h>
#include <intrin.h>
#include <string.h>
#include "NiRefObject.h"
#include <new>

// @f4 0x141ce01a0
namespace f4m_141ce01a0 {
void FUN_141bb9730();

void FUN_141ce01a0(void)
{
    FUN_141bb9730();
    return;
}
}   // namespace f4m_141ce01a0

// @f4 0x141ce01b0
namespace f4m_141ce01b0 {
void FUN_141bb9770();

void FUN_141ce01b0(void)
{
    FUN_141bb9770();
    return;
}
}   // namespace f4m_141ce01b0

// @f4 0x141ce01c0
namespace f4m_141ce01c0 {
void FUN_141bb97e0();

void FUN_141ce01c0(void)
{
    FUN_141bb97e0();
    return;
}
}   // namespace f4m_141ce01c0

// @f4 0x141ce01d0
namespace f4m_141ce01d0 {
void FUN_141bb9830();

void FUN_141ce01d0(void)
{
    FUN_141bb9830();
    return;
}
}   // namespace f4m_141ce01d0

// @f4 0x141ce01e0
namespace f4m_141ce01e0 {
class CreatorMap_141ce0420;

extern char DAT_142c4bc50[];
extern char DAT_142c50118[];
extern char DAT_142c4bb83[];
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

typedef void* (*LoaderFactory_141ce01e0)();

struct LoaderNode_141ce01e0
{
    LoaderNode_141ce01e0* next;                 
    void* unk08;                                
    LoaderFactory_141ce01e0 loader;             
};

struct LoaderRegistry_141ce01e0
{
    virtual void unk00();                                  
    virtual uint32_t unk08(const char* name);              
    virtual bool unk10(const char* name, void* data);      
    void* unk08Data;                                       
    LoaderNode_141ce01e0** nodes;                          
};

extern CreatorMap_141ce0420* DAT_145c0a208;

void FUN_141b0f450(uint64_t* heap, int* state);
void* FUN_141b0efd0(uint64_t* heap, size_t size, uint32_t alignment, bool aligned);
int FUN_141bba390(const char* name, LoaderFactory_141ce01e0 factory);

void FUN_141ce01e0(const char* filename)
{
    char path[0x104];
    char parserName[0x80];
    char sectionNames[0x1000];

    strcpy_s(path, 0x104, filename);
    size_t pathLength = strlen(path);
    if (pathLength < 4 || path[pathLength - 4] != '.')
    {
        if (path[pathLength - 1] != '\\')
            strcat_s(path, 0x104, DAT_142c4bc50);
        strcat_s(path, 0x104, "Loaders.ini");
    }

    if (GetPrivateProfileStringA("Loaders", 0, DAT_142c50118, sectionNames, 0x400, path) == 0)
        return;

    const char* section = sectionNames;
    if (sectionNames[0] == 0)
        return;

    do
    {
        if (GetPrivateProfileStringA("Loaders", section, DAT_142c4bb83, parserName, 0x80, path) != 0)
        {
            LoaderRegistry_141ce01e0* registry = (*reinterpret_cast<LoaderRegistry_141ce01e0**>(&DAT_145c0a208));
            uint32_t index = registry->unk08(parserName);
            for (LoaderNode_141ce01e0* node = registry->nodes[index]; node; node = node->next)
            {
                if (registry->unk10(parserName, node->unk08))
                {
                    LoaderFactory_141ce01e0 factory = node->loader;
                    if (factory)
                    {
                        size_t nameLength = strlen(section);
                        if (DAT_1438cce00 != 2)
                            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                        char* name = (char*)FUN_141b0efd0(&DAT_1438cc980, nameLength + 1, 0, false);
                        strcpy_s(name, nameLength + 1, section);
                        FUN_141bba390(name, factory);
                    }
                    break;
                }
            }
        }
        section += strlen(section) + 1;
    } while (*section);
}
}   // namespace f4m_141ce01e0

// @f4 0x141ce0420
namespace f4m_141ce0420 {
// src: RTTI
class NiObject;

typedef NiObject* (*CreateFunction_141ce0420)();

struct CreatorItem_141ce0420
{
    CreatorItem_141ce0420* pNext;
    const char* pKey;
    CreateFunction_141ce0420 pfnCreate;
};

class CreatorMap_141ce0420
{
public:
    virtual ~CreatorMap_141ce0420();
    // src: PC_PDB_2019 0x141bbe910
    virtual uint32_t KeyToHashIndex(const char* apKey) const;
    // src: PC_PDB_2019 0x141bbe8a0
    virtual bool IsKeysEqual(const char* apKey1, const char* apKey2) const;

    // src: PC_PDB_2019 0x141bbe5c0
    bool GetAt(const char* apKey, CreateFunction_141ce0420& arValue) const
    {
        uint32_t uiIndex = KeyToHashIndex(apKey);
        CreatorItem_141ce0420* pItem = ppHashTable[uiIndex];
        while (pItem)
        {
            if (IsKeysEqual(apKey, pItem->pKey))
            {
                arValue = pItem->pfnCreate;
                return true;
            }
            pItem = pItem->pNext;
        }
        return false;
    }

    uint32_t uiHashSize;
    CreatorItem_141ce0420** ppHashTable;
};

extern CreatorMap_141ce0420* DAT_145c0a208;

// src: RTTI
class BSStream
{
public:
    static NiObject* (*GetCreatorFunction(const char* apObjectName))();
};

// src: PC_PDB_2019 0x141ce0420
NiObject* (*BSStream::GetCreatorFunction(const char* apObjectName))()
{
    CreateFunction_141ce0420 pfnCreate = 0;
    DAT_145c0a208->GetAt(apObjectName, pfnCreate);
    return pfnCreate;
}
}   // namespace f4m_141ce0420

// @f4 0x141ce04b0
namespace f4m_141ce04b0 {
class NiObject;
class NiStream;
typedef NiObject* (*ObjectFactory)(NiStream&);
extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_141bba390(const char* typeName, ObjectFactory factory);

NiObject* FUN_141cfbc30(NiStream&);
NiObject* FUN_141cfbc40(NiStream&);
NiObject* FUN_141cd79a0(NiStream&);
NiObject* FUN_141cadf30(NiStream&);
NiObject* FUN_141cbbc30(NiStream&);
NiObject* FUN_141cfc540(NiStream&);
NiObject* FUN_141cc6bf0(NiStream&);
NiObject* FUN_141cfcbe0(NiStream&);
NiObject* FUN_141cc22c0(NiStream&);
NiObject* FUN_141cfcfb0(NiStream&);
NiObject* FUN_141cc0970(NiStream&);
NiObject* FUN_141cc04b0(NiStream&);
NiObject* FUN_141cae700(NiStream&);
NiObject* FUN_141ce5af0(NiStream&);
NiObject* FUN_141cfab10(NiStream&);
NiObject* FUN_141caa950(NiStream&);
NiObject* FUN_141cd8e20(NiStream&);
NiObject* FUN_141cac900(NiStream&);
NiObject* FUN_141cadbd0(NiStream&);
NiObject* FUN_141cfd400(NiStream&);
NiObject* FUN_141cc7a60(NiStream&);
NiObject* FUN_141cc06e0(NiStream&);
NiObject* FUN_141cfd9a0(NiStream&);
NiObject* FUN_141cfe100(NiStream&);
NiObject* FUN_141cfe680(NiStream&);
NiObject* FUN_141cf9230(NiStream&);
NiObject* FUN_141ccb780(NiStream&);
NiObject* FUN_141cf6660(NiStream&);
NiObject* FUN_141cff440(NiStream&);
NiObject* FUN_141cff810(NiStream&);
NiObject* FUN_141cd5440(NiStream&);
NiObject* FUN_141d01030(NiStream&);
NiObject* FUN_141d02d00(NiStream&);

// src: reasoned from the BS class names registered with their factories.
void RegisterBethesdaSceneObjectFactories()
{
    const unsigned int previous = DAT_146a8c9c0;
    DAT_146a8c9c0 = 9;

    FUN_141bba390("BSReference", FUN_141cfbc30);
    FUN_141bba390("BSNodeReferences", FUN_141cfbc40);
    FUN_141bba390("BSBound", FUN_141cd79a0);
    FUN_141bba390("BSXFlags", FUN_141cadf30);
    FUN_141bba390("BSWindModifier", FUN_141cbbc30);
    FUN_141bba390("BSParentVelocityModifier", FUN_141cfc540);
    FUN_141bba390("BSFurnitureMarkerNode", FUN_141cc6bf0);
    FUN_141bba390("BSInvMarker", FUN_141cfcbe0);
    FUN_141bba390("BSPSysArrayEmitter", FUN_141cc22c0);
    FUN_141bba390("BSWArray", FUN_141cfcfb0);
    FUN_141bba390("BSDamageStage", FUN_141cc0970);
    FUN_141bba390("BSBlastNode", FUN_141cc04b0);
    FUN_141bba390("BSValueNode", FUN_141cae700);
    FUN_141bba390("BSPSysMultiTargetEmitterCtlr", FUN_141ce5af0);
    FUN_141bba390("BSMasterParticleSystem", FUN_141cfab10);
    FUN_141bba390("BSMultiBound", FUN_141caa950);
    FUN_141bba390("BSMultiBoundNode", FUN_141cd8e20);
    FUN_141bba390("BSMultiBoundAABB", FUN_141cac900);
    FUN_141bba390("BSMultiBoundOBB", FUN_141cadbd0);
    FUN_141bba390("BSMultiBoundCapsule", FUN_141cfd400);
    FUN_141bba390("BSMultiBoundSphere", FUN_141cc7a60);
    FUN_141bba390("BSDebrisNode", FUN_141cc06e0);
    FUN_141bba390("BSPSysStripUpdateModifier", FUN_141cfd9a0);
    FUN_141bba390("BSPSysSubTexModifier", FUN_141cfe100);
    FUN_141bba390("BSPSysScaleModifier", FUN_141cfe680);
    FUN_141bba390("BSBoneLODExtraData", FUN_141cf9230);
    FUN_141bba390("BSBehaviorGraphExtraData", FUN_141ccb780);
    FUN_141bba390("BSProceduralLightningController", FUN_141cf6660);
    FUN_141bba390("BSLagBoneController", FUN_141cff440);
    FUN_141bba390("BSNonUniformScaleExtraData", FUN_141cff810);
    FUN_141bba390("BSSubIndexTriShape", FUN_141cd5440);
    FUN_141bba390("BSCombinedTriShape", FUN_141d01030);
    FUN_141bba390("BSDistantObjectInstanceDataBlock", FUN_141d02d00);

    DAT_146a8c9c0 = previous;
}
}   // namespace f4m_141ce04b0

// @f4 0x141ce0770
namespace f4m_141ce0770 {
struct NiRTTI {
    const char* name;      // src: PDB 1.10.155
    const NiRTTI* base;    // src: PDB 1.10.155
};
extern const NiRTTI DAT_145c08ea8;

struct NiObject;
struct BSStream;

struct StreamObjectMethods {
    void* saved0[2];
    const NiRTTI* (*GetRTTI)(const NiObject*);
    void* saved3[24];
    void (*LoadObjects)(NiObject*, BSStream*);
    void (*LinkObjects)(NiObject*, BSStream*);
    void* saved29[4];
    void (*PostLinkObjects)(NiObject*, BSStream*);
};

struct NiObject {
    const StreamObjectMethods* methods;
    unsigned char reserved[8];
    const void* name;
};

struct StreamMethods {
    void* saved0[12];
    bool (*Begin)(BSStream*);
    void* saved13[4];
    void (*CompleteLoading)(BSStream*);
};

// src: PDB 1.10.155  (BSStream : NiStream)
struct BSStream {
    bool LoadStream() throw();  // src: PC_PDB_2019 0x141ce0770

    const StreamMethods* methods;
    unsigned char preObjects[0x318];
    NiObject** objects;
    uint32_t objectCount;
    unsigned char progressState[0xac];
    uint32_t loadIndex;
    uint32_t linkIndex;
    uint32_t postLinkIndex;
    unsigned char afterIndices[0x314];
    void* pObjectRefMap;
};

bool FUN_141bbad70(BSStream*) throw();
void FUN_141bb94c0(BSStream*) throw();
bool FUN_141bbb9d0(BSStream*) throw();
void FUN_141bbc580(BSStream*) throw();
void FUN_141bbb8c0(BSStream*) throw();
void FUN_141bbb870(BSStream*) throw();
const char* FUN_141b41fe0(const void*) throw();
NiObject* FUN_141ce1930(BSStream*, const char*) throw();

static __forceinline bool IsNamedObject(NiObject* object) throw()
{
    for (const NiRTTI* type = object->methods->GetRTTI(object); type != nullptr; type = type->base) {
        if (type == &DAT_145c08ea8)
            return true;
    }
    return false;
}

bool BSStream::LoadStream() throw()
{
    if (pObjectRefMap != nullptr) {
        if (!methods->Begin(this))
            return false;

        linkIndex = 0;
        postLinkIndex = 0;
        loadIndex = 0;
        FUN_141bb94c0(this);
        if (!FUN_141bbb9d0(this))
            return false;
        FUN_141bbc580(this);

        unsigned int count = objectCount;
        for (; loadIndex < count; ++loadIndex) {
            NiObject* object = objects[loadIndex];
            object->methods->LoadObjects(object, this);
        }
        methods->CompleteLoading(this);

        for (; linkIndex < count; ++linkIndex) {
            NiObject* object = objects[linkIndex];
            if (object != nullptr) {
                NiObject* named = IsNamedObject(object) ? object : nullptr;
                if (named != nullptr && FUN_141ce1930(this, FUN_141b41fe0(&named->name)) != nullptr)
                    continue;
            }
            object->methods->LinkObjects(object, this);
        }
        for (; postLinkIndex < count; ++postLinkIndex) {
            NiObject* object = objects[postLinkIndex];
            if (object != nullptr) {
                NiObject* named = IsNamedObject(object) ? object : nullptr;
                if (named != nullptr && FUN_141ce1930(this, FUN_141b41fe0(&named->name)) != nullptr)
                    continue;
            }
            object->methods->PostLinkObjects(object, this);
        }

        FUN_141bbb8c0(this);
        FUN_141bbb870(this);
        return true;
    }
    return FUN_141bbad70(this);
}
}   // namespace f4m_141ce0770

// @f4 0x141ce0aa0
namespace f4m_141ce0aa0 {
struct Counted_141ce0aa0
{
    virtual void Dummy0();
    virtual void DeleteThis() throw();
    volatile long count;            // 0x08
};

struct Request_141ce0aa0
{
    char data[0x110];
};

struct Source_141ce0aa0;

extern Source_141ce0aa0* DAT_14384eb20[];     // null-terminated

void FUN_141ce0b60(Request_141ce0aa0* request, void* context, Source_141ce0aa0* source) throw();
void FUN_141c963b0(Request_141ce0aa0* request, Counted_141ce0aa0** result, bool a, uint64_t b, uint32_t c, bool d, bool e, bool f) throw();

void FUN_141ce0aa0(void* unused, void* context, void* unused2)
{
    for (Source_141ce0aa0** it = DAT_14384eb20; *it; ++it)
    {
        Request_141ce0aa0 request;
        FUN_141ce0b60(&request, context, *it);
        Counted_141ce0aa0* result = 0;
        FUN_141c963b0(&request, &result, true, 0, 0, false, false, true);
        Counted_141ce0aa0* object = result;
        if (object && _InterlockedDecrement(&object->count) == 0)
            object->DeleteThis();
    }
}
}   // namespace f4m_141ce0aa0

// @f4 0x141ce0b60
namespace f4m_141ce0b60 {
class BSStream
{
protected:
    // src: PC_PDB_2019 0x141ce0b60
    static void GetModifiedTextureFilename(char* out, const char* path, const char* suffix);
};

// src: PC_PDB_2019 0x141ce0b60
void BSStream::GetModifiedTextureFilename(char* out, const char* path, const char* suffix)
{
    char filename[0x104];
    strcpy_s(filename, 0x104, path);
    out[0] = 0;

    char* dot = strrchr(filename, '.');
    char* slash = strrchr(filename, '\\');
    char* underscore = strrchr(filename, '_');
    if (slash && underscore && underscore < slash)
        underscore = 0;

    if (dot) {
        char extension[0xa];
        strcpy_s(extension, 0xa, dot);
        if (underscore)
            *underscore = 0;
        *dot = 0;

        if (filename[0] == '\\' || filename[1] == ':' || _strnicmp(filename, "data", 4) == 0) {
            strcpy_s(out, 0x104, filename);
        } else {
            strcpy_s(out, 0x104, "DATA\\");
            strcat_s(out, 0x104, filename);
        }
        strcat_s(out, 0x104, suffix);
        strcat_s(out, 0x104, extension);
    }
}
}   // namespace f4m_141ce0b60

// @f4 0x141ce0cd0
namespace f4m_141ce0cd0 {
struct Resource;
struct ResourcePriorityQueue;

struct ResourceManager
{
    ResourcePriorityQueue& GetPriorityQueue()
    {
        const size_t priorityQueueOffset = 0x200;
        return *reinterpret_cast<ResourcePriorityQueue*>(reinterpret_cast<char*>(this) + priorityQueueOffset);
    }
};

extern ResourceManager* DAT_1458d0800;
void FUN_14010d0b0(ResourcePriorityQueue* queue, Resource* resource, uint32_t priority);

struct SetResourcePriority
{
    uint32_t priority;

    bool FUN_141ce0cd0(Resource* const& entry) const;
};

bool SetResourcePriority::FUN_141ce0cd0(Resource* const& entry) const
{
    Resource* resource = entry;
    if (resource)
        FUN_14010d0b0(&DAT_1458d0800->GetPriorityQueue(), resource, priority);
    return false;
}
}   // namespace f4m_141ce0cd0

// @f4 0x141ce0d60
namespace f4m_141ce0d60 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_141ce0d60(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_141ce0d60

// @f4 0x141ce0d80
namespace f4m_141ce0d80 {
struct Manager {
    void FUN_1400ee6d0(void* item);
};

extern Manager* DAT_1458d0800;

// Hands the item to the manager; always returns true.
bool FUN_141ce0d80(void* item)
{
    DAT_1458d0800->FUN_1400ee6d0(item);
    return true;
}
}   // namespace f4m_141ce0d80

// @f4 0x141ce0db0
namespace f4m_141ce0db0 {
struct ScatterTableEntry141ce0db0
{
    uint64_t key;
    uint64_t value;
    ScatterTableEntry141ce0db0* next;
};

struct ScatterTable141ce0db0
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry141ce0db0* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks it)
bool ScatterTable_Remove_141ce0db0(ScatterTable141ce0db0* table, ScatterTableEntry141ce0db0* entries, uint32_t hash, const uint64_t* key, uint64_t** value)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry141ce0db0* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry141ce0db0* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    **value = entry->value;
                    ScatterTableEntry141ce0db0* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_141ce0db0

// @f4 0x141ce0e90
namespace f4m_141ce0e90 {
// Hash lookup: walks one bucket chain of 24-byte entries and hands back the
// value of the entry whose key matches.
// src: reasoned name (hash bucket lookup)

struct HashEntry {
    void* key;        // 0x00
    void* value;      // 0x08
    HashEntry* next;  // 0x10
};

struct HashTable {
    uint32_t unk00;       // 0x00
    uint32_t bucketCount; // 0x04
    uint32_t unk08;       // 0x08
    uint32_t unk0c;       // 0x0c
    HashEntry* end;       // 0x10
};

bool FUN_141ce0e90(HashTable* table, HashEntry* buckets, uint32_t hash, void** key, void** out)
{
    HashEntry* found = 0;
    if (buckets != 0) {
        HashEntry* entry = &buckets[(table->bucketCount - 1) & hash];
        if (entry != 0 && entry->next != 0) {
            void* wanted = *key;
            do {
                if (entry->key == wanted) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != 0 && entry != table->end);
        }
    }
    bool ok = found != 0;
    if (ok)
        *out = found->value;
    return ok;
}
}   // namespace f4m_141ce0e90

// @f4 0x141ce0f00
namespace f4m_141ce0f00 {
// src: PC_PDB_2019 (BSFixedString: one BSStringPool::Entry pointer; QString 0x141b41fe0)
class BSFixedString
{
public:
    const char* QString() const throw();   // Q14: declared nothrow so the /EHsc build constructs entries with no exception frame, as the game does

    void* pData;
};

class NiObject : public NiRefObject
{
};

class NiTimeController;
class NiExtraDataContainer;

// src: PC_PDB_2019 (NiObjectNET: the object's name at +0x10)
class NiObjectNET : public NiObject
{
public:
    BSFixedString m_kName;                 // 0x10
    NiTimeController* m_spControllers;     // 0x18
    NiExtraDataContainer* pExtra;          // 0x20
};

namespace BSCRC32
{
enum ForceCaseMode
{
    FORCE_NONE
};
unsigned int GenerateCRC(unsigned int& auiCRC, const char* __restrict apData, ForceCaseMode aeMode, unsigned int auiLength);   // the map spells the pointer __restrict
}

// src: PC_PDB_2019 (BSStreamObjectRefMap::KVSPol: the entry's key is its object's name)
class BSStreamObjectRefMap
{
public:
    struct KVSPol
    {
    };
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry;

// An object reference map entry: the key is the object's name string (24 bytes: key, value, next).
template <>
struct BSTScatterTableEntry<const char*, NiObjectNET*, BSStreamObjectRefMap::KVSPol>
{
    BSTScatterTableEntry(const char* const&, NiObjectNET* apValue, BSTScatterTableEntry* apNext)
        : key(apValue->m_kName.QString()), value(apValue), pNext(apNext)
    {
    }

    const char* key;
    NiObjectNET* value;
    BSTScatterTableEntry* pNext;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, akKey, BSCRC32::FORCE_NONE, 0);
        return uiHash;
    }
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef HashPolicy HashPolicyType;
};

template <class Traits>
class BSTScatterTableKernel : public Traits::HashPolicyType
{
public:
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    typedef typename Traits::EntryType Entry;

    struct NoOpPreviousValueFunctor
    {
        void operator()(const Value&) {}
    };

    static void ConstructEntry(Entry* apEntry, Entry* apNext, const Key& akKey, const Value& akValue)
    {
        new (apEntry) Entry(akKey, akValue, apNext);
    }
    Entry* GetNewEntry(Entry* apEntries);

    template <class Functor>
    bool SetAt(Entry* apTable, unsigned int auiHashValue, const Key& aKey, const Value& aValue, Functor& arPreviousValueHandler)
    {
        bool bResult = false;
        if (apTable)
        {
            Entry* pEntry = &apTable[auiHashValue & (uiCapacity - 1)];
            if (!pEntry->pNext)
            {
                ConstructEntry(pEntry, const_cast<Entry*>(pSentinel), aKey, aValue);
                --uiFree;
                bResult = true;
            }
            else
            {
                Entry* pCurrent = pEntry;
                do
                {
                    if (pCurrent->key == aKey)
                    {
                        arPreviousValueHandler(pCurrent->value);
                        pCurrent->value = aValue;
                        bResult = true;
                        break;
                    }
                    pCurrent = pCurrent->pNext;
                } while (pCurrent != pSentinel);
                if (!bResult)
                {
                    Entry* pFree = GetNewEntry(apTable);
                    if (pFree)
                    {
                        Entry* pHome = &apTable[(*this)(pEntry->key) & (uiCapacity - 1)];
                        if (pEntry == pHome)
                        {
                            ConstructEntry(pFree, pEntry->pNext, aKey, aValue);
                            pEntry->pNext = pFree;
                        }
                        else
                        {
                            while (pHome->pNext != pEntry)
                                pHome = pHome->pNext;
                            memcpy_s(pFree, sizeof(Entry), pEntry, sizeof(Entry));
                            pHome->pNext = pFree;
                            ConstructEntry(pEntry, const_cast<Entry*>(pSentinel), aKey, aValue);
                        }
                        bResult = true;
                    }
                }
            }
        }
        return bResult;
    }

    unsigned int uiPad00;       // 0x00
    unsigned int uiCapacity;    // 0x04
    unsigned int uiFree;        // 0x08
    unsigned int uiGood;        // 0x0c
    const Entry* pSentinel;     // 0x10
};

typedef BSTScatterTableTraits<const char*, NiObjectNET*, BSStreamObjectRefMap::KVSPol, BSTScatterTableDefaultHashPolicy<const char*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const char*, NiObjectNET*, BSStreamObjectRefMap::KVSPol> >, 8>
    ObjectRefMapTraits_t;
typedef BSTScatterTableKernel<ObjectRefMapTraits_t> ObjectRefMapKernel_t;

// src: PC_PDB_2019 0x141ce0f00
template bool ObjectRefMapKernel_t::SetAt<ObjectRefMapKernel_t::NoOpPreviousValueFunctor>(
    ObjectRefMapKernel_t::Entry* apTable, unsigned int auiHashValue, const ObjectRefMapKernel_t::Key& aKey, const ObjectRefMapKernel_t::Value& aValue, ObjectRefMapKernel_t::NoOpPreviousValueFunctor& arPreviousValueHandler);
}   // namespace f4m_141ce0f00
