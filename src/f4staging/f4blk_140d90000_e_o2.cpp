// src/f4staging/f4blk_140d90000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x140d9e3b0
namespace f4m_140d9e3b0 {
typedef __int64 (*Callback)(__int64);
__int64 FUN_140405e50();
void FUN_14055d120(__int64, int, int, unsigned char, unsigned char);
__int64 FUN_14055f600(__int64, int);
__int64 FUN_140d6fdc0(__int64);
void FUN_140dd5ee0(__int64, __int64);
void FUN_140e78fb0(__int64, __int64);

void FUN_140d9e3b0(__int64 obj, int value, __int64 value2, __int64 obj2, unsigned char flag)
{
    struct Locals {
        unsigned char first;
        unsigned char second;
        char third;
        char fourth;
        int fifth;
        __int64 sixth;
        __int64 seventh;
        __int64 eighth;
        __int64 ninth;
        __int64 tenth;
        __int64 eleventh;
        __int64 twelfth;
        __int64 item13;
        __int64 item14;
        __int64 item15;
        __int64 item16;
        __int64 item17;
    } locals;
    __int64 ptr;
    __int64 value3;
    __int64 ptr2;
    __int64 value4;
    __int64 value5;
    __int64 value6;
    __int64 value7;
    __int64 value8;
    if (obj2 == 0) {
        if (flag == (unsigned char)obj2) goto done;
    }
    if (value2 != 0) {
        locals.sixth = FUN_140405e50();
        ptr = obj2;
        if (ptr != 0) {
            ptr = *(__int64*)((char*)ptr + 0x28);
        }
        locals.eighth = ptr;
        if (ptr == 0) {
            if (flag == (unsigned char)ptr) goto done;
        }
        value3 = FUN_140d6fdc0(obj);
        if (value3 != 0) {
            ptr2 = FUN_14055f600(value3, (unsigned int)value);
            locals.seventh = ptr2;
            if (ptr2 != 0) {
                locals.first = 0;
                locals.second = (unsigned char)((unsigned char)((unsigned char)(unsigned int)*(unsigned char*)((char*)ptr2 + 0x114) >> 4) & 1);
                value4 = ((Callback)*(__int64*)((char*)*(__int64*)obj + 0x408))(obj);
                value5 = locals.sixth;
                value6 = (__int64)&locals.ninth;
                value7 = value4;
                value8 = (__int64)&locals.eighth;
                locals.tenth = obj;
                locals.ninth = value8;
                locals.eleventh = (__int64)&locals.seventh;
                locals.twelfth = (__int64)&flag;
                locals.item13 = (__int64)&locals.second;
                locals.item14 = (__int64)&value;
                locals.item15 = (__int64)&locals.sixth;
                locals.item16 = (__int64)&obj2;
                locals.item17 = (__int64)&locals;
                FUN_140dd5ee0(value5, value6);
                if (value7 != 0) {
                    if (value == 1) {
                        FUN_14055d120(value7, (unsigned int)*(unsigned char*)((char*)(__int64)locals.seventh + 0x120), 101, 1, 0);
                    }
                }
                if (locals.first != 0) {
                    FUN_140e78fb0(*(__int64*)((char*)obj + 0x300), obj);
                }
            }
        }
    }
    done:
    return;
}
}   // namespace f4m_140d9e3b0

// @f4 0x140d9e8f0
namespace f4m_140d9e8f0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
    virtual void s41();
    virtual void s42();
    virtual void s43();
    virtual void s44();
    virtual void s45();
    virtual void s46();
    virtual void s47();
    virtual void s48();
    virtual void s49();
    virtual void s50();
    virtual void s51();
    virtual void s52();
    virtual void s53();
    virtual void s54();
    virtual void s55();
    virtual void s56();
    virtual void s57();
    virtual void s58();
    virtual void s59();
    virtual void s60();
    virtual void s61();
    virtual void s62();
    virtual void s63();
    virtual void s64();
    virtual void s65();
    virtual void s66();
    virtual void s67();
    virtual void s68();
    virtual void s69();
    virtual void s70();
    virtual void s71();
    virtual void s72();
    virtual void s73();
    virtual void s74();
    virtual void s75();
    virtual void s76();
    virtual void s77();
    virtual void s78();
    virtual void s79();
    virtual void s80();
    virtual void s81();
    virtual void s82();
    virtual void s83();
    virtual void s84();
    virtual void s85();
    virtual void s86();
    virtual void s87();
    virtual void s88();
    virtual void s89();
    virtual void s90();
    virtual void s91();
    virtual void s92();
    virtual void s93();
    virtual void s94();
    virtual void s95();
    virtual void s96();
    virtual void s97();
    virtual void s98();
    virtual void s99();
    virtual void s100();
    virtual void s101();
    virtual void s102();
    virtual void s103();
    virtual void s104();
    virtual void s105();
    virtual void s106();
    virtual void s107();
    virtual void s108();
    virtual void s109();
    virtual void s110();
    virtual void s111();
    virtual void s112();
    virtual void s113();
    virtual void s114();
    virtual void s115();
    virtual void s116();
    virtual void s117();
    virtual void s118();
    virtual void s119();
    virtual void s120();
    virtual void s121();
    virtual void s122();
    virtual void s123();
    virtual void s124();
    virtual void s125();
    virtual void s126();
    virtual void s127();
    virtual void s128();
    virtual __int64 s129();
    virtual void s130();
    virtual void s131();
    virtual void s132();
    virtual void s133();
    virtual void s134();
    virtual void s135();
    virtual void s136();
    virtual void s137();
    virtual void s138();
    virtual void s139();
    virtual void s140();
    virtual void s141();
    virtual void s142();
    virtual void s143();
    virtual void s144();
    virtual __int64 s145();
};
struct vc1 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual __int64 s4();
};
struct vc3 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
    virtual void s41();
    virtual void s42();
    virtual void s43();
    virtual void s44();
    virtual void s45();
    virtual void s46();
    virtual void s47();
    virtual void s48();
    virtual void s49();
    virtual void s50();
    virtual void s51();
    virtual void s52();
    virtual void s53();
    virtual void s54();
    virtual void s55();
    virtual void s56();
    virtual void s57();
    virtual void s58(__int64, unsigned char);
};

extern unsigned char DAT_1458d5010[];
extern unsigned char DAT_1458e2a00[];
extern void* DAT_1459d6fd0;
extern void* DAT_1459da300;
extern void* DAT_1459da308;
__int64 FUN_1400971c0(__int64);
void FUN_1401c19e0(__int64, __int64, int, int);
__int64 FUN_140405e50();
__int64 FUN_140602970(__int64);
void FUN_140ddde30(__int64, void*);
__int64 FUN_141b97a10(__int64, __int64);
__int64 FUN_141c93980(__int64, __int64, unsigned char, bool);

struct Flag {
    uint8_t v;
};

void FUN_140d9e8f0(__int64 a0)
{
    __int64 v1012 = FUN_140405e50();
    void* v1021 = DAT_1459da308;
    void* v1024 = 0;
    if (v1021 != 0) {
        v1024 = ((void*)a0 == DAT_1459d6fd0) ? v1021 : 0;
    }
    __int64 v1031 = ((vc0*)a0)->s145();
    if (v1024 == 0) {
        if (v1031 == 0 || (v1024 = (void*)FUN_140602970(v1031)) == 0) {
            v1024 = DAT_1459da300;
        }
    }
    if (v1012 != 0 && *(__int64*)((char*)a0 + 0x300) != 0 && v1024 != 0) {
        __int64 v1061 = FUN_141c93980(v1012, (__int64)DAT_1458d5010, 1, true);
        if (v1061 != 0) {
            __int64 v1076 = ((vc1*)v1061)->s4();
            if (v1076 != 0) {
                unsigned short count = *(unsigned short*)((char*)v1076 + 0x132);
                for (unsigned int i = 0; i < count; ++i) {
                    __int64 elem = *(__int64*)(*(__int64*)((char*)v1076 + 0x128) + (size_t)i * 8);
                    if (elem != 0 && FUN_141b97a10(elem, (__int64)DAT_1458e2a00) != 0) {
                        Flag flag;
                        memset(&flag, 0, sizeof(flag));
                        FUN_140ddde30(elem, &flag);
                    }
                }
                __int64 v1129 = ((vc0*)a0)->s129();
                if (v1129 != 0) {
                    ((vc3*)v1076)->s58(v1129, 1);
                    FUN_1401c19e0(v1076, v1129, 0, 0);
                }
                __int64 v1178 = FUN_1400971c0(*(__int64*)((char*)a0 + 0x100));
                if (v1178 != 0) {
                    *(unsigned short*)((char*)v1178 + 0x1a) = 0;
                }
            }
        }
    }
}
}   // namespace f4m_140d9e8f0

// @f4 0x140d9ea70
namespace f4m_140d9ea70 {
struct Actor_140d9ea70;
struct ExtraDataList_140d9ea70;
struct LimbData_140d9ea70;
struct DismemberedLimbs_140d9ea70;
struct E78500Result_140d9ea70;
struct B97A10Result_140d9ea70;

struct ActorVTable_140d9ea70
{
    uint8_t unk00[0x460];                                        
    void* (*unk460)(Actor_140d9ea70* actor);                     
    uint8_t unk468[0x20];                                        
    void* (*unk488)(Actor_140d9ea70* actor);                     
};

struct Actor_140d9ea70
{
    ActorVTable_140d9ea70* vtable;                               
    uint8_t unk08[0x40];                                         
    uint8_t unk48;                                               
    uint8_t unk49[0xb7];                                         
    ExtraDataList_140d9ea70* extraDataList;                      
    uint8_t unk108[0x1f8];                                       
    void* unk300;                                                
};

struct LimbData_140d9ea70
{
    uint8_t unk00[0x24];                                         
    uint8_t limbType;                                            
    uint8_t flag25;                                              
    uint8_t unk26;                                               
    uint8_t flag27;                                              
};

struct DismemberedLimbs_140d9ea70
{
    uint8_t unk00[0x18];                                         
    uint16_t limbCount;                                          
    uint8_t unk1a[6];                                            
    LimbData_140d9ea70** limbs;                                  
    uint8_t unk28[8];                                            
    uint32_t count;                                              
};

struct E78500Result_140d9ea70
{
    uint8_t unk00[0x28];                                         
    void* unk28;                                                 
};

struct B97A10Result_140d9ea70
{
    uint8_t unk00[0x18];                                         
    uint32_t unk18;                                              
};

extern void* DAT_1459da308;
extern Actor_140d9ea70* DAT_1459d6fd0;
extern void* DAT_1459da300;
extern uint8_t DAT_1458e2a00;

DismemberedLimbs_140d9ea70* FUN_1400971c0(const ExtraDataList_140d9ea70* list);
void* FUN_140602970(void* source);
void* FUN_14055f600(void* race, uint32_t limbType);
E78500Result_140d9ea70* FUN_140e78500(void* container, uint32_t limbType);
B97A10Result_140d9ea70* FUN_141b97a10(void* data, const void* tag);
bool FUN_140d9ec00(Actor_140d9ea70* actor, uint32_t limbType, uint32_t flags);
void FUN_14081d450(void* target, uint32_t value);

void FUN_140d9ea70(Actor_140d9ea70* actor)
{
    DismemberedLimbs_140d9ea70* limbs = FUN_1400971c0(actor->extraDataList);
    if (!limbs)
        return;

    void* target = actor->vtable->unk460(actor);

    void* race = 0;
    if (DAT_1459da308 && actor == DAT_1459d6fd0)
        race = DAT_1459da308;

    void* source = actor->vtable->unk488(actor);
    if (!race)
    {
        if (source != 0)
            race = FUN_140602970(source);
        if (!race)
            race = DAT_1459da300;
    }

    if (!target || !actor->unk300 || !race || !limbs->limbCount)
        return;

    bool changed = false;
    uint32_t count = limbs->count;
    for (unsigned i = 0; i < count; ++i)
    {
        LimbData_140d9ea70* limb = limbs->limbs[i];
        uint32_t limbType = limb->limbType;
        if (!FUN_14055f600(race, limbType))
            continue;

        void* unk300 = actor->unk300;
        E78500Result_140d9ea70* result = FUN_140e78500(unk300, limbType);
        bool alreadyPresent = false;
        if (result && result->unk28)
        {
            B97A10Result_140d9ea70* match = FUN_141b97a10(result->unk28, &DAT_1458e2a00);
            if (match && match->unk18 == limbType)
                alreadyPresent = true;
        }
        if (alreadyPresent)
            continue;

        if (limb->flag27 || limb->flag25)
            changed |= FUN_140d9ec00(actor, limbType, 0);
    }

    if (changed)
        FUN_14081d450(&actor->unk48, 0);
}
}   // namespace f4m_140d9ea70

// @f4 0x140d9ec00
namespace f4m_140d9ec00 {
class bhkWorld;

class TESObjectCELL {
public:
    bhkWorld* GetHavokWorld();
};

class FUN_140d9ec00_Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void SetEnabled(bool enabled);
};

struct FUN_140d9ec00_Options {
    char unknown0[0x20];
    uint8_t flags;
};

class FUN_140d9ec00_Owner {
public:
    bool FUN_140d9ec00(uint32_t id, bool notify);

    char unknown0[0x48];
    char notifier[0x70];
    TESObjectCELL* cell;
    char unknownC0[0x30];
    FUN_140d9ec00_Options* options;
    char unknownF8[0x208];
    void* container;
};

void FUN_140409990(void* owner, uint32_t id, bool flag);
FUN_140d9ec00_Target* FUN_140e78500(void* container, uint32_t id);
void FUN_140dc95b0(bhkWorld* world, FUN_140d9ec00_Target* target, uint32_t id);
void FUN_140f0db00(void* manager, FUN_140d9ec00_Target* target);
void FUN_14081d450(void* notifier, int value);

extern void* DAT_1458cee98;

// Enables the entry with the given id, registers it with the cell's havok world when options allow, and optionally notifies.
bool FUN_140d9ec00_Owner::FUN_140d9ec00(uint32_t id, bool notify)
{
    FUN_140409990(this, id, true);
    FUN_140d9ec00_Target* target = FUN_140e78500(container, id);
    if (!target) {
        return false;
    }
    target->SetEnabled(true);
    uint8_t registered = options ? (options->flags & 1) : 0;
    if (registered) {
        bhkWorld* world = cell ? cell->GetHavokWorld() : 0;
        FUN_140dc95b0(world, target, id);
    }
    FUN_140f0db00(DAT_1458cee98, target);
    if (notify) {
        FUN_14081d450(notifier, 0);
    }
    return true;
}
}   // namespace f4m_140d9ec00

// @f4 0x140d9ecc0
namespace f4m_140d9ecc0 {
namespace BGSBodyPartDefs {
enum LIMB_ENUM { LIMB_DUMMY };
}

class NiAVObject {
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
    virtual void SetSomething(bool abFlag);
};

class NiNode : public NiAVObject {
};

struct bhkIAddToWorld;

class bhkWorld {
public:
    bool AddObjects(NiAVObject* apObject, bool abA, bool abB, uint32_t auiC, bool abD, const bhkIAddToWorld* apE);
};

class TESObjectCELL {
public:
    bhkWorld* GetHavokWorld();
};

class AIProcess {
public:
    NiNode* GetDamageNode(BGSBodyPartDefs::LIMB_ENUM aeLimb) const;
};

class TESObjectREFR {
public:
    void SetLimbRemoved(BGSBodyPartDefs::LIMB_ENUM aeLimb, bool abRemoved);

    char pad000[0xb8];
    TESObjectCELL* parentCell;      // 0xb8
    char pad0c0[0x300 - 0xc0];
    AIProcess* pCurrentProcess;     // 0x300
};

class Actor : public TESObjectREFR {
public:
    bool RestoreDismemberedLimb(BGSBodyPartDefs::LIMB_ENUM aeLimb);
};

// src: PC_PDB_2019 0x140d9ecc0
bool Actor::RestoreDismemberedLimb(BGSBodyPartDefs::LIMB_ENUM aeLimb)
{
    SetLimbRemoved(aeLimb, false);
    bool result = false;
    NiNode* node = pCurrentProcess->GetDamageNode(aeLimb);
    if (node) {
        node->SetSomething(false);
        bhkWorld* world = parentCell->GetHavokWorld();
        if (world)
            world->AddObjects(node, true, false, 0, true, 0);
        result = true;
    }
    return result;
}
}   // namespace f4m_140d9ecc0

// @f4 0x140d9ee50
namespace f4m_140d9ee50 {
// Does nothing (an empty override or callback).
void FUN_140d9ee50()
{
}
}   // namespace f4m_140d9ee50

// @f4 0x140d9ee60
namespace f4m_140d9ee60 {
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
  void DecRefCount() {
    if (((unsigned)_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
      DeleteThis();
  }
  volatile long uiRefCount;
};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned iBits;
};

template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  BSPointerHandle() {}
};

class HandleManager;
struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry DAT_1438cd030[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef T ObjectType;
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > HandleType;
  static bool GetSmartPointer(const HandleType &aHandle,
                              NiPointer<T> &spSmartPointerOut) throw();
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const HandleType &aHandle, NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

template <class Interface>
class BSPointerHandleSmartPointer
    : public NiPointer<typename Interface::ObjectType> {
public:
  BSPointerHandleSmartPointer(typename Interface::HandleType aHandle) throw() {
    Interface::GetSmartPointer(aHandle, *this);
  }
};

class TESObjectCELL;
class TESWorldSpace;
class TESPackage {
public:
  void SetWaiting(bool abVal) throw();
};

class TESForm {
public:
  virtual ~TESForm();
  char pad08[0x18];
};
class DoorTeleportData {
public:
  const NiPoint3 &GetTeleportPosition() throw();
  const NiPoint3 &GetTeleportRotation() throw();
  TESWorldSpace *GetTeleportWorldSpace() throw();
  TESObjectCELL *GetTeleportCell() throw();
  char pad00[8];
  BSPointerHandle<class TESObjectREFR, BSUntypedPointerHandle<21, 5> > linkedDoor;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char pad30[0xe0 - 0x30];
  DoorTeleportData *GetTeleport() const throw();
};
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefManager;

struct ActorPackage {
  char pad00[8];
  TESPackage *pPackage;
};
class AIProcess {
public:
  char pad00[0x18];
  ActorPackage CurrentPackage;
};

class Actor : public TESObjectREFR {
public:
  char padE0[0x300 - 0xe0];
  AIProcess *pCurrentProcess;
  void WarpTo(const NiPoint3 &arPos, float afHeading, float afPitch, TESObjectCELL *apInterior,
              TESWorldSpace *apWorld, bool abUpdateData, bool abFromMount,
              bool abIgnorePlayerFollowerWarpRestrictions) throw();
  void WaitforPlayerAtJailMarker(TESObjectREFR *apPrisonMarker, bool abSetWaiting);
};

// src: PC_PDB_2019 0x140d9ee60
void Actor::WaitforPlayerAtJailMarker(TESObjectREFR *apPrisonMarker, bool abSetWaiting) {
  if (apPrisonMarker) {
    DoorTeleportData *pteleport = apPrisonMarker->GetTeleport();
    BSPointerHandleSmartPointer<RefManager> spinsideprison(pteleport->linkedDoor);
    if (spinsideprison) {
      DoorTeleportData *pinside = spinsideprison->GetTeleport();
      if (pinside) {
        TESObjectCELL *pcell = pinside->GetTeleportCell();
        TESWorldSpace *pworld = pinside->GetTeleportWorldSpace();
        const NiPoint3 &rRotation = pinside->GetTeleportRotation();
        const NiPoint3 &rPosition = pinside->GetTeleportPosition();
        WarpTo(rPosition, rRotation.z, 0.0f, pcell, pworld, true, false, false);
        TESPackage *ppackage = pCurrentProcess->CurrentPackage.pPackage;
        if (ppackage) {
          if (abSetWaiting)
            ppackage->SetWaiting(true);
          else
            ppackage->SetWaiting(false);
        }
      }
    }
  }
}
}   // namespace f4m_140d9ee60
