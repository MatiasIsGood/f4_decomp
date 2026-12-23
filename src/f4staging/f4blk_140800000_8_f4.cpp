// src/f4staging/f4blk_140800000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include <string.h>
#include <new>

// @f4 0x1408082d0
namespace f4m_1408082d0 {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle(const BSPointerHandle& arHandle) : kHandle(arHandle.kHandle) {}
    BSPointerHandle& operator=(const BSPointerHandle& arHandle)
    {
        kHandle.uiBits = arHandle.kHandle.uiBits;
        return *this;
    }

    Handle kHandle;
};

// A reference-counted object that can be reached through a handle (the low 10 bits of the count are references).
// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class NiAVObject;

// src: PC_PDB_2019 (CFilter: a collision filter; the system group in the high 16 bits)
class CFilter
{
public:
    CFilter(const CFilter& arFilter) : uiFilter(arFilter.uiFilter) {}
    unsigned short GetSystemGroup() const { return static_cast<unsigned short>(uiFilter >> 16); }

    unsigned int uiFilter;
};

// src: PC_PDB_2019 (bhkNPCollisionObject)
class bhkNPCollisionObject
{
public:
    CFilter GetCollisionFilterInfo() const;
};

void* FUN_141d7f860(const bhkNPCollisionObject* apObject);   // the physics system of a collision object

// src: PC_PDB_2019 (bhkCharacterController: its world from virtual slot 64)
class bhkCharacterController
{
public:
    virtual ~bhkCharacterController();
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
    virtual void* GetWorld() const;   // slot 64 (+0x200)

    CFilter FUN_141d80640() const;   // GetCollisionFilterInfo (shared with bhkNPCollisionObject's)
};

namespace bhkUtilFunctions
{
    bhkNPCollisionObject* FindFirstCollisionObject(NiAVObject* apObject);
}

// src: PC_PDB_2019 (TESObjectREFR: its form type at 0x1a, its BSHandleRefObject at 0x20; virtual functions up to Get3D)
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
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
    virtual void unresolved_vfunc_136();
    virtual void unresolved_vfunc_137();
    virtual void unresolved_vfunc_138();
    virtual NiAVObject* Get3D(bool abFirstPerson) const;   // slot 139 (+0x458)

    void DecRefCount() { kHandleRefObject.DecRefCount(); }

    char cFormData08[0x12];
    unsigned char cFormType;             // 0x1a
    char cFormData1B[0x05];
    BSHandleRefObject kHandleRefObject;  // 0x20
};

enum
{
    FORM_TYPE_ACHR = 0x41,
};

// src: PC_PDB_2019 (TESRace: its flags at 0x1a0)
class TESRace
{
public:
    // Whether the race's collision ignores its own actor (flag 17; name assumed).
    bool GetIgnoreSelfCollision() const { return (uiFlags >> 17) & 1; }

    char cData000[0x1a0];
    unsigned int uiFlags;   // 0x1a0
};

// src: PC_PDB_2019 (Actor: its race at 0x418)
class Actor : public TESObjectREFR
{
public:
    bhkCharacterController* GetCharController() const;

    char cActorData030[0x3e8];
    TESRace* pRace;   // 0x418
};

class HandleManager;

// src: PC_PDB_2019 (BSPointerHandleManagerInterface)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arspObject) throw();
};

extern const BSPointerHandle<TESObjectREFR> DAT_1438cce04;   // the invalid reference handle

// src: PC_PDB_2019 (CachedRaycastData: the reference at 0x08, its physics world at 0x10, its collision group at 0x18)
class CachedRaycastData
{
public:
    void ExtractCastInfo(BSPointerHandle<TESObjectREFR> ahRefr);

    char cData00[0x08];
    BSPointerHandle<TESObjectREFR> hRef;   // 0x08
    void* pWorld;                          // 0x10
    unsigned int uiCollisionGroup;         // 0x18
    bool bIgnoreRef;                       // 0x1c (name assumed)
};

// Takes the reference's physics world and collision group for the cast (from its character controller or its 3D).
// src: PC_PDB_2019 0x1408082d0
void CachedRaycastData::ExtractCastInfo(BSPointerHandle<TESObjectREFR> ahRefr)
{
    NiPointer<TESObjectREFR> spRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahRefr, spRef);
    bIgnoreRef = true;
    hRef = DAT_1438cce04;
    pWorld = 0;
    uiCollisionGroup = 0;
    if (spRef)
    {
        Actor* pActor = spRef->cFormType == FORM_TYPE_ACHR ? static_cast<Actor*>(spRef.m_pObject) : 0;
        bhkCharacterController* pController;
        if (pActor && (pController = pActor->GetCharController()) != 0)
        {
            bIgnoreRef = pActor->pRace && pActor->pRace->GetIgnoreSelfCollision();
            uiCollisionGroup = pController->FUN_141d80640().GetSystemGroup();
            pWorld = pController->GetWorld();
        }
        else
        {
            bIgnoreRef = true;
            NiAVObject* p3D = spRef->Get3D(false);
            if (p3D)
            {
                bhkNPCollisionObject* pCollisionObject = bhkUtilFunctions::FindFirstCollisionObject(p3D);
                if (pCollisionObject)
                {
                    void* pSystem = FUN_141d7f860(pCollisionObject);
                    pWorld = pSystem ? *reinterpret_cast<void**>(static_cast<char*>(pSystem) + 0x6d0) : 0;
                    uiCollisionGroup = pCollisionObject->GetCollisionFilterInfo().GetSystemGroup();
                }
            }
        }
    }
    hRef = ahRefr;
}
}   // namespace f4m_1408082d0

// @f4 0x140808dc0
namespace f4m_140808dc0 {
struct ValT_140808dc0 { uint32_t a; int32_t b; ValT_140808dc0(const ValT_140808dc0& o) : a(o.a), b(o.b) {} ValT_140808dc0& operator=(const ValT_140808dc0& o) { if (&o != this) { a = o.a; b = o.b; } return *this; } };

struct ScatterEntry_140808dc0 {
    uint64_t key;
    ValT_140808dc0 value;
    ScatterEntry_140808dc0* next;
    ScatterEntry_140808dc0(const uint64_t& newKey, const ValT_140808dc0& newValue, ScatterEntry_140808dc0* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_140808dc0;
extern ScatterEntry_140808dc0* FUN_14080a540(ScatterTable_140808dc0* table, ScatterEntry_140808dc0* entries);
extern void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_140808dc0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140808dc0* sentinel;
    bool SetAt(ScatterEntry_140808dc0* entries, uint32_t hash, const uint64_t* key, const ValT_140808dc0* value);
};

// src: PC_PDB_2019 0x140808dc0
bool ScatterTable_140808dc0::SetAt(ScatterEntry_140808dc0* entries, uint32_t hash, const uint64_t* key, const ValT_140808dc0* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_140808dc0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_140808dc0(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140808dc0* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_140808dc0* freeEntry = FUN_14080a540(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key, 0);
                    ScatterEntry_140808dc0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_140808dc0(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140808dc0), entry, sizeof(ScatterEntry_140808dc0));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_140808dc0(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140808dc0
