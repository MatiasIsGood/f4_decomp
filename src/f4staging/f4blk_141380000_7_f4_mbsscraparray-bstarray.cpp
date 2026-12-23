// src/f4staging/f4blk_141380000_7_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x1413878b0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1413878b0 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : uiHandle(arOther.uiHandle) {}

    uint32_t uiHandle;   // name is a guess
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

struct BSIntrusiveRefCounted
{
    BSIntrusiveRefCounted() : uiRefCount(0) {}
    long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apObject) : pPtr(apObject)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->uiRefCount);
    }
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && _InterlockedDecrement(&pObject->uiRefCount) == 0)
            delete pObject;
    }
    T* pPtr;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayAllocatorFunctor<Allocator> Functor;

    explicit BSTArray(uint32_t auiReserve)
    {
        InitialReserve(Functor(this), auiReserve, sizeof(T));
    }
    ~BSTArray()
    {
        if (this->data) {
            DestructItems(0, size);
            this->Deallocate();
            size = 0;
        }
    }

    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }

private:
    void DestructItems(uint32_t auiIndex, uint32_t auiCount)
    {
        T* pItems = static_cast<T*>(this->data) + auiIndex;
        for (uint32_t i = 0; i < auiCount; ++i)
            pItems[i].~T();
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    explicit BSScrapArray(uint32_t auiReserve) : BSTArray<T, BSScrapArrayAllocator>(auiReserve) {}
};

template <class T, class U>
struct BSTTuple
{
    T first;
    U second;
};

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESFile;
struct TESFileContainer { TESFile** ppFiles; };

class TESForm : public BaseFormComponent
{
public:
    // Placeholders for TESForm virtual slots this function does not use (keep the slot offsets).
    virtual void UnknownVirtual008(), UnknownVirtual010(), UnknownVirtual018(), UnknownVirtual020(), UnknownVirtual028(), UnknownVirtual030();
    virtual void UnknownVirtual038(), UnknownVirtual040(), UnknownVirtual048(), UnknownVirtual050(), UnknownVirtual058(), UnknownVirtual060();
    virtual void UnknownVirtual068(), UnknownVirtual070(), UnknownVirtual078(), UnknownVirtual080(), UnknownVirtual088(), UnknownVirtual090();
    virtual void UnknownVirtual098(), UnknownVirtual0A0(), UnknownVirtual0A8(), UnknownVirtual0B0(), UnknownVirtual0B8(), UnknownVirtual0C0();
    virtual void UnknownVirtual0C8(), UnknownVirtual0D0(), UnknownVirtual0D8(), UnknownVirtual0E0(), UnknownVirtual0E8(), UnknownVirtual0F0();
    virtual void UnknownVirtual0F8(), UnknownVirtual100(), UnknownVirtual108(), UnknownVirtual110(), UnknownVirtual118(), UnknownVirtual120();
    virtual void UnknownVirtual128(), UnknownVirtual130(), UnknownVirtual138(), UnknownVirtual140(), UnknownVirtual148(), UnknownVirtual150();
    virtual void UnknownVirtual158(), UnknownVirtual160(), UnknownVirtual168();
    virtual bool UnknownVirtual170();   // true for forms that can be used as an ash pile directly (meaning unknown)

    TESFileContainer SourceFiles;     // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short sInGameFormFlags;  // +18
    unsigned char cFormType;          // +1A
};

class TESObject : public TESForm
{
};

namespace BGSMod
{
    namespace Template
    {
        class Items : public BaseFormComponent
        {
        public:
            uint64_t uiUnknown08;   // meaning unknown
            uint64_t uiUnknown10;   // meaning unknown
            uint64_t uiUnknown18;   // meaning unknown
        };
    }
}

class BGSPreviewTransform : public BaseFormComponent
{
public:
    uint64_t uiUnknown08;   // meaning unknown
};

class BGSSoundTagComponent : public BaseFormComponent
{
};

class TESBoundObject : public TESObject
{
public:
    struct BOUND_DATA
    {
        uint64_t uiUnknown00;   // meaning unknown
        uint64_t uiUnknown08;   // meaning unknown
    };

    BOUND_DATA BoundData;                          // +20
    BGSMod::Template::Items ObjectTemplate;        // +30
    BGSPreviewTransform PreviewTransform;          // +50
    BGSSoundTagComponent SoundTagComponent;        // +60
};

class BGSKeyword;

class ContainerItemExtra
{
public:
    ~ContainerItemExtra();

    uint64_t uiUnknown00;   // meaning unknown
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
};

// One object picked from a leveled list.
struct CALCED_OBJECT
{
    TESBoundObject* pObj;                                       // +00 name is a guess
    uint64_t uiUnknown08;                                       // meaning unknown
    uint32_t uiUnknown10;                                       // meaning unknown
    ContainerItemExtra ItemExtra;                               // +18 name is a guess
    uint32_t uiUnknown30;                                       // meaning unknown
    uint8_t ucUnknown34;                                        // meaning unknown
    uint8_t ucUnknown35;                                        // meaning unknown
    uint8_t ucUnknown36;                                        // meaning unknown
    BSScrapArray<BSTTuple<BGSKeyword*, unsigned int> > KeywordArray;   // +38 name is a guess
};

enum LeveledListAllBelowForce
{
    kAllBelowDefault   // name is a guess
};

struct INSTANCE_FILTER;

class TESLeveledList : public BaseFormComponent
{
public:
    void CalculateCurrentFormList(unsigned short ausLevel, unsigned short ausCount, BSScrapArray<CALCED_OBJECT>& arCalcedObjects,
                                  LeveledListAllBelowForce aeAllBelowForce, bool abUseChanceNone,
                                  INSTANCE_FILTER* apFilter, const char* apOverrideName);
};

class TESLevItem : public TESBoundObject, public TESLeveledList
{
};

class TESObjectREFR : public TESForm
{
public:
    unsigned short GetCalcLevel(bool abAdjustLevel) const;
    static bool IsAshPile(const TESForm& arForm);
};

class Actor : public TESObjectREFR
{
public:
    bool GetEssential(bool abOnlyProtected) const;
    BSPointerHandle<Actor> GetActorHandle();
};

namespace BSScript
{
    namespace ErrorLogger
    {
        // Only the values this function uses are named; the names are guesses.
        enum Severity
        {
            kWarning = 1,
            kError = 2
        };
    }

    class IVirtualMachine : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IVirtualMachine();
    };
}

namespace GameScript
{
    void LogFormError(const TESForm* apForm, const char* apMessage, BSScript::IVirtualMachine* apVM,
                      unsigned int auiStackID, BSScript::ErrorLogger::Severity aeSeverity);

    // A script call run later on the main thread. Field names are guesses.
    class DelayFunctor : public BSIntrusiveRefCounted
    {
    public:
        DelayFunctor(unsigned int auiStackID) : uiStackID(auiStackID) {}
        virtual ~DelayFunctor();

        unsigned int uiStackID;
    };
}

class GameVM
{
public:
    bool QueuePostRenderCall(const BSTSmartPointer<GameScript::DelayFunctor>& arFunctor);
};

extern GameVM* DAT_1458d3308;      // GameVM::pinstanceS
extern TESForm* DAT_1459d6f78;     // the default ash pile form (meaning taken from the log messages)

enum
{
    kFormTypeLevItem = 0x38   // name is a guess; the leveled item form type
};

namespace GameScript
{
    namespace
    {
        // Turns an actor into an ash pile on the main thread. Field names are guesses.
        class AttachAshPileFunctor : public DelayFunctor
        {
        public:
            AttachAshPileFunctor(const BSPointerHandle<Actor>& ahActor, TESForm* apAshPile,
                                 BSScript::IVirtualMachine* apVM, unsigned int auiStackID)
                : DelayFunctor(auiStackID), hActor(ahActor), pAshPile(apAshPile), spVM(apVM)
            {
            }

            static void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }

            BSPointerHandle<Actor> hActor;
            TESForm* pAshPile;
            BSTSmartPointer<BSScript::IVirtualMachine> spVM;
        };

        // src: PC_PDB_2019 0x1413878b0
        void mem_Actor_AttachAshPile(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, Actor* apSelf, TESForm* arg1)
        {
            if (apSelf->GetEssential(false)) {
                LogFormError(apSelf, "Essential actors cannot be turned into ash piles.", apVM, auiStackID,
                             BSScript::ErrorLogger::kError);
                return;
            }

            TESForm* pAshPile = 0;
            if (!arg1) {
                pAshPile = DAT_1459d6f78;
            } else if (arg1->UnknownVirtual170()) {
                pAshPile = arg1;
                if (!TESObjectREFR::IsAshPile(*arg1)) {
                    LogFormError(arg1, "Is not a valid ash pile - using default ash pile instead", apVM, auiStackID,
                                 BSScript::ErrorLogger::kWarning);
                    pAshPile = DAT_1459d6f78;
                }
            } else if (arg1->cFormType == kFormTypeLevItem) {
                BSScrapArray<CALCED_OBJECT> calcobjA(16);
                static_cast<TESLevItem*>(arg1)->CalculateCurrentFormList(apSelf->GetCalcLevel(false), 1, calcobjA,
                                                                        kAllBelowDefault, true, 0, 0);
                for (uint32_t i = 0; i < calcobjA.size; ++i) {
                    TESBoundObject* pObj = calcobjA[i].pObj;
                    if (pObj && TESObjectREFR::IsAshPile(*pObj)) {
                        pAshPile = calcobjA[i].pObj;
                        i = calcobjA.size;
                    }
                }
                if (!pAshPile) {
                    LogFormError(arg1, "Leveled list didn't produce a valid item - using default ash pile instead", apVM,
                                 auiStackID, BSScript::ErrorLogger::kWarning);
                    pAshPile = DAT_1459d6f78;
                }
            } else {
                LogFormError(arg1, "Does not have 3d or is not a leveled item list and cannot be used as an ash pile", apVM,
                             auiStackID, BSScript::ErrorLogger::kError);
                return;
            }

            if (pAshPile) {
                if (!DAT_1458d3308->QueuePostRenderCall(
                        BSTSmartPointer<DelayFunctor>(new AttachAshPileFunctor(apSelf->GetActorHandle(), pAshPile, apVM, auiStackID)))) {
                    LogFormError(apSelf, "Unable to queue post-render task to turn actor into an ash pile", apVM, auiStackID,
                                 BSScript::ErrorLogger::kError);
                }
            }
        }
    }
}
}   // namespace f4m_1413878b0
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
