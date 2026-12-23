// src/f4staging/f4blk_142560000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <string.h>

// @f4 0x14256d1b0
namespace f4m_14256d1b0 {
// A user-content record: two identifiers and the size of the file behind it.
struct ContentInfo
{
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070;
    int32_t projectId;   // 0x78
    int32_t branchId;    // 0x7c
    uint64_t unk080;     // 0x80
    uint64_t fileSize;   // 0x88
};

// True when both identifiers are set and the content has a file behind it.
bool FUN_14256d1b0(ContentInfo* info)
{
    bool valid = false;
    if (info->projectId != -1 && info->branchId != -1)
    {
        if (info->fileSize > 0)
            valid = true;
    }
    return valid;
}
}   // namespace f4m_14256d1b0

// @f4 0x14256d1e0
namespace f4m_14256d1e0 {
extern "C" void FUN_140044040(void* self, const char* str, uint32_t flags);
extern "C" void* DAT_142c17d78;
extern "C" char DAT_142c4bb83;

struct Cls_14256d1e0 {
    uint8_t unk00[0x48];
    uint8_t unk48[0x10];
    uint32_t unk58;
};

extern "C" void FUN_14256d1e0(Cls_14256d1e0* self, const char* str)
{
    if (str != nullptr && *str != 0) {
        FUN_140044040(&self->unk48, str, 0);
        typedef long long (__cdecl *StrToI64Fn)(const char*, char**, int);
        self->unk58 = static_cast<uint32_t>(
            reinterpret_cast<StrToI64Fn>(DAT_142c17d78)(str, nullptr, 10));
        return;
    }
    FUN_140044040(&self->unk48, &DAT_142c4bb83, 0);
    self->unk58 = 0;
}
}   // namespace f4m_14256d1e0

// @f4 0x14256d250
namespace f4m_14256d250 {
// Platform values used by the content system.  src: PDB 1.10.155
enum BNetPlatform_ap : int;

struct BSTArrayAllocatorFunctor_ap {
    void* vftable;
    void* allocator;
};

struct BSTArrayBase_ap {
    uint32_t size;
};

struct PlatformArray_ap {
    void* data;
    uint32_t capacity;
    uint32_t size;
    uint8_t pad[4];
};

struct Iterator_ap {
    BNetPlatform_ap* pCurrent;
};

extern "C" {
extern const unsigned char DAT_142c4a948[];
Iterator_ap* FUN_142571b10(PlatformArray_ap* array, Iterator_ap* result);
Iterator_ap* FUN_142571e20(PlatformArray_ap* array, Iterator_ap* result);
uint32_t FUN_141b10d80(BSTArrayBase_ap* base, BSTArrayAllocatorFunctor_ap* functor, uint32_t capacity, uint32_t itemSize);
}

struct BSUserContent_ap {
    uint8_t pad[0xE0];
    PlatformArray_ap Platforms;
};

// src: PC_PDB_2019 0x14256d250
void FUN_14256d250(BSUserContent_ap* self, BNetPlatform_ap aPlatform)
{
    try {
        PlatformArray_ap* platforms = &self->Platforms;

        Iterator_ap it;
        Iterator_ap result;
        FUN_142571b10(platforms, &it);
        Iterator_ap* endIt = FUN_142571e20(platforms, &result);

        BNetPlatform_ap* current = it.pCurrent;
        bool hasElements = (current != endIt->pCurrent);
        if (hasElements) {
            for (;;) {
                if (*current == aPlatform)
                    return;
                ++current;
                endIt = FUN_142571e20(platforms, &result);
                bool stillHas = (current != endIt->pCurrent);
                if (!stillHas)
                    break;
            }
        }

        BSTArrayAllocatorFunctor_ap functor;
        functor.vftable = (void*)DAT_142c4a948;
        functor.allocator = platforms;
        uint32_t index = FUN_141b10d80((BSTArrayBase_ap*)((char*)platforms + 0x10), &functor,
                                       platforms->capacity, 4);
        __nop();
        if (index != (uint32_t)-1) {
            uint32_t* where = (uint32_t*)platforms->data + index;
            if (where != nullptr)
                *where = aPlatform;
        }
    } catch (...) {
    }
}
}   // namespace f4m_14256d250

// @f4 0x14256d320
namespace f4m_14256d320 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0xe0];
    unsigned char me0; // +0xe0
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    int m0; // +0x0
};

void FUN_142571340(void*, void*, void*);
void FUN_142571b10(void*, void*);
Object2* FUN_142571e20(void*, void*);

void FUN_14256d320(Object* apArg1, int apArg2)
{
    void* tmp;
    __int64 tmp2;
    void* value3;
    void* value;
    Object3* cur;
    FUN_142571b10(&apArg1->me0, &tmp);
    value3 = tmp;
    if ((void*)tmp != (void*)((FUN_142571e20(&apArg1->me0, &tmp2))->m0))
    {
        value = tmp;
        cur = (Object3*)value;
        do
        {
            if (cur->m0 == apArg2)
            {
                goto L_6a;
            }
            cur = (Object3*)((uint8_t*)cur + 0x4);
        } while (((void*)(cur)) != (void*)((FUN_142571e20(&apArg1->me0, &tmp2))->m0));
        return;
        L_6a: ;
        tmp = cur;
        FUN_142571340(&apArg1->me0, &tmp2, &tmp);
        value3 = cur;
    }
}
}   // namespace f4m_14256d320

// @f4 0x14256d3b0
namespace f4m_14256d3b0 {
struct Object;

struct Object
{
    uint8_t pad0[0xe0];
    unsigned char me0; // +0xe0
};

void FUN_14256fde0(void*);

void FUN_14256d3b0(Object* apArg1)
{
    FUN_14256fde0(&apArg1->me0);
}
}   // namespace f4m_14256d3b0

// @f4 0x14256d3d0
namespace f4m_14256d3d0 {
struct Array_14256d3d0 : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// Frees the block of the array at +0xE0 and empties it, when it has a block.
void FUN_14256d3d0(char* object)
{
    Array_14256d3d0* array = reinterpret_cast<Array_14256d3d0*>(object + 0xE0);
    if (array->data) {
        array->Deallocate();
        array->size = 0;
    }
}
}   // namespace f4m_14256d3d0

// @f4 0x14256d400
namespace f4m_14256d400 {
extern const char DAT_142c4bb83[];      // empty string

struct Entry_14256d400
{
    const char* name;       // 0x00
    void* extra;            // 0x08
};

struct List_14256d400
{
    char unknown[1];
};

void FUN_140b7a4a0(List_14256d400* list, Entry_14256d400** begin);
Entry_14256d400** FUN_140b7a660(List_14256d400* list, Entry_14256d400** end);
void FUN_14256f840(List_14256d400* list, const char* name);

class Registry_14256d400
{
public:
    void FUN_14256d400(const char* name);

    char pad00[0xf8];
    List_14256d400 names;               // 0xf8
};

// Adds the name to the list unless an entry with the same name (case-insensitive) exists.
void Registry_14256d400::FUN_14256d400(const char* name)
{
    if (name && *name)
    {
        Entry_14256d400* first;
        Entry_14256d400* end;
        FUN_140b7a4a0(&names, &first);
        Entry_14256d400** last = FUN_140b7a660(&names, &end);
        Entry_14256d400* it = first;
        while (it != *last)
        {
            const char* entryName = it->name ? it->name : "";
            if (_stricmp(entryName, name) == 0)
                return;
            ++it;
            last = FUN_140b7a660(&names, &end);
        }
        FUN_14256f840(&names, name);
    }
}
}   // namespace f4m_14256d400

// @f4 0x14256d4b0
namespace f4m_14256d4b0 {
// src: PC_PDB_2019 0x14256d4b0

// One engine string: the character block and the allocator that owns it.
class BSString
{
public:
    char const* c_str() const { return pData ? pData : ""; }

    char* pData;        // 0x00
    char* pAllocator;   // 0x08
};

// Walks a BSTArray element by element.
template <class T>
class BSTArrayIterator
{
public:
    T* pCurrent;        // 0x00
};

// A dynamic array of the engine: the heap block, the element count and the operations the game binds to it.
template <class T, class Allocator>
class BSTArray : public BSTArrayBase
{
public:
    BSTArrayIterator<T> FUN_140b7a4a0();
    BSTArrayIterator<T> FUN_140b7a660();
    BSTArrayIterator<T> FUN_1425712d0(BSTArrayIterator<T> const& arWhere);

    Allocator allocator;
};

class BNetImage
{
public:
    void* pData;
    unsigned int uiWidth;
    unsigned int uiHeight;
    unsigned int uiFormat;
    unsigned int uiMipCount;
};

namespace BSPlatform
{
    class BSUserContent
    {
    public:
        void RemoveCategory(char const* apCategory);

        bool bIsBrief;                                              // 0x000
        BSString sTitle;                                            // 0x008
        BSString sDescription;                                      // 0x018
        BSString sAuthorName;                                       // 0x028
        BSString sAuthorId;                                         // 0x038
        BSString sContentId;                                        // 0x048
        int iContentId;                                             // 0x058
        int iEntitlementId;                                         // 0x05c
        bool bIsPublished;                                          // 0x060
        bool bIsPublic;                                             // 0x061
        bool bIsWIP;                                                // 0x062
        BSString sLastUpdated;                                      // 0x068
        int iProjectId;                                             // 0x078
        int iBranchId;                                              // 0x07c
        int iVersion;                                               // 0x080
        unsigned __int64 uiFileSize;                                // 0x088
        float fRating;                                              // 0x090
        int iRatingCount;                                           // 0x094
        int iViewCount;                                             // 0x098
        int iLikeCount;                                             // 0x09c
        int iFollowerCount;                                         // 0x0a0
        int iTotalDownloadCount;                                    // 0x0a4
        int iWeekDownloadCount;                                     // 0x0a8
        BNetImage PreviewImage;                                     // 0x0b0
        BSTArray<BNetImage, BSTArrayHeapAllocator> DetailedImages;   // 0x0c8
        BSTArray<int, BSTArrayHeapAllocator> Platforms;              // 0x0e0
        BSTArray<BSString, BSTArrayHeapAllocator> Categories;        // 0x0f8
        BSTArray<BSString, BSTArrayHeapAllocator> RequiredMods;      // 0x110
        BSTArray<int, BSTArrayHeapAllocator> RequiredDLC;            // 0x128
        BSTArray<BNetImage, BSTArrayHeapAllocator> ReleaseNotes;     // 0x140
    };
}

void BSPlatform::BSUserContent::RemoveCategory(char const* apCategory)
{
    if (!apCategory || !*apCategory)
        return;

    BSTArrayIterator<BSString> it = Categories.FUN_140b7a4a0();
    if (it.pCurrent != Categories.FUN_140b7a660().pCurrent)
    {
        BSString* pCategory = it.pCurrent;
        for (;;)
        {
            if (_stricmp(pCategory->c_str(), apCategory) == 0)
            {
                it.pCurrent = pCategory;
                Categories.FUN_1425712d0(it);
                return;
            }
            ++pCategory;
            if (pCategory == Categories.FUN_140b7a660().pCurrent)
                break;
        }
    }
}
}   // namespace f4m_14256d4b0

// @f4 0x14256d570
namespace f4m_14256d570 {
struct Object;

struct Object
{
    uint8_t pad0[0xf8];
    unsigned char mf8; // +0xf8
};

void FUN_14256f970(void*);

void FUN_14256d570(Object* apArg1)
{
    FUN_14256f970(&apArg1->mf8);
}
}   // namespace f4m_14256d570

// @f4 0x14256d590
namespace f4m_14256d590 {
void FUN_140021bd0(void* object);

struct Entry_14256d590
{
    ~Entry_14256d590()
    {
        if (object)
        {
            FUN_140021bd0(object);
            object = 0;
        }
    }

    void* object;       // 0x00
    void* extra;        // 0x08
};

class PointerArray_14256d590 : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;      // 0x10
};

class Owner_14256d590
{
public:
    void FUN_14256d590();

    char pad000[0xf8];
    PointerArray_14256d590 entries;     // 0xf8
};

void Owner_14256d590::FUN_14256d590()
{
    PointerArray_14256d590* arr = &entries;
    Entry_14256d590* element = (Entry_14256d590*)arr->data;
    if (element)
    {
        uint32_t count = arr->base.size;
        for (uint32_t i = 0; i < count; ++i)
            element[i].~Entry_14256d590();
        arr->Deallocate();
        arr->base.size = 0;
    }
}
}   // namespace f4m_14256d590

// @f4 0x14256d600
namespace f4m_14256d600 {
extern "C" __declspec(dllimport) int __cdecl _stricmp(const char* first, const char* second);

// One named entry of the name table.  src: reasoned name
struct NameEntry
{
    const char* m_pName;  // 0x00
    uint64_t m_uField08;  // 0x08
};

// An iterator over the name table.  src: reasoned name
struct NameIterator
{
    NameEntry* m_pEntry;

    NameIterator& operator++()
    {
        ++m_pEntry;
        return *this;
    }
};

// The name table at +0x110 of the owner.  src: reasoned name
struct NameTable
{
    NameEntry* m_pData;     // 0x00
    uint32_t m_uCapacity;   // 0x08
    uint32_t m_uField0c;    // 0x0c
    uint32_t m_uSize;       // 0x10

    NameIterator* FUN_140b7a4a0(NameIterator* out);
    NameIterator* FUN_140b7a660(NameIterator* out);
};

// The owner of the name table.  src: reasoned name
struct NameTableOwner
{
    uint8_t m_auGap00[0x110];
    NameTable m_kTable;  // 0x110
};

extern "C" void FUN_14256f840(NameTable* table, const char* name);

// src: reasoned name — registers a name unless the table already holds it.
void FUN_14256d600(NameTableOwner* self, const char* name)
{
    if (!name || !*name)
        return;

    NameTable* table = &self->m_kTable;
    NameIterator temp;
    table->FUN_140b7a4a0(&temp);

    NameIterator end;
    NameIterator* stop = table->FUN_140b7a660(&end);
    NameIterator it = temp;
    while (it.m_pEntry != stop->m_pEntry)
    {
        const char* key = it.m_pEntry->m_pName;
        if (_stricmp(key ? key : "", name) == 0)
            return;
        ++it;
        stop = table->FUN_140b7a660(&end);
    }

    FUN_14256f840(table, name);
}
}   // namespace f4m_14256d600

// @f4 0x14256d6b0
namespace f4m_14256d6b0 {
struct NameEntry {
    const char* name;
    uint64_t unk08;
};

struct NameIter {
    NameEntry* entry;
};

struct NameList {
    uint8_t state[0x10];
};

struct NameOwner {
    uint8_t pad[0x110];
    NameList names;         // +0x110
};

void FUN_140b7a4a0(NameList* list, NameIter* out);
NameIter* FUN_140b7a660(NameList* list, NameIter* out);
void FUN_1425712d0(NameList* list, NameIter* out, NameIter* position);

void FUN_14256d6b0(NameOwner* self, const char* name)
{
    if (!name || !*name)
        return;
    NameList* list = &self->names;
    NameIter pos;
    NameIter endTemp;
    FUN_140b7a4a0(list, &pos);
    NameIter* last = FUN_140b7a660(list, &endTemp);
    NameEntry* cur = pos.entry;
    if (cur == last->entry)
        return;
    do {
        const char* text = cur->name;
        if (!text)
            text = "";
        if (_stricmp(text, name) == 0) {
            pos.entry = cur;
            FUN_1425712d0(list, &endTemp, &pos);
            return;
        }
        ++cur;
    } while (cur != FUN_140b7a660(list, &endTemp)->entry);
}
}   // namespace f4m_14256d6b0

// @f4 0x14256d770
namespace f4m_14256d770 {
struct Object;

struct Object
{
    uint8_t pad0[0x110];
    unsigned char m110; // +0x110
};

void FUN_14256f970(void*);

void FUN_14256d770(Object* apArg1)
{
    FUN_14256f970(&apArg1->m110);
}
}   // namespace f4m_14256d770

// @f4 0x14256d790
namespace f4m_14256d790 {
extern "C" void FUN_140021bd0(void* ptr);

struct Element_14256d790 {
    void* ptr;
    uint64_t unk08;
};

struct Array_14256d790 {
    Element_14256d790* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
};

extern "C" void FUN_14256d790(char* self)
{
    Array_14256d790* arr = reinterpret_cast<Array_14256d790*>(self + 0x110);
    Element_14256d790* data = arr->data;
    if (data != nullptr) {
        uint32_t size = arr->size;
        if (size != 0) {
            Element_14256d790* p = data;
            for (uint32_t i = 0; i < size; ++i) {
                void* obj = p->ptr;
                if (obj != nullptr) {
                    FUN_140021bd0(obj);
                    p->ptr = nullptr;
                }
                ++p;
            }
        }
        reinterpret_cast<BSTArrayHeapAllocator*>(arr)->Deallocate();
        arr->size = 0;
    }
}
}   // namespace f4m_14256d790

// @f4 0x14256d8d0
namespace f4m_14256d8d0 {
// An iterator over a list of 32-bit ids.
struct IdIterator14256d8d0 {
    uint32_t* item;
};

struct IdList14256d8d0;
// begin(), end() and erase(where) of the id list (out-of-line in the game).
IdIterator14256d8d0* FUN_140b7a540(IdList14256d8d0* list, IdIterator14256d8d0* result);
IdIterator14256d8d0* FUN_140b7a730(IdList14256d8d0* list, IdIterator14256d8d0* result);
IdIterator14256d8d0* FUN_1425713e0(IdList14256d8d0* list, IdIterator14256d8d0* result, IdIterator14256d8d0* where);

struct Owner14256d8d0 {
    char pad000[0x128];
    char ids[0x18];  // 128

    void FUN_14256d8d0(uint32_t id);
};

// Remove the first occurrence of `id` from the id list (nothing for id 0).
void Owner14256d8d0::FUN_14256d8d0(uint32_t id)
{
    if (id == 0)
    {
        return;
    }
    IdList14256d8d0* list = reinterpret_cast<IdList14256d8d0*>(ids);
    IdIterator14256d8d0 begin;
    FUN_140b7a540(list, &begin);
    IdIterator14256d8d0 end;
    IdIterator14256d8d0* last = FUN_140b7a730(list, &end);
    uint32_t* item = begin.item;
    if (item == last->item)
    {
        return;
    }
    do
    {
        if (*item == id)
        {
            begin.item = item;
            FUN_1425713e0(list, &end, &begin);
            return;
        }
        ++item;
    } while (item != FUN_140b7a730(list, &end)->item);
}
}   // namespace f4m_14256d8d0

// @f4 0x14256d970
namespace f4m_14256d970 {
struct Object;

struct Object
{
    uint8_t pad0[0x128];
    unsigned char m128; // +0x128
};

void FUN_14256ff60(void*);

void FUN_14256d970(Object* apArg1)
{
    FUN_14256ff60(&apArg1->m128);
}
}   // namespace f4m_14256d970

// @f4 0x14256d990
namespace f4m_14256d990 {
struct Array_14256d990 : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// Frees the block of the array at +0x128 and sets its size to 0, when it has a block.
void FUN_14256d990(char* object)
{
    Array_14256d990* array = reinterpret_cast<Array_14256d990*>(object + 0x128);
    if (array->data) {
        array->Deallocate();
        array->size = 0;
    }
}
}   // namespace f4m_14256d990

// @f4 0x14256d9c0
namespace f4m_14256d9c0 {
extern const char DAT_142c4bb83[];  // an empty string

struct Entry_14256d9c0 {
    const char* name;
    void* data;
    void* value;
};

// Returns the name of entry `index` of the 0x18-byte entry table at +0xC8; the empty string for a missing name or an
// index past the count at +0xD8.
const char* FUN_14256d9c0(char* object, uint32_t index)
{
    const char* name = DAT_142c4bb83;
    if (index < *reinterpret_cast<uint32_t*>(object + 0xD8)) {
        const char* entry = (*reinterpret_cast<Entry_14256d9c0**>(object + 0xC8))[index].name;
        if (entry) {
            name = entry;
        }
    }
    return name;
}
}   // namespace f4m_14256d9c0

// @f4 0x14256d9f0
namespace f4m_14256d9f0 {
struct Entry_14256d9f0 {
    void* key;
    void* data;
    void* value;
};

// Returns the value (+0x10) of entry `index` of the 0x18-byte entry table at +0xC8, or null past the count at +0xD8.
void* FUN_14256d9f0(char* object, uint32_t index)
{
    if (index < *reinterpret_cast<uint32_t*>(object + 0xD8)) {
        return (*reinterpret_cast<Entry_14256d9f0**>(object + 0xC8))[index].value;
    }
    return 0;
}
}   // namespace f4m_14256d9f0

// @f4 0x14256da20
namespace f4m_14256da20 {
// A 0x58-byte table entry; only its name is read here.
struct NamedEntry {
    const char* name;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
};

struct NamedTable {

    const char* FUN_14256da20(uint32_t index) const;

    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    NamedEntry* entries;
    void* unk148;
    uint32_t count;
};

// Returns the name of the entry at the index, or an empty string.
const char* NamedTable::FUN_14256da20(uint32_t index) const
{
    const char* result = "";
    if (index < count) {
        const NamedEntry& entry = entries[index];
        if (entry.name)
            result = entry.name;
    }
    return result;
}
}   // namespace f4m_14256da20

// @f4 0x14256da60
namespace f4m_14256da60 {
extern const char DAT_142c4bb83[];  // an empty string

struct Entry_14256da60 {
    void* key;
    void* data;
    const char* name;
    char rest[0x40];
};

// Returns the name (+0x10) of entry `index` of the 0x58-byte entry table at +0x140; the empty string for a missing
// name or an index past the count at +0x150.
const char* FUN_14256da60(char* object, uint32_t index)
{
    const char* name = DAT_142c4bb83;
    if (index < *reinterpret_cast<uint32_t*>(object + 0x150)) {
        const char* entry = (*reinterpret_cast<Entry_14256da60**>(object + 0x140))[index].name;
        if (entry) {
            name = entry;
        }
    }
    return name;
}
}   // namespace f4m_14256da60

// @f4 0x14256da90
namespace f4m_14256da90 {
extern const char DAT_142c4bb83[];  // an empty string

struct Entry_14256da90 {
    void* key;
    void* data;
    void* value;
    void* extra;
    const char* label;
    char rest[0x30];
};

// Returns the label (+0x20) of entry `index` of the 0x58-byte entry table at +0x140; the empty string for a missing
// label or an index past the count at +0x150.
const char* FUN_14256da90(char* object, uint32_t index)
{
    const char* label = DAT_142c4bb83;
    if (index < *reinterpret_cast<uint32_t*>(object + 0x150)) {
        const char* entry = (*reinterpret_cast<Entry_14256da90**>(object + 0x140))[index].label;
        if (entry) {
            label = entry;
        }
    }
    return label;
}
}   // namespace f4m_14256da90

// @f4 0x14256dac0
namespace f4m_14256dac0 {
extern const char DAT_142c4bb83[];  // an empty string

struct Entry_14256dac0 {
    void* key;
    void* data;
    void* value;
    void* extra;
    void* other;
    void* more;
    const char* text;
    char rest[0x20];
};

// Returns the text (+0x30) of entry `index` of the 0x58-byte entry table at +0x140; the empty string for missing text
// or an index past the count at +0x150.
const char* FUN_14256dac0(char* object, uint32_t index)
{
    const char* text = DAT_142c4bb83;
    if (index < *reinterpret_cast<uint32_t*>(object + 0x150)) {
        const char* entry = (*reinterpret_cast<Entry_14256dac0**>(object + 0x140))[index].text;
        if (entry) {
            text = entry;
        }
    }
    return text;
}
}   // namespace f4m_14256dac0
