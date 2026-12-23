// src/f4staging/f4blk_1403b0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"

// @f4 0x1403b4610
namespace f4m_1403b4610 {
class BSFixedString
{
public:
    bool operator==(const BSFixedString& other) const { return pData == other.pData; }

    void* pData;   // BSStringPool::Entry*
};

class NiNode : public NiRefObject
{
public:
    BSFixedString m_name;   // +0x10 (NiObjectNET)
};

template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* item) : current(item) {}
    bool operator!=(const BSTArrayIterator& other) const { return current != other.current; }
    BSTArrayIterator& operator++() { ++current; return *this; }
    T& operator*() const { return *current; }

private:
    T* current;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() {
        if (!size) return BSTArrayIterator<T>(nullptr);
        return BSTArrayIterator<T>(static_cast<T*>(data));
    }
    BSTArrayIterator<T> end() {
        // Q14: Select the end pointer before constructing the iterator.
        return BSTArrayIterator<T>(!size ? nullptr : static_cast<T*>(data) + size);
    }
};

struct LOADED_CELL_DATA
{
    char pad000[0xd8];
    BSTArray<NiPointer<NiNode>, BSTArrayHeapAllocator> TransitionCells;   // +0xd8
};

class TESObjectCELL
{
public:
    NiNode* GetAttachedTransitionCell(const BSFixedString& arName) const;

    char pad00[0xd0];
    LOADED_CELL_DATA* pLoadedData;   // +0xd0
};

// src: PC_PDB_2019 0x1403b4610
NiNode* TESObjectCELL::GetAttachedTransitionCell(const BSFixedString& arName) const
{
    // Q14: Save the first match and return it after the loop.
    NiNode* found = nullptr;
    if (pLoadedData) {
        for (NiNode* node : pLoadedData->TransitionCells) {
            if (node && node->m_name == arName) {
                found = node;
                break;
            }
        }
    }
    return found;
}
}   // namespace f4m_1403b4610

// @f4 0x1403b4680
namespace f4m_1403b4680 {
extern "C" {
    extern void FUN_1403cd240(void* rcx, void* rdx);
}

extern "C" void FUN_1403b4680(void* rcx, void* rdx)
{
    struct TargetObject {
        uint8_t unk00[0xd0];
        void* ptr;
    };

    TargetObject* obj = (TargetObject*)rcx;
    void* rcx_ptr = obj->ptr;

    if (rcx_ptr != nullptr && rdx != nullptr)
    {
        void* adjusted_ptr = (uint8_t*)rcx_ptr + 0xd8;
        FUN_1403cd240(adjusted_ptr, rdx);
    }
}
}   // namespace f4m_1403b4680

// @f4 0x1403b46b0
namespace f4m_1403b46b0 {
class TESObjectCELL;
class BSFadeNode;

template <class T, class Owner>
class NiTFlags {
public:
    bool GetBit(uint32_t auiBit) const { return (m_uFlags >> auiBit) & 1; }

    T m_uFlags;
};

class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual BSFadeNode* IsFadeNode();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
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
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    NiTFlags<uint64_t, NiAVObject> flags;  // +0x108
};

template <class T> class NiPointer {
public:
    T* m_pObject;
};

namespace BSPreCulledObjects {
    void UpdateIDto3DMap(uint32_t auiID, NiAVObject* apObject);
}

class TES {
public:
    bool IsCellLoaded(TESObjectCELL* apCell, bool abIgnoreBuffered);
};

extern TES* DAT_145aa4288;

// Element storage of the combined-object array (stand-in for the engine's array template).
template <class T>
class CombinedArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() const { return empty() ? 0 : static_cast<T*>(data); }
    T* end() const { return empty() ? 0 : static_cast<T*>(data) + size; }
};

class LOADED_CELL_DATA {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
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
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    CombinedArray<NiPointer<NiAVObject> > CombinedObjects;  // +0xc0
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint32_t unk210;
    uint16_t unk214;
    bool bCombinedObjectVisibilityRegistered;  // +0x216
};

class EXTERIOR_DATA {
public:
    int32_t iCellX;  // +0x00
    int32_t iCellY;  // +0x04
};

class TESForm {
public:
    virtual ~TESForm();
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

class TESFullName {
public:
    virtual ~TESFullName();
    uint64_t sFullName;
};

class TESObjectCELL : public TESForm, public TESFullName {
public:
    bool IsInterior() const { return (sCellFlags & 1) != 0; }
    int32_t GetDataX() const { return (!IsInterior() && pCellDataExterior) ? pCellDataExterior->iCellX : 0; }
    int32_t GetDataY() const { return (!IsInterior() && pCellDataExterior) ? pCellDataExterior->iCellY : 0; }

    void RegisterCombinedObjectVisibility();

    BSSpinLock GrassCreateLock;      // +0x30
    BSSpinLock GrassTaskLock;        // +0x38
    uint16_t sCellFlags;             // +0x40
    uint16_t sCellGameFlags;         // +0x42
    uint8_t cCellState;              // +0x44
    bool bAutoWaterLoaded;           // +0x45
    bool bCellDetached;              // +0x46
    void* spExtraList;               // +0x48
    EXTERIOR_DATA* pCellDataExterior;  // +0x50
    void* pCellLand;                 // +0x58
    float fWaterHeight;              // +0x60
    void* pNavMeshes;                // +0x68
    void* ReferencesA[3];            // +0x70
    void* spAutoWater;               // +0x88
    void* WaterSet[6];               // +0x90
    BSSpinLock kSpinLock;            // +0xc0
    void* pWorldSpace;               // +0xc8
    LOADED_CELL_DATA* pLoadedData;   // +0xd0
};

// src: PC_PDB_2019 0x1403b46b0
void TESObjectCELL::RegisterCombinedObjectVisibility()
{
    if (!DAT_145aa4288->IsCellLoaded(this, true))
        return;
    if (pLoadedData->bCombinedObjectVisibilityRegistered || !pLoadedData->CombinedObjects.size)
        return;

    int32_t iX = GetDataX();
    int32_t iY = GetDataY();
    uint32_t uiIndex = 0;
    for (NiPointer<NiAVObject>& spObject : pLoadedData->CombinedObjects) {
        NiAVObject* pObject = spObject.m_pObject;
        if (pObject->flags.GetBit(14) && pObject->IsFadeNode()) {
            uint32_t uiID = 0xfd000000 | (uiIndex & 0x3fff);
            int32_t iCellX = iX % 32;
            int32_t iCellY = iY % 32;
            if (iCellX < 0)
                iCellX += 32;
            if (iCellY < 0)
                iCellY += 32;
            uiID |= ((iCellX << 5) | iCellY) << 14;
            ++uiIndex;
            BSPreCulledObjects::UpdateIDto3DMap(uiID, spObject.m_pObject);
        }
    }
    pLoadedData->bCombinedObjectVisibilityRegistered = true;
}
}   // namespace f4m_1403b46b0

// @f4 0x1403b4830
namespace f4m_1403b4830 {
class Unknown1403b4830Element {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void* Unk30();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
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
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;

    bool IsFlag14Set() const { return ((unk108 >> 14) & 1) != 0; }
};

// A position in the owner's element list.
struct Unknown1403b4830Iterator {
    Unknown1403b4830Iterator(Unknown1403b4830Element** pos) : pos(pos) {}

    Unknown1403b4830Element** pos;
};

class Unknown1403b4830Owner {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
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
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    BSTArrayHeapAllocator unkC0;
    BSTArrayBase unkD0;
    uint32_t unkD4;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint32_t unk210;
    uint16_t unk214;
    bool unk216;

    Unknown1403b4830Element** Data() { return static_cast<Unknown1403b4830Element**>(unkC0.data); }
    Unknown1403b4830Iterator begin()
    {
        Unknown1403b4830Element** first = nullptr;
        if (unkD0.size) {
            first = Data();
        }
        return Unknown1403b4830Iterator(first);
    }
    Unknown1403b4830Iterator end()
    {
        Unknown1403b4830Element** last;
        if (unkD0.size == 0) {
            last = nullptr;
        } else {
            last = Data() + unkD0.size;
        }
        return Unknown1403b4830Iterator(last);
    }
};

struct Unknown1403b4830Cell {
    int32_t x;
    int32_t y;
};

void FUN_142809160(uint32_t id, uint32_t arg);


class Unknown1403b4830 {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint8_t unk40;
    uint8_t unk41;
    uint16_t unk42;
    uint32_t unk44;
    uint64_t unk48;
    Unknown1403b4830Cell* unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    Unknown1403b4830Owner* unkD0;

    int GetCellX() const { return (!(unk40 & 1) && unk50) ? unk50->x : 0; }
    int GetCellY() const { return (!(unk40 & 1) && unk50) ? unk50->y : 0; }

    void FUN_1403b4830();
};

void Unknown1403b4830::FUN_1403b4830()
{
    Unknown1403b4830Owner* owner = unkD0;
    if (!owner || !owner->unk216 || !owner->unkD0.size) {
        return;
    }
    int x = GetCellX();
    int y = GetCellY();
    uint32_t index = 0;
    Unknown1403b4830Owner* list = unkD0;
    Unknown1403b4830Iterator it = list->begin();
    Unknown1403b4830Iterator last = list->end();
    for (; it.pos != last.pos; ++it.pos) {
        Unknown1403b4830Element* element = *it.pos;       if (element->IsFlag14Set() && element->Unk30()) {
            uint32_t id = (index & 0x3fff) | 0xfd000000;
            int cellX = x % 32;
            int cellY = y % 32;
            if (cellX < 0) {
                cellX += 32;
            }
            if (cellY < 0) {
                cellY += 32;
            }
            uint32_t packed = (((cellX << 5) | cellY) << 14) | id;
            ++index;
            FUN_142809160(packed, 0);
        }
    }
    unkD0->unk216 = false;
}
}   // namespace f4m_1403b4830

// @f4 0x1403b49a0
namespace f4m_1403b49a0 {
class bhkWorld;
class ExtraCellData;

extern bhkWorld** DAT_1458d0a90;

bhkWorld* FUN_140094f80(ExtraCellData* data);

// A cell: flags at 0x40 (bit 0: interior), its interior data at 0x48.  src: modding community (F4SE TESObjectCELL)
class TESObjectCELL {
public:
    bhkWorld* GetHavokWorld();

    uint8_t GetFlags() const { return *(reinterpret_cast<const uint8_t*>(this) + 0x40); }
    ExtraCellData* GetCellData() const { return *reinterpret_cast<ExtraCellData* const*>(reinterpret_cast<const char*>(this) + 0x48); }
};

// The physics world of the cell: an interior's own, or the exterior world.  src: modding community (F4SE 0.6.23)
bhkWorld* TESObjectCELL::GetHavokWorld()
{
    if (GetFlags() & 1) {
        return FUN_140094f80(GetCellData());
    }
    return *DAT_1458d0a90;
}
}   // namespace f4m_1403b49a0

// @f4 0x1403b49c0
namespace f4m_1403b49c0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
    uint8_t pad41[0x7];
    void* m48; // +0x48
};

struct Object2
{
    void* m0; // +0x0
};

extern Object2* DAT_1458d0a90;
extern __declspec(thread) int DAT_146a8c9c0;
void* FUN_14005c2c0(void*, void*);
void* FUN_140094f80(void*);
void* FUN_140095130(void*);

void FUN_1403b49c0(Object* apArg1)
{
    void* value3;
    if ((apArg1->m40 & 1) != 0)
    {
        void* result = FUN_140094f80(apArg1->m48);
        value3 = result;
    }
    else
    {
        value3 = DAT_1458d0a90->m0;
    }
    void* result2 = FUN_140095130(apArg1->m48);
    if (value3 != 0 && result2 != 0)
    {
        int value5 = DAT_146a8c9c0;
        DAT_146a8c9c0 = 0x37;
        FUN_14005c2c0(result2, value3);
        DAT_146a8c9c0 = value5;
    }
}
}   // namespace f4m_1403b49c0

// @f4 0x1403b4a50
namespace f4m_1403b4a50 {
uint64_t FUN_140095130(uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
uint64_t FUN_141ba5830(uint64_t);
class DispatchInterface1403b4a50_38 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

void FUN_1403b4a50(uint64_t arg1)
{
    uint64_t outputValue1;
    const uint64_t value41 = *reinterpret_cast<const uint64_t*>(arg1 + 0x48);
    const uint64_t callResult81 = FUN_140095130(value41);
    if (!(callResult81 == 0)) {
        outputValue1 = callResult81;
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult81)->value);
        FUN_141ba5830(reinterpret_cast<uintptr_t>(&outputValue1));
        const uint64_t value371 = outputValue1;
        if (!(value371 == 0)) {
            const uint32_t atomicValue471 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value371)->value));
            if (!(atomicValue471 != 0)) {
                const uint64_t value531 = *reinterpret_cast<const uint64_t*>(value371);
                reinterpret_cast<DispatchInterface1403b4a50_38*>(value371)->Invoke();
            }
        }
    }
}
}   // namespace f4m_1403b4a50

// @f4 0x1403b4aa0
namespace f4m_1403b4aa0 {
// The thread's current memory context id.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

class NiAVObject;

// src: PC_PDB_2019 (bhkPickData, reduced: the hit body's collision filter info inside npResult)
class bhkPickData
{
public:
    NiAVObject* GetNiAVObject() const throw();

    char m_unk00[0xac];
    unsigned int uiHitCollisionFilterInfo;   // ac (npResult)
};

// src: PC_PDB_2019
class bhkWorld
{
public:
    bool PickObject(bhkPickData& arPickData) throw();
};

// src: PC_PDB_2019
class ExtraDataList
{
public:
    bhkWorld* GetbhkWorld() const throw();
};

// src: PC_PDB_2019 (ExteriorCellSingleton, reduced: the exterior physics world first)
struct ExteriorCellSingleton
{
    bhkWorld* pWorld;   // 00
};

// ExteriorCellSingleton::pInstanceS
extern ExteriorCellSingleton* DAT_1458d0a90;

// src: PC_PDB_2019 (LOADED_CELL_DATA, reduced; the object returned for ground hits, reasoned name)
struct LOADED_CELL_DATA
{
    char m_unk000[0x1c0];
    NiAVObject* pGroundObject;   // 1c0
};

// collision layer of the cell's ground  src: modding community (COL_LAYER 17 = L_GROUND)
enum COL_LAYER
{
    COL_LAYER_GROUND = 17
};

// src: PC_PDB_2019 (TESObjectCELL, reduced to the fields used here)
class TESObjectCELL
{
public:
    enum
    {
        CF_INTERIOR = 1
    };

    NiAVObject* Pick(bhkPickData& arResult);

    char m_unk00[0x40];
    unsigned short sCellFlags;        // 40
    unsigned short sCellGameFlags;    // 42
    char m_unk44[0x4];
    ExtraDataList* spExtraList;       // 48
    char m_unk50[0x80];
    LOADED_CELL_DATA* pLoadedData;    // d0
};

// src: PC_PDB_2019 0x1403b4aa0
NiAVObject* TESObjectCELL::Pick(bhkPickData& arResult)
{
    MemoryContextScope scope(0x32);
    bhkWorld* pWorld;
    if (sCellFlags & CF_INTERIOR)
        pWorld = spExtraList->GetbhkWorld();
    else
        pWorld = DAT_1458d0a90->pWorld;
    if (pWorld && pWorld->PickObject(arResult))
    {
        if ((COL_LAYER)(arResult.uiHitCollisionFilterInfo & 0x7f) == COL_LAYER_GROUND)
        {
            NiAVObject* pGround = 0;
            if (pLoadedData)
                pGround = pLoadedData->pGroundObject;
            return pGround;
        }
        return arResult.GetNiAVObject();
    }
    return 0;
}
}   // namespace f4m_1403b4aa0

// @f4 0x1403b4b60
namespace f4m_1403b4b60 {
extern "C" void* FUN_1403b1530(void* self);
extern "C" bool FUN_1403a3930(void* self, void* a, void* b);

extern "C" bool FUN_1403b4b60(void* self, void* a, uint32_t* out)
{
    void* result = FUN_1403b1530(self);
    if (result != nullptr) {
        return FUN_1403a3930(result, a, out);
    }
    *out = 0;
    return false;
}
}   // namespace f4m_1403b4b60

// @f4 0x1403b4bb0
namespace f4m_1403b4bb0 {
// The calling thread's current allocation context id.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Switches the thread's allocation context for as long as it lives.
struct AllocationContextScope {
    AllocationContextScope(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~AllocationContextScope() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, uint32_t* initState) throw();

// The engine's heap, set up on first use.
inline MemoryManager* GetMemoryManager() throw()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct CellData;
struct ExtraList;

CellData* FUN_1400952f0(ExtraList* list) throw();
void FUN_1400951e0(ExtraList* list, CellData* data) throw();
// Builds the data in the given memory and returns it.
CellData* FUN_140292180(void* memory, uint32_t mode) throw();

struct Cell {
    CellData* FUN_1403b4bb0(bool create) throw();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint8_t flags;
    uint8_t unk41;
    uint16_t unk42;
    uint32_t unk44;
    ExtraList* extraList;
};

// Returns the cell's data; when there is none yet and it is asked for, makes it (in allocation context 0x62).
// Cells whose first flag is set never have any.
CellData* Cell::FUN_1403b4bb0(bool create) throw()
{
    AllocationContextScope scope(0x62);
    if (flags & 1) {
        return 0;
    }
    CellData* data = FUN_1400952f0(extraList);
    if (!data && create) {
        void* memory = GetMemoryManager()->Allocate(0x20, 0, false);
        data = memory ? FUN_140292180(memory, 0) : 0;
        FUN_1400951e0(extraList, data);
    }
    return data;
}
}   // namespace f4m_1403b4bb0

// @f4 0x1403b4d40
namespace f4m_1403b4d40 {
// addr: 0x1403b4d40
// src: reasoned

float FUN_140493400(void* source);

struct Object_1403b4d40
{
    float FUN_1403b4d40() const;

    bool HasWater() const { return ((flags >> 1) & 1) != 0; }
    bool IsInterior() const { return (flags & 1) != 0; }

    uint8_t  unk00[0x40];
    uint16_t flags;       // 0x40
    uint8_t  unk42[0x1e];
    float    value;       // 0x60
    uint8_t  unk64[0x64];
    void*    source;      // 0xc8
};

float Object_1403b4d40::FUN_1403b4d40() const
{
    float result = -3.402823466e+38f;
    if (HasWater() && !IsInterior())
    {
        if (!(value >= 2147483648.0f))
        {
            result = value;
        }
        else if (source)
        {
            result = FUN_140493400(source);
        }
    }
    return result;
}
}   // namespace f4m_1403b4d40
