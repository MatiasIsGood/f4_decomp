// src/f4staging/f4blk_140bf0000_3_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include <algorithm>
#include <intrin.h>
#include <string.h>

// @f4 0x140bf3d80
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140bf3d80 {
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

template <int tiIndexBits, int tiAgeBits>
class BSUntypedPointerHandle
{
public:
    unsigned int uiBits;
};

template <class T>
class NiPointer;

template <class T, class THandle>
class BSPointerHandle : public THandle
{
public:
    NiPointer<T> get() const;
};

class Component;
class Keyword;
class ValueInfo;
class Inventory;
class Recipe;
class TESObjectREFR;

class TESForm
{
public:
    virtual ~TESForm();
    void SetTemporary();
    static TESForm* GetFormByNumericID(unsigned int auiFormID);

    void* pSourceFiles;         // 0x08
    uint32_t uiFormFlags;       // 0x10
    uint32_t uiFormID;          // 0x14
    uint16_t uiInGameFlags;     // 0x18
    uint8_t cFormType;          // 0x1A
};

// Counts references in the low bits of a word it shares with the handle index.
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long iRefCount;    // 0x08
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&iRefCount); }
    unsigned int GetHandleIndex() const { return static_cast<unsigned int>(iRefCount) >> 11; }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&iRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const Keyword* apKeyword, const void* apInstanceData) const;
};

class ActorValue;

class ActorValueOwner
{
public:
    inline float QValue(const ValueInfo* ActorValue::* apInfo) const;
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ValueInfo& arInfo) const;
};

template <int N>
class ReferenceInterface
{
public:
    virtual ~ReferenceInterface();
};

class TESObjectREFR : public TESForm, public BSHandleRefObject, public ReferenceInterface<0>, public ReferenceInterface<1>,
    public ReferenceInterface<2>, public ReferenceInterface<3>, public IKeywordFormBase
{
public:
    TESObjectREFR();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void Reserved3();
    virtual void Reserved4();
    virtual void Reserved5();
    virtual void Reserved6();
    virtual void Reserved7();
    virtual void Reserved8();
    virtual void Reserved9();
    virtual void Reserved10();
    virtual void Reserved11();
    virtual void Reserved12();
    virtual void Reserved13();
    virtual void Reserved14();
    virtual void Reserved15();
    virtual void Reserved16();
    virtual void Reserved17();
    virtual void Reserved18();
    virtual void Reserved19();
    virtual void Reserved20();
    virtual void Reserved21();
    virtual void Reserved22();
    virtual void Reserved23();
    virtual void Reserved24();
    virtual void Reserved25();
    virtual void Reserved26();
    virtual void Reserved27();
    virtual void Reserved28();
    virtual void Reserved29();
    virtual void Reserved30();
    virtual void Reserved31();
    virtual void Reserved32();
    virtual void Reserved33();
    virtual void Reserved34();
    virtual void Reserved35();
    virtual void Reserved36();
    virtual void Reserved37();
    virtual void Reserved38();
    virtual void Reserved39();
    virtual void Reserved40();
    virtual void Reserved41();
    virtual void Reserved42();
    virtual void Reserved43();
    virtual void Reserved44();
    virtual void Reserved45();
    virtual void Reserved46();
    virtual void Reserved47();
    virtual void Reserved48();
    virtual void Reserved49();
    virtual void Reserved50();
    virtual void Reserved51();
    virtual void Reserved52();
    virtual void Reserved53();
    virtual void Reserved54();
    virtual void Reserved55();
    virtual void Reserved56();
    virtual void Reserved57();
    virtual void Reserved58();
    virtual void Reserved59();
    virtual void Reserved60();
    virtual void Reserved61();
    virtual void Reserved62();
    virtual void Reserved63();
    virtual void Reserved64();
    virtual void Reserved65();
    virtual void Reserved66();
    virtual void Reserved67();
    virtual void Reserved68();
    virtual void Reserved69();
    virtual void Reserved70();
    virtual void Reserved71();
    virtual void Reserved72();
    virtual void Reserved73();
    virtual void Reserved74();
    virtual void Reserved75();
    virtual void Reserved76();
    virtual void Reserved77();
    virtual void Reserved78();
    virtual void Reserved79();
    virtual void Reserved80();
    virtual void Reserved81();
    virtual void Reserved82();
    virtual void Reserved83();
    virtual void Reserved84();
    virtual void Reserved85();
    virtual void Reserved86();
    virtual void Reserved87();
    virtual void Reserved88();
    virtual void Reserved89();
    virtual void Reserved90();
    virtual void Reserved91();
    virtual void Reserved92();
    virtual void Reserved93();
    virtual void Reserved94();
    virtual void Reserved95();
    virtual void Reserved96();
    virtual void Reserved97();
    virtual void Reserved98();
    virtual void Reserved99();
    virtual void Reserved100();
    virtual void Reserved101();
    virtual void Reserved102();
    virtual void Reserved103();
    virtual void Reserved104();
    virtual void Reserved105();
    virtual void Reserved106();
    virtual void Reserved107();
    virtual void Reserved108();
    virtual void Reserved109();
    virtual void Reserved110();
    virtual void Reserved111();
    virtual void Reserved112();
    virtual void Reserved113();
    virtual void Reserved114();
    virtual void Reserved115();
    virtual void Reserved116();
    virtual void Reserved117();
    virtual void Reserved118();
    virtual void Reserved119();
    virtual void Reserved120();
    virtual void Reserved121();
    virtual void Reserved122();
    virtual void Reserved123();
    virtual void Reserved124();
    virtual void Reserved125();
    virtual void Reserved126();
    virtual void Reserved127();
    virtual void Reserved128();
    virtual void Reserved129();
    virtual void Reserved130();
    virtual void Reserved131();
    virtual void Reserved132();
    virtual void Reserved133();
    virtual void Reserved134();
    virtual void Reserved135();
    virtual void Reserved136();
    virtual void Reserved137();
    virtual void Reserved138();
    virtual void Reserved139();
    virtual void Reserved140();
    virtual void Reserved141();
    virtual void Reserved142();
    virtual void Reserved143();
    virtual void Reserved144();
    virtual void Reserved145();
    virtual void Reserved146();
    virtual void Reserved147();
    virtual void Reserved148();
    virtual void Reserved149();
    virtual void Reserved150();
    virtual void Reserved151();
    virtual void Reserved152();
    virtual void Reserved153();
    virtual void Reserved154();
    virtual void Reserved155();
    virtual void Reserved156();
    virtual void Reserved157();
    virtual void Reserved158();
    virtual void Reserved159();
    virtual void Reserved160();
    virtual void Reserved161();
    virtual void Reserved162();
    virtual void Reserved163();
    virtual void Reserved164();
    virtual void Reserved165();
    virtual void Reserved166();
    virtual void Reserved167();
    virtual void Reserved168();
    virtual void Reserved169();
    virtual void SetObjectReference(TESForm* apObject);
    virtual void Reserved171();
    virtual void Reserved172();
    virtual void Reserved173();
    virtual void Reserved174();
    virtual void Reserved175();
    virtual void Reserved176();
    virtual void Reserved177();
    virtual void Reserved178();
    virtual void Reserved179();
    virtual void Reserved180();
    virtual void Reserved181();
    virtual void Reserved182();
    virtual void Reserved183();
    virtual void Reserved184();
    virtual void Reserved185();
    virtual void Reserved186();
    virtual void Reserved187();
    virtual void Reserved188();
    virtual void Reserved189();
    virtual void Reserved190();
    virtual void Reserved191();
    virtual bool IsDead(bool abEssential) const;

    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(0x110, 16, true); }
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, true); }

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
    bool IsSpline() const;
    unsigned int GetInventoryObjectCount(const Component* apItem) const;
    unsigned int GetComponentItemCount(Component* apComponent, bool abIncludeItems) const;
    const char* GetDisplayFullName();

    ActorValueOwner kActorValues;     // 0x58
    uint64_t uiState[20];             // 0x60
    Inventory* pExtra;                // 0x100
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) { }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    NiPointer& operator=(const NiPointer& arOther) { return Assign(arOther.m_pObject); }
    NiPointer& operator=(T* apObject) { return Assign(apObject); }
    NiPointer& Assign(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager;

// One slot of the handle table: the age and in-use bits of its handle, and the object.
struct HandleEntry
{
    enum { INDEX_MASK = 0x1FFFFF, AGE_MASK = 0x3E00000, IN_USE = 0x4000000 };

    unsigned int uiBits;             // 0x0
    BSHandleRefObject* pObject;      // 0x8
};
extern HandleEntry DAT_1438cd030[];

template <class T, class TManager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arspObject)
    {
        const unsigned int uiBits = arHandle.uiBits;
        if (uiBits != 0)
        {
            const unsigned int uiIndex = uiBits & HandleEntry::INDEX_MASK;
            const unsigned int uiAge = uiBits & HandleEntry::AGE_MASK;
            const HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            arspObject = static_cast<T*>(rEntry.pObject);
            if (!(rEntry.uiBits & HandleEntry::IN_USE) || (rEntry.uiBits & HandleEntry::AGE_MASK) != uiAge
                || arspObject.m_pObject->GetHandleIndex() != uiIndex)
            {
                arHandle.uiBits = 0;
                arspObject = 0;
            }
        }
        else
        {
            arspObject = 0;
        }
        return arspObject.m_pObject != 0;
    }

    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arspObject);
    static void Destroy(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle);
};

template <class T, class THandle>
inline NiPointer<T> BSPointerHandle<T, THandle>::get() const
{
    NiPointer<T> spObject;
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(*this, spObject);
    return spObject;
}

namespace Scaleform
{
namespace GFx
{
class Value
{
public:
    enum ValueType { VT_Undefined = 0, VT_Boolean = 2, VT_Int = 3, VT_UInt = 4, VT_Number = 5, VT_String = 6, VT_Array = 9,
        VT_DisplayObject = 10, VTC_ManagedBit = 0x40, VTC_TypeMask = 0x8F };

    class ObjectInterface
    {
    public:
        bool GetMember(void* apData, const char* apName, Value* apValue, bool abDisplayObject) const;
        bool SetMember(void* apData, const char* apName, const Value& arValue, bool abDisplayObject);
        bool Invoke(void* apData, Value* apResult, const char* apName, const Value* apArguments, size_t auiCount, bool abDisplayObject);
        bool RemoveElements(void* apData, unsigned int auiIndex, int aiCount);
        bool PushBack(void* apData, const Value& arValue);
        void ObjectRelease(Value* apValue, void* apData);
    };

    Value() : pObjectInterface(0), eType(VT_Undefined) { }
    Value(bool abValue) : pObjectInterface(0), eType(VT_Boolean) { mValue.bValue = abValue; }
    Value(unsigned int auiValue) : pObjectInterface(0), eType(VT_UInt) { mValue.uiValue = auiValue; }
    Value(double adValue) : pObjectInterface(0), eType(VT_Number) { mValue.dValue = adValue; }
    Value(const char* apValue) : pObjectInterface(0), eType(VT_String) { mValue.pString = apValue; }
    ~Value()
    {
        if (IsManaged())
        {
            pObjectInterface->ObjectRelease(this, mValue.pData);
            pObjectInterface = 0;
        }
        eType = VT_Undefined;
    }

    bool IsManaged() const { return (static_cast<unsigned char>(eType >> 6) & 1) != 0; }
    bool IsArray() const { return (eType & VTC_TypeMask) == VT_Array; }
    bool IsDisplayObject() const { return (eType & VTC_TypeMask) == VT_DisplayObject; }
    void ChangeType(ValueType aeType)
    {
        if (IsManaged())
        {
            pObjectInterface->ObjectRelease(this, mValue.pData);
            pObjectInterface = 0;
        }
        eType = aeType;
    }
    void SetString(const char* apValue)
    {
        ChangeType(VT_String);
        mValue.pString = apValue;
    }
    bool GetMember(const char* apName, Value* apValue) const { return pObjectInterface->GetMember(mValue.pData, apName, apValue, IsDisplayObject()); }
    bool SetMember(const char* apName, const Value& arValue) { return pObjectInterface->SetMember(mValue.pData, apName, arValue, IsDisplayObject()); }
    bool Invoke(const char* apName) { return pObjectInterface->Invoke(mValue.pData, 0, apName, 0, 0, IsDisplayObject()); }
    bool PushBack(const Value& arValue) { return pObjectInterface->PushBack(mValue.pData, arValue); }
    bool ClearElements() { return pObjectInterface->RemoveElements(mValue.pData, 0, -1); }

    ObjectInterface* pObjectInterface;    // 0x00
    unsigned int eType;                   // 0x08
    union
    {
        void* pData;
        bool bValue;
        unsigned int uiValue;
        double dValue;
        const char* pString;
    } mValue;                             // 0x10
    void* pDataAux;                       // 0x18
};

class Movie
{
public:
    void CreateArray(Value* apValue);
};
}
}

using Scaleform::GFx::Value;

class BGSPerk;
class TESDescription;
class Component;

class BSString
{
public:
    BSString() : pString(0), sLen(0), sMaxLen(0) { }
    ~BSString()
    {
        char* pOld = pString;
        if (pOld)
        {
            MemoryManager::Instance().Deallocate(pOld, false);
            pString = 0;
        }
    }
    const char* QString() const { return pString ? pString : ""; }

    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

class TESDescription
{
public:
    void Get(BSString* apString, TESForm* apParent);

    uint64_t uiState[3];
};

template <class T, class TAllocator>
class BSTArray : public TAllocator, public BSTArrayBase
{
public:
    const T* begin() const { return size == 0 ? 0 : static_cast<const T*>(this->data); }
    const T* end() const { return size == 0 ? 0 : static_cast<const T*>(this->data) + size; }
};

// Iterator bookkeeping shared by the engine's containers (it has a destructor of its own).
class BSTIteratorBase
{
public:
    ~BSTIteratorBase() { }
};

template <class T>
class BSTArrayIterator : public BSTIteratorBase
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) { }
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    BSScrapArray() { }
    ~BSScrapArray()
    {
        if (QBuffer())
        {
            Deallocate();
            size = 0;
        }
    }
    typedef BSTArrayIterator<T> iterator;
    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }
};

struct RequiredItem
{
    Component* pComponent;
    unsigned int uiCount;
};

class BGSConstructibleObject
{
public:
    uint64_t uiForm[7];                                             // 0x00
    TESDescription kDescription;                                    // 0x38
    BSTArray<RequiredItem, BSTArrayHeapAllocator>* pRequiredItems;  // 0x50
};

class Actor;
namespace Workshop
{
enum AssignmentCategory : signed char { AC_NONE };

class WorkshopMenuNode
{
public:
    Keyword* pFilterKeyword;                                        // 0x00
    WorkshopMenuNode* pParent;                                      // 0x08
    BSTArray<WorkshopMenuNode*, BSTArrayHeapAllocator> ChildrenA;   // 0x10
    BGSConstructibleObject* pRecipe;                                // 0x28
    void* pEntryData;                                               // 0x30
    TESForm* pForm;                                                 // 0x38
};

WorkshopMenuNode* GetSelectedWorkshopMenuNode(unsigned int auiRow, unsigned int& aruiColumn);
BGSConstructibleObject* GetRecipe(const TESObjectREFR& arRef);
bool IsWorkshopItem(const TESObjectREFR& arRef);
bool IsReferenceWithinBuildableArea(const TESObjectREFR& arWorkshop, const TESObjectREFR& arRef);
bool WorkshopCanScrapRef(const TESObjectREFR& arRef, bool abSilent);
bool QNewItemMode();
bool ItemNeedsRepair(const TESObjectREFR* apRef);
BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QSharedWorkshopContainer();
const Actor* IsTurret(const TESObjectREFR* apRef);
bool IsMannequin(const TESObjectREFR* apRef);
AssignmentCategory GetAssignmentCategoryForActor(TESObjectREFR& arRef);
bool IsPowered(TESObjectREFR& arRef);
}

namespace PowerUtils
{
bool ItemCanBePowered(const TESObjectREFR& arRef);
bool ItemInterruptsPower(TESObjectREFR& arRef);
}
int FUN_1401fc2e0(TESObjectREFR* apRef);
void* FUN_14008b090(const Inventory* apExtra);

class BSGFxShaderFXTarget
{
public:
    void SetToHUDColor(bool abWarning);
};

class ActorValue
{
public:
    static ActorValue& QInstance();

    uint64_t uiState[104];
    const ValueInfo* pPowerGenerated;     // 0x340
    void* pUnused348;
    const ValueInfo* pPowerRequired;      // 0x350
    const ValueInfo* pFood;               // 0x358
    const ValueInfo* pWater;              // 0x360
    const ValueInfo* pSafety;             // 0x368
    uint64_t uiState370[20];
    const ValueInfo* pLogicValue;         // 0x410
};
ActorValue& FUN_14006b1f0();

static_assert(sizeof(TESObjectREFR) == 0x108, "TESObjectREFR");

class WorkshopMenu
{
public:
    struct FXWorkshopMenu
    {
        uint64_t uiState[51];
        BSGFxShaderFXTarget* pSafetyIcon;      // 0x198
        BSGFxShaderFXTarget* pFirstIcon;       // 0x1A0
        BSGFxShaderFXTarget* pSecondIcon;      // 0x1A8
        BSGFxShaderFXTarget* pAssignedIcon;    // 0x1B0
    };

    void UpdateDisplayName();

protected:
    void UpdateRequirements(bool abStringingWire);

public:
    uint64_t uiState[4];                 // 0x000
    Value MenuObj;                       // 0x020
    Scaleform::GFx::Movie* pMovie;       // 0x040
    uint64_t uiState48[126];             // 0x048
    FXWorkshopMenu* pWorkshopMenuBase;   // 0x438
};

enum ItemCardType { ICT_BUILD, ICT_REPAIR, ICT_COMPONENTS, ICT_SCRAP, ICT_LOGIC_GATE, ICT_COUNT };

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

namespace SplineUtils
{
void GetEndPointsForSpline(const TESObjectREFR& arSpline, ObjectRefHandle& arStart, int& ariStartIndex, ObjectRefHandle& arEnd, int& ariEndIndex);
}
namespace UIUtils { void CreateManagedString(Scaleform::GFx::Movie& arMovie, Value* apValue, const char* apString); }
int FormatTextBuffer(char* apBuffer, size_t auiSize, const char* apFormat, ...);
void FUN_1420ff480(Scaleform::GFx::Movie* apMovie, Value* apValue, const char* apClass, const Value* apArguments, unsigned int auiCount);
extern const char* DAT_1436dbb70;    // "Input"
extern const char* DAT_1436dbb88;    // "Output"

// The reference at the other end of a wire attached to a logic gate.
inline NiPointer<TESObjectREFR> QWireEnd(const TESObjectREFR& arWire, TESObjectREFR& arGate)
{
    ObjectRefHandle hStart, hEnd;
    hStart.uiBits = 0;
    hEnd.uiBits = 0;
    int iStartIndex = 0;
    int iEndIndex = 0;
    SplineUtils::GetEndPointsForSpline(arWire, hStart, iStartIndex, hEnd, iEndIndex);
    NiPointer<TESObjectREFR> spOther;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hStart.uiBits != arGate.GetHandle().uiBits ? hStart : hEnd, spOther);
    return spOther;
}

// Adds a card entry for every input wire of the gate.
struct LogicGateItems
{
    int operator()(ObjectRefHandle& arWire, unsigned int auiConnectionType) const;

    NiPointer<TESObjectREFR>* pspRef;
    WorkshopMenu* pMenu;
    Value* pEntryList;
};

// Adds a card entry for every output wire of the gate; the first one shows the gate's output.
struct LogicGateCosts
{
    int operator()(ObjectRefHandle& arWire, unsigned int auiConnectionType) const;

    NiPointer<TESObjectREFR>* pspRef;
    WorkshopMenu* pMenu;
    bool* pbEnough;
    float* pfOutput;
    Value* pEntryList;
};

inline int LogicGateItems::operator()(ObjectRefHandle& arWire, unsigned int auiConnectionType) const
{
    if (auiConnectionType == 1)
    {
        NiPointer<TESObjectREFR> spWire;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(arWire, spWire);
        if (spWire && spWire->IsSpline())
        {
            NiPointer<TESObjectREFR> spOther(QWireEnd(*spWire, **pspRef));
            if (spOther)
            {
                char acText[260] = "  ";
                Value kText;
                Value kEntry;
                FUN_1420ff480(pMenu->pMovie, &kEntry, 0, 0, 0);
                strcpy_s(acText, sizeof(acText), spOther->GetDisplayFullName());
                UIUtils::CreateManagedString(*pMenu->pMovie, &kText, acText);
                kEntry.SetMember("text", kText);
                const bool bOn = Workshop::IsPowered(*spOther) && !PowerUtils::ItemInterruptsPower(*spOther);
                FormatTextBuffer(acText, sizeof(acText), "%s: %s", DAT_1436dbb70, bOn ? "1" : "0");
                UIUtils::CreateManagedString(*pMenu->pMovie, &kText, acText);
                kEntry.SetMember("counts", kText);
                pEntryList->PushBack(kEntry);
            }
        }
    }
    return 1;
}

inline int LogicGateCosts::operator()(ObjectRefHandle& arWire, unsigned int auiConnectionType) const
{
    if (auiConnectionType == 2)
    {
        NiPointer<TESObjectREFR> spWire;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(arWire, spWire);
        if (spWire && spWire->IsSpline())
        {
            NiPointer<TESObjectREFR> spOther(QWireEnd(*spWire, **pspRef));
            if (spOther)
            {
                char acText[260] = "  ";
                Value kText;
                Value kEntry;
                FUN_1420ff480(pMenu->pMovie, &kEntry, 0, 0, 0);
                strcpy_s(acText, sizeof(acText), spOther->GetDisplayFullName());
                UIUtils::CreateManagedString(*pMenu->pMovie, &kText, acText);
                kEntry.SetMember("text", kText);
                if (*pbEnough)
                {
                    *pbEnough = false;
                    FormatTextBuffer(acText, sizeof(acText), "%s: %s", DAT_1436dbb88, *pfOutput > 0.0f ? "1" : "0");
                    UIUtils::CreateManagedString(*pMenu->pMovie, &kText, acText);
                    kEntry.SetMember("counts", kText);
                }
                pEntryList->PushBack(kEntry);
            }
        }
    }
    return 1;
}

struct RequirementVisitor
{
    bool* pbScrappable;
    WorkshopMenu* pMenu;
    NiPointer<TESObjectREFR>* pspContainer;
    bool* pbDestroyed;
    NiPointer<TESObjectREFR>* pspRef;
    ItemCardType* peCardType;
    Value* pEntryList;
};
struct PerkVisitor { WorkshopMenu* pMenu; Value* pPerks; };

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;     // 0x0
    volatile unsigned int uiLock;    // 0x4
};

// A wire attached to a reference, and which of its connections it uses.
struct PowerConnection
{
    unsigned int uiWireID;
    unsigned int uiType;
};

class BSExtraData
{
public:
    virtual ~BSExtraData();

    BSExtraData* pNext;    // 0x08
    uint64_t uiType;       // 0x10
};

class ExtraPowerLinks : public BSExtraData
{
public:
    enum { EXTRA_TYPE = 0xD0 };

    BSTArray<PowerConnection, BSTArrayHeapAllocator> LinksA;    // 0x18
};

class BaseExtraList
{
public:
    BSExtraData* GetExtraData(unsigned char aucType) const;

    uint64_t uiState[3];
};

extern ObjectRefHandle DAT_1438cce04;    // the null handle

// The extra data of a reference.
class Inventory
{
public:
    template <class TVisitor>
    __forceinline void ForEachPowerLink(const TVisitor& arVisitor) const
    {
        kLock.LockForRead();
        const ExtraPowerLinks* pLinks = static_cast<const ExtraPowerLinks*>(kList.GetExtraData(ExtraPowerLinks::EXTRA_TYPE));
        kLock.UnlockRead();
        if (pLinks)
        {
            for (const PowerConnection *pLink = pLinks->LinksA.begin(), *pEnd = pLinks->LinksA.end(); pLink != pEnd; ++pLink)
            {
                TESObjectREFR* pWire = static_cast<TESObjectREFR*>(TESForm::GetFormByNumericID(pLink->uiWireID));
                ObjectRefHandle hWire = pWire ? pWire->GetHandle() : DAT_1438cce04;
                if (arVisitor(hWire, pLink->uiType) != 1)
                    break;
            }
        }
    }
    void FUN_140bfd180(const LogicGateItems& arVisitor) const { ForEachPowerLink(arVisitor); }
    void FUN_140bfd0b0(const LogicGateCosts& arVisitor) const { ForEachPowerLink(arVisitor); }

    uint64_t uiRefCount;               // 0x00
    BaseExtraList kList;               // 0x08
    mutable BSReadWriteLock kLock;     // 0x20
};
int FUN_140bf9040(const PerkVisitor* apVisitor, BGSPerk* apPerk);
// A crafting component, or an item a recipe asks for.
class Component
{
public:
    virtual ~Component();
    virtual void ReservedForm1();
    virtual void ReservedForm2();
    virtual void ReservedForm3();
    virtual void ReservedForm4();
    virtual void ReservedForm5();
    virtual void ReservedForm6();
    virtual void ReservedForm7();
    virtual void ReservedForm8();
    virtual void ReservedForm9();
    virtual void ReservedForm10();
    virtual void ReservedForm11();
    virtual void ReservedForm12();
    virtual void ReservedForm13();
    virtual void ReservedForm14();
    virtual void ReservedForm15();
    virtual void ReservedForm16();
    virtual void ReservedForm17();
    virtual void ReservedForm18();
    virtual void ReservedForm19();
    virtual void ReservedForm20();
    virtual void ReservedForm21();
    virtual void ReservedForm22();
    virtual void ReservedForm23();
    virtual void ReservedForm24();
    virtual void ReservedForm25();
    virtual void ReservedForm26();
    virtual void ReservedForm27();
    virtual void ReservedForm28();
    virtual void ReservedForm29();
    virtual void ReservedForm30();
    virtual void ReservedForm31();
    virtual void ReservedForm32();
    virtual void ReservedForm33();
    virtual void ReservedForm34();
    virtual void ReservedForm35();
    virtual void ReservedForm36();
    virtual void ReservedForm37();
    virtual void ReservedForm38();
    virtual void ReservedForm39();
    virtual void ReservedForm40();
    virtual void ReservedForm41();
    virtual void ReservedForm42();
    virtual void ReservedForm43();
    virtual void ReservedForm44();
    virtual void ReservedForm45();
    virtual bool IsInventoryObject() const;

    uint64_t uiForm[2];         // 0x08
    uint16_t uiInGameFlags;     // 0x18
    uint8_t cFormType;          // 0x1A
    uint64_t uiState[15];       // 0x20
    void* pScrapItem;           // 0x98
};

namespace Workshop
{
bool FreeBuild();
unsigned int AdjustScrapComponentCount(const TESObjectREFR& arRef, const Component& arComponent, unsigned int auiCount);
}
bool FUN_140ea3ba0();
unsigned int GetWorkshopComponentCount(bool abRepair, unsigned int auiCount);
const char* FUN_1401599b0(const Component* apForm);
class FavoritesManager
{
public:
    bool IsComponentFavorite(const Component* apComponent) const;
};
extern FavoritesManager* DAT_145a5fc90;
extern const char* DAT_143732398;    // the suffix for thousands

// Adds one required (or scrapped) item to the card: its name and how many of it the workshop has.
inline unsigned int FUN_140bf8c50(const RequirementVisitor* apVisitor, Component* apComponent, unsigned int auiCount)
{
    enum { COLOR_ENOUGH = 0xFFFFFF, COLOR_MISSING = 0x888888, FORM_COMPONENT = 8, MAX_NEEDED = 99999, MAX_OWNED = 999999 };

    if (apComponent && auiCount && !(*apVisitor->pbScrappable && apComponent->cFormType == FORM_COMPONENT && !apComponent->pScrapItem))
    {
        Value kEntry;
        FUN_1420ff480(apVisitor->pMenu->pMovie, &kEntry, 0, 0, 0);

        unsigned int uiOwned = 0;
        if (FUN_140ea3ba0() || Workshop::FreeBuild())
        {
            uiOwned = 999;
        }
        else if (*apVisitor->pspContainer)
        {
            if (apComponent->IsInventoryObject())
                uiOwned = (*apVisitor->pspContainer)->GetInventoryObjectCount(apComponent);
            if (apComponent->cFormType == FORM_COMPONENT)
                uiOwned += (*apVisitor->pspContainer)->GetComponentItemCount(apComponent, true);
        }

        unsigned int uiNeeded = auiCount;
        if (*apVisitor->pbDestroyed)
            uiNeeded = GetWorkshopComponentCount(true, auiCount);
        else if (*apVisitor->pbScrappable)
            uiNeeded = Workshop::AdjustScrapComponentCount(**apVisitor->pspRef, *apComponent, auiCount);

        if (*apVisitor->peCardType != ICT_SCRAP)
        {
            char acText[260] = "  ";
            Value kText;
            const unsigned int uiNameColor = *apVisitor->pbScrappable || uiOwned >= uiNeeded ? COLOR_ENOUGH : COLOR_MISSING;
            FormatTextBuffer(acText, sizeof(acText), "<font color='#%.6X'>%s</font>", uiNameColor, FUN_1401599b0(apComponent));
            UIUtils::CreateManagedString(*apVisitor->pMenu->pMovie, &kText, acText);
            kEntry.SetMember("text", kText);
            kEntry.SetMember("taggedForSearch", DAT_145a5fc90->IsComponentFavorite(apComponent));

            if (uiNeeded > MAX_NEEDED)
                uiNeeded = MAX_NEEDED;
            if (uiOwned > MAX_OWNED)
                uiOwned = MAX_OWNED;
            const unsigned int uiCountColor = uiOwned < uiNeeded ? COLOR_MISSING : COLOR_ENOUGH;
            if (*apVisitor->pbScrappable)
                FormatTextBuffer(acText, sizeof(acText), "<font color='#%.6X'>%u</font>", COLOR_ENOUGH, uiNeeded);
            else if (uiOwned < 10000)
                FormatTextBuffer(acText, sizeof(acText), "<font color='#%.6X'>%u/%u</font>", uiCountColor, uiOwned, uiNeeded);
            else
                FormatTextBuffer(acText, sizeof(acText), "<font color='#%.6X'>%u%s/%u</font>", uiCountColor, uiOwned / 1000, DAT_143732398, uiNeeded);
            UIUtils::CreateManagedString(*apVisitor->pMenu->pMovie, &kText, acText);
            kEntry.SetMember("counts", kText);
            apVisitor->pEntryList->PushBack(kEntry);
        }
    }
    return 1;
}

namespace nsWorkshopMenu { void CollectPerksFromRecipe(const BGSConstructibleObject& arRecipe, BSScrapArray<BGSPerk*>& arPerks); }
void FUN_1420ff480(Scaleform::GFx::Movie* apMovie, Value* apValue, const char* apClass, const Value* apArguments, unsigned int auiCount);

struct MessageSetting { void* pVtable; const char* pText; };
extern MessageSetting* DAT_143783470[ICT_COUNT];
extern const char* DAT_1437834b0[];
extern BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > DAT_1458df96c;
extern BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > DAT_1458dfdbc;
extern unsigned short DAT_1458df5dc;
extern Workshop::WorkshopMenuNode DAT_1458e08a0;
extern const Keyword* DAT_1459d72a8;
extern const ValueInfo* DAT_1459dc718;

inline TESObjectREFR* AsActor(TESObjectREFR* apRef) { return apRef->cFormType == 0x41 ? apRef : 0; }
inline const char* QCardText(ItemCardType aeType) { return aeType < ICT_COUNT ? DAT_143783470[static_cast<unsigned int>(aeType)]->pText : ""; }

inline const ValueInfo& QInfo(const ValueInfo* ActorValue::* apInfo)
{
    return *(FUN_14006b1f0().*apInfo);
}

inline float ActorValueOwner::QValue(const ValueInfo* ActorValue::* apInfo) const
{
    const ValueInfo& rInfo = *(FUN_14006b1f0().*apInfo);
    return GetActorValue(rInfo);
}

inline float QActorValue(const TESObjectREFR& arRef, const ValueInfo* ActorValue::* apInfo)
{
    const ValueInfo& rInfo = *(FUN_14006b1f0().*apInfo);
    return arRef.kActorValues.GetActorValue(rInfo);
}

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefHandleManager;

// src: PC_PDB_2019 0x140bf3d80
inline bool HasAssignedWorker(const TESObjectREFR& arRef)
{
    const Inventory* const pextra = arRef.pExtra;
    return FUN_14008b090(pextra) != 0;
}

void WorkshopMenu::UpdateRequirements(bool abStringingWire)
{
    ItemCardType cardType = ICT_BUILD;
    Value entryList;
    MenuObj.GetMember("requirements", &entryList);
    if (entryList.IsArray())
        entryList.ClearElements();

    unsigned int uicolumn = 0;
    NiPointer<TESObjectREFR> spref;
    RefHandleManager::GetSmartPointer(DAT_1458df96c, spref);
    Workshop::WorkshopMenuNode* pNode = abStringingWire ? &DAT_1458e08a0 : Workshop::GetSelectedWorkshopMenuNode(DAT_1458df5dc, uicolumn);
    BGSConstructibleObject* pRefRecipe = spref ? Workshop::GetRecipe(*spref) : 0;
    BGSConstructibleObject* pRecipe = !spref || (pNode->pRecipe && pNode->pRecipe == pRefRecipe) ? pNode->pRecipe : 0;

    NiPointer<TESObjectREFR> spworkshop;
    RefHandleManager::GetSmartPointer(DAT_1458dfdbc, spworkshop);

    bool scrappable = false;
    if (spref && Workshop::IsWorkshopItem(*spref) && FUN_1401fc2e0(spref))
    {
        cardType = ICT_LOGIC_GATE;
    }
    else if (!pRecipe && spref)
    {
        scrappable = Workshop::IsReferenceWithinBuildableArea(*spworkshop, *spref) && Workshop::WorkshopCanScrapRef(*spref, false)
            && !Workshop::QNewItemMode();
        if (scrappable)
            cardType = ICT_SCRAP;
    }

    bool bdestroyed = spref && !AsActor(spref) && Workshop::ItemNeedsRepair(spref);
    if (bdestroyed)
        cardType = ICT_REPAIR;

    if (cardType == ICT_LOGIC_GATE)
    {
        LogicGateItems kItems = { &spref, this, &entryList };
        spref->pExtra->FUN_140bfd180(kItems);

        bool bEnough = true;
        float output = spref->kActorValues.QValue(&ActorValue::pLogicValue);
        LogicGateCosts kCosts = { &spref, this, &bEnough, &output, &entryList };
        spref->pExtra->FUN_140bfd0b0(kCosts);

        MenuObj.SetMember("requirements", entryList);
        MenuObj.SetMember("requirementsText", QCardText(cardType));
        UpdateDisplayName();
    }
    else if (cardType != ICT_SCRAP && (pRecipe || bdestroyed))
    {
        if (!pRecipe)
            pRecipe = Workshop::GetRecipe(*spref);

        if (pRecipe)
        {
            NiPointer<TESObjectREFR> spworkshopsharedcont = Workshop::QSharedWorkshopContainer().get();
            RequirementVisitor kVisitor = { &scrappable, this, &spworkshopsharedcont, &bdestroyed, &spref, &cardType, &entryList };
            if (pRecipe->pRequiredItems)
            {
                const BSTArray<RequiredItem, BSTArrayHeapAllocator>& rItems = *pRecipe->pRequiredItems;
                for (const RequiredItem *pItem = rItems.begin(), *pEnd = rItems.end(); pItem != pEnd; ++pItem)
                {
                    if (!FUN_140bf8c50(&kVisitor, pItem->pComponent, pItem->uiCount))
                        break;
                }
            }
        }
        else
        {
            MenuObj.Invoke("HideRequirements");
        }

        MenuObj.SetMember("requirements", entryList);
        MenuObj.SetMember("requirementsText", QCardText(cardType));
        UpdateDisplayName();
    }
    else
    {
        MenuObj.Invoke("HideRequirements");
    }

    const bool bPreview = !spref && pNode->ChildrenA.size == 0 && pNode->pForm;
    NiPointer<TESObjectREFR> spPreview;
    if (bPreview)
    {
        spPreview = new TESObjectREFR;
        spPreview->SetTemporary();
        spPreview->SetObjectReference(pNode->pForm);
        spref = spPreview;
    }

    if (spref)
    {
        Value obj;
        FUN_1420ff480(pMovie, &obj, 0, 0, 0);

        bool bAssigned = false;
        if (AsActor(spref) && !Workshop::IsTurret(spref) && !Workshop::IsMannequin(spref) && !spref->IsDead(true))
        {
            const Workshop::AssignmentCategory eCategory = Workshop::GetAssignmentCategoryForActor(*spref);
            obj.SetMember("assignedTo", DAT_1437834b0[static_cast<unsigned int>(eCategory)]);
            pWorkshopMenuBase->pAssignedIcon->SetToHUDColor(eCategory == Workshop::AC_NONE);
            bAssigned = true;
        }

        const bool bRequiresWorker = spref->HasKeyword(DAT_1459d72a8, 0);
        obj.SetMember("requiresWorker", bRequiresWorker);
        const float fPowerRequired = QActorValue(*spref, &ActorValue::pPowerRequired);
        obj.SetMember("powerRequired", static_cast<unsigned int>(fPowerRequired));
        const bool bPowerRequired = PowerUtils::ItemCanBePowered(*spref);
        obj.SetMember("bpowerRequired", bPowerRequired);
        const float fPowerGenerated = QActorValue(*spref, &ActorValue::pPowerGenerated);
        obj.SetMember("powerGenerated", static_cast<unsigned int>(fPowerGenerated));
        const float fFood = QActorValue(*spref, &ActorValue::pFood);
        obj.SetMember("foodCount", static_cast<double>(fFood));
        const float fWater = QActorValue(*spref, &ActorValue::pWater);
        obj.SetMember("waterCount", static_cast<unsigned int>(fWater));
        const float fSafety = spref->kActorValues.QValue(&ActorValue::pSafety);
        obj.SetMember("safetyCount", static_cast<unsigned int>(!(fSafety >= 0.0f) ? 0.0f : fSafety));
        obj.SetMember("showSafetyWarning", !(fSafety >= 0.0f));

        float fHappiness = 0.0f;
        const ValueInfo* const pHappiness = DAT_1459dc718;
        if (pHappiness && DAT_1459dc718)
        {
            fHappiness = spref->kActorValues.GetActorValue(*pHappiness);
            obj.SetMember("happyCount", static_cast<unsigned int>(fHappiness));
        }

        if (bAssigned || bRequiresWorker || bPowerRequired
            || fPowerGenerated + fPowerRequired + fFood + fWater + fSafety + fHappiness > 0.0f)
        {
            MenuObj.SetMember("showIconCard", obj);
            const bool bPowerWarning = !Workshop::QNewItemMode() && bPowerRequired && !Workshop::IsPowered(*spref);
            const bool bWorkerWarning = !bPreview && !Workshop::QNewItemMode() && !HasAssignedWorker(*spref);
            if (bPowerRequired)
            {
                pWorkshopMenuBase->pFirstIcon->SetToHUDColor(bPowerWarning);
                if (bRequiresWorker)
                    pWorkshopMenuBase->pSecondIcon->SetToHUDColor(bWorkerWarning);
            }
            else if (bRequiresWorker)
            {
                pWorkshopMenuBase->pFirstIcon->SetToHUDColor(bWorkerWarning);
            }
        }
        else
        {
            MenuObj.Invoke("HideIconCard");
        }
        pWorkshopMenuBase->pSafetyIcon->SetToHUDColor(fSafety < 0.0f);
    }
    else
    {
        MenuObj.Invoke("HideIconCard");
    }
    UpdateDisplayName();

    Value descriptionText;
    if (pRecipe)
    {
        BSScrapArray<BGSPerk*> perksA;
        nsWorkshopMenu::CollectPerksFromRecipe(*pRecipe, perksA);
        Value tmpArray;
        pMovie->CreateArray(&tmpArray);
        PerkVisitor kVisitor = { this, &tmpArray };
        for (BSScrapArray<BGSPerk*>::iterator first = perksA.begin(), last = perksA.end(); first != last; ++first)
        {
            if (FUN_140bf9040(&kVisitor, *first) != 1)
                break;
        }
        MenuObj.SetMember("perkData", tmpArray);

        BSString tmpString;
        pRecipe->kDescription.Get(&tmpString, 0);
        descriptionText.SetString(tmpString.QString());
        MenuObj.SetMember("descriptionText", descriptionText);
    }
    else
    {
        MenuObj.Invoke("HidePerkPanels");
        descriptionText.SetString("");
        MenuObj.SetMember("descriptionText", descriptionText);
    }
    MenuObj.Invoke("PositionItemCardInformation");

    if (bPreview)
        RefHandleManager::Destroy(spPreview->GetHandle());
}
}   // namespace f4m_140bf3d80
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
