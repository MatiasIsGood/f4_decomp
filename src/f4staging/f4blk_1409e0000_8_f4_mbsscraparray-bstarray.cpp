// src/f4staging/f4blk_1409e0000_8_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <intrin.h>

// @f4 0x1409e8e80
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1409e8e80 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class NiAVObject;
class BSExtraData;
class TESActorBase;

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRef()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long refCount;
};

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    volatile int iWriterThread;
    volatile int iLock;
};

class BSAutoReadLock
{
public:
    BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

class BaseExtraList
{
public:
    BSExtraData* GetExtraData(unsigned char aeType) const;

    void* pHead;
    void* pTail;
    void* pPresence;
};

class ExtraDataList
{
public:
    TESActorBase* GetLevCreaOriginalBase() const;

    void* pVTable;
    BaseExtraList kExtraData;
    BSReadWriteLock kExtraRWLock;
};

class TESForm
{
public:
    virtual ~TESForm();
    virtual void v001(); virtual void v002(); virtual void v003(); virtual void v004(); virtual void v005();
    virtual void v006(); virtual void v007(); virtual void v008(); virtual void v009(); virtual void v010();
    virtual void v011(); virtual void v012(); virtual void v013(); virtual void v014(); virtual void v015();
    virtual void v016(); virtual void v017(); virtual void v018(); virtual void v019(); virtual void v020();
    virtual void v021(); virtual void v022(); virtual void v023(); virtual void v024(); virtual void v025();
    virtual void v026(); virtual void v027(); virtual void v028(); virtual void v029(); virtual void v030();
    virtual void v031(); virtual void v032(); virtual void v033(); virtual void v034(); virtual void v035();
    virtual void v036(); virtual void v037(); virtual void v038(); virtual void v039(); virtual void v040();
    virtual void v041(); virtual void v042(); virtual void v043(); virtual void v044(); virtual void v045();
    virtual void v046(); virtual void v047(); virtual void v048(); virtual void v049(); virtual void v050();
    virtual void v051(); virtual void v052(); virtual void v053(); virtual void v054(); virtual void v055();
    virtual void v056(); virtual void v057(); virtual void v058(); virtual void v059(); virtual void v060();
    virtual void v061(); virtual void v062(); virtual void v063(); virtual void v064(); virtual void v065();
    virtual void v066(); virtual void v067(); virtual void v068(); virtual void v069(); virtual void v070();
    virtual void v071(); virtual void v072(); virtual void v073(); virtual void v074(); virtual void v075();
    virtual void v076(); virtual void v077(); virtual void v078(); virtual void v079(); virtual void v080();
    virtual void v081(); virtual void v082(); virtual void v083(); virtual void v084(); virtual void v085();
    virtual void v086(); virtual void v087(); virtual void v088(); virtual void v089(); virtual void v090();
    virtual void v091(); virtual void v092(); virtual void v093(); virtual void v094(); virtual void v095();
    virtual void v096(); virtual void v097(); virtual void v098(); virtual void v099(); virtual void v100();
    virtual void v101(); virtual void v102(); virtual void v103(); virtual void v104(); virtual void v105();
    virtual void v106(); virtual void v107(); virtual void v108(); virtual void v109(); virtual void v110();
    virtual void v111(); virtual void v112(); virtual void v113(); virtual void v114(); virtual void v115();
    virtual void v116(); virtual void v117(); virtual void v118(); virtual void v119(); virtual void v120();
    virtual void v121(); virtual void v122(); virtual void v123(); virtual void v124(); virtual void v125();
    virtual void v126(); virtual void v127(); virtual void v128(); virtual void v129(); virtual void v130();
    virtual void v131(); virtual void v132(); virtual void v133(); virtual void v134(); virtual void v135();
    virtual void v136(); virtual void v137(); virtual void v138(); virtual void v139();
    virtual NiAVObject* Get3D() const;

    uint64_t uiPad08;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t usPad18;
    uint8_t cFormType;
    uint8_t ucPad1b;
    uint32_t uiPad1c;

    bool GetFlag7() const { return (iFormFlags >> 7) & 1; }
};

namespace BGSMod
{
    namespace Attachment
    {
        class Mod : public TESForm
        {
        };
    }
}

class BGSObjectInstanceExtra
{
public:
    unsigned int RemoveMod(const BGSMod::Attachment::Mod* apMod, unsigned char aucAttachIndex);
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    char pad30[0xe0 - 0x30];
    TESForm* pObjectReference;
    char padE8[0x100 - 0xe8];
    ExtraDataList* spExtraList;
};

class Actor : public TESObjectREFR
{
public:
    void CastPermanentMagic(bool abForceAdd, bool abInitial);
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRef();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <class T>
class BSPointerHandle
{
public:
    unsigned int uiHandle;
};

__declspec(noalias) bool FUN_14000ac90(const BSPointerHandle<TESObjectREFR>& arHandle, NiPointer<TESObjectREFR>& arSmartPointer);

template <class A, class B>
struct BSTTuple
{
    A first;
    B second;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    __forceinline BSTArray() {}
    __forceinline ~BSTArray()
    {
        if (data)
        {
            Allocator::Deallocate();
            size = 0;
        }
    }

    __forceinline void RemoveAt(uint32_t auiIndex)
    {
        if (size == 1)
        {
            if (data)
                size = 0;
        }
        else
        {
            MoveItems(data, auiIndex, auiIndex + 1, size - auiIndex - 1, sizeof(T));
            --size;
        }
    }

    T& operator[](uint32_t auiIndex) { return ((T*)data)[auiIndex]; }
};

typedef BSTTuple<const BGSMod::Attachment::Mod*, unsigned char> ModAndIdx;
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

typedef BSScrapArray<ModAndIdx> ModAndIdxArray;

struct ModIndexCollector
{
    bool* pbDummy;
    ModAndIdxArray** ppModAndIdxA;
};

struct ModIndexVisitor
{
    ModIndexCollector* pCollector;
};

class BGSObjectInstanceExtra_FUN_1409f0c30 : public BGSObjectInstanceExtra
{
public:
    void FUN_1409f0c30(ModIndexVisitor& arVisitor);
};

extern BSPointerHandle<TESObjectREFR> DAT_145a5f970;
extern TESForm* DAT_1459ddef0;
extern TESActorBase* DAT_1459ddf98;
extern const BSTArray<BSTTuple<unsigned int, unsigned int>, BSTArrayHeapAllocator> DAT_145a5f910;
extern const BSTArray<BSTTuple<unsigned int, unsigned int>, BSTArrayHeapAllocator> DAT_145a5f928;

namespace BuildABot
{
    class ModTreeNode
    {
    public:
        static ModTreeNode* BuildModTree(ModAndIdxArray& arModAndIdxA);
        static bool AddNodesFor3DConnectPoints(ModTreeNode& arRoot, NiAVObject* apRoot3D);
    };

    extern ModTreeNode* DAT_145a5f8a8;

    bool SwapMods(TESObjectREFR& arRobot, ModAndIdxArray& arModAndIdxA, const BSTArray<BSTTuple<unsigned int, unsigned int>, BSTArrayHeapAllocator>& arModSwapA);
    void SwapRace(TESObjectREFR& arRobot);
    void UpdateActorModEffects(Actor& arActor);
    void UpdateSelectionExcludedMods();

// src: PC_PDB_2019 0x1409e8e80
void BuildModTree()
{
    BSPointerHandle<TESObjectREFR> hrobot = DAT_145a5f970;
    NiPointer<TESObjectREFR> sprobot;
    FUN_14000ac90(hrobot, sprobot);

    BGSObjectInstanceExtra* pinstanceExtra;
    {
        ExtraDataList* plist = sprobot->spExtraList;
        BSAutoReadLock locker(&plist->kExtraRWLock);
        pinstanceExtra = (BGSObjectInstanceExtra*)plist->kExtraData.GetExtraData(0x35);
    }

    if (!DAT_145a5f8a8 && pinstanceExtra)
    {
        ModAndIdxArray modAndIdxA;
        ModAndIdxArray* pmodAndIdxA = &modAndIdxA;
        bool bdummy = false;
        ModIndexCollector collector = { &bdummy, &pmodAndIdxA };
        ModIndexVisitor visitor = { &collector };
        ((BGSObjectInstanceExtra_FUN_1409f0c30*)pinstanceExtra)->FUN_1409f0c30(visitor);

        bool bswapped = false;
        if (DAT_1459ddef0 && DAT_1459ddef0 == sprobot->pObjectReference)
            bswapped = SwapMods(*sprobot, modAndIdxA, DAT_145a5f910);
        else
        {
            TESActorBase* pbase = DAT_1459ddf98;
            if (pbase && pbase == sprobot->spExtraList->GetLevCreaOriginalBase())
                bswapped = SwapMods(*sprobot, modAndIdxA, DAT_145a5f928);
        }

        for (int i = (int)modAndIdxA.size - 1; i >= 0; --i)
        {
            const BGSMod::Attachment::Mod* pmod = modAndIdxA[i].first;
            if (pmod && pmod->GetFlag7())
            {
                pinstanceExtra->RemoveMod(pmod, modAndIdxA[i].second);
                modAndIdxA.RemoveAt(i);
            }
        }

        DAT_145a5f8a8 = ModTreeNode::BuildModTree(modAndIdxA);
        if (DAT_145a5f8a8)
            ModTreeNode::AddNodesFor3DConnectPoints(*DAT_145a5f8a8, sprobot->Get3D());
        UpdateSelectionExcludedMods();
        if (bswapped)
        {
            SwapRace(*sprobot);
            Actor* pactor = sprobot->cFormType == 0x41 ? (Actor*)(TESObjectREFR*)sprobot : 0;
            if (pactor)
            {
                UpdateActorModEffects(*pactor);
                pactor->CastPermanentMagic(true, true);
            }
        }
    }
}
}
}   // namespace f4m_1409e8e80
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
