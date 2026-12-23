// src/f4staging/f4blk_1426b0000_4_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <utility>
#include <vector>

// @f4 0x1426b4c70
namespace f4m_1426b4c70 {
extern void (*DAT_1465a34c0)(void*);
extern void* (*DAT_1465a34b8)(size_t auiSize);   // the library's allocator

namespace bnet {
namespace _impl {

// The library's allocator: the deallocator above and its allocator counterpart.
template <class T>
class StdAllocator {
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;
    template <class U> struct rebind { typedef StdAllocator<U> other; };

    StdAllocator() {}
    template <class U> StdAllocator(const StdAllocator<U>&) {}

    pointer address(reference arValue) const { return &arValue; }
    pointer allocate(size_type auiCount) { return static_cast<pointer>(DAT_1465a34b8(auiCount * sizeof(T))); }
    void deallocate(pointer apBlock, size_type) { DAT_1465a34c0(apBlock); }
    size_type max_size() const { return size_t(-1) / sizeof(T); }
    template <class U, class A> void construct(U* apWhere, A&& arValue) { ::new (static_cast<void*>(apWhere)) U(std::forward<A>(arValue)); }
    template <class U> void destroy(U* apWhere) { apWhere->~U(); }
};

template <class T, class U>
bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U>
bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }

}  // namespace _impl
}  // namespace bnet


struct JsonWriter;

// A bnet FixedString of 16 characters: the heap vector, the length and the characters in place.
struct UTFString
{
    const char* c_str() const { return kHeap.capacity() ? &*kHeap.begin() : acBuffer; }
    uint64_t size() const { return uiLength; }

    std::vector<char, bnet::_impl::StdAllocator<char> > kHeap;
    uint64_t uiLength;
    char acBuffer[0x10];
};

struct CategoryEntry
{
    UTFString name;
    char extra[0x30];
};

struct JsonArrayBuilder
{
    char* buffer;
    uint64_t capacity;
    uint64_t size;
    uint64_t level;
    bool hasRoot;
    char stack[0x1f7];
    uint64_t depth;
    bool valid;
    bool pretty;

    JsonArrayBuilder()
    {
        buffer = 0;
        size = 0;
        level = 0;
        hasRoot = false;
        capacity = 0;
        depth = 0;
        valid = true;
        pretty = true;
    }
    ~JsonArrayBuilder()
    {
        if (buffer)
            DAT_1465a34c0(buffer);
    }
};

// A FixedVector of categories: the heap vector, the count and the entries in place.
struct CategoryArray
{
    const CategoryEntry* begin() const { return !kHeap.empty() ? &*kHeap.begin() : acStatic; }
    const CategoryEntry* end() const { return !kHeap.empty() ? &*kHeap.begin() + uiCount : acStatic + uiCount; }
    uint64_t size() const { return uiCount; }

    std::vector<CategoryEntry, bnet::_impl::StdAllocator<CategoryEntry> > kHeap;
    uint64_t uiCount;
    CategoryEntry acStatic[1];
};

struct ModRecord
{
    UTFString text;
    char unk30[0xf0];
    CategoryArray categories;
    char unk1a0[0xea0];
    UTFString name;
    char unk1070[0x70];
    UTFString franchise;
    char unk1110[0x70];
    UTFString platform;
    UTFString product;
    char unk11e0[0x70];
    bool ccMod;
    bool hasCcMod;
    bool ccStudioMods;
    bool hasCcStudioMods;
};

void FUN_1426848d0(JsonWriter* writer, const char* key, const char* value);
void FUN_142684910(JsonWriter* writer, const char* key, JsonArrayBuilder* value);
void FUN_1426b5540(JsonArrayBuilder* builder);
void FUN_1426b55f0(JsonArrayBuilder* builder, const char* value);
void FUN_1426b5500(JsonArrayBuilder* builder);

// Writes a mod record's query fields (and the user name) as JSON members.
void FUN_1426b4c70(ModRecord* record, const UTFString* username, JsonWriter* writer)
{
    if (username && username->size() > 0)
        FUN_1426848d0(writer, "username", username->c_str());
    if (!record)
        return;
    if (record->name.size() > 0)
        FUN_1426848d0(writer, "name", record->name.c_str());
    if (record->franchise.size() > 0)
        FUN_1426848d0(writer, "franchise", record->franchise.c_str());
    if (record->platform.size() > 0)
        FUN_1426848d0(writer, "platform", record->platform.c_str());
    if (record->product.size() > 0)
        FUN_1426848d0(writer, "product", record->product.c_str());
    if (record->text.size() > 0)
        FUN_1426848d0(writer, "text", record->text.c_str());

    if (record->categories.size() > 0)
    {
        JsonArrayBuilder builder;
        const CategoryEntry* entry = record->categories.begin();
        const CategoryEntry* last = record->categories.end();
        FUN_1426b5540(&builder);
        for (; entry != last; ++entry)
            FUN_1426b55f0(&builder, entry->name.c_str());
        FUN_1426b5500(&builder);
        FUN_142684910(writer, "category", &builder);
    }

    const char* trueText = "true";
    const char* falseText = "false";
    if (record->hasCcMod)
        FUN_1426848d0(writer, "cc_mod", record->ccMod ? trueText : falseText);
    if (record->hasCcStudioMods)
        FUN_1426848d0(writer, "cc_studio_mods", record->ccStudioMods ? trueText : falseText);
}
}   // namespace f4m_1426b4c70

// @f4 0x1426b4f20
namespace f4m_1426b4f20 {
extern void (*DAT_1465a34c0)(void*);
extern const char DAT_142c4c18c[];
extern const char DAT_14306e718[];

// bnet::Url, named after its destructor.
class FUN_14260c320;
typedef FUN_14260c320 Url;

void FUN_142684270(Url* url, const char* text);
void FUN_1426848d0(Url* url, const char* key, const char* value);

class FUN_14260c320
{
public:
    FUN_14260c320(const char* text) { FUN_142684270(this, text); }
    ~FUN_14260c320();

    char* first;
    char* last;
    char* limit;
    uint64_t length;
    char local[4000];
    char delimiters[2];
};

namespace bnet
{
namespace _detail
{
class UgcPageFilterInfo
{
public:
    int sort;
    int order;
    int page;
    int numberResults;
};

class UgcFilterInfo;
class UgcAuthorFilterInfo;
}

class UgcUtil
{
public:
    static Url GenerateBrowseUrl(const char* basePath, const _detail::UgcPageFilterInfo* pageFilter,
                                 const _detail::UgcFilterInfo* filter, const _detail::UgcAuthorFilterInfo* authorFilter);
};
}

void FUN_1426b4c70(const bnet::_detail::UgcFilterInfo* filter, const bnet::_detail::UgcAuthorFilterInfo* authorFilter, Url* url);
// The query value of a sort setting.
const char* FUN_1426b5240(int sort);

// A number formatted as text for a query value.
struct NumberText
{
    char* first;
    char* last;
    char* limit;
    uint64_t length;
    char local[128];

    NumberText() : first(nullptr), limit(nullptr), length(0)
    {
        local[0] = 0;
        last = first;
    }
    ~NumberText()
    {
        if (first)
            DAT_1465a34c0(first);
    }
    void FUN_14262b1f0(const char* format, ...);
    const char* Data() const { return limit - first ? first : local; }
};

// src: PDB 1.10.155 0x1426b4f20
Url bnet::UgcUtil::GenerateBrowseUrl(const char* basePath, const _detail::UgcPageFilterInfo* pageFilter,
                                     const _detail::UgcFilterInfo* filter, const _detail::UgcAuthorFilterInfo* authorFilter)
{
    Url url(basePath);
    if (pageFilter)
    {
        NumberText number;
        number.FUN_14262b1f0(DAT_142c4c18c, pageFilter->page);
        FUN_1426848d0(&url, "page", number.Data());
        const char* sort = FUN_1426b5240(pageFilter->sort);
        if (*sort)
            FUN_1426848d0(&url, "sort", sort);
        switch (pageFilter->order)
        {
        case 1: FUN_1426848d0(&url, "order", DAT_14306e718); break;
        case 2: FUN_1426848d0(&url, "order", "desc"); break;
        }
        number.FUN_14262b1f0(DAT_142c4c18c, pageFilter->numberResults);
        FUN_1426848d0(&url, "number_results", number.Data());
    }
    FUN_1426b4c70(filter, authorFilter, &url);
    return url;
}
}   // namespace f4m_1426b4f20
