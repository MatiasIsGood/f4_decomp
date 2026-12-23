// src/f4staging/f4blk_1410e0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x1410e2810
namespace f4m_1410e2810 {
void FUN_140e8f060(uint64_t, uint64_t);
void FUN_140f3fe10(uint64_t, uint64_t);
void FUN_140f3fe30(uint64_t);
void FUN_14108bbf0(uint64_t, uint64_t);

void FUN_1410e2810(uint64_t *arg1,uint64_t arg2)
{
  FUN_14108bbf0((uint64_t)(arg2), (uint64_t)(*arg1));
  {
    int64_t value1 [2];
    FUN_140f3fe10((uint64_t)(value1), (uint64_t)(arg2));
    (*(void (**)(uint64_t,uint64_t))(value1[0] + 0x60))((uint64_t)(value1), (uint64_t)(arg1 + 1));
    FUN_140f3fe30((uint64_t)(value1));
  }
  FUN_14108bbf0((uint64_t)(arg2), (uint64_t)(arg1[2]));
  FUN_140e8f060((uint64_t)(arg1 + 3), (uint64_t)(arg2));
  FUN_140e8f060((uint64_t)(arg1 + 4), (uint64_t)(arg2));
  return;
}
}   // namespace f4m_1410e2810

// @f4 0x1410e2890
namespace f4m_1410e2890 {
class AITimer;
class BGSLoadFormBuffer;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class CombatBehaviorAvoidThreatBase;
class CombatObjectSaveLoadManager;

// The engine's reference-counted base: a private stand-in.
// src: PDB 1.10.155 (class name, member names)
// A private stand-in; its name is the shared map's.
// src: PDB 1.10.155 (class size)
class AITimer
{
public:
    // src: PC_PDB_2019 0x140e8f110
    void LoadGame(BGSLoadGameBuffer*);

    uint8_t unknown000[0x8];
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    uint32_t IncRefCount() { return _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    uint32_t DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (newRefCount == 0)
        {
            DeleteThis();
        }
        return newRefCount;
    }

    uint32_t m_uiRefCount;
};

// The engine's counted pointer: a private stand-in. It releases its object through its own Release member.
// src: PDB 1.10.155 (class name, member names, Acquire, Release and their parameter name)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(NULL) {}
    NiPointer(const NiPointer& other) : m_pObject(other.m_pObject)
    {
        if (m_pObject)
        {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer() { Release(m_pObject); }

    T* Acquire(T* apObject)
    {
        if (apObject)
        {
            apObject->IncRefCount();
        }
        return apObject;
    }
    void Release(T* apObject)
    {
        if (apObject)
        {
            apObject->DecRefCount();
        }
    }

    NiPointer& operator=(const NiPointer& rhs)
    {
        if (m_pObject != rhs.m_pObject)
        {
            T* pOld = m_pObject;
            m_pObject = Acquire(rhs.m_pObject);
            Release(pOld);
        }
        return *this;
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOld);
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class CombatBehaviorDodgeThreat;
class CombatAimController;

class CombatBehaviorAvoidThreatBase
{
public:
    // src: PC_PDB_2019 0x1410e0a50
    void LoadGame(BGSLoadFormBuffer*);

    uint8_t unknown000[0x10];
};

class CombatBehaviorDodgeThreat : public CombatBehaviorAvoidThreatBase
{
public:
    void LoadGame(BGSLoadFormBuffer*);

    NiPointer<CombatAimController> spAimController;
    AITimer unknown018;
    AITimer unknown020;
};

class CombatObject : public NiRefObject
{
public:
};

class CombatAimController : public CombatObject
{
public:
};

template <class, class, class, class> class CombatObjectT;
template <>
class CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>
{
public:
    // src: PC_PDB_2019 0x14108b190
    static CombatObject* Load(BGSLoadGameBuffer*);
};

class BGSLoadGameBuffer
{
};

class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
};

// src: PC_PDB_2019 0x1410e2890 (function name)
// src: PDB 1.10.155 (parameter names, class names, member names, member types, base classes)
void CombatBehaviorDodgeThreat::LoadGame(BGSLoadFormBuffer* loadGameBuffer)
{
    CombatObject* entry;

    CombatBehaviorAvoidThreatBase::LoadGame(loadGameBuffer);
    entry = CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(loadGameBuffer);
    this->spAimController = static_cast<CombatAimController*>(entry);
    this->unknown018.LoadGame(loadGameBuffer);
    this->unknown020.LoadGame(loadGameBuffer);
}
}   // namespace f4m_1410e2890
