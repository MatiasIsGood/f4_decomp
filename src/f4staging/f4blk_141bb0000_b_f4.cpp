// src/f4staging/f4blk_141bb0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiRefObject.h"
#include <string.h>
#include "MemoryManager.h"

// @f4 0x141bbb300
namespace f4m_141bbb300 {
class NiObject {
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount() {
        unsigned newRefCount = _InterlockedDecrement(&m_uiRefCount);
        if (newRefCount == 0) DeleteThis();
    }
};

template<class T> class NiPointer {
public:
    T* m_pObject;
    NiPointer(T* p) : m_pObject(p) { if (p) p->IncRefCount(); }
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    bool operator==(const NiPointer& other) const { return m_pObject == other.m_pObject; }
    bool operator!=(const NiPointer& other) const { return m_pObject != other.m_pObject; }
    NiPointer& operator=(const NiPointer& other) {
        T* old = m_pObject;
        if (old != other.m_pObject) {
            if (other.m_pObject) other.m_pObject->IncRefCount();
            m_pObject = other.m_pObject;
            if (old) old->DecRefCount();
        }
        return *this;
    }
};

template<class T> class NiTLargeObjectArray {
public:
    virtual ~NiTLargeObjectArray();
    T* m_pBase;
    unsigned m_uiMaxSize, m_uiSize, m_uiESize, m_uiGrowBy;
    void SetAt(unsigned i, const T& element) {
        if (i >= m_uiSize) {
            m_uiSize = i + 1;
            if (element != T(0)) ++m_uiESize;
        } else if (element != T(0)) {
            if (m_pBase[i] == T(0)) ++m_uiESize;
        } else if (m_pBase[i] != T(0)) {
            --m_uiESize;
        }
        m_pBase[i] = element;
    }
};

class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    virtual bool IsValid() const;
    virtual void Seek(int);
    virtual unsigned long long GetPosition() const;
    virtual void CopyFromStream(NiBinaryStream&);
    virtual size_t DoRead(void*, size_t);
    size_t m_uiAbsoluteCurrentPos;
    void Read(unsigned& value) { m_uiAbsoluteCurrentPos += DoRead(&value, sizeof(value)); }
};

extern void FUN_141b96230(void *self, unsigned int uiMaxSize);
class NiStream {
    unsigned char headerAndSearchPath[784];
    NiTLargeObjectArray<NiPointer<NiObject> > m_kObjects;
    unsigned char m_kObjectSizes[32];
    NiTLargeObjectArray<NiPointer<NiObject> > m_kTopObjects;
    unsigned char m_kFixedStrings[32];
    NiBinaryStream* m_pkIstr;
protected:
    virtual void LoadTopLevelObjects();
};

// src: PC_PDB_2019 0x141bbb300
void NiStream::LoadTopLevelObjects()
{
    unsigned uiTopObjects;
    m_pkIstr->Read(uiTopObjects);
    FUN_141b96230(&m_kTopObjects, uiTopObjects);
    for (unsigned i = 0; i < uiTopObjects; ++i) {
        unsigned uiLinkID;
        m_pkIstr->Read(uiLinkID);
        m_kTopObjects.SetAt(i, uiLinkID == ~0u ? 0 : m_kObjects.m_pBase[uiLinkID].m_pObject);
    }
}
}   // namespace f4m_141bbb300

// @f4 0x141bbb4a0
namespace f4m_141bbb4a0 {
class NiStream;

// src: PC_PDB_2019 (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(const NiPointer& arPointer)
    {
        if (m_pObject != arPointer.m_pObject)
        {
            T* pOld = m_pObject;
            if (arPointer.m_pObject)
                arPointer.m_pObject->IncRefCount();
            m_pObject = arPointer.m_pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    bool operator==(const NiPointer& arPointer) const { return m_pObject == arPointer.m_pObject; }
    bool operator!=(const NiPointer& arPointer) const { return m_pObject != arPointer.m_pObject; }

    T* m_pObject;
};

// The scene-graph object base: slot 27 is LoadBinary (the game's NiObject vftable 0x142e142c8; 40 slots).
class NiObject : public NiRefObject
{
public:
    virtual const void* GetRTTI() const;   // slot 2
    virtual void UnresolvedSlot3();
    virtual void UnresolvedSlot4();
    virtual void UnresolvedSlot5();
    virtual void UnresolvedSlot6();
    virtual void UnresolvedSlot7();
    virtual void UnresolvedSlot8();
    virtual void UnresolvedSlot9();
    virtual void UnresolvedSlot10();
    virtual void UnresolvedSlot11();
    virtual void UnresolvedSlot12();
    virtual void UnresolvedSlot13();
    virtual void UnresolvedSlot14();
    virtual void UnresolvedSlot15();
    virtual void UnresolvedSlot16();
    virtual void UnresolvedSlot17();
    virtual void UnresolvedSlot18();
    virtual void UnresolvedSlot19();
    virtual void UnresolvedSlot20();
    virtual void UnresolvedSlot21();
    virtual void UnresolvedSlot22();
    virtual void UnresolvedSlot23();
    virtual void UnresolvedSlot24();
    virtual void UnresolvedSlot25();
    virtual void UnresolvedSlot26();
    virtual void LoadBinary(NiStream& arStream);   // slot 27
};

// src: PC_PDB_2019 (NiTNewInterface<T>)
template <class T>
class NiTNewInterface
{
};

// src: PC_PDB_2019 (gamebryo NiTLargeArray: vftable, m_pBase, m_uiMaxSize, m_uiSize, m_uiESize, m_uiGrowBy)
template <class T, class TAlloc>
class NiTLargeArray
{
public:
    virtual ~NiTLargeArray();

    void SetSize(unsigned int uiMaxSize);                                     // 0x141b96230
    unsigned int Add(const T& element) { return SetAtGrow(m_uiSize, element); }
    unsigned int SetAtGrow(unsigned int uiIndex, const T& element)
    {
        if (uiIndex >= m_uiMaxSize)
            SetSize(uiIndex + m_uiGrowBy);
        SetAt(uiIndex, element);
        return uiIndex;
    }
    void SetAt(unsigned int uiIndex, const T& element)
    {
        if (uiIndex >= m_uiSize)
        {
            m_uiSize = uiIndex + 1;
            if (element != T(0))
                m_uiESize++;
        }
        else
        {
            if (element != T(0))
            {
                if (m_pBase[uiIndex] == T(0))
                    m_uiESize++;
            }
            else
            {
                if (m_pBase[uiIndex] != T(0))
                    m_uiESize--;
            }
        }
        m_pBase[uiIndex] = element;
    }

    T* m_pBase;                // 0x08
    unsigned int m_uiMaxSize;  // 0x10
    unsigned int m_uiSize;     // 0x14
    unsigned int m_uiESize;    // 0x18
    unsigned int m_uiGrowBy;   // 0x1c
};

// src: PC_PDB_2019 (NiTLargeObjectArray<T>)
template <class T>
class NiTLargeObjectArray : public NiTLargeArray<T, NiTNewInterface<T> >
{
};

// src: PC_PDB_2019 (NiBinaryStream: the read position at +8; slot 5 reads raw bytes)
class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual void UnresolvedSlot1();
    virtual void UnresolvedSlot2();
    virtual void UnresolvedSlot3();
    virtual void UnresolvedSlot4();
    virtual unsigned __int64 DoRead(void* pvBuffer, unsigned __int64 uiBytes);   // slot 5

    unsigned __int64 Read(void* pvBuffer, unsigned __int64 uiBytes)
    {
        unsigned __int64 uiBytesRead = DoRead(pvBuffer, uiBytes);
        m_uiAbsoluteCurrentPos += uiBytesRead;
        return uiBytesRead;
    }

    unsigned __int64 m_uiAbsoluteCurrentPos;   // 0x08
};

typedef NiObject* (*CreateFunction)();

// src: PC_PDB_2019 (gamebryo NiTMapItem / NiTStringPointerMap: the hash and key compare are virtual)
template <class TKEY, class TVAL>
class NiTMapItem
{
public:
    NiTMapItem* m_pkNext;   // 0x00
    TKEY m_key;             // 0x08
    TVAL m_val;             // 0x10
};

template <class TVAL>
class NiTStringPointerMap
{
public:
    virtual ~NiTStringPointerMap();
    virtual unsigned int KeyToHashIndex(const char* key) const;
    virtual bool IsKeysEqual(const char* key1, const char* key2) const;

    bool GetAt(const char* key, TVAL& val) const
    {
        unsigned int uiIndex = KeyToHashIndex(key);
        NiTMapItem<const char*, TVAL>* pkItem = m_pkHashTable[uiIndex];
        while (pkItem)
        {
            if (IsKeysEqual(key, pkItem->m_key))
            {
                val = pkItem->m_val;
                return true;
            }
            pkItem = pkItem->m_pkNext;
        }
        return false;
    }

    unsigned int m_uiHashSize;                       // 0x08
    NiTMapItem<const char*, TVAL>** m_pkHashTable;   // 0x10
};

// src: PC_PDB_2019 (NiStream, 1784 bytes; only the members used here)
class NiStream
{
public:
    // src: gamebryo NiStream error codes
    enum
    {
        NO_CREATE_FUNCTION = 5
    };

protected:
    virtual bool LoadObject();

    // Reads a class name stored as its length and its characters.
    // src: reasoned name (an inlined helper: the PDB lists aucRTTI as LoadObject's only local, so the length the game
    // reads into the stack belongs to a helper, not to LoadObject)
    void LoadRTTIString(char* acName)
    {
        unsigned int uiLength;
        m_pkIstr->Read(&uiLength, 4);
        m_pkIstr->Read(acName, uiLength);
        acName[uiLength] = 0;
    }

public:
    unsigned char unk008[0x310];
    NiTLargeObjectArray<NiPointer<NiObject> > m_kObjects;   // 0x318
    unsigned char unk338[0x60];
    NiBinaryStream* m_pkIstr;                                // 0x398
    unsigned char unk3a0[0x148];
    unsigned int m_uiLastError;                              // 0x4e8
    char m_acLastErrorMessage[260];                          // 0x4ec
};

extern NiTStringPointerMap<CreateFunction>* DAT_145c0a208;   // NiStream::ms_pkLoaders (src: reasoned name; no map binding)

// src: PC_PDB_2019 0x141bbb4a0
bool NiStream::LoadObject()
{
    char aucRTTI[256];
    LoadRTTIString(aucRTTI);

    CreateFunction pfnFunc;
    if (!DAT_145c0a208->GetAt(aucRTTI, pfnFunc))
    {
        m_uiLastError = NO_CREATE_FUNCTION;
        strcpy_s(m_acLastErrorMessage, 260, aucRTTI);
        strcat_s(m_acLastErrorMessage, 260, ": cannot find create function.");
        return false;
    }

    NiObject* pkObject = pfnFunc();
    m_kObjects.Add(pkObject);
    pkObject->LoadBinary(*this);
    return true;
}
}   // namespace f4m_141bbb4a0

// @f4 0x141bbb9d0
namespace f4m_141bbb9d0 {
class NiObject : public NiRefObject
{
public:
    using NiRefObject::DeleteThis;
};

// src: Gamebryo 2.6 source (NiSmartPointer.h)
template <class T>
class NiPointer
{
public:
    NiPointer(T* pObject = 0)
    {
        m_pObject = pObject;
        // Q14: the argument is tested and incremented, not m_pObject as Gamebryo 2.6 writes it; through the member the
        // compiler keeps the temporary pointer as a whole object and gives it rbx ahead of this (rbx/rdi swapped)
        if (pObject)
            pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    // Q14: the new pointer is stored before the old one is released (Gamebryo 2.6 releases first); the game stores first
    NiPointer& operator=(const NiPointer& ptr)
    {
        T* pOld = m_pObject;
        if (pOld != ptr.m_pObject)
        {
            if (ptr.m_pObject)
                ptr.m_pObject->IncRefCount();
            m_pObject = ptr.m_pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    bool operator==(const NiPointer& ptr) const { return (m_pObject == ptr.m_pObject); }
    bool operator!=(const NiPointer& ptr) const { return (m_pObject != ptr.m_pObject); }
    T* m_pObject;
};

// src: Gamebryo 2.6 source (NiTLargeArray.h, NiTLargeArray.inl)
template <class T>
class NiTLargeObjectArray
{
public:
    virtual ~NiTLargeObjectArray();
    unsigned int GetAllocatedSize() const { return m_uiMaxSize; }
    void SetAt(unsigned int uiIndex, const T& element)
    {
        if (uiIndex >= m_uiSize)
        {
            m_uiSize = uiIndex + 1;
            if (element != T(0))
            {
                m_uiESize++;
            }
        }
        else
        {
            if (element != T(0))
            {
                if (m_pBase[uiIndex] == T(0))
                {
                    m_uiESize++;
                }
            }
            else
            {
                if (m_pBase[uiIndex] != T(0))
                {
                    m_uiESize--;
                }
            }
        }

        m_pBase[uiIndex] = element;
    }

    T* m_pBase;
    unsigned int m_uiMaxSize;
    unsigned int m_uiSize;
    unsigned int m_uiESize;
    unsigned int m_uiGrowBy;
};

// src: PC_PDB_2019 (NiBinaryStream: absolute position at 0x8, the read through vtable slot 5)
class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual void GetStatus();
    virtual void SetStatus();
    virtual void GetMode();
    virtual void SetMode();
    virtual uint64_t DoRead(void* pvBuffer, uint64_t uiBytes);

    void Read(void* pvBuffer, uint64_t uiBytes)
    {
        m_uiAbsoluteCurrentPos += DoRead(pvBuffer, uiBytes);
    }

    uint64_t m_uiAbsoluteCurrentPos;
};

// src: Gamebryo 2.6 source (NiTMapBase.h, NiTMapBase.inl GetAt); hashing and key compare are virtual here (vtable slots 1, 2)
template <class TKEY, class TVAL>
class NiTMapItem
{
public:
    NiTMapItem* m_pkNext;
    TKEY m_key;
    TVAL m_val;
};

template <class TKEY, class TVAL>
class NiTMapBase
{
public:
    virtual ~NiTMapBase();
    virtual unsigned int KeyToHashIndex(TKEY key) const;
    virtual bool IsKeysEqual(TKEY key1, TKEY key2) const;

    bool GetAt(TKEY key, TVAL& val) const
    {
        unsigned int uiIndex = KeyToHashIndex(key);
        NiTMapItem<TKEY, TVAL>* pkItem = m_ppkHashTable[uiIndex];
        while (pkItem)
        {
            if (IsKeysEqual(key, pkItem->m_key))
            {
                val = pkItem->m_val;
                return true;
            }
            pkItem = pkItem->m_pkNext;
        }
        return false;
    }

    unsigned int m_uiHashSize;
    NiTMapItem<TKEY, TVAL>** m_ppkHashTable;
};

// src: Gamebryo 2.6 source (NiSystem.inl)
inline char* NiStrcpy(char* pcDest, size_t stDestSize, const char* pcSrc)
{
    strcpy_s(pcDest, stDestSize, pcSrc);
    return pcDest;
}

inline char* NiStrcat(char* pcDest, size_t stDestSize, const char* pcSrc)
{
    strcat_s(pcDest, stDestSize, pcSrc);
    return pcDest;
}

typedef NiObject* (*CreateFunction)();

extern NiTMapBase<const char*, CreateFunction>* DAT_145c0a208;   // NiStream::ms_pkLoaders

class NiStream
{
public:
    virtual ~NiStream();

    enum
    {
        STREAM_OKAY,
        FILE_NOT_LOADED,
        NOT_NIF_FILE,
        OLDER_VERSION,
        LATER_VERSION,
        NO_CREATE_FUNCTION,
        ENDIAN_MISMATCH
    };

protected:
    enum
    {
        MAX_RTTI_LEN = 256,
        SKIPPABLE_MASK = 0x8000,
        NI_MAX_PATH = 260
    };

    bool LoadRTTI();
    void LoadRTTIString(char* pcString)
    {
        unsigned int uiLength;
        m_pkIstr->Read(&uiLength, sizeof(uiLength));
        m_pkIstr->Read(pcString, uiLength);
        pcString[uiLength] = 0;
    }
    void RTTIError(const char* pcRTTI)
    {
        m_uiLastError = NO_CREATE_FUNCTION;
        NiStrcpy(m_acLastErrorMessage, NI_MAX_PATH, pcRTTI);
        NiStrcat(m_acLastErrorMessage, NI_MAX_PATH, ": cannot find create function.");
    }

    unsigned char pad_0008[0x310];                            // 0x008
    NiTLargeObjectArray<NiPointer<NiObject> > m_kObjects;     // 0x318
    unsigned char pad_0338[0x60];                             // 0x338
    NiBinaryStream* m_pkIstr;                                 // 0x398
    unsigned char pad_03a0[0x148];                            // 0x3a0
    unsigned int m_uiLastError;                               // 0x4e8
    char m_acLastErrorMessage[NI_MAX_PATH];                   // 0x4ec
};

// src: PC_PDB_2019 0x141bbb9d0
// src: Gamebryo 2.6 source (NiStream::LoadRTTI, NiStream::LoadRTTIString, NiStream::RTTIError)
bool NiStream::LoadRTTI()
{
    unsigned short usRTTICount;
    m_pkIstr->Read(&usRTTICount, sizeof(usRTTICount));

    MemoryManager::AutoScrapBuffer buffer(usRTTICount * sizeof(CreateFunction), 8);
    CreateFunction* ppfnCreate = static_cast<CreateFunction*>(buffer.pPtr);

    unsigned int i;
    for (i = 0; i < usRTTICount; i++)
    {
        char aucRTTI[MAX_RTTI_LEN];
        LoadRTTIString(aucRTTI);

        // Determine if a create function exists for the RTTI name
        if (!DAT_145c0a208->GetAt(aucRTTI, ppfnCreate[i]))
        {
            RTTIError(aucRTTI);
            ppfnCreate[i] = 0;
        }
    }

    for (i = 0; i < m_kObjects.GetAllocatedSize(); i++)
    {
        unsigned short usRTTI;
        bool bSkippable = false;

        m_pkIstr->Read(&usRTTI, sizeof(usRTTI));
        if ((usRTTI & SKIPPABLE_MASK) != 0)
        {
            bSkippable = true;
            usRTTI &= ~SKIPPABLE_MASK;
        }

        bool bFound = ppfnCreate[usRTTI] != 0;
        if (!bFound && !bSkippable)
        {
            return false;
        }
        else if (!bFound)
        {
            m_kObjects.SetAt(i, 0);
        }
        else
        {
            NiObject* pkObject = ppfnCreate[usRTTI]();
            m_kObjects.SetAt(i, pkObject);
        }
    }

    return true;
}
}   // namespace f4m_141bbb9d0

// @f4 0x141bbbd20
namespace f4m_141bbbd20 {
// src: PC_PDB_2019 0x141bbbd20
void* _NiMalloc(size_t size);
void _NiFree(void* p);
void* NiMalloc(size_t size);
void NiFree(void* p);

struct BSPointerAllocator
{
    unsigned int m_uiCount;
    void* Allocate();
};

template <class A, class K, class V>
class NiTMapBase
{
public:
    struct NiTMapItem
    {
        NiTMapItem* m_pkNext;
        K m_key;
        V m_val;
    };

    NiTMapBase(unsigned int uiHashSize)
    {
        m_uiHashSize = uiHashSize;
        m_kAllocator.m_uiCount = 0;
        m_ppkHashTable = (NiTMapItem**)NiMalloc(sizeof(NiTMapItem*) * uiHashSize);
        memset(m_ppkHashTable, 0, sizeof(NiTMapItem*) * m_uiHashSize);
    }

    virtual ~NiTMapBase()
    {
        RemoveAll();
        NiFree(m_ppkHashTable);
    }

    virtual unsigned int KeyToHashIndex(K key) const = 0;
    virtual bool IsKeysEqual(K key1, K key2) const = 0;
    virtual void SetValue(NiTMapItem* pkItem, K key, V val) = 0;
    virtual void ClearValue(NiTMapItem* pkItem) = 0;
    virtual void Reserved() {}
    virtual void DeleteItem(NiTMapItem* pkItem) = 0;

    void RemoveAll()
    {
        for (unsigned int i = 0; i < m_uiHashSize; i++)
        {
            while (m_ppkHashTable[i])
            {
                NiTMapItem* pkSave = m_ppkHashTable[i];
                m_ppkHashTable[i] = m_ppkHashTable[i]->m_pkNext;
                ClearValue(pkSave);
                DeleteItem(pkSave);
            }
        }
        m_kAllocator.m_uiCount = 0;
    }

    bool GetAt(K key, V& val) const
    {
        unsigned int i = KeyToHashIndex(key);
        for (NiTMapItem* pkItem = m_ppkHashTable[i]; pkItem; pkItem = pkItem->m_pkNext)
        {
            if (IsKeysEqual(key, pkItem->m_key))
            {
                val = pkItem->m_val;
                return true;
            }
        }
        return false;
    }

    NiTMapItem* GetFirstPos() const
    {
        for (unsigned int i = 0; i < m_uiHashSize; i++)
        {
            if (m_ppkHashTable[i])
                return m_ppkHashTable[i];
        }
        return 0;
    }

    void GetNext(NiTMapItem*& pos, K& key, V& val) const
    {
        NiTMapItem* pkItem = pos;
        key = pkItem->m_key;
        val = pkItem->m_val;
        if (pkItem->m_pkNext)
        {
            pos = pkItem->m_pkNext;
            return;
        }
        unsigned int i = KeyToHashIndex(pkItem->m_key);
        for (i++; i < m_uiHashSize; i++)
        {
            pkItem = m_ppkHashTable[i];
            if (pkItem)
            {
                pos = pkItem;
                return;
            }
        }
        pos = 0;
    }

    unsigned int GetCount() const { return m_kAllocator.m_uiCount; }

    unsigned int m_uiHashSize;
    NiTMapItem** m_ppkHashTable;
    BSPointerAllocator m_kAllocator;
};

template <class T> class NiTPointerAllocator {};
typedef NiTPointerAllocator<unsigned __int64> NiTPointerAllocator_u64;

template <class K, class V>
class NiTPointerMap : public NiTMapBase<NiTPointerAllocator<unsigned __int64>, K, V>
{
public:
    typedef typename NiTMapBase<NiTPointerAllocator<unsigned __int64>, K, V>::NiTMapItem NiTMapItem;
    NiTPointerMap(unsigned int uiHashSize) : NiTMapBase<NiTPointerAllocator<unsigned __int64>, K, V>(uiHashSize) {}
    virtual ~NiTPointerMap() { this->RemoveAll(); }
    virtual unsigned int KeyToHashIndex(K key) const { return (unsigned int)((size_t)key % this->m_uiHashSize); }
    virtual bool IsKeysEqual(K key1, K key2) const { return key1 == key2; }
    virtual void SetValue(NiTMapItem* pkItem, K key, V val) { pkItem->m_key = key; pkItem->m_val = val; }
    virtual void ClearValue(NiTMapItem*) {}
    NiTMapItem* NewItem() { return (NiTMapItem*)this->m_kAllocator.Allocate(); }
    virtual void DeleteItem(NiTMapItem*) {}
};

template <class Base, class V>
class NiTStringTemplateMap : public Base
{
public:
    typedef typename Base::NiTMapItem NiTMapItem;
    NiTStringTemplateMap(unsigned int uiHashSize, bool bCopy) : Base(uiHashSize) { m_bCopy = bCopy; }
    virtual ~NiTStringTemplateMap()
    {
        if (m_bCopy)
        {
            for (unsigned int i = 0; i < this->m_uiHashSize; i++)
            {
                NiTMapItem* pkItem = this->m_ppkHashTable[i];
                while (pkItem)
                {
                    const char* pcKey = pkItem->m_key;
                    pkItem = pkItem->m_pkNext;
                    NiFree((void*)pcKey);
                }
            }
        }
    }
    virtual unsigned int KeyToHashIndex(const char* pcKey) const
    {
        unsigned int uiHash = 0;
        while (*pcKey)
            uiHash = (uiHash << 5) + uiHash + *pcKey++;
        return uiHash % this->m_uiHashSize;
    }
    virtual bool IsKeysEqual(const char* pcKey1, const char* pcKey2) const { return strcmp(pcKey1, pcKey2) == 0; }
    virtual void SetValue(NiTMapItem* pkItem, const char* pcKey, V val)
    {
        if (!m_bCopy)
            pkItem->m_key = pcKey;
        pkItem->m_val = val;
    }
    virtual void ClearValue(NiTMapItem*) {}

    void SetAt(const char* pcKey, V val)
    {
        unsigned int i = this->KeyToHashIndex(pcKey);
        for (NiTMapItem* pkItem = this->m_ppkHashTable[i]; pkItem; pkItem = pkItem->m_pkNext)
        {
            if (this->IsKeysEqual(pcKey, pkItem->m_key))
            {
                if (!m_bCopy)
                    pkItem->m_key = pcKey;
                pkItem->m_val = val;
                return;
            }
        }
        NiTMapItem* pkItem = this->NewItem();
        this->SetValue(pkItem, pcKey, val);
        pkItem->m_pkNext = this->m_ppkHashTable[i];
        this->m_ppkHashTable[i] = pkItem;
        this->m_kAllocator.m_uiCount++;
    }

    bool m_bCopy;
};

template <class V>
class NiTStringPointerMap : public NiTStringTemplateMap<NiTPointerMap<const char*, V>, V>
{
public:
    NiTStringPointerMap(unsigned int uiHashSize = 37, bool bCopy = true)
        : NiTStringTemplateMap<NiTPointerMap<const char*, V>, V>(uiHashSize, bCopy) {}
};

class NiRTTI
{
public:
    const char* m_pcName;
};

class NiObject
{
public:
    virtual ~NiObject();
    virtual void P01(); virtual void P02(); virtual void P03(); virtual void P04();
    virtual void P05(); virtual void P06(); virtual void P07(); virtual void P08();
    virtual void P09(); virtual void P10(); virtual void P11(); virtual void P12();
    virtual void P13(); virtual void P14(); virtual void P15(); virtual void P16();
    virtual void P17(); virtual void P18(); virtual void P19(); virtual void P20();
    virtual void P21(); virtual void P22(); virtual void P23(); virtual void P24();
    virtual void P25(); virtual void P26(); virtual void P27(); virtual void P28();
    virtual void P29(); virtual void P30(); virtual void P31(); virtual void P32();
    virtual void P33();
    virtual bool IsStreamedAsPointer() const;
    virtual const NiRTTI* GetRTTI() const;
};

class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual void P1(); virtual void P2(); virtual void P3(); virtual void P4(); virtual void P5();
    virtual size_t Write(const void* pvBuffer, size_t uiBytes);
    size_t m_uiAbsoluteCurrentPos;
};

template <class T>
static inline void NiStreamSaveBinary(NiBinaryStream& kStream, const T& v)
{
    kStream.m_uiAbsoluteCurrentPos += kStream.Write(&v, sizeof(T));
}

static inline void NiStreamSaveBinary(NiBinaryStream& kStream, const char* pcBuffer, size_t uiCount)
{
    kStream.m_uiAbsoluteCurrentPos += kStream.Write(pcBuffer, uiCount);
}

class NiStream
{
public:
    unsigned char m_pad0[0x318];
    void* m_kObjectsVT;
    NiObject** m_pObjects;
    unsigned int m_uiObjectsMax;
    unsigned int m_uiObjectsSize;
    unsigned char m_pad1[0x70];
    NiBinaryStream* m_pkOstr;
protected:
    void SaveRTTI();
};

void NiStream::SaveRTTI()
{
    NiTStringPointerMap<unsigned short> kRTTIMap(37, false);
    unsigned int i;
    const char* pcKey;
    unsigned short usVal;
    for (i = 0; i < m_uiObjectsSize; i++)
    {
        const char* pcRTTI = m_pObjects[i]->GetRTTI()->m_pcName;
        unsigned short usRTTI;
        if (!kRTTIMap.GetAt(pcRTTI, usRTTI))
            kRTTIMap.SetAt(pcRTTI, (unsigned short)kRTTIMap.GetCount());
    }

    unsigned short usRTTICount = (unsigned short)kRTTIMap.GetCount();
    const char** ppcRTTIs = (const char**)NiMalloc(sizeof(const char*) * usRTTICount);
    NiTStringPointerMap<unsigned short>::NiTMapItem* pos = kRTTIMap.GetFirstPos();
    while (pos)
    {
        kRTTIMap.GetNext(pos, pcKey, usVal);
        ppcRTTIs[usVal] = pcKey;
    }

    NiStreamSaveBinary(*m_pkOstr, usRTTICount);
    for (unsigned int j = 0; j < usRTTICount; j++)
    {
        const char* pcName = ppcRTTIs[j];
        unsigned int uiLen = pcName ? (unsigned int)strlen(pcName) : 0;
        NiStreamSaveBinary(*m_pkOstr, uiLen);
        if (uiLen)
            NiStreamSaveBinary(*m_pkOstr, pcName, uiLen);
    }
    NiFree(ppcRTTIs);

    for (i = 0; i < m_uiObjectsSize; i++)
    {
        NiObject* pkObject = m_pObjects[i];
        unsigned short usRTTI;
        kRTTIMap.GetAt(pkObject->GetRTTI()->m_pcName, usRTTI);
        if (pkObject->IsStreamedAsPointer())
            usRTTI |= 0x8000;
        NiStreamSaveBinary(*m_pkOstr, usRTTI);
    }
}
}   // namespace f4m_141bbbd20
