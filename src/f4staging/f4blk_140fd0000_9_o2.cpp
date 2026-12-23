// src/f4staging/f4blk_140fd0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSSimpleList.h"
#include "Setting.h"

// @f4 0x140fd98f0
namespace f4m_140fd98f0 {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};
struct EventSource
{
	volatile BSSpinLock kLock;
	Array kSinks;
	Array kPendingRegister;
	Array kPendingUnregister;
	uint8_t ucNotifying;
};
extern unsigned int DAT_145ad6fc8;
extern EventSource DAT_145ad6f70;
void FUN_142be8f90();
int FUN_142936bcc(void (*apFunc)());
void FUN_141b10fd0(BSTArrayHeapAllocator* apThis);
void FUN_141b10d00(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	FUN_141b10fd0(&apArray->kAlloc);
	FUN_141b10d00(&apArray->kBase);
}

EventSource* FUN_140fd98f0()
{
	if (!(DAT_145ad6fc8 & 1))
	{
		DAT_145ad6fc8 |= 1;
		DAT_145ad6f70.kLock.owningThread = 0;
		DAT_145ad6f70.kLock.lockCount = 0;
		(void)DAT_145ad6f70.kLock;
		InitArray(&DAT_145ad6f70.kSinks);
		InitArray(&DAT_145ad6f70.kPendingRegister);
		InitArray(&DAT_145ad6f70.kPendingUnregister);
		DAT_145ad6f70.ucNotifying = 0;
		FUN_142936bcc(FUN_142be8f90);
	}
	return &DAT_145ad6f70;
}
}   // namespace f4m_140fd98f0

// @f4 0x140fd9990
namespace f4m_140fd9990 {
uint64_t FUN_140fd98f0();
void FUN_140fde0d0(uint64_t object, uint64_t* values);

void FUN_140fd9990(uint64_t first, uint64_t second, uint64_t third)
{
    uint64_t values[3] = { first, second, third };
    uint64_t object = FUN_140fd98f0();
    FUN_140fde0d0(object, values);
}
}   // namespace f4m_140fd9990

// @f4 0x140fd99c0
namespace f4m_140fd99c0 {
struct AudioSource;
struct AudioListener {
    uint64_t unk00;
};
struct AudioEmitterBase {
    uint8_t unk00[0x20];
};
struct AudioEmitter : public AudioEmitterBase, public AudioListener {
};

struct AudioManager;
AudioManager* FUN_141ac9a70();
void FUN_141aca5d0(AudioManager* manager, AudioSource* source, AudioListener* listener, float volume, uint32_t flags, void* callback);
bool FUN_141ac81f0(AudioSource* source);

// Plays the source for the emitter unless it is muted.
void FUN_140fd99c0(AudioSource* source, AudioEmitter* emitter, float volume) {
    if (FUN_141ac81f0(source)) {
        return;
    }
    AudioListener* listener = emitter;
    FUN_141aca5d0(FUN_141ac9a70(), source, listener, volume, 0x10, 0);
}
}   // namespace f4m_140fd99c0

// @f4 0x140fd9a30
namespace f4m_140fd9a30 {
extern "C" void* FUN_1403acae0();
extern "C" void FUN_14000ab60(void* self, void** out);
extern "C" void FUN_140fcc3b0(void* a, void* b);

struct RefCounted_140fd9a30 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void FUN_140fd9a30()
{
    void* rax = FUN_1403acae0();
    void* rdi = rax;
    void* result = nullptr;
    FUN_14000ab60(reinterpret_cast<uint8_t*>(rax) + 8, &result);
    void* rbx = result;
    if (rbx != nullptr) {
        FUN_140fcc3b0(rbx, rdi);
        RefCounted_140fd9a30* rc = reinterpret_cast<RefCounted_140fd9a30*>(reinterpret_cast<uint8_t*>(rbx) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
}
}   // namespace f4m_140fd9a30

// @f4 0x140fd9aa0
namespace f4m_140fd9aa0 {
struct Ref_140fd9aa0 {
    int refCount;
    virtual void v0();
    virtual void Destroy();
};

struct RefHolder_140fd9aa0 {
    Ref_140fd9aa0* ref;
    void* unknown[3];       // remaining fields of the 0x20-byte result record
};
struct Param_140fd9aa0 {
    uint32_t pad0;
    float scale;
    void* first;
    void* second;
};

class Owner_140fd9aa0 {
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
    virtual void* GetContext();
    void FUN_140fd9aa0(Param_140fd9aa0* p);
};

void* FUN_140411410(Owner_140fd9aa0* owner, void** tmp) throw();
int FUN_1403ac9c0(float f, void* a, void* b, bool flag) throw();
void FUN_1403ac350(RefHolder_140fd9aa0* out, float f, void* a, void* b, bool flag) throw();
void FUN_140fcc3b0(Owner_140fd9aa0* self, RefHolder_140fd9aa0* ref) throw();
void FUN_141b503d0(void* target, void* fn, int arg, void* extra) throw();
void FUN_140fd9a30();
void FUN_1403ac5d0();

void Owner_140fd9aa0::FUN_140fd9aa0(Param_140fd9aa0* p)
{
    if (p->first) {
        void* ctx = GetContext();
        void* tmp;
        void* a = FUN_140411410(this, &tmp);
        int id = FUN_1403ac9c0(p->scale, a, ctx, true);
        FUN_141b503d0(p->first, (void*)FUN_140fd9a30, id, 0);
        FUN_141b503d0(p->second, (void*)FUN_1403ac5d0, id, 0);
    } else {
        void* ctx = GetContext();
        void* tmp;
        void* a = FUN_140411410(this, &tmp);
        RefHolder_140fd9aa0 refHolder;
        FUN_1403ac350(&refHolder, p->scale, a, ctx, false);
        FUN_140fcc3b0(this, &refHolder);
        Ref_140fd9aa0* r = refHolder.ref;
        if (r) {
            if (_InterlockedDecrement((long*)&r->refCount) == 0) r->Destroy();
        }
    }
}
}   // namespace f4m_140fd9aa0

// @f4 0x140fd9ba0
namespace f4m_140fd9ba0 {
class HandleManager;

struct ProjectileCheckLoadedLambda;

class Projectile {
public:
    uint64_t vtablePtr;
    uint64_t headerData;
    uint32_t formFlags;
    uint32_t pad14;
    uint64_t fields18[20];
    void* parentCell;
    uint64_t fieldsC0[12];
    uint32_t someState;
    uint32_t pad124;
    uint64_t fields128[39];
    uint64_t projectileFlags;

protected:
    bool Check3DLoaded();
    friend struct ProjectileCheckLoadedLambda;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {};

template <class Interface>
class BSPointerHandleSmartPointer {
public:
    Projectile* pObject;
};

template <class T, class Allocator>
class BSTArray {
public:
    unsigned int Add(const T& item);
};

class ProjectileBeginUpdateEvent {
public:
    Projectile* pProjectile;
};

template <class T>
class BSTEventSource {
public:
    void Notify(const T& ev);
};

struct ProjectileManager {
    uint64_t header;
    BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> >, BSTArrayHeapAllocator> activeProjectiles;
    uint64_t middleFields[12];
    BSTEventSource<ProjectileBeginUpdateEvent> beginUpdateSource;
};

struct ProjectileCheckLoadedLambda {
    ProjectileManager* pManager;

    uint32_t operator()(const BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> >& arProjectile, bool& arRemove) const;
};

// src: PC_PDB_2019 0x140fd9ba0
uint32_t ProjectileCheckLoadedLambda::operator()(const BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> >& arProjectile, bool& arRemove) const {
    arRemove = true;
    Projectile* proj = arProjectile.pObject;
    if (proj) {
        if (((uint8_t)(proj->formFlags >> 21) & 1) == 0 && proj->Check3DLoaded()) {
            pManager->activeProjectiles.Add(arProjectile);
            ProjectileBeginUpdateEvent ev;
            ev.pProjectile = arProjectile.pObject;
            pManager->beginUpdateSource.Notify(ev);
        } else {
            Projectile* p = arProjectile.pObject;
            if (p->parentCell) {
                uint64_t flags = p->projectileFlags;
                if (((uint8_t)(flags >> 25) & 1) == 0 || (p->someState != 0 && ((uint8_t)(flags >> 22) & 1) == 0)) {
                    arRemove = false;
                }
            }
        }
    }
    return 1;
}
}   // namespace f4m_140fd9ba0

// @f4 0x140fd9c70
namespace f4m_140fd9c70 {
// A live projectile, as far as the update predicate looks at it.
struct Projectile_140fd9c70
{
    char pad00[0xb8];
    void* pParentCell;              // 0xb8  // src: PDB 1.10.155
    char padc0[0x120 - 0xc0];
    int impactsSize;                // 0x120  // src: PDB 1.10.155 (ImpactsA.iSize)
    char pad124[0x260 - 0x124];
    unsigned long long uiFlags;     // 0x260  // src: PDB 1.10.155
};

struct ProjectileManager_140fd9c70
{
    void* firstField;
};

// src: PDB 1.10.155 `anonymous namespace'::DoUpdate
void FUN_140fd9aa0(Projectile_140fd9c70* projectile, void* params);
// src: PDB 1.10.155 Projectile::Manager::DeleteProjectile
void FUN_140fc98a0(ProjectileManager_140fd9c70* manager, Projectile_140fd9c70* projectile);

// The functor run over the active projectiles; it keeps the manager that owns
// them and the parameters of the animation update.
// src: PC_PDB_2019 0x140fd9c70
struct Lambda_140fd9c70
{
    ProjectileManager_140fd9c70* manager;   // 0x00
    void* params;                           // 0x08

    int operator()(Projectile_140fd9c70** arProjectile, bool* arRemove) const;
};

int Lambda_140fd9c70::operator()(Projectile_140fd9c70** arProjectile, bool* arRemove) const
{
    Projectile_140fd9c70* projectile = *arProjectile;

    if (!projectile)
    {
        *arRemove = true;
        return 1;
    }
    // A projectile in a cell is updated unless it is being torn down; a
    // projectile that already hit something updates only while it has impacts
    // left.
    if (projectile->pParentCell
        && (((unsigned char)(projectile->uiFlags >> 25) & 1) == 0
            || (projectile->impactsSize != 0
                && ((unsigned char)(projectile->uiFlags >> 22) & 1) == 0)))
    {
        FUN_140fd9aa0(projectile, this->params);
        return 1;
    }
    FUN_140fc98a0(this->manager, projectile);
    *arRemove = true;
    return 1;
}
}   // namespace f4m_140fd9c70

// @f4 0x140fd9d10
namespace f4m_140fd9d10 {
// addr: 0x140fd9d10
// src: public symbol name, PC_PDB_2019 0x140fd9d10

extern "C" {
void FUN_140fc98a0(void* manager, void* projectile);
void FUN_140fcb600(void* projectile);
void FUN_140fd9aa0(void* projectile, void* context);
void FUN_140fdd920(void* array, void* element);
void FUN_140fdeae0(void* array, unsigned int index, unsigned int count);
extern unsigned int DAT_143727830;
}

struct ProjectileVTable_140fd9d10 {
    char pad[0x6e8];
    bool (*isAvailable)(void* self);
};

struct RefObjVTable_140fd9d10 {
    char pad[8];
    void (*release)(void* self);
};

struct RefObj_140fd9d10 {
    RefObjVTable_140fd9d10* vtable;           // 0x00
    unsigned int count;             // 0x08
};

union ProjectileFlags_140fd9d10 {
    unsigned long long value;
    struct {
        unsigned long long unused0 : 22;
        unsigned long long bit22 : 1;
        unsigned long long unused23 : 2;
        unsigned long long bit25 : 1;
        unsigned long long unused26 : 38;
    } bits;
};

struct Projectile_140fd9d10 {
    ProjectileVTable_140fd9d10* vtable;       // 0x000
    char pad0[0x18];                // 0x008
    RefObj_140fd9d10 ref;                     // 0x020
    char pad1[0x88];                // 0x028
    void* field_B8;                 // 0x0b8
    char pad2[0x60];                // 0x0c0
    unsigned int field_120;         // 0x120
    char pad3[0x13c];               // 0x124
    ProjectileFlags_140fd9d10 flags;          // 0x260
};

struct Manager_140fd9d10 {
    char pad0[0x20];
    void** arrayData;               // 0x20
    char pad1[0x8];                 // 0x28
    unsigned int arraySize;         // 0x30
};

struct LambdaCtx_140fd9d10 {
    Manager_140fd9d10* manager;               // 0x00
    void* context;                  // 0x08
};

// src: public symbol name, PC_PDB_2019 0x140fd9d10
int FUN_140fd9d10(LambdaCtx_140fd9d10* self, Projectile_140fd9d10** projectileHandle, bool* remove)
{
    Manager_140fd9d10* mgr = self->manager;
    Projectile_140fd9d10* projectile = *projectileHandle;
    if (projectile) {
        if (!projectile->field_B8 ||
            (((unsigned char)(projectile->flags.value >> 25) & 1) && (projectile->field_120 == 0 || ((unsigned char)(projectile->flags.value >> 22) & 1)))) {
            FUN_140fc98a0(mgr, projectile);
            *remove = true;
        } else if (projectile->vtable->isAvailable(projectile)) {
            FUN_140fdd920(&self->manager->arrayData, projectileHandle);
            if (self->manager->arraySize > DAT_143727830) {
                Projectile_140fd9d10* front = (Projectile_140fd9d10*)self->manager->arrayData[0];
                if (front) {
                    _InterlockedIncrement((long*)&front->ref.count);
                    FUN_140fcb600(front);
                    FUN_140fdeae0(&self->manager->arrayData, 0, 1);
                    RefObj_140fd9d10* ref = &front->ref;
                    long previous = _InterlockedExchangeAdd((long*)&ref->count, -1);
                    if (((previous - 1) & 0x3ff) == 0) {
                        ref->vtable->release(ref);
                    }
                }
            }
            *remove = true;
        } else {
            FUN_140fd9aa0(*projectileHandle, self->context);
        }
    } else {
        *remove = true;
    }
    return 1;
}
}   // namespace f4m_140fd9d10

// @f4 0x140fd9e20
namespace f4m_140fd9e20 {
class NegatedResultSource;
bool FUN_140fc8c20(NegatedResultSource* source);   // the check

// src: the function's name is not known. Stores the inverse of FUN_140fc8c20(second argument) through the third and
// returns 1.
uint32_t FUN_140fd9e20(void* owner, NegatedResultSource* source, bool* result)
{
    *result = !FUN_140fc8c20(source);
    return 1;
}
}   // namespace f4m_140fd9e20

// @f4 0x140fd9e50
namespace f4m_140fd9e50 {
class NegatedResultSource;
bool FUN_140fc8c20(NegatedResultSource* source, bool* result);   // the check

// src: the function's name is not known. Stores the inverse of FUN_140fc8c20 through the second argument and returns 1.
uint32_t FUN_140fd9e50(NegatedResultSource* source, bool* result)
{
    *result = !FUN_140fc8c20(source, result);
    return 1;
}
}   // namespace f4m_140fd9e50

// @f4 0x140fd9f60
namespace f4m_140fd9f60 {
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

struct Block64 {
    uint64_t m_q0;
    uint64_t m_q1;
    uint64_t m_q2;
    uint64_t m_q3;
    uint64_t m_q4;
    uint64_t m_q5;
    uint64_t m_q6;
    uint64_t m_q7;
};

struct ProjectileRemoveLambda;

class Projectile {
public:
    class Manager {
    private:
        friend struct ProjectileRemoveLambda;
        void DeleteProjectile(Projectile& arProjectile);
    };

    Block64 m_blk0;
    Block64 m_blk1;
    uint64_t m_field80;
    uint64_t m_field88;
    uint64_t m_field90;
    uint64_t m_field98;
    uint64_t m_fieldA0;
    uint64_t m_fieldA8;
    uint64_t m_fieldB0;
    void* pParentCell;
    Block64 m_blk2;
    uint64_t m_field100;
    uint64_t m_field108;
    uint64_t m_field110;
    uint64_t m_field118;
    uint32_t uiShooterHandle;
    uint32_t m_field124;
    uint64_t m_field128;
    uint64_t m_field130;
    uint64_t m_field138;
    Block64 m_blk3;
    Block64 m_blk4;
    Block64 m_blk5;
    Block64 m_blk6;
    uint64_t m_field240;
    uint64_t m_field248;
    uint64_t m_field250;
    uint64_t m_field258;
    uint64_t uiFlags;

    bool HasFlag25() const {
        return (static_cast<uint8_t>(uiFlags >> 25) & 1) != 0;
    }

    bool HasFlag22() const {
        return (static_cast<uint8_t>(uiFlags >> 22) & 1) != 0;
    }

    bool ShouldDelete() const {
        return !pParentCell || (HasFlag25() && (!uiShooterHandle || HasFlag22()));
    }
};

template <class T>
struct NiPointer {
    T* m_pObject;

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }
};

struct ProjectileRemoveLambda {
    Projectile::Manager* pManager;

    BSContainer::ForEachResult FUN_140fd9f60(NiPointer<Projectile>& arProjectile, bool& arRemove) const;
};

// src: PC_PDB_2019 0x140fd9f60
BSContainer::ForEachResult ProjectileRemoveLambda::FUN_140fd9f60(NiPointer<Projectile>& arProjectile, bool& arRemove) const {
    arRemove = (arProjectile == 0);
    if (arProjectile) {
        arRemove = arProjectile->ShouldDelete();
        if (arRemove) {
            pManager->DeleteProjectile(*arProjectile);
        }
    } else {
        arRemove = true;
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140fd9f60
