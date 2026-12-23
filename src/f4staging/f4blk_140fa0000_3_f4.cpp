// src/f4staging/f4blk_140fa0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x140fa3560
namespace f4m_140fa3560 {
class ActiveEffect {
public:
    char pad_0000[0x84];
    unsigned int uiFlags;   // 0x84
};
class EffectSetting {
public:
    char pad_0000[0x70];
    unsigned int iFlags;   // 0x70
};
class EffectItem {
public:
    char pad_0000[0x10];
    EffectSetting* pEffectSetting;   // 0x10
};
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](unsigned int aIndex) { return static_cast<T*>(this->data)[aIndex]; }
    void RemoveFast(unsigned int aIndex) {
        unsigned int remaining = size - aIndex - 1;
        unsigned int moved = remaining < 1 ? remaining : 1;
        MoveItems(this->data, aIndex, size - moved, moved, sizeof(T));
        --size;
    }
};
class MagicItem {
public:
    char pad_0000[0x98];
    BSTArray<EffectItem*, BSTArrayHeapAllocator> listOfEffects;   // 0x98
};
class MagicTarget {
public:
    ActiveEffect* FindEffect(MagicItem* apSpell, EffectItem* apEffectItem);
};

class TESForm {
public:
    virtual ~TESForm();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual void unresolved_vfunc_8();
    virtual void unresolved_vfunc_9();
    virtual void unresolved_vfunc_10();
    virtual void unresolved_vfunc_11();
    virtual void unresolved_vfunc_12();
    virtual void unresolved_vfunc_13();
    virtual void unresolved_vfunc_14();
    virtual void unresolved_vfunc_15();
    virtual void unresolved_vfunc_16();
    virtual void unresolved_vfunc_17();
    virtual void unresolved_vfunc_18();
    virtual void unresolved_vfunc_19();
    virtual void unresolved_vfunc_20();
    virtual void unresolved_vfunc_21();
    virtual void unresolved_vfunc_22();
    virtual void unresolved_vfunc_23();
    virtual void unresolved_vfunc_24();
    virtual void unresolved_vfunc_25();
    virtual void unresolved_vfunc_26();
    virtual void unresolved_vfunc_27();
    virtual void unresolved_vfunc_28();
    virtual void unresolved_vfunc_29();
    virtual void unresolved_vfunc_30();
    virtual void unresolved_vfunc_31();
    virtual void unresolved_vfunc_32();
    virtual void unresolved_vfunc_33();
    virtual void unresolved_vfunc_34();
    virtual void unresolved_vfunc_35();
    virtual void unresolved_vfunc_36();
    virtual void unresolved_vfunc_37();
    virtual void unresolved_vfunc_38();
    virtual void unresolved_vfunc_39();
    virtual void unresolved_vfunc_40();
    virtual void unresolved_vfunc_41();
    virtual void unresolved_vfunc_42();
    virtual void unresolved_vfunc_43();
    virtual void unresolved_vfunc_44();
    virtual void unresolved_vfunc_45();
    virtual void unresolved_vfunc_46();
    virtual void unresolved_vfunc_47();
    virtual void unresolved_vfunc_48();
    virtual void unresolved_vfunc_49();
    virtual void unresolved_vfunc_50();
    virtual void unresolved_vfunc_51();
    virtual void unresolved_vfunc_52();
    virtual void unresolved_vfunc_53();
    virtual void unresolved_vfunc_54();
    virtual void unresolved_vfunc_55();
    virtual void unresolved_vfunc_56();
    virtual void unresolved_vfunc_57();
    virtual void unresolved_vfunc_58();
    virtual void unresolved_vfunc_59();
    virtual void unresolved_vfunc_60();
    virtual void unresolved_vfunc_61();
    virtual void unresolved_vfunc_62();
    virtual void unresolved_vfunc_63();
    virtual void unresolved_vfunc_64();
    virtual void unresolved_vfunc_65();
    virtual void unresolved_vfunc_66();
    virtual void unresolved_vfunc_67();
    virtual void unresolved_vfunc_68();
    virtual void unresolved_vfunc_69();
    virtual void unresolved_vfunc_70();
    virtual void unresolved_vfunc_71();
    virtual void unresolved_vfunc_72();
    virtual void unresolved_vfunc_73();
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
    void* pSourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    void DecRefCount() {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
    unsigned int uiRefCount;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    virtual MagicTarget* unresolved_vfunc_125();
};

template<class T> class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject) {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject)
                _InterlockedIncrement(reinterpret_cast<long*>(&apObject->uiRefCount));
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};
template<int I, int J> class BSUntypedPointerHandle {
public:
    unsigned int iBits;
};
struct HandleEntry {
    unsigned int iHandleEntryBits;
    BSHandleRefObject* pObject;
};
extern HandleEntry DAT_1438cd030[];
template<class T, class Handle> class BSPointerHandle : public Handle {};
class HandleManager;
template<class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

template<class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut) {
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        HandleEntry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut.m_pObject != 0;
}

class Projectile : public TESObjectREFR {
public:
    char pad_0000[0x1c8 - sizeof(TESObjectREFR)];
    MagicItem* pSpell;   // 0x1c8
    char pad_01d0[0x270 - 0x1d0];
};
class BarrierProjectile : public Projectile {
public:
    struct CollisionData {
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;
        unsigned int uiPad;
    };
    void OnLeaveBarrier(unsigned int aiArrayIndex);

    float fWidth;   // 0x270
    BSTArray<CollisionData, BSTArrayHeapAllocator> CollisionDataA;   // 0x278
};

// src: PC_PDB_2019 0x140fa3560
void BarrierProjectile::OnLeaveBarrier(unsigned int aiArrayIndex) {
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(CollisionDataA[aiArrayIndex].hRef, spref);
    if (spref) {
        MagicTarget* pTarget = spref->unresolved_vfunc_125();
        if (pTarget && pSpell) {
            for (unsigned int i = 0; i < pSpell->listOfEffects.size; ++i) {
                EffectItem* pEffect = pSpell->listOfEffects[i];
                if ((unsigned char)(pEffect->pEffectSetting->iFlags >> 25) & 1) {
                    ActiveEffect* pActive = pTarget->FindEffect(pSpell, pEffect);
                    if (pActive)
                        pActive->uiFlags |= 0x80000000;
                }
            }
        }
    }
    CollisionDataA.RemoveFast(aiArrayIndex);
}
}   // namespace f4m_140fa3560

// @f4 0x140fa3b30
namespace f4m_140fa3b30 {
class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t threadID;      // 00
    volatile int32_t lockCount; // 04
};

void FUN_141b109b0(BSReadWriteLock* lock);

struct BSAutoWriteLock_140fa3b30
{
    BSReadWriteLock* lock;

    explicit BSAutoWriteLock_140fa3b30(BSReadWriteLock* a_lock) : lock(a_lock) { FUN_141b109b0(lock); }
    ~BSAutoWriteLock_140fa3b30()
    {
        if (lock) {
            lock->UnlockWrite();
        }
    }
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* singleton, int* state);

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

struct Entry_1401cd540;
void* FUN_141cade40(void* memory);

struct Map_1401cd540_140fa3b30
{
    Entry_1401cd540** entries;  // 00
    uint64_t capacity;          // 08
    uint32_t size;              // 10
    uint32_t flags;             // 14
    BSReadWriteLock lock;       // 18

    Entry_1401cd540* FUN_140fa3b30(const void* key);
};

int FUN_141b969f0(Map_1401cd540_140fa3b30* map, const void* key);
void FUN_1401cd450(Map_1401cd540_140fa3b30* map, Entry_1401cd540* entry);
void FUN_141b96e80(Map_1401cd540_140fa3b30* map);

Entry_1401cd540* Map_1401cd540_140fa3b30::FUN_140fa3b30(const void* key)
{
    BSAutoWriteLock_140fa3b30 locker(&lock);
    Entry_1401cd540* result;
    int index = FUN_141b969f0(this, key);
    if (index >= 0) {
        result = entries[(uint32_t)index];
    } else {
        void* memory = GetMemoryManager().Allocate(0x20, 0, false);
        result = memory ? (Entry_1401cd540*)FUN_141cade40(memory) : 0;
        if (result) {
            FUN_1401cd450(this, result);
            FUN_141b96e80(this);
        }
    }
    return result;
}
}   // namespace f4m_140fa3b30
