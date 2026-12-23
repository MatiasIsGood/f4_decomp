// src/f4staging/f4blk_140b60000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x140b6a380
namespace f4m_140b6a380 {
extern void* DAT_145a67a40;
extern uint32_t DAT_145a67a48;
extern void* DAT_145a67a50;

void FUN_140b6a3e0(void*);
void FUN_140b6b870(bool);
void FUN_1420b1d20(void*, void*, int, const char*, void*, uint64_t, bool);

void FUN_140b6a380(void* object)
{
    FUN_140b6a3e0(object);
    FUN_1420b1d20(DAT_145a67a40, DAT_145a67a50, 0, "onDataObjectChange", object, 1, (DAT_145a67a48 & 143) == 10);
    FUN_140b6b870(true);
}
}   // namespace f4m_140b6a380

// @f4 0x140b6a680
namespace f4m_140b6a680 {
// A loaded value: the tag word at +8 carries the pointer/reference bit 0x40,
// the payload is at +0x10.  src: reasoned name
struct LoadedValue {
    void* object;    // +0x00
    uint32_t type;   // +0x08
    char pad0c[4];   // +0x0c
    void* payload;   // +0x10
    void* extra;     // +0x18
};

// The object whose loaded state is being refreshed.  src: reasoned name
struct Holder {
    void* resource;   // +0x00
    uint32_t flags;   // +0x08
    char pad0c[4];    // +0x0c
    void* argument;   // +0x10
};

// The manager that owns the named-entry table used by the string lookup.
// src: reasoned name
struct AssetManager {
    char pad00[0xfb0];
    void* entries;  // +0xfb0
};

extern "C" AssetManager* DAT_1458cf080;

extern "C" void FUN_1420a8060(void* resource, void* argument, const char* name,
                              LoadedValue* value, bool flag);
extern "C" void* FUN_140115390(AssetManager* manager, const char* name);
extern "C" void FUN_140132020(void* entry, bool flag);
extern "C" void FUN_140b6b870(bool flag);
extern "C" void FUN_1420b9c80(void* object, LoadedValue* value, void* payload);

// Loads the named value for the holder, clears the matching table entry and
// releases the temporary value.  src: reasoned name
extern "C" void FUN_140b6a680(Holder* self)
{
    LoadedValue value;
    value.object = NULL;
    value.type = 0;

    bool flag = (self->flags & 0x8f) == 0xa;
    FUN_1420a8060(self->resource, self->argument, "filename", &value, flag);

    unsigned char indirect = (unsigned char)(value.type >> 6);
    const char* name;
    if ((indirect & 1) != 0)
        name = *(const char**)value.payload;
    else
        name = (const char*)value.payload;

    void* entry = FUN_140115390(DAT_1458cf080, name);
    if (entry != NULL)
        FUN_140132020(entry, false);

    FUN_140b6b870(true);

    indirect = (unsigned char)(value.type >> 6);
    if ((indirect & 1) != 0)
        FUN_1420b9c80(value.object, &value, value.payload);
}
}   // namespace f4m_140b6a680

// @f4 0x140b6a720
namespace f4m_140b6a720 {
struct TextStorage
{
    char* pString; // +0x0
    uint32_t lenMax; // +0x8
    uint32_t padC; // +0xc
};

struct CategoriesStorage
{
    void* data; // +0x0
    uint32_t capacity; // +0x8
    uint32_t padC; // +0xc
    uint32_t size; // +0x10
    uint32_t pad14; // +0x14
};

struct SearchParamsStorage
{
    int iPage; // +0x0
    int iCount; // +0x4
    int searchOrder; // +0x8
    uint32_t padC; // +0xc
    TextStorage sSearchText; // +0x10
    TextStorage sSearchAuthor; // +0x20
    CategoriesStorage Categories; // +0x30
};

struct ValueStorage
{
    void* pObject; // +0x0
    int type; // +0x8
    uint32_t padC; // +0xc
    uint64_t mValue; // +0x10
    uint64_t dataAux; // +0x18
};

struct FuncStorage
{
    volatile char* pString; // +0x0
    uint32_t lenMax; // +0x8
    uint32_t padC; // +0xc
    void* unused10; // +0x10
    void* funcPtr; // +0x18
};

struct AsyncRequest
{
    uint8_t pad0[0x20];
    int32_t field20; // +0x20
};

struct MovieHolder
{
    void* pad0; // +0x0
    volatile void* movie; // +0x8
};

extern int DAT_1438add90;
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_145a67c00[];
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_142d20da8[];
extern void* DAT_145a679f0;
extern void* DAT_145a67aa0;
extern void* DAT_145a67ab0;
extern MovieHolder* volatile DAT_145a67a40;

void FUN_141b109b0(void*);
void FUN_141b10fd0(void*);
void FUN_141b10d00(void*);
void FUN_140044040(void*, void*, int);
int FUN_14006e490(void*, const char*, ...);
void FUN_1412c1230(void*, void*, const char*);
bool FUN_1420a5b50(void*, void*, unsigned int, void*);
void FUN_1420d05e0(void*, uint64_t, const char*, void*, bool) throw();
extern "C" void* FUN_1400030d0(int);
void* FUN_140b76f90(void*, int, uint64_t, const char*);
void FUN_140b6e8c0(AsyncRequest*);
void FUN_140b6ee70();
uint64_t FUN_142574d90(void*, void*, void*);
void FUN_141b0f450(void*, void*);
void FUN_141b0f2e0(void*, void*, int);
void* FUN_1420b9c80(void*, void*, void*);
void* FUN_140b5a940(void*);
void FUN_141b10c00(void*);

static inline void FreeMemoryBlock(void* ptr)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

static inline void DestroyValue(ValueStorage* value)
{
    if ((((uint8_t)((unsigned int)value->type >> 6)) & 1) != 0)
    {
        FUN_1420b9c80(value->pObject, value, (void*)value->mValue);
        value->pObject = 0;
    }
    value->type = 0;
}

void FUN_140b6a720(const char* astrSearchText)
{
    FUN_141b109b0(DAT_145a67c00);
    SearchParamsStorage searchParams;
    searchParams.iPage = 1;
    searchParams.iCount = 500;
    searchParams.searchOrder = 0;
    searchParams.sSearchText.pString = 0;
    searchParams.sSearchText.lenMax = 0;
    searchParams.sSearchAuthor.pString = 0;
    searchParams.sSearchAuthor.lenMax = 0;
    FUN_141b10fd0(&searchParams.Categories);
    FUN_141b10d00((uint8_t*)&searchParams.Categories + 0x10);
    searchParams.iPage = 1;
    searchParams.iCount = DAT_1438add90 > 0 ? DAT_1438add90 : 1;
    FUN_140044040(&searchParams.sSearchText, (void*)astrSearchText, 0);

    ValueStorage categoryObj;
    ValueStorage categoryTitle;
    FuncStorage strCategoryTitle;
    categoryObj.pObject = 0;
    categoryObj.type = 0;
    categoryTitle.pObject = 0;
    categoryTitle.type = 0;
    strCategoryTitle.pString = 0;
    strCategoryTitle.lenMax = 0;
    FUN_14006e490(&strCategoryTitle, "$$ResultsFor '%s'", astrSearchText);
    MovieHolder* holder = (&DAT_145a67a40)[0];
    void* strPtr = (void*)strCategoryTitle.pString;
    void* movie = (void*)(&holder->movie)[0];
    FUN_1412c1230(movie, &categoryTitle, strPtr != 0 ? (const char*)strPtr : (const char*)DAT_142c4bb83);
    FUN_1420a5b50(DAT_145a67aa0, DAT_145a67ab0, 1, &categoryObj);
    FUN_1420d05e0(categoryObj.pObject, categoryObj.mValue, "text", &categoryTitle, (categoryObj.type & 0x8f) == 10);

    strCategoryTitle.pString = (char*)DAT_142d20da8;
    *(void**)&strCategoryTitle.lenMax = (void*)&FUN_140b6ee70;
    strCategoryTitle.funcPtr = &strCategoryTitle;
    uint64_t requestId = FUN_142574d90(DAT_145a679f0, &searchParams, &strCategoryTitle);
    AsyncRequest* pRequest;
    if (requestId == (uint64_t)-1)
    {
        pRequest = 0;
    }
    else
    {
        void* mem = FUN_1400030d0(0x40);
        if (mem != 0)
        {
            pRequest = (AsyncRequest*)FUN_140b76f90(mem, 15, requestId, 0);
        }
        else
        {
            pRequest = 0;
        }
        FUN_140b6e8c0(pRequest);
    }
    pRequest->field20 = 1;

    if (strPtr != 0)
    {
        FreeMemoryBlock(strPtr);
    }
    DestroyValue(&categoryTitle);
    DestroyValue(&categoryObj);
    FUN_140b5a940(&searchParams.Categories);
    if (searchParams.sSearchAuthor.pString != 0)
    {
        FreeMemoryBlock(searchParams.sSearchAuthor.pString);
        searchParams.sSearchAuthor.pString = 0;
    }
    if (searchParams.sSearchText.pString != 0)
    {
        FreeMemoryBlock(searchParams.sSearchText.pString);
        searchParams.sSearchText.pString = 0;
    }
    FUN_141b10c00(DAT_145a67c00);
}
}   // namespace f4m_140b6a720

// @f4 0x140b6af60
namespace f4m_140b6af60 {
// Handles the "uninstall" request for a downloaded creation: when the creation is
// still listed it is handed to the mod service, otherwise its archive folder is
// searched for the plugin, the plugin and its archives are removed and the load
// order is refreshed.

struct Movie;
struct MovieValue;
struct ObjectInterface { void* methods; Movie* movie; };
bool FUN_1420a8060(ObjectInterface*, void*, const char*, MovieValue*, bool);
void FUN_1420b9c80(ObjectInterface*, MovieValue*, void*);

struct MovieValue {
    ObjectInterface* objectInterface;
    enum ValueType { Undefined, DisplayObject = 10, Mask = 0x8f };
    ValueType type;
    union {
        const char* string;
        const char** managedString;
        void* object;
    } data;
    void* movieState;

    MovieValue() : objectInterface(0), type(Undefined) {}
    bool IsManaged() const { return (static_cast<uint8_t>(static_cast<uint32_t>(type) >> 6) & 1) != 0; }
    const char* String() const { return IsManaged() ? *data.managedString : data.string; }
    bool Get(const char* member, MovieValue& result) const {
        return FUN_1420a8060(objectInterface, data.object, member, &result, (type & Mask) == DisplayObject);
    }
    void Clear() {
        if (IsManaged()) {
            FUN_1420b9c80(objectInterface, this, data.object);
            objectInterface = 0;
        }
        type = Undefined;
    }
};

class FixedStringBuffer260 {
public:
    char inlineBuffer[260];
    char* text;
    uint16_t length;
    uint16_t capacity;
    FixedStringBuffer260() : text(0), length(0), capacity(0) {}
    const char* Get() const { return text ? text : ""; }
    void Release() { text = 0; }
};
int FormatFixedString260(FixedStringBuffer260*, const char*, ...);
int FormatTextBuffer(char*, size_t, const char*, ...);

struct FileFinder {
    char pattern[260];
    void* handle;
    uint32_t attributes;
    uint32_t creationTime[2];
    uint32_t accessTime[2];
    uint32_t writeTime[2];
    uint32_t sizeHigh;
    uint32_t sizeLow;
    uint32_t reserved[2];
    char name[260];
    char alternateName[14];
    uint32_t entryCount;
    int32_t status;
    void* owner;
};
void FUN_141b56a10(FileFinder*, const char*);
int FUN_141b56b40(FileFinder*, bool*);
void FUN_141b56a40(FileFinder*);

struct SearchContext {
    char* pluginName;
    bool* found;
    MovieValue* filename;
    FixedStringBuffer260* folder;
};
int FUN_140b74330(SearchContext*, const char*);

struct UserPaths {
    char settings[0x44c];
    char documents[260];
};
UserPaths* FUN_14292ca40();
inline const char* Documents() { return FUN_14292ca40()->documents; }

struct BSFixedString { const char* data; };
void FUN_141b41d40(BSFixedString*, const char*);
void FUN_141b41e70(BSFixedString*, const char*);
void FUN_141b41e60(BSFixedString*);

struct DataHandler;
struct ModFile;
extern DataHandler* DAT_1458cf080;
ModFile* FUN_140115390(DataHandler*, const char*);
void FUN_140132020(ModFile*, bool);
void FUN_14012e8b0(ModFile*, bool);
void FUN_140115440(DataHandler*, ModFile*);
void FUN_14011a6f0(DataHandler*, BSFixedString*);

struct ModService;
extern ModService* DAT_145a679f0;
bool FUN_142572960(ModService*, bool);

extern bool DAT_145a67a14;
extern MovieValue DAT_145a67ac0;
extern MovieValue DAT_145a67ae0;
extern const char* DAT_14377fe48;
extern const char* const DAT_1436d5108[2];

void FUN_140b6aab0(MovieValue*);
void FUN_140b648d0(const char*);
void FUN_141b474c0(const char*);
void FUN_141b458a0(const char*, FixedStringBuffer260*, FixedStringBuffer260*);
void FUN_140b74050();
void FUN_140b6b870(bool);

void FUN_140b6af60(MovieValue* args) {
    DAT_145a67a14 = true;
    MovieValue dataObj;
    MovieValue contentId;
    MovieValue entry;
    if (args->Get("dataObj", dataObj) && dataObj.Get("contentId", contentId) &&
        (DAT_145a67ac0.Get(contentId.String(), entry) || DAT_145a67ae0.Get(contentId.String(), entry)) &&
        FUN_142572960(DAT_145a679f0, true)) {
        FUN_140b6aab0(&entry);
    } else {
        MovieValue filename;
        FixedStringBuffer260 folder;
        bool found = false;
        char pluginName[260];
        memset(pluginName, 0, sizeof(pluginName));
        args->Get("filename", filename);
        const char* modsFolder = DAT_14377fe48;
        FixedStringBuffer260 path;
        FormatFixedString260(&path, "%s%s", FUN_14292ca40()->documents, modsFolder);

        {
        SearchContext context = { pluginName, &found, &filename, &folder };
        const char* directory = path.Get();
        int result = 1;
        FileFinder finder;
        FUN_141b56a10(&finder, directory);
        if (finder.status == 0) {
            bool done = false;
            while (result == 1 && !done && finder.status == 0) {
                if (FUN_141b56b40(&finder, &done) == 0 && !done && (finder.attributes & 0x2a0)) {
                    char entryPath[260];
                    FormatTextBuffer(entryPath, sizeof(entryPath), "%s/%s", directory, finder.name);
                    result = FUN_140b74330(&context, entryPath);
                }
            }
        }
        FUN_141b56a40(&finder);
        }

        if (found) {
            FUN_140b648d0(folder.Get());
            FUN_141b474c0(folder.Get());
        } else {
            ModFile* file = FUN_140115390(DAT_1458cf080, filename.String());
            if (file) {
                FUN_140132020(file, false);
                FUN_14012e8b0(file, true);
                FUN_140115440(DAT_1458cf080, file);
            }
            FUN_140b74050();
            FormatFixedString260(&path, "%sdata/%s", FUN_14292ca40()->documents, filename.String());
            FUN_141b474c0(path.Get());

            FixedStringBuffer260 baseName;
            FixedStringBuffer260 extension;
            FUN_141b458a0(filename.String(), &baseName, &extension);
            FixedStringBuffer260 archiveName;
            FormatFixedString260(&archiveName, "%s%s", baseName.Get(), DAT_1436d5108[0]);
            BSFixedString archive;
            FUN_141b41d40(&archive, archiveName.Get());
            FUN_14011a6f0(DAT_1458cf080, &archive);
            FormatFixedString260(&archiveName, "%s%s", baseName.Get(), DAT_1436d5108[1]);
            FUN_141b41e70(&archive, archiveName.Get());
            FUN_14011a6f0(DAT_1458cf080, &archive);
            FormatFixedString260(&path, "%sdata/%s%s", Documents(), baseName.Get(), DAT_1436d5108[0]);
            FUN_141b474c0(path.Get());
            FormatFixedString260(&path, "%sdata/%s%s", Documents(), baseName.Get(), DAT_1436d5108[1]);
            FUN_141b474c0(path.Get());
            FUN_141b41e60(&archive);
        }
        FUN_140b6b870(true);
        path.Release();
        folder.Release();
        filename.Clear();
    }
    entry.Clear();
    contentId.Clear();
    dataObj.Clear();
}
}   // namespace f4m_140b6af60
