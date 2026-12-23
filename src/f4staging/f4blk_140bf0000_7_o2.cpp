// src/f4staging/f4blk_140bf0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include <string.h>
#include <intrin.h>

// @f4 0x140bf79b0
namespace f4m_140bf79b0 {
extern void FUN_141289c70(void *object, void *first, void *second, void *third,
                          float scale);
// src: reasoned — initializes a base object and its trailing identifier and
// word fields.
void *InitializeTrailingWordRecord(void *object, void *first, void *second,
                                   void *third, float scale,
                                   uint32_t identifier, uint16_t low,
                                   uint16_t middle, uint16_t high) {
  FUN_141289c70(object, first, second, third, scale);
  uint8_t *data = static_cast<uint8_t *>(object);
  *reinterpret_cast<uint32_t *>(data + 0x40) = 0;
  *reinterpret_cast<uint32_t *>(data + 0x44) = identifier;
  *reinterpret_cast<uint16_t *>(data + 0x48) = low;
  *reinterpret_cast<uint16_t *>(data + 0x4A) = middle;
  *reinterpret_cast<uint16_t *>(data + 0x4C) = high;
  return object;
}
}   // namespace f4m_140bf79b0

// @f4 0x140bf7a10
namespace f4m_140bf7a10 {
// src: PC_PDB_2019 (TESFile: the file name at 0x70)
class TESFile
{
public:
    char cData00[0x70];
    char cFilename[0x104];   // 0x70
};

// src: PC_PDB_2019 (TESDataHandler)
class TESDataHandler
{
public:
    TESFile* GetCompiledFileForFormID(unsigned int auiFormID);
};

extern TESDataHandler* DAT_1458cf080;   // the data handler singleton

// src: PC_PDB_2019 (BSGameDataSystemUtility)
class BSGameDataSystemUtility
{
public:
    static bool IsCCFile(const char* apFilename);
    static const char* GetDLCMasterFile(unsigned int auiIndex);
};

// src: PC_PDB_2019 (BGSKeyword, BGSConstructibleObject)
class BGSKeyword : public TESForm
{
};

class BGSConstructibleObject : public TESForm
{
};

namespace Workshop
{
    class WorkshopMenuNode;

    // src: PC_PDB_2019 (BSTArray<Workshop::WorkshopMenuNode*, BSTArrayHeapAllocator>: data, capacity, size)
    class WorkshopMenuNodeArray
    {
    public:
        class const_iterator
        {
        public:
            explicit const_iterator(WorkshopMenuNode* const* apItem) : pItem(apItem) {}
            bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
            const_iterator& operator++()
            {
                ++pItem;
                return *this;
            }
            WorkshopMenuNode* operator*() const { return *pItem; }

            WorkshopMenuNode* const* pItem;
        };

        bool empty() const { return size == 0; }
        const_iterator begin() const { return const_iterator(size == 0 ? 0 : data); }
        const_iterator end() const { return const_iterator(size == 0 ? 0 : data + size); }

        WorkshopMenuNode** data;   // 0x00
        unsigned int capacity;     // 0x08
        unsigned int pad0C;
        unsigned int size;         // 0x10
    };

    // src: PC_PDB_2019 (Workshop::WorkshopMenuNode, 0x50 bytes)
    class WorkshopMenuNode
    {
    public:
        BGSKeyword* pFilterKeyword;                       // 0x00
        WorkshopMenuNode* pParent;                        // 0x08
        WorkshopMenuNodeArray ChildA;                     // 0x10
        BGSConstructibleObject* pRecipe;                  // 0x28
        BGSConstructibleObject* pSourceFormListRecipe;    // 0x30
        TESForm* pForm;                                   // 0x38
        unsigned int uiUniqueID;                          // 0x40
        unsigned short uiRow;                             // 0x44
        unsigned short uiColumn;                          // 0x46
        bool bSelected;                                   // 0x48
    };

    unsigned int GetWorkshopMenuNodeOriginFileIndex(const WorkshopMenuNode& arNode);
}

enum
{
    ORIGIN_BASE_GAME = 0,
    ORIGIN_CREATION_CLUB = 8,
    ORIGIN_MIXED = 0xfffffffe,
    DLC_MASTER_COUNT = 7,
};

// The lambda the function below keeps as getIsFormNew (it captures nothing): the file a form comes from.
struct GetIsFormNew
{
    unsigned int FUN_140bf7bb0(const TESForm* apForm) const
    {
        unsigned int uiIndex = ORIGIN_BASE_GAME;
        if (apForm && (apForm->iFormID & 0xff000000) > 0)
        {
            const char* pFilename = DAT_1458cf080->GetCompiledFileForFormID(apForm->iFormID)->cFilename;
            if (BSGameDataSystemUtility::IsCCFile(pFilename))
            {
                uiIndex = ORIGIN_CREATION_CLUB;
            }
            else
            {
                uiIndex = static_cast<unsigned int>(-1);
                for (unsigned int i = 0; uiIndex == static_cast<unsigned int>(-1) && i < DLC_MASTER_COUNT; ++i)
                {
                    if (!_stricmp(pFilename, BSGameDataSystemUtility::GetDLCMasterFile(i)))
                        uiIndex = i + 1;
                }
            }
        }
        return uiIndex;
    }
};

// The file a workshop menu node's content comes from: 0 for the base game, 1-7 for a DLC master, 8 for a Creation Club
// file (-1 for any other plugin); -2 when its children come from different ones.
// src: PC_PDB_2019 0x140bf7a10
unsigned int Workshop::GetWorkshopMenuNodeOriginFileIndex(const WorkshopMenuNode& arNode)
{
    const GetIsFormNew getIsFormNew = {};

    unsigned int uiIndex;
    if (arNode.ChildA.empty() && arNode.pRecipe)
    {
        uiIndex = getIsFormNew.FUN_140bf7bb0(arNode.pRecipe);
        if (!uiIndex)
            uiIndex = getIsFormNew.FUN_140bf7bb0(arNode.pForm);
    }
    else
    {
        uiIndex = getIsFormNew.FUN_140bf7bb0(arNode.pFilterKeyword);
    }
    if (!uiIndex)
    {
        for (WorkshopMenuNodeArray::const_iterator it = arNode.ChildA.begin(), itEnd = arNode.ChildA.end(); it != itEnd; ++it)
        {
            const unsigned int uiChildIndex = GetWorkshopMenuNodeOriginFileIndex(**it);
            if (uiChildIndex)
            {
                if (!uiIndex)
                    uiIndex = uiChildIndex;
                else if (uiIndex != uiChildIndex)
                    return ORIGIN_MIXED;
            }
        }
    }
    return uiIndex;
}
}   // namespace f4m_140bf7a10

// @f4 0x140bf7bb0
namespace f4m_140bf7bb0 {
struct Form {
    uint8_t pad0[0x14];
    uint32_t flags;
};

extern void* DAT_1458cf080;
uint8_t* FUN_14011ae30(void*, uint32_t);
uint8_t FUN_14292baa0(const char*);
const char* FUN_14292bca0(uint32_t);
extern "C" __declspec(dllimport) int __cdecl _stricmp(const char*, const char*);

static inline uint8_t Cond_1(const char* name)
{
    return FUN_14292baa0(name) != 0;
}

uint32_t FUN_140bf7bb0(void* apArg1, Form* form)
{
    int i = 0;
    int ret_p2;
    if (form && ((&form->flags)[0] & 0xff000000) > 0u)
    {
        auto t1 = (&form->flags)[0];
        uint8_t* __restrict base = FUN_14011ae30(DAT_1458cf080, t1);
        const char* name = (const char*)(0x70 + base);
        if (Cond_1(name))
            { ret_p2 = i + 8; goto exit_p2; }
        uint32_t found = -1;
        do
        {
            if ((uint32_t)i >= 7)
                break;
            const char* s = FUN_14292bca0((uint32_t)i);
            if (_stricmp(name, s) == 0)
                found = i + 1;
            i++;
        } while (found == -1);
        { ret_p2 = found; goto exit_p2;
    }
    return i;
}
    ret_p2 = i;
    exit_p2:
    return ret_p2;
}
}   // namespace f4m_140bf7bb0

// @f4 0x140bf7c70
namespace f4m_140bf7c70 {
class Inner050
{
public:
    virtual void unknown000();
    virtual bool unknown008(uint64_t value, bool flag);
};

class Object
{
public:
    uint8_t unknown000[0x1a];
    uint8_t unknown01a;
    uint8_t unknown01b[0x35];
    Inner050 unknown050;
};

extern "C" uint64_t DAT_1458dfaf0;

uint64_t FUN_1401eec50(Object* object);

bool FUN_140bf7c70(Object* object)
{
    if (object)
    {
        Object* checked = (object->unknown01a == 0x41) ? object : nullptr;
        if (checked && !FUN_1401eec50(object))
            return false;
        uint64_t value = DAT_1458dfaf0;
        if (!value || !object->unknown050.unknown008(value, false))
            return true;
    }
    return false;
}
}   // namespace f4m_140bf7c70

// @f4 0x140bf7cd0
namespace f4m_140bf7cd0 {
class Object_140bfd5b0;

struct AlphaProperty_140bf7cd0 {
    void* vtable;                    
    uint32_t refCount;               
    uint32_t unk0c;                  
    uint8_t unk10[0x18];             
    uint16_t flags;                  
    uint8_t unk2a;                   
    uint8_t unk2b;                   
    uint32_t unk2c;                  
};

struct AlphaVtable_140bf7cd0 {
    void* unk00;                     
    void (*Release)(AlphaProperty_140bf7cd0* object);  
};

struct PropertyHolder_140bf7cd0 {
    AlphaProperty_140bf7cd0** property;  
    float alpha;                         
};

extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;
extern uint8_t DAT_142c5e0f8;

void FUN_141b0f450(void* manager, int* state);
void* FUN_141b0efd0(void* allocator, uint32_t size, uint32_t flags, uint32_t extra);
void FUN_141b97f10(void* object);
int FUN_140bfd5b0(Object_140bfd5b0*, void*);

void FUN_140bf7cd0(void* target, float alpha)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    AlphaProperty_140bf7cd0* created = (AlphaProperty_140bf7cd0*)FUN_141b0efd0(&DAT_1438cc980, 0x30, 0, 0);
    if (created) {
        FUN_141b97f10(created);
        created->vtable = &DAT_142c5e0f8;
        (&created->flags)[0] = 0xec;
        created->unk2a = 0;
    } else {
        created = 0;
    }

    AlphaProperty_140bf7cd0* property = created;

    if (created)
        _InterlockedIncrement(reinterpret_cast<long*>(&created->refCount));

    property->flags |= 1;

    PropertyHolder_140bf7cd0 holder;
    holder.alpha = alpha;
    holder.property = &property;

    FUN_140bfd5b0(reinterpret_cast<Object_140bfd5b0*>(target), &holder);

    AlphaProperty_140bf7cd0* released = property;
    if (released && _InterlockedDecrement(reinterpret_cast<long*>(&released->refCount)) == 0)
        ((AlphaVtable_140bf7cd0*)released->vtable)->Release(released);
}
}   // namespace f4m_140bf7cd0

// @f4 0x140bf7dd0
namespace f4m_140bf7dd0 {
extern "C" void FUN_1427bc560(void* self, void* ptr, bool flag);

extern "C" uint32_t FUN_140bf7dd0(void* self, void* arg)
{
    void* vtable = *reinterpret_cast<void**>(arg);
    void* inner = *reinterpret_cast<void**>(self);
    void* target = *reinterpret_cast<void**>(inner);
    void* obj = arg;
    reinterpret_cast<void(*)(void*, void*)>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(vtable) + 0x150))(obj, target);
    void* node = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(arg) + 0x138);
    if (node != nullptr) {
        void* p = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(node) + 0x58);
        FUN_1427bc560(node, p, true);
        void* nvtable = *reinterpret_cast<void**>(node);
        float f = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(self) + 8);
        reinterpret_cast<void(*)(void*, float)>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(nvtable) + 0x190))(node, f);
    }
    return 0;
}
}   // namespace f4m_140bf7dd0
