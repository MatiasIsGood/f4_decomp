// src/f4staging/f4blk_140fd0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "NiRefObject.h"
#include <DirectXMath.h>
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x140fd2230
namespace f4m_140fd2230 {
extern "C" uint32_t FUN_1402fabd0(void* self);

struct Cls_140fd2230 {
    uint8_t unk00[0xe0];
    void* ptr0e0;
};

extern "C" void FUN_140fd2230(Cls_140fd2230* self, uint32_t* out)
{
    *out = 0;
    uint32_t v = FUN_1402fabd0(self->ptr0e0);
    *out = (*out & 0xffffff80U) | (v & 0x7fU);
    void** vtable = *reinterpret_cast<void***>(self);
    typedef uint32_t (__fastcall *Fn)(Cls_140fd2230*);
    uint32_t r = reinterpret_cast<Fn>(vtable[0xe0])(self);
    *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(out) + 2) = 0;
    *out |= r << 16;
}
}   // namespace f4m_140fd2230

// @f4 0x140fd2290
namespace f4m_140fd2290 {
// FUN_140fd2290: passes the call on to the object held at +0xE0.
// src: reasoned (name unknown)
struct Inner_140fd2290 {
    uint64_t unk00;  // 00

    void FUN_1402fabd0();
};

struct Object_140fd2290 {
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
    Inner_140fd2290* inner;  // E0

    void FUN_140fd2290();
};

void Object_140fd2290::FUN_140fd2290()
{
    inner->FUN_1402fabd0();
}
}   // namespace f4m_140fd2290

// @f4 0x140fd24e0
namespace f4m_140fd24e0 {
class NiPoint3
{
public:
    NiPoint3() throw() {}
    NiPoint3(float ax, float ay, float az) throw() : x(ax), y(ay), z(az) {}
    float x, y, z;
};

inline NiPoint3 operator*(const NiPoint3& v, float s) { return NiPoint3(v.x * s, v.y * s, v.z * s); }

class Projectile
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
    virtual void v145();
    virtual void v146();
    virtual void v147();
    virtual void v148();
    virtual void v149();
    virtual void v150();
    virtual void v151();
    virtual void v152();
    virtual void v153();
    virtual void v154();
    virtual void v155();
    virtual void v156();
    virtual void v157();
    virtual void v158();
    virtual void v159();
    virtual void v160();
    virtual void v161();
    virtual void v162();
    virtual void v163();
    virtual void v164();
    virtual void v165();
    virtual void v166();
    virtual void v167();
    virtual void v168();
    virtual void v169();
    virtual void v170();
    virtual void v171();
    virtual void GetVelocity(NiPoint3& arVelocity);   // slot 172

    void Move(float afDeltaTime);
    void Move(const NiPoint3& arDeltaMove);
    bool ApplyGravity(const NiPoint3& arDeltaMove, float afDeltaTime);

    char pad08[0x258];
    uint64_t uiFlags;               // 0x260
};

// src: PC_PDB_2019 0x140fd24e0
void Projectile::Move(float afDeltaTime)
{
    if (afDeltaTime > 0.0f)
    {
        bool noFlag = !((uiFlags >> 32) & 1);
        NiPoint3 velocity;
        GetVelocity(velocity);
        NiPoint3 rdeltaMove = velocity * afDeltaTime;
        ApplyGravity(rdeltaMove, afDeltaTime);
        if (noFlag)
            uiFlags |= 0x100000000ULL;
        Move(rdeltaMove);
    }
}
}   // namespace f4m_140fd24e0

// @f4 0x140fd25a0
namespace f4m_140fd25a0 {
// src: PC_PDB_2019 0x140fd25a0 (function name, parameter name)
// src: PDB 1.10.155 (class, base, member, method, parameter, local and function names, layouts)

// src: PDB 1.10.155 (members, the default constructor and the sum with their parameters); a private stand-in until
// include/ has it
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3(const NiPoint3& arOther) : x(arOther.x), y(arOther.y), z(arOther.z) {}

    NiPoint3 operator+(const NiPoint3& pt) const { return NiPoint3(x + pt.x, y + pt.y, z + pt.z); }

    float x;
    float y;
    float z;
};

// src: PDB 1.10.155 (the union's array member, SetXMVector and its parameter, with the body of the game's own copy
// 0x14000b180); the union's other member is not used here
class NiPoint4
{
public:
    void SetXMVector(const __m128& arVector) { _mm_store_ps(m_pt, arVector); }

    union
    {
        float m_pt[4];
        uint8_t unknown000[0x10];
    };
};

// src: PDB 1.10.155 (member, SetXMCol and its parameters, with the body of the game's own copy 0x14000b170)
class NiMatrix3
{
public:
    void SetXMCol(unsigned int auiIndex, const __m128& arRow) { m_pEntry[auiIndex].SetXMVector(arRow); }

    NiPoint4 m_pEntry[3];
};

// src: PDB 1.10.155 (members, the default constructor, QTranslateScale and SetTranslateScale with its parameter, with
// the bodies of the game's own copies 0x14001f640, 0x14000b060 and 0x14000b160: the translation and the scale are read
// and written as one vector); a private stand-in until include/ has it
class NiTransform
{
public:
    NiTransform() : m_fScale(1.0f) {}

    __m128 QTranslateScale() const { return _mm_load_ps(&m_Translate.x); }
    void SetTranslateScale(const __m128& aXM) { _mm_store_ps(&m_Translate.x, aXM); }

    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

// vHk2BSScaleSC (src: PDB 1.10.155): the Havok-to-game scale as a vector, a header's file-static variable that each
// unit holds a copy of; this unit's copy, which the shared map does not name
extern __m128 DAT_145ad6f50;

// src: PDB 1.10.155 (the function and its parameter names), with the body of the game's own copy 0x140243b30: the
// Havok rotation's columns are the matrix's rows without their fourth lane, and the translation is scaled to game
// units while the transform keeps its scale in the fourth lane
inline NiTransform& HK2NI(NiTransform& arNiTran, const hkTransformf& arhkTran)
{
    arNiTran.m_Rotate.SetXMCol(0, DirectX::XMVectorAndInt(arhkTran.getRotation().getColumn(0).m_quad, DirectX::g_XMMask3));
    arNiTran.m_Rotate.SetXMCol(1, DirectX::XMVectorAndInt(arhkTran.getRotation().getColumn(1).m_quad, DirectX::g_XMMask3));
    arNiTran.m_Rotate.SetXMCol(2, DirectX::XMVectorAndInt(arhkTran.getRotation().getColumn(2).m_quad, DirectX::g_XMMask3));
    arNiTran.SetTranslateScale(
        DirectX::XMVectorOrInt(DirectX::XMVectorAndInt(arNiTran.QTranslateScale(), DirectX::g_XMMaskW),
                               DirectX::XMVectorMultiply(arhkTran.getTranslation().m_quad, DAT_145ad6f50)));
    return arNiTran;
}

// src: PDB 1.10.155 (member); hknp's headers are not in the Havok 2014.1.0 SDK; a private stand-in until include/ has
// it
class hknpBody
{
public:
    hkTransformf m_transform;

private:
    uint8_t unknown040[0x50];
};

// src: PDB 1.10.155 (GetBody); a private stand-in until include/ has it
class bhkNPCollisionObject
{
public:
    const hknpBody* GetBody() const;
};

// src: PDB 1.10.155 (member, the conversion and the member access)
template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

private:
    T* m_pObject;
};

// src: PDB 1.10.155 (the virtual destructor; the size, 0x20)
class TESForm
{
public:
    virtual ~TESForm();

private:
    uint8_t unknown008[0x18];
};

// src: PDB 1.10.155 (base, member, both Move overloads and their parameters); a private stand-in until include/ has it
class Projectile : public TESObjectREFR
{
public:
    void Move(const NiPoint3& arDeltaMove);
    void Move(const NiPoint3& arFrom, const NiPoint3& arTo);

private:
    uint8_t unknown110[0x60];
    NiPointer<bhkNPCollisionObject> spCollisionObject;
};

// Moves the projectile by the given offset from where its collision body is now.
void Projectile::Move(const NiPoint3& arDeltaMove)
{
    if (spCollisionObject)
    {
        NiTransform transform;
        HK2NI(transform, spCollisionObject->GetBody()->m_transform);
        NiPoint3 ptfrom = transform.m_Translate;
        NiPoint3 ptto = ptfrom + arDeltaMove;
        Move(ptfrom, ptto);
    }
}
}   // namespace f4m_140fd25a0

// @f4 0x140fd2f30
namespace f4m_140fd2f30 {
struct HandleRefCount
{
    virtual ~HandleRefCount();
    virtual void DeleteThis();
    volatile long references;

    void Release()
    {
        if (!(_InterlockedDecrement(&references) & 0x3ff))
            DeleteThis();
    }
};

struct Reference;
struct Event;
struct Action;

struct ReferenceDispatch
{
    void (*referenceOperations[0x7a0 / sizeof(void*)])();
    bool (*acceptsEvent)(Reference*, Event*);
    void (*actorOperations[(0x7f0 - 0x7a8) / sizeof(void*)])();
    bool (*canPerformAction)(Reference*);
};

struct Reference
{
    ReferenceDispatch* dispatch;
    uint8_t formState[0x12];
    uint8_t type;
    HandleRefCount handle;
};

struct Actor : Reference {};

struct Action
{
    uint8_t actionState[0x1a8];
    uint32_t targetHandle;
    uint8_t eventState[0xa4];
    uint32_t eventId;
    uint32_t eventArguments[3];
    uint64_t flags : 32;
};

struct ReferencePointer
{
    Reference* object;

    void Release()
    {
        if (object)
            object->handle.Release();
    }
};

void FUN_14000ac90(const uint32_t& handle, Reference*& result);
void FUN_140e05a30(Actor* actor, Event* event, uint32_t eventId, Action* action);

void FUN_140fd2f30(Action* action, Event* event)
{
    uint32_t target = action->targetHandle;
    ReferencePointer resolved = {0};
    FUN_14000ac90(target, resolved.object);
    ReferencePointer reference = resolved;
    if (reference.object) {
        Actor* actor = reference.object->type == 0x41 ? static_cast<Actor*>(reference.object) : 0;
        if (actor && actor->dispatch->acceptsEvent(actor, event) &&
            (!(static_cast<uint8_t>(action->flags >> 19) & 1) ||
             actor->dispatch->canPerformAction(actor))) {
            FUN_140e05a30(actor, event, action->eventId, action);
        }
    }
    reference.Release();
}
}   // namespace f4m_140fd2f30

// @f4 0x140fd2ff0
namespace f4m_140fd2ff0 {
struct GlobalSettings_140fd2ff0
{
    uint8_t unk00[0x360];                     
    uint32_t flags360;                        
};

struct NiPoint3_140fd2ff0
{
    float x;                                  
    float y;                                  
    float z;                                  
};

struct RefCounted_140fd2ff0
{
    virtual void Release(int flags) = 0;
    long refCount;                            
};

struct BGSObjectInstance_140fd2ff0
{
    void* unk00;                              
    RefCounted_140fd2ff0* reference;          
};

struct TESForm_140fd2ff0
{
    uint8_t unk00[0xc0];                      
    uint32_t flagsC0;                         
    uint8_t unkc4[0x1c];                      
    float floatE0;                            
    uint32_t unkE4;                           
    uint8_t unke8[8];                         
    void* unkF0;                              
    uint8_t unkF8[0x20];                      
    void* unk118;                             
};

struct NiAVObject_140fd2ff0
{
    void** vtable;                            
    uint8_t unk08[0x98];                      
    NiPoint3_140fd2ff0 positionA0;            
    uint8_t unka8[0x5c];                      
    uint64_t flags108;                        
    uint8_t unk110[0x90];                     
    float float1a0;                           
    float float1a4;                           
    uint8_t unk1a8[0xc];                      
    float float1b4;                           
};

struct CasterObject_140fd2ff0
{
    void** vtable;                            
    uint8_t unk08[0x98];                      
    NiPoint3_140fd2ff0 positionA0;            
};

struct MagicCaster_140fd2ff0
{
    void** vtable;                            
};

struct ProjectileFlags_140fd2ff0
{
    uint64_t low : 8;
    uint64_t bit8 : 1;
    uint64_t middle : 33;
    uint64_t bit42 : 1;
    uint64_t high : 21;
};

struct Projectile
{
    void Do3DLoaded();
    void** vtable;                            
    uint8_t unk08[8];                         
    uint32_t flags10;                         
    uint8_t unk14[0xa4];                      
    void* queuedReference;                    
    uint8_t unkc0[0x10];                      
    float positionX;                          
    float positionY;                          
    float positionZ;                          
    TESForm_140fd2ff0* form;                  
    uint8_t unke8[0xc0];                      
    uint32_t unk1a8;                          
    uint8_t unk1ac[4];                        
    uint8_t unk1b0[0x80];                     
    uint32_t unk230;                          
    uint8_t unk234[4];                        
    BGSObjectInstance_140fd2ff0 object238;    
    uint8_t unk248[0x18];                     
    union
    {
        uint64_t flags260;
        ProjectileFlags_140fd2ff0 flagBits260;
    };
};

struct ModelAttachArgs_140fd2ff0
{
    float value;                              
    uint64_t unk08;                           
    uint64_t unk10;                           
    uint32_t unk18;                           
};

extern GlobalSettings_140fd2ff0* DAT_145a73360;
extern void* DAT_145aa4288;
extern float DAT_1458d08b4;
extern uint32_t DAT_145aa4390;
extern void* DAT_1458d3478;

void FUN_1402f7b50(BGSObjectInstance_140fd2ff0* object, void* form, void* data);
void FUN_1402f7c20(BGSObjectInstance_140fd2ff0* destination, const BGSObjectInstance_140fd2ff0* source);
bool FUN_14013a2f0(TESForm_140fd2ff0* form);
void FUN_140154160(Projectile* self, bool destructible);
void FUN_140153d70(unsigned int* value, bool set);
void FUN_140fcb850(Projectile* self);
void FUN_140fce9a0(Projectile* self);
void FUN_1400faac0(void* cell, void* refr, void* queued, void* unused, bool flag, void* model);
MagicCaster_140fd2ff0* FUN_140fd0850(Projectile* self);
void FUN_14040c060(Projectile* self, const NiPoint3_140fd2ff0& position);
void FUN_140fd53b0(Projectile* self, bool flag, int mode, void* model);
void FUN_141ba3c40(void* node, const ModelAttachArgs_140fd2ff0& args);
void FUN_140fd60b0(Projectile* self);
void FUN_140fcf230(Projectile* self);
void FUN_140fd2b20(Projectile* self);
void* FUN_141ac9a70();
float FUN_141accf10(void* context, const NiPoint3_140fd2ff0* position);
void FUN_140fd99c0(void* state, void* source, float value);
void FUN_141ac8720(void* state, void* model);
void FUN_141ac8040(void* state);
void FUN_140fd0d40(Projectile* self);
void FUN_1410a7e90(void* manager, Projectile* self);

inline bool Bit2_140fd2ff0(uint32_t f) { return (f >> 2) & 1; }
inline bool Bit64_140fd2ff0(uint64_t f, int n) { return (f >> n) & 1; }
typedef void (*VoidFn_140fd2ff0)(void*);
typedef bool (*BoolFn_140fd2ff0)(void*);
typedef void* (*PtrFn_140fd2ff0)(void*);

// src: PC_PDB_2019 0x140fd2ff0 (Game/Ai/Combat/Projectile.cpp)
void Projectile::Do3DLoaded()
{
    bool special = ((static_cast<uint8_t>(DAT_145a73360->flags360 >> 1) & 1) != 0)
                || ((static_cast<uint8_t>(this->flags10 >> 0x15) & 1) != 0);

    if (this->object238.unk00 == 0)
    {
        BGSObjectInstance_140fd2ff0 instance;
        FUN_1402f7b50(&instance, this->form->unk118, 0);
        FUN_1402f7c20(&this->object238, &instance);
        RefCounted_140fd2ff0* reference = (&instance)[0].reference;
        if (reference)
        {
            if (_InterlockedDecrement(&reference->refCount) == 0)
                reference->Release(1);
        }
    }

    if (FUN_14013a2f0(this->form))
        FUN_140154160(this, true);
    FUN_140153d70(reinterpret_cast<unsigned int*>(this), true);

    this->flagBits260.bit8 = 1;
    this->flagBits260.bit42 = 0;
    FUN_140fcb850(this);

    reinterpret_cast<VoidFn_140fd2ff0>(this->vtable[0x428 / 8])(this);
    NiAVObject_140fd2ff0* model = static_cast<NiAVObject_140fd2ff0*>(
        reinterpret_cast<PtrFn_140fd2ff0>(this->vtable[0x460 / 8])(this));

    if (model)
    {
        if ((static_cast<uint8_t>(model->flags108 >> 0xe) & 1) != 0)
        {
            NiAVObject_140fd2ff0* effect = static_cast<NiAVObject_140fd2ff0*>(
                reinterpret_cast<PtrFn_140fd2ff0>(model->vtable[0x30 / 8])(model));
            if (effect)
            {
                effect->float1b4 = 1.0f;
                effect->float1a4 = 1.0f;
                effect->float1a0 = 1.0f;
                (&effect->flags108)[0] |= 0x2000000000ULL;
            }
        }
    }

    FUN_140fce9a0(this);

    if (!Bit64_140fd2ff0(this->flags260, 1))
    {
        FUN_1400faac0(DAT_145aa4288, this, this->queuedReference, 0, false, model);
        reinterpret_cast<VoidFn_140fd2ff0>(this->vtable[0x740 / 8])(this);
        reinterpret_cast<VoidFn_140fd2ff0>(this->vtable[0x668 / 8])(this);
    }

    float zero = 0.0f;

    if (model)
    {
        MagicCaster_140fd2ff0* caster = FUN_140fd0850(this);
        if (caster)
        {
            uint64_t casterFlags = this->flags260;
            uint8_t bit28 = static_cast<uint8_t>(casterFlags >> 0x1c);
            uint8_t bit29 = static_cast<uint8_t>(casterFlags >> 0x1d);
            if ((bit28 & 1) == 0 && (bit29 & 1) == 0)
            {
                if (!reinterpret_cast<BoolFn_140fd2ff0>(this->vtable[0x638 / 8])(this))
                {
                    CasterObject_140fd2ff0* casterObject = static_cast<CasterObject_140fd2ff0*>(
                        reinterpret_cast<PtrFn_140fd2ff0>(caster->vtable[0x78 / 8])(caster));
                    if (casterObject)
                    {
                        NiPoint3_140fd2ff0* point = &casterObject->positionA0;
                        float dx = point->x - this->positionX;
                        float dy = point->y - this->positionY;
                        float dz = point->z - this->positionZ;
                        float distanceSquared = dy * dy + dx * dx + dz * dz;
                        if (distanceSquared > zero)
                        {
                            FUN_14040c060(this, *point);
                            FUN_140fd53b0(this, true, 0, model);
                        }
                    }
                }
            }
        }

        ModelAttachArgs_140fd2ff0 args;
        args.value = DAT_1458d08b4;
        args.unk08 = 0;
        args.unk10 = 0x201;
        args.unk18 = 0;
        FUN_141ba3c40(model, args);
    }

    if (!special)
        FUN_140fd60b0(this);

    TESForm_140fd2ff0* form = this->form;
    if (!Bit2_140fd2ff0(form->flagsC0) || form->floatE0 <= zero )
        this->unk230 = form->unkE4;

    if (!special)
    {
        FUN_140fcf230(this);
        if (this->unk1a8 == DAT_145aa4390 && ((static_cast<uint8_t>(this->flags260 >> 0x15) & 1) != 0))
            FUN_140fd2b20(this);
        reinterpret_cast<VoidFn_140fd2ff0>(this->vtable[0x738 / 8])(this);
        if (this->flags260 & 1)
            reinterpret_cast<VoidFn_140fd2ff0>(this->vtable[0x6d8 / 8])(this);
    }

    void* child = this->form->unkF0;
    if (child)
    {
        if (reinterpret_cast<BoolFn_140fd2ff0>(this->vtable[0x630 / 8])(this)
         || reinterpret_cast<BoolFn_140fd2ff0>(this->vtable[0x638 / 8])(this))
        {
            if ((static_cast<uint8_t>(this->flags260 >> 0x16) & 1) == 0
             || !reinterpret_cast<BoolFn_140fd2ff0>(this->vtable[0x6a8 / 8])(this))
            {
                float value = zero;
                if (model)
                {
                    void* context = FUN_141ac9a70();
                    value = FUN_141accf10(context, &model->positionA0);
                }
                FUN_140fd99c0(&this->unk1b0, child, value);
                FUN_141ac8720(&this->unk1b0, model);
                FUN_141ac8040(&this->unk1b0);
            }
        }
    }

    FUN_140fd0d40(this);
    return FUN_1410a7e90(DAT_1458d3478, this);
}
}   // namespace f4m_140fd2ff0
