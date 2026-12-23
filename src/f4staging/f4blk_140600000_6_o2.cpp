// src/f4staging/f4blk_140600000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>
#include "BSTArray.h"
#include "BSFixedString.h"
#include <new>
#include <malloc.h>
#include <string.h>

// @f4 0x140606480
namespace f4m_140606480 {
int FormatTextBuffer(char* buf, size_t size, const char* fmt, ...);

enum SEX { SEX_MALE, SEX_FEMALE };

extern const char* DAT_1437152b0[];
extern const char DAT_142cbcb50[];

class TESRace {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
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
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual const char* GetEditorID() const;
    void GetFacialBoneRegionsFilename(SEX aeSex, char* apBuffer, unsigned __int64 auiBufferSize) const;
};

// src: PC_PDB_2019 0x140606480
void TESRace::GetFacialBoneRegionsFilename(SEX aeSex, char* apBuffer, unsigned __int64 auiBufferSize) const
{
    FormatTextBuffer(apBuffer, auiBufferSize, DAT_142cbcb50, GetEditorID(), DAT_1437152b0[aeSex]);
}
}   // namespace f4m_140606480

// @f4 0x1406064f0
namespace f4m_1406064f0 {
extern "C" void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

struct BSFixedString_6064f0 { uint64_t pData; };

namespace BGSCharacterMorph {
    struct BONE_MODIFIER_MIN_MAX { float fMinY; float fMinZ; float fMaxY; float fMaxZ; };
}

enum SEX { SEX_MALE = 0, SEX_FEMALE = 1 };

struct Entry_1406064f0 { uint64_t key; void* value; Entry_1406064f0* next; };

struct Table_1406064f0 {
    uint8_t pad00[0x38];
    uint32_t unk38;
    uint32_t capacity;
    uint8_t pad40[0x8];
    Entry_1406064f0* sentinel;
    uint8_t pad50[0x8];
    Entry_1406064f0* entries;

    __forceinline Entry_1406064f0* find(const uint64_t& key)
    {
        uint32_t hash;
        FUN_141b10830(&hash, key, 0);
        Entry_1406064f0* result = 0;
        if (entries) {
            Entry_1406064f0* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

class TESRace {
public:
    uint8_t pad00[0x6a8];
    Table_1406064f0* pBodyMorphData[2];

    BGSCharacterMorph::BONE_MODIFIER_MIN_MAX* GetBodyMorphBoneModifiers(SEX aeSex, const BSFixedString_6064f0& arBoneName) const;
};

// src: PC_PDB_2019 0x1406064f0
BGSCharacterMorph::BONE_MODIFIER_MIN_MAX* TESRace::GetBodyMorphBoneModifiers(SEX aeSex, const BSFixedString_6064f0& arBoneName) const
{
    BGSCharacterMorph::BONE_MODIFIER_MIN_MAX* value = 0;
    Table_1406064f0* table = pBodyMorphData[aeSex];
    if (table) {
        Entry_1406064f0* entry = table->find(arBoneName.pData);
        if (entry)
            value = static_cast<BGSCharacterMorph::BONE_MODIFIER_MIN_MAX*>(entry->value);
    }
    return value;
}
}   // namespace f4m_1406064f0

// @f4 0x140606590
namespace f4m_140606590 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    class iterator
    {
    public:
        explicit iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& arRhs) const { return pItem != arRhs.pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        T& operator*() const { return *pItem; }
        T* operator->() const { return pItem; }

        T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }
    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }

    // Visits the elements until the functor stops.
    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = functor(*it);
            if (eResult != BSContainer::Continue)
                break;
        }
        return eResult;
    }
};

// src: PC_PDB_2019 (SEX)
enum SEX
{
    SEX_MALE = 0,
    SEX_FEMALE = 1,
    SEX_COUNT = 2,
};

class BGSTextureSet;

// src: PC_PDB_2019 (BGSCharacterMorph::Preset, 32 bytes; BGSCharacterMorph::Group, 64 bytes)
class BGSCharacterMorph
{
public:
    class Preset
    {
    public:
        BSFixedString Name;   // BGSLocalizedString
        BSFixedString cMorph;
        BGSTextureSet* pTextureSet;
        unsigned char cFlags;
        unsigned int uiID;
    };

    class Group
    {
    public:
        BSFixedString strName;
        BSTArray<Preset> PresetsA;
        BSTArray<unsigned int> SlidersA;
        unsigned short usPresetMaskID;
    };
};

// src: PC_PDB_2019 (TESRace, 1752 bytes: pFaceRelatedData[2] at 0x698)
class TESRace
{
public:
    // A race's face data for one sex (its morph groups at 0x38).
    struct FaceRelatedData
    {
        char cData[0x38];
        BSTArray<BGSCharacterMorph::Group*>* pMorphGroups;
    };

    BGSCharacterMorph::Preset* GetMorphPreset(unsigned int auiID) const;
    FaceRelatedData* GetFaceRelatedData(SEX aeSex) const { return pFaceRelatedData[aeSex]; }

    char cTESRace[0x698];
    FaceRelatedData* pFaceRelatedData[SEX_COUNT];
};

// The lambda in TESRace.cpp: keeps the preset with the ID from a morph group.
class FindMorphPresetFunctor
{
public:
    BSContainer::ForEachResult operator()(BGSCharacterMorph::Group* apGroup) const
    {
        for (BSTArray<BGSCharacterMorph::Preset>::iterator it = apGroup->PresetsA.begin(), itEnd = apGroup->PresetsA.end(); it != itEnd; ++it)
        {
            if (it->uiID == ruiID)
            {
                rpPreset = &*it;
                break;
            }
        }
        return rpPreset ? BSContainer::Stop : BSContainer::Continue;
    }

    const unsigned int& ruiID;
    BGSCharacterMorph::Preset*& rpPreset;
};

// The morph preset with the ID, from either sex's morph groups.
// src: PC_PDB_2019 0x140606590
BGSCharacterMorph::Preset* TESRace::GetMorphPreset(unsigned int auiID) const
{
    BGSCharacterMorph::Preset* pPreset = 0;
    for (unsigned int uiSex = 0; !pPreset && uiSex < SEX_COUNT; ++uiSex)
    {
        FaceRelatedData* pData = GetFaceRelatedData(static_cast<SEX>(uiSex));
        if (pData && pData->pMorphGroups)
        {
            const FindMorphPresetFunctor func = { auiID, pPreset };
            pData->pMorphGroups->ForEach(func);
        }
    }
    return pPreset;
}
}   // namespace f4m_140606590

// @f4 0x140606660
namespace f4m_140606660 {
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

extern "C" void FUN_141b0f450(void* manager, int* initState);
extern "C" void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);

struct BSFixedString_606660 {
    char* data;
};

extern "C" BSFixedString_606660& FUN_141b41e70(BSFixedString_606660& str, const char* value);

struct TESRaceFaceRelatedData {
    uint8_t pad00[0x60];
    BSFixedString_606660 name;
};

extern "C" TESRaceFaceRelatedData* FUN_14060c450(TESRaceFaceRelatedData* object);

struct TESRaceFaceData {
    uint8_t pad00[0x698];
    TESRaceFaceRelatedData* entries[1];
};

enum SEX {
    SEX_MALE = 0,
    SEX_FEMALE = 1
};

class TESRace {
public:
    void SetWrinkleMapPath(SEX aSex, char const* apPath);
};

// src: PC_PDB_2019 0x140606660
void TESRace::SetWrinkleMapPath(SEX aSex, char const* apPath)
{
    TESRaceFaceData* faceData = (TESRaceFaceData*)this;
    TESRaceFaceRelatedData* data = faceData->entries[(int)aSex];
    if (!data) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        data = (TESRaceFaceRelatedData*)FUN_141b0efd0(DAT_1438cc980, 0x68, 0, false);
        if (data)
            data = FUN_14060c450(data);
        faceData->entries[(int)aSex] = data;
    }
    FUN_141b41e70(data->name, apPath);
}
}   // namespace f4m_140606660

// @f4 0x1406066f0
namespace f4m_1406066f0 {
// Table of 32 pointer slots placed after an unnamed prefix of fields.
struct SlotTable {
    unsigned char prefix[0x3d8];
    void* slots[32];
};

int FUN_141b42170(void** slot);

uint32_t FUN_1406066f0(SlotTable* table) {
    uint32_t matches = 0;
    for (uint32_t index = 0; index < 32; ++index) {
        if (FUN_141b42170(&table->slots[index]) != 0) {
            ++matches;
        }
    }
    return matches;
}
}   // namespace f4m_1406066f0

// @f4 0x140606780
namespace f4m_140606780 {
struct BGSTextureSet;

struct BSTPointerArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

struct FaceRelatedData
{
    uint8_t pad0[0x8];
    BSTPointerArray* pTextureSets;
};

struct TESRace
{
    uint8_t pad0[0x698];
    FaceRelatedData* pFaceRelatedData[2];
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_142c496c8[];
void* FUN_14060c450(FaceRelatedData*);
void* FUN_141b0efd0(void*, int, int, int);
void FUN_141b0f450(void*, void*);
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
bool FUN_141b10f40(void*, const BSTArrayBase::IAllocatorFunctor&, uint32_t, uint32_t, uint32_t);

static inline BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>& MakeFunctor(
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> f,
    void** outPtr)
{
    *outPtr = &f;
    return *(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>*)*outPtr;
}

void FUN_140606780(TESRace* apThis, int aeSex, uint32_t auiIndex, BGSTextureSet* apTextureSet)
{
    if (apTextureSet == 0)
        return;

    FaceRelatedData* faceData = apThis->pFaceRelatedData[aeSex];
    if (faceData == 0)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

        void* mem = FUN_141b0efd0(DAT_1438cc980, 0x68, 0, 0);
        if (mem != 0)
            faceData = (FaceRelatedData*)FUN_14060c450((FaceRelatedData*)mem);
        else
            faceData = 0;

        apThis->pFaceRelatedData[aeSex] = faceData;
    }

    if (faceData->pTextureSets == 0)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

        void* mem = FUN_141b0efd0(DAT_1438cc980, 0x18, 0, 0);
        BSTPointerArray* arr = (BSTPointerArray*)mem;
        if (mem != 0)
        {
            FUN_141b10fd0((BSTArrayHeapAllocator*)arr);
            FUN_141b10d00((BSTArrayBase*)arr);
        }
        else
        {
            arr = 0;
        }
        faceData->pTextureSets = arr;
    }

    uint32_t oldSize = faceData->pTextureSets->size;
    if (oldSize <= auiIndex)
    {
        BSTPointerArray* arr = faceData->pTextureSets;
        FUN_141b10f40(&arr->size, BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(arr), arr->capacity, auiIndex + 1, 8);

        uint32_t target = auiIndex - 1;
        uint32_t cur = oldSize + 1;
        if (cur < target)
        {
            uint64_t rem = (uint32_t)(target - cur);
            do
            {
                BSTPointerArray* curArr = faceData->pTextureSets;
                void* fPtr;
                uint32_t idx = curArr->AddUninitialized(MakeFunctor(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(curArr), &fPtr), curArr->capacity, 8);
                *(void**)fPtr = DAT_142c496c8;
                new (&((BGSTextureSet**)curArr->data)[idx]) BGSTextureSet*(0);
                --rem;
            } while (rem != 0);
        }

        BSTPointerArray* lastArr = faceData->pTextureSets;
        uint32_t idx = lastArr->AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(lastArr), lastArr->capacity, 8);
        if (idx != 0xffffffff)
        {
            new (&((BGSTextureSet**)lastArr->data)[idx]) BGSTextureSet*(apTextureSet);
        }
    }
    else
    {
        ((BGSTextureSet**)faceData->pTextureSets->data)[auiIndex] = apTextureSet;
    }
}
}   // namespace f4m_140606780

// @f4 0x140606970
namespace f4m_140606970 {
// The dynamic array created for one slot.  src: reasoned name
struct SlotList {
    char pad00[0x10];
    BSTArrayBase base;  // +0x10
};

// The control block created for one table slot.  src: reasoned name
struct SlotBlock {
    char pad00[8];
    SlotList* list;  // +0x08
};

// The table that owns the slots.  src: reasoned name
struct SlotTable {
    char pad000[0x698];
    SlotBlock* slots[1];  // +0x698
};

extern "C" unsigned char DAT_1438cc980[];
extern "C" int32_t DAT_1438cce00;
extern "C" void FUN_141b0f450(void* heap, int32_t* state);
extern "C" void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, bool flag);
extern "C" SlotBlock* FUN_14060c450(SlotBlock* block);
extern "C" void FUN_141b10fd0(void* allocator);
extern "C" void FUN_141b10d00(BSTArrayBase* base);
extern "C" void FUN_140609240(SlotList* list, void* value);

// Returns the block of the indexed slot, creating it and its list on first
// use, then hands the value to the list.  src: reasoned name
void GetOrCreateSlot(SlotTable* self, int index, void* value)
{
    if (value == NULL)
        return;

    SlotBlock** slot = &self->slots[index];
    SlotBlock* block = *slot;
    if (block == NULL) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        SlotBlock* memory = (SlotBlock*)FUN_141b0efd0(DAT_1438cc980, 0x68, 0, false);
        block = memory ? FUN_14060c450(memory) : NULL;
        *slot = block;
    }

    if (block->list == NULL) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        SlotList* memory = (SlotList*)FUN_141b0efd0(DAT_1438cc980, 0x18, 0, false);
        SlotList* list = memory;
        if (list != NULL) {
            FUN_141b10fd0(list);
            FUN_141b10d00(&list->base);
        } else {
            list = NULL;
        }
        block->list = list;
    }

    FUN_140609240(block->list, &value);
}
}   // namespace f4m_140606970

// @f4 0x140606a70
namespace f4m_140606a70 {
// Returns the engine singleton.  src: reasoned name
extern "C" void* FUN_14006b2a0();

// The object's virtual table.  src: reasoned name
struct InnerVtbl;

// The object's sub-object at +0x80.  src: reasoned name
struct Inner
{
    InnerVtbl* m_pVtbl;   // 0x00
};

// The virtual table.  src: reasoned name
struct InnerVtbl
{
    char pad000[8];
    bool (*m_pfn8)(Inner* self, void* a2, int a3);   // 0x08
};

// The singleton's state.  src: reasoned name
struct Singleton
{
    char pad000[0x8b0];
    void* m_p8b0;   // 0x8b0
};

// The object.  src: reasoned name
struct Self
{
    char pad000[0x80];
    Inner m_inner;   // 0x80
};

// Checks whether the sub-object accepts the singleton's value.
// src: reasoned name
bool FUN_140606a70(Self* self)
{
    FUN_14006b2a0();
    Singleton* p = (Singleton*)FUN_14006b2a0();
    if (p->m_p8b0 == NULL)
        goto fail;

    Inner* inner = (Inner*)((char*)self + 0x80);
    if (!inner->m_pVtbl->m_pfn8(inner, p->m_p8b0, 0))
        goto fail;

    return true;
fail:
    return false;
}
}   // namespace f4m_140606a70

// @f4 0x140606ac0
namespace f4m_140606ac0 {
// FUN_140606ac0: TESRace, virtual function slot 59 (set editor ID). Copies a_name to a stack
// buffer; returns false when it already equals the current editor ID, otherwise stores it and
// returns true.

BSFixedString* FUN_141b41d40(BSFixedString* a_string, const char* a_text);
void FUN_141b41e60(BSFixedString* a_string);
void FUN_141b41e70(BSFixedString* a_string, const char* a_text);

class TESRace
{
public:
    virtual void Unk_00();

    bool FUN_140606ac0(const char* a_name);

    unsigned char pad008[0x398];
    BSFixedString editorID;
};

bool TESRace::FUN_140606ac0(const char* a_name)
{
    int length = static_cast<int>(strlen(a_name)) + 1;
    char* buffer = static_cast<char*>(_alloca(length));
    strcpy_s(buffer, length, a_name);
    BSFixedString name;
    bool same = editorID.pData == FUN_141b41d40(&name, buffer)->pData;
    FUN_141b41e60(&name);
    if (same) {
        return false;
    }
    FUN_141b41e70(&editorID, buffer);
    return true;
}
}   // namespace f4m_140606ac0

// @f4 0x140606de0
namespace f4m_140606de0 {
class BGSMovementType;

namespace Movement
{
    struct MaxSpeeds
    {
        float Speeds[7][4];
    };
}

class TESRace
{
    struct MOVEMENT_SPEED_OVERRIDE
    {
        BGSMovementType const* pMoveType;
        Movement::MaxSpeeds SpeedData;
    };

    uint8_t pad00[0x618];
    struct
    {
        MOVEMENT_SPEED_OVERRIDE* data;
        uint8_t pad08[8];
        unsigned int size;
    } SpeedOverrideA;

    bool GetMovementTypeSpeedOverrides(BGSMovementType const* apMoveType, Movement::MaxSpeeds& arOutSpeeds) const;
};

// src: PC_PDB_2019 0x140606de0
bool TESRace::GetMovementTypeSpeedOverrides(BGSMovementType const* apMoveType, Movement::MaxSpeeds& arOutSpeeds) const
{
    unsigned int index = 0;
    bool found = false;
    while (index < SpeedOverrideA.size && !found)
    {
        const MOVEMENT_SPEED_OVERRIDE* overrides = SpeedOverrideA.data;
        if (overrides[index].pMoveType == apMoveType)
        {
            for (unsigned int speed = 0; speed < 7; ++speed)
                for (unsigned int direction = 0; direction < 4; ++direction)
                    arOutSpeeds.Speeds[speed][direction] =
                        overrides[index].SpeedData.Speeds[speed][direction];
            found = true;
        }
        ++index;
    }
    return found;
}
}   // namespace f4m_140606de0

// @f4 0x140606e80
namespace f4m_140606e80 {
class BGSMovementType;

namespace Movement
{
    struct MaxSpeeds
    {
        MaxSpeeds()
        {
            for (int i = 0; i < 7; ++i)
                for (int j = 0; j < 4; ++j)
                    Speeds[i][j] = 0.0f;
        }

        MaxSpeeds(const MaxSpeeds& arSpeeds)
        {
            for (int i = 0; i < 7; ++i)
                for (int j = 0; j < 4; ++j)
                    Speeds[i][j] = arSpeeds.Speeds[i][j];
        }

        MaxSpeeds& operator=(const MaxSpeeds& arSpeeds)
        {
            for (int i = 0; i < 7; ++i)
                for (int j = 0; j < 4; ++j)
                    Speeds[i][j] = arSpeeds.Speeds[i][j];
            return *this;
        }

        float Speeds[7][4];
    };
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* QData() { return static_cast<T*>(this->data); }

    uint32_t Add(const T& aItem)
    {
        uint32_t uiCapacity = this->capacity;
        uint32_t uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), uiCapacity, sizeof(T));
        if (uiIndex != (uint32_t)-1)
            new (QData() + uiIndex) T(aItem);
        return uiIndex;
    }

    void RemoveFast(uint32_t auiIndex, uint32_t auiCount = 1)
    {
        uint32_t uiSize = size;
        uint32_t uiRemain = uiSize - auiIndex - auiCount;
        uint32_t uiMove = (uiRemain < auiCount) ? uiRemain : auiCount;
        MoveItems(QData(), auiIndex, uiSize - uiMove, uiMove, sizeof(T));
        size -= auiCount;
    }
};

class TESRace
{
public:
    struct MOVEMENT_SPEED_OVERRIDE
    {
        BGSMovementType* pMoveType;
        Movement::MaxSpeeds OverrideData;
    };

    uint8_t pad000[0x618];
    BSTArray<MOVEMENT_SPEED_OVERRIDE> SpeedOverrideA;

private:
    void SetMovementTypeSpeedOverrides(BGSMovementType* apMoveType, const Movement::MaxSpeeds* apSpeeds);
};

// src: PC_PDB_2019 0x140606e80
void TESRace::SetMovementTypeSpeedOverrides(BGSMovementType* apMoveType, const Movement::MaxSpeeds* apSpeeds)
{
    uint32_t uiSize = SpeedOverrideA.size;
    Movement::MaxSpeeds* pFound = 0;
    uint32_t i = 0;
    for (; i < uiSize; ++i)
    {
        if (SpeedOverrideA.QData()[i].pMoveType == apMoveType)
        {
            pFound = &SpeedOverrideA.QData()[i].OverrideData;
            break;
        }
    }

    if (apSpeeds)
    {
        if (!pFound)
        {
            MOVEMENT_SPEED_OVERRIDE movedata;
            memset(&movedata.OverrideData, 0, sizeof(movedata.OverrideData));
            movedata.pMoveType = apMoveType;
            movedata.OverrideData = *apSpeeds;
            SpeedOverrideA.Add(movedata);
        }
        else
        {
            *pFound = *apSpeeds;
        }
    }
    else if (pFound)
    {
        SpeedOverrideA.RemoveFast(i);
    }
}
}   // namespace f4m_140606e80
