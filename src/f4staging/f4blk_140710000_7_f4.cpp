// src/f4staging/f4blk_140710000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140717de0
namespace f4m_140717de0 {
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: symbol map (BSHandleRefObject)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits count them)
    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

class TESFile;

class TESForm
{
public:
    virtual ~TESForm();
    virtual void vf01(); virtual void vf02(); virtual void vf03(); virtual void vf04(); virtual void vf05();
    virtual void vf06(); virtual void vf07(); virtual void vf08(); virtual void vf09(); virtual void vf0a();
    virtual void vf0b(); virtual void vf0c();
    // src: reasoned name (slot 13, sets change flags)
    virtual void AddChange(uint32_t aiChangeFlags);
    // src: reasoned name (slot 14, clears change flags)
    virtual void RemoveChange(uint32_t aiChangeFlags);

    uint8_t pad08[0x14 - 0x08];
    uint32_t iFormID;           // 14
    uint8_t pad18[0x20 - 0x18];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: symbol map (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefHandle();
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager;

// src: symbol map (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: PC_PDB_2019 (PackageTarget)
class PackageTarget
{
    friend class TESPackage;
    BSPointerHandle<TESObjectREFR> GetTargReference() const;
};

// src: symbol map (TESDataHandler)
class TESDataHandler
{
public:
    bool IsFormIDCreated(uint32_t aiFormID);
};
// src: reasoned name (the data handler singleton)
extern TESDataHandler* DAT_1458cf080;

// src: reasoned name (looks a reference up by handle, adding a reference)
inline NiPointer<TESObjectREFR> GetRefFromHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

class TESPackage : public TESForm
{
public:
    void SetNeverRun(TESObjectREFR* pref, bool abVal);

    uint32_t iPackFlags;                // 20
    uint8_t pad24[0x40 - 0x24];
    PackageTarget* pPackTarg;           // 40
};

// src: PC_PDB_2019 0x140717de0
void TESPackage::SetNeverRun(TESObjectREFR* pref, bool abVal)
{
    if (pPackTarg && GetRefFromHandle(pPackTarg->GetTargReference()) == pref) {
        if (abVal) {
            iPackFlags |= 0x8000;
            if (!DAT_1458cf080->IsFormIDCreated(iFormID))
                AddChange(0x80000000);
        } else {
            iPackFlags &= ~0x8000;
            if (!DAT_1458cf080->IsFormIDCreated(iFormID))
                RemoveChange(0x80000000);
        }
    }
}
}   // namespace f4m_140717de0
