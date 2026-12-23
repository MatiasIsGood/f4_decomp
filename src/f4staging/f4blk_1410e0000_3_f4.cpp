// src/f4staging/f4blk_1410e0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include <intrin.h>

// @f4 0x1410e37c0
namespace f4m_1410e37c0 {
class BGSSaveGameBuffer;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long m_uiRefCount;     // 0x08
};

class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

class Actor : public TESObjectREFR
{
};

template <class T> class NiPointer
{
public:
    NiPointer(T* p = 0) : m_pObject(p) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    T* get() const { return m_pObject; }

    T* m_pObject;
};

template <uint32_t A, uint32_t B> class BSUntypedPointerHandle
{
public:
    uint32_t uiHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public H
{
};

class HandleManager;

template <class T, class M> class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer) throw();
};

// BSPointerHandleManagerInterface<Actor,HandleManager>::GetSmartPointer (out: an owning reference)
bool FUN_140023740(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >& arHandle, Actor** appActor) throw();

class BGSSaveGameBuffer
{
public:
    template<class T>
    void Write(T value)
    {
        uint32_t end = size + sizeof(T);
        if (end > capacity)
            ExpandBuffer(end);
        *reinterpret_cast<T*>(data + size) = value;
        size = end;
    }

protected:
    void ExpandBuffer(uint32_t auiSize);

    void* unknown00;
    uint8_t* data;         // 0x08
    uint32_t capacity;     // 0x10
    uint32_t size;         // 0x14
};

class AITimer
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const throw();
    float fStart;
    float fEnd;
};

template <class T> class CombatFlagsT
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const throw();
    T iFlags;
};

class CombatObject
{
public:
    virtual ~CombatObject();
};
class CombatObjectSaveLoadManager;
class BGSLoadGameBuffer;

template <class T, class M, class S, class L> class CombatObjectT
{
public:
    static void Save(S* apSaveGameBuffer, T* apObject) throw();
};

class CombatTargetSelector : public CombatObject
{
};

class BSPathingSolution;
class BSTSmartPointerIntrusiveRefCount;
template <class T, class R> class BSTSmartPointer
{
public:
    T* pObject;
};

class BSPathingStreamWrite
{
public:
    virtual ~BSPathingStreamWrite() throw();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void WriteSmartPointer(const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& arPointer) throw();   // slot 12
};

class PathingStreamSaveGame : public BSPathingStreamWrite
{
public:
    PathingStreamSaveGame(BGSSaveGameBuffer* apSaveGameBuffer) throw();
    virtual ~PathingStreamSaveGame() throw();

    BGSSaveGameBuffer* pBuffer;
};


class CombatAimController {};

class CombatBehaviorAvoidThreatBase
{
public:
    NiPointer<CombatTargetSelector> spTargetSelector;                                   // 0x00
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spPath;        // 0x08
};

class CombatBehaviorAvoidThreat : public CombatBehaviorAvoidThreatBase
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    NiPointer<CombatObject> spAimController;    // 0x10
    AITimer WaitTimer;                          // 0x18
    AITimer CheckThreatTimer;                   // 0x20
    float fThreatScore;                         // 0x28
};

// src: PC_PDB_2019 0x1410e37c0
void CombatBehaviorAvoidThreat::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer, spTargetSelector.get());
    {
        PathingStreamSaveGame stream(apSaveGameBuffer);
        BSPathingStreamWrite& rStream = stream;
        rStream.WriteSmartPointer(spPath);
    }
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer, spAimController.get());
    WaitTimer.SaveGame(apSaveGameBuffer);
    CheckThreatTimer.SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->Write(fThreatScore);
}
}   // namespace f4m_1410e37c0
