// src/f4staging/f4blk_140040000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <new>
#include <stdlib.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <stdarg.h>
#include <stdio.h>

// @f4 0x140046000
namespace f4m_140046000 {
// Does nothing (an empty override or callback).
void FUN_140046000()
{
}
}   // namespace f4m_140046000

// @f4 0x140046010
namespace f4m_140046010 {
class NiRefObject {
public:
    bool FUN_140046010();

    void* vtable;
    uint8_t pad8[0x10];
    void* reference;
};

bool NiRefObject::FUN_140046010()
{
    return reference == 0;
}
}   // namespace f4m_140046010

// @f4 0x140046020
namespace f4m_140046020 {
// src: PC_PDB_2019 0x140046020
// BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<InitActionI>,64,BSTSingletonImplicit> >::QInstance


extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class InitActionI;
// src: PC_PDB_2019 (IBSTCreator<T>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const = 0;
};

// src: PC_PDB_2019 (BSTScatterTableEntry<Key, const Creator*>)
template <class Key, class Creator>
struct FactoryMapEntry
{
    Key key;                            // 00
    const Creator* value;               // 08
    FactoryMapEntry* next;              // 10
};

// The scatter tables' shared end-of-chain sentinel ("deadbeef").
extern char DAT_1436cdea4;

// src: PC_PDB_2019 (BSTFactoryManager: a BSTStaticHashMap<Key, const Creator*, N>, reduced)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    typedef FactoryMapEntry<Key, Creator> Entry;

    BSTFactoryManager() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((Entry*)&DAT_1436cdea4), pEntries(0) {}
    ~BSTFactoryManager();

    uint64_t uiHashPad;                 // 00
    uint32_t uiPad08;                   // 08
    uint32_t uiCapacity;                // 0c
    uint32_t uiFree;                    // 10
    uint32_t uiGood;                    // 14
    Entry* pSentinel;                   // 18
    Entry staticEntries[N];             // 20
    Entry* pEntries;                    // 620 (N = 64)
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

typedef BSTFactoryManager<unsigned int, IBSTCreator<InitActionI>, 16, BSTSingletonImplicit> InitActionFactory;

extern unsigned int DAT_1458ceea8;
extern uint32_t DAT_1458cf058;
extern InitActionFactory DAT_1458ceeb0;
void FUN_142b52760();

template <>
InitActionFactory& BSTSingletonImplicit<InitActionFactory>::QInstance()
{
    struct SpinCounter { unsigned int uiCount; };
    unsigned int uiBarrier = DAT_1458ceea8;
    if (uiBarrier != 2)
    {
        uiBarrier = (unsigned int)_InterlockedCompareExchange((long*)&DAT_1458ceea8, 1, 0);
        if (uiBarrier == 1)
        {
            SpinCounter spin = { 0 };
            do
            {
                if (spin.uiCount < 10000)
                {
                    ++spin.uiCount;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
                uiBarrier = DAT_1458ceea8;
            } while (uiBarrier == 1);
        }
    }

    if (!(DAT_1458cf058 & 1))
    {
        DAT_1458cf058 |= 1;
        new (&DAT_1458ceeb0) InitActionFactory;
        atexit(FUN_142b52760);
    }

    if (uiBarrier == 0)
    {
        _mm_mfence();
        DAT_1458ceea8 = 2;
    }
    return DAT_1458ceeb0;
}
}   // namespace f4m_140046020

// @f4 0x140046150
namespace f4m_140046150 {
// src: PC_PDB_2019 0x140046150
struct BSReadWriteLock
{
    void LockForWrite() throw();
    void UnlockWrite() throw();

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock_140046150
{
    explicit BSAutoWriteLock_140046150(BSReadWriteLock* l) throw() : lock(l) { lock->LockForWrite(); }
    ~BSAutoWriteLock_140046150() throw()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

class BSExtraData;

struct BaseExtraList
{
    void RemoveExtra(BSExtraData* extra, bool deleteIt) throw();

    char data[0x18];
};

class ExtraDataList
{
public:
    void RemoveExtra(BSExtraData* extra, bool deleteIt);

    char pad00[8];
    BaseExtraList extraData;        // 0x08
    BSReadWriteLock extraLock;      // 0x20
};

void ExtraDataList::RemoveExtra(BSExtraData* extra, bool deleteIt)
{
    BSAutoWriteLock_140046150 guard(&extraLock);
    extraData.RemoveExtra(extra, deleteIt);
}
}   // namespace f4m_140046150

// @f4 0x140046280
namespace f4m_140046280 {
struct VirtualObject
{
    virtual void unknown000(int value);
};

void FUN_140046280(VirtualObject** target, VirtualObject* object)
{
    VirtualObject* previous = *target;
    if (object != previous)
    {
        if (previous != NULL)
            previous->unknown000(1);
        *target = object;
    }
}
}   // namespace f4m_140046280

// @f4 0x1400462d0
namespace f4m_1400462d0 {
// A fixed string buffer with inline storage: the data pointer refers to the
// inline array once the buffer has been grown.  src: FormatFixedString260
struct FixedStringBuffer260 {
    char m_szInline[0x108];     // 0x000
    const char* m_pData;        // 0x108
    uint16_t m_uiLength;        // 0x110
    uint16_t m_uiCapacity;      // 0x112

    FixedStringBuffer260() : m_pData(0), m_uiLength(0), m_uiCapacity(0) {}
};

// The plugin list name prefix and the fallback text.  src: reasoned name
extern "C" char DAT_145edb530[];
extern "C" char DAT_142c4bb83[];

// Formats a string into a fixed buffer; the BSFixedString constructor.
// src: symbol table
extern "C" int FUN_140046b70(FixedStringBuffer260* buffer, const char* format, ...);
extern "C" void FUN_141b41d40(void* self, const char* text);

// Names the string that holds the plugin list.  src: reasoned name
void* FUN_1400462d0(void* self)
{
    FixedStringBuffer260 buffer;
    FUN_140046b70(&buffer, "%sPlugins.txt", DAT_145edb530);
    const char* text = buffer.m_pData ? buffer.m_pData : DAT_142c4bb83;
    FUN_141b41d40(self, text);
    return self;
}
}   // namespace f4m_1400462d0

// @f4 0x140046330
namespace f4m_140046330 {
// FixedLengthMemoryManagementPol<char, LEN>  // src: PDB 1.10.155
template <int LEN>
struct FixedLengthMemoryManagementPol
{
    char pMemberString[LEN];
};

// BSStringT<char, LEN, Policy>: an optional heap pointer in front of the policy's inline storage.
// src: PDB 1.10.155
template <class T, int LEN, class Policy>
struct __declspec(align(8)) BSStringT : Policy
{
    T* pString;         // 0x108
    uint16_t sLen;      // 0x110
    uint16_t sMaxLen;   // 0x112
};

// BSStaticStringT<LEN>: the string that keeps its characters inside itself.
// src: PDB 1.10.155
template <int LEN>
struct BSStaticStringT : BSStringT<char, LEN, FixedLengthMemoryManagementPol<LEN> >
{
};

// BSTArray<T, Allocator>  // src: PDB 1.10.155
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        const_iterator(const T* p) { pItem = p; }
        const T& operator*() const { return *pItem; }
        const_iterator& operator++() { ++pItem; return *this; }
        bool operator!=(const const_iterator& r) const { return pItem != r.pItem; }
        const T* pItem;
    };
    const_iterator begin() const { const T* p = 0; if (size) p = (const T*)data; return p; }
    const_iterator end() const { return !size ? 0 : (const T*)data + size; }
};


// BSSystemFile  // src: PDB 1.10.155
struct BSSystemFile
{
    void SetErrorState(unsigned int auiError) { uiFlags = (uiFlags & 0x80000000) | auiError; }
    unsigned int uiFlags;   // 0x00
    void* hFile;            // 0x08
};

// TESFile  // src: PDB 1.10.155
struct TESFile
{
    unsigned char pad000[0x70];                 // 0x000
    char m_Filename[260];                       // 0x070
    unsigned char pad174[0x358 - 0x174];        // 0x174
    unsigned int iMasterCount;                  // 0x358
};

// BSUtilities::pLocalAppDataPath  // src: PDB 1.10.155
extern const char DAT_145edb530[];
// The header line every Plugins.txt starts with, kept by pointer.
extern const char* DAT_1436cded8;

extern "C" __declspec(dllimport) unsigned long __stdcall GetFileAttributesA(const char* apFileName);
extern "C" __declspec(dllimport) int __stdcall SetFileAttributesA(const char* apFileName, unsigned long auiAttributes);

// BSStringT<char,260,FixedLengthMemoryManagementPol>::SPrintF  // src: PDB 1.10.155
int FUN_140046b70(BSStringT<char, 260, FixedLengthMemoryManagementPol<260> >* apString, const char* apFormat, ...);

// TESFile::GetChecked  // src: PDB 1.10.155
bool FUN_140132040(TESFile* apFile);

// BSFixedString::BSFixedString(const char*)  // src: PDB 1.10.155
void FUN_141b41d40(BSFixedString* apThis, const char* apString);
// BSFixedString::~BSFixedString()  // src: PDB 1.10.155
void FUN_141b41e60(BSFixedString* apThis);
// BSFixedString::QString()  // src: PDB 1.10.155
const char* FUN_141b41fe0(BSFixedString* apThis);

// BSSystemFile::BSSystemFile(const char*, AccessMode, OpenMode, bool, unsigned __int64, bool)
// src: PDB 1.10.155
void FUN_141b46f50(BSSystemFile* apThis, const char* apFileName, unsigned int aeAccessMode,
                   unsigned int aeOpenMode, bool abAsync, unsigned __int64 auiReserved, bool abUnused);
// BSSystemFile::~BSSystemFile()  // src: PDB 1.10.155
void FUN_141b46fa0(BSSystemFile* apThis);
// BSSystemFile::DeleteFileA(const char*)  // src: PDB 1.10.155
unsigned int FUN_141b474c0(const char* apFileName);
// BSSystemFile::DoWrite(const void*, unsigned int, unsigned __int64*)  // src: PDB 1.10.155
unsigned int FUN_141b47920(BSSystemFile* apThis, const void* apvData, unsigned int auiSize,
                           unsigned __int64* apuiWritten);
// BSSystemFile::DoFlush()  // src: PDB 1.10.155
unsigned int FUN_141b47b50(BSSystemFile* apThis);

// BSGameDataSystemUtility::IsDLCMasterOrCCFile(const char*)  // src: PDB 1.10.155
bool FUN_14292bbe0(const char* apFileName);

namespace PluginsFile
{
    // src: PC_PDB_2019 0x140046330
    bool WriteOut(const BSTArray<TESFile*, BSTArrayHeapAllocator>& aFileList)
    {
        bool bOk = true;

        BSStaticStringT<260> strpluginName;
        strpluginName.pString = nullptr;
        strpluginName.sLen = 0;
        strpluginName.sMaxLen = 0;
        FUN_140046b70(&strpluginName, "%sPlugins.txt", DAT_145edb530);

        BSFixedString strdataFilename;
        FUN_141b41d40(&strdataFilename, strpluginName.pString ? strpluginName.pString : "");

        unsigned long uiAttributes = GetFileAttributesA(FUN_141b41fe0(&strdataFilename));
        if (uiAttributes != 0xFFFFFFFF)
        {
            SetFileAttributesA(FUN_141b41fe0(&strdataFilename), uiAttributes & 0xFFFFFFFE);
            if (FUN_141b474c0(FUN_141b41fe0(&strdataFilename)) != 0)
                bOk = false;
        }

        if (aFileList.size != 0 && bOk)
        {
            BSSystemFile pluginFile;
            FUN_141b46f50(&pluginFile, FUN_141b41fe0(&strdataFilename), 2, 2, false, 0, false);

            if ((pluginFile.uiFlags & 0x3FFFFFFF) == 0)
            {
                unsigned __int64 written = 0;
                const char* pHeader = DAT_1436cded8;
                pluginFile.SetErrorState(FUN_141b47920(&pluginFile, pHeader, (unsigned int)strlen(pHeader), &written));

                for (BSTArray<TESFile*, BSTArrayHeapAllocator>::const_iterator pIter = aFileList.begin(), pEnd = aFileList.end(); pIter != pEnd; ++pIter)
                {
                    TESFile* pPlugin = *pIter;
                    if (pPlugin != nullptr
                        && pPlugin->iMasterCount != 0
                        && !FUN_14292bbe0(pPlugin->m_Filename))
                    {
                        strpluginName.pString = nullptr;
                        strpluginName.sLen = 0;
                        strpluginName.sMaxLen = 0;

                        bool bChecked = FUN_140132040(pPlugin);
                        FUN_140046b70(&strpluginName, "%s%s\n", bChecked ? "*" : "", pPlugin->m_Filename);

                        unsigned int uiLength = strpluginName.sLen == 0xFFFF
                                                    ? (unsigned int)strlen(strpluginName.pString)
                                                    : (unsigned int)strpluginName.sLen;
                        pluginFile.SetErrorState(FUN_141b47920(&pluginFile, strpluginName.pString ? strpluginName.pString : "", uiLength, &written));
                    }
                }
            }
            else
            {
                bOk = false;
            }

            pluginFile.SetErrorState(FUN_141b47b50(&pluginFile));
            FUN_141b46fa0(&pluginFile);
        }

        FUN_141b41e60(&strdataFilename);
        return bOk;
    }
}
}   // namespace f4m_140046330

// @f4 0x1400467d0
namespace f4m_1400467d0 {
struct SearchContext {
    void** items;         // +0x00
    uint8_t pad_08[0x08]; // +0x08
    uint32_t count;       // +0x10

    int32_t Find(void** key) const
    {
        uint32_t n = count;
        int32_t result = -1;
        for (uint32_t index = 0; index < n && result == -1; ++index) {
            if (items[index] == *key)
                result = (int32_t)index;
        }
        return result;
    }
};

int32_t FUN_140046a20(SearchContext* context, void** key);
int32_t FUN_1400467d0(SearchContext* context, void** key)
{
    int32_t result = context->Find(key);
    if (result == -1)
        result = FUN_140046a20(context, key);
    return result;
}
}   // namespace f4m_1400467d0

// @f4 0x140046830
namespace f4m_140046830 {
// A fixed string handle: one pointer to the interned string data.
class BSFixedString {
public:
    BSFixedString(const BSFixedString& rhs);

    void* data;
};

// The block an array of fixed strings lives in.
struct FixedStringArray {
    BSFixedString* data;
};

// Constructs count strings at data[index], copying each one from value.
void FUN_140046830(FixedStringArray* array, uint32_t index, uint32_t count, const BSFixedString& value)
{
    BSFixedString* slot = array->data + index;
    if (count == 0)
        return;

    uint64_t remaining = count;
    do {
        if (slot)
            slot->BSFixedString::BSFixedString(value);
        ++slot;
    } while (--remaining);
}
}   // namespace f4m_140046830

// @f4 0x140046880
namespace f4m_140046880 {
// An engine array of 8-byte elements (pointers): the heap block, then the element count.  src: modding community (layout)
class BSTPointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    int32_t FUN_140046880(void* const& item, uint32_t startIndex) const;
};

// Index of the first element equal to item at or after startIndex, or -1.
int32_t BSTPointerArray::FUN_140046880(void* const& item, uint32_t startIndex) const
{
    int32_t index = -1;
    for (uint32_t i = startIndex; i < size && index == -1; ++i) {
        if (static_cast<void**>(data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140046880

// @f4 0x1400468d0
namespace f4m_1400468d0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_1400468d0(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1400468d0

// @f4 0x140046930
namespace f4m_140046930 {
extern "C" {
    extern void* DAT_142c4a930[];
    extern __declspec(thread) uint32_t DAT_146a8c9c0;
    extern void __fastcall FUN_140024120();
}

struct _140046930_Coll {
    virtual void v0() = 0;
    virtual void __fastcall Register(void* setting) = 0;
};

extern "C" _140046930_Coll* DAT_145edb528;

struct _140046930_Setting {
    void* vtbl;
    void* name;
    void* defVal;

    // src: reasoned name
    _140046930_Setting(void* a2, void* a3);
};

_140046930_Setting::_140046930_Setting(void* a2, void* a3)
    : defVal(a2), name(a3), vtbl(DAT_142c4a930)
{
    uint32_t saved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Register(this);
    DAT_146a8c9c0 = saved;
}
}   // namespace f4m_140046930

// @f4 0x140046a20
namespace f4m_140046a20 {
struct SharedString
{
    const void* entry;
    SharedString* FUN_141b41d70(const SharedString& source);
};

struct StringArrayStorage
{
    SharedString* entries;
    uint32_t capacity;
};

struct StringArray : StringArrayStorage
{
    uint32_t size;
};

struct AllocatorOperations;
struct ArrayAllocator
{
    const AllocatorOperations* operations;
    StringArray* array;
};

extern const AllocatorOperations DAT_142c4a948;
extern const AllocatorOperations DAT_142c496c8;

uint32_t FUN_141b10d80(uint32_t* size, ArrayAllocator* allocator,
                      uint32_t capacity, uint32_t elementSize);

uint32_t FUN_140046a20(StringArray* array, const SharedString& value)
{
    ArrayAllocator allocator = { &DAT_142c4a948, array };
    const uint32_t index = FUN_141b10d80(&array->size, &allocator, array->capacity, sizeof(SharedString));
    allocator.operations = &DAT_142c496c8;

    if (index != uint32_t(-1))
    {
        SharedString* slot = array->entries + index;
        if (slot)
            slot->FUN_141b41d70(value);
    }
    return index;
}
}   // namespace f4m_140046a20

// @f4 0x140046aa0
namespace f4m_140046aa0 {
struct BSFixedString;  // BSFixedString

// BSTArray<BSFixedString, BSTArrayHeapAllocator>
struct BSFixedStringArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSFixedStringArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSFixedString) */);
}
}   // namespace f4m_140046aa0

// @f4 0x140046b00
namespace f4m_140046b00 {
extern "C" uint32_t FUN_141b47b50();

void FUN_140046b00(uint32_t* self)
{
    uint32_t v = FUN_141b47b50();
    *self = (*self & 0x80000000u) | v;
}
}   // namespace f4m_140046b00

// @f4 0x140046b70
namespace f4m_140046b70 {
class FixedStringBuffer260;
int FUN_140046bc0(FixedStringBuffer260* output, const char* format, va_list args);

// src: the formatting helper assigns the formatted text to a 260-byte inline buffer.
int FormatFixedString260(FixedStringBuffer260* output, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    int length = FUN_140046bc0(output, format, args);
    va_end(args);
    return length;
}
}   // namespace f4m_140046b70

// @f4 0x140046bc0
namespace f4m_140046bc0 {
struct _140046bc0_BSString {
    uint8_t inlineBuf[0x108];
    char* data;
    uint16_t len;
    uint16_t cap;

    // Formats into a stack buffer, truncating oversized format strings, and assigns into inline or heap storage.
    // src: reasoned name
    int Format_140046bc0(char* fmt, va_list args);
};

int _140046bc0_BSString::Format_140046bc0(char* fmt, va_list args) {
    char buf[0x1000];
    if (strlen(fmt) > 0x1000) {
        fmt[0xfff] = '\0';
    }
    int r = vsprintf_s(buf, 0x1000, fmt, args);
    size_t slen = strlen(buf);
    size_t needed = slen + 1;
    if (needed > cap) {
        size_t target = 0x104;
        data = (char*)this;
        cap = (uint16_t)target;
        if (needed > target) {
            needed = target;
        }
    }
    if (needed <= slen) {
        slen = needed - 1;
    }
    if (data) {
        if (cap >= 1) {
            size_t dstSize = (cap < slen) ? cap : slen;
            if (buf + slen > data && data + dstSize > buf) {
                memmove_s(data, dstSize, buf, slen);
            } else {
                memcpy_s(data, dstSize, buf, slen);
            }
            data[slen] = '\0';
            len = (uint16_t)(slen <= 0xffff ? slen : 0xffff);
        } else {
            len = 0;
        }
    }
    return r;
}
}   // namespace f4m_140046bc0

// @f4 0x140046cf0
namespace f4m_140046cf0 {
extern "C" uint32_t FUN_141b47920();

struct S { uint32_t v; };

void FUN_140046cf0(S* self)
{
    uint32_t r = FUN_141b47920();
    self->v &= 0x80000000;
    self->v |= r;
}
}   // namespace f4m_140046cf0

// @f4 0x140046d60
namespace f4m_140046d60 {
// Always false (a trivial override).
bool FUN_140046d60()
{
    return false;
}
}   // namespace f4m_140046d60

// @f4 0x140046d70
namespace f4m_140046d70 {
// Always false (a trivial override).
bool FUN_140046d70()
{
    return false;
}
}   // namespace f4m_140046d70

// @f4 0x140046d80
namespace f4m_140046d80 {
// Always false (a trivial override).
bool FUN_140046d80()
{
    return false;
}
}   // namespace f4m_140046d80

// @f4 0x140046d90
namespace f4m_140046d90 {
// Always false (a trivial override).
bool FUN_140046d90()
{
    return false;
}
}   // namespace f4m_140046d90

// @f4 0x140046da0
namespace f4m_140046da0 {
// Does nothing (an empty override or callback).
void FUN_140046da0()
{
}
}   // namespace f4m_140046da0

// @f4 0x140046db0
namespace f4m_140046db0 {
// Does nothing (an empty override or callback).
void FUN_140046db0()
{
}
}   // namespace f4m_140046db0

// @f4 0x140046dc0
namespace f4m_140046dc0 {
// Does nothing (an empty override or callback).
void FUN_140046dc0()
{
}
}   // namespace f4m_140046dc0

// @f4 0x140046dd0
namespace f4m_140046dd0 {
struct AttachParentArrayBase {
    uint64_t unk08;
    uint32_t unk10;
    AttachParentArrayBase();
};

AttachParentArrayBase::AttachParentArrayBase() : unk08(0), unk10(0) {}

class BGSAttachParentArray : public AttachParentArrayBase {
public:
    virtual ~BGSAttachParentArray() {}
    BGSAttachParentArray();
};

BGSAttachParentArray::BGSAttachParentArray() {}

BGSAttachParentArray* FUN_140046dd0(BGSAttachParentArray* self)
{
    self->BGSAttachParentArray::BGSAttachParentArray();
    return self;
}
}   // namespace f4m_140046dd0

// @f4 0x140046df0
namespace f4m_140046df0 {
extern "C" char DAT_142c4bf78[];
extern "C" char DAT_142c4bf38[];
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern "C" void FUN_141b0f450(void*, void*);
extern "C" void FUN_141b0f2e0(void*, void*, int);
extern "C" void FUN_140047410(void* self);

struct S { void* vtbl; void* p8; uint32_t f10; };

void FUN_140046df0(S* self)
{
    self->vtbl = DAT_142c4bf78;
    FUN_140047410(self);
    void* p = self->p8;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, p, 0);
    self->p8 = nullptr;
    self->f10 = 0;
    self->vtbl = DAT_142c4bf38;
}
}   // namespace f4m_140046df0

// @f4 0x140046e70
namespace f4m_140046e70 {
struct AttachParent;
struct MemoryManager;

struct BGSAttachParentArray
{
    const void* vtable;
    AttachParent** parents;
    uint32_t count;

    void FUN_140046e70();
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);
void FUN_140047410(BGSAttachParentArray* parents);

inline void FreeParents(AttachParent** parents)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, parents, false);
}

void BGSAttachParentArray::FUN_140046e70()
{
    FreeParents(parents);
    parents = nullptr;
    count = 0;
    return FUN_140047410(this);
}
}   // namespace f4m_140046e70

// @f4 0x140046ed0
namespace f4m_140046ed0 {
// src: PC_PDB_2019 0x140046ed0

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiValue, unsigned int auiSeed);
}

template <class K, class V>
struct BSTScatterTableEntry
{
    K key;
    V value;
    BSTScatterTableEntry* pNext;
};

template <class K, class V>
class BSTHashMap
{
public:
    typedef BSTScatterTableEntry<K, V> entry_type;

    __forceinline const entry_type* Find(const K& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(akKey), 0);
        if (!pTable) {
            return 0;
        }
        const entry_type* pFound = 0;
        {
            const entry_type* pEntry = &pTable[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->key == akKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    __forceinline bool GetAt(const K& akKey, V& arValue) const
    {
        const entry_type* pEntry = Find(akKey);
        bool bFound = pEntry != 0;
        if (bFound) {
            arValue = pEntry->value;
        }
        return bFound;
    }

    char pad00[0x0c];
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    char pad20[0x08];
    entry_type* pTable;
};

class BGSKeyword;
struct AttachParentGroups;

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class BGSAttachParentArray : public BaseFormComponent
{
public:
    unsigned int GetParentGroupNumber(BGSKeyword* apParent) const;
    char pad08[0x18 - 0x08];
};

extern "C" BSTHashMap<const BGSAttachParentArray*, const AttachParentGroups*> DAT_1436cdf10;

unsigned int FUN_140047980(BGSKeyword* apParent, const AttachParentGroups* apGroups);

unsigned int BGSAttachParentArray::GetParentGroupNumber(BGSKeyword* apParent) const
{
    const AttachParentGroups* pGroups;
    if (DAT_1436cdf10.GetAt(this, pGroups)) {
        return FUN_140047980(apParent, pGroups);
    }
    return 0;
}
}   // namespace f4m_140046ed0
