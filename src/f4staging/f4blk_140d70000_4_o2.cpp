// src/f4staging/f4blk_140d70000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include <xmmintrin.h>

// @f4 0x140d74000
namespace f4m_140d74000 {
struct BSReadWriteLock {
    void UnlockWrite();
    uint32_t threadId;
    volatile uint32_t lockCount;
};

extern "C" void FUN_141b109b0(BSReadWriteLock* lock);

struct AutoWriteLock {
    explicit AutoWriteLock(BSReadWriteLock* l) : target(l) {
        FUN_141b109b0(target);
    }
    ~AutoWriteLock() {
        if (target) {
            target->UnlockWrite();
        }
    }
    BSReadWriteLock* target;
};

struct Sub68_140d74000 {
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual bool v40();
};

struct SubE0_140d74000 {
    uint8_t unk00[0x68];
    Sub68_140d74000 sub68;
};

struct LockTarget_140d74000 {
    uint8_t unk00[8];
    uint8_t data08[0x18];
    BSReadWriteLock lock20;
};

struct Sub58_140d74000 {
    uint8_t unk00[0x2c];
    uint32_t flags2c;
};

struct Sub300_140d74000 {
    uint8_t unk00[0x58];
    Sub58_140d74000* sub58;
};

struct Obj_140d74000 {
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void v60();
    virtual void v68(uint32_t flag);
    uint8_t unk08[0xd8];
    SubE0_140d74000* ptre0;
    uint8_t unk0e8[0x18];
    LockTarget_140d74000* ptr100;
    uint8_t unk108[0x1f8];
    Sub300_140d74000* ptr300;
};

extern "C" {
void FUN_1400804c0(void* p, uint8_t flag);
void FUN_140086c90(LockTarget_140d74000* t, bool flag);
}

void FUN_140d74000(Obj_140d74000* self, bool flag) {
    if (self->ptre0->sub68.v40() == flag) {
        LockTarget_140d74000* t = self->ptr100;
        AutoWriteLock guard(&t->lock20);
        FUN_1400804c0(t->data08, 0x1f);
    } else {
        FUN_140086c90(self->ptr100, flag);
    }
    if (self->ptr300 && self->ptr300->sub58) {
        if (flag) {
            self->ptr300->sub58->flags2c |= 0x100000u;
        } else {
            self->ptr300->sub58->flags2c &= ~0x100000u;
        }
    }
    self->v68(0x80000000u);
}
}   // namespace f4m_140d74000

// @f4 0x140d741e0
namespace f4m_140d741e0 {
unsigned char FUN_140e23070(__int64, int);

bool FUN_140d741e0(__int64 actor)
{
    __int64 stateAddress = actor + 296;
    unsigned int moveBits = 1024;
    unsigned char canMove = (unsigned char)FUN_140e23070(stateAddress, (int)moveBits);
    if (canMove != 0)
    {
        __int64 race = *(__int64*)((uint8_t*)actor + 0x418);
        unsigned int flags = *(unsigned int*)((uint8_t*)race + 0x1a0);
        if (((uint8_t)(flags >> 6) & 1) == 0)
            goto fail;
        uint8_t invertedBit = (uint8_t)(~(uint8_t)(flags >> 11) & 1);
        if ((invertedBit & invertedBit) == 0)
            goto fail;
    }
    __int64 state = *(__int64*)((uint8_t*)actor + 0x128);
    int result = ((int (*)(__int64))(*(__int64*)((uint8_t*)state + 0x120)))(actor + 296);
    if (result == 0)
    {
        return true;
    }
fail:
    return false;
}
}   // namespace f4m_140d741e0

// @f4 0x140d74260
namespace f4m_140d74260 {
// src: PC_PDB_2019 0x141b41e60
class BSFixedString
{
public:
    ~BSFixedString();  // src: PC_PDB_2019 0x141b41e60
    uint64_t unk00;                      
};

struct Object_140d74260
{
    void* vptr;                          
    uint8_t unk08[0x20];                 
    uint64_t str1;                       
    uint64_t str2;                       
    uint32_t unk38;                      
    uint32_t unk3c;                      
    __m128i unk40;                       
    uint32_t unk50;                      
    uint32_t unk54;                      
    uint32_t unk58;                      
    uint32_t unk5c;                      
};

struct ActionInputData_140d74260
{
    float value;                         
};

struct Object2_140d74260
{
    uint8_t unk00[0x1e0];                
    void* action1;                       
    void* action2;                       
};

struct ActionInterface_140d74260
{
    void** vptr;                         
};

struct Object3_140d74260
{
    uint8_t unk00[0x48];                 
    uint8_t unk48[0x80];                 
    uint8_t unkc8[0x60];                 
    ActionInterface_140d74260 iface;     
    uint32_t unk130;                     
    uint32_t flags;                      
};

typedef void (__fastcall *InterfaceCall_140d74260)(void* self, int arg);

extern "C" {
extern uint8_t DAT_142c4a2a8;
extern uint8_t DAT_142c4a270;
extern uint8_t DAT_1458d5388;

Object2_140d74260* FUN_14006b2a0();
void FUN_14016a990(Object_140d74260* input, int priority, Object3_140d74260* actor, void* action, void* target, ActionInputData_140d74260 data);
void FUN_141b41ca0(BSFixedString* str);
bool FUN_140f1e880(Object_140d74260* input);
void FUN_14016a880(Object_140d74260* input);
void FUN_14081d3f0(uint8_t* part, uint8_t* action, int flag);
void FUN_140db7dd0(Object3_140d74260* actor);
}

void FUN_140d74260(Object3_140d74260* actor, bool draw)
{
    uint32_t mode = (actor->flags >> 1) & 7;
    Object_140d74260 input;
    bool result;

    if (draw)
    {
        if (mode == 4)
        {
            ((InterfaceCall_140d74260)actor->iface.vptr[34])(&actor->iface, 3);
            return;
        }
        if (mode - 2 <= 1)
            return;

        ActionInputData_140d74260 data = { 0.0f };
        Object2_140d74260* manager = FUN_14006b2a0();
        FUN_14016a990(&input, 1, actor, manager->action1, 0, data);
        FUN_141b41ca0((BSFixedString*)&input.str1);
        FUN_141b41ca0((BSFixedString*)&input.str2);
        input.unk40 = _mm_castps_si128(_mm_setzero_ps());
        input.vptr = &DAT_142c4a2a8;
        input.unk38 = 0;
        input.unk50 = 0;
        input.unk58 = 0;
        FUN_14081d3f0(actor->unk48, &DAT_1458d5388, 1);
        result = FUN_140f1e880(&input);
        FUN_14081d3f0(actor->unk48, &DAT_1458d5388, 0);
        if (result)
        {
            bool special = (actor->flags & 0xe) == 6;
            ((InterfaceCall_140d74260)actor->iface.vptr[34])(&actor->iface, special ? 3 : 2);
        }
        else
            ((InterfaceCall_140d74260)actor->iface.vptr[34])(&actor->iface, 1);
    }
    else
    {
        if (mode == 1)
        {
            ((InterfaceCall_140d74260)actor->iface.vptr[34])(&actor->iface, 0);
            return;
        }
        if (mode == 5 || mode == 0)
            return;

        ActionInputData_140d74260 data = { 0.0f };
        Object2_140d74260* manager = FUN_14006b2a0();
        FUN_14016a990(&input, 1, actor, manager->action2, 0, data);
        FUN_141b41ca0((BSFixedString*)&input.str1);
        FUN_141b41ca0((BSFixedString*)&input.str2);
        input.unk40 = _mm_castps_si128(_mm_setzero_ps());
        input.vptr = &DAT_142c4a2a8;
        input.unk38 = 0;
        input.unk50 = 0;
        input.unk58 = 0;
        result = FUN_140f1e880(&input);
        if (result)
        {
            bool special = (actor->flags & 0xe) != 0;
            ((InterfaceCall_140d74260)actor->iface.vptr[34])(&actor->iface, special ? 5 : 0);
        }
        else
            ((InterfaceCall_140d74260)actor->iface.vptr[34])(&actor->iface, 4);
    }

    input.vptr = &DAT_142c4a270;
    ((BSFixedString*)&input.str2)->~BSFixedString();
    ((BSFixedString*)&input.str1)->~BSFixedString();
    FUN_14016a880(&input);
    if (result)
        FUN_140db7dd0(actor);
}
}   // namespace f4m_140d74260

// @f4 0x140d74610
namespace f4m_140d74610 {
struct Member_140d74610;

void FUN_1405a2560(Member_140d74610* member);

struct Object_140d74610
{
    void FUN_140d74610();

    uint8_t unk00[0xE0];
    Member_140d74610* member; // 0xE0
};

// Forwards to the member.
void Object_140d74610::FUN_140d74610()
{
    FUN_1405a2560(member);
}
}   // namespace f4m_140d74610

// @f4 0x140d74630
namespace f4m_140d74630 {
enum SEX { SEX_MALE, SEX_FEMALE };

class TESNPC
{
public:
    SEX GetSex();

    char pad00[0x70];
    uint32_t flags70;       // 0x70

    bool IsFlagged() const { return (flags70 >> 0x13) & 1; }
};

struct Race_140d74630
{
    char pad00[0x1d8];
    uint32_t flags1d8;      // 0x1d8

    bool IsFlagged() const { return (flags1d8 >> 9) & 1; }
};

class Actor_140d74630
{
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
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual void v140();
    virtual void v141();
    virtual void v142();
    virtual void v143();
    virtual void v144();
    virtual Race_140d74630* GetRace();

    char pad08[0xe0 - 0x8];
    TESNPC* npc;            // 0xe0

    int FUN_140d74630();
};

int Actor_140d74630::FUN_140d74630()
{
    int result = 0;
    Race_140d74630* race = GetRace();
    if (!race || !race->IsFlagged())
    {
        result = npc->GetSex();
        if (npc && npc->IsFlagged())
            result = result == 0;
    }
    return result;
}
}   // namespace f4m_140d74630

// @f4 0x140d746a0
namespace f4m_140d746a0 {
// FUN_140d746a0: calls virtual function 76 of the object held at +0xE0.
// src: reasoned (name unknown)
class Inner_140d746a0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk3A();
    virtual void Unk3B();
    virtual void Unk3C();
    virtual void Unk3D();
    virtual void Unk3E();
    virtual void Unk3F();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk4A();
    virtual void Unk4B();
    virtual void Unk4C();  // 260
};

struct Object_140d746a0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    Inner_140d746a0* inner;  // E0

    void FUN_140d746a0();
};

void Object_140d746a0::FUN_140d746a0()
{
    inner->Unk4C();
}
}   // namespace f4m_140d746a0

// @f4 0x140d746c0
namespace f4m_140d746c0 {
// Moves the actor's process down to middle-low through the object at DAT_1458cee98 (FUN_140f097d0), when bit 11 of its form flags is clear and its process is at level 3.
// Written from the game's code with CommonLibF4's names.


// Private stand-ins until include/ has the types.

// src: RTTI (AIProcess), processLevel after CommonLibF4 Actor.h
class AIProcess
{
public:
    unsigned char unknown000[0xDF];
    char processLevel;   // DF
};

// src: RTTI (Actor), members after CommonLibF4 TESForms.h and Actor.h
class Actor
{
public:
    virtual ~Actor();

    bool IsFlagSet(uint32_t bit) const { return ((formFlags >> bit) & 1) != 0; }
    void TryMoveToMiddleLow();   // src: CommonLibF4 TESObjectREFRs.h (TESObjectREFR slot B9; vtable from the f4decomp symbol map)

    unsigned char unknown008[0x8];
    uint32_t formFlags;   // 010
    unsigned char unknown014[0x2EC];
    AIProcess* currentProcess;   // 300
};

class ProcessLists;

extern ProcessLists* DAT_1458cee98;
void FUN_140f097d0(ProcessLists* lists, Actor* actor);

void Actor::TryMoveToMiddleLow()
{
    if (!IsFlagSet(11) && currentProcess && currentProcess->processLevel == 3)
        FUN_140f097d0(DAT_1458cee98, this);
}
}   // namespace f4m_140d746c0

// @f4 0x140d74700
namespace f4m_140d74700 {
class TESObjectCELL;

// Listing uses aligned 128-bit loads/stores (movaps at +0x006f/+0x0072/+0x00c9/+0x00d4).
class __declspec(align(16)) NiPoint3A {
public:
  float x;
  float y;
  float z;

  NiPoint3A() {}
  NiPoint3A(float afX, float afY, float afZ) {
    x = afX;
    y = afY;
    z = afZ;
  }
  NiPoint3A(const NiPoint3A &arOther) {
    _mm_store_ps(&x, _mm_load_ps(&arOther.x));
  }
  NiPoint3A &operator=(const NiPoint3A &arOther) {
    _mm_store_ps(&x, _mm_load_ps(&arOther.x));
    return *this;
  }
  NiPoint3A operator-(const NiPoint3A &arOther) const {
    NiPoint3A res;
    _mm_store_ps(&res.x, _mm_sub_ps(_mm_load_ps(&x), _mm_load_ps(&arOther.x)));
    return res;
  }
  float SqrXYLength() const {
    return x * x + y * y;
  }
};

template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer(T *apObject = 0) : m_pObject(apObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
};

struct OBJ_REFR {
  NiPoint3A Angle;
  NiPoint3A Location;
  void *pObjectReference;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char pad30[0xb8 - 0x30];
  TESObjectCELL *pParentCell;
  OBJ_REFR data;
  TESObjectCELL *GetParentCell() const { return pParentCell; }
  const NiPoint3A &GetLocation() const { return data.Location; }
};

class Actor : public TESObjectREFR {
public:
  // Listing has no C++ EH unwind frame (sub rsp, 0x50 with no -2 state cookie); GetMount does not throw.
  bool GetMount(NiPointer<Actor> &arspMount) const throw();
  bool OutsideSkyCellRange() const;
};

class TES {
public:
  char pad00[0x48];
  int iCurrentGridX;
  int iCurrentGridY;
  int iCurrentQueuedX;
  int iCurrentQueuedY;
  TESObjectCELL *pInteriorCell;
  TESObjectCELL **pInteriorBuffer;
  TESObjectCELL **pExteriorBuffer;
  unsigned int iTempInteriorBufferSize;
  unsigned int iTempExteriorBufferSize;
  int iSaveGridX;
  int iSaveGridY;

  // Actor.obj has no C++ EH frame (sub rsp, 0x50; no -2 unwind state), forcing throw() under /EHsc.
  TESObjectCELL *GetSkyCell() const throw();
  TESObjectCELL *GetInterior() const { return pInteriorCell; }
};

extern TES *DAT_145aa4288;
extern float DAT_1436e9b88;

// src: PC_PDB_2019 0x140d74700
bool Actor::OutsideSkyCellRange() const {
  bool bResult = true;
  if (DAT_145aa4288->GetSkyCell() == GetParentCell()) {
    NiPointer<Actor> spMount;
    NiPoint3A checkLoc = (GetMount(spMount) && spMount) ? spMount->GetLocation() : GetLocation();
    TES *pTES = DAT_145aa4288;
    float fMaxDist = DAT_1436e9b88 * 4096.0f;
    float fMaxDistSq = fMaxDist * fMaxDist;
    int iGridX = pTES->iSaveGridX;
    int iGridY = pTES->iSaveGridY;
    if (!pTES->pInteriorCell)
      iGridY = pTES->iCurrentGridY;
    if (!pTES->pInteriorCell)
      iGridX = pTES->iCurrentGridX;
    NiPoint3A gridcenter(static_cast<float>(iGridX << 12), static_cast<float>(iGridY << 12), 0.0f);
    bResult = (gridcenter - checkLoc).SqrXYLength() > fMaxDistSq;
  }
  return bResult;
}
}   // namespace f4m_140d74700

// @f4 0x140d74840
namespace f4m_140d74840 {
class Actor;
class NiAVObject;
class NiPoint3;
class TESObjectCELL;

enum IO_TASK_PRIORITY : int;

class TESForm {
protected:
    virtual ~TESForm();

    const void* sourceFiles;
    unsigned int formFlags;
    unsigned int formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};

class TESObjectREFR : public TESForm {
protected:
    void Set3D(NiAVObject* object, bool update) { GetReferenceVTable().set3D(this, object, update); }
    NiAVObject* Get3D() const { return GetReferenceVTable().get3D(this); }

    unsigned char referenceState[0xb8 - sizeof(TESForm)];
    TESObjectCELL* parentCell;

private:
    struct VTable {
        void* beforeSet3D[0x440 / sizeof(void*)];
        void (*set3D)(TESObjectREFR*, NiAVObject*, bool);
        void* beforeGet3D[3];
        NiAVObject* (*get3D)(const TESObjectREFR*);
    };

    const VTable& GetReferenceVTable() const { return **reinterpret_cast<const VTable* const*>(this); }
};

class TESObjectCELL {
public:
    static bool CheckRefWants3D(const TESObjectCELL* cell, const TESObjectREFR* reference);
};

class TES {
public:
    bool IsCellLoaded(TESObjectCELL* cell, bool includeSkyCell);
    IO_TASK_PRIORITY GetCellPriority(const TESObjectCELL* cell, NiPoint3* position);
};

class ModelLoader {
public:
    void QueueReference(TESObjectREFR* reference, IO_TASK_PRIORITY priority, bool queueImmediately);
};

class ProcessLists {
public:
    void AddActorToTempChangeList(Actor* actor);
};

namespace TESObjectREFR_Events {
void SendObjectLoaded(unsigned int formID, bool loaded);
}

struct Record_1400e4680;
bool IsStateByteOne(const void* loader, const Record_1400e4680* reference);

extern TES* DAT_145aa4288;
extern ModelLoader* DAT_1458cee90;
extern ProcessLists* DAT_1458cee98;

class Actor : public TESObjectREFR {
public:
    virtual bool TryChangeSkyCellActorsProcessLevel();
    bool OutsideSkyCellRange() const;

private:
    Actor* AsActor() { return formType == 0x41 ? this : 0; }
};

// src: PC_PDB_2019 0x140d74840
bool Actor::TryChangeSkyCellActorsProcessLevel()
{
    TESObjectCELL* cell = parentCell;
    if (Get3D() && (!cell || !DAT_145aa4288->IsCellLoaded(cell, true) || OutsideSkyCellRange())) {
        Set3D(0, true);
        TESObjectREFR_Events::SendObjectLoaded(formID, false);
        DAT_1458cee98->AddActorToTempChangeList(AsActor());
        return true;
    }

    if (!Get3D() && !IsStateByteOne(DAT_1458cee90, reinterpret_cast<const Record_1400e4680*>(this)) && cell &&
        DAT_145aa4288->IsCellLoaded(cell, true) && TESObjectCELL::CheckRefWants3D(cell, this)) {
        ModelLoader* loader = DAT_1458cee90;
        loader->QueueReference(this, DAT_145aa4288->GetCellPriority(cell, 0), true);
        DAT_1458cee98->AddActorToTempChangeList(AsActor());
        return true;
    }
    return false;
}
}   // namespace f4m_140d74840

// @f4 0x140d74990
namespace f4m_140d74990 {
class TES;
class ModelLoader;
class NiAVObject;
class BipedAnim;
class ExtraDataList;
class TESBoundObject;
class TESObjectREFR;

struct BSTSmartPointerIntrusiveRefCount;
class NiPoint3;
enum IO_TASK_PRIORITY {};
enum RESET_3D_FLAGS {};
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
  T *pPtr;
  BSTSmartPointer() : pPtr(0) {}
  BSTSmartPointer(const BSTSmartPointer &r) : pPtr(r.pPtr) {}
  ~BSTSmartPointer() {}
};

class NiCamera {
public:
  char transform[0xa0];
  float x, y, z;
};
extern NiCamera *FUN_140d3c6b0();

class TESObjectCELL {
public:
  char form[0x10];
  unsigned uiFormFlags;
  bool GetFormFlag(unsigned uiBit) const { return ((uiFormFlags >> uiBit) & 1) != 0; }
};

class TESNPC {
public:
  char data[0x23c];
  unsigned short usFarDistance;
  char more[0x2a0 - 0x23e];
  TESBoundObject *pFarSkin;
  void InitParts(TESObjectREFR *apRef, const BSTSmartPointer<BipedAnim> &aspBipedAnim, bool abForceInitDefaultWorn);
};

class AIProcess {
public:
  char data[0xdf];
  unsigned char cProcessLevel;
  bool QFarGeometry() const;
  void SetFarGeometry(bool abFlags);
  void Set3DUpdateFlag(RESET_3D_FLAGS aeFlag);
};

extern TES *DAT_145aa4288;
class TES {
public:
  static TES *GetSingleton() { return DAT_145aa4288; }
  IO_TASK_PRIORITY GetCellPriority(const TESObjectCELL *apCell, NiPoint3 *apPos);
};
extern ModelLoader *DAT_1458cee90;
class ModelLoader {
public:
  static ModelLoader *GetSingleton() { return DAT_1458cee90; }
  void QueueReference(TESObjectREFR *apRef, IO_TASK_PRIORITY aePriority, bool abAllowQueueReferenceQueuing);
};

class TESObjectREFR {
public:
  virtual void VMethod0();
  virtual void VMethod1();
  virtual void VMethod2();
  virtual void VMethod3();
  virtual void VMethod4();
  virtual void VMethod5();
  virtual void VMethod6();
  virtual void VMethod7();
  virtual void VMethod8();
  virtual void VMethod9();
  virtual void VMethod10();
  virtual void VMethod11();
  virtual void VMethod12();
  virtual void VMethod13();
  virtual void VMethod14();
  virtual void VMethod15();
  virtual void VMethod16();
  virtual void VMethod17();
  virtual void VMethod18();
  virtual void VMethod19();
  virtual void VMethod20();
  virtual void VMethod21();
  virtual void VMethod22();
  virtual void VMethod23();
  virtual void VMethod24();
  virtual void VMethod25();
  virtual void VMethod26();
  virtual void VMethod27();
  virtual void VMethod28();
  virtual void VMethod29();
  virtual void VMethod30();
  virtual void VMethod31();
  virtual void VMethod32();
  virtual void VMethod33();
  virtual void VMethod34();
  virtual void VMethod35();
  virtual void VMethod36();
  virtual void VMethod37();
  virtual void VMethod38();
  virtual void VMethod39();
  virtual void VMethod40();
  virtual void VMethod41();
  virtual void VMethod42();
  virtual void VMethod43();
  virtual void VMethod44();
  virtual void VMethod45();
  virtual void VMethod46();
  virtual void VMethod47();
  virtual void VMethod48();
  virtual void VMethod49();
  virtual void VMethod50();
  virtual void VMethod51();
  virtual void VMethod52();
  virtual void VMethod53();
  virtual void VMethod54();
  virtual void VMethod55();
  virtual void VMethod56();
  virtual void VMethod57();
  virtual void VMethod58();
  virtual void VMethod59();
  virtual void VMethod60();
  virtual void VMethod61();
  virtual void VMethod62();
  virtual void VMethod63();
  virtual void VMethod64();
  virtual void VMethod65();
  virtual void VMethod66();
  virtual void VMethod67();
  virtual void VMethod68();
  virtual void VMethod69();
  virtual void VMethod70();
  virtual void VMethod71();
  virtual void VMethod72();
  virtual void VMethod73();
  virtual void VMethod74();
  virtual void VMethod75();
  virtual void VMethod76();
  virtual void VMethod77();
  virtual void VMethod78();
  virtual void VMethod79();
  virtual void VMethod80();
  virtual void VMethod81();
  virtual void VMethod82();
  virtual void VMethod83();
  virtual void VMethod84();
  virtual void VMethod85();
  virtual void VMethod86();
  virtual void VMethod87();
  virtual void VMethod88();
  virtual void VMethod89();
  virtual void VMethod90();
  virtual void VMethod91();
  virtual void VMethod92();
  virtual void VMethod93();
  virtual void VMethod94();
  virtual void VMethod95();
  virtual void VMethod96();
  virtual void VMethod97();
  virtual void VMethod98();
  virtual void VMethod99();
  virtual void VMethod100();
  virtual void VMethod101();
  virtual void VMethod102();
  virtual void VMethod103();
  virtual void VMethod104();
  virtual void VMethod105();
  virtual void VMethod106();
  virtual void VMethod107();
  virtual void VMethod108();
  virtual void VMethod109();
  virtual void VMethod110();
  virtual void VMethod111();
  virtual void VMethod112();
  virtual void VMethod113();
  virtual void VMethod114();
  virtual void VMethod115();
  virtual void VMethod116();
  virtual void VMethod117();
  virtual void VMethod118();
  virtual void VMethod119();
  virtual void VMethod120();
  virtual void VMethod121();
  virtual void AddObjectToContainer(TESBoundObject *apObject, BSTSmartPointer<ExtraDataList> aspExtra, int aiCount, TESObjectREFR *apOldContainer, int aeReason);
  virtual void VMethod123();
  virtual void VMethod124();
  virtual void VMethod125();
  virtual void VMethod126();
  virtual void VMethod127();
  virtual void VMethod128();
  virtual void VMethod129();
  virtual void VMethod130();
  virtual void VMethod131();
  virtual void VMethod132();
  virtual void VMethod133();
  virtual void VMethod134();
  virtual void VMethod135();
  virtual void VMethod136();
  virtual void VMethod137();
  virtual void VMethod138();
  virtual void VMethod139();
  virtual NiAVObject *Get3D() const;
  virtual void VMethod141();
  virtual void VMethod142();
  virtual void VMethod143();
  virtual void VMethod144();
  virtual void VMethod145();
  virtual void VMethod146();
  virtual void VMethod147();
  virtual void VMethod148();
  virtual void VMethod149();
  virtual void VMethod150();
  virtual void VMethod151();
  virtual void VMethod152();
  virtual void VMethod153();
  virtual void VMethod154();
  virtual void VMethod155();
  virtual void VMethod156();
  virtual void VMethod157();
  virtual void VMethod158();
  virtual void VMethod159();
  virtual void VMethod160();
  virtual void VMethod161();
  virtual const BSTSmartPointer<BipedAnim> &GetBiped() const;
  char form[0xb8 - 8];
  TESObjectCELL *pParentCell;
  char loc[0xd0 - 0xc0];
  float x, y, z;
  char pad[0xe0 - 0xdc];
  TESBoundObject *pBaseObject;
  unsigned int GetInventoryObjectCount(const TESBoundObject *apObject) const;
};

class Actor : public TESObjectREFR {
public:
  char more[0x300 - 0xe8];
  AIProcess *pCurrentProcess;
  int GetProcessLevel() const { return pCurrentProcess ? pCurrentProcess->cProcessLevel : -1; }
  TESNPC *GetNPC() const { return (TESNPC *)pBaseObject; }
  void RemoveFarSkinObject();
  bool UpdateSkyCellSkin();
};

// src: PC_PDB_2019 0x140d74990
bool Actor::UpdateSkyCellSkin() {
  if (GetProcessLevel() != 0)
    return false;
  TESObjectCELL *pCell = pParentCell;
  TESNPC *pNPC = GetNPC();
  TESBoundObject *pSkin = pNPC->pFarSkin;
  if (pCell && pCell->GetFormFlag(13) && pSkin) {
    NiCamera *pCamera = FUN_140d3c6b0();
    float dx = pCamera->x - x;
    float dy = pCamera->y - y;
    float dz = pCamera->z - z;
    float fFarDistance = (float)pNPC->usFarDistance;
    if (fFarDistance > 0.0f && dx * dx + dy * dy + dz * dz > fFarDistance * fFarDistance) {
      if (pCurrentProcess->QFarGeometry())
        return false;
      pCurrentProcess->SetFarGeometry(true);
      if (GetInventoryObjectCount(pSkin) == 0)
        AddObjectToContainer(pSkin, BSTSmartPointer<ExtraDataList>(), 1, 0, 0);
      if (Get3D()) {
        GetNPC()->InitParts(this, GetBiped(), true);
        ModelLoader::GetSingleton()->QueueReference(this, TES::GetSingleton()->GetCellPriority(pParentCell, 0), true);
        pCurrentProcess->Set3DUpdateFlag((RESET_3D_FLAGS)0x81);
      }
      return true;
    }
  }
  RemoveFarSkinObject();
  return false;
}
}   // namespace f4m_140d74990

// @f4 0x140d74cb0
namespace f4m_140d74cb0 {
extern void* DAT_1458cee98;
void FUN_140d9a170(void*);
void FUN_140f09940(void*, void*);

void FUN_140d74cb0(void* apArg1)
{
    FUN_140d9a170(apArg1);
    FUN_140f09940(DAT_1458cee98, apArg1);
}
}   // namespace f4m_140d74cb0

// @f4 0x140d74ce0
namespace f4m_140d74ce0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void vf140();
    virtual void vf141();
    virtual void vf142();
    virtual void vf143();
    virtual void vf144();
    virtual void vf145();
    virtual void vf146();
    virtual void vf147();
    virtual void vf148();
    virtual void vf149();
    virtual void vf150();
    virtual void vf151();
    virtual void vf152();
    virtual void vf153();
    virtual void vf154();
    virtual void vf155();
    virtual void vf156();
    virtual void vf157();
    virtual void vf158();
    virtual void vf159();
    virtual void vf160();
    virtual void vf161();
    virtual void vf162();
    virtual void vf163();
    virtual void vf164();
    virtual void vf165();
    virtual void vf166();
    virtual void vf167();
    virtual void vf168();
    virtual void vf169();
    virtual void vf170();
    virtual void vf171();
    virtual void vf172();
    virtual void vf173();
    virtual void vf174();
    virtual void vf175();
    virtual void vf176();
    virtual void vf177();
    virtual void vf178();
    virtual void vf179();
    virtual void vf180();
    virtual void vf181();
    virtual void vf182();
    virtual void vf183();
    virtual void vf184();
    virtual void vf185();
    virtual void vf186();
    virtual void vf187();
    virtual void vf188();
    virtual void vf189();
    virtual void vf190();
    virtual void vf191();
    virtual unsigned char vf192(int);
    uint8_t pad8[0x8];
    unsigned int m10; // +0x10
    uint8_t pad14[0x428];
    unsigned int m43c; // +0x43c
};

extern void* DAT_145aa4388;
void FUN_14040eed0(void*);
void FUN_140d78330(void*, int, float, unsigned char, unsigned char);
void FUN_140dfed60(void*, void*, int);

void FUN_140d74ce0(Object* apArg1)
{
    FUN_14040eed0(apArg1);
    uint8_t flag = (uint8_t)(apArg1->m43c >> 18) & 1;
    if ((flag & flag) == 0)
    {
        if ((((uint8_t)(apArg1->m10 >> 11) & 1)) == 0)
        {
            if ((((uint8_t)(apArg1->m10 >> 5) & 1)) == 0)
            {
                if (apArg1->vf192(0) == 0)
                {
                    FUN_140dfed60(apArg1, DAT_145aa4388, 0);
                    FUN_140d78330(apArg1, 0, 0.0f, 1, 0);
                }
            }
        }
    }
}
}   // namespace f4m_140d74ce0

// @f4 0x140d74d60
namespace f4m_140d74d60 {
void FUN_140da8700();

void FUN_140d74d60(void)
{
    FUN_140da8700();
    return;
}
}   // namespace f4m_140d74d60

// @f4 0x140d74d70
namespace f4m_140d74d70 {
struct Process_140d74d70
{
    uint32_t GetState() const { return state; }

    uint64_t unk00[27];
    uint8_t  unkD8[7];
    uint8_t  state; // 0xDF
};

struct Info_140d74d70
{
    uint64_t unk00[6];
    uint16_t unk30;
    uint8_t  flags; // 0x32
};

struct Clock_140d74d70;
extern Clock_140d74d70* DAT_1458d0ac0;

uint32_t FUN_140d1db40(Clock_140d74d70* clock);
void     FUN_140380de0(uint32_t formID, uint32_t value);

struct Actor_140d74d70
{
    bool            FUN_140480d10(uint32_t unk);
    Info_140d74d70* FUN_14047f420();
    bool            FUN_14040ec60();
    void            FUN_140d74d70();

    uint64_t           unk000;
    uint64_t           unk008;
    uint32_t           unk010;
    uint32_t           formID;  // 0x14
    uint64_t           unk018[93];
    Process_140d74d70* process; // 0x300
    uint64_t           unk308[46];
    uint32_t           stamp;   // 0x478
};

// Stamps the actor with the current time and reports it, or reports "none" when the actor does not qualify.
void Actor_140d74d70::FUN_140d74d70()
{
    uint32_t state = process ? process->GetState() : 1;
    if (state == 0)
    {
        stamp = FUN_140d1db40(DAT_1458d0ac0);
        if (FUN_140480d10(0))
        {
            uint32_t value = stamp;
            Info_140d74d70* info = FUN_14047f420();
            if ((info && (info->flags & 1)) || !FUN_14040ec60())
            {
                value = 0xFFFFFFFF;
            }
            FUN_140380de0(formID, value);
        }
    }
}
}   // namespace f4m_140d74d70
