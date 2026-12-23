// src/f4staging/f4blk_1410a0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSScrapArray.h"

// @f4 0x1410a82a0
namespace f4m_1410a82a0 {
class TESObjectREFR;
struct BGSExplosion {
  char formState[0x120];
  float damage;
  float innerRadius;
  float outerRadius;
};
class CombatThreatData {
public:
  unsigned id;
  TESObjectREFR *threatRef;
  float damage, radius, startTime, duration, length, angle, height, gravity;
  unsigned flags;
};
extern float FUN_140660b60(float afExplosionInnerRadius,
                           float afExplosionOuterRadius,
                           float afBaseExplosionDamage, float afActualDamage);
extern unsigned FUN_14108a550(const char *apClassName);
extern unsigned DAT_145ad87a0, DAT_145ad87a4;
extern float DAT_1437234e0, DAT_1437234f8, DAT_142c48d60;
class CombatThreatMap {
public:
  void AddThreat(TESObjectREFR *apRef, BGSExplosion *apExplosion, float afTime);
  void AddThreat(const CombatThreatData &arThreatData);
};
extern void FUN_1410a95a0(CombatThreatMap *, const CombatThreatData &);

// src: PC_PDB_2019 0x1410a82a0
void CombatThreatMap::AddThreat(TESObjectREFR *apRef, BGSExplosion *apExplosion,
                                float afTime) {
  if (apExplosion->damage > DAT_1437234e0) {
    float radius = FUN_140660b60(apExplosion->innerRadius,
                                 apExplosion->outerRadius, apExplosion->damage,
                                 DAT_1437234e0);
    if (radius > DAT_1437234f8 && radius >= 0.0f) {
      float damage = apExplosion->damage;
      if (!(DAT_145ad87a4 & 1)) {
        DAT_145ad87a4 |= 1;
        DAT_145ad87a0 = FUN_14108a550("CombatThreatExplosion");
      }
      CombatThreatData threatData = {DAT_145ad87a0, apRef, damage, radius,
                                     0.0f, afTime, 0.0f, 0.0f,
                                     0.0f, DAT_142c48d60, 0};
      FUN_1410a95a0(this, threatData);
    }
  }
}
}   // namespace f4m_1410a82a0

// @f4 0x1410a83e0
namespace f4m_1410a83e0 {
class TESObjectREFR;

// src: PDB 1.10.155
class CombatThreatData
{
public:
    unsigned int uiThreatType;
    TESObjectREFR* pThreat;
    float fDamage;
    float fRadius;
    float fStartTime;
    float fEndTime;
    float fLength;
    float fHeight;
    float fAngle;
    float fGravity;
    unsigned int uiFlags;
};

// src: PDB 1.10.155
class CombatObjectBase
{
public:
    static unsigned int GenerateClassType(const char* apName);
};

// src: PDB 1.10.155
class CombatThreatMap
{
public:
    void AddThreat(TESObjectREFR* apRef, float afRadius, float afDamage, float afTime);

protected:
    void AddThreat(const CombatThreatData& arData);
};

extern float DAT_143723390;
extern unsigned int DAT_145ad87a0;
extern unsigned int DAT_145ad87a4;
extern const char DAT_142d65570[];
extern const float DAT_142c48d60;

// src: PC_PDB_2019 0x1410a83e0
void CombatThreatMap::AddThreat(TESObjectREFR* apRef, float afRadius, float afDamage, float afTime)
{
    float fBufferRadius = DAT_143723390;
    unsigned int uiThreatClassType;
    CombatThreatData threatData;

    if ((DAT_145ad87a4 & 1) == 0)
    {
        DAT_145ad87a4 |= 1;
        uiThreatClassType = CombatObjectBase::GenerateClassType(DAT_142d65570);
        DAT_145ad87a0 = uiThreatClassType;
    }
    else
    {
        uiThreatClassType = DAT_145ad87a0;
    }

    threatData.uiThreatType = uiThreatClassType;
    threatData.pThreat = apRef;
    threatData.fDamage = afDamage;
    threatData.fRadius = fBufferRadius + afRadius;
    threatData.fStartTime = 0.0f;
    threatData.fEndTime = afTime;
    threatData.fLength = 0.0f;
    threatData.fHeight = 0.0f;
    threatData.fAngle = 0.0f;
    threatData.fGravity = DAT_142c48d60;
    threatData.uiFlags = 0;

    AddThreat(threatData);
}
}   // namespace f4m_1410a83e0

// @f4 0x1410a84d0
namespace f4m_1410a84d0 {
// src: PC_PDB_2019 0x1410a84d0

extern float DAT_142c48d60;
extern float DAT_143723570;
extern uint32_t DAT_145ad87bc;
extern uint32_t DAT_145ad87b8;
extern const char DAT_142d656e0[];

struct ThreatInfo_1410a84d0
{
    uint32_t type;      
    void* actor;        
    float value10;      
    float value14;      
    float value18;      
    float value1c;      
    float value20;      
    float value24;      
    float value28;      
    float value2c;      
    float value30;      
};

struct VirtualObject_1410a84d0
{
    virtual void v00(), v01(), v02(), v03(), v04(), v05(), v06(), v07(), v08(), v09();
    virtual void v0a(), v0b(), v0c(), v0d(), v0e(), v0f(), v10(), v11(), v12(), v13();
    virtual void v14(), v15(), v16(), v17(), v18(), v19(), v1a(), v1b(), v1c(), v1d();
    virtual void v1e(), v1f(), v20(), v21(), v22(), v23(), v24(), v25(), v26(), v27();
    virtual void v28(), v29(), v2a(), v2b(), v2c(), v2d(), v2e(), v2f(), v30(), v31();
    virtual void v32(), v33(), v34(), v35(), v36(), v37(), v38(), v39(), v3a(), v3b();
    virtual void v3c(), v3d(), v3e(), v3f(), v40(), v41(), v42(), v43(), v44(), v45();
    virtual void v46(), v47(), v48(), v49(), v4a(), v4b(), v4c(), v4d(), v4e(), v4f();
    virtual void v50(), v51(), v52(), v53(), v54(), v55(), v56();
    virtual void* getTarget();
};

struct Controller_1410a84d0
{
    VirtualObject_1410a84d0* unk00; 
    void* unk08;                    
};

struct ContextData_1410a84d0
{
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t unk10; 
    float unk18;    
    uint32_t unk1c; 
    uint64_t unk20; 
    uint64_t unk28; 
    float unk30;    
};

struct Context_1410a84d0
{
    ContextData_1410a84d0* unk00; 
};

float FUN_14065f010(void* actor, void* target, float arg2, float arg3);
float FUN_140dfcc00(void* actor, Controller_1410a84d0* controller);
float FUN_140d86660(void* actor);
float FUN_140d866a0(void* actor);
uint32_t FUN_14108a550(const char* name);
void FUN_1410a95a0(void* manager, const ThreatInfo_1410a84d0* info);

void FUN_1410a84d0(void* manager, void* actor, Controller_1410a84d0* controller,
                   Context_1410a84d0* context)
{
    float radius = context->unk00->unk18;

    void* target = controller->unk08;
    if (!target)
    {
        if (controller->unk00)
            target = controller->unk00->getTarget();
        else
            target = 0;
    }

    float value10 = FUN_14065f010(actor, target, DAT_142c48d60, radius);
    float value20 = FUN_140dfcc00(actor, controller) + FUN_140d86660(actor);
    float half = DAT_143723570;
    float value28 = context->unk00->unk30;

    uint32_t flags = DAT_145ad87bc;
    uint32_t typeId;
    if ((flags & 1) == 0)
    {
        DAT_145ad87bc = flags | 1;
        typeId = FUN_14108a550(DAT_142d656e0);
        DAT_145ad87b8 = typeId;
    }
    else
    {
        typeId = DAT_145ad87b8;
    }

    float value24 = FUN_140d866a0(actor);

    ThreatInfo_1410a84d0 info;
    float zero = 0.0f;
    info.value10 = value10;
    info.value18 = half;
    info.value1c = half;
    info.value20 = value20;
    info.value28 = value28;
    info.type = typeId;
    info.actor = actor;
    reinterpret_cast<uint64_t&>(info.value2c) = 0x3f800000;
    info.value14 = zero;
    info.value24 = value24;

    FUN_1410a95a0(manager, &info);
}
}   // namespace f4m_1410a84d0

// @f4 0x1410a8630
namespace f4m_1410a8630 {
// Game/AI/Combat/CombatThreatMap.cpp

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed) throw();
}


template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const throw()
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};


template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::entry_type entry_type;

protected:
    bool QContainsKeyImpl(const key_type& kKey) const;

    entry_type* FindImpl(const key_type& kKey) const throw();
    template <class V>
    bool GetValueImpl(const key_type& kKey, V& rValue) const throw();

public:
    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const throw() { return GetValueImpl(kKey, rValue); }

protected:

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}


template <class Traits>
inline typename BSTScatterTableBase<Traits>::entry_type* BSTScatterTableBase<Traits>::FindImpl(const key_type& kKey) const throw()
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound;
}


template <class Traits>
template <class V>
inline bool BSTScatterTableBase<Traits>::GetValueImpl(const key_type& kKey, V& rValue) const throw()
{
    entry_type* pEntry = FindImpl(kKey);
    if (pEntry)
    {
        rValue = pEntry->kValue;
        return true;
    }
    return false;
}


template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(const NiPointer& ptr)
    {
        if (m_pObject != ptr.m_pObject)
        {
            if (m_pObject)
                m_pObject->DecRefCount();
            m_pObject = ptr.m_pObject;
            if (m_pObject)
                m_pObject->IncRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class CombatObjectBase : public NiRefObject
{
};
struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage, public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                     BSTScatterTableDefaultHashPolicy<Key>,
                                                                     BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                     8> >
{
};

class CombatThreat : public CombatObjectBase
{
};

// src: PC_PDB_2019 CombatThreatMap (layout of the fields this function reads)
class CombatThreatMap
{
public:
    CombatThreat* GetThreat(unsigned int aiThreatID);

    void* pSingletonPad;                                                   // +0x00 (BSTSingletonSDM base)
    BSTHashMap<unsigned int, NiPointer<CombatThreat>, BSTDefaultScatterTable> ThreatMap;   // +0x08
};

// src: PC_PDB_2019 0x1410a8630
CombatThreat* CombatThreatMap::GetThreat(unsigned int aiThreatID)
{
    NiPointer<CombatThreat> spThreat;
    ThreatMap.GetValue(aiThreatID, spThreat);
    return spThreat;
}
}   // namespace f4m_1410a8630

// @f4 0x1410a8980
namespace f4m_1410a8980 {
// NiPoint3 zero vector (symbol not bound in the map).
extern const NiPoint3 DAT_145c08da0;

template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& ahRhs) : uiHandle(ahRhs.uiHandle) {}

    uint32_t uiHandle;   // name is a guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

class TESObjectREFR
{
public:
    float GetHealth() const;
};

class Actor : public TESObjectREFR
{
public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetActorHandle();
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();   // name is a guess

    long DecRefCount()
    {
        long lRefCount = _InterlockedDecrement(&uiRefCount);
        if (lRefCount == 0)
            DeleteSelf();
        return lRefCount;
    }

    long uiRefCount;
};

class CombatObject : public NiRefObject
{
};

class CombatThreat : public CombatObject
{
};

template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;
};

class ScrapHeap;
class BSScrapArrayAllocator
{
public:
    ScrapHeap* pScrapHeap;   // name is a guess
    void* pData;             // name is a guess
    uint32_t uiCapacity;     // name is a guess
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Clear()
    {
        if (this->pData) {
            DestructItems(0, size);
            size = 0;
        }
    }

private:
    void DestructItems(uint32_t auiIndex, uint32_t auiCount)
    {
        T* pEntry = static_cast<T*>(this->pData) + auiIndex;
        for (uint32_t i = 0; i < auiCount; ++i) {
            pEntry->~T();
            ++pEntry;
        }
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// Shape type id of CombatMathUtilities::Capsule (meaning is a guess; symbol not bound in the map).
extern uint8_t DAT_145a5cfb8;

namespace CombatMathUtilities
{
    class Shape
    {
    public:
        uint16_t uiUnknown00;   // meaning unknown
        uint8_t uiShapeType;    // name is a guess
        uint8_t uiUnknown03;    // meaning unknown
    };

    template <class T>
    class ShapeT : public Shape
    {
    public:
        ShapeT()
        {
            uiUnknown00 = 0;
            uiShapeType = DAT_145a5cfb8;
            uiUnknown03 = 0;
        }
    };

    class LineSegment
    {
    public:
        LineSegment() : Start(DAT_145c08da0), Vector(DAT_145c08da0), fSquaredLength(0.0f) {}

        NiPoint3 Start;
        NiPoint3 Vector;
        float fSquaredLength;
    };

    class Capsule : public ShapeT<Capsule>
    {
    public:
        Capsule() : fRadius(0.0f) {}

        LineSegment Segment;
        float fRadius;
    };

    void CreateCapsule(Actor* apActor, const NiPoint3& arLocation, Capsule& arCapsule, float afRadius);
}

class CombatThreatMap
{
public:
    float FindThreats(Actor* apActor, const NiPoint3& arLocation, float afStartTime, float afEndTime,
                      BSScrapArray<NiPointer<CombatThreat> >& arThreatArray, const CombatThreat* apIgnoreThreat) const;
    float FindThreats(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor,
                      const CombatMathUtilities::Shape& arShape, float afHealth, float afStartTime, float afEndTime,
                      BSScrapArray<NiPointer<CombatThreat> >& arThreatArray, const CombatThreat* apIgnoreThreat) const;

    // ThreatMap (BSTHashMap<unsigned int, NiPointer<CombatThreat>, BSTDefaultScatterTable>) starts at +8; only
    // its two count fields are needed here.
    uint64_t uiUnknown00;        // singleton base; meaning unknown
    uint64_t uiUnknown08;        // ThreatMap, meaning unknown
    uint32_t uiUnknown10;        // ThreatMap, meaning unknown
    uint32_t uiThreatMapSize;    // ThreatMap uiSize (slot count)
    uint32_t uiThreatMapFree;    // ThreatMap uiFree (free slot count)
};

// src: PC_PDB_2019 0x1410a8980
float CombatThreatMap::FindThreats(Actor* apActor, const NiPoint3& arLocation, float afStartTime, float afEndTime,
                                   BSScrapArray<NiPointer<CombatThreat> >& arThreatArray,
                                   const CombatThreat* apIgnoreThreat) const
{
    arThreatArray.Clear();
    float fResult = 0.0f;
    if (uiThreatMapSize - uiThreatMapFree != 0) {
        CombatMathUtilities::Capsule actorCapsule;
        CombatMathUtilities::CreateCapsule(apActor, arLocation, actorCapsule, 0.0f);
        fResult = FindThreats(apActor->GetActorHandle(), actorCapsule, apActor->GetHealth(), afStartTime, afEndTime,
                              arThreatArray, apIgnoreThreat);
    }
    return fResult;
}
}   // namespace f4m_1410a8980

// @f4 0x1410a8b00
namespace f4m_1410a8b00 {
class CombatThreat : public NiRefObject
{
};

template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (m_pObject)
        {
            m_pObject->DecRefCount();
        }
    }

    T* m_pObject;
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
};

template <int Bits, int Gen>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& aOther) : m_handle(aOther.m_handle) {}

    Handle m_handle;
};

class TESObjectREFR
{
public:
    float GetHealth() const;
};

class Actor : public TESObjectREFR
{
public:
    BSPointerHandle<Actor> GetActorHandle();
};

namespace CombatMathUtilities
{
    class Shape
    {
    public:
        uint16_t usID;
        uint8_t ucType;
        int8_t Flags;
    };
}

class CombatThreatHashMap
{
public:
    uint64_t tableAllocator;
    uint32_t sentinelPadding;
    uint32_t uiSize;
    uint32_t uiFreeCount;

    uint32_t size() const
    {
        return uiSize - uiFreeCount;
    }
};

class CombatThreatMap
{
public:
    float FindThreats(
        Actor* apActor,
        const CombatMathUtilities::Shape& arShape,
        float afStartTime,
        float afEndTime,
        BSScrapArray<NiPointer<CombatThreat> >& arThreatArray,
        const CombatThreat* apIgnoreThreat) const;

    float FindThreats(
        BSPointerHandle<Actor> ahActor,
        const CombatMathUtilities::Shape& arShape,
        float afHealth,
        float afStartTime,
        float afEndTime,
        BSScrapArray<NiPointer<CombatThreat> >& arThreatArray,
        const CombatThreat* apIgnoreThreat) const;

    uint64_t singletonBase;
    CombatThreatHashMap ThreatMap;
};

// src: PC_PDB_2019 0x1410a8b00
float CombatThreatMap::FindThreats(
    Actor* apActor,
    const CombatMathUtilities::Shape& arShape,
    float afStartTime,
    float afEndTime,
    BSScrapArray<NiPointer<CombatThreat> >& arThreatArray,
    const CombatThreat* apIgnoreThreat) const
{
    NiPointer<CombatThreat>* pItems = static_cast<NiPointer<CombatThreat>*>(arThreatArray.data);
    if (pItems)
    {
        uint32_t uiCount = arThreatArray.size;
        for (uint32_t i = 0; i < uiCount; ++i)
        {
            pItems[i].~NiPointer<CombatThreat>();
        }
        arThreatArray.size = 0;
    }
    if (ThreatMap.size() != 0)
    {
        return FindThreats(
            apActor->GetActorHandle(),
            arShape,
            apActor->GetHealth(),
            afStartTime,
            afEndTime,
            arThreatArray,
            apIgnoreThreat);
    }
    return 0.0f;
}
}   // namespace f4m_1410a8b00

// @f4 0x1410a8c00
namespace f4m_1410a8c00 {
class Actor;

template <uint32_t IDBits, uint32_t AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : uiHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : uiHandle(other.uiHandle) {}

    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
};

namespace CombatMathUtilities {
    class Shape {
    public:
        uint16_t usID;
        uint8_t ucType;
        char Flags;
    };
}

class CombatThreat {
public:
    virtual ~CombatThreat();
    virtual void DeleteThis();

    volatile long uiRefCount;
    uint32_t uiPad0C;
    uint32_t iThreatID;
    uint32_t hThreatRef;
    float fThreatLocationX;
    float fThreatLocationY;
    float fThreatLocationZ;
    float fThreatAngleX;
    float fThreatAngleY;
    float fThreatAngleZ;
    float fRadius;
    float fDamage;
};

template <class T>
class NiPointer {
public:
    ~NiPointer() {
        T* pObj = m_pObject;
        if (pObj && _InterlockedDecrement(&pObj->uiRefCount) == 0) {
            pObj->DeleteThis();
        }
    }

    T* m_pObject;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void Clear() {
        if (this->data) {
            T* pItems = static_cast<T*>(this->data);
            uint32_t uiCount = this->size;
            for (uint32_t i = 0; i < uiCount; ++i) {
                pItems[i].~T();
            }
            this->size = 0;
        }
    }

    T* GetData() { return static_cast<T*>(this->data); }
    uint32_t GetSize() const { return this->size; }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    uint32_t uiWriterThread;
    uint32_t uiLockWord;
};

struct ReadLockGuard {
    BSReadWriteLock* pLock;

    void Enter(BSReadWriteLock& arLock) {
        pLock = &arLock;
        pLock->LockForRead();
    }

    void Leave() {
        if (pLock) {
            pLock->UnlockRead();
        }
    }
};

struct ThreatMapEntry {
    uint32_t key;
    uint32_t pad04;
    NiPointer<CombatThreat> value;
    ThreatMapEntry* pNext;
};

struct ThreatMapIterator {
    ThreatMapEntry* pCur;
    ThreatMapEntry* pEnd;

    ThreatMapIterator() : pCur(0), pEnd(0) {}

    void Start(ThreatMapEntry* pFirst, ThreatMapEntry* pLast) {
        pCur = pFirst;
        pEnd = pLast;
        bool bSearching = true;
        while (bSearching && pCur < pEnd) {
            if (pCur->pNext != 0) {
                bSearching = false;
            } else {
                ++pCur;
            }
        }
    }

    void operator++() {
        do {
            ++pCur;
        } while (pCur < pEnd && pCur->pNext == 0);
    }
};

struct ThreatMapTable {
    uint64_t pad00;
    uint32_t pad08;
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiFreeOffset;
    uint64_t pSentinel;
    uint64_t pad20;
    ThreatMapEntry* pEntries;

    bool HasEntries() const { return (uiSize - uiFreeCount) != 0; }
};

struct FindThreatsLambda {
    const CombatThreat* const* ppIgnoreThreat;
    const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >* phActor;
    const float* pfStartTime;
    const float* pfEndTime;
    const CombatMathUtilities::Shape* pShape;
    BSScrapArray<NiPointer<CombatThreat> >* pThreatArray;
};

int32_t FUN_1410a9b90(FindThreatsLambda* pLambda, uint32_t uiKey, const NiPointer<CombatThreat>* pValue);

class CombatThreatMap {
public:
    float FindThreats(
        BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor,
        const CombatMathUtilities::Shape& arShape,
        float afHealth,
        float afStartTime,
        float afEndTime,
        BSScrapArray<NiPointer<CombatThreat> >& arThreatArray,
        const CombatThreat* apIgnoreThreat) const;

    uint64_t pad00;
    ThreatMapTable ThreatMap;
    mutable BSReadWriteLock Lock;
    float fLastThreatAddedTimeStamp;
};

// src: PC_PDB_2019 0x1410a8c00
float CombatThreatMap::FindThreats(
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor,
    const CombatMathUtilities::Shape& arShape,
    float afHealth,
    float afStartTime,
    float afEndTime,
    BSScrapArray<NiPointer<CombatThreat> >& arThreatArray,
    const CombatThreat* apIgnoreThreat) const
{
    arThreatArray.Clear();

    float fTotalDamage = 0.0f;
    if (ThreatMap.HasEntries()) {
        FindThreatsLambda kFunctor;
        kFunctor.ppIgnoreThreat = &apIgnoreThreat;
        kFunctor.phActor = &ahActor;
        kFunctor.pfStartTime = &afStartTime;
        kFunctor.pfEndTime = &afEndTime;
        kFunctor.pShape = &arShape;
        kFunctor.pThreatArray = &arThreatArray;

        ReadLockGuard kLock;
        kLock.Enter(Lock);

        ThreatMapIterator it;
        ThreatMapEntry* pEntries = ThreatMap.pEntries;
        if (pEntries) {
            it.Start(pEntries, pEntries + ThreatMap.uiSize);
        }
        ThreatMapEntry* pEnd = 0;
        if (pEntries) {
            pEnd = pEntries + ThreatMap.uiSize;
        }
        int32_t eResult = 1;
        for (; it.pCur != pEnd && eResult == 1; ++it) {
            eResult = FUN_1410a9b90(&kFunctor, it.pCur->key, &it.pCur->value);
        }

        kLock.Leave();

        uint32_t uiCount = arThreatArray.GetSize();
        if (uiCount) {
            NiPointer<CombatThreat>* pCur = arThreatArray.GetData();
            uint64_t uiRemaining = uiCount;
            do {
                fTotalDamage += pCur->m_pObject->fDamage;
                ++pCur;
            } while (--uiRemaining);
        }
        fTotalDamage /= afHealth;
    }

    return fTotalDamage;
}
}   // namespace f4m_1410a8c00

// @f4 0x1410a8db0
namespace f4m_1410a8db0 {
// A reference-counted engine object: a vtable, then the count at +0x08.
// src: reasoned name
struct NiRefObject
{
    virtual void Unknown0();  // +0x00
    virtual void Destroy();   // +0x08
    volatile long refCount;   // +0x08
};

struct NiPointer;

// The storage part of a scrap array.  src: reasoned name
struct BSTArrayAllocator
{
    void* m_pAllocator;     // +0x00
    NiPointer* m_pData;     // +0x08
    uint32_t m_uiCapacity;  // +0x10
    uint32_t m_uiUnused14;  // +0x14
};

// A reference-counted pointer whose destructor releases the pointee.
// src: reasoned name
struct NiPointer
{
    NiRefObject* m_pObject;  // +0x00

    ~NiPointer()
    {
        NiRefObject* pObject = m_pObject;
        if (pObject)
        {
            if (_InterlockedDecrement(&pObject->refCount) == 0)
                pObject->Destroy();
        }
    }
};

// An array of reference-counted pointers.  src: reasoned name
struct BSTArray
{
    BSTArrayAllocator m_allocator;  // +0x00
    BSTArrayBase m_base;            // +0x18
};

extern "C" void FUN_141b10d00(BSTArrayBase* apBase);
extern "C" void FUN_141b10fc0(BSTArrayBase* apBase);
extern "C" void FUN_141b114b0(BSTArray* apArray);
extern "C" float FUN_1410a8980(void* a1, void* a2, void* a3, float a4, float a5, BSTArray* apList, void* a6);

// Default-constructs the array.  src: reasoned name
inline void ArrayInit(BSTArray* apArray)
{
    apArray->m_allocator.m_pAllocator = 0;
    apArray->m_allocator.m_pData = 0;
    apArray->m_allocator.m_uiCapacity = 0;
    FUN_141b10d00(&apArray->m_base);
}

// Releases the array: the elements, the storage and the base.  src: reasoned name
inline void ArrayFini(BSTArray* apArray)
{
    if (apArray->m_allocator.m_pData)
    {
        if (apArray->m_base.size)
        {
            size_t count = apArray->m_base.size;
            NiPointer* pItem = apArray->m_allocator.m_pData;
            do
            {
                pItem->~NiPointer();
                ++pItem;
            } while (--count);
        }
        FUN_141b114b0(apArray);
        apArray->m_base.size = 0;
    }
    FUN_141b10fc0(&apArray->m_base);
}

// A local working record holding the temporary array.  src: reasoned name
struct LocalRecord
{
    void* m_pUnknown;  // +0x00
    BSTArray m_list;   // +0x08
};

// Builds a temporary list, queries the scene, and releases the list.
// src: reasoned name
float FUN_1410a8db0(void* a1, void* a2, void* a3, float a4, float a5, void* a6)
{
    LocalRecord record;
    ArrayInit(&record.m_list);
    float result = FUN_1410a8980(a1, a2, a3, a4, a5, &record.m_list, a6);
    ArrayFini(&record.m_list);
    return result;
}
}   // namespace f4m_1410a8db0

// @f4 0x1410a8ea0
namespace f4m_1410a8ea0 {
struct Actor;
struct Shape;
struct CombatThreat;

extern "C" void FUN_141b114b0(void* self);

extern "C" void FUN_141b10d00(void* obj);
extern "C" void FUN_141b10fc0(void* obj);

struct ScrapAllocator
{
    void* p0;
    CombatThreat** data;
    unsigned int p2;
};

struct ScrapArray : ScrapAllocator
{
    BSTArrayBase base;
    char padTail[8];
};

struct Wrapper
{
    char pad00[8];
    ScrapArray threats;
};

struct CombatThreatMap
{
    float FUN_1410a8b00(Actor* actor, const Shape& shape, float a3, float a4, ScrapArray& out, const CombatThreat* threat) const;
};

struct CombatThreat
{
    virtual void FUN_v0();
    virtual void FUN_v1();
    long refCount;
};

// src: PC_PDB_2019 0x1410a8ea0
float FUN_1410a8ea0(CombatThreatMap* self, Actor* actor, const Shape& shape, float a3, float a4, const CombatThreat* threat)
{
    Wrapper w;
    ScrapArray* threats = &w.threats;
    threats->p0 = nullptr;
    threats->data = nullptr;
    threats->p2 = 0;
    FUN_141b10d00(&threats->base);

    float score = self->FUN_1410a8b00(actor, shape, a3, a4, *threats, threat);

    CombatThreat** p = threats->data;
    if (p) {
        unsigned int cnt = threats->base.size;
        if (cnt) {
            unsigned __int64 n = cnt;
            do {
                CombatThreat* t = *p;
                if (t) {
                    if (_InterlockedDecrement(&t->refCount) == 0)
                        t->FUN_v1();
                }
                p = p + 1;
            } while (--n);
        }
        FUN_141b114b0(threats);
        threats->base.size = 0;
    }
    FUN_141b10fc0(&threats->base);
    return score;
}
}   // namespace f4m_1410a8ea0

// @f4 0x1410a8f90
namespace f4m_1410a8f90 {
// src: PC_PDB_2019 0x1410a8f90

extern uint8_t DAT_145a5cfb4;

template <uint32_t A, uint32_t B>
class BSUntypedPointerHandle {
public:
    uint32_t uiHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {
public:
    BSPointerHandle(const BSPointerHandle& other) { uiHandle = other.uiHandle; }
};

class Actor;

class CombatThreat {
public:
    virtual void unk00();
    virtual void DeleteThis() throw();
    long m_uiRefCount;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
    ~NiPointer() {
        T* pObj = m_pObject;
        if (pObj) {
            long c = _InterlockedDecrement(&pObj->m_uiRefCount);
            if (c == 0)
                pObj->DeleteThis();
        }
    }
};

void FUN_141b10d00(BSTArrayBase* array) throw();
void FUN_141b10fc0(BSTArrayBase* array) throw();
void FUN_141b114b0(void* allocator) throw();

struct BSScrapArrayAllocator_1410a8f90 {
    void* pScrapHeap;
    NiPointer<CombatThreat>* pData;
    uint32_t uiCapacity;
};

struct BSScrapArray_1410a8f90 : BSScrapArrayAllocator_1410a8f90, BSTArrayBase {
    BSScrapArray_1410a8f90() {
        pScrapHeap = 0;
        pData = 0;
        uiCapacity = 0;
        FUN_141b10d00(static_cast<BSTArrayBase*>(this));
    }
    ~BSScrapArray_1410a8f90() {
        NiPointer<CombatThreat>* p = pData;
        if (p) {
            uint32_t n = size;
            if (n) {
                uint64_t count = n;
                do {
                    p->~NiPointer<CombatThreat>();
                    ++p;
                } while (--count);
            }
            FUN_141b114b0(static_cast<BSScrapArrayAllocator_1410a8f90*>(this));
            size = 0;
        }
        FUN_141b10fc0(static_cast<BSTArrayBase*>(this));
    }
};

struct Shape_1410a8f90 {
    uint16_t unk00;
    uint8_t flag;
    uint8_t unk03;
    NiPoint3 location;
    float radius;
};

class CombatThreatMap {
public:
    float CalculateThreatScore(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor,
                               const NiPoint3& arLocation, float afRadius, float afHealth,
                               float afStartTime, float afEndTime) const;
};

float FUN_1410a8c00(const CombatThreatMap* self,
                    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor,
                    const Shape_1410a8f90& shape,
                    float afHealth, float afStartTime, float afEndTime,
                    BSScrapArray_1410a8f90& threatArray,
                    const CombatThreat* zero) throw();

float CombatThreatMap::CalculateThreatScore(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor,
                                            const NiPoint3& arLocation, float afRadius, float afHealth,
                                            float afStartTime, float afEndTime) const
{
    BSScrapArray_1410a8f90 threatArray;

    Shape_1410a8f90 shape;
    shape.flag = DAT_145a5cfb4;
    shape.location.x = arLocation.x;
    shape.location.y = arLocation.y;
    shape.location.z = arLocation.z;
    shape.radius = afRadius;
    shape.unk00 = 0;
    shape.unk03 = 0;

    return FUN_1410a8c00(this, ahActor, shape, afHealth, afStartTime, afEndTime, threatArray, 0);
}
}   // namespace f4m_1410a8f90
