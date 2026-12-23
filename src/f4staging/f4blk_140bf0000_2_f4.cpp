// src/f4staging/f4blk_140bf0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "Setting.h"
#include "TESForm.h"
#include <intrin.h>
#include <string.h>

// @f4 0x140bf28f0
namespace f4m_140bf28f0 {
namespace Scaleform {
namespace GFx {
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VT_TypeMask = 0x8f
    };
    class ObjectInterface {
    public:
        void ObjectRelease(Value *val, void *pobj);
        bool SetMember(void *pdata, const char *name, const Value &value, bool isdobj);
    };
    union ValueUnion {
        const char *pString;
        void *pData;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(const char *pstring) : pObjectInterface(0), Type(VT_String) { mValue.pString = pstring; }
    ~Value() {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = VT_Undefined;
    }
    Value &operator=(const char *pstring) {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = VT_String;
        mValue.pString = pstring;
        return *this;
    }
    ValueType GetType() const { return ValueType(Type & VT_TypeMask); }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return ((Type >> 6) & 1) != 0; }
    void ReleaseManagedValue() {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }
    bool SetMember(const char *name, const Value &value) {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    ObjectInterface *pObjectInterface;
    unsigned int Type;
    ValueUnion mValue;
    unsigned __int64 DataAux;
};
}
}
using Scaleform::GFx::Value;

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    unsigned int uiRefCount;
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount)); }
    void DecRefCount() {
        if ((_InterlockedDecrement(reinterpret_cast<long *>(&uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
    unsigned int QHandleIndex() const { return uiRefCount >> 11; }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    bool IsSpline() const;
    const char *GetDisplayFullName();
};
template <class T> class NiPointer {
public:
    T *m_pObject;
    NiPointer() : m_pObject(0) {}
    ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer &operator=(T *pObject) {
        T *pold = m_pObject;
        if (pold != pObject) {
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (pold)
                pold->DecRefCount();
        }
        return *this;
    }
    operator T *() const { return m_pObject; }
    T *operator->() const { return m_pObject; }
    T &operator*() const { return *m_pObject; }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    unsigned int iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
template <class Handle> class BSPointerHandleManager {
public:
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle,
                                NiPointer<T> &spSmartPointerOut);
};
// header template: resolves the handle, clears it when it is stale
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) {
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            spSmartPointerOut->QHandleIndex() != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut.m_pObject != 0;
}
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefHandleManager;

template <class T, class Allocator = BSTArrayHeapAllocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    unsigned int QSize() const { return size; }
};

class BGSConstructibleObject;
class TESFullName {
public:
    static const char *GetFullName(const TESForm *apObj);
};
namespace Workshop {
class WorkshopMenuNode {
public:
    TESForm *filterKeyword;
    WorkshopMenuNode *parent;
    BSTArray<WorkshopMenuNode *> children;
    BGSConstructibleObject *recipe;
    BGSConstructibleObject *sourceFormListRecipe;
    TESForm *form;
};
WorkshopMenuNode *GetSelectedWorkshopMenuNode(unsigned int auiRow, unsigned int &auiColumn);
bool ItemNeedsRepair(const TESObjectREFR *apItem);
bool GetPathTextToWorkshopMenuNode(char *pPath, const char *pDelimiter);
unsigned int GetBuildCount(const WorkshopMenuNode &arNode, unsigned int &arStoredCount);
const char *GetRecipeDisplayName(const BGSConstructibleObject &arRecipe);
}
namespace SplineUtils {
void GetEndPointsForSpline(const TESObjectREFR &arSpline, ObjectRefHandle &arhSplineAttachPoint0,
                           unsigned int &arLinkType0, ObjectRefHandle &arhSplineAttachPoint1,
                           unsigned int &arLinkType1);
}
int BSsprintf(char *apDest, unsigned __int64 auiSize, const char *apFormat, ...);

extern unsigned short DAT_1458df5dc;
extern ObjectRefHandle DAT_1458df96c;
extern SettingT<GameSettingCollection> sWireDisplayName;
extern SettingT<GameSettingCollection> sTo;
extern SettingT<GameSettingCollection> sMisc;

class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
    unsigned int refCount;
};
class InputEvent;
class BSInputEventUser {
public:
    virtual bool ShouldHandleEvent(const InputEvent *);
    bool enabled;
};
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
public:
    Value MenuObj;
};
class WorkshopMenu : public IMenu {
public:
    char menuData[0x3ee];
    bool bInEditMode;

    void UpdateDisplayName();
};

// src: PC_PDB_2019 0x140bf28f0
void WorkshopMenu::UpdateDisplayName() {
    unsigned int uicolumn = 0;
    Workshop::WorkshopMenuNode *pnode = Workshop::GetSelectedWorkshopMenuNode(DAT_1458df5dc, uicolumn);
    TESForm *pkeyword = pnode ? pnode->filterKeyword : 0;
    Value name;
    Value path;
    NiPointer<TESObjectREFR> spref;
    RefHandleManager::GetSmartPointer(DAT_1458df96c, spref);
    bool bneedsRepair = Workshop::ItemNeedsRepair(spref);
    char displayPath[260] = "\0";
    char delimeter[2] = ";";
    if (Workshop::GetPathTextToWorkshopMenuNode(displayPath, delimeter)) {
        path = displayPath;
        MenuObj.SetMember("displayPath", path);
    }
    if (pnode && pnode->children.QSize() > 0) {
        if (spref && spref->IsSpline()) {
            ObjectRefHandle hendpoint1;
            unsigned int linkType1 = 0;
            ObjectRefHandle hendpoint2;
            unsigned int linkType2 = 0;
            SplineUtils::GetEndPointsForSpline(*spref, hendpoint1, linkType1, hendpoint2, linkType2);
            NiPointer<TESObjectREFR> spendpoint1;
            RefHandleManager::GetSmartPointer(hendpoint1, spendpoint1);
            NiPointer<TESObjectREFR> spendpoint2;
            RefHandleManager::GetSmartPointer(hendpoint2, spendpoint2);
            TESObjectREFR *pfirst = spendpoint1;
            TESObjectREFR *psecond = spendpoint2;
            if (spendpoint1 && spendpoint2) {
                if (linkType1 == 1) {
                    pfirst = spendpoint2;
                    psecond = spendpoint1;
                }
                const char *pto = sTo.uValue.str;
                const char *pwire = sWireDisplayName.uValue.str;
                char buffer[512];
                BSsprintf(buffer, 512, "%s: %s %s %s", pwire, pfirst->GetDisplayFullName(), pto,
                          psecond->GetDisplayFullName());
                name = buffer;
            } else {
                name = spref->GetDisplayFullName();
            }
        } else {
            name = spref ? spref->GetDisplayFullName() : "";
        }
        MenuObj.SetMember("displayName", name);
    } else if ((pnode && !pnode->recipe && !bneedsRepair) || bInEditMode) {
        name = bInEditMode ? "" : (pkeyword ? TESFullName::GetFullName(pkeyword) : sMisc.uValue.str);
        MenuObj.SetMember("displayName", name);
    } else if (MenuObj.IsDisplayObject()) {
        char tmpName[260] = "/0";
        unsigned int storedCount = 0;
        unsigned int count = (pnode && pnode->recipe) ? Workshop::GetBuildCount(*pnode, storedCount) : 0;
        bool bhasName = pnode && ((pnode->recipe && Workshop::GetRecipeDisplayName(*pnode->recipe)) ||
                                  (pnode->form && TESFullName::GetFullName(pnode->form)));
        if (count && bhasName) {
            BSsprintf(tmpName, 260, "%s (%u)",
                      (pnode->form && TESFullName::GetFullName(pnode->form) &&
                       strlen(TESFullName::GetFullName(pnode->form)))
                          ? TESFullName::GetFullName(pnode->form)
                          : Workshop::GetRecipeDisplayName(*pnode->recipe),
                      count);
        } else if (spref) {
            strncpy_s(tmpName, 261, spref->GetDisplayFullName() ? spref->GetDisplayFullName() : "", 260);
        } else if (bhasName) {
            strncpy_s(tmpName, 261,
                      (pnode->form && TESFullName::GetFullName(pnode->form) &&
                       strlen(TESFullName::GetFullName(pnode->form)))
                          ? TESFullName::GetFullName(pnode->form)
                          : (pnode->recipe ? Workshop::GetRecipeDisplayName(*pnode->recipe) : ""),
                      260);
        }
        Value arg(tmpName);
        MenuObj.SetMember("displayName", arg);
    }
}
}   // namespace f4m_140bf28f0
