// src/f4staging/f4blk_142120000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include <new>

// @f4 0x142126050
namespace f4m_142126050 {
namespace Scaleform
{
    typedef size_t UPInt;
    typedef __int64 SPInt;
    typedef int SInt32;
    typedef unsigned long UInt32;

    struct AllocInfo;

    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void VirtualSlot01();
        virtual void VirtualSlot02();
        virtual void VirtualSlot03();
        virtual void VirtualSlot04();
        virtual void VirtualSlot05();
        virtual void VirtualSlot06();
        virtual void VirtualSlot07();
        virtual void VirtualSlot08();
        virtual void VirtualSlot09();
        virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
        virtual void* Realloc(void* oldPtr, UPInt newSize);
        virtual void Free(void* ptr);
    };

    namespace UTF8Util
    {
        UInt32 DecodeNextChar_Advance0(const char** putf8Buffer);

        inline UInt32 DecodeNextChar(const char** putf8Buffer)
        {
            UInt32 ch = DecodeNextChar_Advance0(putf8Buffer);
            if (ch == 0)
                (*putf8Buffer)--;
            return ch;
        }
    }

    const char* ScanPathProtocol(const char* url);

    class String
    {
    public:
        enum FlagConstants
        {
            HeapTypeMask = 3
        };

        struct DataDesc
        {
            void AddRef() { _InterlockedExchangeAdd(reinterpret_cast<long*>(const_cast<SInt32*>(&RefCount)), 1); }

            UPInt Size;
            volatile SInt32 RefCount;
            char Data[1];
        };

        String(const char* data);
        String(const char* data, UPInt buflen);

        DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(HeapTypeBits & ~UPInt(HeapTypeMask)); }
        const char* ToCStr() const { return GetData()->Data; }

        String GetFilename() const;

        union
        {
            DataDesc* pData;
            UPInt HeapTypeBits;
        };
    };

    // Finds where the file name and its extension (the last dot after the last slash) begin.
    inline void ScanFilePath(const char* url, const char** pfilename, const char** pext)
    {
        const char* filename = url;
        const char* lastDot = 0;

        UInt32 charVal = UTF8Util::DecodeNextChar(&url);
        while (charVal != 0)
        {
            if ((charVal == '/') || (charVal == 0x5C)) // '/' or backslash
            {
                filename = url;
                lastDot = 0;
            }
            else if (charVal == '.')
            {
                lastDot = url - 1;
            }
            charVal = UTF8Util::DecodeNextChar(&url);
        }

        if (pfilename)
            *pfilename = filename;
        if (pext)
            *pext = lastDot;
    }
}

// src: PC_PDB_2019 0x142126050
Scaleform::String Scaleform::String::GetFilename() const
{
    const char* filename = 0;
    ScanFilePath(ToCStr(), &filename, 0);
    return String(filename);
}
}   // namespace f4m_142126050

// @f4 0x1421260d0
namespace f4m_1421260d0 {
// src: PC_PDB_2019 0x1421260d0
namespace Scaleform {
namespace UTF8Util {
unsigned long DecodeNextChar_Advance0(const char** cursor);
inline unsigned long DecodeNextChar(const char** cursor) {
    unsigned long ch = DecodeNextChar_Advance0(cursor);
    if (!ch) --*cursor;
    return ch;
}
}
class String {
    struct DataDesc { size_t size; long refCount; char data[1]; };
    uintptr_t tagged;
    const DataDesc* desc() const { return reinterpret_cast<const DataDesc*>(tagged & ~uintptr_t(3)); }
public:
    String(const char*, size_t);
    String GetPath() const;
};
String String::GetPath() const {
    const char* cursor = desc()->data;
    const char* end = cursor;
    unsigned long ch = UTF8Util::DecodeNextChar(&cursor);
    while (ch) {
        if (ch == '/' || ch == '\\') end = cursor;
        ch = UTF8Util::DecodeNextChar(&cursor);
    }
    return String(desc()->data, end ? end - desc()->data : desc()->size & (SIZE_MAX >> 1));
}
}
}   // namespace f4m_1421260d0

// @f4 0x142126180
namespace f4m_142126180 {
namespace Scaleform
{
    typedef size_t UPInt;
    typedef __int64 SPInt;
    typedef int SInt32;
    typedef unsigned long UInt32;

    struct AllocInfo;

    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void VirtualSlot01();
        virtual void VirtualSlot02();
        virtual void VirtualSlot03();
        virtual void VirtualSlot04();
        virtual void VirtualSlot05();
        virtual void VirtualSlot06();
        virtual void VirtualSlot07();
        virtual void VirtualSlot08();
        virtual void VirtualSlot09();
        virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
        virtual void* Realloc(void* oldPtr, UPInt newSize);
        virtual void Free(void* ptr);
    };

    namespace UTF8Util
    {
        UInt32 DecodeNextChar_Advance0(const char** putf8Buffer);

        inline UInt32 DecodeNextChar(const char** putf8Buffer)
        {
            UInt32 ch = DecodeNextChar_Advance0(putf8Buffer);
            if (ch == 0)
                (*putf8Buffer)--;
            return ch;
        }
    }

    void ScanFilePath(const char* url, const char** pfilename, const char** pext);
    const char* ScanPathProtocol(const char* url);

    class String
    {
    public:
        enum FlagConstants
        {
            HeapTypeMask = 3
        };

        struct DataDesc
        {
            void AddRef() { _InterlockedExchangeAdd(reinterpret_cast<long*>(const_cast<SInt32*>(&RefCount)), 1); }

            UPInt Size;
            volatile SInt32 RefCount;
            char Data[1];
        };

        String(const char* data);
        String(const char* data, UPInt buflen);

        DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(HeapTypeBits & ~UPInt(HeapTypeMask)); }
        const char* ToCStr() const { return GetData()->Data; }

        String GetProtocol() const;

        union
        {
            DataDesc* pData;
            UPInt HeapTypeBits;
        };
    };
}

// src: PC_PDB_2019 0x142126180
Scaleform::String Scaleform::String::GetProtocol() const
{
    const char* protocolEnd = ScanPathProtocol(ToCStr());
    return String(ToCStr(), protocolEnd ? (protocolEnd - ToCStr()) : 0);
}
}   // namespace f4m_142126180

// @f4 0x1421261e0
namespace f4m_1421261e0 {
namespace Scaleform {
namespace UTF8Util {
unsigned long DecodeNextChar_Advance0(const char** putf8Buffer);
inline unsigned long DecodeNextChar(const char** putf8Buffer)
{
    unsigned long c = DecodeNextChar_Advance0(putf8Buffer);
    if (c == 0)
        (*putf8Buffer)--;
    return c;
}
}
class String {
public:
    static bool HasAbsolutePath(const char* url);
};

// src: PC_PDB_2019 0x1421261e0
bool String::HasAbsolutePath(const char* url)
{
    if (!url || !*url)
        return true;
    {
        unsigned long c = UTF8Util::DecodeNextChar(&url);
        if (c == '/' || c == 0x5c)
            return true;
        while (c != 0)
        {
            if (c == ':')
            {
                unsigned long c2 = UTF8Util::DecodeNextChar(&url);
                if (c2 == '/' || c2 == 0x5c)
                    return true;
            }
            else if (c == '/' || c == 0x5c)
                return false;
            c = UTF8Util::DecodeNextChar(&url);
        }
    }
    return false;
}
}
}   // namespace f4m_1421261e0

// @f4 0x142126270
namespace f4m_142126270 {
namespace Scaleform
{
    typedef size_t UPInt;
    typedef unsigned long UInt32;

    namespace UTF8Util
    {
        UInt32 DecodeNextChar_Advance0(const char** putf8Buffer);

        inline UInt32 DecodeNextChar(const char** putf8Buffer)
        {
            UInt32 ch = DecodeNextChar_Advance0(putf8Buffer);
            if (ch == 0)
                (*putf8Buffer)--;
            return ch;
        }
    }

    void ScanFilePath(const char* url, const char** pfilename, const char** pext);

    class String
    {
    public:
        struct DataDesc;

        static bool HasExtension(const char* path);

        union
        {
            DataDesc* pData;
            UPInt HeapTypeBits;
        };
    };
}

// Finds where the file name and its extension (the last dot after the last slash) begin.
void Scaleform::ScanFilePath(const char* url, const char** pfilename, const char** pext)
{
    const char* urlStart = url;
    const char* filename = 0;
    const char* lastDot = 0;

    UInt32 charVal = UTF8Util::DecodeNextChar(&url);
    while (charVal != 0)
    {
        if ((charVal == '/') || (charVal == 0x5C)) // '/' or backslash
        {
            filename = url;
            lastDot = 0;
        }
        else if (charVal == '.')
        {
            lastDot = url - 1;
        }
        charVal = UTF8Util::DecodeNextChar(&url);
    }

    if (pfilename)
    {
        if (filename)
            *pfilename = filename;
        else
            *pfilename = urlStart;
    }
    if (pext)
        *pext = lastDot;
}

// src: PC_PDB_2019 0x142126270
bool Scaleform::String::HasExtension(const char* path)
{
    const char* ext = 0;
    ScanFilePath(path, 0, &ext);
    return ext != 0;
}
}   // namespace f4m_142126270

// @f4 0x1421262f0
namespace f4m_1421262f0 {
void* FUN_1421263c0();

bool FUN_1421262f0()
{
    return (FUN_1421263c0() != 0);
}
}   // namespace f4m_1421262f0

// @f4 0x142126310
namespace f4m_142126310 {
namespace Scaleform
{
    typedef size_t UPInt;
    typedef __int64 SPInt;
    typedef int SInt32;
    typedef unsigned long UInt32;

    struct AllocInfo;

    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void VirtualSlot01();
        virtual void VirtualSlot02();
        virtual void VirtualSlot03();
        virtual void VirtualSlot04();
        virtual void VirtualSlot05();
        virtual void VirtualSlot06();
        virtual void VirtualSlot07();
        virtual void VirtualSlot08();
        virtual void VirtualSlot09();
        virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
        virtual void* Realloc(void* oldPtr, UPInt newSize);
        virtual void Free(void* ptr);
    };

    namespace UTF8Util
    {
        UInt32 DecodeNextChar_Advance0(const char** putf8Buffer);

        inline UInt32 DecodeNextChar(const char** putf8Buffer)
        {
            UInt32 ch = DecodeNextChar_Advance0(putf8Buffer);
            if (ch == 0)
                (*putf8Buffer)--;
            return ch;
        }
    }

    const char* ScanPathProtocol(const char* url);

    class String
    {
    public:
        enum FlagConstants
        {
            HeapTypeMask = 3
        };

        struct DataDesc
        {
            void AddRef() { _InterlockedExchangeAdd(reinterpret_cast<long*>(const_cast<SInt32*>(&RefCount)), 1); }

            UPInt Size;
            volatile SInt32 RefCount;
            char Data[1];
        };

        String(const char* data);
        String(const char* data, UPInt buflen);

        DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(HeapTypeBits & ~UPInt(HeapTypeMask)); }
        const char* ToCStr() const { return GetData()->Data; }



        union
        {
            DataDesc* pData;
            UPInt HeapTypeBits;
        };
    };

    // src: PC_PDB_2019 0x142126310
    // Finds where the file name and its extension (the last dot after the last slash) begin.
    void ScanFilePath(const char* url, const char** pfilename, const char** pext)
    {
        const char* filename = url;
        const char* lastDot = 0;

        UInt32 charVal = UTF8Util::DecodeNextChar(&url);
        while (charVal != 0)
        {
            if ((charVal == '/') || (charVal == 0x5C)) // '/' or backslash
            {
                filename = url;
                lastDot = 0;
            }
            else if (charVal == '.')
            {
                lastDot = url - 1;
            }
            charVal = UTF8Util::DecodeNextChar(&url);
        }

        if (pfilename)
            *pfilename = filename;
        if (pext)
            *pext = lastDot;
    }
}
}   // namespace f4m_142126310

// @f4 0x1421263c0
namespace f4m_1421263c0 {
namespace Scaleform
{
    typedef size_t UPInt;
    typedef __int64 SPInt;
    typedef int SInt32;
    typedef unsigned long UInt32;

    struct AllocInfo;

    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void VirtualSlot01();
        virtual void VirtualSlot02();
        virtual void VirtualSlot03();
        virtual void VirtualSlot04();
        virtual void VirtualSlot05();
        virtual void VirtualSlot06();
        virtual void VirtualSlot07();
        virtual void VirtualSlot08();
        virtual void VirtualSlot09();
        virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
        virtual void* Realloc(void* oldPtr, UPInt newSize);
        virtual void Free(void* ptr);
    };

    namespace UTF8Util
    {
        UInt32 DecodeNextChar_Advance0(const char** putf8Buffer);

        inline UInt32 DecodeNextChar(const char** putf8Buffer)
        {
            UInt32 ch = DecodeNextChar_Advance0(putf8Buffer);
            if (ch == 0)
                (*putf8Buffer)--;
            return ch;
        }
    }

    void ScanFilePath(const char* url, const char** pfilename, const char** pext);
    const char* ScanPathProtocol(const char* url);

    class String
    {
    public:
        enum FlagConstants
        {
            HeapTypeMask = 3
        };

        struct DataDesc
        {
            void AddRef() { _InterlockedExchangeAdd(reinterpret_cast<long*>(const_cast<SInt32*>(&RefCount)), 1); }

            UPInt Size;
            volatile SInt32 RefCount;
            char Data[1];
        };

        String(const char* data);
        String(const char* data, UPInt buflen);

        DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(HeapTypeBits & ~UPInt(HeapTypeMask)); }
        const char* ToCStr() const { return GetData()->Data; }



        union
        {
            DataDesc* pData;
            UPInt HeapTypeBits;
        };
    };
}

// Returns the position just past "://" ending the protocol, or 0.
// src: PC_PDB_2019 0x1421263c0
const char* Scaleform::ScanPathProtocol(const char* url)
{
    UInt32 charVal = UTF8Util::DecodeNextChar(&url);
    UInt32 charVal2;

    while (charVal != 0)
    {
        if (charVal == ':')
        {
            charVal2 = UTF8Util::DecodeNextChar(&url);
            charVal = UTF8Util::DecodeNextChar(&url);
            if ((charVal == '/') && (charVal2 == '/'))
                return url;
        }
        charVal = UTF8Util::DecodeNextChar(&url);
    }
    return 0;
}
}   // namespace f4m_1421263c0

// @f4 0x142126450
namespace f4m_142126450 {
namespace Scaleform {
namespace UTF8Util {
unsigned long DecodeNextChar_Advance0(const char** putf8Buffer);
inline unsigned long DecodeNextChar(const char** putf8Buffer) {
    unsigned long ch = DecodeNextChar_Advance0(putf8Buffer);
    if (ch == 0)
        (*putf8Buffer)--;
    return ch;
}
}
class String {
public:
    struct DataDesc { size_t Size; volatile int RefCount; char Data[1]; };
    const char* ToCStr() const { return reinterpret_cast<DataDesc*>(HeapTypeBits & ~static_cast<uintptr_t>(3))->Data; }
    void AssignString(const char* putf8str, size_t size);
    String& StripExtension();
    uintptr_t HeapTypeBits;
};
}

// src: PC_PDB_2019 0x142126450
Scaleform::String& Scaleform::String::StripExtension() {
    const char* str = ToCStr();
    const char* pos = 0;
    unsigned long c = UTF8Util::DecodeNextChar(&str);
    while (c != 0) {
        if (c == '/' || c == '\\')
            pos = 0;
        else if (c == '.')
            pos = str - 1;
        c = UTF8Util::DecodeNextChar(&str);
    }
    if (pos)
        AssignString(ToCStr(), pos - ToCStr());
    return *this;
}
}   // namespace f4m_142126450

// @f4 0x1421264f0
namespace f4m_1421264f0 {
struct StringSlot_1421264f0
{
    uintptr_t unk00;                     
};

char* FUN_1421263c0(uintptr_t key);
void FUN_142124510(StringSlot_1421264f0* self, const char* text, size_t length);

StringSlot_1421264f0* FUN_1421264f0(StringSlot_1421264f0* self)
{
    char* text = FUN_1421263c0((self->unk00 & ~3ull) + 0xc);
    if (text != 0)
        FUN_142124510(self, text, strlen(text));
    return self;
}
}   // namespace f4m_1421264f0

// @f4 0x142126560
namespace f4m_142126560 {
uint64_t FUN_142127d50(void*, void*);
void FUN_142126a30(void*, void*, void*, uint64_t);

void FUN_142126560(void* apArg1, void* apArg2)
{
    uint64_t result;
    {
        int tmp;
        result = FUN_142127d50(&tmp, apArg2);
    }
    return FUN_142126a30(apArg1, apArg1, apArg2, result);
}
}   // namespace f4m_142126560

// @f4 0x1421265a0
namespace f4m_1421265a0 {
uint64_t FUN_142127d50(void*, void*, void*);
void FUN_142126a30(void*, void*, void*, uint64_t);

struct HashSetBase
{
    void FUN_1421265a0(void* pmemAddr, void* key);
};

void HashSetBase::FUN_1421265a0(void* pmemAddr, void* key)
{
    uint64_t hashValue;
    {
        int hashOp;
        hashValue = FUN_142127d50(&hashOp, key, key);
    }
    return FUN_142126a30(this, pmemAddr, key, hashValue);
}
}   // namespace f4m_1421265a0

// @f4 0x1421265f0
namespace f4m_1421265f0 {
class Resource;

struct Entry_1421265f0
{
    int64_t nextInChain;            // 0x00
    Resource* value;                // 0x08
};

struct TableType_1421265f0
{
    uint64_t entryCount;            // 0x00
    uint64_t sizeMask;              // 0x08
    Entry_1421265f0 entries[1];     // 0x10
};

// Scaleform HashSetBase<Resource*, ResourcePtrHashFunc, ...>
class Set_1421265f0
{
public:
    int64_t FUN_142126c30(Resource* const& key, uint64_t hashValue) const;     // findIndexCore
    Resource** FUN_1421265f0(Resource* const& key);                            // Get

    TableType_1421265f0* pTable;
};

// src: PC_PDB_2019 0x1421265f0
Resource** Set_1421265f0::FUN_1421265f0(Resource* const& key)
{
    TableType_1421265f0* table = pTable;
    if (table)
    {
        int64_t index = FUN_142126c30(key, (((uint64_t)key >> 6) ^ (uint64_t)key) & table->sizeMask);
        if (index >= 0)
            return &table->entries[index].value;
    }
    return 0;
}
}   // namespace f4m_1421265f0

// @f4 0x142126630
namespace f4m_142126630 {
namespace Scaleform
{
typedef size_t UPInt;
typedef ptrdiff_t SPInt;

class Resource;

template <class T, int SID>
struct AllocatorGH
{
};

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    SPInt NextInChain;
    UPInt HashValue;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;

        Entry& E(UPInt index) { return reinterpret_cast<Entry*>(this + 1)[index]; }
    };

    template <class K>
    C* Get(const K& key);

private:
    template <class K>
    SPInt findIndexCore(const K& key, UPInt hashValue) const;

    template <class K>
    SPInt findIndex(const K& key) const
    {
        if (pTable == 0)
        {
            return -1;
        }
        UPInt hashValue = AltHashF()(key) & pTable->SizeMask;
        return findIndexCore(key, hashValue);
    }

    TableType* pTable;
};

namespace GFx
{
class ResourceKey
{
public:
    class KeyInterface
    {
    public:
        virtual ~KeyInterface();
        virtual void AddRef(void* data);
        virtual void Release(void* data);
        virtual int GetKeyType(void* data) const;
        virtual UPInt GetHashCode(void* data) const;
    };

    UPInt GetHashCode() const { return pKeyInterface ? pKeyInterface->GetHashCode(hKeyData) : 0; }

    KeyInterface* pKeyInterface;
    void* hKeyData;
};

class ResourceWeakLib
{
public:
    struct ResourceNode
    {
        struct HashOp
        {
            UPInt operator()(const ResourceKey& key) const { return key.GetHashCode(); }
        };

        int Type;
        Resource* pResource;
    };
};
}

typedef HashSetBase<GFx::ResourceWeakLib::ResourceNode, GFx::ResourceWeakLib::ResourceNode::HashOp,
                    GFx::ResourceWeakLib::ResourceNode::HashOp, AllocatorGH<GFx::ResourceWeakLib::ResourceNode, 2>,
                    HashsetCachedEntry<GFx::ResourceWeakLib::ResourceNode, GFx::ResourceWeakLib::ResourceNode::HashOp> >
    ResourceNodeHashSetBase;

// src: PC_PDB_2019 0x142126630
template <>
template <>
GFx::ResourceWeakLib::ResourceNode* ResourceNodeHashSetBase::Get<GFx::ResourceKey>(const GFx::ResourceKey& key)
{
    SPInt index = findIndex(key);
    if (index >= 0)
    {
        return &pTable->E(index).Value;
    }
    return 0;
}
}
}   // namespace f4m_142126630

// @f4 0x1421266c0
namespace f4m_1421266c0 {
struct HashEntry_1421266c0
{
    uint64_t next;      
    uint64_t key;       
};

struct HashMap_1421266c0
{
    uint64_t count;     
    uint64_t mask;      
    HashEntry_1421266c0 entries[1];
};

void FUN_1421266c0(HashMap_1421266c0** mapPtr, uint64_t* keyPtr)
{
    HashMap_1421266c0* map = *mapPtr;
    if (map == 0)
        return;

    uint64_t key = *keyPtr;
    uint64_t mask = map->mask;
    uint64_t bucket = (key ^ (key >> 6)) & mask;

    HashEntry_1421266c0* entry = &map->entries[bucket];
    if (entry->next == 0xFFFFFFFFFFFFFFFE)
        return;

    uint64_t entryHash = entry->key ^ (entry->key >> 6);
    if ((entryHash & mask) != bucket)
        return;

    uint64_t prev = 0xFFFFFFFFFFFFFFFF;
    uint64_t current = bucket;

    for (;;)
    {
        uint64_t entryKey = entry->key;
        uint64_t hash = (entryKey ^ (entryKey >> 6)) & mask;
        if (hash == current && entryKey == key)
            break;

        prev = bucket;
        bucket = entry->next;
        if (bucket == 0xFFFFFFFFFFFFFFFF)
            return;
        entry = &map->entries[bucket];
    }

    if (current == bucket)
    {
        uint64_t next = entry->next;
        if (next != 0xFFFFFFFFFFFFFFFF)
        {
            entry->next = 0xFFFFFFFFFFFFFFFE;
            HashEntry_1421266c0* nextEntry = &map->entries[next];
            entry->next = nextEntry->next;
            entry->key = nextEntry->key;
            entry = nextEntry;
        }
    }
    else
    {
        map->entries[prev].next = entry->next;
    }

    entry->next = 0xFFFFFFFFFFFFFFFE;
    --(*mapPtr)->count;
}
}   // namespace f4m_1421266c0

// @f4 0x1421267c0
namespace f4m_1421267c0 {
// src: PC_PDB_2019

namespace Scaleform {

template <class T, int SID>
struct AllocatorGH {};

template <class C, class HashF>
class HashsetCachedEntry {
public:
    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;

    HashsetCachedEntry() : NextInChain(-2) {}
    HashsetCachedEntry(const HashsetCachedEntry& e)
        : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}

    bool IsEmpty() const { return NextInChain == -2; }
    bool IsEndOfChain() const { return NextInChain == -1; }
    unsigned __int64 GetCachedHash(unsigned __int64) const { return HashValue; }
    void SetCachedHash(unsigned __int64 hashValue) { HashValue = hashValue; }
    void Clear() {
        NextInChain = -2;
    }
    void Free() { Clear(); }
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        unsigned __int64 EntryCount;
        unsigned __int64 SizeMask;
    };
    TableType* pTable;

    Entry& E(unsigned __int64 index) {
        return *(((Entry*)(pTable + 1)) + index);
    }

    template <class K>
    void RemoveAlt(const K& key);
};

namespace GFx {

class ResourceKey {
public:
    class KeyInterface {
    public:
        virtual ~KeyInterface() {}
        virtual void AddRef(void* hdata) {}
        virtual void Release(void* hdata) {}
        virtual int GetKeyType(void* hdata) const { return 0; }
        virtual unsigned __int64 GetHashCode(void* hdata) const = 0;
    };

    KeyInterface* pKeyInterface;
    void* hKeyData;

    unsigned __int64 CalcHash() const {
        return pKeyInterface ? pKeyInterface->GetHashCode(hKeyData) : 0;
    }
};

class ResourceWeakLib {
public:
    struct ResourceNode {
        void* pResource;
        void* pResolver;

        bool operator==(const ResourceKey& key) const;

        struct HashOp {
            unsigned __int64 operator()(const ResourceKey& key) const {
                return key.CalcHash();
            }
        };
    };
};

} // namespace GFx

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
template <class K>
void HashSetBase<C, HashF, AltHashF, Allocator, Entry>::RemoveAlt(const K& key)
{
    if (!pTable)
        return;

    unsigned __int64 hashValue = AltHashF()(key);
    unsigned __int64 index = hashValue & pTable->SizeMask;

    Entry* pe = &E(index);

    if (pe->IsEmpty() || (pe->GetCachedHash(pTable->SizeMask) != index))
        return;

    unsigned __int64 naturalIndex = index;
    unsigned __int64 prevIndex = (unsigned __int64)-1;

    while (1)
    {
        if ((pe->GetCachedHash(pTable->SizeMask) == naturalIndex) && (pe->Value == key))
            break;

        prevIndex = index;
        index = pe->NextInChain;
        if (index == (unsigned __int64)-1)
            return;
        pe = &E(index);
    }

    if (naturalIndex == index)
    {
        unsigned __int64 next = pe->NextInChain;
        if (next != (unsigned __int64)-1)
        {
            Entry* pnext = &E(next);
            pe->Clear();
            *pe = *pnext;
            pe = pnext;
        }
        pe->Clear();
        --pTable->EntryCount;
    }
    else
    {
        E(prevIndex).NextInChain = pe->NextInChain;
        pe->Clear();
        --pTable->EntryCount;
    }
}

} // namespace Scaleform

typedef Scaleform::GFx::ResourceWeakLib::ResourceNode Node;
typedef Scaleform::GFx::ResourceWeakLib::ResourceNode::HashOp HashOp;

template void Scaleform::HashSetBase<
    Node,
    HashOp,
    HashOp,
    Scaleform::AllocatorGH<Node, 2>,
    Scaleform::HashsetCachedEntry<Node, HashOp>
>::RemoveAlt<Scaleform::GFx::ResourceKey>(const Scaleform::GFx::ResourceKey&);
}   // namespace f4m_1421267c0

// @f4 0x1421268f0
namespace f4m_1421268f0 {
extern void FUN_1421294d0(void* self, void* pmemAddr, size_t newSize);

namespace Scaleform {



struct Entry_1421268f0 {
    intptr_t NextInChain;
    uint64_t Value;
    Entry_1421268f0(const Entry_1421268f0& o) : NextInChain(o.NextInChain), Value(o.Value) {}
    void SetValue(const uint64_t& key) { Value = key; }
};

struct TableType_1421268f0 {
    size_t EntryCount;
    size_t SizeMask;
};

struct HashSetBase_1421268f0 {
    TableType_1421268f0* pTable;
    Entry_1421268f0& E(size_t index) { return ((Entry_1421268f0*)(pTable + 1))[index]; }
    void add(void* pmemAddr, const uint64_t& key, size_t hashValue);
};

// Inserts an entry into the coalesced Scaleform hash set.
// src: PC_PDB_2019 0x1421268f0
void HashSetBase_1421268f0::add(void* pmemAddr, const uint64_t& key, size_t hashValue) {
    if (pTable == 0) {
        FUN_1421294d0(this, pmemAddr, 8);
    } else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4) {
        FUN_1421294d0(this, pmemAddr, (pTable->SizeMask + 1) * 2);
    }
    hashValue &= pTable->SizeMask;
    pTable->EntryCount++;
    Entry_1421268f0* pe = &E(hashValue);
    if (pe->NextInChain == -2) {
        pe->NextInChain = -1;
        pe->SetValue(key);
    } else {
        size_t blankIndex = hashValue;
        do {
            blankIndex = (blankIndex + 1) & pTable->SizeMask;
        } while (E(blankIndex).NextInChain != -2);
        Entry_1421268f0* pblank = &E(blankIndex);
        size_t naturalIndex = (((size_t)pe->Value >> 6) ^ (size_t)pe->Value) & pTable->SizeMask;
        if (naturalIndex == hashValue) {
            new (pblank) Entry_1421268f0(*pe);
            pe->SetValue(key);
            pe->NextInChain = (intptr_t)blankIndex;
        } else {
            Entry_1421268f0* pprev = &E(naturalIndex);
            while (pprev->NextInChain != (intptr_t)hashValue) {
                pprev = &E(pprev->NextInChain);
            }
            new (pblank) Entry_1421268f0(*pe);
            pprev->NextInChain = (intptr_t)blankIndex;
            pe->SetValue(key);
            pe->NextInChain = -1;
        }
    }
}

} // namespace Scaleform
}   // namespace f4m_1421268f0

// @f4 0x142126a30
namespace f4m_142126a30 {
namespace Scaleform {

typedef size_t UPInt;
typedef ptrdiff_t SPInt;

template <class T, int SID>
struct AllocatorGH {};

template <class T, class HashF>
class HashsetCachedEntry {
public:
    SPInt NextInChain;
    UPInt HashValue;
    T Value;

    HashsetCachedEntry() : NextInChain(-2) {}
    HashsetCachedEntry(const HashsetCachedEntry& e)
        : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}
    HashsetCachedEntry(const T& key, SPInt next)
        : NextInChain(next), Value(key) {}

    bool IsEmpty() const { return NextInChain == -2; }
    bool IsEndOfChain() const { return NextInChain == -1; }
    UPInt GetCachedHash(UPInt maskValue) const { (void)maskValue; return HashValue; }
    void SetCachedHash(UPInt hashValue) { HashValue = hashValue; }
};

namespace GFx {

class Resource;

class ResourceLib {
public:
    class ResourceSlot;
};

class ResourceWeakLib {
public:
    struct ResourceNode {
        enum NodeType {
            Node_Resolver,
            Node_Resource
        };

        struct HashOp {};

        NodeType Type;
        union {
            ResourceLib::ResourceSlot* pResolver;
            Resource* pResource;
        };
    };
};

} // namespace GFx

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
    enum { HashMinSize = 8 };

    struct TableType {
        UPInt EntryCount;
        UPInt SizeMask;
    };

    TableType* pTable;

    Entry& E(UPInt index) {
        return *(reinterpret_cast<Entry*>(pTable + 1) + index);
    }

    void setRawCapacity(void* pmemAddr, UPInt newSize);

    void checkExpand(void* pmemAddr) {
        if (pTable == 0) {
            setRawCapacity(pmemAddr, HashMinSize);
        } else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4) {
            setRawCapacity(pmemAddr, (pTable->SizeMask + 1) * 2);
        }
    }

    // src: PC_PDB_2019 0x142126a30
    template <class K>
    void add(void* pmemAddr, const K& key, UPInt hashValue) {
        checkExpand(pmemAddr);
        hashValue &= pTable->SizeMask;

        pTable->EntryCount++;

        SPInt index = hashValue;
        Entry* naturalEntry = &E(index);

        if (naturalEntry->IsEmpty()) {
            naturalEntry->NextInChain = -1;
            naturalEntry->Value = key;
        } else {
            SPInt blankIndex = index;
            do {
                blankIndex = (blankIndex + 1) & pTable->SizeMask;
            } while (!E(blankIndex).IsEmpty());

            Entry* blankEntry = &E(blankIndex);

            if (naturalEntry->GetCachedHash(pTable->SizeMask) == static_cast<UPInt>(index)) {
                ::new (blankEntry) Entry(*naturalEntry);
                naturalEntry->Value = key;
                naturalEntry->NextInChain = blankIndex;
            } else {
                SPInt collidedIndex = naturalEntry->GetCachedHash(pTable->SizeMask);
                for (;;) {
                    Entry* e = &E(collidedIndex);
                    if (e->NextInChain == index) {
                        ::new (blankEntry) Entry(*naturalEntry);
                        e->NextInChain = blankIndex;
                        break;
                    }
                    collidedIndex = e->NextInChain;
                }

                naturalEntry->Value = key;
                naturalEntry->NextInChain = -1;
            }
        }

        naturalEntry->SetCachedHash(hashValue);
    }
};

template void HashSetBase<
    GFx::ResourceWeakLib::ResourceNode,
    GFx::ResourceWeakLib::ResourceNode::HashOp,
    GFx::ResourceWeakLib::ResourceNode::HashOp,
    AllocatorGH<GFx::ResourceWeakLib::ResourceNode, 2>,
    HashsetCachedEntry<GFx::ResourceWeakLib::ResourceNode, GFx::ResourceWeakLib::ResourceNode::HashOp>
>::add<GFx::ResourceWeakLib::ResourceNode>(
    void* pmemAddr,
    const GFx::ResourceWeakLib::ResourceNode& key,
    UPInt hashValue);

} // namespace Scaleform
}   // namespace f4m_142126a30

// @f4 0x142126bd0
namespace f4m_142126bd0 {
// src: PC_PDB_2019 0x142126bd0
// Scaleform HashSetBase<ResourceWeakLib::ResourceNode>::findIndex<ResourceKey> (const): -1 when the table is empty;
// otherwise hashes the resource key through its key interface (0 without one) and searches the bucket chain.

namespace Scaleform
{
namespace GFx
{
class ResourceKey
{
public:
    class KeyInterface
    {
    public:
        virtual void AddRef(void* hdata) = 0;
        virtual void Release(void* hdata) = 0;
        virtual int GetKeyType(void* hdata) const = 0;
        virtual void* GetFileInfo(void* hdata) const = 0;
        virtual unsigned __int64 GetHashCode(void* hdata) const = 0;
    };

    unsigned __int64 GetHashCode() const { return pKeyInterface ? pKeyInterface->GetHashCode(hKeyData) : 0; }

    KeyInterface* pKeyInterface;
    void* hKeyData;
};

class ResourceWeakLib
{
public:
    struct ResourceNode
    {
        struct HashOp
        {
            unsigned __int64 operator()(const ResourceKey& key) const { return key.GetHashCode(); }
        };

        int Type;
        void* pResource;
    };
};
}

template <class T, int SID>
struct AllocatorGH
{
};

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        unsigned __int64 EntryCount;
        unsigned __int64 SizeMask;
    };

private:
    template <class K>
    __int64 findIndex(const K& key) const;

    template <class K>
    __int64 findIndexCore(const K& key, unsigned __int64 hashValue) const;

    TableType* pTable;
};

typedef GFx::ResourceWeakLib::ResourceNode WeakNode;

template <>
template <>
__int64 HashSetBase<WeakNode, WeakNode::HashOp, WeakNode::HashOp, AllocatorGH<WeakNode, 2>,
                    HashsetCachedEntry<WeakNode, WeakNode::HashOp> >::findIndex<GFx::ResourceKey>(
    const GFx::ResourceKey& key) const
{
    if (!pTable)
        return -1;
    unsigned __int64 hashValue = WeakNode::HashOp()(key) & pTable->SizeMask;
    return findIndexCore(key, hashValue);
}
}
}   // namespace f4m_142126bd0

// @f4 0x142126c30
namespace f4m_142126c30 {
// src: PC_PDB_2019 0x142126c30
// Scaleform HashSetBase<GFx::Resource*>::findIndexCore<Resource*>: walks the natural bucket chain (pointer hashes
// recomputed) and returns the entry index of the resource, or -1.

namespace Scaleform
{
namespace GFx
{
class Resource;

class ResourceLib
{
public:
    struct ResourcePtrHashFunc
    {
        unsigned __int64 operator()(Resource* const& ptr) const
        {
            unsigned __int64 p = (unsigned __int64)ptr;
            return (p >> 6) ^ p;
        }
    };
};
}

template <class T, int SID>
struct AllocatorGH
{
};

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
        template <class K>
        unsigned __int64 operator()(const K& data) const
        {
            return data.GetHash();
        }
    };

    struct NodeAltHashF
    {
        template <class K>
        unsigned __int64 operator()(const K& data) const
        {
            return HashF()(data);
        }
    };

    bool operator==(const C& key) const { return First == key; }
    unsigned __int64 GetHash() const { return HashF()(First); }

    C First;
    U Second;
};

template <class C, class HashF>
class HashsetEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    unsigned __int64 GetCachedHash(unsigned __int64 maskValue) const { return HashF()(Value) & maskValue; }

    __int64 NextInChain;
    C Value;
};

template <class C, class HashF>
class HashsetNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    unsigned __int64 GetCachedHash(unsigned __int64 maskValue) const { return HashF()(Value) & maskValue; }

    __int64 NextInChain;
    C Value;
};

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    unsigned __int64 GetCachedHash(unsigned __int64 maskValue) const { return HashValue; }

    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    unsigned __int64 GetCachedHash(unsigned __int64 maskValue) const { return HashValue; }

    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        unsigned __int64 EntryCount;
        unsigned __int64 SizeMask;
    };

private:
    const Entry& E(unsigned __int64 index) const { return reinterpret_cast<const Entry*>(pTable + 1)[index]; }

    template <class K>
    __int64 findIndex(const K& key) const
    {
        if (!pTable)
            return -1;
        unsigned __int64 hashValue = HashF()(key) & pTable->SizeMask;
        return findIndexCore(key, hashValue);
    }

    template <class K>
    __int64 findIndexCore(const K& key, unsigned __int64 hashValue) const
    {
        unsigned __int64 index = hashValue;
        const Entry* e = &E(index);
        if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
            return -1;
        for (;;)
        {
            if ((e->GetCachedHash(pTable->SizeMask) == hashValue) && (e->Value == key))
                return index;
            index = e->NextInChain;
            if (index == (unsigned __int64)-1)
                break;
            e = &E(index);
        }
        return -1;
    }

    TableType* pTable;
};

typedef GFx::Resource* ResourcePtr;
typedef GFx::ResourceLib::ResourcePtrHashFunc ResourceHash;
typedef HashsetEntry<ResourcePtr, ResourceHash> ResourceEntry;

template <>
template <>
__int64 HashSetBase<ResourcePtr, ResourceHash, ResourceHash, AllocatorGH<ResourcePtr, 2>, ResourceEntry>::findIndexCore<
    ResourcePtr>(const ResourcePtr& key, unsigned __int64 hashValue) const
{
    unsigned __int64 index = hashValue;
    const ResourceEntry* e = &E(index);
    if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
        return -1;
    for (;;)
    {
        if ((e->GetCachedHash(pTable->SizeMask) == hashValue) && (e->Value == key))
            return index;
        index = e->NextInChain;
        if (index == (unsigned __int64)-1)
            break;
        e = &E(index);
    }
    return -1;
}
}
}   // namespace f4m_142126c30

// @f4 0x142126cc0
namespace f4m_142126cc0 {
namespace Scaleform {
namespace GFx {

class ResourceKey {
public:
    class KeyInterface {
    public:
        virtual void f0();
        virtual void f1();
        virtual void Release(void* data);
        virtual void f3();
        virtual void f4();
        virtual bool KeyEquals(void* data, const ResourceKey& key) const;
    };

    KeyInterface* pKeyInterface;
    void* hKeyData;
};

class Resource {
public:
    virtual void f0();
    virtual ResourceKey* GetKey(ResourceKey* pkey);

    char pad[0x20];
    ResourceKey::KeyInterface* pKeyInterface;
    void* hKeyData;
};

namespace ResourceWeakLib {

struct ResourceNode {
    unsigned int keyType;
    unsigned int pad;
    Resource* pResource;

    bool operator==(const ResourceKey& key) const
    {
        bool result = false;
        if (keyType == 0)
        {
            ResourceKey resourceKey;
            ResourceKey* pkey = pResource->GetKey(&resourceKey);
            result = (pkey->pKeyInterface && key.pKeyInterface)
                ? pkey->pKeyInterface->KeyEquals(pkey->hKeyData, key) : false;
            if (resourceKey.pKeyInterface)
                resourceKey.pKeyInterface->Release(resourceKey.hKeyData);
        }
        else
        {
            bool r = (pResource->pKeyInterface && key.pKeyInterface)
                ? pResource->pKeyInterface->KeyEquals(pResource->hKeyData, key) : false;
            result = r;
        }
        return result;
    }

    struct HashOp {
    };
};

} // namespace ResourceWeakLib
} // namespace GFx

template <class T, int SID>
struct AllocatorGH {
};

template <class C, class HashF>
class HashsetCachedEntry {
public:
    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;

    bool IsEmpty() const { return NextInChain == -2; }
    unsigned __int64 GetCachedHash(unsigned __int64) const { return HashValue; }
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        unsigned __int64 EntryCount;
        unsigned __int64 SizeMask;
    };

    TableType* pTable;

    const Entry& E(unsigned __int64 index) const
    {
        return ((const Entry*)(pTable + 1))[index];
    }

private:
    // src: PC_PDB_2019 0x142126cc0
    template <class K>
    __int64 findIndexCore(const K& key, unsigned __int64 hashValue) const;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
template <class K>
__int64 HashSetBase<C, HashF, AltHashF, Allocator, Entry>::findIndexCore(
    const K& key, unsigned __int64 hashValue) const
{
    unsigned __int64 index = hashValue;
    const Entry* e = &E(index);

    if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
        return -1;

    while (1)
    {
        if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->Value == key)
            return index;

        index = e->NextInChain;
        if (index == (unsigned __int64)-1)
            break;

        e = &E(index);
    }
    return -1;
}

} // namespace Scaleform

typedef Scaleform::GFx::ResourceWeakLib::ResourceNode ResourceNode;
typedef ResourceNode::HashOp HashOp;
typedef Scaleform::HashsetCachedEntry<ResourceNode, HashOp> Entry;
typedef Scaleform::AllocatorGH<ResourceNode, 2> TableAllocator;
typedef Scaleform::HashSetBase<ResourceNode, HashOp, HashOp, TableAllocator, Entry> Table;

// src: PC_PDB_2019 0x142126cc0
template __int64 Table::findIndexCore<Scaleform::GFx::ResourceKey>(
    const Scaleform::GFx::ResourceKey&, unsigned __int64) const;
}   // namespace f4m_142126cc0
