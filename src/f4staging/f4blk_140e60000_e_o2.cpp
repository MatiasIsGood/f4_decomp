// src/f4staging/f4blk_140e60000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "NiPoint3.h"

// @f4 0x140e6e060
namespace f4m_140e6e060 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class CombatCoverSearchDebugData
{
public:
    virtual ~CombatCoverSearchDebugData();
    virtual void DeleteThis();

    volatile long m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        T* pObject = m_pObject;
        if (pObject && AtomicDecrement(&pObject->m_uiRefCount) == 0)
            pObject->DeleteThis();
    }

    T* m_pObject;
};

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

bool FUN_141b10ff0(BSTArrayHeapAllocator* a, uint32_t count, uint32_t itemSize);
bool FUN_141b11070(BSTArrayHeapAllocator* a, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
void FUN_140e6c410(void*, uint32_t, uint32_t);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool SetSize_140e6e060(uint32_t aiNewSize);
private:
    void ConstructDefaultItems(uint32_t index, uint32_t count)
    {
        T* p = (T*)data + index;
        if (count) {
            size_t i = count;
            do {
                new (p) T;
                ++p;
            } while (--i);
        }
    }
    void DestructItems(uint32_t index, uint32_t count);
};

typedef BSTTuple<unsigned int, NiPointer<CombatCoverSearchDebugData> > DebugDataEntry;

template <>
bool BSTArray<DebugDataEntry, BSTArrayHeapAllocator>::SetSize_140e6e060(uint32_t aiNewSize)
{
    bool ok = true;
    if (aiNewSize == 0) {
        if (data) {
            DebugDataEntry* it = (DebugDataEntry*)data;
            uint32_t n = size;
            if (n) {
                size_t i = n;
                do {
                    it->~DebugDataEntry();
                    ++it;
                } while (--i);
            }
            size = 0;
        }
    } else if (aiNewSize == size) {
        ok = true;
    } else {
        if (aiNewSize > capacity) {
            if (capacity == 0)
                ok = FUN_141b10ff0(this, aiNewSize, sizeof(DebugDataEntry));
            else
                ok = FUN_141b11070(this, aiNewSize, size, 0, 0, sizeof(DebugDataEntry));
            if (ok)
                ConstructDefaultItems(size, aiNewSize - size);
        } else if (aiNewSize < size) {
            FUN_140e6c410(this, aiNewSize, size - aiNewSize);
        } else {
            ConstructDefaultItems(size, aiNewSize - size);
        }
    }
    if (ok)
        size = aiNewSize;
    return ok;
}
}   // namespace f4m_140e6e060

// @f4 0x140e6e190
namespace f4m_140e6e190 {
class BSTSmallArrayHeapAllocatorCore
{
public:
    bool Allocate(uint32_t aiCount, uint32_t aiItemSize, uint32_t aiLocalSize);
    bool Reallocate(uint32_t aiNewCount, uint32_t aiOldCount, uint32_t aiFront, uint32_t aiBack, uint32_t aiItemSize, uint32_t aiLocalSize);

    uint32_t uiAllocSize : 31;
    uint32_t uiUsingInternalBuffer : 1;
    uint32_t pad04;
};

template <uint32_t N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetData() { return uiUsingInternalBuffer ? (void*)&buffer : buffer; }

    union
    {
        void* buffer;
        char local[N];
    };
};

struct SubgraphIdentifier
{
public:
    char data[8];
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase
{
public:
    bool SetSize(uint32_t aiNewSize);

private:
    void ConstructDefaultItems(uint32_t aiStart, uint32_t aiCount);
};

// src: PC_PDB_2019 0x140e6e190
template <>
bool BSTArray<SubgraphIdentifier, BSTSmallArrayHeapAllocator<16> >::SetSize(uint32_t aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0)
    {
        if (GetData())
            size = 0;
    }
    else if (aiNewSize == size)
    {
        result = true;
    }
    else
    {
        uint32_t capacity = uiAllocSize;
        if (aiNewSize > capacity)
        {
            if (capacity == 0)
                result = Allocate(aiNewSize, sizeof(SubgraphIdentifier), 16);
            else
                result = Reallocate(aiNewSize, size, 0, 0, sizeof(SubgraphIdentifier), 16);
            if (result)
                ConstructDefaultItems(size, aiNewSize - size);
        }
        else if (aiNewSize >= size)
        {
            ConstructDefaultItems(size, aiNewSize - size);
        }
    }
    if (result)
        size = aiNewSize;
    return result;
}
}   // namespace f4m_140e6e190

// @f4 0x140e6e250
namespace f4m_140e6e250 {
// addr: 0x140e6e250

// src: PC_PDB_2019 0x140e6e250
// src: reasoned from the shipped executable
// SetSize of the equipped-item array.
void FUN_140e6c320(void* self, uint32_t auiStart, uint32_t auiCount);     // ConstructDefaultItems
void FUN_140e34290(void* self, uint32_t auiStart, uint32_t auiCount);
bool FUN_141b10ff0(void* self, uint32_t auiCount, uint32_t auiItemSize);  // BSTArrayHeapAllocator::Allocate
bool FUN_141b11070(void* self, uint32_t auiMinCount, uint32_t auiFrontCount, uint32_t auiShiftCount,
                   uint32_t auiBackCount, uint32_t auiItemSize);         // BSTArrayHeapAllocator::Reallocate

// The reference-counted form that is released by deleting it once its count reaches zero.
class EquipCountedObject_140e6e250
{
public:
    virtual ~EquipCountedObject_140e6e250();

    long lRefCount;             // 0x08
};

// The reference-counted form that releases itself through its own virtual call.
class EquipInstanceObject_140e6e250
{
public:
    virtual void Unused00();
    virtual void DeleteThis();  // 0x08

    long lRefCount;             // 0x08
};

// A counted pointer to an owned object; the last reference deletes it.
class EquipOwningPointer_140e6e250
{
public:
    void DecRefCount_140e6e250()
    {
        EquipCountedObject_140e6e250* pObject = m_pObject;
        if (pObject != NULL)
        {
            long lNewCount = _InterlockedDecrement(&pObject->lRefCount);
            if (lNewCount == 0)
                delete pObject;
        }
    }

    EquipCountedObject_140e6e250* m_pObject;
};

// A counted pointer to a shared instance; the last reference lets the instance go.
class EquipInstancePointer_140e6e250
{
public:
    void DecRefCount_140e6e250()
    {
        EquipInstanceObject_140e6e250* pObject = m_pObject;
        if (pObject != NULL)
        {
            long lNewCount = _InterlockedDecrement(&pObject->lRefCount);
            if (lNewCount == 0)
                pObject->DeleteThis();
        }
    }

    EquipInstanceObject_140e6e250* m_pObject;
};

// One thing an actor can have equipped.  Only the two counted pointers own a reference.
class EquippedItem_140e6e250
{
public:
    void Destroy_140e6e250()
    {
        pInstance.DecRefCount_140e6e250();
        pOwner.DecRefCount_140e6e250();
    }

    uint32_t uiUnk00;               // 0x00
    uint32_t uiUnk04;               // 0x04
    EquipOwningPointer_140e6e250 pOwner;      // 0x08
    uint32_t uiUnk10;               // 0x10
    uint32_t uiUnk14;               // 0x14
    uint32_t uiUnk18;               // 0x18
    uint32_t uiUnk1C;               // 0x1C
    EquipInstancePointer_140e6e250 pInstance; // 0x20
};

class EquippedArray_140e6e250 : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    bool FUN_140e6e250(uint32_t aiNewSize);

    __forceinline void DestructItems(uint32_t aiStartIndex, uint32_t aiCount)
    {
        EquippedItem_140e6e250* pItem = static_cast<EquippedItem_140e6e250*>(data) + aiStartIndex;
        if (aiCount == 0)
            return;
        size_t uiLeft = aiCount;
        do
        {
            pItem->Destroy_140e6e250();
            ++pItem;
        } while (--uiLeft);
    }
    
};

bool EquippedArray_140e6e250::FUN_140e6e250(uint32_t aiNewSize)
{
    bool bResult = true;

    if (aiNewSize == 0)
    {
        if (data != NULL)
        {
            DestructItems(0, size);
            size = 0;
        }
    }
    else if (aiNewSize == size)
    {
        bResult = true;
    }
    else
    {
        if (aiNewSize > capacity)
        {
            if (capacity == 0)
                bResult = FUN_141b10ff0(this, aiNewSize, sizeof(EquippedItem_140e6e250));
            else
                bResult = FUN_141b11070(this, aiNewSize, size, 0, 0, sizeof(EquippedItem_140e6e250));

            if (bResult)
                FUN_140e6c320(this, size, aiNewSize - size);
        }
        else if (aiNewSize < size)
        {
            FUN_140e34290(this, aiNewSize, size - aiNewSize);
        }
        else
        {
            FUN_140e6c320(this, size, aiNewSize - size);
        }
    }

    if (bResult)
        size = aiNewSize;
    return bResult;
}
}   // namespace f4m_140e6e250

// @f4 0x140e6e3d0
namespace f4m_140e6e3d0 {
struct Object;

struct Object
{
	char pad00[0x10];
	unsigned int u10;
	char pad14[0x2bc];
	unsigned int u2d0;
	char pad2d4[0x2c];
	unsigned __int64 u300;
};



unsigned char FUN_140e6e3d0(Object* apThis)
{
	unsigned int v0 = apThis->u2d0;
	if (!((unsigned char)(v0 >> 9) & 1))
	{
	unsigned int v1 = apThis->u10 >> 0x15;
	if (!((unsigned char)(v1) & 1))
	{
	if (((unsigned char)(v0 >> 1) & 1))
	{
	if (apThis->u300)
	{
	return 1;
	}
	}
	}
	}
	return 0;
}
}   // namespace f4m_140e6e3d0

// @f4 0x140e6e400
namespace f4m_140e6e400 {
struct Record16 {
    uint8_t unknown000[0x10];
};

struct RecordArray {
    Record16* elements;
};

void FUN_141b11260(Record16* first, Record16* second, Record16* result, uint64_t size);

void FUN_140e6e400(RecordArray* object, uint32_t firstIndex, uint32_t secondIndex)
{
    Record16 result;
    FUN_141b11260(object->elements + firstIndex, object->elements + secondIndex, &result, sizeof(Record16));
}
}   // namespace f4m_140e6e400

// @f4 0x140e6e470
namespace f4m_140e6e470 {
struct Arg;

// The helper's scratch space.  src: reasoned name
struct Scratch {
    void* value;
    void* extra;
};

void FUN_141b11260(Arg* a, Arg* b, Scratch* scratch, uint32_t count);

// Forwards both arguments with scratch space and a fixed count.
void FUN_140e6e470(Arg* a, Arg* b)
{
    Scratch scratch;
    FUN_141b11260(a, b, &scratch, 16);
}
}   // namespace f4m_140e6e470

// @f4 0x140e6e550
namespace f4m_140e6e550 {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* FUN_140e6e550(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_140e6e550

// @f4 0x140e6e770
namespace f4m_140e6e770 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140e6e770(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140e6e770

// @f4 0x140e6e7c0
namespace f4m_140e6e7c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140e6e7c0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140e6e7c0

// @f4 0x140e6e810
namespace f4m_140e6e810 {
// src: PC_PDB_2019 0x140e6e810 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method and parameter names, bases, slots, layouts, the save helpers' layering)

class BGSLoadFormBuffer;
class EquippedItem;
class TESForm;

// src: PDB 1.10.155 (member)
class BGSSaveLoadBuffer
{
public:
    char* pBuffer;
};

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, SaveFormID, the SaveData overload
// used here and SaveSimpleData, with their parameters); SaveData writes a value of its own size directly and hands any
// other size to SaveDataEndian, and SaveSimpleData grows the buffer when needed, as the game's own copies of them do
// (SaveData for unsigned int 0x140043fe0, SaveSimpleData<unsigned int> 0x140041a70)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const unsigned int* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(unsigned int))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(unsigned int), aiUnusuedMetaDataArg);
    }
    void SaveFormID(const TESForm* apForm, unsigned int aiUnusuedMetaDataArg);

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int newPosition = iBufferPosition + sizeof(T);
        if (newPosition > iBufferSize)
            ExpandBuffer(newPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = newPosition;
    }

protected:
    void ExpandBuffer(unsigned int);

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PDB 1.10.155 (base)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
};

// src: PDB 1.10.155 (the virtual destructor)
class TESForm
{
public:
    virtual ~TESForm();
};

// src: PDB 1.10.155 (base)
class BGSEquipSlot : public TESForm
{
};

// src: PDB 1.10.155 (SaveGame; the size, 0x10)
class BGSObjectInstance
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;

private:
    uint8_t unknown000[0x10];
};

// src: PDB 1.10.155 (SaveGame; the size, 0x4)
class BGSEquipIndex
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

private:
    uint8_t unknown000[0x4];
};

// src: PDB 1.10.155 (the virtual destructor, DeleteThis, SaveGame, LoadGame and GetObjectType in slots 0 to 4; the
// size, 0x10)
class EquippedItemData
{
public:
    virtual ~EquippedItemData();
    virtual void DeleteThis();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, const EquippedItem& arItem) const = 0;
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, const EquippedItem& arItem) = 0;
    virtual unsigned int GetObjectType() const = 0;

private:
    uint8_t unknown008[0x8];
};

// src: PDB 1.10.155 (member, the conversion to the pointer, operator->)
template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

private:
    T* m_pObject;
};

// src: PDB 1.10.155 (members, SaveGame; the size, 0x28)
class EquippedItem
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;

private:
    BGSObjectInstance Item;
    const BGSEquipSlot* pEquipSlot;
    BGSEquipIndex EquipIndex;
    NiPointer<EquippedItemData> spData;
};

// Saves the item, its equip slot and index, then the type of its extra data (0 when there is none) and, when it has
// some, the data itself. The metadata argument is unused by these writes and the game's code shows no value for it:
// written 0.
void EquippedItem::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const
{
    Item.SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveFormID(pEquipSlot, 0);
    EquipIndex.SaveGame(apSaveGameBuffer);
    unsigned int uidataType = spData ? spData->GetObjectType() : 0;
    apSaveGameBuffer->SaveData(&uidataType, sizeof(uidataType), 0);
    if (uidataType)
        spData->SaveGame(apSaveGameBuffer, *this);
}
}   // namespace f4m_140e6e810

// @f4 0x140e6ea10
namespace f4m_140e6ea10 {
// src: PC_PDB_2019 0x140e6ea10 (EquippedWeaponData::EquippedWeaponData, Game/AI/AIProcess_MiddleHigh.cpp)

extern volatile long DAT_145c08e70;   // NiRefObject live object count

void FUN_141b10fd0(BSTArrayHeapAllocator* allocator) throw();   // BSTArrayHeapAllocator::BSTArrayHeapAllocator
void FUN_141b10d00(BSTArrayBase* base) throw();                 // BSTArrayBase::BSTArrayBase

class TESAmmo;
class AimModel;
class MuzzleFlash;
class NiAVObject;
class QueuedFile;
class BSCloneReserver;
class BGSSoundKeywordMapping;

// src: RTTI (NiRefObject)
class NiRefObject
{
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
    virtual ~NiRefObject();

    uint32_t m_uiRefCount;   // 08
};

// src: PC_PDB_2019 (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

// src: PC_PDB_2019 (BSSoundHandle)
struct BSSoundHandle
{
    BSSoundHandle() : uiSoundID(0xFFFFFFFF), bAssumeSuccess(false), uiState(0) {}

    uint32_t uiSoundID;     // 00
    bool bAssumeSuccess;    // 04
    uint8_t uiState;        // 05
};

// src: PC_PDB_2019 (the BSTArray member's layout: allocator then base)
struct FireLocationArray140e6ea10
{
    FireLocationArray140e6ea10()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }

    BSTArrayHeapAllocator allocator;   // 00
    BSTArrayBase base;                 // 10
};

enum ATTACK_STATE_ENUM
{
    ATTACK_STATE_NONE = 0
};

// src: PC_PDB_2019
class __declspec(novtable) EquippedItemData : public NiRefObject
{
public:
};

// src: PC_PDB_2019
class EquippedWeaponData : public EquippedItemData
{
public:
    EquippedWeaponData();
    virtual ~EquippedWeaponData();

    TESAmmo* pAmmo;                                   // 10
    uint32_t uiAmmoCount;                             // 18
    AimModel* pAimModel;                              // 20
    MuzzleFlash* pMuzzleFlash;                        // 28
    NiAVObject* pFireNode;                            // 30
    ATTACK_STATE_ENUM eAttackState;                   // 38
    FireLocationArray140e6ea10 FireLocationArray;     // 40
    NiPointer<QueuedFile> spWeaponPreload;            // 58
    NiPointer<QueuedFile> spProjectilePreload;        // 60
    NiPointer<BSCloneReserver> spReserveProjectileClones;   // 68
    BSSoundHandle hIdleSound;                         // 70
    BSSoundHandle hAttackSound;                       // 78
    BSSoundHandle hReverbSound;                       // 80
    BSSoundHandle hPrevAttack;                        // 88
    BSSoundHandle hPrevReverb;                        // 90
    const BGSSoundKeywordMapping* pAttackSoundData;   // 98
    bool bReverbSoundIsTail;                          // a0
};

EquippedWeaponData::EquippedWeaponData() :
    pAmmo(0),
    uiAmmoCount(0),
    pAimModel(0),
    pMuzzleFlash(0),
    pFireNode(0),
    eAttackState(ATTACK_STATE_NONE),
    pAttackSoundData(0),
    bReverbSoundIsTail(false)
{
}
}   // namespace f4m_140e6ea10

// @f4 0x140e6ec90
namespace f4m_140e6ec90 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    void* m20; // +0x20
    void* m28; // +0x28
    uint8_t pad30[0x10];
    unsigned char m40; // +0x40
    uint8_t pad41[0x17];
    Object4* m58; // +0x58
    Object3* m60; // +0x60
    Object2* m68; // +0x68
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object3
{
    virtual void* vf0(int);
    uint8_t pad8[0x28];
    int m30; // +0x30
};

struct Object4
{
    virtual void* vf0(int);
    uint8_t pad8[0x28];
    int m30; // +0x30
};


extern int DAT_1438cce00;
extern int DAT_145c08e70;
extern unsigned char DAT_142c4cc38[];
extern unsigned char DAT_142d42758[];
extern unsigned char DAT_1438cc980[];
void* FUN_1408422e0(void*);
void* FUN_140d243d0(void*);
void* FUN_140d24400(void*);
void* FUN_140e6f5d0(Object*);
void* FUN_140e8bad0(void*);
void* FUN_140fc7180(void*);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void* FUN_140e6ec90(Object* apArg1)
{
    void* value = apArg1->m20;
    apArg1->m0 = DAT_142d42758;
    if (value != 0)
    {
        FUN_1408422e0(value);
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, value, 0);
    }
    void* value9 = apArg1->m28;
    if (apArg1->m28 != 0)
    {
        void* value5 = apArg1->m28;
        FUN_140fc7180(apArg1->m28);
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, value5, 0);
        value9 = value5;
    }
    if (apArg1->m58 != 0)
    {
        FUN_140d243d0(&apArg1->m58);
    }
    if (apArg1->m60 != 0)
    {
        FUN_140d243d0(&apArg1->m60);
    }
    if (apArg1->m68 != 0)
    {
        FUN_140d24400(&apArg1->m68);
    }
    FUN_140e6f5d0(apArg1);
    if (apArg1->m68 != 0)
    {
        Object2* value14 = apArg1->m68;
        long count0 = _InterlockedDecrement((long*)&apArg1->m68->m8);
        if (count0 == 0)
        {
            value14->vf1();
        }
    }
    if (apArg1->m60 != 0)
    {
        Object3* value16 = apArg1->m60;
        if (_InterlockedDecrement((long*)&apArg1->m60->m30) == 0)
        {
            value16->vf0(1);
        }
    }
    if (apArg1->m58 != 0)
    {
        Object4* value18 = apArg1->m58;
        if (_InterlockedDecrement((long*)&apArg1->m58->m30) == 0)
        {
            value18->vf0(1);
        }
    }
    FUN_140e8bad0(&apArg1->m40);
    apArg1->m0 = DAT_142c4cc38;
    _InterlockedDecrement((long*)&DAT_145c08e70);
    return DAT_142c4cc38;
}
}   // namespace f4m_140e6ec90

// @f4 0x140e6edf0
namespace f4m_140e6edf0 {
template <class T>
struct BSTPoint2 {
    T x, y;
};

template <class T>
class AnimationStanceFireLocationData {
public:
    T FireLocation;
    BSTPoint2<char> GridExtents;
    BSTPoint2<float> GridStart;
    BSTPoint2<float> GridSize;
    T* pFireLocationGridArray;
};

template <class A, class B>
struct BSTTuple {
    A first;
    B second;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t i) const { return ((T*)this->data)[i]; }
    uint32_t GetSize() const { return size; }
    template <class K>
    uint32_t Find(const K& key) const
    {
        uint32_t uiIndex = (uint32_t)-1;
        for (uint32_t i = 0; i < size && uiIndex == (uint32_t)-1; ++i) {
            if (key == (*this)[i].first)
                uiIndex = i;
        }
        return uiIndex;
    }
};

class EquippedItemData {
public:
    virtual ~EquippedItemData();
    void* pad08;
};

class EquippedWeaponData : public EquippedItemData {
public:
    const AnimationStanceFireLocationData<NiPoint3>* GetFireLocationData(unsigned int auiStanceKey) const;

    void* pAmmo;
    unsigned int uiAmmoCount;
    void* pAimModel;
    void* pMuzzleFlash;
    void* pFireNode;
    int eAttackState;
    BSTArray<BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3> > > FireLocationArray;
};

// src: PC_PDB_2019 0x140e6edf0
const AnimationStanceFireLocationData<NiPoint3>* EquippedWeaponData::GetFireLocationData(unsigned int auiStanceKey) const
{
    const unsigned int uiIndex = FireLocationArray.Find(auiStanceKey);
    return uiIndex < FireLocationArray.GetSize() ? &FireLocationArray[uiIndex].second : 0;
}
}   // namespace f4m_140e6edf0
