// src/f4staging/f4blk_140050000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include "BSScrapArray.h"
#include <limits.h>
#include "TESForm.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "BaseFormComponent.h"

// @f4 0x1400501b0
namespace f4m_1400501b0 {
// src: PC_PDB_2019 0x1400501b0

const char* __fastcall BGSMod_Filter_Compiler_ScanAndType(
    void* unused,
    const char* in,
    char* out,
    int32_t* state) {
    bool done = false;
    bool inQuotes = false;
    *state = 0xFF;
    do {
        char ch = *in++;
        switch (*state) {
        case 0:
            if (ch == '\0') {
                in = nullptr;
                done = true;
            } else if (ch == ',') {
                ch = '\0';
                done = true;
            } else if ((uint8_t)(ch - '0') > 9) {
                *state = 0xFF;
                ch = '\0';
                done = true;
            }
            break;
        case 1:
            if (ch == '\0') {
                in = nullptr;
                done = true;
            } else if (ch == ',') {
                ch = '\0';
                done = true;
            } else if (ch == '.') {
                *state = 0;
            } else if ((uint8_t)(ch - '0') > 9) {
                *state = 0xFF;
                ch = '\0';
                done = true;
            }
            break;
        case 2:
            if (inQuotes) {
                if (ch == '\0') {
                    *state = 0xFF;
                    done = true;
                } else if (ch == '"') {
                    inQuotes = false;
                    ch = '\0';
                    done = true;
                }
            } else if (ch == '\0') {
                in = nullptr;
                done = true;
            }
            break;
        case 0xFF:
            if (ch == '\0') {
                in = nullptr;
                done = true;
            } else if (ch == ',') {
                ch = '\0';
                done = true;
            } else if (ch == '-') {
                *state = 1;
            } else if ((uint8_t)(ch - '0') <= 9) {
                *state = 1;
            } else if (ch == '"') {
                *state = 2;
                inQuotes = true;
                continue;
            } else if ((ch == 'T' || ch == 't') && _strnicmp(in, "rue", 3) == 0) {
                ch = '1';
                *state = 1;
                in += 3;
            } else if ((ch == 'F' || ch == 'f') && _strnicmp(in, "alse", 4) == 0) {
                ch = '0';
                *state = 1;
                in += 4;
            } else {
                *state = 2;
            }
            break;
        }
        *out++ = ch;
    } while (!done);
    return (*state == 0xFF) ? nullptr : in;
}
}   // namespace f4m_1400501b0

// @f4 0x140050470
namespace f4m_140050470 {
struct MemoryManager;
struct InstanceResourceOwner;
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
extern void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);
template <class T>
T& ResourceField(InstanceResourceOwner* object, size_t offset)
{
    return *reinterpret_cast<T*>(reinterpret_cast<uint8_t*>(object) + offset);
}

// src: reasoned name; clears the owned resource and its validity flag.
void ReleasePrimaryInstanceResource(InstanceResourceOwner* object)
{
    void* resource = ResourceField<void*>(object, 0x18);
    ResourceField<uint8_t>(object, 0x28) = 0;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, resource, false);
    ResourceField<void*>(object, 0x18) = 0;
}
}   // namespace f4m_140050470

// @f4 0x140050810
namespace f4m_140050810 {
// src: Modding community restricted keyword flag.
class BGSKeyword : public TESForm {
public:
    bool IsRestricted() const { return ((iFormFlags >> 15) & 1) != 0; }
};

// src: PC_PDB_2019 base component and full name layout.
class TESFullName : public BaseFormComponent {
public:
    BSFixedString fullName;
};

// src: Modding community tuple layout.
template <class First, class Second>
struct BSTTuple {
    First first;
    Second second;
};

// src: PC_PDB_2019 layout, with the shared scrap allocator and array base.
template <class T>
struct BSScrapArray : BSScrapArrayAllocator, BSTArrayBase {
    const T* GetData() const { return static_cast<const T*>(data); }
};

// src: PC_PDB_2019
struct INSTANCE_FILTER {
    unsigned int GetKeywordChance(BGSKeyword* keyword) const;

    unsigned int uiLevelOverride;
    unsigned char cTierStartLevel;
    unsigned char cAltLevelsPerTier;
    bool bEpic;
    BSScrapArray<BSTTuple<BGSKeyword*, unsigned int> > KeywordChanceA;
};

namespace BGSMod {

// src: Modding community object modifier container layout.
class Container {
public:
    struct Data;
    Data* properties;
    unsigned int propertyCount;
};

namespace Template {

class Item;

// src: Reasoned name for the parent template's item collection.
class Items : public BaseFormComponent {
public:
    BSTArrayHeapAllocator items;
};

struct KeywordFilter {
    bool& passes;
    const INSTANCE_FILTER& filter;

    bool operator()(BGSKeyword* keyword) const {
        if (keyword && keyword->IsRestricted())
            passes = filter.GetKeywordChance(keyword) != 0;
        return passes;
    }
};

// src: PC_PDB_2019
class Item : public TESFullName, public Container {
public:
    bool PassesFilter(const INSTANCE_FILTER& arFilter) const;
    bool HasNameKeyword(const BGSKeyword* keyword) const;

    // src: Reasoned parent item lookup.
    const Item* GetParent() const {
        if (pParentTemplate) {
            const unsigned short parentIndex = usParent;
            if (parentIndex != USHRT_MAX)
                return static_cast<Item**>(pParentTemplate->items.data)[parentIndex];
        }
        return nullptr;
    }

    // src: PC_PDB_2019 keyword visitor.
    template <class Visitor>
    void ForNameKeyword(Visitor visit, bool includeParents) const;

    Items* pParentTemplate;
    BGSKeyword** pNameKeywordA;
    unsigned short usParent;
    unsigned char cLevelMin;
    unsigned char cLevelMax;
    unsigned char cKeywords;
    unsigned char cTierStartLevel;
    unsigned char cAltLevelsPerTier;
    bool bDefault : 1;
    bool bFullNameEditorOnly : 1;
};

}
}

void FUN_1400521e0(const BGSMod::Template::Item* item, BGSMod::Template::KeywordFilter filter, bool includeParents);

template <class Visitor>
void BGSMod::Template::Item::ForNameKeyword(Visitor visit, bool includeParents) const
{
    if (cKeywords) {
        for (unsigned int index = 0; index < cKeywords; ++index) {
            if (!visit(pNameKeywordA[index]))
                return;
        }
    }

    const Item* parent = includeParents ? GetParent() : nullptr;
    if (!parent)
        return;
    FUN_1400521e0(parent, visit, true);
}

// src: PC_PDB_2019 0x140050810
bool BGSMod::Template::Item::PassesFilter(const INSTANCE_FILTER& arFilter) const
{
    bool bpasses = true;
    KeywordFilter filter = {bpasses, arFilter};
    ForNameKeyword(filter, true);

    if (bpasses) {
        unsigned int count = arFilter.KeywordChanceA.size;
        if (count) {
            const BSTTuple<BGSKeyword*, unsigned int>* chances = arFilter.KeywordChanceA.GetData();
            for (unsigned int index = 0; index < count; ++index) {
                BGSKeyword* keyword = chances[index].first;
                if (keyword && chances[index].second >= 100)
                    bpasses = HasNameKeyword(keyword);
                if (!bpasses)
                    index = count;
            }
        }
    }
    return bpasses;
}
}   // namespace f4m_140050810

// @f4 0x140050950
namespace f4m_140050950 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x28];
	unsigned __int64 u28;
	char pad30[0x4];
	unsigned char u34;
};

struct Arg1
{
	char pad00[0x18];
	unsigned __int64 u18;
	char pad20[0x8];
	unsigned char u28;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_141b0f450(void*, void*);

void FUN_140050950(Object* apThis, Arg1* apArg1)
{
	unsigned __int64 v0 = apThis->u28;
	apThis->u34 = 0;
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)v0, false);
	apThis->u28 = 0;
	unsigned char v1 = apArg1->u28;
	if ((unsigned char)v1)
	{
	apThis->u34 = (unsigned char)v1;
	unsigned __int64 v2 = apArg1->u18;
	apThis->u28 = v2;
	apArg1->u18 = 0;
	apArg1->u28 = 0;
	}
}
}   // namespace f4m_140050950

// @f4 0x1400509e0
namespace f4m_1400509e0 {
struct MemoryManager;
struct InstanceResourceOwner;
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
extern void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);
template <class T>
T& ResourceField(InstanceResourceOwner* object, size_t offset)
{
    return *reinterpret_cast<T*>(reinterpret_cast<uint8_t*>(object) + offset);
}

// src: reasoned name; clears the owned resource and its validity flag.
void ReleaseSecondaryInstanceResource(InstanceResourceOwner* object)
{
    void* resource = ResourceField<void*>(object, 0x28);
    ResourceField<uint8_t>(object, 0x34) = 0;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, resource, false);
    ResourceField<void*>(object, 0x28) = 0;
}
}   // namespace f4m_1400509e0

// @f4 0x140050a40
namespace f4m_140050a40 {
class BGSKeyword;

namespace BGSMod {
namespace Template {

class Item;

class Items_140050a40 {
public:
    uint8_t pad0[0x8];
    Item** pItems; // +0x8
};

class Item {
public:
    unsigned char GetCalcLevelMin() const;

    const Item* GetParent() const
    {
        if (pParentTemplate && usParent != 0xffff) {
            return pParentTemplate->pItems[usParent];
        }
        return 0;
    }

    uint8_t pad0[0x20];
    Items_140050a40* pParentTemplate; // +0x20
    uint8_t pad28[0x8];
    unsigned short usParent; // +0x30
    unsigned char cLevelMin; // +0x32
    unsigned char cLevelMax; // +0x33
    unsigned char cKeywords; // +0x34
    unsigned char cTierStartLevel; // +0x35
    unsigned char cAltLevelsPerTier; // +0x36
    bool bDefault : 1;
    bool bFullNameEditorOnly : 1;
};

unsigned char Item::GetCalcLevelMin() const
{
    int level;
    if (cLevelMin) {
        level = cLevelMin;
    } else {
        const Item* parent = GetParent();
        if (!parent) {
            return 0;
        }
        level = parent->GetCalcLevelMin();
    }
    return static_cast<unsigned char>(level);
}

}
}
}   // namespace f4m_140050a40

// @f4 0x140050a90
namespace f4m_140050a90 {
// src: RTTI
class BGSKeyword;

namespace BGSMod {
namespace Template {

// src: PC_PDB_2019 BGSMod::Template::Item
class Item;

class Items_140050a90 {
public:
    char unk00[0x8];
    Item** pItems;
};

// src: PC_PDB_2019 BGSMod::Template::Item
class Item {
public:
    unsigned char GetCalcLevelMax() const;

    const Item* GetParent() const
    {
        if (pParentTemplate && usParent != 0xffff) {
            return pParentTemplate->pItems[usParent];
        }
        return 0;
    }

    char unk00[0x20];
    Items_140050a90* pParentTemplate;
    BGSKeyword** pNameKeywordA;
    unsigned short usParent;
    unsigned char cLevelMin;
    unsigned char cLevelMax;
    unsigned char cKeywords;
    unsigned char cTierStartLevel;
    unsigned char cAltLevelsPerTier;
    bool bDefault : 1;
    bool bFullNameEditorOnly : 1;
};

// src: PC_PDB_2019 0x140050a90
unsigned char Item::GetCalcLevelMax() const
{
    int level;
    if (cLevelMax) {
        level = cLevelMax;
    } else {
        const Item* parent = GetParent();
        if (!parent) {
            return 0;
        }
        level = parent->GetCalcLevelMax();
    }
    return static_cast<unsigned char>(level);
}

}
}
}   // namespace f4m_140050a90

// @f4 0x140050ae0
namespace f4m_140050ae0 {
class BGSKeyword;

// src: RTTI; BSFixedString stores the display name.
class TESFullName : public BaseFormComponent {
    BSFixedString fullName;
};

namespace BGSMod {

// src: RTTI; the container stores the mod data and its owning form.
class Container {
    struct Data;
    Data* modData;
    TESForm* owner;
};

namespace Template {

class Item;

// src: reasoned names for the owning form and the template item table.
class Items {
public:
    TESForm* owner;
    Item** pItemA;
};

// src: PC_PDB_2019 0x140050ae0
class Item : public TESFullName, public Container {
public:
    bool CheckLevel(unsigned char aucTestLevel) const;
    unsigned char GetCalcLevelMin() const; // src: PC_PDB_2019 0x140050a40
    unsigned char GetCalcLevelMax() const; // src: PC_PDB_2019 0x140050a90

private:
    Items* pParentTemplate;
    BGSKeyword** pNameKeywordA;
    unsigned short usParent;
    unsigned char cLevelMin;
    unsigned char cLevelMax;
    unsigned char cKeywords;
    unsigned char cTierStartLevel;
    unsigned char cAltLevelsPerTier;
    bool bDefault : 1;
    bool bFullNameEditorOnly : 1;
};

// src: PC_PDB_2019 0x140050ae0
bool Item::CheckLevel(unsigned char aucTestLevel) const
{
    bool passesLevel = true;
    if (aucTestLevel != 0) {
        const unsigned short noParent = 0xFFFF; // src: reasoned name for the invalid parent index.
        unsigned char minLevel = cLevelMin;
        if (minLevel == 0) {
            const Item* parent = pParentTemplate && usParent != noParent
                ? pParentTemplate->pItemA[usParent]
                : nullptr;
            minLevel = parent ? parent->GetCalcLevelMin() : 0;
        }

        unsigned char maxLevel = cLevelMax;
        if (maxLevel == 0) {
            const Item* parent = pParentTemplate && usParent != noParent
                ? pParentTemplate->pItemA[usParent]
                : nullptr;
            maxLevel = parent ? parent->GetCalcLevelMax() : 0;
        }

        if (maxLevel != 0) {
            passesLevel = aucTestLevel <= maxLevel;
        }
        if (passesLevel && minLevel != 0) {
            passesLevel = aucTestLevel >= minLevel;
        }
    }
    return passesLevel;
}

}
}
}   // namespace f4m_140050ae0

// @f4 0x140050bd0
namespace f4m_140050bd0 {
// Looks up an element by index; null for a missing table or the sentinel index. // src: reasoned name

struct EntryTable {
    void* unused;
    void** entries;
};

void* LookupElement(void* self)
{
    void* result = 0;
    EntryTable* table = *(EntryTable**)((char*)self + 0x20);
    if (table) {
        unsigned short index = *(unsigned short*)((char*)self + 0x30);
        if (index != 0xffff)
            result = table->entries[index];
    }
    return result;
}
}   // namespace f4m_140050bd0

// @f4 0x140050c00
namespace f4m_140050c00 {
struct Node;
struct NodeTable
{
    uint64_t capacity;
    Node** entries;
};

struct Node
{
    void* dispatch;
    uint32_t references;
    const char* name;
    void* parentObject;
    NodeTable* ancestors;
    uint64_t flags;
    uint16_t parentIndex;

    Node* Parent() const
    {
        NodeTable* table = ancestors;
        Node* parent;
        if (table && parentIndex != 0xffff)
            parent = table->entries[parentIndex];
        else
            parent = 0;
        return parent;
    }
};

bool FUN_140050c00(const Node* node, const Node* ancestor)
{
    bool found = false;
    Node* parent = node->Parent();
    while (parent && !found)
    {
        if (ancestor == parent)
            found = true;
        else
            parent = parent->Parent();
    }
    return found;
}
}   // namespace f4m_140050c00

// @f4 0x140050c80
namespace f4m_140050c80 {
struct Sub_140050c80
{
    char pad[0x10];
};

struct Src_140050c80
{
    char pad0[0x20];
    uint8_t b20;
    uint8_t pad21;
    uint8_t b22;
    uint8_t pad23;
    uint16_t w24;
    uint8_t b26;
    uint8_t b27;
    uint8_t pad28;
    uint8_t b29;
    uint8_t b2a;
};

struct Dst_140050c80
{
    char pad0[0x10];
    Sub_140050c80 sub;
    char pad20[0x30 - 0x20];
    uint16_t w30;
    uint8_t b32;
    uint8_t b33;
    uint8_t pad34;
    uint8_t b35;
    uint8_t b36;
    uint8_t flag0 : 1;
    uint8_t flag1 : 1;

    void FUN_140050c80(Src_140050c80* src);
};

void FUN_14004a6c0(Sub_140050c80* sub);
void FUN_140050950(Dst_140050c80* dst, Src_140050c80* src);

void Dst_140050c80::FUN_140050c80(Src_140050c80* src)
{
    FUN_14004a6c0(&sub);
    FUN_140050950(this, src);
    b32 = src->b20;
    b33 = src->b22;
    w30 = src->w24;
    b35 = src->b26;
    b36 = src->b27;
    flag1 = src->b2a;
    flag0 = src->b29;
}
}   // namespace f4m_140050c80

// @f4 0x140050d00
namespace f4m_140050d00 {
// src: PC_PDB_2019 0x140050d00
// Shared/FormComponents/BGSMod_Template.cpp

class BGSKeyword;

namespace BSStreamer
{
class ScrapStreamer;
}

namespace BGSMod
{
namespace Template
{
class Items;
}

class Container
{
public:
    struct Data
    {
        void* pUnk00;               // 0x00
        void* pUnk08;               // 0x08
        unsigned int uiUnk10;       // 0x10
        unsigned int uiUnk14;       // 0x14

        Data()
        {
            pUnk00 = 0;
            pUnk08 = 0;
            uiUnk10 = 0;
            uiUnk14 = 0;
        }
    };

    void Set(const Data& arData);

protected:
    void LoadMods(BSStreamer::ScrapStreamer& arStream);

public:
    void* pUnk00;                   // 0x00
    void* pUnk08;                   // 0x08
};
} // namespace BGSMod

class TESFullName
{
public:
    void* pUnk00;                   // 0x00
    const char* pName;              // 0x08
};

struct FORM
{
    unsigned int uiType;            // 0x00
    unsigned int uiSize;            // 0x04
    unsigned int uiFlags;           // 0x08
    unsigned int uiFormID;          // 0x0c
    unsigned int uiVersionControl;  // 0x10
    unsigned short usVersion;       // 0x14
    unsigned short usUnknown;       // 0x16
};

struct TESFileMap
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1c;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
    unsigned int unk2c;
};

class TESFile
{
public:
    unsigned int m_lastError;           // 0x000
    TESFile* pThreadSafeParent;         // 0x008
    TESFileMap ThreadSafeFileMap;       // 0x010
    void* spPageCache;                  // 0x040
    void* m_pLockedFile;                // 0x048
    void* m_pFile;                      // 0x050
    void* pFormUserDataBitArray;        // 0x058
    void* pFormVersionBitArray;         // 0x060
    void* pFormIDBitArray;              // 0x068
    char m_Filename[260];               // 0x070
    char m_Path[260];                   // 0x174
    char* m_pBuffer;                    // 0x278
    unsigned int m_uiBufferAllocSize;   // 0x280
    unsigned int m_firstCellOffset;     // 0x284
    unsigned int m_currCellOffset;      // 0x288
    unsigned int unk28c;                // 0x28c
    void* m_pCurrCell;                  // 0x290
    unsigned int m_currRefOffset;       // 0x298
    FORM m_currentform;                 // 0x29c
    unsigned int m_currentchunkID;      // 0x2b4
    unsigned int m_actualChunkSize;     // 0x2b8
};

namespace BSStreamer
{
class ScrapStreamer
{
public:
    unsigned long long pBuffer;     // 0x00
    unsigned int uiSize;            // 0x08
    unsigned int uiUnk0C;           // 0x0c
    unsigned char* pCursor;         // 0x10
    unsigned short usVersion;       // 0x18
    unsigned short usUnk1A;         // 0x1a
    unsigned int uiUnk1C;           // 0x1c
};
} // namespace BSStreamer

namespace BGSMod
{
namespace Template
{
class Item : public TESFullName, public BGSMod::Container
{
public:
    struct Data : Container::Data
    {
        BGSKeyword** pNameKeywordA;         // 0x18
        unsigned short usLevelMin;          // 0x20
        unsigned short usLevelMax;          // 0x22
        unsigned short usParent;            // 0x24
        unsigned char cTierStartLevel;      // 0x26
        unsigned char cAltLevelsPerTier;    // 0x27
        unsigned char cKeywords;            // 0x28
        bool bDefault;                      // 0x29
        bool bFullNameEditorOnly;           // 0x2a

        Data()
        {
            pNameKeywordA = 0;
            usLevelMin = 0;
            usLevelMax = 0;
            usParent = 0xffff;
            cTierStartLevel = 0;
            cAltLevelsPerTier = 0;
            cKeywords = 0;
            bDefault = false;
            bFullNameEditorOnly = false;
        }
    };

    Items* pParentTemplate;             // 0x20
    BGSKeyword** pNameKeywordA;         // 0x28
    unsigned short usParent;            // 0x30
    unsigned char cLevelMin;            // 0x32
    unsigned char cLevelMax;            // 0x33
    unsigned char cKeywords;            // 0x34
    unsigned char cTierStartLevel;      // 0x35
    unsigned char cAltLevelsPerTier;    // 0x36
    bool bDefault : 1;                  // 0x37
    bool bFullNameEditorOnly : 1;       // 0x37

protected:
    void Load(TESFile* apFile);
};
} // namespace Template
} // namespace BGSMod

extern "C"
{
    int FUN_1401316e0(TESFile* pFile);
    bool FUN_140131730(TESFile* pFile);
    bool FUN_1401317f0(TESFile* pFile, void* pData, unsigned int uiSize);
    void FUN_140159870(void* pFullName, TESFile* pFile);
    void FUN_140050580(void* pData, BSStreamer::ScrapStreamer* pStream);
    void FUN_14004a6c0(void* pContainer, const void* pData);
    void FUN_14004b120(void* pContainer, BSStreamer::ScrapStreamer* pStream);
    void FUN_141b47f50(BSStreamer::ScrapStreamer* pStream);
    void FUN_141b47fb0(BSStreamer::ScrapStreamer* pStream);
    void FUN_141b0f450(char* cbuffer, unsigned int* fence);
    void FUN_141b0f2e0(char* cbuffer, void* pBlock, bool abUnk);
    extern unsigned int DAT_1438cce00;
    extern char DAT_1438cc980[];
}

void BGSMod::Template::Item::Load(TESFile* apFile)
{
    unsigned int uiChunk = (unsigned int)FUN_1401316e0(apFile);
    Data data;

    if (uiChunk == 0x4d54424f)
    {
        FUN_1401317f0(apFile, &data.uiUnk10, 8);
        FUN_140131730(apFile);
        uiChunk = (unsigned int)FUN_1401316e0(apFile);
    }

    if ((unsigned int)FUN_1401316e0(apFile) == 0x4654424f)
    {
        FUN_140131730(apFile);
        data.bFullNameEditorOnly = true;
        uiChunk = (unsigned int)FUN_1401316e0(apFile);
    }

    if (uiChunk == 0x4c4c5546)
    {
        FUN_140159870(this, apFile);
        FUN_140131730(apFile);
        FUN_1401316e0(apFile);
    }

    BSStreamer::ScrapStreamer stream;
    stream.uiSize = apFile->m_actualChunkSize;
    FUN_141b47f50(&stream);
    stream.pCursor = (unsigned char*)stream.pBuffer;
    stream.usVersion = apFile->m_currentform.usVersion;
    FUN_1401317f0(apFile, stream.pCursor, stream.uiSize);

    FUN_140050580(&data, &stream);
    BGSMod::Container::Set(data);

    BGSKeyword** pOldKeywords = pNameKeywordA;
    cKeywords = 0;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(DAT_1438cc980, pOldKeywords, false);
    pNameKeywordA = 0;

    if (data.cKeywords)
    {
        cKeywords = data.cKeywords;
        data.cKeywords = 0;
        pNameKeywordA = data.pNameKeywordA;
        data.pNameKeywordA = 0;
    }

    cLevelMin = (unsigned char)data.usLevelMin;
    cLevelMax = (unsigned char)data.usLevelMax;
    usParent = data.usParent;
    cTierStartLevel = data.cTierStartLevel;
    cAltLevelsPerTier = data.cAltLevelsPerTier;
    bDefault = data.bDefault;
    bFullNameEditorOnly = data.bFullNameEditorOnly;

    BGSMod::Container::LoadMods(stream);

    if (apFile->m_currentform.usVersion < 0x3e)
        bDefault = false;

    FUN_140131730(apFile);
    FUN_141b47fb0(&stream);
}
}   // namespace f4m_140050d00

// @f4 0x140050ef0
namespace f4m_140050ef0 {
class TESFile;

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESFileContainer
{
public:
    void* pFileA;  // meaning guessed: list of source files
};

class TESForm : public BaseFormComponent
{
public:
    TESFile* GetFile(int aiIndex);
    static void AddCompileIndex(unsigned int& aruiFormID, TESFile* apFile);
    static TESForm* GetFormByNumericID(unsigned int auiFormID);

    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class BGSKeyword : public TESForm
{
};

class BGSLocalizedString
{
public:
    const char* pData;  // meaning guessed
};

class TESFullName : public BaseFormComponent
{
public:
    BGSLocalizedString cFullName;
};

class BSDataBufferHeapAllocator;

template<int N, class Allocator>
class BSTDataBuffer
{
public:
    void* pBuffer;
    unsigned int uiSize;
};

namespace BGSMod
{
    class Container : public BSTDataBuffer<2, BSDataBufferHeapAllocator>
    {
    protected:
        void Init(TESForm* apOwner);
    };

    namespace Template
    {
        class Item;

        class Items : public BaseFormComponent
        {
        public:
            Item** ppItemA;  // array data; meaning guessed
        };

        class Item : public TESFullName, public Container
        {
        public:
            Item* GetParentItem() const
            {
                if (pParentTemplate && usParent != 0xffff)
                    return pParentTemplate->ppItemA[usParent];
                return 0;
            }

            unsigned char GetCalcLevelMin() const
            {
                return !cLevelMin ? (GetParentItem() ? GetParentItem()->GetCalcLevelMin() : 0) : cLevelMin;
            }

            unsigned char GetCalcLevelMax() const
            {
                return !cLevelMax ? (GetParentItem() ? GetParentItem()->GetCalcLevelMax() : 0) : cLevelMax;
            }

        protected:
            void Init(TESForm* apOwner);

        public:
            Items* pParentTemplate;
            BGSKeyword** pNameKeywordA;
            unsigned short usParent;
            unsigned char cLevelMin;
            unsigned char cLevelMax;
            unsigned char cKeywords;
            unsigned char cTierStartLevel;
            unsigned char cAltLevelsPerTier;
            bool bDefault : 1;
            bool bFullNameEditorOnly : 1;
        };
    }
}

// src: PC_PDB_2019 0x140050ef0
void BGSMod::Template::Item::Init(TESForm* apOwner)
{
    Container::Init(apOwner);
    cLevelMin = GetCalcLevelMin();
    cLevelMax = GetCalcLevelMax();

    // Keyword slots hold form IDs until the owner is resolved.
    for (unsigned int i = 0; i < cKeywords; ++i)
    {
        BGSKeyword*& rpKeyword = pNameKeywordA[i];
        unsigned int uitempInt = static_cast<unsigned int>(reinterpret_cast<uintptr_t>(rpKeyword));
        if (uitempInt && apOwner)
        {
            TESForm::AddCompileIndex(uitempInt, apOwner->GetFile(-1));
            rpKeyword = dynamic_cast<BGSKeyword*>(TESForm::GetFormByNumericID(uitempInt));
        }
    }
}
}   // namespace f4m_140050ef0
