// src/f4staging/f4blk_141b40000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <string.h>
#include <new>
#include <stdlib.h>
#include "BSTArray.h"
#include <io.h>

// @f4 0x141b4f240
namespace f4m_141b4f240 {
void* AllocateDefaultAlignedBytes(size_t size);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);

extern const char DAT_142c4be78[];
extern const char DAT_142c9e97c[];
extern bool DAT_143846d90;
extern bool DAT_143846d91;

struct UnkResult
{
    UnkResult() : unk00(0), unk08(0) {}

    void* unk00;
    void* unk08;
};

UnkResult* FUN_141b4f390(const char* path, const char* name, uint32_t mode, UnkResult* result);
void FUN_141b67cc0(const char* path, const char* name, UnkResult* result);
void FUN_141b5b6a0(UnkResult* result, const char* path, const char* name, uint32_t mode);
void FUN_141b4fda0(UnkResult* result);

UnkResult* FUN_141b4f240(const char* path, const char* name, uint32_t mode, UnkResult* result)
{
    if (!path || !name) {
        return 0;
    }
    if (!strstr(path, DAT_142c4be78) && !strstr(path, DAT_142c9e97c)) {
        return FUN_141b4f390(path, name, mode, result);
    }
    if (!result) {
        result = new (AllocateDefaultAlignedBytes(sizeof(UnkResult))) UnkResult();
    }
    if (!DAT_143846d90 || DAT_143846d91) {
        FUN_141b67cc0(path, name, result);
    }
    FUN_141b5b6a0(result, path, name, mode);
    if (!result->unk08 && !result->unk00) {
        FUN_141b4fda0(result);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(result, false);
        result = 0;
    }
    return result;
}
}   // namespace f4m_141b4f240

// @f4 0x141b4f5b0
namespace f4m_141b4f5b0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
    Object3* m8; // +0x8
};

struct Object3
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b4fda0(void*);

void FUN_141b4f5b0(Object* apArg1)
{
    void* value3;
    void* value;
    void* result;
    void* result2;
    Object3* value5;
    Object2* value6;
    void* value7;
    void* result3;
    void* result4;
    void* result5;
    void* value17;
    void* value13;
    void* result6;
    void* result7;
    void* result8;
    if (apArg1->m0 != 0)
    {
        void* value11;
        void* value12;
        do
        {
            if (!(apArg1->m0->m8 != 0 || apArg1->m0->m0 != 0))
            {
                goto L_c4;
            }
            value3 = apArg1->m0->m0;
            if (DAT_1438cce00 != 2)
            {
                value = apArg1->m0->m0;
                result = FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                value3 = value;
            }
            result2 = FUN_141b0f2e0(DAT_1438cc980, value3, 0);
            if (apArg1->m0->m8 != 0)
            {
                value5 = apArg1->m0->m8;
                value6 = apArg1->m0;
                apArg1->m0->m8 = (Object3*)apArg1->m0->m8->m8;
                value6->m0 = value5->m0;
                value7 = value5->m0;
                value5->m8 = 0;
                result3 = FUN_141b4fda0(value5);
                if (DAT_1438cce00 != 2)
                {
                    result4 = FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                }
                result5 = FUN_141b0f2e0(DAT_1438cc980, value5, 0);
                continue;
            }
            value11 = apArg1->m0->m8;
            value12 = apArg1->m0;
            apArg1->m0->m0 = 0;
        } while (1);
        L_c4: ;
        value17 = apArg1->m0;
        if (apArg1->m0 != 0)
        {
            value13 = apArg1->m0;
            result6 = FUN_141b4fda0(apArg1->m0);
            if (DAT_1438cce00 != 2)
            {
                result7 = FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            result8 = FUN_141b0f2e0(DAT_1438cc980, value13, 0);
            value17 = value13;
        }
    }
    apArg1->m0 = 0;
}
}   // namespace f4m_141b4f5b0

// @f4 0x141b4f6e0
namespace f4m_141b4f6e0 {
int FUN_141b4fb50(void* context, const char* path, uint32_t flags, uint32_t limit);

int FUN_141b4f6e0(void* context, const char* path, char* resolved, uint32_t flags, uint32_t limit)
{
    if (!path || !*path)
        return 0;

    if (limit == 0xFFFFFFFF)
        limit = 0xFFFF;

    const char* start = path;
    if (path[1] == ':') {
        flags |= 5;
    } else if (path[0] == '.' && path[1] == '\\') {
        flags |= 4;
        start = path + 2;
    }

    char buffer[260];
    if (*start == '\\')
        strcpy_s(buffer, sizeof(buffer), start + 1);
    else
        strcpy_s(buffer, sizeof(buffer), start);

    int result = FUN_141b4fb50(context, buffer, flags, limit);
    if (result == 0) {
        if (resolved)
            *resolved = '\0';
    } else if (resolved) {
        strcpy_s(resolved, 260, buffer);
    }
    return result;
}
}   // namespace f4m_141b4f6e0

// @f4 0x141b4f930
namespace f4m_141b4f930 {
struct Target_141b4f930;
// A handle written by the query.
struct Handle_141b4f930
{
    void* value;
};

void FUN_141b67ee0(Target_141b4f930* target, Handle_141b4f930* out);

struct Entry_141b4f930
{
    uint8_t unk00[0x6c];
    uint8_t target[4]; // 0x6c
};

struct Object_141b4f930;
Entry_141b4f930* FUN_141b5b130(Object_141b4f930* object, int key);

struct Object_141b4f930
{
    void FUN_141b4f930(Handle_141b4f930* out);

    uint8_t target[4]; // 0x00
};

// Clears out, then queries the default entry (0xffff) target (or this object's own) for it.
void Object_141b4f930::FUN_141b4f930(Handle_141b4f930* out)
{
    *out = Handle_141b4f930();
    Entry_141b4f930* entry = FUN_141b5b130(this, 0xffff);
    Target_141b4f930* target = entry ? (Target_141b4f930*)entry->target : (Target_141b4f930*)this->target;
    FUN_141b67ee0(target, out);
}
}   // namespace f4m_141b4f930

// @f4 0x141b4f980
namespace f4m_141b4f980 {
struct Target_141b4f980;
// A handle written by the query.
struct Handle_141b4f980
{
    void* value;
};

void FUN_141b67ee0(Target_141b4f980* target, Handle_141b4f980* out);

struct Entry_141b4f980
{
    uint8_t unk00[0x6c];
    uint8_t target[4]; // 0x6c
};

struct Object_141b4f980;
Entry_141b4f980* FUN_141b5b130(Object_141b4f980* object, int key);

struct Object_141b4f980
{
    void FUN_141b4f980(Handle_141b4f980* out, int key);

    uint8_t target[4]; // 0x00
};

// Clears out, then queries the entry's target (or this object's own) for it.
void Object_141b4f980::FUN_141b4f980(Handle_141b4f980* out, int key)
{
    *out = Handle_141b4f980();
    Entry_141b4f980* entry = FUN_141b5b130(this, key);
    Target_141b4f980* target = entry ? (Target_141b4f980*)entry->target : (Target_141b4f980*)this->target;
    FUN_141b67ee0(target, out);
}
}   // namespace f4m_141b4f980

// @f4 0x141b4f9d0
namespace f4m_141b4f9d0 {
class FileFinder {
public:
    static void CombineFileNames(char* apBase, char* apAddition, char* apOutput);
};

// src: PC_PDB_2019 0x141b4f9d0
void FileFinder::CombineFileNames(char* apBase, char* apAddition, char* apOutput)
{
    char pdirectory[260];
    *apOutput = 0;
    _splitpath_s(apBase, 0, 0, pdirectory, 260, 0, 0, 0, 0);
    size_t len = strlen(pdirectory);
    if (pdirectory[len - 1] == '\\')
        pdirectory[len - 1] = 0;
    if (strncmp(apAddition, "..\\", 3) == 0) {
        do {
            char* p = pdirectory;
            for (size_t i = strlen(pdirectory) - 1; i != 0; i--) {
                if (pdirectory[i] == '\\') {
                    p = pdirectory + i;
                    break;
                }
            }
            if (p) {
                *p = 0;
                apAddition += 3;
            } else {
                pdirectory[0] = 0;
            }
        } while (strncmp(apAddition, "..\\", 3) == 0);
        strcat_s(apOutput, 260, pdirectory);
        strcat_s(apOutput, 260, "\\");
        strcat_s(apOutput, 260, apAddition);
    } else {
        strcpy_s(apOutput, 260, apAddition);
    }
}
}   // namespace f4m_141b4f9d0

// @f4 0x141b4fb50
namespace f4m_141b4fb50 {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

enum ARCHIVE_TYPE
{
};

class ArchiveManager
{
public:
    static bool FindFile(const char* apFileName, ARCHIVE_TYPE aeArchiveType);
};

extern bool DAT_143846d90;   // unnamed global flag (meaning unknown)
extern bool DAT_143846d91;   // unnamed global flag (meaning unknown)

class FileFinder
{
public:
    enum FILE_LOCATION
    {
        kNotFound = 0,      // guess
        kOnDisk = 1,        // guess
        kInArchive = 2      // guess
    };

protected:
    FILE_LOCATION LookForFile(char* apFilePath, unsigned int aiFlags, unsigned int aiArchiveType);
    bool SearchCWD(int aiFlags, int aiArchiveType);
    bool SearchAlternateSubdirectories(int aiFlags, int aiArchiveType);

    BSTArray<const char*, BSTArrayHeapAllocator> PathA;
};

// src: PC_PDB_2019 0x141b4fb50
FileFinder::FILE_LOCATION FileFinder::LookForFile(char* apFilePath, unsigned int aiFlags, unsigned int aiArchiveType)
{
    if (!(aiFlags & 1) && ArchiveManager::FindFile(apFilePath, (ARCHIVE_TYPE)aiArchiveType))
        return kInArchive;

    if (!DAT_143846d90 || DAT_143846d91)
        aiFlags = 0;

    if (SearchCWD(aiFlags, aiArchiveType) && _access(apFilePath, 0) != -1)
        return kOnDisk;

    if (SearchAlternateSubdirectories(aiFlags, aiArchiveType))
    {
        unsigned int count = PathA.size;
        for (unsigned int i = 0; i < count; ++i)
        {
            const char* pname = static_cast<const char**>(PathA.data)[i];
            if (pname && _strnicmp(apFilePath, pname, strlen(pname)))
            {
                char fullPath[260];   // a real path buffer (MAX_PATH)
                strcpy_s(fullPath, sizeof(fullPath), pname);
                strcat_s(fullPath, sizeof(fullPath), apFilePath);
                if (_access(fullPath, 0) != -1)
                {
                    strcpy_s(apFilePath, sizeof(fullPath), fullPath);
                    return kOnDisk;
                }
            }
        }
    }
    return kNotFound;
}
}   // namespace f4m_141b4fb50

// @f4 0x141b4fcb0
namespace f4m_141b4fcb0 {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t FUN_141b4fcb0(PointerArray* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace f4m_141b4fcb0

// @f4 0x141b4fd10
namespace f4m_141b4fd10 {
struct BSFixedString;  // BSFixedString
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BSFixedString, BSTArrayHeapAllocator>
struct BSFixedStringArray : BSTArrayHeapAllocator, BSTArrayBase {
    
};

// Grows the block so that count more items fit.  src: modding community (Buffout 4 PDB)
void AllocateSufficient(BSFixedStringArray& array, uint32_t count)
{
    uint32_t needed = array.size + count;
    if (needed > array.capacity) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array);
        FUN_141b10f40(array, allocator, array.capacity, needed, 8  /* sizeof(BSFixedString) */);
    }
}
}   // namespace f4m_141b4fd10

// @f4 0x141b4fd80
namespace f4m_141b4fd80 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void FUN_141b10fd0(BSTArrayHeapAllocator* self);
void FUN_141b10d00(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* FUN_141b4fd80(RecordArray* self)
{
    FUN_141b10fd0(&self->allocator);
    FUN_141b10d00(&self->count);
    return self;
}
}   // namespace f4m_141b4fd80

// @f4 0x141b4fda0
namespace f4m_141b4fda0 {
struct ListNode {
    void* field_0;
    ListNode* next;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void FUN_141b4fda0(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            FUN_141b4fda0(node);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace f4m_141b4fda0

// @f4 0x141b4fe40
namespace f4m_141b4fe40 {
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<char*, BSTArrayHeapAllocator>
struct CharPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_141b4fe40();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void CharPtrArray::FUN_141b4fe40()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_141b4fe40

// @f4 0x141b4fe90
namespace f4m_141b4fe90 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b4fda0(void*, int);

void* FUN_141b4fe90(void* apArg1, int apArg2)
{
    FUN_141b4fda0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141b4fe90

// @f4 0x141b4fef0
namespace f4m_141b4fef0 {
// BSTArray<char*, BSTArrayHeapAllocator>
struct CharPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_141b4fef0();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CharPtrArray::FUN_141b4fef0()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(char*));
}
}   // namespace f4m_141b4fef0

// @f4 0x141b4ff40
namespace f4m_141b4ff40 {
// BSTArray<T*, BSTArrayHeapAllocator> with a plain-pointer element: the allocator block, a spare word,
// then the element count.  src: modding community (array layout)
struct BSTArrayOfPointerEntries : BSTArrayHeapAllocator, BSTArrayBase {
};

// Empties the array; the elements are plain pointers, so only the block may need freeing.
void FUN_141b4ff40(BSTArrayOfPointerEntries* self, bool freeMemory)
{
    if (self->data != nullptr) {
        if (freeMemory) {
            self->Deallocate();
        }
        self->size = 0;
    }
}
}   // namespace f4m_141b4ff40

// @f4 0x141b4ffa0
namespace f4m_141b4ffa0 {
// BSTArray<char*, BSTArrayHeapAllocator>
struct CharPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Moves count items from srcIndex to destIndex inside the block.
void FUN_141b4ffa0(CharPtrArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(char*));
}
}   // namespace f4m_141b4ffa0
