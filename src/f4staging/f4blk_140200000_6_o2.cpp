// src/f4staging/f4blk_140200000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSScrapArray.h"
#include "BSTArray.h"

// @f4 0x140206c80
namespace f4m_140206c80 {
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject() throw();
    virtual void DeleteThis() throw();
    long refCount;
    void Release() throw() {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0) DeleteThis();
    }
};
class TESForm {
public:
    virtual ~TESForm() throw();
    char record[0x18];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
template <class T> class NiPointer {
public:
    T *ptr;
    NiPointer() throw() : ptr(0) {}
    ~NiPointer() throw() { if (ptr) ptr->Release(); }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &, NiPointer<T> &) throw();
};
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefManager;

struct Component { TESForm *form; unsigned count; };
struct ComponentArray {
    Component *entries;
    unsigned capacity, storage, size;
    bool empty() const { return size==0; }
    Component *begin() const { return empty() ? 0 : entries; }
    Component *end() const { return empty() ? 0 : entries+size; }
};
class BGSConstructibleObject {
public:
    char form[0x50];
    ComponentArray *components;
};
struct CountAvailable {
    bool *repair;
    NiPointer<TESObjectREFR> *container;
    bool *enough;
    unsigned *buildCount;
};
extern int FUN_1401ffdb0(CountAvailable*, TESForm*, unsigned) throw();

class PlayerCharacter { public: static bool IsGodMode() throw(); };
namespace Workshop {
bool FreeBuild() throw();
unsigned int GetStoredItemCount(const TESForm &) throw();
class WorkshopMenuNode {
public:
    TESForm *filterKeyword;
    WorkshopMenuNode *parent;
    char children[0x18];
    BGSConstructibleObject *recipe, *sourceFormListRecipe;
    TESForm *form;
};
}
extern Workshop::WorkshopMenuNode DAT_1458e08a0;
extern RefHandle DAT_1458dfe3c;

namespace Workshop {
// src: PC_PDB_2019 0x140206c80
unsigned int GetBuildCount(const WorkshopMenuNode &arNode, unsigned int &arStoredCount) {
    if (PlayerCharacter::IsGodMode() || FreeBuild() || &arNode == &DAT_1458e08a0)
        return 999;
    unsigned int count = 0;
    arStoredCount = 0;
    NiPointer<TESObjectREFR> spworkshopsharedcont;
    RefManager::GetSmartPointer(RefHandle(DAT_1458dfe3c), spworkshopsharedcont);
    bool repair = false;
    bool enough = true;
    unsigned buildCount = ~0u;
    if (spworkshopsharedcont.ptr) {
        CountAvailable visit = {&repair, &spworkshopsharedcont, &enough, &buildCount};
        if (arNode.recipe->components) {
            ComponentArray &list = *arNode.recipe->components;
            for (Component *it = list.begin(), *end = list.end(); it != end; ++it)
                if (!FUN_1401ffdb0(&visit, it->form, it->count)) break;
            if (enough && buildCount < ~0u) count = buildCount;
        }
    }
    if (arNode.form) {
        arStoredCount = GetStoredItemCount(*arNode.form);
        count += arStoredCount;
    }
    return count;
}
}
}   // namespace f4m_140206c80

// @f4 0x140206e10
namespace f4m_140206e10 {
struct Form
{
    uint8_t pad0[0x1a];
    uint8_t type;
};

struct Object
{
    uint8_t pad0[0x20];
    uint8_t handleRef;
    uint8_t pad21[0x7];
    long refs;
    uint8_t pad2c[0xb4];
    Form* baseForm;
};

struct RefObject
{
    virtual void Destroy();
    virtual void DeleteThis();
    long refs;
};

struct Handle
{
    uint32_t value;
};

struct ReferencePointer
{
    Object* object;
};

class ContainerArray : public BSScrapArrayAllocator, public BSTArrayBase
{
};

struct AllocatorFunctor
{
    void* table;
    BSScrapArrayAllocator* allocator;
};

struct AddScratch
{
    ReferencePointer player;
    AllocatorFunctor functor;
};

extern Object* DAT_145aa4388;
extern unsigned char DAT_142c49db8[];
extern unsigned char DAT_1458dfdbc[];
extern void* DAT_1458dffe8;

void* FUN_14000ab60(void*, void*);
bool FUN_14000ac90(const uint32_t*, ReferencePointer&);
void* FUN_1401f9090(void*, void*, int);
void* FUN_140208430();
void* FUN_14021ecb0(void*, void*);
Handle* FUN_140411410(void*, void*);
Object* FUN_140481000(void*, void*);
uint32_t FUN_141b10d80(void*, void*, uint32_t, uint32_t);

void FUN_140206e10(ContainerArray& arOutContainersA, bool aSkipPlayer)
{
    ReferencePointer spworkshop;
    ReferencePointer spcont;
    Handle handle;
    AddScratch scratch;

    spcont.object = 0;
    spworkshop.object = 0;
    FUN_14000ab60(DAT_1458dfdbc, &spworkshop);

    Object* container = 0;
    Object* workshop = spworkshop.object;
    if (workshop != 0)
    {
        if (workshop->baseForm->type == 0x1f)
        {
            Handle* resolved = FUN_140411410(workshop, &handle);
            FUN_14000ac90(&resolved->value, spcont);
            container = spcont.object;
        }
        else
        {
            Object* linked = FUN_140481000(workshop, DAT_1458dffe8);
            if (linked == 0)
                goto FindLocation;

            _InterlockedIncrement(&linked->refs);
            workshop = (&spworkshop.object)[0];
            container = linked;
            (&spcont.object)[0] = linked;
        }

        if (container != 0)
        {
            uint32_t capacity = arOutContainersA.capacity;
            scratch.functor.table = DAT_142c49db8;
            scratch.functor.allocator = &arOutContainersA;
            uint32_t index = FUN_141b10d80(
                static_cast<BSTArrayBase*>(&arOutContainersA), &scratch.functor, capacity, 8);
            if (index != static_cast<uint32_t>(-1))
            {
                Object** slot = static_cast<Object**>(arOutContainersA.data) + index;
                if (slot != 0)
                {
                    slot[0] = container;
                    _InterlockedIncrement(&container->refs);
                    container = spcont.object;
                    workshop = (&spworkshop.object)[0];
                    slot[0] = container;
                }
            }
        }
    }

FindLocation:
    void* location = FUN_140208430();
    if (location != 0)
    {
        FUN_1401f9090(&arOutContainersA, location, aSkipPlayer);
    }
    else if (!aSkipPlayer)
    {
        Object* player = DAT_145aa4388;
        if (player != 0)
        {
            _InterlockedIncrement(&player->refs);
            container = spcont.object;
            workshop = spworkshop.object;
        }
        scratch.player.object = player;
        FUN_14021ecb0(&arOutContainersA, &scratch.player);
    }

    if (workshop != 0)
    {
        RefObject* ref = (RefObject*)&workshop->handleRef;
        long remaining = _InterlockedDecrement(&ref->refs);
        if ((remaining & 0x3ff) == 0)
            ref->DeleteThis();
        container = spcont.object;
    }

    if (container != 0)
    {
        RefObject* ref = (RefObject*)&container->handleRef;
        long remaining = _InterlockedDecrement(&ref->refs);
        if ((remaining & 0x3ff) == 0)
            ref->DeleteThis();
    }
}
}   // namespace f4m_140206e10

// @f4 0x140206fa0
namespace f4m_140206fa0 {
struct TESBoundObject;
struct TESObjectREFR;

struct WorkshopContainersFilter;

struct NiRefObject {
    void** methods;
    volatile long references;

    void AddRef() {
        _InterlockedIncrement(&references);
    }
    void Release() {
        if (((_InterlockedExchangeAdd(&references, -1) - 1) & 0x3ff) == 0) {
            typedef void (*Destroy)(NiRefObject*);
            reinterpret_cast<Destroy>(methods[1])(this);
        }
    }
};

struct WorkshopContainer {
    void** methods;
    char pad08[0x18];
    NiRefObject base;

    void AddRef() {
        base.AddRef();
    }
    void Release() {
        base.Release();
    }
    void Visit(void* output, WorkshopContainersFilter& filter) {
        typedef void (*Callback)(WorkshopContainer*, void*, WorkshopContainersFilter*);
        reinterpret_cast<Callback>(methods[0x368 / sizeof(void*)])(
            this, output, &filter);
    }
};

struct WorkshopContainerList {
    void* heap;
    WorkshopContainer** data;
    uint32_t capacity;
    uint32_t unk14;
    BSTArrayBase base;
};

struct WorkshopContainersFilter {
    uint32_t flags;
    uint32_t unk04;
    void* heap;
    void* unk10;
    BSTArrayBase base;
    TESBoundObject* object;
    uint32_t count;
    uint32_t unk2c;
    void* unk30;
    void* unk38;
    void* unk40;
};

extern void FUN_141b10d00(BSTArrayBase*);
extern void FUN_141b10fc0(BSTArrayBase*);
extern void FUN_141b11be0(WorkshopContainersFilter*);
extern void FUN_140206e10(WorkshopContainerList*, bool);
extern void FUN_141b114b0(WorkshopContainerList*);
extern unsigned int FUN_1403fb480(const WorkshopContainer*, const TESBoundObject*);

struct Workshop {
    static void RemoveItemFromWorkshopContainers(TESBoundObject* apObj, unsigned int auiCount);
};

// src: PC_PDB_2019 0x140206fa0
void Workshop::RemoveItemFromWorkshopContainers(TESBoundObject* apObj, unsigned int auiCount)
{
    if (!apObj || auiCount == 0)
        return;

    WorkshopContainerList sharedcontA;
    sharedcontA.heap = 0;
    sharedcontA.data = 0;
    sharedcontA.capacity = 0;
    FUN_141b10d00(&sharedcontA.base);
    FUN_140206e10(&sharedcontA, false);

    WorkshopContainer** first = sharedcontA.data;
    if (sharedcontA.base.size == 0)
        first = 0;
    WorkshopContainer** pCur = first;
    WorkshopContainer**& pIter = pCur;
    WorkshopContainer** last = 0;
    if (sharedcontA.base.size)
        last = sharedcontA.data + sharedcontA.base.size;

    for (; pIter != last; ++pIter) {
        WorkshopContainer* pRefr = *pIter;
        if (pRefr) {
            pRefr->AddRef();
            unsigned int found = FUN_1403fb480(pRefr, apObj);
            unsigned int used = auiCount;
            if (found < auiCount)
                used = found;
            if (used) {
                WorkshopContainersFilter remdata;
                uint32_t& flags = remdata.flags;
                flags &= 0x80000000u;
                flags |= 0x80000000u;
                FUN_141b10d00(&remdata.base);
                remdata.object = apObj;
                remdata.count = used;
                remdata.unk2c = 0;
                remdata.unk30 = 0;
                remdata.unk38 = 0;
                remdata.unk40 = 0;
                uint32_t output;
                pRefr->Visit(&output, remdata);
                auiCount -= used;
                if (!(remdata.flags & 0x80000000u) && !remdata.heap) {
                    FUN_141b10fc0(&remdata.base);
                } else {
                    FUN_141b11be0(&remdata);
                    remdata.base.size = 0;
                    FUN_141b10fc0(&remdata.base);
                }
            }
        }
        if (!auiCount) {
            if (pRefr)
                pRefr->Release();
            break;
        }
        if (pRefr)
            pRefr->Release();
    }

    if (sharedcontA.data) {
        WorkshopContainer** pItem = sharedcontA.data;
        if (sharedcontA.base.size != 0) {
            size_t uiLeft = sharedcontA.base.size;
            do {
                WorkshopContainer* pRefr = *pItem;
                if (pRefr)
                    pRefr->Release();
                ++pItem;
            } while (--uiLeft != 0);
        }
        FUN_141b114b0(&sharedcontA);
        sharedcontA.base.size = 0;
    }
    FUN_141b10fc0(&sharedcontA.base);
}
}   // namespace f4m_140206fa0
