// src/f4staging/f4blk_1401e0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "Setting.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1401ee170
namespace f4m_1401ee170 {
class TESObjectCELL;
class TESWorldSpace;
class PlayerCharacter;

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRef() { _InterlockedIncrement(&refCount); }
    void DecRef()
    {
        const unsigned long remaining = static_cast<unsigned long>(_InterlockedExchangeAdd(&refCount, -1)) - 1;
        if ((remaining & 0x3ff) == 0)
            DeleteThis();
    }

    long refCount;
};

extern unsigned int DAT_1438cce04;

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : handle(DAT_1438cce04) {}

    unsigned int handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}

    Handle handle;
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRef();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRef();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class TESForm
{
public:
    virtual ~TESForm();

    uint64_t unk08;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t usInGameFormFlags;
    uint8_t cFormType;
    uint8_t unk1b;
    uint32_t unk1c;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void Vf008(); virtual void Vf010(); virtual void Vf018();
    virtual void Vf020(); virtual void Vf028(); virtual void Vf030(); virtual void Vf038();
    virtual void Vf040(); virtual void Vf048(); virtual void Vf050(); virtual void Vf058();
    virtual void Vf060(); virtual void Vf068(); virtual void Vf070(); virtual void Vf078();
    virtual void Vf080(); virtual void Vf088(); virtual void Vf090(); virtual void Vf098();
    virtual void Vf0a0(); virtual void Vf0a8(); virtual void Vf0b0(); virtual void Vf0b8();
    virtual void Vf0c0(); virtual void Vf0c8(); virtual void Vf0d0(); virtual void Vf0d8();
    virtual void Vf0e0(); virtual void Vf0e8(); virtual void Vf0f0(); virtual void Vf0f8();
    virtual void Vf100(); virtual void Vf108(); virtual void Vf110(); virtual void Vf118();
    virtual void Vf120(); virtual void Vf128(); virtual void Vf130(); virtual void Vf138();
    virtual void Vf140(); virtual void Vf148(); virtual void Vf150(); virtual void Vf158();
    virtual void Vf160(); virtual void Vf168(); virtual void Vf170(); virtual void Vf178();
    virtual void Vf180(); virtual void Vf188(); virtual void Vf190(); virtual void Vf198();
    virtual void Vf1a0(); virtual void Vf1a8(); virtual void Vf1b0(); virtual void Vf1b8();
    virtual void Vf1c0(); virtual void Vf1c8(); virtual void Vf1d0(); virtual void Vf1d8();
    virtual void Vf1e0(); virtual void Vf1e8(); virtual void Vf1f0(); virtual void Vf1f8();
    virtual void Vf200(); virtual void Vf208(); virtual void Vf210(); virtual void Vf218();
    virtual void Vf220(); virtual void Vf228(); virtual void Vf230(); virtual void Vf238();
    virtual void Vf240(); virtual void Vf248(); virtual void Vf250(); virtual void Vf258();
    virtual void Vf260(); virtual void Vf268(); virtual void Vf270(); virtual void Vf278();
    virtual void Vf280(); virtual void Vf288(); virtual void Vf290(); virtual void Vf298();
    virtual void Vf2a0(); virtual void Vf2a8(); virtual void Vf2b0(); virtual void Vf2b8();
    virtual void Vf2c0(); virtual void Vf2c8(); virtual void Vf2d0(); virtual void Vf2d8();
    virtual void Vf2e0(); virtual void Vf2e8(); virtual void Vf2f0(); virtual void Vf2f8();
    virtual void Vf300(); virtual void Vf308(); virtual void Vf310(); virtual void Vf318();
    virtual void Vf320(); virtual void Vf328(); virtual void Vf330(); virtual void Vf338();
    virtual void Vf340(); virtual void Vf348(); virtual void Vf350(); virtual void Vf358();
    virtual void Vf360(); virtual void Vf368(); virtual void Vf370(); virtual void Vf378();
    virtual void Vf380(); virtual void Vf388(); virtual void Vf390(); virtual void Vf398();
    virtual void Vf3a0(); virtual void Vf3a8(); virtual void Vf3b0(); virtual void Vf3b8();
    virtual void Vf3c0(); virtual void Vf3c8(); virtual void Vf3d0(); virtual void Vf3d8();
    virtual void Vf3e0(); virtual void Vf3e8(); virtual void Vf3f0(); virtual void Vf3f8();
    virtual void Vf400(); virtual void Vf408(); virtual void Vf410(); virtual void Vf418();
    virtual void Vf420(); virtual void Vf428(); virtual void Vf430(); virtual void Vf438();
    virtual void Vf440(); virtual void Vf448(); virtual void Vf450(); virtual void Vf458();
    virtual void Vf460(); virtual void Vf468(); virtual void Vf470(); virtual void Vf478();
    virtual void Vf480(); virtual void Vf488(); virtual void Vf490(); virtual void Vf498();
    virtual void Vf4a0(); virtual void Vf4a8(); virtual void Vf4b0(); virtual void Vf4b8();
    virtual void Vf4c0(); virtual void Vf4c8(); virtual void Vf4d0(); virtual void Vf4d8();
    virtual void Vf4e0(); virtual void Vf4e8(); virtual void Vf4f0(); virtual void Vf4f8();
    virtual void Vf500(); virtual void Vf508(); virtual void Vf510(); virtual void Vf518();
    virtual void Vf520(); virtual void Vf528(); virtual void Vf530(); virtual void Vf538();
    virtual void Vf540(); virtual void Vf548(); virtual void Vf550(); virtual void Vf558();
    virtual void Vf560(); virtual void Vf568(); virtual void Vf570(); virtual void Vf578();
    virtual void Vf580(); virtual void Vf588(); virtual void Vf590(); virtual void Vf598();
    virtual void Vf5a0(); virtual void Vf5a8(); virtual void Vf5b0(); virtual void Vf5b8();
    virtual void Vf5c0(); virtual void Vf5c8(); virtual void Vf5d0(); virtual void Vf5d8();
    virtual void Vf5e0(); virtual void Vf5e8(); virtual void Vf5f0(); virtual void Vf5f8();
    virtual void Vf600(); virtual void Vf608(); virtual void Vf610(); virtual void Vf618();
    virtual void Vf620(); virtual void Vf628(); virtual void Vf630(); virtual void Vf638();
    virtual void Vf640(); virtual void Vf648(); virtual void Vf650(); virtual void Vf658();
    virtual void Vf660(); virtual void Vf668(); virtual void Vf670(); virtual void Vf678();
    virtual void Vf680(); virtual void Vf688(); virtual void Vf690(); virtual void Vf698();
    virtual void Vf6a0(); virtual void Vf6a8(); virtual void Vf6b0(); virtual void Vf6b8();
    virtual void Vf6c0(); virtual void Vf6c8(); virtual void Vf6d0(); virtual void Vf6d8();
    virtual void Vf6e0(); virtual void Vf6e8(); virtual void Vf6f0(); virtual void Vf6f8();
    virtual void Vf700(); virtual void Vf708(); virtual void Vf710(); virtual void Vf718();
    virtual void Vf720(); virtual void Vf728(); virtual void Vf730();
    virtual void GetEyeVector(NiPoint3& arOrigin, NiPoint3& arDirection, bool abIncludeCamOffset) const;

    bool IsActivationBlocked() const;
    BSPointerHandle<TESObjectREFR> GetHandle();
    TESWorldSpace* GetWorldspace();

    uint8_t unk30[0xb8 - 0x30];
    TESObjectCELL* pParentCell;
    uint8_t unkc0[0x8];
    float fAngleZ;
};

class PlayerCharacter : public TESObjectREFR
{
public:
    static bool IsGodMode();
};

class TESObjectCELL
{
public:
    template <class F> int ForEachReference(F& arFunctor) const;

    uint8_t unk00[0x44];
    uint8_t cCellState;
};

struct GridCell
{
    TESObjectCELL* pCell;
};

class GridCellArray
{
public:
    GridCell* Get(uint32_t auiX, uint32_t auiY) const;

    uint64_t unk00;
    uint64_t unk08;
    uint32_t uiDimension;
};

class TES
{
public:
    TESObjectCELL* GetSkyCell() const;

    uint8_t unk00[0x18];
    GridCellArray* pGridCells;
    uint8_t unk20[0x58 - 0x20];
    TESObjectCELL* pInteriorCell;
};

namespace Workshop
{
    struct ScrapContext
    {
        NiPoint3 kOrigin;
        NiPoint3 kDirection;
        float fAngle;
        TESObjectCELL* pCell;
        TESWorldSpace* pWorldSpace;
    };

    struct ScrapFunctor
    {
        NiPointer<TESObjectREFR>* pspworkshop;
        ScrapContext* pcontext;
        unsigned int* parScrapped;
        unsigned int* parStored;
    };

    TESObjectREFR* FindNearestValidWorkshop(const TESObjectREFR& arRef);
    void ScrapAll(unsigned int& arScrapped, unsigned int& arStored);
}

extern bool DAT_1458df5e5;
extern BSPointerHandle<TESObjectREFR> DAT_1458dfdbc;
extern PlayerCharacter* DAT_145aa4388;
extern TES* DAT_145aa4288;
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern float DAT_1438487b0;
extern float DAT_1438487b4;
extern float DAT_1438487b8;

bool FUN_14000ab60(BSPointerHandle<TESObjectREFR>& arHandle, NiPointer<TESObjectREFR>& arResult);
int FUN_140227b40(TESObjectCELL* apCell, Workshop::ScrapFunctor& arFunctor);

void Workshop::ScrapAll(unsigned int& arScrapped, unsigned int& arStored)
{
    arScrapped = 0;
    arStored = 0;
    bool bworkshopMode = DAT_1458df5e5;
    if (!bworkshopMode)
    {
        TESObjectREFR* pworkshop = FindNearestValidWorkshop(*DAT_145aa4388);
        if (pworkshop)
        {
            if (!DAT_1458df5e5 && pworkshop->IsActivationBlocked())
                PlayerCharacter::IsGodMode();
            DAT_1458dfdbc = pworkshop->GetHandle();
        }
    }
    PlayerCharacter* pplayer = DAT_145aa4388;
    ScrapContext context;
    context.kOrigin.x = DAT_145c08da0;
    context.kOrigin.y = DAT_145c08da4;
    context.kOrigin.z = DAT_145c08da8;
    context.kDirection.x = DAT_1438487b0;
    context.kDirection.y = DAT_1438487b4;
    context.kDirection.z = DAT_1438487b8;
    context.fAngle = pplayer->fAngleZ;
    context.pCell = pplayer->pParentCell;
    context.pWorldSpace = pplayer->GetWorldspace();
    pplayer->GetEyeVector(context.kOrigin, context.kDirection, false);
    NiPointer<TESObjectREFR> spworkshop;
    FUN_14000ab60(DAT_1458dfdbc, spworkshop);
    TES* ptes = DAT_145aa4288;
    TESObjectCELL* pinterior = ptes->pInteriorCell;
    ScrapFunctor functor;
    functor.parScrapped = &arScrapped;
    functor.pspworkshop = &spworkshop;
    functor.parStored = &arStored;
    functor.pcontext = &context;
    if (pinterior)
    {
        FUN_140227b40(pinterior, functor);
    }
    else
    {
        GridCellArray* pgrid = ptes->pGridCells;
        int iresult = 1;
        for (uint32_t x = 0; x < pgrid->uiDimension && iresult == 1; ++x)
        {
            for (uint32_t y = 0; y < pgrid->uiDimension && iresult == 1; ++y)
            {
                TESObjectCELL* pcell = pgrid->Get(x, y)->pCell;
                if (pcell && pcell->cCellState == 8)
                    iresult = FUN_140227b40(pcell, functor);
            }
        }
        if (iresult == 1)
        {
            TESObjectCELL* psky = ptes->GetSkyCell();
            if (psky && psky->cCellState == 8)
                FUN_140227b40(psky, functor);
        }
    }
    if (!bworkshopMode)
        DAT_1458dfdbc = BSPointerHandle<TESObjectREFR>();
}
}   // namespace f4m_1401ee170

// @f4 0x1401ee3e0
namespace f4m_1401ee3e0 {
extern char DAT_1438cc980[];          // MemoryManager cbuffer
extern unsigned int DAT_1438cce00;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t size, unsigned int alignment, bool alignedBlock);
    void Deallocate(void* pBlock, bool alignedBlock);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

// Files this thread's allocations under a memory context until the end of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = uiPrevious; }

private:
    uint32_t uiPrevious;
};

// src: PC_PDB_2019 (class names)
template <int Bits, int Age>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : uiHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiHandle(arHandle.uiHandle) {}
    BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& arHandle)
    {
        uiHandle = arHandle.uiHandle;
        return *this;
    }

    bool IsNull() const { return uiHandle == 0; }
    bool operator==(const BSUntypedPointerHandle& arHandle) const { return uiHandle == arHandle.uiHandle; }

    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {};

class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

// src: PC_PDB_2019 (class name).  The reference count's low 10 bits count references.
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    volatile long m_uiRefCount;
};

// src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(const NiPointer& arPointer)
    {
        T* pkObject = arPointer.m_pObject;
        T* pkOld = m_pObject;
        if (pkOld != pkObject) {
            if (pkObject) {
                pkObject->IncRefCount();
            }
            m_pObject = pkObject;
            if (pkOld) {
                pkOld->DecRefCount();
            }
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (class name)
class NiPoint3 {
public:
    NiPoint3(const NiPoint3& arPoint) : x(arPoint.x), y(arPoint.y), z(arPoint.z) {}

    float x, y, z;
};

extern const NiPoint3 DAT_145c08da0;  // a zero point
extern const NiPoint3 DAT_1438487b0;  // a zero angle

class TESWorldSpace;
class TESObjectCELL;

// The position the player's query is built from.  Reasoned layout.
struct PositionQuery_1401ee3e0 {
    PositionQuery_1401ee3e0(const NiPoint3& arPos, const NiPoint3& arAngle) : kPos(arPos), kAngle(arAngle) {}

    NiPoint3 kPos;           // 00
    NiPoint3 kAngle;         // 0C
    float fRadius;           // 18
    TESObjectCELL* pCell;    // 20
    TESWorldSpace* pWorld;   // 28
};

// src: PC_PDB_2019 (class name).  Reasoned layout and virtual slot.
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
    virtual void Virtual001();
    virtual void Virtual002();
    virtual void Virtual003();
    virtual void Virtual004();
    virtual void Virtual005();
    virtual void Virtual006();
    virtual void Virtual007();
    virtual void Virtual008();
    virtual void Virtual009();
    virtual void Virtual010();
    virtual void Virtual011();
    virtual void Virtual012();
    virtual void Virtual013();
    virtual void Virtual014();
    virtual void Virtual015();
    virtual void Virtual016();
    virtual void Virtual017();
    virtual void Virtual018();
    virtual void Virtual019();
    virtual void Virtual020();
    virtual void Virtual021();
    virtual void Virtual022();
    virtual void Virtual023();
    virtual void Virtual024();
    virtual void Virtual025();
    virtual void Virtual026();
    virtual void Virtual027();
    virtual void Virtual028();
    virtual void Virtual029();
    virtual void Virtual030();
    virtual void Virtual031();
    virtual void Virtual032();
    virtual void Virtual033();
    virtual void Virtual034();
    virtual void Virtual035();
    virtual void Virtual036();
    virtual void Virtual037();
    virtual void Virtual038();
    virtual void Virtual039();
    virtual void Virtual040();
    virtual void Virtual041();
    virtual void Virtual042();
    virtual void Virtual043();
    virtual void Virtual044();
    virtual void Virtual045();
    virtual void Virtual046();
    virtual void Virtual047();
    virtual void Virtual048();
    virtual void Virtual049();
    virtual void Virtual050();
    virtual void Virtual051();
    virtual void Virtual052();
    virtual void Virtual053();
    virtual void Virtual054();
    virtual void Virtual055();
    virtual void Virtual056();
    virtual void Virtual057();
    virtual void Virtual058();
    virtual void Virtual059();
    virtual void Virtual060();
    virtual void Virtual061();
    virtual void Virtual062();
    virtual void Virtual063();
    virtual void Virtual064();
    virtual void Virtual065();
    virtual void Virtual066();
    virtual void Virtual067();
    virtual void Virtual068();
    virtual void Virtual069();
    virtual void Virtual070();
    virtual void Virtual071();
    virtual void Virtual072();
    virtual void Virtual073();
    virtual void Virtual074();
    virtual void Virtual075();
    virtual void Virtual076();
    virtual void Virtual077();
    virtual void Virtual078();
    virtual void Virtual079();
    virtual void Virtual080();
    virtual void Virtual081();
    virtual void Virtual082();
    virtual void Virtual083();
    virtual void Virtual084();
    virtual void Virtual085();
    virtual void Virtual086();
    virtual void Virtual087();
    virtual void Virtual088();
    virtual void Virtual089();
    virtual void Virtual090();
    virtual void Virtual091();
    virtual void Virtual092();
    virtual void Virtual093();
    virtual void Virtual094();
    virtual void Virtual095();
    virtual void Virtual096();
    virtual void Virtual097();
    virtual void Virtual098();
    virtual void Virtual099();
    virtual void Virtual100();
    virtual void Virtual101();
    virtual void Virtual102();
    virtual void Virtual103();
    virtual void Virtual104();
    virtual void Virtual105();
    virtual void Virtual106();
    virtual void Virtual107();
    virtual void Virtual108();
    virtual void Virtual109();
    virtual void Virtual110();
    virtual void Virtual111();
    virtual void Virtual112();
    virtual void Virtual113();
    virtual void Virtual114();
    virtual void Virtual115();
    virtual void Virtual116();
    virtual void Virtual117();
    virtual void Virtual118();
    virtual void Virtual119();
    virtual void Virtual120();
    virtual void Virtual121();
    virtual void Virtual122();
    virtual void Virtual123();
    virtual void Virtual124();
    virtual void Virtual125();
    virtual void Virtual126();
    virtual void Virtual127();
    virtual void Virtual128();
    virtual void Virtual129();
    virtual void Virtual130();
    virtual void Virtual131();
    virtual void Virtual132();
    virtual void Virtual133();
    virtual void Virtual134();
    virtual void Virtual135();
    virtual void Virtual136();
    virtual void Virtual137();
    virtual void Virtual138();
    virtual void Virtual139();
    virtual void Virtual140();
    virtual void Virtual141();
    virtual void Virtual142();
    virtual void Virtual143();
    virtual void Virtual144();
    virtual void Virtual145();
    virtual void Virtual146();
    virtual void Virtual147();
    virtual void Virtual148();
    virtual void Virtual149();
    virtual void Virtual150();
    virtual void Virtual151();
    virtual void Virtual152();
    virtual void Virtual153();
    virtual void Virtual154();
    virtual void Virtual155();
    virtual void Virtual156();
    virtual void Virtual157();
    virtual void Virtual158();
    virtual void Virtual159();
    virtual void Virtual160();
    virtual void Virtual161();
    virtual void Virtual162();
    virtual void Virtual163();
    virtual void Virtual164();
    virtual void Virtual165();
    virtual void Virtual166();
    virtual void Virtual167();
    virtual void Virtual168();
    virtual void Virtual169();
    virtual void Virtual170();
    virtual void Virtual171();
    virtual void Virtual172();
    virtual void Virtual173();
    virtual void Virtual174();
    virtual void Virtual175();
    virtual void Virtual176();
    virtual void Virtual177();
    virtual void Virtual178();
    virtual void Virtual179();
    virtual void Virtual180();
    virtual void Virtual181();
    virtual void Virtual182();
    virtual void Virtual183();
    virtual void Virtual184();
    virtual void Virtual185();
    virtual void Virtual186();
    virtual void Virtual187();
    virtual void Virtual188();
    virtual void Virtual189();
    virtual void Virtual190();
    virtual void Virtual191();
    virtual void Virtual192();
    virtual void Virtual193();
    virtual void Virtual194();
    virtual void Virtual195();
    virtual void Virtual196();
    virtual void Virtual197();
    virtual void Virtual198();
    virtual void Virtual199();
    virtual void Virtual200();
    virtual void Virtual201();
    virtual void Virtual202();
    virtual void Virtual203();
    virtual void Virtual204();
    virtual void Virtual205();
    virtual void Virtual206();
    virtual void Virtual207();
    virtual void Virtual208();
    virtual void Virtual209();
    virtual void Virtual210();
    virtual void Virtual211();
    virtual void Virtual212();
    virtual void Virtual213();
    virtual void Virtual214();
    virtual void Virtual215();
    virtual void Virtual216();
    virtual void Virtual217();
    virtual void Virtual218();
    virtual void Virtual219();
    virtual void Virtual220();
    virtual void Virtual221();
    virtual void Virtual222();
    virtual void Virtual223();
    virtual void Virtual224();
    virtual void Virtual225();
    virtual void Virtual226();
    virtual void Virtual227();
    virtual void Virtual228();
    virtual void Virtual229();
    virtual void Virtual230();
    virtual void QueryPosition(struct PositionQuery_1401ee3e0& arQuery, NiPoint3* apAngle, void* apUnused);

    void IncRefCount() { kHandleRef.IncRefCount(); }
    void DecRefCount() { kHandleRef.DecRefCount(); }

    ObjectRefHandle GetHandle();
    bool IsActivationBlocked() const;
    TESWorldSpace* GetWorldspace();

    uint8_t unk08[0x20 - 0x08];
    BSHandleRefObject kHandleRef;  // 20
    uint8_t unk30[0xB8 - 0x30];
    TESObjectCELL* pParentCell;    // B8
    uint8_t unkC0[0xC8 - 0xC0];
    float fRadius;                 // C8
};

// src: PC_PDB_2019 (class and member names)
class PlayerCharacter : public TESObjectREFR {
public:
    static bool IsGodMode();
};

extern PlayerCharacter* DAT_145aa4388;   // the player
extern bool DAT_1458df5e5;               // workshop mode forced off
extern ObjectRefHandle DAT_1458dfdbc;    // the current workshop
extern const ObjectRefHandle DAT_1438cce04;  // the invalid handle
extern void* DAT_145aa41d8;              // the manager the loaded workshop items are walked through

class HandleManager;

// src: PC_PDB_2019 (class and member names)
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject);
};

// Adds up the draw calls and triangles of a workshop's loaded items.  Reasoned.
struct LoadedCountsFunctor_1401ee3e0 {
    NiPointer<TESObjectREFR>* pspWorkshop;
    unsigned int* puiDrawCount;
    unsigned int* puiTriangleCount;
};

// Walks the loaded items with a functor (unnamed in the shared symbol map)
void FUN_14022b8b0(void* apManager, LoadedCountsFunctor_1401ee3e0& arFunctor);

namespace Workshop {
    TESObjectREFR* FindNearestValidWorkshop(const TESObjectREFR& arRef);
    void GetLoadedCounts(unsigned int& arDrawCount, unsigned int& arTriangleCount);
}

// src: PC_PDB_2019 0x1401ee3e0
void Workshop::GetLoadedCounts(unsigned int& arDrawCount, unsigned int& arTriangleCount)
{
    arDrawCount = 0;
    arTriangleCount = 0;
    const bool bForcedOff = DAT_1458df5e5;
    if (!bForcedOff) {
        TESObjectREFR* pWorkshop = FindNearestValidWorkshop(*DAT_145aa4388);
        if (pWorkshop) {
            const bool bBlocked = !DAT_1458df5e5 && pWorkshop->IsActivationBlocked() && !PlayerCharacter::IsGodMode();
            (void)bBlocked;
            DAT_1458dfdbc = pWorkshop->GetHandle();
        }
    }
    PlayerCharacter* pPlayer = DAT_145aa4388;
    PositionQuery_1401ee3e0 kQuery(DAT_145c08da0, DAT_1438487b0);
    kQuery.fRadius = pPlayer->fRadius;
    kQuery.pCell = pPlayer->pParentCell;
    kQuery.pWorld = pPlayer->GetWorldspace();
    pPlayer->QueryPosition(kQuery, &kQuery.kAngle, nullptr);
    NiPointer<TESObjectREFR> spWorkshop;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(DAT_1458dfdbc, spWorkshop);
    if (spWorkshop) {
        LoadedCountsFunctor_1401ee3e0 kFunctor = {&spWorkshop, &arDrawCount, &arTriangleCount};
        FUN_14022b8b0(DAT_145aa41d8, kFunctor);
    }
    if (!bForcedOff) {
        DAT_1458dfdbc = DAT_1438cce04;
    }
}
}   // namespace f4m_1401ee3e0

// @f4 0x1401ee5a0
namespace f4m_1401ee5a0 {
class BGSKeyword;
class ActorValueInfo;
class TESBoundObject;
class TESObjectCELL;
class LOADED_REF_DATA;
class BGSInventoryList;
class TESObjectREFR;
class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;

namespace ActorValueEvents {
    class ActorValueChangedEvent;
}

namespace BGSInventoryListEvent {
    class Event;
}

class BSHandleRefObject : public NiRefObject {
};

template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
};

template <class T, class A = BSTArrayHeapAllocator>
class BSTArray : public A, public BSTArrayBase {
};

template <class T>
class BSTEventSource {
public:
    BSTArray<BSTEventSink<T>*> kSinks;
    BSTArray<BSTEventSink<T>*> kPendingRegisters;
    BSTArray<BSTEventSink<T>*> kPendingUnregisters;
    BSSpinLock kLock;
    bool bNotifying;
};

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder() {}
};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase() {}
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner() {}
    virtual float GetValue(const ActorValueInfo& arInfo) const;
};

class __declspec(align(16)) NiPoint3A : public NiPoint3 {
};

struct OBJ_REFR {
    NiPoint3A Angle;
    NiPoint3A Location;
    TESBoundObject* pObjectReference;
};

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    uint32_t uiWriterThread;
    volatile uint32_t uiLock;
};

struct BSAutoReadLock {
    BSReadWriteLock* pLock;

    BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) {
        pLock->LockForRead();
    }
    ~BSAutoReadLock() {
        if (pLock) {
            pLock->UnlockRead();
        }
    }
};

class BSExtraData {
public:
    virtual ~BSExtraData();

    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t cType;
};

class BaseExtraList {
public:
    BSExtraData* GetExtraData(uint8_t acType) const;

    BSExtraData* pHead;
    BSExtraData** pTail;
    uint8_t aPresence[8];
};

class ExtraDataList {
public:
    TESObjectREFR* GetLinkedRef(BGSKeyword* apKeyword, bool abIncludeLinked) const;
    BSExtraData* GetByType(uint8_t acType) const {
        BSAutoReadLock lock(&ExtraRWLock);
        return ExtraData.GetExtraData(acType);
    }

    uint32_t uiRefCount;
    BaseExtraList ExtraData;
    mutable BSReadWriteLock ExtraRWLock;
};

class TESObjectREFR :
    public TESForm,
    public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder,
    public IKeywordFormBase,
    public ActorValueOwner,
    public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    ExtraDataList* spExtraList;
    uint16_t usRefScale;
    uint8_t eModelState;
    bool bPredestroyed;
};

extern ActorValueInfo* DAT_1458e0598;
extern BGSKeyword* DAT_1458dff40;

namespace Workshop {
    enum AssignmentCategory : uint8_t {
        kAssignmentNone = 0,
        kAssignmentArtillery = 3
    };

    struct AssignmentCategoryFinder {
        TESObjectREFR* pActor;
        AssignmentCategory* pCategory;
    };

    AssignmentCategory GetAssignmentCategoryForActor(TESObjectREFR& arActor);
}

class WorkshopExtraData : public BSExtraData {
public:
    BSTArray<void*> kWorkshopData;
};

extern "C" void FUN_140222a90(BSTArray<void*>* apArray, Workshop::AssignmentCategoryFinder* apFinder);

// src: PC_PDB_2019 0x1401ee5a0
Workshop::AssignmentCategory Workshop::GetAssignmentCategoryForActor(TESObjectREFR& arActor)
{
    AssignmentCategory category = kAssignmentNone;
    if (DAT_1458e0598 && arActor.GetValue(*DAT_1458e0598) > 0.0f) {
        category = kAssignmentArtillery;
    } else if (TESObjectREFR* pLinkedRef = arActor.spExtraList->GetLinkedRef(DAT_1458dff40, true)) {
        if (WorkshopExtraData* pWorkshopExtra = static_cast<WorkshopExtraData*>(pLinkedRef->spExtraList->GetByType(0x51))) {
            AssignmentCategoryFinder finder = { &arActor, &category };
            FUN_140222a90(&pWorkshopExtra->kWorkshopData, &finder);
        }
    }
    return category;
}
}   // namespace f4m_1401ee5a0

// @f4 0x1401eeab0
namespace f4m_1401eeab0 {
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned char m_pad_0000[8];
};

template <class T>
struct BSAutoLockReadLockPolicy
{
    static void Lock(T& rLock) { rLock.LockForRead(); }
    static void Unlock(T& rLock) { rLock.UnlockRead(); }
};

class BSExtraData
{
public:
    unsigned char m_pad_0000[0x50];                         // +0x00
    int m_iValue;                                           // +0x50
};

class BaseExtraList
{
public:
    BSExtraData* GetExtraData(unsigned char acType) const;

    unsigned char m_pad_0000[24];
};

class ExtraDataList
{
public:
    unsigned char m_pad_0000[8];                            // +0x00
    BaseExtraList m_extraList;                              // +0x08
    BSReadWriteLock Lock;                                   // +0x20
};

class TESObjectREFR
{
public:
    unsigned char m_pad_0000[0x100];                        // +0x000
    ExtraDataList* spExtraList;                             // +0x100
};

class Workshop
{
public:
    static int GetPowerRating(TESObjectREFR const& arWorkshop);
};

// src: PC_PDB_2019 0x1401eeab0
int Workshop::GetPowerRating(TESObjectREFR const& arWorkshop)
{
    ExtraDataList* pExtraList = arWorkshop.spExtraList;
    BSExtraData* pExtra = 0;

    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> kLock(pExtraList->Lock);

        pExtra = pExtraList->m_extraList.GetExtraData(0xBF);
    }

    return pExtra ? pExtra->m_iValue : 0;
}
}   // namespace f4m_1401eeab0

// @f4 0x1401eef80
namespace f4m_1401eef80 {
// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    struct Methods {
        void* beforeUpdate3DPosition[80];
        void (*Update3DPosition)(TESObjectREFR*, bool);
    };
    void Update3DPosition(bool abWarp) { (*reinterpret_cast<Methods**>(this))->Update3DPosition(this, abWarp); }
};

// The save-game writer.  src: f4decomp_symbols.json (BGSSaveGameBuffer::SaveFormID)
class BGSSaveGameBuffer {
public:
    void SaveFormID(const TESForm* apForm, unsigned int auiFlags);
};


// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& aRhs) : m_pObject(aRhs.m_pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; clears a stale handle and the pointer.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}


template <class T, class Alloc>
class BSTArray : public Alloc, public BSTArrayBase {
public:
    struct IteratorBase {
        ~IteratorBase() {}
    };
    struct Iterator : IteratorBase {
        T* p;
        Iterator(T* v) : p(v) {}
        T& operator*() const { return *p; }
        bool operator!=(const Iterator& v) const { return p != v.p; }
        void operator++() { ++p; }
    };
    Iterator begin() { return !size ? 0 : static_cast<T*>(this->data); }
    Iterator end() { return !size ? 0 : static_cast<T*>(this->data) + size; }
    void Clear()
    {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
    }
};

class TaskQueueInterface {
public:
    void QueueUpdate3D(TESObjectREFR* apRef, unsigned int aiFlags);
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
extern BSTArray<ObjectRefHandle, BSTArrayHeapAllocator> DAT_1458df740;
extern BSTArray<ObjectRefHandle, BSTArrayHeapAllocator> DAT_1458df758;
extern TaskQueueInterface* DAT_145ac64f0;

namespace Workshop {
void UpdateAttachRefChildrenTransform(TESObjectREFR* apRefr);
void MakeReferenceStatic(TESObjectREFR& arRef);

// src: PC_PDB_2019 0x1401eef80
void UpdateItemPositions()
{
    for (auto& handle : DAT_1458df740) {
        NiPointer<TESObjectREFR> spitem;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spitem);
        if (spitem) {
            spitem->Update3DPosition(true);
            UpdateAttachRefChildrenTransform(spitem);
            DAT_145ac64f0->QueueUpdate3D(spitem, 0);
        }
    }
    DAT_1458df740.Clear();
    for (auto& handle : DAT_1458df758) {
        NiPointer<TESObjectREFR> spitem;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spitem);
        if (spitem) {
            spitem->Update3DPosition(true);
            UpdateAttachRefChildrenTransform(spitem);
            MakeReferenceStatic(*spitem);
        }
    }
    DAT_1458df758.Clear();
}
} // namespace Workshop
}   // namespace f4m_1401eef80
