#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "TESObjectREFR.h"
#include "Workshop_ContextData.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSPointerHandle.h"

class HandleManager;

// src: PC_PDB_2019 0x14000ab60 (GetSmartPointer, the non-const handle overload); src: PDB 1.10.155 (member, the default and copy constructors, the destructor, the assignment from a pointer, the dereference, getPtr, Acquire and Release)
template <class TObject>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject) { m_pObject = Acquire(arPtr.m_pObject); }
    ~NiPointer() { Release(m_pObject); }

    NiPointer& operator=(TObject* apObject)
    {
        if (m_pObject != apObject)
        {
            TObject* pOldObject = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOldObject);
        }
        return *this;
    }

    operator TObject*() const { return m_pObject; }
    TObject* operator->() const { return m_pObject; }
    TObject* getPtr() const { return m_pObject; }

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

// src: PDB 1.10.155 (the base)
template <class Manager>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arHandle)
    {
        Manager::GetSmartPointer(arHandle, *this);
    }
};

// src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5>>::Entry
struct HandleEntry
{
    unsigned int uiBits;
    BSHandleRefObject* pObject;
};
extern HandleEntry DAT_1438cd030[];

// src: PC_PDB_2019 0x14000ab60 and 0x14000ac90; visible template bodies from L0582.
template <class TObject, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<TObject, BSUntypedPointerHandle<21, 5> >& arHandle,
                                NiPointer<TObject>& arSmartPointer)
    {
        const unsigned int uiHandle = arHandle.iBits;
        if (uiHandle)
        {
            const unsigned int uiIndex = uiHandle & 0x1fffff;
            const unsigned int uiAge = uiHandle & 0x3e00000;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            arSmartPointer = static_cast<TObject*>(rEntry.pObject);
            if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3e00000) != uiAge
                || (arSmartPointer->m_uiRefCount >> 11) != uiIndex)
            {
                arHandle.iBits = 0;
                arSmartPointer = 0;
            }
        }
        else arSmartPointer = 0;
        return arSmartPointer != 0;
    }
    static bool GetSmartPointer(const BSPointerHandle<TObject, BSUntypedPointerHandle<21, 5> >& arHandle,
                                NiPointer<TObject>& arSmartPointer)
    {
        const unsigned int uiHandle = arHandle.iBits;
        if (uiHandle)
        {
            const unsigned int uiIndex = uiHandle & 0x1fffff;
            const unsigned int uiAge = uiHandle & 0x3e00000;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            arSmartPointer = static_cast<TObject*>(rEntry.pObject);
            if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3e00000) != uiAge
                || (arSmartPointer->m_uiRefCount >> 11) != uiIndex)
                arSmartPointer = 0;
        }
        else arSmartPointer = 0;
        return arSmartPointer != 0;
    }
};

// the handle of the item being moved
extern BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > DAT_1458dfe60;
// the workshop reference's handle
extern BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > DAT_1458dfdbc;

extern bool DAT_1458df5e6;
extern const float DAT_142c4b1f4;
extern float DAT_1458dfe40;
extern float DAT_1458dfe44;
extern float DAT_1458dfe48;
extern float DAT_1458dfee0;
extern float DAT_1458dfee4;
extern float DAT_1458e0928;
extern float DAT_1458e0934;

namespace Workshop
{
    bool IsLocationWithinBuildableArea(const TESObjectREFR& arRefr, const NiPoint3& arLocation);

    // src: PC_PDB_2019 0x14021ab90
    bool CheckFreeMovePosition(const ContextData& arContext)
    {
        bool bResult = true;
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spitem(DAT_1458dfe60);
        if (spitem.getPtr())
        {
        NiPoint3 rightVector = NiPoint3::UNIT_Z.UnitCross(arContext.LookDir);
        NiPoint3 upVector = !DAT_1458df5e6 ? rightVector.UnitCross(arContext.LookDir) : NiPoint3::UNIT_Z;
        NiPoint3 forwardVector = !DAT_1458df5e6 ? arContext.LookDir : rightVector.UnitCross(upVector);
        NiPoint3 loc = forwardVector * DAT_1458dfe44 + arContext.LookPos + rightVector * DAT_1458dfe40 + upVector * DAT_1458dfe48;
        const float fItemZ = spitem->data.Location.z;
        NiPoint3 workshopItemLoc = loc;
        const float fLowerZ = workshopItemLoc.z - DAT_1458dfee4;
        const float fItemLowerZ = fItemZ - DAT_1458dfee4;
        bool bValid = true;
        if (fLowerZ < fItemLowerZ)
        {
            if (DAT_1458e0928 > DAT_142c4b1f4)
            {
                if (DAT_1458dfee0 > 0.0f)
                {
                    if (DAT_1458e0934 > 0.0f)
                    {
                        if (fLowerZ <= DAT_1458e0928 &&
                            fLowerZ + DAT_1458dfee4 + DAT_1458dfee0 > DAT_1458e0928)
                            bValid = true;
                        else
                            bValid = false;
                    }
                    else
                    {
                        bValid = true;
                    }
                }
                else
                {
                    bValid = fLowerZ >= DAT_1458e0928;
                }
            }
        }

        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spworkshopRef(DAT_1458dfdbc);
        bResult = bValid && spworkshopRef.getPtr() && IsLocationWithinBuildableArea(*spworkshopRef, workshopItemLoc);

        }
        return bResult;
    }
}
