#include <functional>
#include <string>
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "BSTArray_inst.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"

#include "BSExtraData.h"
#include "NiTransform.h"
#include "OBJ_REFR.h"
class TESBoundObject;
extern __declspec(thread) uint32_t DAT_146a8c9c0;
class MemoryContextScope
{
    uint32_t uiPrevious;

  public:
    explicit MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = auiContext;
    }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
};

class NiAVObject : public NiRefObject
{
  public:
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v1a();
    virtual void v1b();
    virtual void v1c();
    virtual void v1d();
    virtual void v1e();
    virtual void v1f();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v2a();
    virtual void v2b();
    virtual void v2c();
    virtual void SetAppCulled(bool abCulled);
    unsigned char pad010[0x20];
    NiTransform m_kLocal;
    unsigned char pad070[0x98];
    unsigned __int64 m_uFlags;
};

template <class T> class NiPointer
{
  public:
    NiPointer(const NiPointer& arRhs)
    {
        T* pObject = arRhs.m_pObject;
        if (pObject)
            pObject->IncRefCount();
        m_pObject = pObject;
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

class ExtraDataList
{
  public:
    enum CLEAR_FOR
    {
        CLEAR_FOR_NONE,
        CLEAR_FOR_INVENTORY
    };
    void CopyList(const ExtraDataList* apSource);
    void ClearListFor(CLEAR_FOR aeFor);
    void SetCount(short asCount);
    BSExtraData* GetExtraData(unsigned char acType) const;
};

// The reference needs both virtual slots for replacing the model and its base.
class TESObjectREFR : public TESForm
{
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
    virtual void Set3D(NiAVObject* apObject, bool abQueueTasks);
    virtual void unresolved_vfunc_137();
    virtual void unresolved_vfunc_138();
    virtual void unresolved_vfunc_139();
    virtual void unresolved_vfunc_140();
    virtual void unresolved_vfunc_141();
    virtual void unresolved_vfunc_142();
    virtual void unresolved_vfunc_143();
    virtual void unresolved_vfunc_144();
    virtual void unresolved_vfunc_145();
    virtual void unresolved_vfunc_146();
    virtual void unresolved_vfunc_147();
    virtual void unresolved_vfunc_148();
    virtual void unresolved_vfunc_149();
    virtual void unresolved_vfunc_150();
    virtual void unresolved_vfunc_151();
    virtual void unresolved_vfunc_152();
    virtual void unresolved_vfunc_153();
    virtual void unresolved_vfunc_154();
    virtual void unresolved_vfunc_155();
    virtual void unresolved_vfunc_156();
    virtual void unresolved_vfunc_157();
    virtual void unresolved_vfunc_158();
    virtual void unresolved_vfunc_159();
    virtual void unresolved_vfunc_160();
    virtual void unresolved_vfunc_161();
    virtual void unresolved_vfunc_162();
    virtual void unresolved_vfunc_163();
    virtual void unresolved_vfunc_164();
    virtual void unresolved_vfunc_165();
    virtual void unresolved_vfunc_166();
    virtual void unresolved_vfunc_167();
    virtual void unresolved_vfunc_168();
    virtual void unresolved_vfunc_169();
    virtual void SetObjectReference(TESBoundObject* apObject);
    unsigned char pad020[0xa0];
    OBJ_REFR data;
    unsigned char pad0f0[0x10];
    ExtraDataList* spExtraList;
    void SetOwner(TESForm* apOwner);
};
extern TESObjectREFR* DAT_145aa4388;

class ProcessLists
{
  public:
    void KillInterfaceTempEffects();
};
extern ProcessLists* DAT_1458cee98;

// World bounds start on a 16-byte boundary in scene objects and in the local passed to CalcWorldBound.
class __declspec(align(16)) NiBound
{
  public:
    NiPoint3 m_kCenter;
    union {
        float m_fRadius;
        int m_iRadiusAsInt;
    };
    NiBound(const NiPoint3& arCenter) : m_kCenter(arCenter), m_iRadiusAsInt(0) {}
};
struct NiQuaternion
{
    float m_fW, m_fX, m_fY, m_fZ;
};
struct RotationPositionInfo
{
    NiPoint3 position;
    NiQuaternion rotation;
};
extern NiPoint3 DAT_145c08da0;
extern NiQuaternion DAT_143848c00;
extern float DAT_143807bd0;
extern float DAT_143807bb8;
extern bool DAT_143807b10;

namespace nsInventory3DManager
{
void CalcWorldBound(NiAVObject* apObject, NiBound& arBound);
}
class QueuedFile
{
  public:
    void QueueMe();
};
void* AllocateDefaultAlignedBytes(size_t aSize);
namespace nsInventory3DManager
{
class NewInventoryMenuItemLoadTask : public QueuedFile
{
  public:
    unsigned char pad000[0xd0];
    TESForm* pItemBase;
    unsigned char pad0d8[0x20];
    void* operator new(size_t aSize) { return AllocateDefaultAlignedBytes(aSize); }
    NewInventoryMenuItemLoadTask(TESForm* apItemBase, TESBoundObject* apBound, TESObjectREFR* apRef,
                                 unsigned int auiA, float afB, unsigned int auiCount);
};
}
// Assignment takes the smart pointer address and the newly allocated task.
extern NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>& FUN_140bff190(
    NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>* self,
    nsInventory3DManager::NewInventoryMenuItemLoadTask* apTask);

struct LoadedInventoryModel
{
    TESForm* pItemBase;
    TESBoundObject* pModelObj;
    NiPointer<NiAVObject> spModel;
    unsigned char pad018[0x78];
    unsigned __int64 uiHash;
    unsigned char pad098[8];
};

template <class T, class A> static inline T& ModelAt(BSTArray<T, A>& models, unsigned int index)
{
    return static_cast<T*>(models.data)[index];
}
template <class T, class A> static inline T* Back(BSTArray<T, A>& models)
{
    if (!models.size)
        return 0;
    return &ModelAt(models, models.size - 1);
}
template <class T, class A, class Pred>
static __forceinline int Find(const BSTArray<T, A>& models, const Pred& match, unsigned int startIndex = 0)
{
    int found = -1;
    const unsigned int n = models.size;
    for (unsigned int i = startIndex; i < n && found == -1; ++i)
    {
        bool bMatch = match(static_cast<const T*>(models.data)[i]);
        if (bMatch)
            found = i;
    }
    return found;
}
// Swap takes the array address before the two model indices.
extern void FUN_1412963e0(BSTArray<LoadedInventoryModel, BSTArrayHeapAllocator>* self, unsigned int aiIndex1,
                          unsigned int aiIndex2);
class TESBoundObject : public TESForm
{
};

struct ModNameHasher
{
    unsigned __int64& itemHash;
    std::hash<std::string>& hashCharFn;
};
struct ModFilter
{
    bool& skipHidden;
    ModNameHasher& hashMod;
};
struct ForEachVisitor
{
    ModFilter& func;
};
// The mod visitor receives a reference to the filter, which captures the name hasher.
extern void FUN_141291790(BSExtraData* apExtra, ForEachVisitor& arVisitor);

static inline void ForEachMod(BSExtraData* pExtra, ModNameHasher& hashMod, bool skipHidden = false)
{
    ModFilter func = {skipHidden, hashMod};
    ForEachVisitor visitor = {func};
    FUN_141291790(pExtra, visitor);
}
class Inventory3DManager
{
  public:
    unsigned char pad000[0x10];
    bool bUseBoundForScale : 1;
    NiPoint3 ModelPosition;
    unsigned char pad020[0x10];
    BSTArray<LoadedInventoryModel, BSTArrayHeapAllocator> LoadedModelsA;
    unsigned char pad048[0x60];
    NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask> spLoadTask;
    TESObjectREFR* pTempRef;
    unsigned char pad0b8[0x80];
    bool bQueueShowItem;

    void LoadInventoryItem(TESForm* apItemBase, const ExtraDataList* apExtraData, unsigned int aCount);
    void UnloadInventoryItem();

  protected:
    TESBoundObject* GetBoundObj(TESForm* apForm) const;
    void StartItemInterpolation(LoadedInventoryModel& arModel, RotationPositionInfo aStart,
                                RotationPositionInfo aFinish);
    void AddLoadedModel(TESForm* apItemBase, TESBoundObject* apBound, NiPointer<NiAVObject> aspModel,
                        unsigned __int64 auiHash);
    void SetupItemForDisplay(TESForm* apItemBase);
};

__forceinline bool IsTemporary(const TESForm* apForm)
{
    return (apForm->iFormFlags >> 14) & 1;
}
__forceinline bool UsesItemHash(const TESBoundObject* apBound)
{
    unsigned char ucType = apBound->cFormType;
    return ucType == 0x2b || ucType == 0x1d || (ucType == 0x24 && IsTemporary(apBound)) || ucType == 0x2c;
}

// src: PC_PDB_2019 0x14128a920
void Inventory3DManager::LoadInventoryItem(TESForm* apItemBase, const ExtraDataList* apExtraData,
                                           unsigned int aCount)
{
    MemoryContextScope context(0x42);
    if (DAT_143807b10 && pTempRef && apItemBase && !(spLoadTask && spLoadTask->pItemBase == apItemBase))
    {
        TESBoundObject* bound = GetBoundObj(apItemBase);
        if (pTempRef)
        {
            pTempRef->Set3D(0, true);
            pTempRef->SetOwner(DAT_145aa4388->data.pObjectReference);
            if (apExtraData)
            {
                pTempRef->spExtraList->CopyList(apExtraData);
                pTempRef->spExtraList->ClearListFor(ExtraDataList::CLEAR_FOR_INVENTORY);
            }
            pTempRef->spExtraList->SetCount(static_cast<short>(aCount));
            pTempRef->SetObjectReference(bound);
        }
        if (bound)
        {
            unsigned __int64 itemHash = std::hash<unsigned int>()(bound->GetFormID());
            std::hash<std::string> hashCharFn;
            if (pTempRef)
            {
                BSExtraData* pExtra = pTempRef->spExtraList->GetExtraData(0x35);
                if (pExtra)
                {
                    ModNameHasher hashMod = {itemHash, hashCharFn};
                    ForEachMod(pExtra, hashMod);
                }
            }
            if (bound->cFormType == 0x2c && aCount > 1)
                itemHash -= 0x52d53588154d62edui64;
            BSTArray<LoadedInventoryModel, BSTArrayHeapAllocator>& models = LoadedModelsA;
            const int iFound = Find(models, [=](const LoadedInventoryModel& rEntry) {
                return UsesItemHash(bound) ? rEntry.uiHash == itemHash : rEntry.pModelObj == bound;
            });
            if (iFound != -1 &&
                ModelAt(models, models.size - 1).spModel.m_pObject ==
                    ModelAt(models, iFound).spModel.m_pObject &&
                !(ModelAt(models, iFound).spModel->m_uFlags & 1) && !bQueueShowItem)
            {
                DAT_1458cee98->KillInterfaceTempEffects();
                AddLoadedModel(apItemBase, bound, ModelAt(LoadedModelsA, iFound).spModel, 0);
                SetupItemForDisplay(apItemBase);
            }
            else
            {
                bQueueShowItem = false;
                UnloadInventoryItem();
                if (iFound != -1)
                {
                    ModelAt(models, iFound).spModel->SetAppCulled(false);
                    FUN_1412963e0(&models, iFound, models.size - 1);
                    LoadedInventoryModel* pModel = Back(LoadedModelsA);
                    NiPoint3 offset = DAT_145c08da0;
                    if (bUseBoundForScale)
                    {
                        NiBound worldBound(offset);
                        nsInventory3DManager::CalcWorldBound(pModel->spModel, worldBound);
                        offset = worldBound.m_kCenter - pModel->spModel->m_kLocal.m_Translate;
                    }
                    RotationPositionInfo start, finish;
                    NiPoint3 delta;
                    delta.z = -DAT_143807bd0;
                    delta.y = DAT_143807bb8;
                    delta.x = 0;
                    start.position = ModelPosition + delta - offset;
                    start.rotation = DAT_143848c00;
                    finish.position = ModelPosition - offset;
                    finish.rotation = DAT_143848c00;
                    StartItemInterpolation(*pModel, start, finish);
                    pModel->spModel->SetAppCulled(false);
                    AddLoadedModel(apItemBase, bound, pModel->spModel, itemHash);
                    SetupItemForDisplay(apItemBase);
                }
                else
                {
                    FUN_140bff190(&spLoadTask, new nsInventory3DManager::NewInventoryMenuItemLoadTask(
                                                   apItemBase, bound, pTempRef, 0, 1.0f, aCount));
                    spLoadTask->QueueMe();
                }
            }
        }
        else
        {
            UnloadInventoryItem();
        }
    }
}
