// src/f4staging/f4blk_141bb0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include <new>
#include <stdlib.h>
#include "BSFixedString.h"

// @f4 0x141bbf6d0
namespace f4m_141bbf6d0 {
// src: PC_PDB_2019 0x141bbf6d0
// Gamebryo/CoreLibs/NiMain/NiStream.cpp (template instantiated here)

class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void Deallocate(void* pvMem, bool bAligned);

protected:
    static void UpdateInitState(char* pcInstance, unsigned int* puiState);
};

// The global memory manager and its initialization state.
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    return DAT_1438cc980;
}

class BSFixedString
{
public:
    BSFixedString(const char* pcString);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& kString);
    BSFixedString& operator=(BSFixedString&& kString);
    bool operator!=(const BSFixedString& kString) const { return pString != kString.pString; }

    static void operator delete[](void* pvMem) { MemoryManager::GetSingleton().Deallocate(pvMem, false); }

    const char* pString;
};

template <class T>
class NiTNewInterface
{
public:
    static T* Allocate(unsigned int uiNumElements);
    static void Deallocate(T* pArray) { delete[] pArray; }
};

template <class T, class TAlloc>
class NiTLargeArray
{
public:
    virtual ~NiTLargeArray();

    void SetSize(unsigned int uiMaxSize);

protected:
    T* m_pBase;
    unsigned int m_uiMaxSize;
    unsigned int m_uiSize;
    unsigned int m_uiESize;
    unsigned int m_uiGrowBy;
};

template <class T, class TAlloc>
void NiTLargeArray<T, TAlloc>::SetSize(unsigned int uiMaxSize)
{
    if (uiMaxSize == m_uiMaxSize)
        return;

    // Release the elements beyond the new end.
    if (uiMaxSize < m_uiSize)
    {
        for (unsigned int i = uiMaxSize; i < m_uiSize; i++)
        {
            if (m_pBase[i] != T(0))
            {
                m_pBase[i] = T(0);
                m_uiESize--;
            }
        }
        m_uiSize = uiMaxSize;
    }

    T* pSaveBase = m_pBase;
    m_uiMaxSize = uiMaxSize;
    if (uiMaxSize > 0)
    {
        m_pBase = TAlloc::Allocate(m_uiMaxSize);

        unsigned int i;
        for (i = 0; i < m_uiSize; i++)
            m_pBase[i] = pSaveBase[i];
        for (i = m_uiSize; i < m_uiMaxSize; i++)
            m_pBase[i] = T(0);
    }
    else
    {
        m_pBase = 0;
    }

    TAlloc::Deallocate(pSaveBase);
}

template void NiTLargeArray<BSFixedString, NiTNewInterface<BSFixedString> >::SetSize(unsigned int uiMaxSize);
}   // namespace f4m_141bbf6d0

// @f4 0x141bbfb10
namespace f4m_141bbfb10 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    __declspec(nothrow) void* Allocate(size_t size, unsigned int alignment, bool aligned);
    void Deallocate(void* memory, bool aligned);

protected:
    static __declspec(nothrow) void UpdateInitState(char* buffer, unsigned int* fence);
};

enum MEM_CONTEXT : int
{
    kCamera = 0x3b
};

extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }

    ~AutoMemContext()
    {
        DAT_146a8c9c0 = previousContext;
    }

private:
    MEM_CONTEXT previousContext;
};

class NiObject : public NiRefObject
{
protected:
    NiObject();

public:
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, false);
    }
};

class NiCloningProcess;
class NiAVObjectPalette;
extern "C" void FUN_141bc9a70(void* self, void* other, void* stream);
extern "C" void FUN_141bc08a0(void* self);

class NiAVObjectPalette : public NiObject
{
public:
    NiAVObjectPalette() : NiObject() {}
    virtual void LinkObjectNiStream();
};

extern char DAT_14384965c[];

class NiDefaultAVObjectPalette : public NiAVObjectPalette
{
public:
    __forceinline NiDefaultAVObjectPalette() : NiAVObjectPalette()
    {
        unsigned cap = 1;
        unsigned i = 31;
        for (;;)
        {
            if (i-- == 0)
                break;
            cap += cap;
            if (cap < 0x25)
                continue;
            break;
        }

        void* dat = DAT_14384965c;
        f28 = cap;
        f32 = cap;
        f40 = dat;
        f36 = cap;

        void* table = MemoryManager::Instance().Allocate(((size_t)cap * 3) << 3, 0, false);
        f56 = table;
        if (table)
        {
            unsigned n = f28;
            if (n)
            {
                unsigned char* p = (unsigned char*)table + 0x10;
                do
                {
                    *(void**)p = nullptr;
                    p += 0x18;
                } while (--n);
            }
        }
        m_pkScene = nullptr;
        FUN_141bc08a0(this);
    }

    virtual NiObject* CreateClone(NiCloningProcess& kCloning);

private:
    char pad16[12];
    unsigned f28;
    unsigned f32;
    unsigned f36;
    void* f40;
    char pad48[8];
    void* f56;
    void* m_pkScene;
};

// src: PC_PDB_2019 0x141bbfb10
NiObject* NiDefaultAVObjectPalette::CreateClone(NiCloningProcess& kCloning)
{
    AutoMemContext context(kCamera);
    NiDefaultAVObjectPalette* clone = new NiDefaultAVObjectPalette;
    FUN_141bc9a70(this, clone, &kCloning);
    return clone;
}
}   // namespace f4m_141bbfb10

// @f4 0x141bbfc90
namespace f4m_141bbfc90 {
class NiAVObject;
class NiObject;
class NiStream;

class BSFixedString
{
public:
    BSFixedString();
    explicit BSFixedString(const char* apText);
    ~BSFixedString();

    bool operator==(const BSFixedString& arOther) const
    {
        return m_kHandle == arOther.m_kHandle;
    }

    bool operator!=(const BSFixedString& arOther) const
    {
        return m_kHandle != arOther.m_kHandle;
    }

private:
    const void* m_kHandle;
};

class NiStreamReader
{
public:
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual size_t Read(void* apDestination, size_t auiSize);

private:
    size_t m_uiPosition;
};

class NiStream
{
public:
    void LoadCStringAsFixedString(BSFixedString& arString);
    NiObject* ResolveLinkID();

    NiStreamReader* GetReader()
    {
        return m_pReader;
    }

private:
    unsigned char _pad0000[0x398];
    NiStreamReader* m_pReader;
};

class NiAVObjectPalette
{
public:
    virtual void LoadBinary(NiStream& arStream);
};

class NiDefaultAVObjectPalette;

struct NiDefaultAVObjectPaletteVTable
{
    void* Unused[41];
    void (__fastcall* SetAVObject)(NiDefaultAVObjectPalette*, const BSFixedString&, NiAVObject*);
};

class NiDefaultAVObjectPalette : public NiAVObjectPalette
{
public:
    virtual void LoadBinary(NiStream& arStream) override;

private:
    unsigned char _pad0008[0x38];
    NiAVObject* m_pkScene;
};

extern BSFixedString g_1458d4170;
extern unsigned int g_1458d4178;
void FUN_142b57d10();

// Reads the scene link, a count-prefixed name/object table, and registers every valid pair.
// src: PC_PDB_2019 0x141bbfc90
void NiDefaultAVObjectPalette::LoadBinary(NiStream& arStream)
{
    NiAVObjectPalette::LoadBinary(arStream);
    m_pkScene = reinterpret_cast<NiAVObject*>(arStream.ResolveLinkID());

    unsigned int uiCount = 0;
    NiStreamReader* pReader = arStream.GetReader();
    size_t uiRead = pReader->Read(&uiCount, sizeof(uiCount));
    *reinterpret_cast<size_t*>(reinterpret_cast<unsigned char*>(pReader) + sizeof(void*)) += uiRead;

    while (uiCount != 0)
    {
        --uiCount;

        BSFixedString fixed;
        arStream.LoadCStringAsFixedString(fixed);
        NiAVObject* pObject = reinterpret_cast<NiAVObject*>(arStream.ResolveLinkID());

        unsigned int uiInit = g_1458d4178;
        if ((uiInit & 1) == 0)
        {
            uiInit |= 1;
            g_1458d4178 = uiInit;
            new (&g_1458d4170) BSFixedString("");
            atexit(FUN_142b57d10);
        }

        if (fixed != g_1458d4170 && pObject)
        {
            NiDefaultAVObjectPaletteVTable* pVTable =
                *reinterpret_cast<NiDefaultAVObjectPaletteVTable**>(this);
            pVTable->SetAVObject(this, fixed, pObject);
        }
    }
}
}   // namespace f4m_141bbfc90

// @f4 0x141bbfda0
namespace f4m_141bbfda0 {
class NiStream;

namespace BSCRC32 {
    void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

struct NiAVObject {
    void* vtbl;                 // +0x00
    unsigned int refCount;      // +0x08
    BSFixedString m_name;       // +0x10
};

// BSTScatterTableEntry<BSFixedString, NiAVObject*>
struct ObjEntry {
    BSFixedString key;          // +0x00
    NiAVObject* value;          // +0x08
    ObjEntry* next;             // +0x10
};

// BSTScatterTableEntry<BSFixedString, const char*>
struct NameEntry {
    BSFixedString key;          // +0x00
    const char* value;          // +0x08
    NameEntry* next;            // +0x10
};

struct NoOpPreviousValueFunctor {
};

extern unsigned char DAT_143849660[];
void FUN_141b41ca0(BSFixedString*);
void FUN_141b41d40(BSFixedString*, const char*);
void FUN_141b41d70(BSFixedString*, const BSFixedString*);
void FUN_141b41e60(BSFixedString*);
void FUN_141b41ed0(BSFixedString*, const BSFixedString*);
void FUN_141bc2270(struct ObjTable*);
void FUN_141bc9a90(void*, NiStream&);

static inline unsigned int HashKey(const BSFixedString& key)
{
    unsigned int crc;
    BSCRC32::GenerateCRC(crc, (unsigned __int64)key.pData, 0);
    return crc;
}

struct IterBase {
    ~IterBase() {}
};

template <class Entry>
struct TableIter : public IterBase {
    Entry* cur;
    Entry* end;
    TableIter(Entry* c, Entry* e) : cur(c), end(e) {}
    bool operator!=(const TableIter& o) const { return cur != o.cur; }
    TableIter& operator++() {
        do {
            ++cur;
        } while (cur < end && cur->next == 0);
        return *this;
    }
    Entry* operator->() const { return cur; }
};

template <class Entry>
static inline bool IsEmptySlot(Entry* p, Entry* end) {
    return p < end && p->next == 0;
}

// BSTScatterTableBase<BSFixedString, NiAVObject*>
struct ObjTable {
    unsigned int pad00;         // +0x00
    unsigned int capacity;      // +0x04
    unsigned int free;          // +0x08
    unsigned int good;          // +0x0c
    ObjEntry* sentinel;         // +0x10
    unsigned __int64 pad18;     // +0x18
    ObjEntry* entries;          // +0x20
};

struct NameTable;
void FUN_141bc15c0(NameTable* t);

// BSTScatterTableKernel<BSFixedString, const char*>
struct NameTableKernel {
    unsigned int pad00;         // +0x00
    unsigned int capacity;      // +0x04
    unsigned int free;          // +0x08
    unsigned int good;          // +0x0c
    NameEntry* sentinel;        // +0x10
    unsigned __int64 pad18;     // +0x18
    NameEntry* entries;         // +0x20

    NameTableKernel() : capacity(0), free(0), good(0), sentinel((NameEntry*)DAT_143849660), entries(0) {}
    bool FUN_141bc0dc0(NameEntry* table, unsigned int hash, const BSFixedString& key, const char* const& value, NoOpPreviousValueFunctor& functor);
};

// BSTScatterTableBase<BSFixedString, const char*>
struct NameTable : public NameTableKernel {
private:
    void FUN_141bc2380();
public:
    inline bool SetAt(const BSFixedString& key, const char* const& value) {
        unsigned int hash = HashKey(key);
        NoOpPreviousValueFunctor functor;
        while (!this->FUN_141bc0dc0(this->entries, hash, key, value, functor))
            FUN_141bc2380();
        return true;
    }
    inline TableIter<NameEntry> begin() {
        NameEntry* first = 0;
        NameEntry* last = 0;
        if (entries) {
            first = entries;
            last = entries + capacity;
            while (IsEmptySlot(first, last))
                ++first;
        }
        return TableIter<NameEntry>(first, last);
    }
    inline TableIter<NameEntry> end() {
        NameEntry* last;
        if (entries)
            last = entries + capacity;
        else
            last = 0;
        return TableIter<NameEntry>(last, 0);
    }
};

// BSTHashMap<BSFixedString, NiAVObject*, BSTDefaultScatterTable>
struct ObjHashMap {
    void* pad00;                // +0x00
    ObjTable table;             // +0x08
};

// BSTHashMap<BSFixedString, const char*, BSTDefaultScatterTable>
struct NameHashMap {
    void* pad00;                // +0x00
    NameTable table;            // +0x08
    inline bool SetAt(const BSFixedString& key, const char* const& value) {
        return table.SetAt(key, value);
    }
    inline TableIter<NameEntry> begin() { return table.begin(); }
    inline TableIter<NameEntry> end() { return table.end(); }
};

class NiDefaultAVObjectPalette {
public:
    virtual void LinkObject(NiStream& stream);

    unsigned int m_uiRefCount;  // +0x08
    ObjHashMap m_kHash;         // +0x10
    NiAVObject* m_pkScene;      // +0x40
};

static inline bool GetAtObj(ObjTable& table, const BSFixedString& key, NiAVObject*& outVal)
{
    ObjEntry* found = 0;
    unsigned int hash = HashKey(key);
    if (table.entries) {
        ObjEntry* e = &table.entries[hash & (table.capacity - 1)];
        if (e && e->next != 0) {
            do {
                if (e->key.pData == key.pData) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != table.sentinel);
        }
    }
    ObjEntry* t = 0;
    if (found)
        t = found;
    bool ok = (t != 0);
    if (ok)
        outVal = t->value;
    return ok;
}

static inline ObjEntry* GetFreeEntry(ObjTable& table)
{
    ObjEntry* freeEntry = 0;
    if (table.free) {
        do {
            table.good = (table.good - 1) & (table.capacity - 1);
            if (table.entries[table.good].next == 0)
                freeEntry = &table.entries[table.good];
        } while (!freeEntry);
        --table.free;
    }
    return freeEntry;
}

// src: PC_PDB_2019 0x141bbfda0
void NiDefaultAVObjectPalette::LinkObject(NiStream& stream)
{
    FUN_141bc9a90(this, stream);

    // Collect the keys whose object has since been renamed.
    NameHashMap swapThese;

    ObjTable& kHash = m_kHash.table;
    ObjEntry* it = 0;
    ObjEntry* itEnd = 0;
    if (kHash.entries) {
        it = kHash.entries;
        itEnd = kHash.entries + kHash.capacity;
        while (IsEmptySlot(it, itEnd))
            ++it;
    }
    ObjEntry* end;
    if (kHash.entries)
        end = kHash.entries + kHash.capacity;
    else
        end = 0;
    while (it != end) {
        BSFixedString key;
        FUN_141b41ca0(&key);
        NiAVObject* obj = 0;
        if (it) {
            FUN_141b41ed0(&key, &it->key);
            obj = it->value;
        }
        if (key.QString() && obj && obj->m_name.QString()
            && strcmp(key.QString(), obj->m_name.QString()) != 0) {
            swapThese.SetAt(key, obj->m_name.QString());
        }
        do {
            ++it;
        } while (it < itEnd && it->next == 0);
        FUN_141b41e60(&key);
    }

    // Re-key each of them under the object's current name.
    for (TableIter<NameEntry> swapIt = swapThese.begin(), swapEnd = swapThese.end(); swapIt != swapEnd; ) {
        BSFixedString badKey;
        FUN_141b41ca0(&badKey);
        const char* gk = 0;
        NiAVObject* obj = 0;
        if (swapIt.cur) {
            FUN_141b41ed0(&badKey, &swapIt->key);
            gk = swapIt->value;
        }
        if (badKey.QString() && gk) {
            BSFixedString key;
            FUN_141b41d40(&key, gk);

            // Look up the object under the old key.
            GetAtObj(kHash, badKey, obj);

            // Insert it under the new key.
            unsigned int hash = HashKey(key);
            for (;;) {
                ObjEntry* entries = kHash.entries;
                if (entries) {
                    unsigned int mask = kHash.capacity - 1;
                    ObjEntry* slot = &entries[hash & mask];
                    if (slot->next == 0) {
                        ObjEntry* sentinel = kHash.sentinel;
                        FUN_141b41d70(&slot->key, &key);
                        slot->value = obj;
                        slot->next = sentinel;
                        --kHash.free;
                        break;
                    }
                    ObjEntry* e = slot;
                    do {
                        if (e->key.pData == key.pData) {
                            e->value = obj;
                            goto inserted;
                        }
                        e = e->next;
                    } while (e != kHash.sentinel);
                    ObjEntry* freeEntry = GetFreeEntry(kHash);
                    if (freeEntry) {
                        ObjEntry* home = &entries[HashKey(slot->key) & (kHash.capacity - 1)];
                        if (slot == home) {
                            ObjEntry* next = slot->next;
                            FUN_141b41d70(&freeEntry->key, &key);
                            freeEntry->value = obj;
                            freeEntry->next = next;
                            slot->next = freeEntry;
                        } else {
                            while (home->next != slot)
                                home = home->next;
                            memcpy_s(freeEntry, sizeof(ObjEntry), slot, sizeof(ObjEntry));
                            home->next = freeEntry;
                            ObjEntry* sentinel = kHash.sentinel;
                            FUN_141b41d70(&slot->key, &key);
                            slot->value = obj;
                            slot->next = sentinel;
                        }
                        break;
                    }
                }
                FUN_141bc2270(&kHash);
            }
inserted:

            // Remove the old key.
            unsigned int removeHash = HashKey(badKey);
            if (kHash.entries) {
                ObjEntry* e = &kHash.entries[removeHash & (kHash.capacity - 1)];
                if (e->next != 0) {
                    ObjEntry* prev = 0;
                    do {
                        if (e->key.pData == badKey.pData)
                            goto found_rm;
                        prev = e;
                        e = e->next;
                    } while (e != kHash.sentinel);
                    goto removed;
                found_rm:
                    ObjEntry* next = e->next;
                    if (next == kHash.sentinel) {
                        if (prev)
                            prev->next = kHash.sentinel;
                        e->next = 0;
                        FUN_141b41e60(&e->key);
                    } else {
                        e->next = 0;
                        FUN_141b41e60(&e->key);
                        memcpy_s(e, sizeof(ObjEntry), next, sizeof(ObjEntry));
                        next->next = 0;
                    }
                    ++kHash.free;
                }
            }
removed:
            FUN_141b41e60(&key);
        }
        ++swapIt;
        FUN_141b41e60(&badKey);
    }
    FUN_141bc15c0(&swapThese.table);
}

bool NameTableKernel::FUN_141bc0dc0(NameEntry* entries, unsigned int hash, const BSFixedString& key, const char* const& value, NoOpPreviousValueFunctor& functor)
{
    if (!entries)
        return false;
    unsigned int mask = capacity - 1;
    NameEntry* slot = &entries[hash & mask];
    if (slot->next == 0) {
        slot->key = key;
        slot->value = value;
        slot->next = sentinel;
        --free;
        return true;
    }
    NameEntry* e = slot;
    while (e->key.pData != key.pData) {
        e = e->next;
        if (e == sentinel) {
            if (free == 0)
                return false;
            NameEntry* fe = 0;
            unsigned int idx = good;
            do {
                idx = (idx - 1) & mask;
                good = idx;
                if (entries[idx].next == 0)
                    fe = &entries[idx];
            } while (!fe);
            --free;
            NameEntry* head = &entries[HashKey(slot->key) & mask];
            if (slot == head) {
                fe->key = key;
                fe->value = value;
                fe->next = slot->next;
                slot->next = fe;
            } else {
                NameEntry* p = head;
                while (p->next != slot)
                    p = p->next;
                *fe = *slot;
                p->next = fe;
                slot->key = key;
                slot->value = value;
                slot->next = sentinel;
            }
            return true;
        }
    }
    e->value = value;
    return true;
}

void NameTable::FUN_141bc2380()
{
    unsigned int newCap = capacity ? capacity * 2 : 8;
    NameEntry* oldEntries = entries;
    unsigned int oldCap = capacity;
    entries = new NameEntry[newCap];
    capacity = newCap;
    free = newCap;
    good = 0;
    for (unsigned int i = 0; i < newCap; ++i)
        entries[i].next = 0;
    if (oldEntries) {
        for (unsigned int i = 0; i < oldCap; ++i) {
            if (oldEntries[i].next != 0) {
                NoOpPreviousValueFunctor f;
                FUN_141bc0dc0(entries, HashKey(oldEntries[i].key), oldEntries[i].key, oldEntries[i].value, f);
            }
        }
        delete[] oldEntries;
    }
}

void FUN_141bc15c0(NameTable* t)
{
    if (t->entries) {
        for (unsigned int i = 0; i < t->capacity; ++i) {
            if (t->entries[i].next != 0) {
                FUN_141b41e60(&t->entries[i].key);
                t->entries[i].next = 0;
            }
        }
        for (unsigned int j = 0; j < t->capacity; ++j) {
            if (t->entries[j].value)
                t->entries[j].value = 0;
        }
        for (unsigned int k = 0; k < t->capacity; ++k)
            t->entries[k].next = 0;
        delete[] t->entries;
        t->entries = 0;
    }
    t->capacity = 0;
    t->free = 0;
    t->good = 0;
    t->sentinel = 0;
}
}   // namespace f4m_141bbfda0
