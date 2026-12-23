// src/f4staging/f4blk_140600000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "BSScrapArray.h"
#include <new>

// @f4 0x1406072b0
namespace f4m_1406072b0 {
enum SEX
{
    SEX_MALE = 0,
    SEX_FEMALE = 1
};

// Q14: stand-in for the engine's BSTArray template (its inline members are not in the shared headers)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex)
    {
        return static_cast<T*>(data)[auiIndex];
    }

    uint32_t QSize() const { return size; }

    class iterator
    {
    public:
        iterator(T* apItem) : pItem(apItem) {}
        T& operator*() const { return *pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        bool operator!=(const iterator& arOther) const { return pItem != arOther.pItem; }

        T* pItem;
    };

    T* beginPtr()
    {
        if (!size)
            return 0;
        return static_cast<T*>(data);
    }

    iterator begin()
    {
        return iterator(beginPtr());
    }

    T* endPtr()
    {
        if (!size)
            return 0;
        return static_cast<T*>(data) + size;
    }

    iterator end()
    {
        return iterator(endPtr());
    }

    // Q14: the engine's inline remove (stand-in body)
    void Remove(uint32_t auiIndex, uint32_t auiCount = 1)
    {
        if (size == auiCount)
        {
            if (data)
                size = 0;
        }
        else
        {
            MoveItems(data, auiIndex, auiIndex + auiCount, size - auiIndex - auiCount, sizeof(T));
            size -= auiCount;
        }
    }
};

TESFile* FUN_140153690(TESForm* apForm, int aiIndex);
void FUN_1401549f0(uint32_t& auiFormID, TESFile* apFile);
TESForm* FUN_140152c90(uint32_t auiFormID);

class BGSColorForm : public TESForm
{
};

class BGSTextureSet : public TESForm
{
};

class BGSHeadPart : public TESForm
{
public:
    enum HeadPartType
    {
        HPT_MISC = 0
    };

    static bool GetMustHeadPartBeUnique(HeadPartType aeType);

    bool IsMale() const      { return (static_cast<unsigned int>(cFlags) >> 1) & 1; }
    bool IsFemale() const    { return (static_cast<unsigned int>(cFlags) >> 2) & 1; }
    bool IsExtraPart() const { return (static_cast<unsigned int>(cFlags) >> 3) & 1; }

    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    int8_t cFlags;
    uint8_t unk71;
    uint8_t unk72;
    uint8_t unk73;
    HeadPartType QType() const { return eType; }

    HeadPartType eType;
};

class TESActorBaseData
{
public:
    void SetFlagBit(int aiFlag, bool abSet, bool abUpdate);
};

class TESNPC : public TESForm
{
public:
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    TESActorBaseData ActorBaseData;
};

namespace BGSCharacterTint
{
    namespace Template
    {
        class Entry
        {
        public:
            virtual ~Entry();
            virtual void Unk01();
            virtual void InitItem(TESForm* apOwnerForm);
        };

        class Group
        {
        public:
            uint64_t unk00;
            uint64_t unk08;
            BSTArray<Entry*> EntriesA;
        };

        class Groups : public BSTArray<Group*>
        {
        };
    }
}

namespace BGSCharacterMorph
{
    struct Preset
    {
        uint64_t unk00;
        uint64_t unk08;
        BGSTextureSet* pTextureSet;
        uint64_t unk18;
    };

    class Group
    {
    public:
        uint64_t unk00;
        BSTArray<Preset> PresetsA;
    };
}

class TESRace
{
public:
    struct FaceRelatedData
    {
        BGSCharacterTint::Template::Groups* pTintingTemplate;
        BSTArray<BGSTextureSet*>* pFaceDetailsTextureSetsA;
        BGSTextureSet* pDefaultFaceDetailsTextureSet;
        BSTArray<TESNPC*>* pPresetNPCsA;
        BSTArray<BGSColorForm*>* pAvailableHairColorsA;
        BGSColorForm* pDefaultHairColor;
        BSTArray<BGSHeadPart*>* pHeadPartsA;
        BSTArray<BGSCharacterMorph::Group*>* pMorphGroupsA;
        void* pFacialBoneRegionsA;
        void* pNeckFatFacialBoneRegion;
        NiPoint3 kNeckFatAdjustmentScales;
        BSFixedString WrinkleMapPath;

        void InitItem(TESForm* apOwnerForm, SEX aeSex);
    };
};

// Q14: the per-sex validity test as an inline helper (stand-in body)
static inline bool IsValidHeadPartForSex(BGSHeadPart* apHeadPart, SEX aeSex)
{
    bool bValid = (apHeadPart != 0);
    if (apHeadPart)
    {
        if (apHeadPart->IsExtraPart())
            return false;
        bool bSexOk = (aeSex == SEX_MALE) ? !apHeadPart->IsFemale() : !apHeadPart->IsMale();
        if (!bSexOk)
            return false;
    }
    return bValid;
}

// Q14: carries the owner form to the id-to-form helper (stand-in type)
struct InitContext
{
    TESForm** ppOwner;
};

// Q14: the id-to-form step shared by every member as one inline helper
template <class T>
static inline bool InitItemT(T*& arForm, uint32_t& aruiID, InitContext* apContext)
{
    aruiID = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(arForm));
    if (aruiID && *apContext->ppOwner)
    {
        FUN_1401549f0(aruiID, FUN_140153690(*apContext->ppOwner, -1));
        arForm = dynamic_cast<T*>(FUN_140152c90(aruiID));
        return arForm != 0;
    }
    return true;
}

// src: PC_PDB_2019 0x1406072b0
void TESRace::FaceRelatedData::InitItem(TESForm* apOwnerForm, SEX aeSex)
{
    InitContext kContext = { &apOwnerForm };
    InitContext* pContext = &kContext;
    uint32_t uitempint = 0;

    if (pHeadPartsA)
    {
        for (uint32_t i = 0; i < pHeadPartsA->QSize(); ++i)
        {
            if (!InitItemT((*pHeadPartsA)[i], uitempint, pContext))
            {
                pHeadPartsA->Remove(i);
                --i;
                continue;
            }

            bool bValid = true;
            if (BGSHeadPart::GetMustHeadPartBeUnique((*pHeadPartsA)[i]->QType()))
            {
                for (uint32_t j = 0; bValid && j < i; ++j)
                {
                    if ((*pHeadPartsA)[j]->eType == (*pHeadPartsA)[i]->eType)
                        bValid = false;
                }
            }
            if (bValid)
                bValid = IsValidHeadPartForSex((*pHeadPartsA)[i], aeSex);

            if (!bValid)
            {
                pHeadPartsA->Remove(i);
                --i;
            }
        }
    }

    InitItemT(pDefaultHairColor, uitempint, pContext);
    InitItemT(pDefaultFaceDetailsTextureSet, uitempint, pContext);

    if (pFaceDetailsTextureSetsA)
    {
        for (int i = 0; i < static_cast<int>(pFaceDetailsTextureSetsA->QSize()); ++i)
        {
            uint32_t uiid = 0;
            if (!InitItemT((*pFaceDetailsTextureSetsA)[i], uiid, pContext))
            {
                pFaceDetailsTextureSetsA->Remove(i);
                --i;
            }
        }
    }

    if (pTintingTemplate)
    {
        for (auto* pGroup : *pTintingTemplate)
        {
            for (auto* pEntry : pGroup->EntriesA)
            {
                pEntry->InitItem(apOwnerForm);
            }
        }
    }

    if (pPresetNPCsA)
    {
        for (uint32_t i = 0; i < pPresetNPCsA->QSize(); ++i)
        {
            uint32_t uiid = 0;
            if (!InitItemT((*pPresetNPCsA)[i], uiid, pContext))
            {
                pPresetNPCsA->Remove(i);
                --i;
            }
            else
            {
                (*pPresetNPCsA)[i]->ActorBaseData.SetFlagBit(4, true, true);
            }
        }
    }

    if (pAvailableHairColorsA)
    {
        for (uint32_t i = 0; i < pAvailableHairColorsA->QSize(); ++i)
        {
            uint32_t uiid = 0;
            if (!InitItemT((*pAvailableHairColorsA)[i], uiid, pContext))
            {
                pAvailableHairColorsA->Remove(i);
                --i;
            }
        }
    }

    if (pMorphGroupsA)
    {
        for (auto* pGroup : *pMorphGroupsA)
        {
            for (auto& preset : pGroup->PresetsA)
            {
                uint32_t uiid;
                InitItemT(preset.pTextureSet, uiid, pContext);
            }
        }
    }
}
}   // namespace f4m_1406072b0

// @f4 0x140607920
namespace f4m_140607920 {
enum SEX {};

class TESForm {
public:
  virtual ~TESForm();
  void *sourceFiles;
  unsigned formFlags, formID;
};
class BGSHeadPart : public TESForm {
public:
  char partData[0x70 - sizeof(TESForm)];
  char flags;
  int type;
  bool isExtraPart() const { return ((static_cast<unsigned>(flags) >> 3) & 1) != 0; }
  bool canBeSex(int sex) const {
    if (sex == 0)
      return !((static_cast<unsigned>(flags) >> 2) & 1);
    return !((static_cast<unsigned>(flags) >> 1) & 1);
  }
};

extern bool FUN_140566c20(int aeType);

template <class T> struct PtrArray : BSTArrayHeapAllocator, BSTArrayBase {
  T *&at(unsigned i) const { return static_cast<T **>(data)[i]; }
  void removeAt(unsigned i) {
    if (size == 1) {
      if (data)
        size = 0;
    } else {
      MoveItems(data, i, i + 1, size - i - 1, sizeof(T *));
      --size;
    }
  }
};

class TESRace {
public:
  struct FaceRelatedData {
    void *pTintingTemplate;
    void *pFaceDetailsTextureSetsA;
    void *pDefaultFaceDetailsTextureSet;
    void *pPresetNPCsA;
    void *pAvailableHairColorsA;
    void *pDefaultHairColor;
    PtrArray<BGSHeadPart> *pHeadPartsA;
    void ValidateData(TESForm *apOwnerForm, SEX aeSex);
  };
};

// src: PC_PDB_2019 0x140607920
void TESRace::FaceRelatedData::ValidateData(TESForm *apOwnerForm, SEX aeSex) {
  bool bAdd = true;
  if (pHeadPartsA) {
    for (unsigned i = 0; i < pHeadPartsA->size; ++i) {
      int type = pHeadPartsA->at(i)->type;
      if (FUN_140566c20(type)) {
        for (unsigned j = 0; bAdd && j < i; ++j)
          if (pHeadPartsA->at(j)->type == pHeadPartsA->at(i)->type)
            bAdd = false;
      }
      bool bRemove = false;
      if (!bAdd) {
        bRemove = true;
      } else {
        BGSHeadPart *p = pHeadPartsA->at(i);
        bool bValid = p != 0;
        if (p && (p->isExtraPart() || !p->canBeSex(aeSex)))
          bValid = false;
        if (!bValid)
          bRemove = true;
      }
      if (bRemove) {
        bAdd = false;
        pHeadPartsA->removeAt(i);
        --i;
      } else {
        bAdd = true;
      }
    }
  }
}
}   // namespace f4m_140607920

// @f4 0x140607b20
namespace f4m_140607b20 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void FUN_141b41e60(void* string);    // destroys a string

// One entry of a named-block map (24 bytes): its name, a heap block and the chain link.
struct M7B20Entry {
    void* name;            // 00
    void* block;           // 08
    M7B20Entry* next;      // 10
};

// A map of names to heap blocks.
struct M7B20Map {
    uint32_t unk00;          // 00
    uint32_t capacity;       // 04
    uint32_t freeCount;      // 08
    uint32_t goodCount;      // 0C
    char unk10[0x10];        // 10
    M7B20Entry* entries;     // 20
    char unk28[0x08];        // 28
};

// The owner of the two maps.
struct M7B20Owner {
    void* unk00;             // 00
    M7B20Map first;          // 08
    M7B20Map second;         // 38
};

void FUN_14060cfa0(M7B20Map* map);   // frees the second map's table
void FUN_14060d070(M7B20Map* map);   // frees the first map's table

// Empties a map: frees every live entry's block and name, then marks every slot free.
__forceinline void M7B20Clear(M7B20Map* map)
{
    M7B20Entry* entry = map->entries;
    if (entry) {
        uint32_t remaining = map->capacity;
        while (remaining) {
            --remaining;
            if (entry->next) {
                void* block = entry->block;
                if (DAT_1438cce00 != 2) {
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                }
                DAT_1438cc980.Deallocate(block, false);
                entry->next = NULL;
                FUN_141b41e60(entry);
            }
            ++entry;
        }
    } else {
        map->capacity = 0;
    }
    map->freeCount = map->capacity;
    map->goodCount = map->capacity;
}

// src: reasoned name (clears two named-block maps; the real name is not known yet).
// Empties both maps, then frees their tables.
void FUN_140607b20(M7B20Owner* owner)
{
    M7B20Map* first = &owner->first;
    M7B20Clear(first);
    M7B20Map* second = &owner->second;
    M7B20Clear(second);
    FUN_14060cfa0(second);
    FUN_14060d070(first);
}
}   // namespace f4m_140607b20

// @f4 0x140607c60
namespace f4m_140607c60 {
struct QueuedFile;
struct InstanceData;
struct BGSTextureSet;
enum TaskPriority { normalPriority };

struct BGSPreloadable {
    virtual ~BGSPreloadable();
    virtual unsigned GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void CopyComponent(void*, void*);
    virtual void CopyComponent(void*);
    virtual void QueueModelsImpl(void* queued, TaskPriority priority, QueuedFile* file,
                                 const InstanceData* instance);
};
struct DebrisForm {
    void* formData[4];
    BGSPreloadable preload;
};
struct ImpactDataSet {
    void* formData[4];
    BGSPreloadable preload;
};
struct ExplosionForm {
    void* boundObjectData[24];
    BGSPreloadable preload;
};
struct BodyPart {
    char dismembermentData[0x140];
    BGSTextureSet* meatCap;
    BGSTextureSet* meatCollar;
};
struct BodyPartData {
    void* modelData[11];
    BodyPart* parts[26];
};
extern BodyPartData* DAT_1459da300;
extern void FUN_1404c3d90(BGSTextureSet*, TaskPriority, QueuedFile*, const InstanceData*);

struct RaceFormComponents {
    virtual ~RaceFormComponents();
    char formComponents[0xb0];
};
struct TESRace : RaceFormComponents, BGSPreloadable {
    virtual void QueueModelsImpl(void* queued, TaskPriority priority, QueuedFile* file,
                                 const InstanceData* instance);
    char skeletonModels[4][0x30];
    char movementAndBodyParameters[0x88];
    ExplosionForm* crippleExplosion;
    DebrisForm* crippleDebris;
    struct ImpactDataSet* crippleImpact;
    float crippleScale;
    int crippleCounts;
    ExplosionForm* dismemberExplosion;
    DebrisForm* dismemberDebris;
    ImpactDataSet* dismemberImpact;
    float dismemberScale;
    int dismemberCounts;
    ExplosionForm* explosion;
    DebrisForm* explosionDebris;
    ImpactDataSet* explosionImpact;
    float explosionScale;
    int explosionCounts;
    ExplosionForm* subsegmentExplosion;
    char textureAndBehaviorModels[0x108];
    BodyPartData* bodyParts;
    void* soundAndMaterialData[7];
    BGSTextureSet* meatCap;
    BGSTextureSet* meatCollar;
};

// src: RTTI TESRace and the BGSPreloadable QueueModelsImpl slot
void TESRace::QueueModelsImpl(void* queued, TaskPriority priority,
                   QueuedFile* file, const InstanceData* instance) {
    if (explosionDebris)
        explosionDebris->preload.QueueModelsImpl(queued, priority, file, 0);
    if (explosion)
        explosion->preload.QueueModelsImpl(queued, priority, file, 0);
    if (dismemberDebris)
        dismemberDebris->preload.QueueModelsImpl(queued, priority, file, 0);
    if (dismemberExplosion)
        dismemberExplosion->preload.QueueModelsImpl(queued, priority, file, 0);
    if (dismemberImpact)
        dismemberImpact->preload.QueueModelsImpl(queued, priority, file, 0);
    if (crippleDebris)
        crippleDebris->preload.QueueModelsImpl(queued, priority, file, 0);
    if (crippleExplosion)
        crippleExplosion->preload.QueueModelsImpl(queued, priority, file, 0);
    if (crippleImpact)
        crippleImpact->preload.QueueModelsImpl(queued, priority, file, 0);
    if (explosionImpact)
        explosionImpact->preload.QueueModelsImpl(queued, priority, file, 0);
    if (subsegmentExplosion)
        subsegmentExplosion->preload.QueueModelsImpl(queued, priority, file, 0);
    if (meatCap) FUN_1404c3d90(meatCap, priority, file, 0);
    if (meatCollar) FUN_1404c3d90(meatCollar, priority, file, 0);
    BodyPartData* data = bodyParts ? bodyParts : DAT_1459da300;
    if (data) {
        for (unsigned i = 0; i < 26; ++i) {
            BodyPart* part = data->parts[i];
            if (part) {
                if (part->meatCap) FUN_1404c3d90(part->meatCap, priority, file, 0);
                if (part->meatCollar) FUN_1404c3d90(part->meatCollar, priority, file, 0);
            }
        }
    }
}
}   // namespace f4m_140607c60

// @f4 0x140607ec0
namespace f4m_140607ec0 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int FUN_140607ec0(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_140607ec0

// @f4 0x140607ef0
namespace f4m_140607ef0 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int FUN_140607ef0(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_140607ef0

// @f4 0x140607fb0
namespace f4m_140607fb0 {
struct Object;

struct Object
{
	unsigned __int64 u0;
};

void FUN_140054d90(unsigned __int64, unsigned __int64, float);

unsigned int FUN_140607fb0(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_140054d90(apThis->u0 + 0xa8, auiArg1, 0.0f);
	return 1;
}
}   // namespace f4m_140607fb0

// @f4 0x140607ff0
namespace f4m_140607ff0 {
class TESFile;

// A game form.  src: RTTI (TESForm)
class TESForm {
public:
    virtual ~TESForm();

    TESFile* GetFile(int32_t index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);
    static TESForm* GetFormByNumericID(uint32_t formID);
};

// A keyword form.  src: RTTI (BGSKeyword)
class BGSKeyword : public TESForm {
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown140607ff0Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// A BSScrapArray of keywords.
struct Unknown140607ff0Array {
    BGSKeyword*& operator[](uint32_t index) const { return static_cast<BGSKeyword**>(allocator.data)[index]; }

    void Add(BGSKeyword* const& item)
    {
        Unknown140607ff0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(BGSKeyword*));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<BGSKeyword**>(allocator.data) + index) BGSKeyword*(item);
        }
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// The lambda that resolves a race's keywords: it captures the form whose file the keyword ids were read from.
struct Unknown140607ff0 {
    // Copies the keywords into the output array; while the form is being loaded, the entries still hold form ids,
    // which are resolved through the form's file first and dropped when they name no keyword.
    // src: PC_PDB_2019 0x140607ff0
    void FUN_140607ff0(const Unknown140607ff0Array& arKeywordToInitA, Unknown140607ff0Array& arOutputA) const;

    TESForm* form;
};

void Unknown140607ff0::FUN_140607ff0(const Unknown140607ff0Array& arKeywordToInitA, Unknown140607ff0Array& arOutputA) const
{
    for (uint32_t i = 0; i < arKeywordToInitA.base.size; ++i) {
        BGSKeyword* keyword = arKeywordToInitA[i];
        TESForm* owner = form;
        uint32_t uitemp = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(keyword));
        if (uitemp && owner) {
            TESForm::AddCompileIndex(uitemp, owner->GetFile(-1));
            keyword = dynamic_cast<BGSKeyword*>(TESForm::GetFormByNumericID(uitemp));
            if (!keyword) {
                continue;
            }
        }
        arOutputA.Add(keyword);
    }
}
}   // namespace f4m_140607ff0
