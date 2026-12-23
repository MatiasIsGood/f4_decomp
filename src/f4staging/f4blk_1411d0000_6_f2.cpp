// src/f4staging/f4blk_1411d0000_6_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1411d6300
namespace f4m_1411d6300 {
extern "C" {
int FUN_1411d5d60(void* self);
}

struct _1411d6300_Vec3 {
    float x;
    float y;
    float z;
    _1411d6300_Vec3& operator+=(const _1411d6300_Vec3& o) {
        x += o.x;
        y += o.y;
        z += o.z;
        return *this;
    }
};

struct _1411d6300_Tri {
    uint16_t idx[3];
    uint16_t pad[9];
};

struct _1411d6300_Mesh {
    uint8_t pad00[0x10];
    _1411d6300_Vec3* verts;
    uint8_t pad18[0x10];
    _1411d6300_Tri* tris;
};

struct _1411d6300_Item40 {
    _1411d6300_Mesh* mesh;
    uint16_t triIdx;
    uint16_t pad0a;
    uint32_t pad0c;
    _1411d6300_Vec3 pos;
    float f1c;
    float f20;
    uint16_t u24;
    uint8_t b26;
    uint8_t b27;
};

struct _1411d6300_Item24 {
    _1411d6300_Mesh* mesh;
    uint16_t u08;
    uint16_t pad0a;
    uint32_t pad0c;
    uint32_t u10;
    uint32_t pad14;
};

template <class T>
struct _1411d6300_Array : BSTArrayHeapAllocator, BSTArrayBase {
    T* data_ptr() { return (T*)data; }
    T& operator[](uint32_t i) { return ((T*)data)[i]; }
};

extern "C" {
void FUN_1408769a0(_1411d6300_Array<_1411d6300_Item40>* arr, uint32_t idx, const _1411d6300_Item40* item);
void FUN_140876910(_1411d6300_Array<_1411d6300_Item24>* arr, uint32_t idx, const _1411d6300_Item24* item);
void FUN_140868d40(void* arr1a8, _1411d6300_Item40* item);
}

struct CombatPathingGoalPolicyFindFlankCover_1411d6300 {};
struct CombatPathingSearchPolicyStandard_1411d6300 {};
template <class T0, class T1>
struct CombatNavmeshSearchTunnel_1411d6300 {
    uint8_t pad000[0x178];
    _1411d6300_Array<_1411d6300_Item40> a178;
    _1411d6300_Array<_1411d6300_Item24> a190;
    uint8_t a1a8[0x18];
    uint8_t pad1c0[0x44];
    uint8_t flag;
    int UpdateSearchTunnel_1411d6300();
};

static inline uint32_t _1411d6300_Find(_1411d6300_Array<_1411d6300_Item24>* arr, uint16_t val) {
    uint32_t idx = (uint32_t)-1;
    uint32_t n = arr->size;
    for (uint32_t i = 0; i < n && idx == (uint32_t)-1; ++i) {
        if ((*arr)[i].u08 == val) {
            idx = i;
        }
    }
    return idx;
}

// src: RTTI
template <class T0, class T1>
int CombatNavmeshSearchTunnel_1411d6300<T0, T1>::UpdateSearchTunnel_1411d6300() {
    int ret = FUN_1411d5d60(this);
    if (this->flag) {
        _1411d6300_Array<_1411d6300_Item24>* p190 = &this->a190;
        _1411d6300_Array<_1411d6300_Item40>* p178 = &this->a178;
        void* p1a8 = this->a1a8;
        uint32_t idx = _1411d6300_Find(p190, 0xffff);
        if (idx < (uint32_t)-1) {
            _1411d6300_Item40* arr = p178->data_ptr();
            _1411d6300_Mesh* mesh = arr[idx].mesh;
            const _1411d6300_Tri& tri = mesh->tris[arr[idx].triIdx];
            const _1411d6300_Vec3* verts = mesh->verts;
            _1411d6300_Vec3 s = verts[tri.idx[0]];
            for (int k = 1; k < 3; ++k) {
                s += verts[tri.idx[k]];
            }
            float cx = s.x * 0.333333f;
            float cy = s.y * 0.333333f;
            float cz = s.z * 0.333333f;
            if (idx == 0 && (arr[0].pos.x != cx || arr[0].pos.y != cy || arr[0].pos.z != cz)) {
                {
                    _1411d6300_Item40 tmp;
                    tmp.mesh = arr[0].mesh;
                    tmp.triIdx = arr[0].triIdx;
                    tmp.pos = arr[0].pos;
                    tmp.f20 = arr[0].f20;
                    tmp.u24 = arr[0].u24;
                    tmp.b26 = arr[0].b26;
                    tmp.b27 = arr[0].b27;
                    FUN_1408769a0(p178, 0, &tmp);
                }
                {
                    _1411d6300_Item24 tmp2;
                    tmp2.mesh = (*p178)[0].mesh;
                    tmp2.u08 = 0xffff;
                    tmp2.u10 = 0xffff;
                    FUN_140876910(p190, 0, &tmp2);
                }
                FUN_140868d40(p1a8, p178->data_ptr());
                idx = 1;
            }
            _1411d6300_Item40* elem = &p178->data_ptr()[idx];
            elem->pos.x = cx;
            elem->pos.y = cy;
            elem->pos.z = cz;
            FUN_140868d40(p1a8, elem);
        }
    }
    return ret;
}

template int CombatNavmeshSearchTunnel_1411d6300<CombatPathingGoalPolicyFindFlankCover_1411d6300, CombatPathingSearchPolicyStandard_1411d6300>::UpdateSearchTunnel_1411d6300();
}   // namespace f4m_1411d6300

// @f4 0x1411d6c20
namespace f4m_1411d6c20 {
// src: PC_PDB_2019 0x1411d6c20

extern uint8_t DAT_1465948e0;
extern float DAT_145ada270;
extern float DAT_143720f18;
extern float DAT_145ada1f8;
extern float DAT_145b5b6d0;
extern float DAT_142c49190;

struct Node_1411d6c20;

struct Point_1411d6c20
{
    float x;                     
    float y;                     
};

struct Target_1411d6c20
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void unk70() = 0;
    virtual void unk78() = 0;
    virtual void unk80() = 0;
    virtual void unk88() = 0;
    virtual void unk90() = 0;
    virtual void unk98() = 0;
    virtual void unkA0() = 0;
    virtual void unkA8() = 0;
    virtual void unkB0() = 0;
    virtual void unkB8() = 0;
    virtual void unkC0() = 0;
    virtual void unkC8() = 0;
    virtual bool getPoint(Point_1411d6c20* point) = 0;
};

struct Interface_1411d6c20
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual Target_1411d6c20* find(const uint8_t* key) = 0;
};

struct Wrapper_1411d6c20
{
    Interface_1411d6c20* iface;   
};

struct Counter_1411d6c20
{
    virtual void unk00() {}
    virtual void release() {}
    long refCount;               

    void decrement()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            release();
    }
};

struct Node_1411d6c20
{
    virtual void v000() = 0; virtual void v001() = 0; virtual void v002() = 0; virtual void v003() = 0; virtual void v004() = 0; virtual void v005() = 0; virtual void v006() = 0; virtual void v007() = 0; virtual void v008() = 0; virtual void v009() = 0;
    virtual void v010() = 0; virtual void v011() = 0; virtual void v012() = 0; virtual void v013() = 0; virtual void v014() = 0; virtual void v015() = 0; virtual void v016() = 0; virtual void v017() = 0; virtual void v018() = 0; virtual void v019() = 0;
    virtual void v020() = 0; virtual void v021() = 0; virtual void v022() = 0; virtual void v023() = 0; virtual void v024() = 0; virtual void v025() = 0; virtual void v026() = 0; virtual void v027() = 0; virtual void v028() = 0; virtual void v029() = 0;
    virtual void v030() = 0; virtual void v031() = 0; virtual void v032() = 0; virtual void v033() = 0; virtual void v034() = 0; virtual void v035() = 0; virtual void v036() = 0; virtual void v037() = 0; virtual void v038() = 0; virtual void v039() = 0;
    virtual void v040() = 0; virtual void v041() = 0; virtual void v042() = 0; virtual void v043() = 0; virtual void v044() = 0; virtual void v045() = 0; virtual void v046() = 0; virtual void v047() = 0; virtual void v048() = 0; virtual void v049() = 0;
    virtual void v050() = 0; virtual void v051() = 0; virtual void v052() = 0; virtual void v053() = 0; virtual void v054() = 0; virtual void v055() = 0; virtual void v056() = 0; virtual void v057() = 0; virtual void v058() = 0; virtual void v059() = 0;
    virtual void v060() = 0; virtual void v061() = 0; virtual void v062() = 0; virtual void v063() = 0; virtual void v064() = 0; virtual void v065() = 0; virtual void v066() = 0; virtual void v067() = 0; virtual void v068() = 0; virtual void v069() = 0;
    virtual void v070() = 0; virtual void v071() = 0; virtual void v072() = 0; virtual void v073() = 0; virtual void v074() = 0; virtual void v075() = 0; virtual void v076() = 0; virtual void v077() = 0; virtual void v078() = 0; virtual void v079() = 0;
    virtual void v080() = 0; virtual void v081() = 0; virtual void v082() = 0; virtual void v083() = 0; virtual void v084() = 0; virtual void v085() = 0; virtual void v086() = 0; virtual void v087() = 0; virtual void v088() = 0; virtual void v089() = 0;
    virtual void v090() = 0; virtual void v091() = 0; virtual void v092() = 0; virtual void v093() = 0; virtual void v094() = 0; virtual void v095() = 0; virtual void v096() = 0; virtual void v097() = 0; virtual void v098() = 0; virtual void v099() = 0;
    virtual void v100() = 0; virtual void v101() = 0; virtual void v102() = 0; virtual void v103() = 0; virtual void v104() = 0; virtual void v105() = 0; virtual void v106() = 0; virtual void v107() = 0; virtual void v108() = 0; virtual void v109() = 0;
    virtual void v110() = 0; virtual void v111() = 0; virtual void v112() = 0; virtual void v113() = 0; virtual void v114() = 0; virtual void v115() = 0; virtual void v116() = 0; virtual void v117() = 0; virtual void v118() = 0; virtual void v119() = 0;
    virtual void v120() = 0; virtual void v121() = 0; virtual void v122() = 0; virtual void v123() = 0; virtual void v124() = 0; virtual void v125() = 0; virtual void v126() = 0; virtual void v127() = 0; virtual void v128() = 0; virtual void v129() = 0;
    virtual void v130() = 0; virtual void v131() = 0; virtual void v132() = 0; virtual void v133() = 0; virtual void v134() = 0; virtual void v135() = 0; virtual void v136() = 0; virtual void v137() = 0; virtual void v138() = 0; virtual void v139() = 0;
    virtual void v140() = 0; virtual void v141() = 0; virtual void v142() = 0; virtual void v143() = 0; virtual void v144() = 0; virtual void v145() = 0; virtual void v146() = 0; virtual void v147() = 0; virtual void v148() = 0; virtual void v149() = 0;
    virtual void v150() = 0; virtual void v151() = 0; virtual void v152() = 0; virtual void v153() = 0; virtual void v154() = 0; virtual void v155() = 0; virtual void v156() = 0; virtual void v157() = 0; virtual void v158() = 0; virtual void v159() = 0;
    virtual void v160() = 0; virtual void v161() = 0; virtual void v162() = 0; virtual void v163() = 0; virtual void v164() = 0; virtual void v165() = 0; virtual void v166() = 0; virtual void v167() = 0; virtual void v168() = 0; virtual void v169() = 0;
    virtual void v170() = 0; virtual void v171() = 0; virtual void v172() = 0; virtual void v173() = 0; virtual void v174() = 0; virtual void v175() = 0; virtual void v176() = 0; virtual void v177() = 0; virtual void v178() = 0; virtual void v179() = 0;
    virtual void v180() = 0; virtual void v181() = 0; virtual void v182() = 0; virtual void v183() = 0; virtual void v184() = 0; virtual void v185() = 0; virtual void v186() = 0; virtual void v187() = 0; virtual void v188() = 0; virtual void v189() = 0;
    virtual void v190() = 0; virtual void v191() = 0; virtual void v192() = 0; virtual void v193() = 0; virtual void v194() = 0; virtual void v195() = 0; virtual void v196() = 0; virtual void v197() = 0; virtual void v198() = 0;
    virtual float getCurrent() = 0;

    uint8_t unk08[0x18];         
    Counter_1411d6c20 counter;   
    uint8_t unk30[0x98];         
    float fieldC8;               
};

struct Controller_1411d6c20
{
    uint8_t unk00[0x18];         
    uint32_t flag;               
};

struct Source_1411d6c20
{
    uint8_t unk00[0x10];         
    uint32_t handle;             
};

struct ResolveResult_1411d6c20
{
    Node_1411d6c20* node;        
};

void FUN_140023740(uint32_t* handle, ResolveResult_1411d6c20* result);
Wrapper_1411d6c20* FUN_140dadbf0(Node_1411d6c20* node);
float FUN_141b8f780(Point_1411d6c20* point);
float FUN_1406c7d90(float current, float delta);
void FUN_14040bf90(Node_1411d6c20* node, float value, float other);


struct Temp_1411d6c20
{
    Point_1411d6c20 point;
    unsigned char gap[4];
    Node_1411d6c20* node;
    unsigned char tail[8];
};

void FUN_140023740(uint32_t* handle, Node_1411d6c20** result);
Wrapper_1411d6c20* FUN_140dadbf0(Node_1411d6c20* node);
float FUN_141b8f780(Point_1411d6c20* point);
float FUN_1406c7d90(float current, float delta);
void FUN_14040bf90(Node_1411d6c20* node, float value);

void FUN_1411d6c20(Controller_1411d6c20* controller, Source_1411d6c20* source)
{
    uint32_t handle = source->handle;
    Temp_1411d6c20 temp;
    temp.node = 0;
    FUN_140023740(&handle, &temp.node);
    Node_1411d6c20* node = temp.node;
    if (!node)
        return;
    Wrapper_1411d6c20* wrapper = FUN_140dadbf0(node);
    Target_1411d6c20* target = wrapper->iface->find(&DAT_1465948e0);
    if (!target)
        goto release;
    if (!target->getPoint(&temp.point))
        goto release;
    if (temp.point.x == 0.0f && temp.point.y == 0.0f)
        goto release;
    {
        __m128 signv = _mm_load_ss(&DAT_142c49190);
        __m128 offv = _mm_load_ss(&DAT_145ada270);
        if (controller->flag)
            offv = _mm_xor_ps(offv, signv);
        float adjusted = FUN_141b8f780(&temp.point) + _mm_cvtss_f32(offv);
        float current = node->getCurrent();
        float value = FUN_1406c7d90(current, adjusted);

        __m128 a = _mm_load_ss(&DAT_143720f18);
        __m128 b = _mm_load_ss(&DAT_145ada1f8);
        a = _mm_mul_ss(a, b);
        __m128 c = _mm_load_ss(&DAT_145b5b6d0);
        a = _mm_mul_ss(a, c);
        float limf = _mm_cvtss_f32(a);
        float neglimf = _mm_cvtss_f32(_mm_xor_ps(a, signv));

        if (value > limf)
            value = limf;
        else if (value < neglimf)
            value = neglimf;
        value += node->fieldC8;
        FUN_14040bf90(node, value);
    }
release:
    node->counter.decrement();
}
}   // namespace f4m_1411d6c20
