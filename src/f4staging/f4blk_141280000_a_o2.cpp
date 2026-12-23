// src/f4staging/f4blk_141280000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include <intrin.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "TESForm.h"

// @f4 0x14128a280
namespace f4m_14128a280 {
class MemoryManager;
struct Record_140080790;
void ClearEmbeddedList(Record_140080790 *);
namespace BSCRC32 { void GenerateCRC(unsigned int &, unsigned __int64, unsigned int); }
void FUN_14128a280(uint8_t *self);
class MemoryManager {
    friend void FUN_14128a280(uint8_t *self);
public:
    void Deallocate(void *, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t DAT_142c5fba8;
extern uint8_t DAT_142d88db8;
extern int DAT_143807fc4;
extern int DAT_143807fc8;
extern uint8_t * DAT_143807fd0;
extern int64_t DAT_143807fe0;
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern int64_t * DAT_1458cd0a0;
extern int64_t * DAT_1458cf070;
extern int64_t * DAT_1458d0800;

void FUN_1401a5f50(uint8_t *);
void FUN_14054a210(uint8_t *);
void FUN_141294ee0(uint8_t *, uint32_t, uint32_t);

void FUN_141b10fc0(uint8_t *);
void FUN_141b111f0(uint8_t *);
void FUN_141b11250(uint8_t *);
void FUN_141b41e60(uint8_t *);

void FUN_14128a280(uint8_t *self)
{
    int *v2;
    uint8_t *_Src;
    uint8_t *v3;
    uint64_t *v4;
    int64_t *v5;
    int64_t *_Dst;
    uint32_t home_8 [2];

    *(uint8_t ***)self = (uint8_t **)(&DAT_142d88db8);
    BSCRC32::GenerateCRC(*(unsigned int *)(home_8), (uint64_t)self, 0);
    if (DAT_143807fe0 != 0) {
        _Dst = (int64_t *)((uint64_t)(DAT_143807fc4 - 1U & home_8[0]) * 0x10 + DAT_143807fe0);
        if (_Dst[1] != 0) {
            v5 = (int64_t *)0x0;
            do {
                if ((uint8_t *)*_Dst == self) {
                    _Src = (uint8_t *)_Dst[1];
                    if (_Src == DAT_143807fd0) {
                        if (v5 != (int64_t *)0x0) {
                            v5[1] = (int64_t)DAT_143807fd0;
                        }
                        _Dst[1] = 0;
                    }
                    else {
                        _Dst[1] = 0;
                        memcpy_s(_Dst,0x10,_Src,0x10);
                        *(uint64_t *)(_Src + 8) = 0;
                    }
                    DAT_143807fc8 = DAT_143807fc8 + 1;
                    break;
                }
                v5 = _Dst;
                _Dst = (int64_t *)_Dst[1];
            } while (_Dst != (int64_t *)DAT_143807fd0);
        }
    }
    (*(void (**)(int64_t *))(*DAT_1458cf070 + 0x10))(DAT_1458cf070);
    (*(void (**)(int64_t *))(*DAT_1458cd0a0 + 0x10))(DAT_1458cd0a0);
    (*(void (**)(int64_t *))(*DAT_1458d0800 + 0x10))(DAT_1458d0800);
    FUN_14054a210 ((uint8_t *)(self + 0xf8));
    FUN_1401a5f50((uint8_t *)(self + 200));
    FUN_141b41e60((uint8_t *)(self + 0xc0));
    v3 = *(uint8_t **)(self + 0xb8);
    if (v3 != (uint8_t *)0x0) {
        if (_InterlockedDecrement((long *)&*(int *)v3) == 0) {
            ClearEmbeddedList((Record_140080790 *)(v3));
            if (DAT_1438cce00 != 2) {
                MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
            }
            ((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Deallocate((void *)(v3), false);
        }
    }
    v4 = *(uint64_t **)(self + 0xa8);
    if (v4 != (uint64_t *)0x0) {
        v2 = (int *)(v4 + 6);
        if (_InterlockedDecrement((long *)&*v2) == 0) {
            (*(void (**)(uint64_t *, uint64_t))*v4)(v4,1);
        }
    }
    if (*(int64_t *)(self + 0x30) != 0) {
        FUN_141294ee0((uint8_t *)(self + 0x30),0, *(uint32_t *)(self + 0x40));
        FUN_141b111f0((uint8_t *)(self + 0x30));
        *(uint32_t *)(self + 0x40) = 0;
    }
    FUN_141b10fc0((uint8_t *)(self + 0x40));
    FUN_141b11250((uint8_t *)(self + 0x30));
    *(uint8_t ***)self = (uint8_t **)(&DAT_142c5fba8);
    return;
}
}   // namespace f4m_14128a280

// @f4 0x14128a440
namespace f4m_14128a440 {
// src: PC_PDB_2019 0x14128a440 (declaration types; members are read and written at byte offsets)

extern float DAT_143807c90;
extern float DAT_143807ca8;
extern uint64_t DAT_145aa4388;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_1438cce00[];
uint8_t* FUN_1401251b0(uint8_t*, uint8_t*);
uint8_t* FUN_1403eb590(uint8_t*);
uint8_t* FUN_141b0efd0(uint8_t*, uint64_t, uint32_t, bool);
void FUN_140153f00(uint8_t*);
void FUN_14047f0e0(uint8_t*, uint8_t*);
void FUN_141b0f450(uint8_t*, uint8_t*);

void FUN_14128a440(uint8_t* self)
{
    uint8_t* v0;
    float t0;
    float t1;
    uint8_t* r2;
    uint8_t* r3;
    t0 = DAT_143807ca8;
    t1 = DAT_143807c90;
    *(uint32_t*)(self + 0x1c) = 0x3f800000;
    *(float*)(self + 0x14) = t1;
    *(float*)(self + 0x18) = t0;
    *(uint8_t*)(self + 0x10) = (uint8_t)(((uint8_t*)(self + 0x10))[0] | (uint8_t)0x10);
    if ((*(uint32_t*)DAT_1438cce00 != 2)) {
        FUN_141b0f450(DAT_1438cc980, DAT_1438cce00);
    }
    r2 = FUN_141b0efd0(DAT_1438cc980, (uint64_t)0x110, 0x10, true);
    if (((uint64_t)r2 != (uint64_t)0)) {
        r3 = FUN_1403eb590(r2);
        v0 = r3;
    } else {
        v0 = 0;
    }
    *(uint64_t*)(self + 0xb0) = (uint64_t)v0;
    FUN_140153f00(v0);
    FUN_14047f0e0((uint8_t*)*(uint64_t*)(self + 0xb0), (uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)DAT_145aa4388 + 0xe0));
    FUN_1401251b0((self + 0xb8), (uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0xb0) + 0x100));
    *(uint64_t*)(self + 0x124) = (uint64_t)0;
    *(uint8_t*)(self + 0x139) = (uint8_t)0x0;
}
}   // namespace f4m_14128a440

// @f4 0x14128a520
#pragma push_macro("DAT_142c4b194")
#pragma push_macro("DAT_142c4b1ec")
#pragma push_macro("DAT_145b5b6d8")
#pragma push_macro("DAT_146721cc8")
namespace f4m_14128a520 {
struct BGSInventoryItem
{
    void* pObject;
    void* spStackData;
};

struct InventoryItemStack
{
    char pad[0x20];
    unsigned int uiCount;
};

struct ExtraDataList;
struct TESForm;
struct NiAVObject;

struct LoadedInventoryModel
{
    char pad[0x10];
    NiAVObject* pObject;
    char remaining[0x88];
};

struct LoadedModelsArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

namespace nsInventory3DManager
{

    struct NewInventoryMenuItemLoadTask
    {
        char pad[0x34];
        int eState;
    };
}

struct NiUpdateData
{
    float fTime;
    char pad[4];
    void* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
};

struct Inventory3DManager
{
    char base[0x10];
    signed char bUseBoundForScale : 1;
    signed char bStartedZoomThisFrame : 1;
    signed char bUseStoredModelPosition : 1;
    signed char bRotating : 1;
    signed char bModelPositionInScreenCoords : 1;
    signed char bCenterOnBoundCenter : 1;
    NiPoint3 ModelPosition;
    float ModelScale;
    __declspec(align(16)) LoadedModelsArray LoadedModelsA;
    char pad48[0x60];
    nsInventory3DManager::NewInventoryMenuItemLoadTask* spLoadTask;
    char padB0[0x18];
    BGSInventoryItem QueuedDisplayItem;
    unsigned int uiItemExtraIndex;
    char padDC[4];
    TESForm* pItemBase;
    char padE8[0x50];
    bool bQueueShowItem;

    void Display();
};

extern "C" void FUN_1401a5f50(BGSInventoryItem* item);
extern "C" void FUN_1401a6120(BGSInventoryItem* item, const BGSInventoryItem* source);
extern "C" ExtraDataList* FUN_1401a6e50(BGSInventoryItem* item, unsigned int extraIndex);
extern "C" InventoryItemStack* FUN_1401a7c70(BGSInventoryItem* item, unsigned int extraIndex);
extern "C" void FUN_141289e70(LoadedInventoryModel* model);
extern "C" void FUN_14128a920(Inventory3DManager* manager, TESForm* item, const ExtraDataList* extraData, unsigned int count);
extern "C" void FUN_14128c6e0(Inventory3DManager* manager);
extern "C" void FUN_14128d6b0(Inventory3DManager* manager);
extern "C" void FUN_141ba3be0(NiAVObject* object, NiUpdateData* update);
extern "C" bool FUN_141ca7d20(nsInventory3DManager::NewInventoryMenuItemLoadTask* task);
static LoadedInventoryModel* lastModel_14128a520(LoadedModelsArray& a)
{
    return static_cast<LoadedInventoryModel*>(a.data) + (a.size - 1);
}

extern "C" uint8_t DAT_146721cb8[];
#define DAT_146721cc8 (*(unsigned int*)(DAT_146721cb8 + 0x10))
extern "C" uint8_t DAT_145b5b6c8[];
#define DAT_145b5b6d8 (*(unsigned __int64*)(DAT_145b5b6c8 + 0x10))
extern "C" uint8_t DAT_142c4b1dc[];
#define DAT_142c4b1ec (*(const float*)(DAT_142c4b1dc + 0x10))
extern "C" uint8_t DAT_142c4b184[];
#define DAT_142c4b194 (*(const float*)(DAT_142c4b184 + 0x10))

// src: PC_PDB_2019 0x14128a520
void Inventory3DManager::Display()
{
    unsigned int zero = 0;
    if (bQueueShowItem)
    {
        FUN_14128c6e0(this);
        unsigned int uiCount = FUN_1401a7c70(&QueuedDisplayItem, uiItemExtraIndex)->uiCount;
        const ExtraDataList* ExtraDataAt = FUN_1401a6e50(&QueuedDisplayItem, uiItemExtraIndex);
        FUN_14128a920(this, pItemBase, ExtraDataAt, uiCount);
        BGSInventoryItem clearedItem = { reinterpret_cast<void*>(static_cast<unsigned __int64>(zero)),
                                         reinterpret_cast<void*>(static_cast<unsigned __int64>(zero)) };
        FUN_1401a6120(&QueuedDisplayItem, &clearedItem);
        FUN_1401a5f50(&clearedItem);
        uiItemExtraIndex = zero;
        pItemBase = reinterpret_cast<TESForm*>(static_cast<unsigned __int64>(zero));
        bQueueShowItem = false;
    }

    nsInventory3DManager::NewInventoryMenuItemLoadTask* m_pObject = spLoadTask;
    if (m_pObject != nullptr && m_pObject->eState == 5 && FUN_141ca7d20(m_pObject))
        FUN_14128d6b0(this);

    for (unsigned int i = zero; i < LoadedModelsA.size; ++i)
        FUN_141289e70(static_cast<LoadedInventoryModel*>(LoadedModelsA.data) + i);

    DAT_146721cc8 = zero;
    if (spLoadTask == nullptr && LoadedModelsA.size != zero)
    {
        if (!bQueueShowItem)
        {
            NiUpdateData update;
            __int64 iLastTime = static_cast<__int64>(DAT_145b5b6d8);
            update.fTime = static_cast<float>(iLastTime);
            if (iLastTime < 0)
                update.fTime += DAT_142c4b1ec;
            update.fTime *= DAT_142c4b194;
            LoadedInventoryModel* pBuffer = static_cast<LoadedInventoryModel*>(LoadedModelsA.data);
            update.pCamera = reinterpret_cast<void*>(static_cast<unsigned __int64>(zero));
            update.Flags = zero;
            update.RenderObjects = zero;
            update.FadeNodeDepth = zero;
            FUN_141ba3be0(lastModel_14128a520(LoadedModelsA)->pObject, &update);
        }
    }
    DAT_146721cc8 = 1;
}
}   // namespace f4m_14128a520
#pragma pop_macro("DAT_142c4b194")
#pragma pop_macro("DAT_142c4b1ec")
#pragma pop_macro("DAT_145b5b6d8")
#pragma pop_macro("DAT_146721cc8")

// @f4 0x14128a6a0
namespace f4m_14128a6a0 {
class TESObjectREFR;

template <class T, class Untyped> class BSPointerHandle {
public:
    BSPointerHandle(const BSPointerHandle &r) : handle(r.handle) {}
    unsigned int handle;
};
template <int A, int B> class BSUntypedPointerHandle {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;

class TESObjectREFR : public TESForm {
public:
    virtual void unresolved_vfunc_74();
    virtual void unresolved_vfunc_75();
    virtual void unresolved_vfunc_76();
    virtual void unresolved_vfunc_77();
    virtual void unresolved_vfunc_78();
    virtual void unresolved_vfunc_79();
    virtual void unresolved_vfunc_80();
    virtual void unresolved_vfunc_81();
    virtual void unresolved_vfunc_82();
    virtual void unresolved_vfunc_83();
    virtual void unresolved_vfunc_84();
    virtual void unresolved_vfunc_85();
    virtual void unresolved_vfunc_86();
    virtual void unresolved_vfunc_87();
    virtual void unresolved_vfunc_88();
    virtual void unresolved_vfunc_89();
    virtual void unresolved_vfunc_90();
    virtual void unresolved_vfunc_91();
    virtual void unresolved_vfunc_92();
    virtual void unresolved_vfunc_93();
    virtual void unresolved_vfunc_94();
    virtual void unresolved_vfunc_95();
    virtual void unresolved_vfunc_96();
    virtual void unresolved_vfunc_97();
    virtual void unresolved_vfunc_98();
    virtual void unresolved_vfunc_99();
    virtual void unresolved_vfunc_100();
    virtual void unresolved_vfunc_101();
    virtual void unresolved_vfunc_102();
    virtual void unresolved_vfunc_103();
    virtual void unresolved_vfunc_104();
    virtual void unresolved_vfunc_105();
    virtual void unresolved_vfunc_106();
    virtual void unresolved_vfunc_107();
    virtual void unresolved_vfunc_108();
    virtual void unresolved_vfunc_109();
    virtual void unresolved_vfunc_110();
    virtual void unresolved_vfunc_111();
    virtual void unresolved_vfunc_112();
    virtual void unresolved_vfunc_113();
    virtual void unresolved_vfunc_114();
    virtual void unresolved_vfunc_115();
    virtual void unresolved_vfunc_116();
    virtual void unresolved_vfunc_117();
    virtual void unresolved_vfunc_118();
    virtual void unresolved_vfunc_119();
    virtual void unresolved_vfunc_120();
    virtual void unresolved_vfunc_121();
    virtual void unresolved_vfunc_122();
    virtual void unresolved_vfunc_123();
    virtual void unresolved_vfunc_124();
    virtual void unresolved_vfunc_125();
    virtual void unresolved_vfunc_126();
    virtual void unresolved_vfunc_127();
    virtual void unresolved_vfunc_128();
    virtual void unresolved_vfunc_129();
    virtual void unresolved_vfunc_130();
    virtual void unresolved_vfunc_131();
    virtual void unresolved_vfunc_132();
    virtual void unresolved_vfunc_133();
    virtual void unresolved_vfunc_134();
    virtual void unresolved_vfunc_135();
    virtual void unresolved_vfunc_136(void *apNew3D, bool abFlag);
    RefHandle GetHandle();
};

namespace DeferredDeleter {
void Add(const RefHandle &ahRef);
}

class BGSCreatedObjectManager {
public:
    void DecrementRef(class AlchemyItem *apAlchItem);
};
extern BGSCreatedObjectManager *DAT_1458d0788;
extern bool FUN_140153cc0(const TESForm *self);

namespace Interface3D {
class Renderer {
public:
    static Renderer *GetByName(const BSFixedString &astrName);
    void Offscreen_Clear3D();
    void Offscreen_ClearLights();
};
}

class BSInputEventUser {
public:
    virtual ~BSInputEventUser();
    bool bUserEventEnabled;
};

struct LoadedInventoryModel {
    TESForm *pItemBase;      // 0x0
    TESForm *pModelObj;      // 0x8
    NiRefObject *spModel;    // 0x10
    unsigned char pad[0x88];

    static bool IsTemporary(const TESForm *f) { return (f->iFormFlags >> 14) & 1; }
    __forceinline void Destroy() {
        if (pModelObj && IsTemporary(pModelObj))
            delete pModelObj;
        if (spModel)
            spModel->DecRefCount();
        TESForm *item = pItemBase;
        if (item && FUN_140153cc0(item) && item->cFormType == 0x30)
            DAT_1458d0788->DecrementRef(reinterpret_cast<AlchemyItem *>(item));
    }
};

template <class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    T *begin() const {
        T *first;
        if (!size)
            first = 0;
        else
            first = static_cast<T *>(data);
        return first;
    }
    T *end() const {
        T *last;
        if (!size)
            last = 0;
        else
            last = static_cast<T *>(data) + size;
        return last;
    }
    __forceinline void Clear() {
        T *items = static_cast<T *>(data);
        if (items) {
            unsigned int n = size;
            for (unsigned int i = 0; i < n; ++i, ++items)
                items->Destroy();
            size = 0;
        }
    }
};

class Inventory3DManager : public BSInputEventUser {
public:
    void End3D();
    void UnloadInventoryItem();

protected:
    void UnloadModel(LoadedInventoryModel &aLoadedModel);

public:
    unsigned char pad_011[0x1f];
    BSTArray<LoadedInventoryModel> LoadedModelsA;  // 0x30
    unsigned char pad_048[0x68];
    TESObjectREFR *pTempRef;  // 0xb0
    unsigned char pad_0b8[0x8];
    BSFixedString str3DRendererName;  // 0xc0
    unsigned char pad_0c8[0x74];
    bool AddedLightsToScene;  // 0x13c
};

// src: PC_PDB_2019 0x14128a6a0
void Inventory3DManager::End3D() {
    UnloadInventoryItem();
    Interface3D::Renderer *pRenderer = Interface3D::Renderer::GetByName(str3DRendererName);
    if (pRenderer) {
        pRenderer->Offscreen_Clear3D();
        pRenderer->Offscreen_ClearLights();
        AddedLightsToScene = false;
        if (pTempRef)
            pTempRef->unresolved_vfunc_136(0, true);
    }
    LoadedInventoryModel *it = LoadedModelsA.begin();
    LoadedInventoryModel *last = LoadedModelsA.end();
    LoadedInventoryModel **pit = &it;
    for (; *pit != last; ++*pit)
        UnloadModel(**pit);
    LoadedModelsA.Clear();
    DeferredDeleter::Add(pTempRef->GetHandle());
    pTempRef = 0;
}
}   // namespace f4m_14128a6a0

// @f4 0x14128a810
namespace f4m_14128a810 {
class TESForm;
class ExtraDataList;

namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

class BGSInventoryItem {
public:
    class Stack {
    public:
        virtual ~Stack();
        uint32_t refCount;
        Stack* spNextStack;
        ExtraDataList* spExtra;
        uint32_t uiCount;
    };

    template <class Visitor>
    void ForEachStack(Visitor& visitor) const
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        const Stack* stack = spStackData;
        while (result == BSContainer::kContinue && stack) {
            result = visitor(*stack);
            stack = stack->spNextStack;
        }
    }

    TESForm* pObject;
    Stack* spStackData;
};

class BGSInventoryInterface {
public:
    const BGSInventoryItem* RequestInventoryItem(const unsigned int& handle) const;
};

extern "C" BGSInventoryInterface* DAT_1458d4980;
void* GetIndexedStackNodeValue(const void* item, unsigned int index);

class InventoryUserUIInterfaceEntry {
    class StackIndexArray {
        enum { kInline = 0x80000000u };
        uint32_t capacity;
        union {
            uint16_t inlineData[4];
            const uint16_t* heapData;
        };
        BSTArrayBase items;

    public:
        const uint16_t& operator[](uint32_t index) const
        {
            return (capacity & kInline ? inlineData : heapData)[index];
        }
        uint32_t Size() const { return items.size; }
    };

    template <class Function>
    struct SelectedStackVisitor {
        const StackIndexArray& indices;
        Function& function;
        uint32_t selection;
        uint32_t stackIndex;

        BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& stack)
        {
            BSContainer::ForEachResult result = BSContainer::kContinue;
            if (indices[selection] == stackIndex) {
                function(stack);
                if (++selection == indices.Size())
                    result = BSContainer::kStop;
            }
            ++stackIndex;
            return result;
        }
    };

public:
    unsigned int hInvHandle;
    StackIndexArray usStackIndexA;

    template <class Function>
    void ForEachSelectedStack(Function& function) const
    {
        const BGSInventoryItem* item = DAT_1458d4980->RequestInventoryItem(hInvHandle);
        if (item) {
            SelectedStackVisitor<Function> visit = {usStackIndexA, function, 0, 0};
            item->ForEachStack(visit);
        }
    }
};

struct CollectStackData {
    const ExtraDataList*& extra;
    short& count;

    void operator()(const BGSInventoryItem::Stack& stack)
    {
        if (!extra)
            extra = stack.spExtra;
        count += static_cast<short>(stack.uiCount);
    }
};

class Inventory3DManager {
public:
    void LoadInventoryItem(const InventoryUserUIInterfaceEntry& arEntry);
    void LoadInventoryItem(TESForm* form, const ExtraDataList* extra, unsigned int count);
};

// src: PC_PDB_2019 0x14128a810
void Inventory3DManager::LoadInventoryItem(const InventoryUserUIInterfaceEntry& arEntry)
{
    const BGSInventoryItem* item = DAT_1458d4980->RequestInventoryItem(arEntry.hInvHandle);
    if (item) {
        short count = 0;
        const ExtraDataList* pextra = nullptr;
        CollectStackData collectStack = {pextra, count};
        arEntry.ForEachSelectedStack(collectStack);
        const unsigned int stackIndex = arEntry.usStackIndexA[0];
        TESForm* form = item->pObject;
        const unsigned int itemCount = count;
        const ExtraDataList* stackExtra = static_cast<const ExtraDataList*>(GetIndexedStackNodeValue(item, stackIndex));
        LoadInventoryItem(form, stackExtra, itemCount);
    }
}
}   // namespace f4m_14128a810
