// src/f4staging/f4blk_140210000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140217250
namespace f4m_140217250 {
struct Singleton_140217250
{
    char pad000[0x358];
    void* first;                // 0x358
    char pad360[0x368 - 0x360];
    void* second;               // 0x368
};

Singleton_140217250* FUN_14006b1f0();

extern void* DAT_1458e0a28;
extern void* DAT_1458e0a30;

// Caches two pointers from the singleton in globals.
void FUN_140217250()
{
    DAT_1458e0a28 = FUN_14006b1f0()->first;
    DAT_1458e0a30 = FUN_14006b1f0()->second;
}
}   // namespace f4m_140217250

// @f4 0x140217550
namespace f4m_140217550 {
struct Object;
struct Local18;

struct Object
{
	char pad00[0x100];
	unsigned __int64 u100;
};

struct Local18
{
	void* p0;
};

extern unsigned __int64 DAT_1458e0970;
void FUN_140226110(unsigned __int64, void*, unsigned __int64);

void FUN_140217550(Object* apThis, unsigned char auiArg1)
{
	Local18 kLocal18;
	unsigned __int64 v0 = DAT_1458e0970;
	if (v0)
	{
	unsigned __int64 v1 = apThis->u100;
	kLocal18.p0 = &auiArg1;
	FUN_140226110(v1, &kLocal18, v0);
	}
}
}   // namespace f4m_140217550

// @f4 0x1402175a0
namespace f4m_1402175a0 {
extern "C" void FUN_14000ab60(void* self, void** out);
extern "C" void FUN_14040da90(void* self, bool flag);

struct Cls_1402175a0 {
    uint8_t* unk00;
};

struct RefCounted_1402175a0 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" int FUN_1402175a0(Cls_1402175a0* self, void* arg)
{
    void* result = nullptr;
    FUN_14000ab60(arg, &result);
    void* rbx = result;
    if (rbx != nullptr) {
        uint8_t* rax = self->unk00;
        if (*rax != 0) {
            FUN_14040da90(rbx, true);
        } else {
            void** vtbl = *reinterpret_cast<void***>(rbx);
            reinterpret_cast<void(*)(void*)>(vtbl[0xb0])(rbx);
        }
        RefCounted_1402175a0* rc = reinterpret_cast<RefCounted_1402175a0*>(reinterpret_cast<uint8_t*>(rbx) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
    return 1;
}
}   // namespace f4m_1402175a0

// @f4 0x140217620
namespace f4m_140217620 {
struct Item_140217620
{
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t unk10; 
    uint64_t unk18; 
    uint64_t unk20; 
    uint64_t unk28; 
    uint64_t unk30; 
    uint64_t unk38; 
    uint32_t unk40; 
    uint8_t kind;   
};

struct Table_140217620
{
    uint64_t unk00; 
    uint64_t unk08; 
    uint32_t count; 
};

struct Global_140217620
{
    uint64_t unk00;          
    uint64_t unk08;          
    uint64_t unk10;          
    Table_140217620* table;  
    uint64_t unk20;          
    uint64_t unk28;          
    uint64_t unk30;          
    uint64_t unk38;          
    uint64_t unk40;          
    uint64_t unk48;          
    uint64_t unk50;          
    Item_140217620* handler; 
};

extern "C" Global_140217620* DAT_145aa4288;

int FUN_140227d40(Item_140217620* item, void** target);
Item_140217620** FUN_1401d2d00(Table_140217620* table, uint32_t outer, uint32_t inner);
Item_140217620* FUN_1400f5350(Global_140217620* global);

void FUN_140217620(void* target)
{
    Global_140217620* global = DAT_145aa4288;
    void* slot = target;
    if (global->handler != 0)
    {
        FUN_140227d40(global->handler, &slot);
        return;
    }

    Table_140217620* table = global->table;
    int result = 1;
    uint32_t outer = 0;
    for (; outer < table->count; ++outer)
    {
        if (result != 1)
            break;
        for (uint32_t inner = 0; inner < table->count; ++inner)
        {
            if (result != 1)
                break;
            Item_140217620* item = *FUN_1401d2d00(table, outer, inner);
            if (item != 0 && item->kind == 8)
                result = FUN_140227d40(item, &slot);
        }
    }
    if (result != 1)
        return;

    Item_140217620* item = FUN_1400f5350(global);
    if (item != 0 && item->kind == 8)
        FUN_140227d40(item, &slot);
}
}   // namespace f4m_140217620

// @f4 0x140217bf0
namespace f4m_140217bf0 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern int DAT_1458e0998;
extern void* DAT_1458e0988;
void FUN_1402230e0(void*, void*);
void FUN_141b111f0(void*);

void FUN_140217bf0()
{
    char tmp;
    FUN_1402230e0(&DAT_1458e0988, &tmp);
    Object* value10 = (Object*)DAT_1458e0988;
    if (DAT_1458e0988 != 0)
    {
        Object* value8 = (Object*)DAT_1458e0988;
        if (DAT_1458e0998 != 0)
        {
            int value2 = DAT_1458e0998;
            void* value3 = DAT_1458e0988;
            Object* cur = (Object*)value3;
            unsigned __int64 cur2 = (unsigned int)value2;
            do
            {
                if (cur->m0 != 0)
                {
                    Object2* value6 = cur->m0;
                    long count0 = _InterlockedDecrement((long*)&cur->m0->m8);
                    if (count0 == 0)
                    {
                        value6->vf1();
                    }
                }
                cur = (Object*)((uint8_t*)cur + 0x8);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value8 = cur;
        }
        FUN_141b111f0(&DAT_1458e0988);
        DAT_1458e0998 = 0;
        value10 = value8;
    }
}
}   // namespace f4m_140217bf0

// @f4 0x140217c70
namespace f4m_140217c70 {
extern "C" long _InterlockedDecrement(volatile long* addend);

struct NiAVObject;

// Refcounted object held by an NiPointer slot in a scene graph object.
struct CollisionObject {
    void** vtable;               // 0x00
    long refCount;               // 0x08
    NiAVObject* m_pkSceneObject; // 0x10
};

struct NiAVObject {
    void** vtable; // 0x00
    char pad08[0xF8];
    CollisionObject* m_spCollisionObject; // 0x100
};

struct BhkNPCollisionObject {
    void** vtable; // 0x00
    char pad08[8];
    NiAVObject* m_pkSceneObject; // 0x10
};

void FUN_141d81840(BhkNPCollisionObject* collision);

// src: PDB 1.10.155 -- <lambda_b5da813330e64efcd03d6070dc13b667>::operator()
__int64 FUN_140217c70(void* apLambda, BhkNPCollisionObject** a2)
{
    ((void (*)(BhkNPCollisionObject*))(*a2)->vtable[47])(*a2);

    FUN_141d81840(*a2);

    NiAVObject* sceneObject = (*a2)->m_pkSceneObject;
    if (sceneObject != nullptr)
    {
        CollisionObject* collisionObject = sceneObject->m_spCollisionObject;
        if (collisionObject != nullptr)
        {
            sceneObject->m_spCollisionObject = nullptr;
            if (_InterlockedDecrement(&collisionObject->refCount) == 0)
                ((void (*)(CollisionObject*))collisionObject->vtable[1])(collisionObject);
        }

        CollisionObject* currentCollision = sceneObject->m_spCollisionObject;
        if (currentCollision != nullptr && currentCollision->m_pkSceneObject != sceneObject)
            ((void (*)(CollisionObject*, NiAVObject*))currentCollision->vtable[40])(currentCollision,
                                                                                    sceneObject);

        ((void (*)(BhkNPCollisionObject*, void*))(*a2)->vtable[40])(*a2, nullptr);
    }
    return 1;
}
}   // namespace f4m_140217c70

// @f4 0x140217d30
namespace f4m_140217d30 {
struct Params_FUN_1401ef4e0
{
    float a[3];             // 0x00
    float b[3];             // 0x0c
    float scale;            // 0x18
    uint32_t pad1c;
    void* ref;              // 0x20
    void* extra;            // 0x28
    ~Params_FUN_1401ef4e0() throw();
};

class Actor_140217d30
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
    virtual void v172();
    virtual void v173();
    virtual void v174();
    virtual void v175();
    virtual void v176();
    virtual void v177();
    virtual void v178();
    virtual void v179();
    virtual void v180();
    virtual void v181();
    virtual void v182();
    virtual void v183();
    virtual void v184();
    virtual void v185();
    virtual void v186();
    virtual void v187();
    virtual void v188();
    virtual void v189();
    virtual void v190();
    virtual void v191();
    virtual void v192();
    virtual void v193();
    virtual void v194();
    virtual void v195();
    virtual void v196();
    virtual void v197();
    virtual void v198();
    virtual void v199();
    virtual void v200();
    virtual void v201();
    virtual void v202();
    virtual void v203();
    virtual void v204();
    virtual void v205();
    virtual void v206();
    virtual void v207();
    virtual void v208();
    virtual void v209();
    virtual void v210();
    virtual void v211();
    virtual void v212();
    virtual void v213();
    virtual void v214();
    virtual void v215();
    virtual void v216();
    virtual void v217();
    virtual void v218();
    virtual void v219();
    virtual void v220();
    virtual void v221();
    virtual void v222();
    virtual void v223();
    virtual void v224();
    virtual void v225();
    virtual void v226();
    virtual void v227();
    virtual void v228();
    virtual void v229();
    virtual void v230();
    virtual void Apply(Params_FUN_1401ef4e0* params, float* b, void* unused) throw();
    char pad[0xb8 - 8];
    void* ref;              // 0xb8
    char padc0[8];
    float scale;            // 0xc8
};

void* FUN_14040f290(void* actor) throw();

extern Actor_140217d30* DAT_145aa4388;
extern uint8_t DAT_1458df5eb;
extern uint8_t DAT_1458df5ec;
extern const float DAT_145c08da0;
extern const float DAT_145c08da4;
extern const float DAT_145c08da8;
extern const float DAT_1438487b0;
extern const float DAT_1438487b4;
extern const float DAT_1438487b8;

void FUN_140217d30() throw()
{
    Actor_140217d30* actor = DAT_145aa4388;
    DAT_1458df5eb = 1;
    DAT_1458df5ec = 0;
    Params_FUN_1401ef4e0 p;
    p.a[0] = DAT_145c08da0;
    p.a[1] = DAT_145c08da4;
    p.a[2] = DAT_145c08da8;
    p.b[0] = DAT_1438487b0;
    p.b[1] = DAT_1438487b4;
    p.b[2] = DAT_1438487b8;
    p.scale = actor->scale;
    p.ref = actor->ref;
    p.extra = FUN_14040f290(actor);
    actor->Apply(&p, p.b, 0);
}
}   // namespace f4m_140217d30
