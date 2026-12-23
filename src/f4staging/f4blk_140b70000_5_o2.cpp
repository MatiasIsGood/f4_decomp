// src/f4staging/f4blk_140b70000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <new>
#include <string.h>

// @f4 0x140b75000
namespace f4m_140b75000 {
// FUN_140b75000: deletes every item an array points to; then, when the array has a buffer, empties it and, when asked,
// also gives the buffer back. The items are a private polymorphic stand-in; the array uses the shared include/ types.

class Item
{
public:
    virtual ~Item();
};

struct ItemArray
{
    Item** begin() { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }

    void FUN_140b75000(bool release);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void ItemArray::FUN_140b75000(bool release)
{
    for (Item* item : *this)
        delete item;
    if (allocator.data)
    {
        if (release)
            allocator.Deallocate();
        base.size = 0;
    }
}
}   // namespace f4m_140b75000

// @f4 0x140b75530
namespace f4m_140b75530 {
class DynamicMemoryManagementPol;
template<class Char, int MaxLength, class Policy>
class BSStringT {
    Char* data;
    unsigned short length, capacity;
public:
    BSStringT() : data(0), length(0), capacity(0) {}
    void FUN_140044040(const Char*, size_t);
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> String;

class ScrapHeap;
template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<>
template<>
// src: PC_PDB_2019 0x140b75530
void BSTArray<String, BSScrapArrayAllocator>::ConstructItems<const char*>(
    unsigned aiStartIndex, unsigned aiCount, const char* aP0)
{
    String* next = static_cast<String*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        if (next) {
            new (next) String;
            next->FUN_140044040(aP0, 0);
        }
}
}   // namespace f4m_140b75530

// @f4 0x140b75720
namespace f4m_140b75720 {
struct Entry
{
    uint8_t unknown000[8];
    void* value;
};

struct SearchArray
{
    Entry** entries;
    uint8_t unknown008[8];
    uint32_t count;
};

struct SearchValue
{
    void* value;
};

int FUN_140b75720(SearchArray* array, SearchValue* target, uint32_t startIndex)
{
    uint32_t count = array->count;
    int found = -1;
    for (uint64_t index = startIndex; startIndex < count; ++startIndex, ++index)
    {
        if (found != -1)
            break;
        Entry* entry = array->entries[index];
        if (entry->value == target->value)
            found = (int)startIndex;
    }
    return found;
}
}   // namespace f4m_140b75720

// @f4 0x140b75770
namespace f4m_140b75770 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140b75770(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140b75770

// @f4 0x140b757c0
namespace f4m_140b757c0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140b757c0(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140b757c0

// @f4 0x140b75810
namespace f4m_140b75810 {
template<class Char, int Max> class DynamicMemoryManagementPol {};
template<class Char, int Max, template<class, int> class Policy>
class BSStringT : public Policy<Char, Max> {
    Char* pString;
    unsigned short sLen, sMaxLen;
public:
    const Char* c_str() const { return pString ? pString : ""; }

    int StrCmp(const BSStringT& arString, bool abIgnoreCase) const {
        const Char* rhs = arString.c_str();
        const Char* lhs = c_str();
        int result = 0;
        if (rhs)
            result = abIgnoreCase ? _stricmp(lhs, rhs) : strcmp(lhs, rhs);
        else if (pString)
            result = 1;
        return result;
    }

    bool operator==(const BSStringT& other) const {
        return !StrCmp(other, true);
    }
};

template<class T, class U> struct ArrayEqualFunctor {
    bool operator()(const T& lhs, const U& rhs) const { return lhs == rhs; }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned i) const { return static_cast<const T*>(this->data)[i]; }
};

template<class T, class Functor, class Allocator, class Value>
// src: PC_PDB_2019 0x140b75810
unsigned Find(const BSTArray<T, Allocator>& arArray, const Value& arValue,
              unsigned aiStartIndex, const Functor& arFunctor)
{
    unsigned found = ~0u;
    unsigned size = arArray.size;
    for (unsigned i = aiStartIndex; i < size && found == ~0u; ++i) {
        if (arFunctor(arArray[i], arValue))
            found = i;
    }
    return found;
}

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;
typedef ArrayEqualFunctor<BSString, BSString> StringEqual;
template unsigned Find<BSString, StringEqual, BSTArrayHeapAllocator, BSString>(
    const BSTArray<BSString, BSTArrayHeapAllocator>&, const BSString&, unsigned, const StringEqual&);
}   // namespace f4m_140b75810

// @f4 0x140b758b0
namespace f4m_140b758b0 {
template<class Char, int Max> class DynamicMemoryManagementPol {};
template<class Char, int Max, template<class, int> class Policy>
class BSStringT : public Policy<Char, Max> {
    Char* pString;
    unsigned short sLen, sMaxLen;
public:
    const Char* c_str() const { return pString ? pString : ""; }

    int StrCmp(const BSStringT& arString, bool abIgnoreCase) const {
        const Char* rhs = arString.c_str();
        const Char* lhs = c_str();
        int result = 0;
        if (rhs)
            result = abIgnoreCase ? _stricmp(lhs, rhs) : strcmp(lhs, rhs);
        else if (pString)
            result = 1;
        return result;
    }

    bool operator==(const BSStringT& other) const {
        return !StrCmp(other, true);
    }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned i) const { return static_cast<const T*>(this->data)[i]; }
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;
template<class T, class Allocator, class Value>
unsigned Find(const BSTArray<T, Allocator>& arArray, const Value& arValue);

template<>
// src: PC_PDB_2019 0x140b758b0
unsigned Find<BSString, BSTArrayHeapAllocator, BSString>(const BSTArray<BSString, BSTArrayHeapAllocator>& arArray, const BSString& arValue)
{
    unsigned found = ~0u;
    unsigned size = arArray.size;
    for (unsigned i = 0; i < size && found == ~0u; ++i) {
        if (arArray[i] == arValue)
            found = i;
    }
    return found;
}
}   // namespace f4m_140b758b0

// @f4 0x140b75950
namespace f4m_140b75950 {
class Object_140b75950
{
public:
    virtual void* Destroy(uint32_t flags);
};

struct PointerArray_140b75950
{
    Object_140b75950** data;    // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0C;
    BSTArrayBase base;          // 0x10

    Object_140b75950** begin() { return base.size == 0 ? 0 : data; }
    Object_140b75950** end() { return base.size == 0 ? 0 : data + base.size; }
};

int FUN_140b75950(PointerArray_140b75950* array)
{
    Object_140b75950** it = array->begin();
    Object_140b75950** last = array->end();
    for (; it != last; ++it)
    {
        if (*it)
            (*it)->Destroy(1);
    }
    return 1;
}
}   // namespace f4m_140b75950

// @f4 0x140b759b0
namespace f4m_140b759b0 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int FUN_140b74250(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int FUN_140b759b0(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = FUN_140b74250(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140b759b0

// @f4 0x140b75a20
namespace f4m_140b75a20 {
struct DirEntryIter_140b75a20 {
    uint64_t stateStorage[34];
    uint32_t fileAttributes;
    uint32_t metadataFields[10];
    char entryName[0x104];
    uint32_t tailFields[5];
    uint32_t errorCode;
    uint32_t alignTail;
};

struct DirPathBuf_140b75a20 {
    char inlineChars[0x108];
    const char* dataPtr;
    uint32_t length;
};

extern void FUN_141b56a10(DirEntryIter_140b75a20* self, const char* path);
extern uint32_t FUN_141b56b40(DirEntryIter_140b75a20* self, bool* outDone);
extern void FUN_141b56a40(DirEntryIter_140b75a20* self);
extern void FUN_141b456b0(const char* dir, const char* sub, DirPathBuf_140b75a20* outPath);
extern int FormatTextBuffer(char* dst, size_t dstSize, const char* fmt, ...);
extern int FUN_140b6fb70(void* ctx, const char* path);

static inline bool TestFileAttrBit(uint32_t attrs, uint32_t bit) {
    return ((attrs >> bit) & 1u) != 0;
}

// src: reasoned name (recursive directory entry walker with per-file callback)
int WalkDirectoryEntries_140b75a20(const char* dirPath, void* ctx, bool recurse) {
    int result = 1;
    DirEntryIter_140b75a20 iter;
    FUN_141b56a10(&iter, dirPath);
    if (iter.errorCode == 0) {
        bool done = false;
        while (result == 1 && !done && iter.errorCode == 0) {
            if (FUN_141b56b40(&iter, &done) == 0 && !done) {
                uint32_t attrs = iter.fileAttributes;
                if (TestFileAttrBit(attrs, 4) && recurse) {
                    if (_stricmp(iter.entryName, ".") != 0 && _stricmp(iter.entryName, "..") != 0) {
                        DirPathBuf_140b75a20 subBuf;
                        subBuf.dataPtr = 0;
                        subBuf.length = 0;
                        FUN_141b456b0(dirPath, iter.entryName, &subBuf);
                        const char* subPath = subBuf.dataPtr ? subBuf.dataPtr : "";
                        result = WalkDirectoryEntries_140b75a20(subPath, ctx, true);
                    }
                } else if ((attrs & 0x2a0) != 0) {
                    char fullPath[0x104];
                    FormatTextBuffer(fullPath, 0x104, "%s/%s", dirPath, iter.entryName);
                    result = FUN_140b6fb70(ctx, fullPath);
                }
            }
        }
    }
    FUN_141b56a40(&iter);
    return result;
}
}   // namespace f4m_140b75a20

// @f4 0x140b75bd0
namespace f4m_140b75bd0 {
struct DirEntryIter_140b75bd0 {
    uint64_t stateStorage[34];
    uint32_t fileAttributes;
    uint32_t metadataFields[10];
    char entryName[0x104];
    uint32_t tailFields[5];
    uint32_t errorCode;
    uint32_t alignTail;
};

struct DirPathBuf_140b75bd0 {
    char inlineChars[0x108];
    const char* dataPtr;
    uint32_t length;
};

extern void FUN_141b56a10(DirEntryIter_140b75bd0* self, const char* path);
extern uint32_t FUN_141b56b40(DirEntryIter_140b75bd0* self, bool* outDone);
extern void FUN_141b56a40(DirEntryIter_140b75bd0* self);
extern void FUN_141b456b0(const char* dir, const char* sub, DirPathBuf_140b75bd0* outPath);
extern int FormatTextBuffer(char* dst, size_t dstSize, const char* fmt, ...);
extern int FUN_140b74330(void* ctx, const char* path);

static inline bool TestFileAttrBit(uint32_t attrs, uint32_t bit) {
    return ((attrs >> bit) & 1u) != 0;
}

// src: reasoned name (recursive directory entry walker with per-file callback)
int WalkDirectoryEntries_140b75bd0(const char* dirPath, void* ctx, bool recurse) {
    int result = 1;
    DirEntryIter_140b75bd0 iter;
    FUN_141b56a10(&iter, dirPath);
    if (iter.errorCode == 0) {
        bool done = false;
        while (result == 1 && !done && iter.errorCode == 0) {
            if (FUN_141b56b40(&iter, &done) == 0 && !done) {
                uint32_t attrs = iter.fileAttributes;
                if (TestFileAttrBit(attrs, 4) && recurse) {
                    if (_stricmp(iter.entryName, ".") != 0 && _stricmp(iter.entryName, "..") != 0) {
                        DirPathBuf_140b75bd0 subBuf;
                        subBuf.dataPtr = 0;
                        subBuf.length = 0;
                        FUN_141b456b0(dirPath, iter.entryName, &subBuf);
                        const char* subPath = subBuf.dataPtr ? subBuf.dataPtr : "";
                        result = WalkDirectoryEntries_140b75bd0(subPath, ctx, true);
                    }
                } else if ((attrs & 0x2a0) != 0) {
                    char fullPath[0x104];
                    FormatTextBuffer(fullPath, 0x104, "%s/%s", dirPath, iter.entryName);
                    result = FUN_140b74330(ctx, fullPath);
                }
            }
        }
    }
    FUN_141b56a40(&iter);
    return result;
}
}   // namespace f4m_140b75bd0

// @f4 0x140b75d80
namespace f4m_140b75d80 {
extern "C" char DAT_142c4bb83;
extern "C" char DAT_142c4bb84;
extern "C" char DAT_142d20040;

struct Functor_140b75d80
{
    void* unk00;                     
};

struct Object_140b75d80
{
    char path[260];                  
    uint32_t unk104;                 
    void* handle;                    
    uint32_t attributes;             
    uint8_t unk114[0x28];            
    char fileName[260];              
    uint8_t unk240[0x10];            
    bool firstFile;                  
    uint32_t lastError;              
    uint64_t entryPos;               
};

struct PathBuffer_140b75d80
{
    char data[260];                  
    uint32_t unk104;                 
    const char* ptr;                 
    uint32_t length;                 
};

void FUN_141b56a10(Object_140b75d80* dir, const char* path);
int FUN_141b56b40(Object_140b75d80* dir, bool& completed);
bool FUN_141b456b0(const char* path, const char* name, PathBuffer_140b75d80& result);
void FUN_141b56a40(Object_140b75d80* dir);
int FUN_141b474c0(const char* path);
int FormatTextBuffer(char* buffer, uint64_t size, const char* format, ...);

// src: PC_PDB_2019 0x140b75d80
int FUN_140b75d80(const char* path, Functor_140b75d80 functor, bool recurse)
{
    int result = 1;
    Object_140b75d80 dir;
    FUN_141b56a10(&dir, path);
    if (dir.lastError == 0)
    {
        bool completed = false;
        while (!completed && dir.lastError == 0)
        {
            PathBuffer_140b75d80 fullPath;
            int error = FUN_141b56b40(&dir, completed);
            if (error == 0 && !completed)
            {
                uint32_t attributes = dir.attributes;
                if (((uint8_t)(attributes >> 4) & 1) != 0 && recurse)
                {
                    if (_stricmp(dir.fileName, &DAT_142c4bb84) != 0 &&
                        _stricmp(dir.fileName, &DAT_142d20040) != 0)
                    {
                        fullPath.ptr = 0;
                        fullPath.length = 0;
                        FUN_141b456b0(path, dir.fileName, fullPath);
                        const char* target = fullPath.ptr != 0 ? fullPath.ptr : &DAT_142c4bb83;
                        result = FUN_140b75d80(target, functor, true);
                    }
                }
                else if ((attributes & 0x2a0) != 0)
                {
                    FormatTextBuffer(fullPath.data, 0x104, "%s/%s", path, dir.fileName);
                    char* dot = strrchr(fullPath.data, '.');
                    if (dot != 0 && _stricmp(dot, ".ckm") == 0)
                        FUN_141b474c0(fullPath.data);
                    result = 1;
                }
            }
            if (result == 1)
                continue;
            break;
        }
    }
    FUN_141b56a40(&dir);
    return result;
}
}   // namespace f4m_140b75d80

// @f4 0x140b75f30
namespace f4m_140b75f30 {
struct DirEntryIter_140b75f30 {
    uint64_t stateStorage[34];
    uint32_t fileAttributes;
    uint32_t metadataFields[10];
    char entryName[0x104];
    uint32_t tailFields[5];
    uint32_t errorCode;
    uint32_t alignTail;
};

struct DirPathBuf_140b75f30 {
    char inlineChars[0x108];
    const char* dataPtr;
    uint32_t length;
};

extern void FUN_141b56a10(DirEntryIter_140b75f30* self, const char* path);
extern uint32_t FUN_141b56b40(DirEntryIter_140b75f30* self, bool* outDone);
extern void FUN_141b56a40(DirEntryIter_140b75f30* self);
extern void FUN_141b456b0(const char* dir, const char* sub, DirPathBuf_140b75f30* outPath);
extern int FormatTextBuffer(char* dst, size_t dstSize, const char* fmt, ...);
extern int FUN_140b6f7e0(void* ctx, const char* path);

static inline bool TestFileAttrBit(uint32_t attrs, uint32_t bit) {
    return ((attrs >> bit) & 1u) != 0;
}

// src: reasoned name (recursive directory entry walker with per-file callback)
int WalkDirectoryEntries_140b75f30(const char* dirPath, void* ctx, bool recurse) {
    int result = 1;
    DirEntryIter_140b75f30 iter;
    FUN_141b56a10(&iter, dirPath);
    if (iter.errorCode == 0) {
        bool done = false;
        while (result == 1 && !done && iter.errorCode == 0) {
            if (FUN_141b56b40(&iter, &done) == 0 && !done) {
                uint32_t attrs = iter.fileAttributes;
                if (TestFileAttrBit(attrs, 4) && recurse) {
                    if (_stricmp(iter.entryName, ".") != 0 && _stricmp(iter.entryName, "..") != 0) {
                        DirPathBuf_140b75f30 subBuf;
                        subBuf.dataPtr = 0;
                        subBuf.length = 0;
                        FUN_141b456b0(dirPath, iter.entryName, &subBuf);
                        const char* subPath = subBuf.dataPtr ? subBuf.dataPtr : "";
                        result = WalkDirectoryEntries_140b75f30(subPath, ctx, true);
                    }
                } else if ((attrs & 0x2a0) != 0) {
                    char fullPath[0x104];
                    FormatTextBuffer(fullPath, 0x104, "%s/%s", dirPath, iter.entryName);
                    result = FUN_140b6f7e0(ctx, fullPath);
                }
            }
        }
    }
    FUN_141b56a40(&iter);
    return result;
}
}   // namespace f4m_140b75f30
