// src/f4staging/f4blk_1416e0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "MemoryManager.h"

// @f4 0x1416eb8a0
namespace f4m_1416eb8a0 {
// src: PC_PDB_2019 (BSFixedString: the pooled string entry, 8 bytes)
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const char* apString);
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }

    const char* pData;   // 0x00
};

// src: PC_PDB_2019 (BSCRC32 is a namespace)
namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019 (NiBinaryStream, 0x10: vtable, m_uiAbsoluteCurrentPos)
class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual unsigned __int64 DoRead(void* apBuffer, unsigned __int64 auiBytes);   // slot 5 (+0x28)

    // src: reasoned name (the read that advances the stream position)
    // Q14: the byte count is an unsigned int widened for DoRead (an unsigned __int64 count, or DoRead called directly,
    // puts the vtable in rax where the game uses r9 in the name read)
    void Read(void* apBuffer, unsigned int auiBytes) { m_uiAbsoluteCurrentPos += DoRead(apBuffer, auiBytes); }

    unsigned __int64 m_uiAbsoluteCurrentPos;   // 0x08
};

struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer<T,BSTSmartPointerIntrusiveRefCount>: pPtr)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer& operator=(T* apObject)
    {
        T* pOld = pPtr;
        if (apObject != pOld)
        {
            if (apObject)
                _InterlockedIncrement(&apObject->uiRefCount);
            pPtr = apObject;
            if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0)
                delete pOld;
        }
        return *this;
    }
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;   // 0x00
};

// src: PC_PDB_2019 (BSIntrusiveRefCounted: the reference count)
class BSIntrusiveRefCounted
{
public:
    long uiRefCount;   // 0x00
};

// src: PC_PDB_2019 (AnimationSpeedInformationTypes::RequestedSpeed)
namespace AnimationSpeedInformationTypes
{
    enum RequestedSpeed
    {
    };
}

// src: PC_PDB_2019 (BSTArray<T,Allocator>: the allocator, then the count)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

typedef BSTArray<BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed>, BSTArrayHeapAllocator> DirectionalSpeedArray;

// src: PC_PDB_2019 (AnimationSpeedContour, 0x58: BSIntrusiveRefCounted at 8, virtual)
class AnimationSpeedContour : public BSIntrusiveRefCounted
{
public:
    virtual ~AnimationSpeedContour();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void CreateDirectionalMinAndMaxArraysImpl(DirectionalSpeedArray& arDirectionMinA, DirectionalSpeedArray& arDirectionMaxA);   // slot 3 (+0x18)
    virtual void unresolved_vfunc_4();
    virtual void LoadBinaryImpl(NiBinaryStream& arStream, unsigned int auiStreamVersionC);   // slot 5 (+0x28)

    static bool LoadBinary(NiBinaryStream& arStream, unsigned int auiStreamVersionC,
        BSTSmartPointer<AnimationSpeedContour, BSTSmartPointerIntrusiveRefCount>& aspContourLoaded);

    DirectionalSpeedArray DirectionMinA;   // 0x10
    DirectionalSpeedArray DirectionMaxA;   // 0x28
    BSFixedString EventToReachNode;        // 0x40
    BSFixedString StateVariableToSet;      // 0x48
    int iStateToSet;                       // 0x50
    float fMoveStopDistanceSpeedFactor;    // 0x54
};

// src: PC_PDB_2019 (IBSTCreator<T>: the factory interface)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* CreateImpl() const;   // slot 1 (+0x8)
};

template <class Key, class Value>
struct BSTScatterTableEntry
{
    Key key;                       // 0x00
    Value value;                   // 0x08
    BSTScatterTableEntry* pNext;   // 0x10
};

// src: PC_PDB_2019 BSTFactoryManager<BSFixedString,IBSTCreator<AnimationSpeedContour>,32,BSTSingletonImplicit>
// (a static hash map of 32 entries from the name to its creator)
template <class Key, class Creator, unsigned int N>
class BSTFactoryManager
{
public:
    typedef BSTScatterTableEntry<Key, const Creator*> Entry;

    virtual ~BSTFactoryManager();   // src: reasoned (8 bytes before the hash map, which starts at +0x08)

    // The entry holding the key, or null (one exit, as the table's kernel lookup).
    const Entry* FindEntry(const Entry* apTable, unsigned int auiHashValue, const Key& aKey) const
    {
        const Entry* pFound = 0;
        if (apTable)
        {
            const Entry* pEntry = &apTable[auiHashValue & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->key == aKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    const Entry* Find(const Key& aKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(aKey.pData), 0);
        return FindEntry(pEntries, uiHash, aKey);
    }

    unsigned int uiPad08;        // 0x08
    unsigned int uiCapacity;     // 0x0c
    unsigned int uiFree;         // 0x10
    unsigned int uiGood;         // 0x14
    const Entry* pSentinel;      // 0x18
    Entry StaticEntries[N];      // 0x20
    Entry* pEntries;             // 0x320
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<AnimationSpeedContour>, 32> AnimationSpeedContourFactory;

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance (no bound name in the symbol map)
AnimationSpeedContourFactory& FUN_1416ee690();

// `anonymous namespace'::LoadStringHelper<BSFixedString> (its name is not bound in the symbol map, so it keeps the
// placeholder). Defined inline here: VS2012 inlines the first of its three calls, as the game does, and calls the
// kept copy for the other two.
inline void FUN_1416eced0(NiBinaryStream& arStream, BSFixedString& arString)
{
    unsigned char ucLength = 0;
    arStream.Read(&ucLength, 1);
    if (ucLength == 0)
    {
        arString = "";
    }
    else
    {
        MemoryManager::AutoScrapBuffer kBuffer(ucLength, 8);
        char* pName = static_cast<char*>(kBuffer.pPtr);
        arStream.Read(pName, ucLength);
        arString = pName;
    }
}

// src: PC_PDB_2019 0x1416eb8a0
bool AnimationSpeedContour::LoadBinary(NiBinaryStream& arStream, unsigned int auiStreamVersionC,
    BSTSmartPointer<AnimationSpeedContour, BSTSmartPointerIntrusiveRefCount>& aspContourLoaded)
{
    BSFixedString readClassName;

    FUN_1416eced0(arStream, readClassName);

    AnimationSpeedContour* pContour = 0;
    const AnimationSpeedContourFactory& rFactory = FUN_1416ee690();
    const AnimationSpeedContourFactory::Entry* pEntry = rFactory.Find(readClassName);
    if (pEntry)
    {
        const IBSTCreator<AnimationSpeedContour>* pCreator = pEntry->value;
        if (pCreator)
            pContour = pCreator->CreateImpl();
    }
    aspContourLoaded = pContour;

    if (aspContourLoaded)
    {
        aspContourLoaded->LoadBinaryImpl(arStream, auiStreamVersionC);
        if (auiStreamVersionC >= 4)
        {
            FUN_1416eced0(arStream, aspContourLoaded->EventToReachNode);
            FUN_1416eced0(arStream, aspContourLoaded->StateVariableToSet);
            arStream.Read(&aspContourLoaded->iStateToSet, 4);
        }
        if (auiStreamVersionC >= 5)
            arStream.Read(&aspContourLoaded->fMoveStopDistanceSpeedFactor, 4);
        aspContourLoaded->CreateDirectionalMinAndMaxArraysImpl(aspContourLoaded->DirectionMinA, aspContourLoaded->DirectionMaxA);
    }

    return aspContourLoaded;
}
}   // namespace f4m_1416eb8a0

// @f4 0x1416ebb00
namespace f4m_1416ebb00 {
// src: PC_PDB_2019 0x1416ebb00

namespace BSCRC32 {
void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 aulValue, unsigned int auiSeed);
}

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const char* apString);
    unsigned int QLength() const;

    const char* pData;
};

extern const char DAT_142c4bb83[];

class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual unsigned __int64 DoRead(void* apBuffer, unsigned __int64 auiBytes);

    unsigned __int64 Read(void* apBuffer, unsigned int auiBytes)
    {
        unsigned __int64 uiRead = DoRead(apBuffer, auiBytes);
        m_uiAbsoluteCurrentPos += uiRead;
        return uiRead;
    }

    unsigned __int64 m_uiAbsoluteCurrentPos;
};

class AnimationSpeedContour {
public:
    virtual void DeleteThis(unsigned int auiFlags);

    unsigned int uiRefCount;
};

template <class T>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        if (pPtr && _InterlockedDecrement(reinterpret_cast<long*>(&pPtr->uiRefCount)) == 0)
            pPtr->DeleteThis(1);
    }

    T* pPtr;
};

bool FUN_1416eb8a0(NiBinaryStream& arStream, unsigned int auiVersion, BSTSmartPointer<AnimationSpeedContour>& arspContour);

struct SpeedEntry {
    BSFixedString kKey;                              // 0x0
    BSTSmartPointer<AnimationSpeedContour> spValue;  // 0x8
    SpeedEntry* pNext;                               // 0x10
};

void FUN_1416ee680(BSFixedString& arKey, BSTSmartPointer<AnimationSpeedContour>& arValue);

class SpeedTableHeader {
public:
    unsigned __int64 uiPad;
};

class SpeedKernel {
public:
    struct NoOpPreviousValueFunctor {
    };

    bool FUN_1416ed230(SpeedEntry* apEntries, unsigned int auiHash, const BSFixedString& arKey, const BSTSmartPointer<AnimationSpeedContour>& arValue, NoOpPreviousValueFunctor& arFunctor);
    void FUN_1416ee810();

    __forceinline void Clear()
    {
        if (pEntries) {
            SpeedEntry* pEntry = pEntries;
            unsigned int uiCount = uiCapacity;
            while (uiCount) {
                --uiCount;
                if (pEntry->pNext) {
                    FUN_1416ee680(pEntry->kKey, pEntry->spValue);
                    AnimationSpeedContour* pValue = pEntry->spValue.pPtr;
                    pEntry->pNext = 0;
                    if (pValue && _InterlockedDecrement(reinterpret_cast<long*>(&pValue->uiRefCount)) == 0)
                        pValue->DeleteThis(1);
                    pEntry->kKey.~BSFixedString();
                }
                ++pEntry;
            }
        } else {
            uiCapacity = 0;
        }
        uiFree = uiCapacity;
        uiLastFree = uiCapacity;
    }

    __forceinline void Insert(const BSFixedString& arKey, const BSTSmartPointer<AnimationSpeedContour>& arValue)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(arKey.pData), 0);
        NoOpPreviousValueFunctor kFunctor;
        const unsigned int uiKeyHash = uiHash;
        while (!FUN_1416ed230(pEntries, uiKeyHash, arKey, arValue, kFunctor))
            FUN_1416ee810();
    }

    unsigned int uiPad0;        // 0x0
    unsigned int uiCapacity;    // 0x4
    unsigned int uiFree;        // 0x8
    unsigned int uiLastFree;    // 0xc
    void* pSentinel;            // 0x10
    void* pAllocator;           // 0x18
    SpeedEntry* pEntries;       // 0x20
};

class SpeedTable : public SpeedTableHeader, public SpeedKernel {
};

class AnimationSpeedInformation {
public:
    bool LoadBinary(NiBinaryStream& arStream);

    SpeedTable SpeedCountours;
};

static inline void LoadString(NiBinaryStream& arStream, BSFixedString& arString)
{
    unsigned char uiLength = 0;
    arStream.Read(&uiLength, 1);
    if (!uiLength) {
        arString = DAT_142c4bb83;
    } else {
        MemoryManager::AutoScrapBuffer kBuffer(uiLength, 8);
        char* pBuffer = static_cast<char*>(kBuffer.pPtr);
        arStream.Read(pBuffer, uiLength);
        arString = pBuffer;
    }
}

bool AnimationSpeedInformation::LoadBinary(NiBinaryStream& arStream)
{
    bool bResult = false;
    unsigned int uiloadVersion = 1;
    arStream.Read(&uiloadVersion, 4);
    SpeedCountours.Clear();
    unsigned int uinumElements = 0;
    arStream.Read(&uinumElements, 4);
    for (unsigned int i = 0; i < uinumElements; ++i) {
        BSFixedString contourStateName;
        LoadString(arStream, contourStateName);
        if (contourStateName.QLength()) {
            BSTSmartPointer<AnimationSpeedContour> spcontour;
            if (FUN_1416eb8a0(arStream, uiloadVersion, spcontour)) {
                SpeedCountours.Insert(contourStateName, spcontour);
                bResult = true;
            }
        }
    }
    return bResult;
}
}   // namespace f4m_1416ebb00
