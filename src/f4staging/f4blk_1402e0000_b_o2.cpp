// src/f4staging/f4blk_1402e0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray_inst.h"
#include "BSSimpleList.h"
#include <string.h>
#include <new>
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x1402eb200
namespace f4m_1402eb200 {
// The selection bits passed to the lookup.  src: reasoned name
struct LookupFilter {
    uint64_t reserved;      // +0x00
    uint8_t selected : 1;   // +0x08
    uint8_t blocked : 1;
    uint8_t usable : 1;
    uint8_t quest : 1;
    uint8_t disabled : 1;
    uint8_t visible : 1;
    uint8_t reserved6 : 1;
    uint8_t reserved7 : 1;
};

// A reference-counted object whose second virtual slot releases it.  src: reasoned name
struct RefCounted {
    virtual void slot0();
    virtual void Release();   // +0x08
    int32_t refCount;         // +0x08
};

extern "C" void FUN_141c8e0c0(void* owner, void** object, LookupFilter* filter);
extern "C" void FUN_1402ebd00(RefCounted* object, void** out);

// Drops one reference and releases the object on the last one.  src: reasoned name
static __forceinline void ReleaseObject(RefCounted* object)
{
    if (object != NULL && _InterlockedDecrement((long*)&object->refCount) == 0)
        object->Release();
}

// Looks the object up and, when found, hands it to the follow-up step.
// src: reasoned name
void FUN_1402eb200(void* owner)
{
    RefCounted* object = NULL;

    LookupFilter filter;
    filter.reserved = 0;
    filter.selected = 1;
    filter.blocked = 0;
    filter.usable = 1;
    filter.quest = 1;
    filter.disabled = 0;
    filter.visible = 1;

    FUN_141c8e0c0(owner, (void**)&object, &filter);

    uint8_t result = 0;
    if (object != NULL) {
        void* slot = &result;
        FUN_1402ebd00(object, &slot);
    }

    ReleaseObject(object);
}
}   // namespace f4m_1402eb200

// @f4 0x1402eb270
namespace f4m_1402eb270 {
void FUN_1402ebd00(void* object, bool** found); // visits the object, setting *found on a hit

// Whether the visit finds anything in the object (false without an object).
bool FUN_1402eb270(void* object)
{
    bool* pointer;
    bool found = false;
    if (!object)
        return false;
    pointer = &found;
    FUN_1402ebd00(object, &pointer);
    return found;
}
}   // namespace f4m_1402eb270

// @f4 0x1402eb2b0
namespace f4m_1402eb2b0 {
struct ListEntry;
struct ListOwner;

void FUN_1402ec050(ListEntry*);
void FUN_1402ec890(ListEntry*, int, int);
void FUN_141b0f2e0(uint64_t*, void*, int);
void FUN_141b0f450(uint64_t*, int*);

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;

struct ListEntry {
    ListEntry* next;
    ListEntry* unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    void* unk48;
};

struct ListOwner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    ListEntry* head;
    ListEntry* tail;
};

void FUN_1402eb2b0(ListOwner* owner)
{
    for (;;)
    {
        if (owner->tail == nullptr && owner->head == nullptr)
            break;

        ListEntry* entry = owner->head;
        if (entry != nullptr)
        {
            void* block = entry->unk48;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, block, 0);
            FUN_1402ec050(entry);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, entry, 0);
        }

        ListEntry* tail = owner->tail;
        if (tail != nullptr)
        {
            owner->tail = tail->unk08;
            owner->head = tail->next;
            tail->unk08 = nullptr;
            FUN_1402ec890(tail, 0, 0);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, tail, 0);
        }
        else
        {
            owner->head = nullptr;
        }
    }
}
}   // namespace f4m_1402eb2b0

// @f4 0x1402eb3e0
namespace f4m_1402eb3e0 {
enum ChunkID
{
    CHUNK_OBND = 0x444E424F,
    CHUNK_EDID = 0x44494445,
    CHUNK_VMAD = 0x44414D56,
    CHUNK_DATA = 0x41544144,
    CHUNK_OBTE = 0x4554424F,
    CHUNK_OBLT = 0x544C424F,
    CHUNK_OBML = 0x4C4D424F,
    CHUNK_MODL = 0x4C444F4D,
    CHUNK_MODT = 0x54444F4D,
    CHUNK_STCP = 0x50435453,
    CHUNK_PTRN = 0x4E525450,
    CHUNK_DNAM = 0x4D414E44,
};

class TESFile
{
public:
    uint8_t FUN_1401312a0();                                      // form type of the current record
    ChunkID FUN_1401316e0();                                      // type of the current chunk
    bool NextChunk();
    void FUN_140131a50(char* buffer);                             // reads the chunk as a string
    bool FUN_1401317f0(void* buffer, uint32_t size);             // reads the current chunk

    uint8_t pad000[0x2b0];
    uint16_t m_formVersion; // 2b0
    uint8_t pad2b2[0x2b8 - 0x2b2];
    uint32_t m_chunkSize;   // 2b8
};

class BGSObjectTemplate
{
public:
    void FUN_140051400(TESFile* file);                            // loads an object template chunk
};

struct ScrapBuffer
{
    void FUN_141b0ecc0(size_t size, size_t alignment);       // constructor: allocates the buffer
    void FUN_141b0ed40();                                         // destructor: frees it

    char* m_data;
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;  // memory context of this thread

struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(DAT_146a8c9c0) { DAT_146a8c9c0 = type; }
    void Restore() { DAT_146a8c9c0 = m_saved; }
    uint32_t m_saved;
};

class TESForm
{
public:
    virtual ~TESForm();
    virtual void vf001();
    virtual void vf002();
    virtual void vf003();
    virtual void vf004();
    virtual void vf005();
    virtual void vf006();
    virtual void vf007();
    virtual void ClearData();                                     // slot 8
    virtual bool Load(TESFile* file);                             // slot 9
    virtual void vf00a();
    virtual void vf00b();
    virtual void vf00c();
    virtual void vf00d();
    virtual void vf00e();
    virtual void vf00f();
    virtual void vf010();
    virtual void vf011();
    virtual void vf012();
    virtual void vf013();
    virtual void vf014();
    virtual void vf015();
    virtual void vf016();
    virtual void vf017();
    virtual void vf018();
    virtual void vf019();
    virtual void vf01a();
    virtual void vf01b();
    virtual void vf01c();
    virtual void vf01d();
    virtual void vf01e();
    virtual void vf01f();
    virtual void vf020();
    virtual void vf021();
    virtual void vf022();
    virtual void vf023();
    virtual void vf024();
    virtual void vf025();
    virtual void vf026();
    virtual void vf027();
    virtual void vf028();
    virtual void vf029();
    virtual void vf02a();
    virtual void LoadBoundData(TESFile* file);
    virtual void vf02c();
    virtual void LoadPreviewTransform(TESFile* file);
    virtual void vf02e();
    virtual void vf02f();
    virtual void vf030();
    virtual void vf031();
    virtual void vf032();
    virtual void vf033();
    virtual void vf034();
    virtual void vf035();
    virtual void vf036();
    virtual void vf037();
    virtual void vf038();
    virtual void vf039();
    virtual void vf03a();
    virtual bool SetFormEditorID(const char* editorID);
    virtual void vf03c();
    virtual void vf03d();
    virtual void vf03e();
    virtual void vf03f();
    virtual void vf040();
    virtual void vf041();
    virtual void vf042();
    virtual void vf043();
    virtual BGSObjectTemplate* GetObjectTemplate();

    void FUN_140154520(TESFile* file);                            // loads the record header
    void FUN_140153d70(bool initialized);                         // sets the initialized flag (0x8)
    void FUN_140154230(TESFile* file);                            // loads VMAD
    void FUN_1401544d0(TESFile* file);                            // loads STCP
    void FUN_1401523a0(TESFile* file, void* data, uint32_t size); // copies the chunk into data
    TESFile* GetFile(int32_t index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);

    uint8_t pad08[0x14 - 0x08];
    uint32_t m_formID;      // 14
    uint8_t pad18[0x1a - 0x18];
    uint8_t m_formType;     // 1a
    uint8_t pad1b[0x20 - 0x1b];
};

TESForm* FUN_140152c90(uint32_t formID);                           // looks a form up by its form ID

class TESModel
{
public:
    virtual ~TESModel();
    void FUN_1401600f0(TESFile* file);                            // loads MODL/MODT
    // LoadModelChildDataChunkIntoArrays(BSTArray<BSResource::ID>&, uint8_t&, BSTArray<uint32_t>&,
    //                                   BSTArray<uint32_t>&, TESFile*)
    static void FUN_140160230(void* textures, uint8_t& numTextures, void* addons, void* textureFileIDs, TESFile* file);

    uint8_t pad08[0x30 - 0x08];
};

class BSFixedString
{
public:
    BSFixedString& operator=(const char* string);
    const char* FUN_141b41fe0() const;                            // the string (c_str)

    const char* m_data;
};

class TESTexture
{
public:
    virtual ~TESTexture();
    void FUN_140169570(TESFile* file);                            // loads a texture path

    BSFixedString m_textureName;    // 08
};

class TESFullName
{
public:
    virtual ~TESFullName();
    virtual void fn01();
    virtual void fn02();
    virtual void fn03();
    virtual void fn04();
    virtual void fn05();
    virtual void fn06();
    virtual void fn07();
    virtual const char* GetFullName();                           // slot 8
    void FUN_140159870(TESFile* file);                            // loads FULL

    uint8_t pad08[0x10 - 0x08];
};

// src: symbol map (BGSDebrisData)
struct BGSDebrisData
{
    uint8_t pad00[0x18];
    uint8_t m_textureFileIDs[0x18];     // 18 BSTArray<uint32_t>
    uint8_t m_addonIDs[0x20];           // 30 BSTArray<uint32_t>
    uint8_t m_numTextures;              // 50
};

// src: RTTI (BGSDebris)
class BGSDebris : public TESForm
{
public:
    virtual bool Load(TESFile* file);

private:
    BGSDebrisData* AddDebrisData(char percentage, const char* modelName, char flags);
};

// src: symbol map (BGSDebris::Load)
bool BGSDebris::Load(TESFile* file)
{
    if (file->FUN_1401312a0() != 0x5b)
        return false;
    ClearData();
    FUN_140154520(file);
    FUN_140153d70(false);
    BGSDebrisData* lastData = 0;
    ChunkID chunk = file->FUN_1401316e0();
    while (chunk) {
        switch (chunk) {
        case CHUNK_OBND:
            LoadBoundData(file);
            break;
        case CHUNK_EDID: {
            FormTypeScope scope(0x62);
            ScrapBuffer buffer;
            buffer.FUN_141b0ecc0(file->m_chunkSize, 8);
            char* editorID = buffer.m_data;
            file->FUN_1401317f0(editorID, file->m_chunkSize);
            SetFormEditorID(editorID);
            buffer.FUN_141b0ed40();
            scope.Restore();
            break;
        }
        case CHUNK_VMAD:
            FUN_140154230(file);
            break;
        case CHUNK_DATA: {
            const uint32_t size = file->m_chunkSize;
            ScrapBuffer buffer;
            buffer.FUN_141b0ecc0(size, 8);
            char* data = buffer.m_data;
            file->FUN_1401317f0(data, size);
            const char* end = data + size;
            if (data < end) {
                const char percentage = *data++;
                const char* modelName = data;
                data += strlen(data) + 1;
                char flags = 0;
                if (data < end)
                    flags = *data;
                lastData = AddDebrisData(percentage, modelName, flags);
            }
            buffer.FUN_141b0ed40();
            break;
        }
        case CHUNK_MODT:
            if (lastData)
                TESModel::FUN_140160230(lastData, lastData->m_numTextures, lastData->m_addonIDs,
                                        lastData->m_textureFileIDs, file);
            break;
        case CHUNK_OBTE:
        case CHUNK_OBLT:
        case CHUNK_OBML: {
            BGSObjectTemplate* objectTemplate = GetObjectTemplate();
            if (objectTemplate)
                objectTemplate->FUN_140051400(file);
            break;
        }
        case CHUNK_STCP:
            FUN_1401544d0(file);
            break;
        case CHUNK_PTRN:
            LoadPreviewTransform(file);
            break;
        }
        if (!file->NextChunk())
            break;
        chunk = file->FUN_1401316e0();
    }
    FUN_140153d70(true);
    return true;
}
}   // namespace f4m_1402eb3e0

// @f4 0x1402eb690
namespace f4m_1402eb690 {
namespace BSResource {
struct ID {
    uint32_t file;
    uint32_t ext;
};

enum ErrorCode {
    kNone = 0
};
}

struct BSTSmartPointerGamebryoRefCount;

namespace BSModelDB {
namespace DBTraits {
// src: PDB 1.10.155
enum ENUM_LOD_MULT : int {
    LOD_MULT_NONE = 0,
    LOD_MULT_OBJECTS = 1
};

// src: PDB 1.10.155
struct ArgsType {
    ENUM_LOD_MULT eLODFadeMult;
    unsigned int uiLoadLevel;
    __int8 bPrepareAfterLoad : 1;
    __int8 bFaceGenModel : 1;
    __int8 bUseErrorMarker : 1;
    __int8 bPerformProcess : 1;
    __int8 bCreateFadeNode : 1;
    __int8 bLoadTextures : 1;
};
}

class QueuedHandles {
public:
    // 0x141c8e510
    BSResource::ErrorCode AddRequest(const char* apPath, const DBTraits::ArgsType& arArgs);
};
}

namespace AnimationSystemUtils {
class TESModelAndAnimationHandles : public BSModelDB::QueuedHandles {
public:
    void* pArg;
    void (*pCallback)(void*);
};
}

template <class T, class Manager>
class BSTSmartPointer {
public:
    T* operator->() const { return pPtr; }

    T* pPtr;
};

template <class T>
class BSAutoQueuedResourceCollection {
public:
    // 0x14007a5e0
    const BSTSmartPointer<T, BSTSmartPointerGamebryoRefCount>& operator->();
};

// src: PDB 1.10.155
struct BGSDebrisData {
    BSTArray<BSResource::ID, BSTArrayHeapAllocator> TextureIDA;    // 00
    BSTArray<BSResource::ID, BSTArrayHeapAllocator> MaterialIDA;   // 18
    BSTArray<unsigned int, BSTArrayHeapAllocator> AddOnsA;         // 30
    char* pFileName;                                               // 48
};

enum IO_TASK_PRIORITY : int;
class QueuedFile;
class TBO_InstanceData;

class BGSDebris {
public:
    BSSimpleList<BGSDebrisData*> DataList;    // 08

private:
    virtual void QueueModelsImpl(
        BSAutoQueuedResourceCollection<AnimationSystemUtils::TESModelAndAnimationHandles>& arQueued,
        IO_TASK_PRIORITY aePriority, QueuedFile* apParent, const TBO_InstanceData* apData);
};

// src: PC_PDB_2019 0x1402eb690
void BGSDebris::QueueModelsImpl(
    BSAutoQueuedResourceCollection<AnimationSystemUtils::TESModelAndAnimationHandles>& arQueued,
    IO_TASK_PRIORITY, QueuedFile*, const TBO_InstanceData*)
{
    const BSSimpleList<BGSDebrisData*>* pNode = &DataList;

    while (pNode) {
        const BGSDebrisData* pData = pNode->m_item;

        if (pData) {
            BSModelDB::DBTraits::ArgsType arArgs;
            arArgs.eLODFadeMult = BSModelDB::DBTraits::LOD_MULT_OBJECTS;
            arArgs.uiLoadLevel = 0;
            arArgs.bPrepareAfterLoad = true;
            arArgs.bFaceGenModel = false;
            arArgs.bUseErrorMarker = true;
            arArgs.bPerformProcess = true;
            arArgs.bCreateFadeNode = true;
            arArgs.bLoadTextures = true;
            arQueued->AddRequest(pData->pFileName, arArgs);
        }

        pNode = pNode->m_pkNext;
    }
}
}   // namespace f4m_1402eb690

// @f4 0x1402eb710
namespace f4m_1402eb710 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void FUN_141b0f450(void* manager, int* state);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);

class Node_FUN_1402ebea0
{
public:
    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }

    void FUN_1402eac40(const char* name) throw();

    uint8_t pad[0x51];
    uint8_t flagA;              // 0x51
    uint8_t flagB;              // 0x52
    uint8_t pad2[5];
};

Node_FUN_1402ebea0* FUN_1402ebea0(void* memory) throw();

class Owner_1402eb710
{
public:
    Node_FUN_1402ebea0* FUN_1402eb710(uint8_t flagA, const char* name, uint8_t flagB);
    void FUN_1402eb7f0(Node_FUN_1402ebea0* node) throw();
};

Node_FUN_1402ebea0* Owner_1402eb710::FUN_1402eb710(uint8_t flagA, const char* name, uint8_t flagB)
{
    if (name && flagA) {
        size_t length = strlen(name);
        if (length) {
            void* memory = Node_FUN_1402ebea0::operator new(sizeof(Node_FUN_1402ebea0));
            Node_FUN_1402ebea0* node = memory ? FUN_1402ebea0(memory) : 0;
            node->flagA = flagA;
            node->FUN_1402eac40(name);
            node->flagB = flagB;
            FUN_1402eb7f0(node);
            return node;
        }
    }
    return 0;
}
}   // namespace f4m_1402eb710

// @f4 0x1402eb7f0
namespace f4m_1402eb7f0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

struct EntryArray
{
    void* entries;
    uint32_t capacity;
    uint32_t storageFlags;
    uint32_t count;
};

struct NamedEntry
{
    EntryArray bindings;
    EntryArray handlers;
    EntryArray resources;
    const char* name;
    uint8_t flags;
    int8_t priority;
    uint8_t mode;
};

struct EntryNode
{
    NamedEntry* value;
    EntryNode* next;

    explicit EntryNode(NamedEntry* data) : value(data), next(0) {}
};

struct EntryRegistry
{
    void* dispatch;
    EntryNode primaryEntries;
    EntryNode secondaryEntries;
    EntryNode orderedEntries;
};

bool FUN_1402eb7f0(EntryRegistry* registry, NamedEntry* entry)
{
    if (!entry || !entry->priority)
        return false;
    const char* name = entry->name;
    if (!name || !strlen(name))
        return false;

    EntryNode* root = &registry->orderedEntries;
    bool inserted = false;
    EntryNode* node = root;
    EntryNode* previous = 0;
    for (; node && !inserted; node = node->next)
    {
        if (!node->value)
        {
            node->value = entry;
            inserted = true;
        }
        else
        {
            const NamedEntry* existing = node->value;
            const int8_t priority = entry->priority;
            const int order = priority > existing->priority ? -1
                : priority < existing->priority ? 1
                : strcmp(entry->name, existing->name);
            if (order <= 0)
            {
                if (!previous)
                {
                    if (root->value)
                    {
                        if (DAT_1438cce00 != 2)
                            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                        void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(EntryNode), 0, false);
                        EntryNode* oldHead = memory ? new (memory) EntryNode(root->value) : 0;
                        oldHead->next = root->next;
                        root->next = oldHead;
                    }
                    root->value = entry;
                }
                else
                {
                    if (DAT_1438cce00 != 2)
                        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                    void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(EntryNode), 0, false);
                    EntryNode* replacement = memory ? new (memory) EntryNode(entry) : 0;
                    previous->next = replacement;
                    replacement->next = node;
                }
                inserted = true;
            }
            else if (!node->next)
            {
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(EntryNode), 0, false);
                node->next = memory ? new (memory) EntryNode(entry) : 0;
                inserted = true;
            }
        }
        previous = node;
    }
    return true;
}
}   // namespace f4m_1402eb7f0

// @f4 0x1402eba10
namespace f4m_1402eba10 {
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_1438cce00[];
void FUN_1402ec050(__int64);
__declspec(noalias) void FUN_1402ec760(__int64, void* __restrict, int, int);
void FUN_141b0f2e0(__int64, __int64, int);
void FUN_141b0f450(__int64, __int64);

void FUN_1402eba10(__int64 a0, __int64 a1)
{
    __int64 v1002;
    __int64 v1004;
    unsigned int v1005;
    unsigned int v1006;
    __int64 v1020;
    __int64 v1034;
    __int64 v1035;
    __int64 v1049;
    unsigned int v1050;
    __int64 v1051;
    v1002 = (__int64)((__int64)(a1));
    v1004 = (__int64)((__int64)(a0) + (__int64)40);
    v1005 = (unsigned int)((unsigned int)0);
    v1006 = (unsigned int)((unsigned int)0);
    FUN_1402ec760((__int64)(v1004), &a1, (int)((int)(v1006)), (int)((int)(v1005)));
    if (v1002 != (__int64)0) {
        v1020 = (__int64)(v1002);
        FUN_1402ec050((__int64)(v1020));
        if ((int)(*(int*)DAT_1438cce00) != (int)2) {
            v1034 = (__int64)((__int64)DAT_1438cce00);
            v1035 = (__int64)((__int64)DAT_1438cc980);
            FUN_141b0f450((__int64)(v1035), (__int64)(v1034));
        }
        v1049 = (__int64)((__int64)DAT_1438cc980);
        v1050 = (unsigned int)((unsigned int)0);
        v1051 = (__int64)(v1002);
        FUN_141b0f2e0((__int64)(v1049), (__int64)(v1051), (int)((int)(v1050)));
        return;
    }
    return;
}
}   // namespace f4m_1402eba10

// @f4 0x1402ebae0
namespace f4m_1402ebae0 {
// addr: 0x1402ebae0
// src: reasoned; PC_PDB_2019 0x1402ebae0 (lambda operator() in BGSDebris, param apColObj, local filter)

// Collision filter word; the low seven bits hold the collision layer.
struct CFilter_1402ebae0
{
    unsigned int filter;
};

// bhkNPCollisionObject::GetCollisionFilterInfo, result written through the second argument.
extern "C" void FUN_141d80640(const void* apColObj, CFilter_1402ebae0* apResult);

// Closure object: captures the caller's flag by reference.
struct Lambda_1402ebae0
{
    char* result;
    bool FUN_1402ebae0(const void* apColObj) const;
};

bool Lambda_1402ebae0::FUN_1402ebae0(const void* apColObj) const
{
    CFilter_1402ebae0 filter;
    FUN_141d80640(apColObj, &filter);
    switch ((int)(filter.filter & 0x7f))
    {
    case 5:
    case 8:
    case 19:
    case 20:
    case 25:
    case 30:
    case 32:
    case 33:
    case 35:
        break;
    default:
        *result = 1;
        break;
    }
    return *result != 0;
}
}   // namespace f4m_1402ebae0

// @f4 0x1402ebb80
namespace f4m_1402ebb80 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1402ebb80(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402ebb80

// @f4 0x1402ebc50
namespace f4m_1402ebc50 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1402ebc50(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1402ebc50

// @f4 0x1402ebca0
namespace f4m_1402ebca0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1402ebca0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1402ebca0

// @f4 0x1402ebd00
namespace f4m_1402ebd00 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int FUN_1402ebae0(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int FUN_1402ebd00(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = FUN_1402ebae0(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = FUN_1402ebd00(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1402ebd00

// @f4 0x1402ebe10
namespace f4m_1402ebe10 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1402ebe10(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1402ebe10

// @f4 0x1402ebe30
namespace f4m_1402ebe30 {
uint64_t FUN_140151bd0(uint8_t, uint64_t);

extern unsigned char DAT_142c70058[];

uint64_t FUN_1402ebe30(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = arg2;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c70058);
    FUN_140151bd0(0x5b, arg1);
    return arg1;
}
}   // namespace f4m_1402ebe30

// @f4 0x1402ebea0
namespace f4m_1402ebea0 {
struct EventSinkStorage
{
    void* entries;
    uint32_t count;
    uint32_t capacity;
};

struct EventLock
{
    uint32_t state;
};

EventSinkStorage* FUN_141b10fd0(EventSinkStorage* storage);
EventLock* FUN_141b10d00(EventLock* lock);

struct EventSinkQueue
{
    EventSinkStorage storage;
    EventLock lock;

    EventSinkQueue()
    {
        FUN_141b10fd0(&storage);
        FUN_141b10d00(&lock);
    }
};

struct EventDispatcher
{
    EventSinkQueue active;
    EventSinkQueue pendingAdds;
    EventSinkQueue pendingRemovals;
    void* currentEvent;
    bool dispatching;
    uint8_t dispatchLimit;
    bool notifying;

    EventDispatcher() : currentEvent(0), dispatching(false), dispatchLimit(10), notifying(false) {}
    EventDispatcher* FUN_1402ebea0();
};

EventDispatcher* EventDispatcher::FUN_1402ebea0()
{
    this->EventDispatcher::EventDispatcher();
    return this;
}
}   // namespace f4m_1402ebea0

// @f4 0x1402ebf10
namespace f4m_1402ebf10 {
struct ListNode {
    void* field_0;
    ListNode* next;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void FUN_1402ebf10(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            FUN_1402ebf10(node);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace f4m_1402ebf10

// @f4 0x1402ebfb0
namespace f4m_1402ebfb0 {
struct BSResource_ID;  // BSResource::ID
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSResource::ID, BSTArrayHeapAllocator>
struct BSResource_IDArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1402ebfb0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSResource_IDArray::FUN_1402ebfb0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1402ebfb0

// @f4 0x1402ebff0
namespace f4m_1402ebff0 {
// ConcreteFormFactory<BGSDebris,91>'s vftable. // src: PDB 1.10.155
extern const void* DAT_142c70058[];

// IFormFactory::UnregisterFormFactory  // src: PDB 1.10.155
extern void FUN_140151c30(signed char aFormType);
// IFormFactory::~IFormFactory  // src: PDB 1.10.155
extern void FUN_140151af0(void* pthis);

// src: PDB 1.10.155
struct ConcreteFormFactory {
    const void** vftable;
};

void FUN_1402ebff0(ConcreteFormFactory* pthis) {
    pthis->vftable = DAT_142c70058;
    FUN_140151c30(0x5b);
    FUN_140151af0(pthis);
}
}   // namespace f4m_1402ebff0
