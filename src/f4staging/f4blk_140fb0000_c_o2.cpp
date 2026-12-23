// src/f4staging/f4blk_140fb0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include "BSTArray.h"
#include "NiPoint3.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"

// @f4 0x140fbc000
namespace f4m_140fbc000 {
extern "C" void* DAT_146721b70;
extern "C" void FUN_14280fd90(void* a, void* b);

struct Cls_140fbc000 {
    uint8_t unk00[0x138];
    void* ptr138;
};

struct Vtable_140fbc000 {
    void* slot0;
    void (*dtor)(void*);
};

struct RefCounted_140fbc000 {
    Vtable_140fbc000* vtable;
    volatile long refCount;
};

extern "C" void FUN_140fbc000(Cls_140fbc000* self)
{
    void* p = self->ptr138;
    if (p != nullptr) {
        FUN_14280fd90(DAT_146721b70, p);
        RefCounted_140fbc000* q = static_cast<RefCounted_140fbc000*>(self->ptr138);
        if (q != nullptr) {
            self->ptr138 = nullptr;
            if (_InterlockedDecrement(&q->refCount) == 0) {
                q->vtable->dtor(q);
            }
        }
    }
}
}   // namespace f4m_140fbc000

// @f4 0x140fbc060
namespace f4m_140fbc060 {
extern uint64_t DAT_1458cf080;

bool FUN_14011b060(void* registry, int index);

bool FUN_140fbc060(void* object)
{
    return !FUN_14011b060((void*)DAT_1458cf080, *(int*)((uint8_t*)object + 0x14));
}
}   // namespace f4m_140fbc060

// @f4 0x140fbc090
namespace f4m_140fbc090 {
extern uint64_t DAT_1458cf080;

bool FUN_14011b060(void* registry, int index);

bool FUN_140fbc090(void* object)
{
    return !FUN_14011b060((void*)DAT_1458cf080, *(int*)((uint8_t*)object + 0x14));
}
}   // namespace f4m_140fbc090

// @f4 0x140fbc120
namespace f4m_140fbc120 {

struct Object;
struct Object2;
struct Object3;
struct Object5;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0xb0];
    Object* mb8; // +0xb8
    uint8_t padc0[0x10];
    float md0; // +0xd0
    float md4; // +0xd4
    float md8; // +0xd8
    uint8_t paddc[0x54];
    Object2* m130; // +0x130
    uint8_t pad138[0x10];
    unsigned int m148; // +0x148
};

struct Object2
{
    uint8_t pad0[0x14];
    unsigned int m14; // +0x14
};

struct Object3
{
    uint8_t pad0[0x60];
    float m60; // +0x60
    float m64; // +0x64
    float m68; // +0x68
};

struct Object5
{
    uint8_t pad0[0x360];
    unsigned int m360; // +0x360
};

struct Point
{
    float x; // +0x0
    float y; // +0x4
    float z; // +0x8
};

struct UpdateData
{
    float m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
    void* m10; // +0x10
    int m18; // +0x18
};

struct PickData
{
    uint8_t pad0[0xc0];
    hkReferencedObject* mc0; // +0xc0
    uint64_t mc8; // +0xc8
    uint8_t pad[0x10];
};

extern Object5* DAT_145a73360;
extern __m128 DAT_142d56720;
extern __m128 DAT_142d56730;
extern __m128 DAT_142d56750;
extern float DAT_14372bec8;
extern float DAT_1437b2d64;
extern void* DAT_145aa4288;
extern void* DAT_145ac64f0;

void* FUN_1400faac0(void*, Object*, Object*, int, bool, void*);
void* FUN_1400fbe70(void*, void*);
void* FUN_140105f20(void*, int, void*, void*);
Object2* FUN_1402eea60(void*);
void* FUN_14040c060(void*, void*);
void* FUN_140d5cb70(void*, Object*);
void FUN_140fbc440(Object*);
void* FUN_141ba3be0(void*, void*);
bool FUN_141d72fd0(void*);

static inline float Reduce(__m128 v, __m128 mask)
{
    __m128 a = _mm_and_ps(v, mask);
    a = _mm_or_ps(_mm_shuffle_ps(a, a, 0x4e), a);
    a = _mm_or_ps(_mm_shuffle_ps(a, a, 0xb1), a);
    return _mm_cvtss_f32(a);
}

static inline void ReleaseRef(hkReferencedObject* obj)
{
    if (obj->getMemorySizeAndFlags() != 0)
    {
        hkUint32* addr = (hkUint32*)((uint8_t*)obj + 8);
        hkUint32 oldVal, newVal;
        do
        {
            oldVal = *addr;
            newVal = (oldVal & 0xFFFF0000) | (((oldVal & 0xFFFF) - 1) & 0xFFFF);
        } while (!hkAtomic::compareAndSwap<hkUint32>(addr, oldVal, newVal));
        if ((newVal & 0xFFFF) == 0)
        {
            void** vt = *(void***)obj;
            ((void (*)(hkReferencedObject*))vt[3])(obj);
        }
    }
}

typedef Object3* (*Get3DFn)(Object*);

void FUN_140fbc120(Object* apThis)
{
    apThis->m148 |= 4;
    Object* cell = apThis->mb8;
    Object3* p3D = ((Get3DFn)(*(void***)apThis)[0x8c])(apThis);
    if (cell == 0 || p3D == 0)
    {
        return;
    }
    Object2* pData = FUN_1402eea60(apThis->m130);
    if (((uint8_t)(pData->m14 >> 4) & 1) != 0)
    {
        Point location;
        location.x = apThis->md0;
        location.y = apThis->md4;
        location.z = apThis->md8;
        Point from;
        from.x = location.x;
        from.y = location.y;
        from.z = location.z + 32.0f;
        Point to;
        to.x = location.x;
        to.y = location.y;
        to.z = location.z - DAT_14372bec8;
        PickData pd;
        FUN_140105f20(&pd, 0x60000, &from, &to);
        pd.mc8 = 0x22802;
        FUN_1400fbe70(DAT_145aa4288, &pd);
        if (FUN_141d72fd0(&pd))
        {
            __m128 hit = *(const __m128*)((const uint8_t*)&pd + 0x60);
            location.x = Reduce(hit, DAT_142d56720) * DAT_1437b2d64;
            location.y = Reduce(hit, DAT_142d56730) * DAT_1437b2d64;
            location.z = Reduce(hit, DAT_142d56750) * DAT_1437b2d64;
            FUN_14040c060(apThis, &location);
            p3D->m60 = location.x;
            p3D->m64 = location.y;
            (&p3D->m68)[0] = location.z;
            UpdateData update;
            update.m0 = 0.0f;
            update.m8 = 0;
            update.m10 = 0;
            update.m18 = 0;
            FUN_141ba3be0(p3D, &update);
        }
        if (pd.mc0 != 0)
        {
            ReleaseRef(pd.mc0);
        }
    }
    FUN_1400faac0(DAT_145aa4288, apThis, cell, 0, false, 0);
    FUN_140d5cb70(DAT_145ac64f0, apThis);
    if (((uint8_t)(DAT_145a73360->m360 >> 1) & 1) == 0)
    {
        FUN_140fbc440(apThis);
    }
}
}   // namespace f4m_140fbc120

// @f4 0x140fbc430
namespace f4m_140fbc430 {
class Hazard;

bool FUN_140fbc430(const Hazard*)
{
    return false;
}
}   // namespace f4m_140fbc430

// @f4 0x140fbc440
namespace f4m_140fbc440 {
struct Object_140fbc440 {
    uint8_t unk00[0x10]; 
};

struct SubObject_140fbc440 {
    uint8_t unk00[0x20]; 
    void* unk20;         
};

struct Result_140fbc440 {
    uint8_t unk00[0xa0]; 
    void* unkA0;         
};

struct Source_140fbc440 {
    uint8_t unk00[0xf0];        
    SubObject_140fbc440* sub;   
};

struct Context_140fbc440 {
    uint8_t unk00[0x130];       
    Source_140fbc440* source;   
    uint8_t unk138[8];          
    Object_140fbc440 buffer;    
};
void FUN_141ac8110(void**);
Result_140fbc440* FUN_140405e50(Context_140fbc440* context);
void* FUN_141ac9a70();
float FUN_141accf10(void* context, void* value);
void FUN_141aca5d0(void* context, Object_140fbc440* buffer, void* field, float value, int count, uint64_t flags);
void FUN_141ac8720(Object_140fbc440* buffer, Result_140fbc440* result);
void FUN_141ac8040(Object_140fbc440* buffer);

void FUN_140fbc440(Context_140fbc440* context)
{
    FUN_141ac8110((void**)&context->buffer);

    Source_140fbc440* source = context->source;
    if (!source)
        return;

    SubObject_140fbc440* sub = source->sub;
    if (!sub)
        return;

    Result_140fbc440* result = FUN_140405e50(context);

    float value;
    if (result) {
        value = FUN_141accf10(FUN_141ac9a70(), &result->unkA0);
    } else {
        value = 0.0f;
    }

    FUN_141aca5d0(FUN_141ac9a70(), &context->buffer, &sub->unk20, value, 0x10, 0);

    if (result)
        FUN_141ac8720(&context->buffer, result);

    FUN_141ac8040(&context->buffer);
}
}   // namespace f4m_140fbc440

// @f4 0x140fbc540
namespace f4m_140fbc540 {
struct ReferenceCount
{
    virtual ~ReferenceCount();
    virtual void DeleteThis();

    volatile long packedCount;

    void Release()
    {
        if ((_InterlockedDecrement(&packedCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct Reference
{
    uint8_t formHeader[0x20];
    ReferenceCount count;
};

struct QueryTemplate;
struct QueryManager;
struct QuerySink;

struct QueryFlags
{
    uint8_t formHeader[0x14];
    uint8_t flags;
};

struct SearchOrigin
{
    uint8_t objectHeader[0x118];
    uint32_t referenceHandle;
    uint8_t referenceState[0xc];
    float scale;
    QueryTemplate* queryTemplate;
};

extern float DAT_14372a8d8;
extern QueryManager* DAT_1458cee98;
extern QuerySink DAT_145aa4390;

bool FUN_140023870(const uint32_t& handle, Reference** reference) throw();
QueryFlags* FUN_1402eea60(QueryTemplate* queryTemplate);

struct ResolvedReference
{
    Reference* pointer;

    ResolvedReference() : pointer(0) {}
    ~ResolvedReference()
    {
        if (pointer)
            pointer->count.Release();
    }
};

struct SearchQuery
{
    Reference* reference;
    SearchOrigin* origin;
    float radius;
    float radiusSquared;

    explicit SearchQuery(SearchOrigin* source) : reference(0), origin(source), radiusSquared(0.0f)
    {
        if (source)
        {
            radius = DAT_14372a8d8 * source->scale;
            radiusSquared = radius * radius;

            uint32_t handle = source->referenceHandle;
            ResolvedReference resolved;
            FUN_140023870(handle, &resolved.pointer);
            reference = resolved.pointer;
        }
    }
};

void FUN_140fbcf20(QueryManager* manager, SearchQuery& query);
void FUN_140fbd510(SearchQuery& query, QuerySink* sink);

void FUN_140fbc540(SearchOrigin* origin)
{
    SearchQuery query(origin);
    if ((FUN_1402eea60(origin->queryTemplate)->flags & 1) == 0)
        FUN_140fbcf20(DAT_1458cee98, query);
    FUN_140fbd510(query, &DAT_145aa4390);
}
}   // namespace f4m_140fbc540

// @f4 0x140fbc610
namespace f4m_140fbc610 {
// addr: 0x140fbc610
// src: public PC_PDB_2019 0x140fbc610

struct HazardArtEntry_140fbc610 {
    char pad00[0xc];
    uint32_t uiFlags;
};

struct Hazard_140fbc610 {
    virtual void vf000(); virtual void vf001(); virtual void vf002(); virtual void vf003();
    virtual void vf004(); virtual void vf005(); virtual void vf006(); virtual void vf007();
    virtual void vf008(); virtual void vf009(); virtual void vf010(); virtual void vf011();
    virtual void vf012(); virtual void vf013(); virtual void vf014(); virtual void vf015();
    virtual void vf016(); virtual void vf017(); virtual void vf018(); virtual void vf019();
    virtual void vf020(); virtual void vf021(); virtual void vf022(); virtual void vf023();
    virtual void vf024(); virtual void vf025(); virtual void vf026(); virtual void vf027();
    virtual void vf028(); virtual void vf029(); virtual void vf030(); virtual void vf031();
    virtual void vf032(); virtual void vf033(); virtual void vf034(); virtual void vf035();
    virtual void vf036(); virtual void vf037(); virtual void vf038(); virtual void vf039();
    virtual void vf040(); virtual void vf041(); virtual void vf042(); virtual void vf043();
    virtual void vf044(); virtual void vf045(); virtual void vf046(); virtual void vf047();
    virtual void vf048(); virtual void vf049(); virtual void vf050(); virtual void vf051();
    virtual void vf052(); virtual void vf053(); virtual void vf054(); virtual void vf055();
    virtual void vf056(); virtual void vf057(); virtual void vf058(); virtual void vf059();
    virtual void vf060(); virtual void vf061(); virtual void vf062(); virtual void vf063();
    virtual void vf064(); virtual void vf065(); virtual void vf066(); virtual void vf067();
    virtual void vf068(); virtual void vf069(); virtual void vf070(); virtual void vf071();
    virtual void vf072(); virtual void vf073(); virtual void vf074(); virtual void vf075();
    virtual void vf076(); virtual void vf077(); virtual void vf078(); virtual void vf079();
    virtual void vf080(); virtual void vf081(); virtual void vf082(); virtual void vf083();
    virtual void vf084(); virtual void vf085(); virtual void vf086(); virtual void vf087();
    virtual void vf088(); virtual void vf089(); virtual void vf090(); virtual void vf091();
    virtual void vf092(); virtual void vf093(); virtual void vf094(); virtual void vf095();
    virtual void vf096(); virtual void vf097(); virtual void vf098(); virtual void vf099();
    virtual void vf100(); virtual void vf101(); virtual void vf102(); virtual void vf103();
    virtual void vf104(); virtual void vf105(); virtual void vf106(); virtual void vf107();
    virtual void vf108(); virtual void vf109(); virtual void vf110(); virtual void vf111();
    virtual void vf112(); virtual void vf113(); virtual void vf114(); virtual void vf115();
    virtual void vf116(); virtual void vf117(); virtual void vf118(); virtual void vf119();
    virtual void vf120(); virtual void vf121(); virtual void vf122(); virtual void vf123();
    virtual void vf124(); virtual void vf125(); virtual void vf126(); virtual void vf127();
    virtual void vf128(); virtual void vf129(); virtual void vf130(); virtual void vf131();
    virtual void vf132(); virtual void vf133();
    virtual void Load3D(bool bBackgroundLoading);
    virtual void vf135(); virtual void vf136(); virtual void vf137(); virtual void vf138();
    virtual void vf139();
    virtual void* Get3D();

    char pad008[0x110 - 0x8];
    HazardArtEntry_140fbc610* spArt;

    bool IsArtLoaded()
    {
        HazardArtEntry_140fbc610* pEntry = spArt;
        if (pEntry) {
            uint32_t state = pEntry->uiFlags & 0x70000000u;
            return state == 0x30000000u || state == 0x40000000u;
        }
        return false;
    }

    bool GetHazardArtReady();
};

bool Hazard_140fbc610::GetHazardArtReady()
{
    if (spArt && !Get3D()) {
        if (!IsArtLoaded()) {
            return false;
        }
        Load3D(false);
    }
    return true;
}

extern "C" bool FUN_140fbc610(Hazard_140fbc610* self) { return self->GetHazardArtReady(); }
}   // namespace f4m_140fbc610

// @f4 0x140fbc680
namespace f4m_140fbc680 {
extern char DAT_1458d5158;
extern float DAT_14372e030;

struct Provider_140fbc680 {
	virtual void Dummy0();
	virtual bool Query(const void* key);
};

struct Sub_141ac8110 {
	void FUN_141ac8110();
};

struct Object_140fbc680 {
	char pad0[0x48];
	Provider_140fbc680 provider;
	char pad1[0x11c - 0x50];
	float f11c;
	float f120;
	char pad2[0x140 - 0x124];
	Sub_141ac8110 sub;
	char pad3[0x148 - 0x141];
	uint32_t flags;

	bool IsFirst() const { return (flags & 1) != 0; }
	bool IsSecond() const { return (flags >> 1) & 1; }
	void FUN_140fbc680();
};

void Object_140fbc680::FUN_140fbc680()
{
	if (!IsFirst() && !IsSecond()) {
		sub.FUN_141ac8110();
		if (provider.Query(&DAT_1458d5158)) {
			flags |= 1;
			float value = DAT_14372e030;
			f11c = 0.0f;
			f120 = value;
		} else {
			flags |= 2;
		}
	}
}
}   // namespace f4m_140fbc680

// @f4 0x140fbc700
namespace f4m_140fbc700 {
// src: PC_PDB_2019 0x140fbc700 (Hazard::CheckInit3D, Game/AI/Combat/Hazard.cpp)

class NiAVObject;
class TESObjectCELL;
class Hazard;

class TES
{
public:
    bool IsCellLoaded(TESObjectCELL* pCell, bool bIgnoreBuffered);
};

class TaskQueueInterface
{
public:
    void QueueInitializeHazard3D(Hazard* pHazard);
};

extern TES* DAT_145aa4288;
extern TaskQueueInterface* DAT_145ac64f0;

namespace BSModelDB
{
    struct Entry
    {
        unsigned char pad[0xc];
        unsigned int uiCtrl;

        bool IsLoaded() const
        {
            unsigned int uiState = uiCtrl & 0x70000000;
            return uiState == 0x30000000 || uiState == 0x40000000;
        }
    };
}

class TESObjectREFR
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual void VirtualSlot87();
    virtual void VirtualSlot88();
    virtual void VirtualSlot89();
    virtual void VirtualSlot90();
    virtual void VirtualSlot91();
    virtual void VirtualSlot92();
    virtual void VirtualSlot93();
    virtual void VirtualSlot94();
    virtual void VirtualSlot95();
    virtual void VirtualSlot96();
    virtual void VirtualSlot97();
    virtual void VirtualSlot98();
    virtual void VirtualSlot99();
    virtual void VirtualSlot100();
    virtual void VirtualSlot101();
    virtual void VirtualSlot102();
    virtual void VirtualSlot103();
    virtual void VirtualSlot104();
    virtual void VirtualSlot105();
    virtual void VirtualSlot106();
    virtual void VirtualSlot107();
    virtual void VirtualSlot108();
    virtual void VirtualSlot109();
    virtual void VirtualSlot110();
    virtual void VirtualSlot111();
    virtual void VirtualSlot112();
    virtual void VirtualSlot113();
    virtual void VirtualSlot114();
    virtual void VirtualSlot115();
    virtual void VirtualSlot116();
    virtual void VirtualSlot117();
    virtual void VirtualSlot118();
    virtual void VirtualSlot119();
    virtual void VirtualSlot120();
    virtual void VirtualSlot121();
    virtual void VirtualSlot122();
    virtual void VirtualSlot123();
    virtual void VirtualSlot124();
    virtual void VirtualSlot125();
    virtual void VirtualSlot126();
    virtual void VirtualSlot127();
    virtual void VirtualSlot128();
    virtual void VirtualSlot129();
    virtual void VirtualSlot130();
    virtual void VirtualSlot131();
    virtual void VirtualSlot132();
    virtual void VirtualSlot133();
    virtual NiAVObject* Load3D(bool bBackgroundLoading);
    virtual void VirtualSlot135();
    virtual void VirtualSlot136();
    virtual void VirtualSlot137();
    virtual void VirtualSlot138();
    virtual void VirtualSlot139();
    virtual NiAVObject* Get3D() const;

    unsigned char unk08[0xb8 - 0x8];
    TESObjectCELL* parentCell;
};

class Hazard : public TESObjectREFR
{
public:
    bool CheckInit3D();
    bool IsFlagSet(unsigned int uiBit) const { return (uiFlags >> uiBit) & 1; }

    unsigned char unkC0[0x110 - 0xc0];
    BSModelDB::Entry* hHazardDBHandle;
    unsigned char unk118[0x148 - 0x118];
    unsigned int uiFlags;
};

bool Hazard::CheckInit3D()
{
    TESObjectCELL* pCell = parentCell;
    if (hHazardDBHandle && !Get3D())
    {
        if (!hHazardDBHandle || !hHazardDBHandle->IsLoaded())
            return false;
        Load3D(false);
    }
    if (!pCell || !DAT_145aa4288->IsCellLoaded(pCell, false))
        return false;

    bool bInited = IsFlagSet(2);
    NiAVObject* p3D = Get3D();
    if (!bInited && p3D && !IsFlagSet(4))
    {
        DAT_145ac64f0->QueueInitializeHazard3D(this);
        uiFlags |= 0x10;
    }
    return bInited;
}
}   // namespace f4m_140fbc700

// @f4 0x140fbc7e0
namespace f4m_140fbc7e0 {
extern "C" {
    float FUN_140f093c0(void* param);
}

extern "C" void* DAT_1458cee98;
extern "C" float DAT_145ad6db0;

float FUN_140fbc7e0()
{
    float res = FUN_140f093c0(DAT_1458cee98);
    res -= DAT_145ad6db0;
    return res;
}
}   // namespace f4m_140fbc7e0

// @f4 0x140fbc810
namespace f4m_140fbc810 {
float FUN_140f093c0(uint64_t, uint64_t, uint64_t, uint64_t);

extern uint64_t DAT_1458cee98;
extern float DAT_145ad6db0;

float FUN_140fbc810(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = DAT_1458cee98;
    const float value2 = FUN_140f093c0(value1, arg2, arg3, arg4);
    DAT_145ad6db0 = value2;
    return value2;
}
}   // namespace f4m_140fbc810

// @f4 0x140fbc840
namespace f4m_140fbc840 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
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

        T* pItem;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& arFunctor)
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = arFunctor(*it);
            if (eResult != BSContainer::Continue)
                break;
        }
        return eResult;
    }
};

class ActorCause;
class BGSHazard;
class TESObjectCELL;

// src: PC_PDB_2019 (Hazard::Manager by name; its layout here is only what this function reads: the handles of the
// placed hazards at 0x08)
class Hazard
{
public:
    class Manager
    {
    public:
        void* unknown_0000;
        BSTArray<BSPointerHandle<Hazard> > Hazards;   // 0x08
    };
};

// Hazard::Manager's instance pointer (pinstanceS).
// Q14: __restrict lets the array's size load move above the store of the visitor's result, as in the game
extern Hazard::Manager* __restrict DAT_145a6bd90;

// src: PC_PDB_2019 (SpawnData, 80 bytes)
struct SpawnData
{
    BGSHazard* pHazard;         // 0x00
    TESObjectCELL* pCell;       // 0x08
    NiPoint3 Location;          // 0x10
    NiPoint3 ImpactNormal;      // 0x1c
    NiPoint3 ForwardVector;     // 0x28
    ActorCause* pActorCause;    // 0x38
    float fDuration;            // 0x40
    float fRadius;              // 0x44
    float fMagnitude;           // 0x48
    bool bMustSpawn;            // 0x4c
    bool bPersistent;           // 0x4d
    bool bIgnoreRadiusCheck;    // 0x4e
};

namespace
{
    // src: PC_PDB_2019 (RadiusCheckVisitor: notes whether a placed hazard of the same kind is within its radius)
    class RadiusCheckVisitor
    {
    public:
        RadiusCheckVisitor(const SpawnData& arSpawnData) : rSpawnData(arSpawnData), bFound(false) {}
        BSContainer::ForEachResult operator()(BSPointerHandle<Hazard> aHazard);

        const SpawnData& rSpawnData;   // 0x00
        bool bFound;                   // 0x08
    };

    // src: PC_PDB_2019 0x140fbc840
    bool PerformRadiusCheck(const SpawnData& arSpawnData)
    {
        if (arSpawnData.pActorCause && !arSpawnData.bIgnoreRadiusCheck)
        {
            RadiusCheckVisitor visitor(arSpawnData);
            DAT_145a6bd90->Hazards.ForEach(visitor);
            return visitor.bFound;
        }
        return false;
    }
}
}   // namespace f4m_140fbc840

// @f4 0x140fbc8f0
namespace f4m_140fbc8f0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140fbc8f0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140fbc8f0

// @f4 0x140fbc970
namespace f4m_140fbc970 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140fbc970(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140fbc970

// @f4 0x140fbc9f0
namespace f4m_140fbc9f0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140fbc9f0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140fbc9f0

// @f4 0x140fbca80
namespace f4m_140fbca80 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140fbca80 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140fbca80 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140fbca80* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry140fbca80* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140fbca80(void* context, Entry140fbca80** item)
{
    EntryManager140fbca80* manager = DAT_1438ccfd0;
    Entry140fbca80* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140fbca80

// @f4 0x140fbcad0
namespace f4m_140fbcad0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140fbcad0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140fbcad0

// @f4 0x140fbcb50
namespace f4m_140fbcb50 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140fbcb50(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140fbcb50

// @f4 0x140fbcb70
namespace f4m_140fbcb70 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_140fbcb70(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140fbcb70

// @f4 0x140fbcbc0
namespace f4m_140fbcbc0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140fbcbc0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140fbcbc0

// @f4 0x140fbcc10
namespace f4m_140fbcc10 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140fbcc10(ManagedObject* const& object)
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
}   // namespace f4m_140fbcc10

// @f4 0x140fbcce0
namespace f4m_140fbcce0 {
class TESForm {
public:
    virtual ~TESForm();
    void* sourceFiles;
    unsigned formFlags, formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};
class Hazard : public TESObjectREFR {};
template<unsigned IndexBits, unsigned AgeBits>
struct BSUntypedPointerHandle {
    unsigned value;
};
template<class T, class Handle>
struct BSPointerHandle : Handle {
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) { value = other.value; }
};
typedef BSPointerHandle<Hazard, BSUntypedPointerHandle<21,5> > HazardHandle;
extern HazardHandle DAT_1438cce04;
extern HazardHandle FUN_140c5ee30(Hazard* apPtr);

template<class T, class A> struct BSTArray : A, BSTArrayBase {};
static inline HazardHandle GetHandle(Hazard* ptr) {
    if (!(ptr->m_uiRefCount & 0x3ff))
        return DAT_1438cce04;
    return FUN_140c5ee30(ptr);
}
template<class T, class U> struct ArrayEqualFunctor {
    bool operator()(T handle, U ptr) const {
        return (ptr && GetHandle(ptr).value == handle.value) ||
               (!ptr && handle.value == DAT_1438cce04.value);
    }
};
template<class T, class F, class A, class U>
unsigned Find(const BSTArray<T,A>&, const U&, unsigned, const F&);
typedef ArrayEqualFunctor<HazardHandle, Hazard*> HazardEqual;
template<>
// src: PC_PDB_2019 0x140fbcce0
unsigned Find<HazardHandle, HazardEqual, BSTArrayHeapAllocator, Hazard*>(
    const BSTArray<HazardHandle,BSTArrayHeapAllocator>& arArray, Hazard* const& arValue,
    unsigned aiStartIndex, const HazardEqual& arFunctor)
{
    unsigned found = -1;
    unsigned size = arArray.size;
    for (unsigned i = aiStartIndex; i < size && found == -1; ++i)
        if (arFunctor(static_cast<const HazardHandle*>(arArray.data)[i], arValue))
            found = i;
    return found;
}
}   // namespace f4m_140fbcce0

// @f4 0x140fbcda0
namespace f4m_140fbcda0 {
// Linear search of a dynamic array for a 32-bit key, returning its index or -1.
// src: reasoned name (shape found on 530 template instantiations)

struct Arr140fbcda0 : BSTArrayHeapAllocator, BSTArrayBase {};

int FUN_140fbcda0(const Arr140fbcda0* self, const uint32_t* key, uint32_t start)
{
    int index = -1;
    for (uint32_t i = start; i < self->size && index == -1; ++i) {
        if (((const uint32_t*)self->data)[i] == *key)
            index = i;
    }
    return index;
}
}   // namespace f4m_140fbcda0

// @f4 0x140fbce00
namespace f4m_140fbce00 {
class Visitor
{
public:
    uint32_t FUN_140fbd460(uint32_t* value);
};

class ValueArray
{
public:
    uint32_t FUN_140fbce00(Visitor* visitor);

    uint32_t* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ValueArray::FUN_140fbce00(Visitor* visitor)
{
    uint32_t result = 1;
    uint32_t* begin = count == 0 ? 0 : data;
    uint32_t* end = count == 0 ? 0 : data + count;
    for (uint32_t* element = begin; element != end; ++element)
    {
        uint32_t value = *element;
        result = visitor->FUN_140fbd460(&value);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140fbce00

// @f4 0x140fbce90
namespace f4m_140fbce90 {
class Visitor
{
public:
    uint32_t FUN_140fbd760(uint32_t* value);
};

class ValueArray
{
public:
    uint32_t FUN_140fbce90(Visitor* visitor);

    uint32_t* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ValueArray::FUN_140fbce90(Visitor* visitor)
{
    uint32_t result = 1;
    uint32_t* begin = count == 0 ? 0 : data;
    uint32_t* end = count == 0 ? 0 : data + count;
    for (uint32_t* element = begin; element != end; ++element)
    {
        uint32_t value = *element;
        result = visitor->FUN_140fbd760(&value);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140fbce90
