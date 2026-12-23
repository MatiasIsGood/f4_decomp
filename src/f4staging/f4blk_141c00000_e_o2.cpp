// src/f4staging/f4blk_141c00000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <stdint.h>

// @f4 0x141c0e1e0
namespace f4m_141c0e1e0 {
class NiControllerSequence;
struct SequenceVTable_141c0e1e0 {
    void* reserved[40];
    bool (*Deactivate)(NiControllerSequence*, float, bool);
};
class NiControllerSequence {
public:
    SequenceVTable_141c0e1e0* vtable;
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
}

struct StringMapEntry
{
    BSFixedString Key;           // +0x00
    NiControllerSequence* Value; // +0x08
    StringMapEntry* pNext;       // +0x10
};

struct StringMap
{
    unsigned int uiPad0;        // +0x00
    unsigned int uiSize;        // +0x04
    unsigned int uiPad8;        // +0x08
    unsigned int uiCapacity;    // +0x0c
    unsigned int uiFree;        // +0x10
    unsigned int uiLastFree;    // +0x14
    StringMapEntry* pSentinel;  // +0x18
    void* pAllocPad;            // +0x20
    StringMapEntry* pEntries;   // +0x28

    bool GetAt(const BSFixedString& kKey, NiControllerSequence*& kValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey.pData, 0);
        return GetAtImpl(uiHash, kKey, kValue);
    }

    bool GetAtImpl(unsigned int uiHash, const BSFixedString& kKey,
                   NiControllerSequence*& kValue) const
    {
        StringMapEntry* pFound = nullptr;
        if (pEntries != nullptr)
        {
            StringMapEntry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry != nullptr && pEntry->pNext != nullptr)
            {
                do
                {
                    if (pEntry->Key.pData == kKey.pData)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry != nullptr && pEntry != pSentinel);
            }
        }
        const bool bFound = pFound != nullptr;
        if (bFound)
            kValue = pFound->Value;
        return bFound;
    }

    bool GetAtAligned(const BSFixedString& kKey, NiControllerSequence*& kValue) const
    {
        __declspec(align(16)) unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey.pData, 0);
        return GetAtImpl(uiHash, kKey, kValue);
    }
};

class NiControllerManager // src: PC_PDB_2019 0x141c0e1e0
{
public:
    char m_base[0x70];
    StringMap m_kStringMap; // +0x70

    bool StopBlendFromSequence(const BSFixedString& kSourceSequenceName,
                               const BSFixedString& kDestSequenceName, float fEaseOutTime);
};

// src: PC_PDB_2019 0x141c0e1e0
bool NiControllerManager::StopBlendFromSequence(const BSFixedString& kSourceSequenceName,
                                                const BSFixedString& kDestSequenceName,
                                                float fEaseOutTime)
{
    NiControllerSequence* pkSourceSequence;
    if (!m_kStringMap.GetAt(kSourceSequenceName, pkSourceSequence))
        return false;

    NiControllerSequence* pkDestSequence;
    if (!m_kStringMap.GetAtAligned(kDestSequenceName, pkDestSequence))
        return false;

    pkSourceSequence->vtable->Deactivate(pkSourceSequence, fEaseOutTime, true);
    pkDestSequence->vtable->Deactivate(pkDestSequence, fEaseOutTime, true);
    return true;
}
}   // namespace f4m_141c0e1e0

// @f4 0x141c0e340
namespace f4m_141c0e340 {
class Arg1;
class Arg2;

class Arg1
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40(float, unsigned char);
};

class Arg2
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40(float, unsigned char);
};



unsigned char FUN_141c0e340(void*, Arg1* apArg1, Arg2* apArg2, float afArg3)
{
	apArg1->V40(afArg3, 1);
	apArg2->V40(afArg3, 1);
	return 1;
}
}   // namespace f4m_141c0e340

// @f4 0x141c0e390
namespace f4m_141c0e390 {
class NiControllerSequence
{
public:
    bool StartMorph(NiControllerSequence* pkDestSequence, float fDuration, int iPriority,
                    float fSourceWeight, float fDestWeight);
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
}

struct StringMapEntry
{
    BSFixedString Key;           // +0x00
    NiControllerSequence* Value; // +0x08
    StringMapEntry* pNext;       // +0x10
};

// BSTHashMap<BSFixedString, NiControllerSequence *, BSTDefaultScatterTable>
struct StringMap
{
    unsigned int uiPad0;        // +0x00
    unsigned int uiSize;        // +0x04
    unsigned int uiPad8;        // +0x08
    unsigned int uiCapacity;    // +0x0c
    unsigned int uiFree;        // +0x10
    unsigned int uiLastFree;    // +0x14
    StringMapEntry* pSentinel;  // +0x18
    void* pAllocPad;            // +0x20
    StringMapEntry* pEntries;   // +0x28

    bool GetAt(const BSFixedString& kKey, NiControllerSequence*& kValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey.pData, 0);
        return GetAtImpl(uiHash, kKey, kValue);
    }

    bool GetAtImpl(unsigned int uiHash, const BSFixedString& kKey,
                   NiControllerSequence*& kValue) const
    {
        StringMapEntry* pFound = nullptr;
        if (pEntries != nullptr)
        {
            StringMapEntry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry != nullptr && pEntry->pNext != nullptr)
            {
                do
                {
                    if (pEntry->Key.pData == kKey.pData)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry != nullptr && pEntry != pSentinel);
            }
        }

        const bool bFound = pFound != nullptr;
        if (bFound)
            kValue = pFound->Value;
        return bFound;
    }

    bool GetAtAligned(const BSFixedString& kKey, NiControllerSequence*& kValue) const
    {
        __declspec(align(16)) unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey.pData, 0);
        return GetAtImpl(uiHash, kKey, kValue);
    }
};

class NiControllerManager // src: PC_PDB_2019 0x141c0e390
{
public:
    char m_base[0x70];
    StringMap m_kStringMap; // +0x70

    bool Morph(const BSFixedString& kSourceSequenceName, const BSFixedString& kDestSequenceName,
               float fDuration, int iPriority, float fSourceWeight, float fDestWeight);
};

// src: PC_PDB_2019 0x141c0e390
bool NiControllerManager::Morph(const BSFixedString& kSourceSequenceName,
                                const BSFixedString& kDestSequenceName, float fDuration, int iPriority,
                                float fSourceWeight, float fDestWeight)
{
    NiControllerSequence* pkSourceSequence;
    if (!m_kStringMap.GetAt(kSourceSequenceName, pkSourceSequence))
        return false;

    NiControllerSequence* pkDestSequence;
    if (!m_kStringMap.GetAtAligned(kDestSequenceName, pkDestSequence))
        return false;

    return pkSourceSequence->StartMorph(pkDestSequence, fDuration, iPriority,
                                        fSourceWeight, fDestWeight);
}
}   // namespace f4m_141c0e390

// @f4 0x141c0e530
namespace f4m_141c0e530 {
class NiControllerSequence;
struct SequenceVTable_141c0e1e0 {
    void* reserved[40];
    bool (*Deactivate)(NiControllerSequence*, float, bool);
};
class NiControllerSequence {
public:
    SequenceVTable_141c0e1e0* vtable;
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
}

struct StringMapEntry
{
    BSFixedString Key;           // +0x00
    NiControllerSequence* Value; // +0x08
    StringMapEntry* pNext;       // +0x10
};

struct StringMap
{
    unsigned int uiPad0;        // +0x00
    unsigned int uiSize;        // +0x04
    unsigned int uiPad8;        // +0x08
    unsigned int uiCapacity;    // +0x0c
    unsigned int uiFree;        // +0x10
    unsigned int uiLastFree;    // +0x14
    StringMapEntry* pSentinel;  // +0x18
    void* pAllocPad;            // +0x20
    StringMapEntry* pEntries;   // +0x28

    bool GetAt(const BSFixedString& kKey, NiControllerSequence*& kValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey.pData, 0);
        return GetAtImpl(uiHash, kKey, kValue);
    }

    bool GetAtImpl(unsigned int uiHash, const BSFixedString& kKey,
                   NiControllerSequence*& kValue) const
    {
        StringMapEntry* pFound = nullptr;
        if (pEntries != nullptr)
        {
            StringMapEntry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry != nullptr && pEntry->pNext != nullptr)
            {
                do
                {
                    if (pEntry->Key.pData == kKey.pData)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry != nullptr && pEntry != pSentinel);
            }
        }
        const bool bFound = pFound != nullptr;
        if (bFound)
            kValue = pFound->Value;
        return bFound;
    }

    bool GetAtAligned(const BSFixedString& kKey, NiControllerSequence*& kValue) const
    {
        __declspec(align(16)) unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey.pData, 0);
        return GetAtImpl(uiHash, kKey, kValue);
    }
};

class NiControllerManager // src: PC_PDB_2019 0x141c0e1e0
{
public:
    char m_base[0x70];
    StringMap m_kStringMap; // +0x70

    bool FUN_141c0e530(const BSFixedString& kSourceSequenceName,
                               const BSFixedString& kDestSequenceName, float fEaseOutTime);
};

// src: PC_PDB_2019 0x141c0e1e0
bool NiControllerManager::FUN_141c0e530(const BSFixedString& kSourceSequenceName,
                                                const BSFixedString& kDestSequenceName,
                                                float fEaseOutTime)
{
    NiControllerSequence* pkSourceSequence;
    if (!m_kStringMap.GetAt(kSourceSequenceName, pkSourceSequence))
        return false;

    NiControllerSequence* pkDestSequence;
    if (!m_kStringMap.GetAtAligned(kDestSequenceName, pkDestSequence))
        return false;

    pkSourceSequence->vtable->Deactivate(pkSourceSequence, fEaseOutTime, true);
    pkDestSequence->vtable->Deactivate(pkDestSequence, fEaseOutTime, true);
    return true;
}
}   // namespace f4m_141c0e530

// @f4 0x141c0e690
namespace f4m_141c0e690 {
struct Cls_141c0e690 {
    void* vtable;
};

extern "C" bool FUN_141c0e690(Cls_141c0e690* self, Cls_141c0e690* a, Cls_141c0e690* b, float f)
{
    void** vtA = *reinterpret_cast<void***>(a);
    typedef void (*Fn)(Cls_141c0e690*, float, bool);
    Fn fnA = reinterpret_cast<Fn>(vtA[0x140 / 8]);
    fnA(a, f, true);
    void** vtB = *reinterpret_cast<void***>(b);
    Fn fnB = reinterpret_cast<Fn>(vtB[0x140 / 8]);
    fnB(b, f, true);
    return true;
}
}   // namespace f4m_141c0e690

// @f4 0x141c0e6e0
namespace f4m_141c0e6e0 {
// src: PC_PDB_2019 0x141c0e6e0 (Gamebryo/CoreLibs/NiAnimation/NiControllerManager.cpp)

// src: PC_PDB_2019 (NiRTTI)
class NiRTTI
{
public:
    const NiRTTI* GetBaseRTTI() const { return m_pkBaseRTTI; }

    const char* m_pcName;          // 00
    const NiRTTI* m_pkBaseRTTI;    // 08
};

// src: PC_PDB_2019 (NiObject, reduced: the RTTI vslot)
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;

    bool IsKindOf(const NiRTTI* pkRTTI) const
    {
        for (const NiRTTI* pkIter = GetRTTI(); pkIter; pkIter = pkIter->GetBaseRTTI())
        {
            if (pkIter == pkRTTI)
                return true;
        }
        return false;
    }
};

class NiInterpolator : public NiObject
{
};

// src: PC_PDB_2019 (NiBlendAccumTransformInterpolator)
class NiBlendAccumTransformInterpolator : public NiInterpolator
{
public:
    void ClearAccumulatedTransform();
};

extern NiRTTI DAT_145c0a9e0;   // NiBlendAccumTransformInterpolator::ms_RTTI
extern NiRTTI DAT_145c0a960;   // NiTransformController::ms_RTTI

class NiTimeController;

// src: PC_PDB_2019 (NiObjectNET)
class NiObjectNET
{
public:
    NiTimeController* GetController(const NiRTTI* pkRTTI) const;
};

class NiAVObject : public NiObjectNET
{
};

// src: PC_PDB_2019 (NiTimeController, reduced: the interpolator vslot 54)
class NiTimeController
{
public:
    virtual void Slot00();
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
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual NiInterpolator* GetInterpolator(unsigned short usIndex) const;
};

// src: PC_PDB_2019 (NiControllerSequence, reduced)
class NiControllerSequence
{
public:
    NiAVObject* GetAccumRoot() const { return m_pkAccumRoot; }

    char m_base[0x90];             // 00
    NiAVObject* m_pkAccumRoot;     // 90
};

// src: PC_PDB_2019 (NiTObjectArray<NiPointer<NiControllerSequence> >, reduced)
class NiSequenceArray
{
public:
    unsigned int GetSize() const { return m_usSize; }
    NiControllerSequence* GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

    void* pVtable;                      // 00
    NiControllerSequence** m_pBase;     // 08
    unsigned short m_usMaxSize;         // 10
    unsigned short m_usSize;            // 12
};

// src: PC_PDB_2019 (NiControllerManager)
class NiControllerManager
{
public:
    void ClearCumulativeAnimations();

    char m_base[0x48];                     // 00 NiTimeController
    NiSequenceArray m_kSequenceArray;      // 48
    char m_pad60[0xA8 - 0x60];
    bool m_bCumulative;                    // A8
};

void NiControllerManager::ClearCumulativeAnimations()
{
    if (m_bCumulative)
    {
        for (unsigned int ui = 0; ui < m_kSequenceArray.GetSize(); ui++)
        {
            if (m_kSequenceArray.GetAt(ui))
            {
                NiControllerSequence* pkSequence = m_kSequenceArray.GetAt(ui);
                NiAVObject* pkAccumRoot = pkSequence->GetAccumRoot();
                if (pkAccumRoot)
                {
                    NiTimeController* pkCtlr = pkAccumRoot->GetController(&DAT_145c0a960);
                    if (pkCtlr)
                    {
                        NiInterpolator* pkInterp = pkCtlr->GetInterpolator(0);
                        if (pkInterp)
                        {
                            NiBlendAccumTransformInterpolator* pkBlendInterp = (NiBlendAccumTransformInterpolator*)(pkInterp->IsKindOf(&DAT_145c0a9e0) ? pkInterp : 0);
                            if (pkBlendInterp)
                                pkBlendInterp->ClearAccumulatedTransform();
                        }
                    }
                }
                break;
            }
        }
    }
}
}   // namespace f4m_141c0e6e0

// @f4 0x141c0e7c0
namespace f4m_141c0e7c0 {
class NiRTTI {
public:
    const NiRTTI* GetBaseRTTI() const { return m_pkBaseRTTI; }

    const char* m_pcName;
    const NiRTTI* m_pkBaseRTTI;
};

class NiObject {
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();

    bool IsKindOf(const NiRTTI* pkRTTI) const {
        for (const NiRTTI* pkTmp = GetRTTI(); pkTmp; pkTmp = pkTmp->GetBaseRTTI()) {
            if (pkTmp == pkRTTI) {
                return true;
            }
        }
        return false;
    }

    unsigned int m_uiRefCount;
};

inline bool NiIsKindOf(const NiRTTI* pkRTTI, const NiObject* pkObject)
{
    if (!pkObject) {
        return false;
    }
    return pkObject->IsKindOf(pkRTTI);
}

template <class T>
class NiPointer {
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class NiTimeController;
class NiQuatTransform;

class NiObjectNET : public NiObject {
public:
    NiTimeController* GetController(const NiRTTI* pkRTTI) const;

    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
};

class NiAVObject : public NiObjectNET {
};

class NiInterpolator : public NiObject {
public:
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual bool GetValue(NiQuatTransform& kValue) const;
};

class NiBlendInterpolator : public NiInterpolator {
};

class NiBlendTransformInterpolator : public NiBlendInterpolator {
};

// NiBlendAccumTransformInterpolator::ms_RTTI (bss, filled in by a static initializer).
extern NiRTTI DAT_145c0a9e0;

class NiBlendAccumTransformInterpolator : public NiBlendTransformInterpolator {
};

class NiTimeController : public NiObject {
public:
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();

    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
};

class NiInterpController : public NiTimeController {
public:
    virtual NiInterpolator* GetInterpolator(unsigned short usIndex = 0) const;
};

class NiSingleInterpController : public NiInterpController {
};

// NiTransformController::ms_RTTI (bss, filled in by a static initializer).
extern NiRTTI DAT_145c0a960;

class NiTransformController : public NiSingleInterpController {
};

class NiControllerSequence : public NiObject {
public:
    NiAVObject* GetAccumRoot() const { return m_pkAccumRoot; }

    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    void* pUnknown80;
    void* pUnknown88;
    NiAVObject* m_pkAccumRoot;    // +0x90
};

template <class T>
class NiTObjectArray {
public:
    virtual ~NiTObjectArray();

    unsigned short GetSize() const { return m_usSize; }
    T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

template <class T>
class NiTPrimitiveSet {
public:
    T* m_pBase;
    unsigned int m_uiAlloced;
    unsigned int m_uiUsed;
};

class BSAnimNoteListener;
class NiAVObjectPalette;

class NiControllerManager : public NiTimeController {
public:
    bool GetAccumulatedTransform(NiQuatTransform& kTransform) const;

    NiTObjectArray<NiPointer<NiControllerSequence> > m_kSequenceArray;      // +0x48
    NiTPrimitiveSet<NiControllerSequence*> m_kActiveSequences;             // +0x60
    void* pUnknown70;                                                        // m_kStringMap (BSTHashMap) at +0x70
    void* pUnknown78;
    void* pUnknown80;
    void* pUnknown88;
    void* pUnknown90;
    void* pUnknown98;
    BSAnimNoteListener* pListener;                                         // +0xa0
    bool m_bCumulative;                                                    // +0xa8
};

// src: PC_PDB_2019 0x141c0e7c0
bool NiControllerManager::GetAccumulatedTransform(NiQuatTransform& kTransform) const
{
    if (!m_bCumulative) {
        return false;
    }

    for (unsigned int ui = 0; ui < m_kSequenceArray.GetSize(); ui++) {
        if (m_kSequenceArray.GetAt(ui)) {
            NiControllerSequence* pkSequence = m_kSequenceArray.GetAt(ui);
            NiAVObject* pkAccumRoot = pkSequence->GetAccumRoot();
            if (pkAccumRoot) {
                NiTransformController* pkCtlr = static_cast<NiTransformController*>(pkAccumRoot->GetController(&DAT_145c0a960));
                if (pkCtlr) {
                    NiInterpolator* pkInterp = pkCtlr->GetInterpolator();
                    if (pkInterp) {
                        NiBlendAccumTransformInterpolator* pkAccumInterp = static_cast<NiBlendAccumTransformInterpolator*>(
                            NiIsKindOf(&DAT_145c0a9e0, pkInterp) ? pkInterp : nullptr);
                        if (pkAccumInterp) {
                            return pkAccumInterp->GetValue(kTransform);
                        }
                    }
                }
            }
            break;
        }
    }
    return false;
}
}   // namespace f4m_141c0e7c0

// @f4 0x141c0e8b0
namespace f4m_141c0e8b0 {
// When enabled, takes the first child of the node, looks up its named extra object, asks that for its controller and,
// when the controller is of the expected NiRTTI type, passes it the argument.

struct NiRTTI
{
	const char* name;        // 00
	const NiRTTI* baseRTTI;  // 08
};

extern const NiRTTI DAT_145c0a9e0;  // RTTI of the controller type
extern const char DAT_145c0a960;    // name of the extra object

class NiObject
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual const NiRTTI* GetRTTI();
	virtual void Unk03();
	virtual void Unk04();
	virtual void Unk05();
	virtual void Unk06();
	virtual void Unk07();
	virtual void Unk08();
	virtual void Unk09();
	virtual void Unk0A();
	virtual void Unk0B();
	virtual void Unk0C();
	virtual void Unk0D();
	virtual void Unk0E();
	virtual void Unk0F();
	virtual void Unk10();
	virtual void Unk11();
	virtual void Unk12();
	virtual void Unk13();
	virtual void Unk14();
	virtual void Unk15();
	virtual void Unk16();
	virtual void Unk17();
	virtual void Unk18();
	virtual void Unk19();
	virtual void Unk1A();
	virtual void Unk1B();
	virtual void Unk1C();
	virtual void Unk1D();
	virtual void Unk1E();
	virtual void Unk1F();
	virtual void Unk20();
	virtual void Unk21();
	virtual void Unk22();
	virtual void Unk23();
	virtual void Unk24();
	virtual void Unk25();
	virtual void Unk26();
	virtual void Unk27();
	virtual void Unk28();
	virtual void Unk29();
	virtual void Unk2A();
	virtual void Unk2B();
	virtual void Unk2C();
	virtual void Unk2D();
	virtual void Unk2E();
	virtual void Unk2F();
	virtual void Unk30();
	virtual void Unk31();
	virtual void Unk32();
	virtual void Unk33();
	virtual void Unk34();
	virtual void Unk35();
	virtual NiObject* GetController(uint32_t a_index);  // slot 54

	bool IsKindOf(const NiRTTI& a_rtti)
	{
		for (const NiRTTI* rtti = GetRTTI(); rtti; rtti = rtti->baseRTTI) {
			if (rtti == &a_rtti)
				return true;
		}
		return false;
	}

	void FUN_141c11720(void* a_argument);
};

NiObject* FUN_141b97e00(NiObject* a_object, const char* a_name);

struct ChildNode
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	uint64_t unk20;  // 20
	uint64_t unk28;  // 28
	uint64_t unk30;  // 30
	uint64_t unk38;  // 38
	uint64_t unk40;  // 40
	uint64_t unk48;  // 48
	uint64_t unk50;  // 50
	uint64_t unk58;  // 58
	uint64_t unk60;  // 60
	uint64_t unk68;  // 68
	uint64_t unk70;  // 70
	uint64_t unk78;  // 78
	uint64_t unk80;  // 80
	uint64_t unk88;  // 88
	NiObject* extraOwner;  // 90
};

struct ParentNode
{
	void FUN_141c0e8b0(void* a_argument);

	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	uint64_t unk20;  // 20
	uint64_t unk28;  // 28
	uint64_t unk30;  // 30
	uint64_t unk38;  // 38
	uint64_t unk40;  // 40
	uint64_t unk48;  // 48
	ChildNode** children;   // 50
	uint16_t unk58;         // 58
	uint16_t childCount;    // 5A
	uint32_t unk5C;         // 5C
	uint64_t unk60;  // 60
	uint64_t unk68;  // 68
	uint64_t unk70;  // 70
	uint64_t unk78;  // 78
	uint64_t unk80;  // 80
	uint64_t unk88;  // 88
	uint64_t unk90;  // 90
	uint64_t unk98;  // 98
	uint64_t unkA0;  // A0
	bool enabled;           // A8
};

void ParentNode::FUN_141c0e8b0(void* a_argument)
{
	if (!enabled)
		return;
	for (uint32_t i = 0; i < childCount; ++i) {
		if (children[i]) {
			NiObject* owner = children[i]->extraOwner;
			if (!owner)
				return;
			NiObject* extra = FUN_141b97e00(owner, &DAT_145c0a960);
			if (!extra)
				return;
			NiObject* controller = extra->GetController(0);
			if (!controller)
				return;
			NiObject* cast = controller->IsKindOf(DAT_145c0a9e0) ? controller : 0;
			if (cast)
				cast->FUN_141c11720(a_argument);
			return;
		}
	}
}
}   // namespace f4m_141c0e8b0

// @f4 0x141c0e9a0
namespace f4m_141c0e9a0 {
// src: PC_PDB_2019 0x141c0e9a0 (function name, parameter names)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts; the hash map's types and members)

// src: PDB 1.10.155 (member, QString)
struct BSStringPool
{
    struct Entry;
};

class BSFixedString
{
public:
    const char* QString() const;
    bool operator==(const BSFixedString& aOther) const { return pData == aOther.pData; }

    BSStringPool::Entry* pData;
};

// src: PDB 1.10.155 (function and parameter names)
namespace BSCRC32
{
    void GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
}

// src: PDB 1.10.155 (the scatter table's types, members, methods and their parameters): a string's hash is the CRC of
// the string object's eight bytes (its pool entry's address) read as one integer. Read this way, through the
// key's address, the policy is exact at the game's own copy of this function (0x140004470); read through the
// member it is not (the checksum then lands in the key's home slot).
template <class KeyType>
struct BSTScatterTableDefaultHashPolicy;

template <>
struct BSTScatterTableDefaultHashPolicy<BSFixedString>
{
    unsigned int Hash(const BSFixedString& aKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, *reinterpret_cast<const unsigned __int64*>(&aKey), 0);
        return uiCRC;
    }
};

template <class KeyType, class StoredType>
struct BSTScatterTableEntry
{
    const KeyType& QKey() const { return key; }
    const StoredType& QValue() const { return value; }

    KeyType key;
    StoredType value;
    BSTScatterTableEntry* pNext;
};

template <class KeyType, class StoredType>
class BSTScatterTableKernel : public BSTScatterTableDefaultHashPolicy<KeyType>
{
public:
    typedef BSTScatterTableEntry<KeyType, StoredType> Entry;

    unsigned int HashToIndex(unsigned int auiHashValue) const { return auiHashValue & (uiSize - 1); }
    const Entry* HashToEntry(const Entry* apTable, unsigned int auiHashValue) const
    {
        return &apTable[HashToIndex(auiHashValue)];
    }

    // the entry of aKey: its slot's chain is walked to the terminator; an empty slot has no next entry
    const Entry* GetAt(const Entry* apTable, unsigned int aHashValue, const KeyType& aKey) const
    {
        const Entry* presult = 0;
        if (apTable) {
            const Entry* pentry = HashToEntry(apTable, aHashValue);
            if (pentry && pentry->pNext) {
                do {
                    if (pentry->QKey() == aKey) {
                        presult = pentry;
                        break;
                    }
                    pentry = pentry->pNext;
                } while (pentry && pentry != pTerminator);
            }
        }
        return presult;
    }

    uint8_t unknown000[0x4];
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pTerminator;
};

template <class KeyType, class StoredType>
class BSTScatterTableBase : public BSTScatterTableKernel<KeyType, StoredType>
{
public:
    bool GetAtImpl(const KeyType& aKey, StoredType& aValue) const
    {
        const typename BSTScatterTableKernel<KeyType, StoredType>::Entry* pentry = this->GetAt(pTable, this->Hash(aKey), aKey);
        bool bfound = pentry != 0;
        if (bfound)
            aValue = pentry->QValue();
        return bfound;
    }

    uint8_t unknown018[0x8];
    typename BSTScatterTableKernel<KeyType, StoredType>::Entry* pTable;
};

template <class KeyType, class StoredType>
struct BSTDefaultScatterTable : public BSTScatterTableBase<KeyType, StoredType>
{
};

template <class KeyType, class StoredType, class Table>
struct BSTHashMapTraits
{
};

template <class Traits, class KeyType, class StoredType, class Table>
class BSTHashMapBase : public Traits, private Table
{
public:
    bool GetAt(const KeyType& aKey, StoredType& aValue) const { return this->GetAtImpl(aKey, aValue); }
};

template <class KeyType, class StoredType, template <class, class> class Table>
class BSTHashMap
    : public BSTHashMapBase<BSTHashMapTraits<KeyType, StoredType, Table<KeyType, StoredType> >, KeyType, StoredType, Table<KeyType, StoredType> >
{
};

class NiControllerSequence;

// src: PDB 1.10.155 (member, both BlendFromPose overloads named here and their parameters)
class NiControllerManager
{
public:
    bool BlendFromPose(const BSFixedString& kSequenceName, const BSFixedString& kDestTextKey, float fDuration,
        int iPriority, const BSFixedString& kSequenceToSynchronize);
    bool BlendFromPose(NiControllerSequence* pkSequence, const BSFixedString& kDestTextKey, float fDuration,
        int iPriority, NiControllerSequence* pkSequenceToSynchronize);

    uint8_t unknown000[0x70];
    BSTHashMap<BSFixedString, NiControllerSequence*, BSTDefaultScatterTable> m_kStringMap;
};

// Blends from the current pose into a named sequence; the sequence to synchronize with is optional (an empty name).
// Fails when a named sequence is not in the manager.
bool NiControllerManager::BlendFromPose(const BSFixedString& kSequenceName, const BSFixedString& kDestTextKey,
    float fDuration, int iPriority, const BSFixedString& kSequenceToSynchronize)
{
    NiControllerSequence* pkSequence;
    if (!m_kStringMap.GetAt(kSequenceName, pkSequence))
        return false;

    NiControllerSequence* pkSequenceToSynchronize = 0;
    if (kSequenceToSynchronize.QString() && !m_kStringMap.GetAt(kSequenceToSynchronize, pkSequenceToSynchronize))
        return false;

    return BlendFromPose(pkSequence, kDestTextKey, fDuration, iPriority, pkSequenceToSynchronize);
}
}   // namespace f4m_141c0e9a0

// @f4 0x141c0eb00
namespace f4m_141c0eb00 {
namespace BSCRC32
{
void GenerateCRC(unsigned int& crc, unsigned __int64 value, unsigned int seed);

template <class T>
unsigned int CRC(const T& value, unsigned int seed)
{
    unsigned int crc;
    GenerateCRC(crc, reinterpret_cast<const unsigned __int64&>(value), seed);
    return crc;
}
}

namespace BSStringPool
{
class Entry;
}

// src: PC_PDB_2019 0x141c0eb00
class BSFixedString
{
public:
    const char* QString() const;

    BSStringPool::Entry* pData;

    bool operator==(const BSFixedString& other) const { return pData == other.pData; }
};

// src: reasoned from the scatter-table entry layout
template <class Key, class Value>
struct BSTScatterTableEntry
{
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

// src: reasoned from the scatter-table allocator layout
template <class Entry>
struct BSTScatterTableHeapAllocator
{
    void* heap;
    Entry* entries;

    const Entry* GetEntries() const { return entries; }
};

// src: reasoned from the scatter-table lookup
template <class Key, class Value>
class BSTScatterTableKernel
{
    typedef BSTScatterTableEntry<Key, Value> Entry;

    unsigned int size;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeOffset;
    Entry* sentinel;

    const Entry* HashToEntry(const Entry* entries, unsigned int hash) const
    {
        return &entries[(capacity - 1) & hash];
    }

    __forceinline const Entry* FindEntry(const Entry* entries, unsigned int hash, const Key& key) const
    {
        const Entry* found = nullptr;
        if (entries)
        {
            const Entry* entry = HashToEntry(entries, hash);
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == key)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }

        return found;
    }

public:
    template <class Output>
    __forceinline bool GetAt(const Entry* entries, unsigned int hash, const Key& key, Output& value) const
    {
        const Entry* entry = FindEntry(entries, hash, key);
        bool found = entry != nullptr;
        if (found)
            value = entry->value;
        return found;
    }
};

// src: reasoned from the map and scatter-table layouts
template <class Key, class Value>
class BSTScatterTableBase
{
    void* storage;
    BSTScatterTableKernel<Key, Value> kernel;
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value> > allocator;

protected:
    bool GetAtImpl(const Key& key, Value& value) const
    {
        return kernel.GetAt(allocator.GetEntries(), BSCRC32::CRC(key, 0), key, value);
    }
};

template <class Key, class Value>
class BSTHashMap : public BSTScatterTableBase<Key, Value>
{
public:
    bool GetAt(const Key& key, Value& value) const { return this->GetAtImpl(key, value); }
};

class NiControllerSequence;
class NiAVObject;
class NiAVObjectPalette;
class BSAnimNoteListener;

// src: reasoned from the controller base and sequence container layouts
class NiObject
{
    virtual void DeleteThis();
    unsigned int refCount;
};

class NiTimeController : public NiObject
{
    unsigned short flags;
    float frequency;
    float phase;
    float lowKeyTime;
    float highKeyTime;
    float startTime;
    float lastTime;
    float weightedLastTime;
    float scaledTime;
    NiAVObject* target;
    NiTimeController* nextController;
};

template <class T>
class NiPointer
{
    T* pointer;
};

template <class T>
class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();
private:
    T* data;
    unsigned short capacity;
    unsigned short size;
    unsigned short count;
    unsigned short growBy;
};

template <class T>
class NiTPrimitiveSet
{
    T* data;
    unsigned int capacity;
    unsigned int size;
};

template <class T>
class NiTObjectSet
{
    T* data;
    unsigned int capacity;
    unsigned int size;
};

// src: PC_PDB_2019 0x141c0eb00
class NiControllerManager : public NiTimeController
{
    NiTObjectArray<NiPointer<NiControllerSequence> > m_kSequenceArray;
    NiTPrimitiveSet<NiControllerSequence*> m_kActiveSequences;
    BSTHashMap<BSFixedString, NiControllerSequence*> m_kStringMap;
    BSAnimNoteListener* pListener;
    bool m_bCumulative;
    NiTObjectSet<NiPointer<NiControllerSequence> > m_kTempBlendSeqs;
    NiPointer<NiAVObjectPalette> m_spObjectPalette;

public:
    bool BlendFromPose(NiControllerSequence* pkSequence, float fDestFrame, float fDuration, int iPriority,
        NiControllerSequence* pkSequenceToSynchronize);
    bool BlendFromPose(const BSFixedString& kSequenceName, float fDestFrame, float fDuration, int iPriority,
        const BSFixedString& kSequenceToSynchronize);
};

// src: PC_PDB_2019 0x141c0eb00
bool NiControllerManager::BlendFromPose(const BSFixedString& kSequenceName, float fDestFrame, float fDuration,
    int iPriority, const BSFixedString& kSequenceToSynchronize)
{
    NiControllerSequence* pkSequence;
    if (!m_kStringMap.GetAt(kSequenceName, pkSequence))
        return false;

    NiControllerSequence* pkSequenceToSynchronize = 0;
    if (kSequenceToSynchronize.QString())
    {
        if (!m_kStringMap.GetAt(kSequenceToSynchronize, pkSequenceToSynchronize))
            return false;
    }

    return BlendFromPose(pkSequence, fDestFrame, fDuration, iPriority, pkSequenceToSynchronize);
}
}   // namespace f4m_141c0eb00

// @f4 0x141c0ec70
namespace f4m_141c0ec70 {
void* FUN_141b41fe0(void*);  // BSFixedString::QString (src: PDB 1.10.155)
void* FUN_141c0f9e0(void*, void*, void*);  // NiControllerManager::CreateTempBlendSequence (src: PDB 1.10.155)
bool FUN_141c15860(void*, void*, float, void*, int, float, float, void*);  // NiControllerSequence::StartBlend (src: PDB 1.10.155)

bool FUN_141c0ec70(void* object, void* entry, void* node, float amount, int value, void* item)
{
    bool flag;
    void* record;
    void* element;

    record = FUN_141c0f9e0(object, entry, item);
    element = FUN_141b41fe0(node);
    flag = FUN_141c15860(record, entry, amount, element, value, 1.0, 1.0, NULL);
    return flag;
}
}   // namespace f4m_141c0ec70

// @f4 0x141c0ed00
namespace f4m_141c0ed00 {
struct Object;

struct Object
{
    uint8_t unknown000[0x68];
    int unknown068;
};

void* FUN_141c0f9e0(void*, Object*, void*);  // NiControllerManager::CreateTempBlendSequence (src: PDB 1.10.155)
bool FUN_141c15900(void*, Object*, float, float, int, float, float, void*);  // NiControllerSequence::StartBlend (src: PDB 1.10.155)

bool FUN_141c0ed00(void* object, Object* object2, float amount, float scale, int value, void* entry)
{
    bool flag;
    void* node;

    if (object2->unknown068 != 0)
    {
        return false;
    }
    node = FUN_141c0f9e0(object, object2, entry);
    flag = FUN_141c15900(node, object2, scale, amount, value, 1.0, 1.0, NULL);
    return flag;
}
}   // namespace f4m_141c0ed00

// @f4 0x141c0ed90
namespace f4m_141c0ed90 {
uint64_t FUN_141b10830(uint64_t, uint64_t, uint64_t);

uint8_t FUN_141c0ed90(int64_t argument1,int64_t *argument2)



{

  int64_t *destination1;

  uint32_t auStackX_8 [2];

  

  destination1 = (int64_t *)FUN_141b10830((uint64_t)(auStackX_8),(uint64_t)(*argument2),(uint64_t)(0));

  if (((*(int64_t *)(argument1 + 0x98) != 0) &&

      (destination1 = (int64_t *)

                (*(int64_t *)(argument1 + 0x98) +

                (uint64_t)(*(int *)(argument1 + 0x7c) - 1U & auStackX_8[0]) * 0x18),

      destination1 != (int64_t *)0x0)) && (destination1[2] != 0)) {

    do {

      if ((*destination1 == *argument2) || (destination1 = (int64_t *)destination1[2], destination1 == (int64_t *)0x0))

      break;

    } while (destination1 != *(int64_t **)(argument1 + 0x88));

  }

  return static_cast<uint8_t>((uint64_t)destination1 & 0xffffffffffffff00);

}
}   // namespace f4m_141c0ed90

// @f4 0x141c0ee20
namespace f4m_141c0ee20 {
class NiControllerSequence;
struct SequenceVTable_141c0ee20 {
    void* reserved[40];
    bool (*Deactivate)(NiControllerSequence*, float, bool);
};
class NiControllerSequence {
public:
    SequenceVTable_141c0ee20* vtable;
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
}

struct StringMapEntry
{
    BSFixedString Key;           // +0x00
    NiControllerSequence* Value; // +0x08
    StringMapEntry* pNext;       // +0x10
};

struct StringMap
{
    unsigned int uiPad0;        // +0x00
    unsigned int uiSize;        // +0x04
    unsigned int uiPad8;        // +0x08
    unsigned int uiCapacity;    // +0x0c
    unsigned int uiFree;        // +0x10
    unsigned int uiLastFree;    // +0x14
    StringMapEntry* pSentinel;  // +0x18
    void* pAllocPad;            // +0x20
    StringMapEntry* pEntries;   // +0x28

    bool GetAt(const BSFixedString& kKey, NiControllerSequence*& kValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey.pData, 0);
        return GetAtImpl(uiHash, kKey, kValue);
    }

    bool GetAtImpl(unsigned int uiHash, const BSFixedString& kKey,
                   NiControllerSequence*& kValue) const
    {
        StringMapEntry* pFound = nullptr;
        if (pEntries != nullptr)
        {
            StringMapEntry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry != nullptr && pEntry->pNext != nullptr)
            {
                do
                {
                    if (pEntry->Key.pData == kKey.pData)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry != nullptr && pEntry != pSentinel);
            }
        }
        const bool bFound = pFound != nullptr;
        if (bFound)
            kValue = pFound->Value;
        return bFound;
    }

    bool GetAtAligned(const BSFixedString& kKey, NiControllerSequence*& kValue) const
    {
        __declspec(align(16)) unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey.pData, 0);
        return GetAtImpl(uiHash, kKey, kValue);
    }
};

class NiControllerManager // src: PC_PDB_2019 0x141c0ee20
{
public:
    char m_base[0x70];
    StringMap m_kStringMap; // +0x70

    bool Sum(const BSFixedString& kSourceSequenceName, const BSFixedString& kDestSequenceName,
             float fWeight, int iPriority, float fEaseInTime);
    bool Sum(NiControllerSequence*, NiControllerSequence*, float, int, float);
};

// src: PC_PDB_2019 0x141c0ee20
bool NiControllerManager::Sum(const BSFixedString& kSourceSequenceName, const BSFixedString& kDestSequenceName, float fWeight, int iPriority, float fEaseInTime)
{
    NiControllerSequence* pkSourceSequence;
    if (!m_kStringMap.GetAt(kSourceSequenceName, pkSourceSequence))
        return false;

    NiControllerSequence* pkDestSequence;
    if (!m_kStringMap.GetAtAligned(kDestSequenceName, pkDestSequence))
        return false;

    return Sum(pkSourceSequence, pkDestSequence, fWeight, iPriority, fEaseInTime);
}
}   // namespace f4m_141c0ee20

// @f4 0x141c0ef80
namespace f4m_141c0ef80 {
extern float DAT_142c48d60;

bool FUN_141c15670(void* object, uint8_t flag, bool second, float weight, float scale, void* other, bool extra);

bool FUN_141c0ef80(void* unused, void* first, void* second, float weight, uint8_t flag, float scale)
{
    if (FUN_141c15670(first, flag, false, weight, scale, second, false)
        && FUN_141c15670(second, flag, true, DAT_142c48d60 - weight, scale, 0, false))
        return true;
    return false;
}
}   // namespace f4m_141c0ef80
