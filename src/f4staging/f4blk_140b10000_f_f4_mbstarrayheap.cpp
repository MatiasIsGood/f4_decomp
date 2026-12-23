// src/f4staging/f4blk_140b10000_f_f4_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include "TESForm.h"

// @f4 0x140b1f640
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_140b1f640 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140b1f640 (function name)
// src: PDB 1.10.155 (class, struct, member and method names and the layouts of the stand-in types; untouched ranges are gaps
// named by their offset)

// src: PDB 1.10.155 (base; the size, 0x10)
class NiObject : public NiRefObject
{
};

// src: PDB 1.10.155 (base; the size, 0x28)
class NiObjectNET : public NiObject
{
public:
    uint8_t unknown010[0x18];
};

// src: PDB 1.10.155 (base; the size, 0x120)
class NiAVObject : public NiObjectNET
{
public:
    uint8_t unknown028[0xF8];
};

// src: PDB 1.10.155 (base; the size, 0x140)
class NiNode : public NiAVObject
{
public:
    uint8_t unknown120[0x20];
};

// src: PDB 1.10.155 (class template, member, the default and copy constructors, the destructor, the conversion, Acquire and
// Release)
template <class TObject>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject) { m_pObject = Acquire(arPtr.m_pObject); }
    ~NiPointer() { Release(m_pObject); }

    operator TObject*() const { return m_pObject; }

protected:
    TObject* Acquire(TObject* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    void Release(TObject* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    TObject* m_pObject;
};

// src: PDB 1.10.155 (class template over the shared allocator and base: operator[] and GetLast)
template <class TElement, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    const TElement& operator[](unsigned int aiIndex) const { return static_cast<const TElement*>(this->QBuffer())[aiIndex]; }

    const TElement& GetLast() const { return (*this)[size - 1]; }
};

namespace BSModelDB
{
    struct DBTraits;
}

// src: PDB 1.10.155 (class template, member, Get)
template <class TAtomic>
class BSTAtomicValue
{
public:
    TAtomic Get() const { return Value; }

protected:
    TAtomic Value;
};

namespace BSResource
{
    template <class TTraits>
    class EntryDB;

    // src: PDB 1.10.155 (struct template, its nested struct)
    template <class TTraits, class TDB>
    struct EntryDBTraits
    {
        struct CArgs;
    };

    // src: PDB 1.10.155 (struct, members, QCtrl)
    struct EntryBase
    {
    public:
        unsigned int QCtrl() const { return Ctrl.Get(); }

    protected:
        uint8_t unknown000[0xc];
        BSTAtomicValue<volatile unsigned int> Ctrl;  // 0C
        uint8_t unknown010[0x8];
    };

    // src: PDB 1.10.155 (class template, base, members, QData)
    template <class TStored, class TArgs>
    class Entry : public EntryBase
    {
    public:
        const TStored& QData() const { return Data; }

    private:
        Entry* pNext;  // 18
        TStored Data;  // 20
        unsigned int UserFlags;  // 28
    };

    // src: PDB 1.10.155 (class template, member, GetPtr and operator->)
    template <class TEntry, class TDB>
    class RHandleType
    {
    public:
        TEntry* GetPtr() const { return pEntry; }
        TEntry* operator->() const { return pEntry; }

    private:
        TEntry* pEntry;
    };

    // src: PDB 1.10.155 (function template; no shared-map name). The handle's entry is available when its state bits (the
    // top nibble's low three bits) hold one of the two loaded states, 3 or 4 (literals in our words).
    template <class TEntry, class TDB>
    bool QAvailable(const RHandleType<TEntry, TDB>& arHandle)
    {
        bool bAvailable = false;
        if (arHandle.GetPtr())
        {
            const unsigned int uiState = arHandle->QCtrl() & 0x70000000;
            bAvailable = uiState == 0x30000000 || uiState == 0x40000000;
        }
        return bAvailable;
    }
}

// src: PDB 1.10.155 (base, the size, 0x20)
class TESObject : public TESForm
{
};

// src: PDB 1.10.155 (base, the size, 0x68)
class TESBoundObject : public TESObject
{
public:
    uint8_t unknown020[0x48];
};

// src: PDB 1.10.155 (members, QObject; the size, 0x10)
class BGSInventoryItem
{
public:
    TESBoundObject* QObject() const { return pObject; }

private:
    TESBoundObject* pObject;
    uint8_t unknown008[0x8];
};

// src: PDB 1.10.155 (member; the size, 0x40)
struct BaseLoadedInventoryModel
{
    uint8_t unknown000[0x10];
    NiPointer<NiAVObject> spModel;  // 10
    uint8_t unknown018[0x28];
};

// src: PDB 1.10.155 (base; the size, 0xA0)
struct LoadedInventoryModel : public BaseLoadedInventoryModel
{
    uint8_t unknown040[0x60];
};

// src: PDB 1.10.155 (the virtual destructor; the size, 0x10). The PDB's base class is left out: the virtual destructor
// and the gap stand for its bytes.
class SWFToCodeFunctionHandler
{
public:
    virtual ~SWFToCodeFunctionHandler();

    uint8_t unknown008[0x8];
};

// src: PDB 1.10.155 (the virtual destructor; the size, 0x10)
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();

    uint8_t unknown008[0x8];
};

// src: PC_PDB_2019 0x14128b450 (GetModelAvailable); src: PDB 1.10.155 (base, member, GetLastInventoryModel; the size, 0x140)
class Inventory3DManager : public BSInputEventUser
{
public:
    bool GetModelAvailable() const;

    const LoadedInventoryModel* GetLastInventoryModel() const
    {
        return LoadedModelsA.size > 0 ? &LoadedModelsA.GetLast() : 0;
    }

    uint8_t unknown010[0x20];

protected:
    BSTArray<LoadedInventoryModel, BSTArrayHeapAllocator> LoadedModelsA;  // 30

public:
    uint8_t unknown048[0xF8];
};

// src: PDB 1.10.155 (bases; the size, 0x70)
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser
{
public:
    uint8_t unknown020[0x50];
};

// src: PDB 1.10.155 (base; the size, 0xE0)
class GameMenuBase : public IMenu
{
public:
    uint8_t unknown070[0x70];
};

// src: PDB 1.10.155 (base, member; the size, 0x340)
class WorkbenchMenuBase : public GameMenuBase
{
public:
    uint8_t unknown0E0[0x30];

protected:
    Inventory3DManager _3DModelManager;  // 110

public:
    uint8_t unknown250[0xF0];
};

// src: PC_PDB_2019 0x140b1f7c0, 0x140b1f640 (GetCurrent3DLoaded, GetCurrent3D); src: PDB 1.10.155 (base, members; the size,
// 0x810)
class ExamineMenu : public WorkbenchMenuBase
{
protected:
    virtual NiAVObject* GetCurrent3D() const;
    virtual bool GetCurrent3DLoaded() const;

public:
    uint8_t unknown340[0x208];

protected:
    BGSInventoryItem ModdedInventoryItem;  // 548

public:
    uint8_t unknown558[0x38];

private:
    BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits,
        BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits> > hattachPointSource3D;  // 590

public:
    uint8_t unknown598[0x278];
};

NiAVObject* ExamineMenu::GetCurrent3D() const
{
    NiAVObject* pCurrent3D = 0;
    const TESBoundObject* pBaseObject = ModdedInventoryItem.QObject();
    if (pBaseObject && pBaseObject->cFormType == 29)  // armor: its 3D is the attach-point source model
        pCurrent3D = BSResource::QAvailable(hattachPointSource3D) ? hattachPointSource3D->QData() : NiPointer<NiNode>();
    else
        pCurrent3D = _3DModelManager.GetModelAvailable() ? _3DModelManager.GetLastInventoryModel()->spModel : NiPointer<NiAVObject>();
    return pCurrent3D;
}
}   // namespace f4m_140b1f640
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
