// src/f4staging/f4blk_140b60000_7_f4_mbsscraparray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include <stddef.h>

// @f4 0x140b67cc0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
namespace f4m_140b67cc0 {
#define BSSCRAPARRAY_SPECIAL_MEMBERS

extern "C" void* memset(void*, int, size_t);
extern "C" __declspec(dllimport) int __stdcall strcpy_s(char*, size_t, const char*);

struct MovieInterface
{
    void* context;
    void* movie;
};

struct SomeObj
{
    uint64_t storage[8];
};

struct Value;
struct FixedString;
struct ScrapArray;
struct NiAVObject;

void* FUN_1420a8060(void*, void*, const char*, void*, unsigned char);
void FUN_1420ff480(__int64, __int64, int, int, int);
void FUN_1420d05e0(void*, uint64_t, const char*, void*, bool) throw();
void* FUN_1420b9c80(void*, void*, void*);
void FUN_1412c1230(void*, void*, const char*);
void FUN_141b41ca0(void*);
void* FUN_141b41fe0(void*);
void FUN_141b62a60(SomeObj*, const char*, int, int) throw();
bool FUN_141b62b10(SomeObj*) throw();
void FUN_141b10d00(void*);
void* FUN_140115390(void*, const char*) throw();
void FUN_141b41e60(void*, int);
void FUN_141b114b0(NiAVObject*);
void FUN_141b10fc0(void*);
void FUN_141b62ae0(SomeObj*) throw();

bool FUN_140b6d030(const char*);
char* FUN_140127220(char*, const char*);
void FUN_140b64460(Value*, FixedString*);
void FUN_140b64670(const SomeObj*, ScrapArray*);
bool FUN_140132040(void*);

extern void* DAT_1458cf080;
extern unsigned char DAT_142c4bb83[];
extern MovieInterface* DAT_145a67ac0;
extern uint32_t DAT_145a67ac8;
extern uint64_t DAT_145a67ad0;
extern MovieInterface* DAT_145a67ae0;
extern uint32_t DAT_145a67ae8;
extern uint64_t DAT_145a67af0;

struct Value
{
    union Data
    {
        void* object;
        uint64_t raw;
        int32_t integer;
        uint32_t unsignedInteger;
        bool boolean;
        double number;
        const char* string;
    };

    MovieInterface* objectInterface;
    uint32_t type;
    Data data;
    void* next;

    Value() : objectInterface(0), type(0) {}
    Value(bool value) : objectInterface(0), type(2) { data.boolean = value; }
    Value(int32_t value) : objectInterface(0), type(3) { data.integer = value; }
    Value(uint32_t value) : objectInterface(0), type(4) { data.unsignedInteger = value; }
    Value(double value) : objectInterface(0), type(5) { data.number = value; }
    Value(const char* value) : objectInterface(0), type(6) { data.string = value; }
    Value(const Value&);

    bool IsDisplayObject() const
    {
        return (type & 0x8f) == 10;
    }

    bool IsManaged() const
    {
        return (static_cast<uint8_t>(type >> 6) & 1) != 0;
    }

    ~Value()
    {
        if (IsManaged())
            FUN_1420b9c80(objectInterface, this, data.object);
    }

    __forceinline void Clear()
    {
        if (IsManaged()) {
            FUN_1420b9c80(objectInterface, this, data.object);
            objectInterface = 0;
        }
        type = 0;
    }

    void SetMember(const char* name, const Value& value) const
    {
        FUN_1420d05e0(objectInterface, data.raw, name,
                      const_cast<Value*>(&value), IsDisplayObject());
    }
};

static inline bool MemberFound(void* result)
{
    return static_cast<uint8_t>(reinterpret_cast<uintptr_t>(result)) != 0;
}

static inline const char* StringOrEmpty(const char* const& value)
{
    return value ? value : reinterpret_cast<const char*>(DAT_142c4bb83);
}

namespace BSPlatform
{
    struct BSUserContent
    {
        uint64_t reserved00;
        const char* title;
        uint64_t reserved10;
        uint64_t reserved18;
        uint64_t reserved20;
        const char* author;
        uint64_t reserved30;
        uint64_t reserved38;
        uint64_t reserved40;
        const char* contentId;
        uint64_t reserved50;
        uint64_t reserved58;
        uint16_t reserved60;
        bool workInProgress;
        uint8_t pad63[0x1];
        uint32_t reserved64;
        uint64_t reserved68;
        uint64_t reserved70;
        int32_t projectId;
        int32_t branchId;
        int32_t version;
        uint8_t pad84[0x4];
        uint64_t fileSize;
        float rating;
        int32_t ratingCount;
        uint64_t reserved98;
        int32_t favorites;
        int32_t downloads;
        uint64_t reservedA8;
        const char* thumbnailURL;
        uint64_t reservedB8;
        uint32_t thumbnailSize;
    };
}

static_assert(offsetof(BSPlatform::BSUserContent, contentId) == 0x48, "contentId offset");
static_assert(offsetof(BSPlatform::BSUserContent, workInProgress) == 0x62, "workInProgress offset");
static_assert(offsetof(BSPlatform::BSUserContent, projectId) == 0x78, "projectId offset");
static_assert(offsetof(BSPlatform::BSUserContent, thumbnailSize) == 0xc0, "thumbnailSize offset");

struct FixedString
{
    const char* string;
};

static __forceinline void DestroyFixedString(FixedString* string)
{
    typedef void (*Destructor)(void*);
    reinterpret_cast<Destructor>(FUN_141b41e60)(string);
}

struct ScrapArray
{
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    ScrapArray()
    {
        FUN_141b10d00(&base);
    }

    bool empty() const
    {
        return base.size == 0;
    }

    __forceinline FixedString* begin()
    {
        return empty() ? 0 : static_cast<FixedString*>(allocator.QBuffer());
    }

    __forceinline FixedString* end()
    {
        return empty() ? 0 : static_cast<FixedString*>(allocator.QBuffer()) + base.size;
    }

    ~ScrapArray()
    {
        FixedString* plugin = static_cast<FixedString*>(allocator.QBuffer());
        if (plugin) {
            uint32_t count = base.size;
            if (count != 0) {
                size_t remaining = count;
                do {
                    DestroyFixedString(plugin);
                    ++plugin;
                } while (--remaining != 0);
            }
            FUN_141b114b0(reinterpret_cast<NiAVObject*>(&allocator));
            base.size = 0;
        }
        FUN_141b10fc0(&base);
    }
};

struct ModManager
{
    static void FUN_140b67cc0(const BSPlatform::BSUserContent& arModInfo);
};

static __forceinline void SetRatings(Value& newObject, const BSPlatform::BSUserContent& arModInfo)
{
    newObject.SetMember("rating", Value(static_cast<double>(arModInfo.rating)));
    newObject.SetMember("ratingCount", Value(arModInfo.ratingCount));
}

static __forceinline void SetTrue(Value& newObject, const char* name)
{
    const Value value(true);
    newObject.SetMember(name, value);
}

void ModManager::FUN_140b67cc0(const BSPlatform::BSUserContent& arModInfo)
{
    Value newObject;
    Value newValue;
    if (!MemberFound(FUN_1420a8060(DAT_145a67ac0,
                                  reinterpret_cast<void*>(DAT_145a67ad0),
                                  StringOrEmpty(arModInfo.contentId), &newObject,
                                  ((&DAT_145a67ac8)[0] & 0x8f) == 10)) &&
        !MemberFound(FUN_1420a8060(DAT_145a67ae0,
                                  reinterpret_cast<void*>(DAT_145a67af0),
                                  StringOrEmpty(arModInfo.contentId), &newObject,
                                  ((&DAT_145a67ae8)[0] & 0x8f) == 10))) {
        FUN_1420ff480(reinterpret_cast<__int64>(DAT_145a67ac0->movie),
                     reinterpret_cast<__int64>(&newObject), 0, 0, 0);

        const char* contentId = arModInfo.contentId;
        if (FUN_140b6d030(StringOrEmpty(contentId))) {
            FUN_1420d05e0(DAT_145a67ae0, DAT_145a67af0,
                          (&contentId)[0] ? (&contentId)[0] : reinterpret_cast<const char*>(DAT_142c4bb83),
                          &newObject, (DAT_145a67ae8 & 0x8f) == 10);
            newObject.SetMember("blacklisted", Value(true));
        } else {
            FUN_1420d05e0(DAT_145a67ac0, DAT_145a67ad0,
                          (&contentId)[0] ? (&contentId)[0] : reinterpret_cast<const char*>(DAT_142c4bb83),
                          &newObject, (DAT_145a67ac8 & 0x8f) == 10);
        }

        char strTitle[260];
        memset(strTitle, 0, sizeof(strTitle));
        strcpy_s(strTitle, sizeof(strTitle), StringOrEmpty(arModInfo.title));
        char* suffix = FUN_140127220(strTitle, " [PS4]");
        if (!suffix)
            suffix = FUN_140127220(strTitle, " [XB1]");
        if (suffix)
            *suffix = '\0';

        FUN_1412c1230(DAT_145a67ac0->movie, &newValue, strTitle);
        newObject.SetMember("text", newValue);
        FUN_1412c1230(DAT_145a67ac0->movie, &newValue, StringOrEmpty(arModInfo.author));
        newObject.SetMember("author", newValue);
        newObject.SetMember("downloads", Value(arModInfo.downloads));
        newObject.SetMember("favorites", Value(arModInfo.favorites));
        FUN_1412c1230(DAT_145a67ac0->movie, &newValue, StringOrEmpty(arModInfo.contentId));
        newObject.SetMember("contentId", newValue);
        newObject.SetMember("imageTextureName", newValue);
        newObject.SetMember("projectId", Value(arModInfo.projectId));
        newObject.SetMember("branchId", Value(arModInfo.branchId));
        newObject.SetMember("version", Value(arModInfo.version));
        newObject.SetMember("fileSizeDisplay", Value(static_cast<double>(arModInfo.fileSize)));
        newObject.SetMember("fileSizeUpper", Value(static_cast<uint32_t>(arModInfo.fileSize >> 32)));
        newObject.SetMember("fileSizeLower", Value(static_cast<uint32_t>(arModInfo.fileSize)));
        SetRatings(newObject, arModInfo);
        newObject.SetMember("WIP", Value(arModInfo.workInProgress));
        newObject.SetMember("imageLoadState", Value(0u));
        newObject.SetMember("thumbnailURL", Value(StringOrEmpty(arModInfo.thumbnailURL)));
        newObject.SetMember("thumbnailSize", Value(arModInfo.thumbnailSize));

        FixedString strmanifestName;
        FUN_141b41ca0(&strmanifestName);
        FUN_140b64460(&newObject, &strmanifestName);

        SomeObj manifestFile;
        FUN_141b62a60(&manifestFile,
                     static_cast<const char*>(FUN_141b41fe0(&strmanifestName)), 0, 0);
        if (FUN_141b62b10(&manifestFile)) {
            SetTrue(newObject, "downloaded");
            ScrapArray pluginFiles;
            FUN_140b64670(&manifestFile, &pluginFiles);

            for (FixedString& plugin : pluginFiles) {
                const char* name = static_cast<const char*>(FUN_141b41fe0(&plugin));
                void* file = FUN_140115390(DAT_1458cf080, name);
                if (file && FUN_140132040(file))
                    SetTrue(newObject, "installed");
            }
        }

        FUN_141b62ae0(&manifestFile);
        DestroyFixedString(&strmanifestName);
    }
    newValue.Clear();
}
}   // namespace f4m_140b67cc0
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
