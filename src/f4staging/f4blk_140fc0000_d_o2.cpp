// src/f4staging/f4blk_140fc0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"

// @f4 0x140fcd330
namespace f4m_140fcd330 {
struct Vtable_140fcd330 {
    void* pad0[219];
    void (*unk6d8)(void* self);
};

struct Object_140fcd330 {
    Vtable_140fcd330* vtable;
    uint8_t pad1[0x258];
    uint8_t flag;
};

void FUN_140fcd330(Object_140fcd330* self) {
    if (self->flag & 1)
        self->vtable->unk6d8(self);
}
}   // namespace f4m_140fcd330

// @f4 0x140fcd4a0
namespace f4m_140fcd4a0 {
class NiCamera;

// Gamebryo's update parameters.  src: PC_PDB_2019 (class key); field names from the modding community
class NiUpdateData {
public:
    NiUpdateData(float afTime, unsigned int auiFlags) : fTime(afTime), pCamera(0), uiFlags(auiFlags), uiRenderObjects(0), uiFadeNodeDepth(0) {}

    float fTime;                          // 0x00
    NiCamera* pCamera;                    // 0x08
    unsigned int uiFlags;                 // 0x10
    unsigned int uiRenderObjects;         // 0x14
    unsigned int uiFadeNodeDepth;         // 0x18
};

// src: PC_PDB_2019 (class key); only what this function needs
class NiAVObject {
public:
    void Update(NiUpdateData& arData);                                                    // 0x141ba3be0
    void UpdateSelected(NiUpdateData& arData);                                            // 0x141ba3c40
};

NiCamera* FUN_140d3c6b0();                                                                // Main::MenuRootCamera

namespace CELLJobs {
    // src: PC_PDB_2019 (class key); only what this function needs
    struct AnimatedRefJobData {
        char acUnknown[0x10];
        unsigned int uiUpdateFlags;       // 0x10
        bool bSelectedOnly;               // 0x14 (reasoned)
    };
}

extern float DAT_1458d08b4;       // the current update time

// src: RTTI; the slots after TESForm's are placeholders up to Get3D (slot 140, +0x460)
class Projectile : public TESForm {
public:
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
    virtual void unresolved_vfunc_139();
    virtual NiAVObject* Get3D() const;
    virtual void Update3D(CELLJobs::AnimatedRefJobData& arData);
};

// src: PC_PDB_2019 0x140fcd4a0
void Projectile::Update3D(CELLJobs::AnimatedRefJobData& arData)
{
    NiAVObject* p3D = Get3D();
    if (p3D) {
        if (arData.bSelectedOnly) {
            NiUpdateData updatedata(DAT_1458d08b4, 0x203);
            p3D->UpdateSelected(updatedata);
            arData.uiUpdateFlags = updatedata.uiFlags & 0x30000;
        } else {
            NiUpdateData updatedata(DAT_1458d08b4, 0x201);
            updatedata.pCamera = FUN_140d3c6b0();
            p3D->Update(updatedata);
        }
    }
}
}   // namespace f4m_140fcd4a0

// @f4 0x140fcd540
namespace f4m_140fcd540 {
struct Obj { uint8_t unknown0[0x230]; uint32_t f230; uint8_t unknown234[0x2c]; uint64_t f260; };
// Clears the flag bits and resets the limit field.
void FUN_140fcd540(Obj* self)
{
    self->f260 &= 0xfffffffffdfffdffULL;
    self->f230 = 0x7f7fffff;
}
}   // namespace f4m_140fcd540

// @f4 0x140fcd560
namespace f4m_140fcd560 {
class ArrowProjectile;

bool FUN_140fcd560(const ArrowProjectile*)
{
    return false;
}
}   // namespace f4m_140fcd560

// @f4 0x140fcd570
namespace f4m_140fcd570 {
void FUN_1403ec620();

void FUN_140fcd570(void)
{
    FUN_1403ec620();
    return;
}
}   // namespace f4m_140fcd570

// @f4 0x140fcdf10
namespace f4m_140fcdf10 {
struct Object;
struct Type1_f0;

struct Object
{
	char pad00[0xf0];
	Type1_f0* pf0;
	char padf8[0xd0];
	unsigned __int64 u1c8;
	char pad1d0[0x8];
	unsigned __int64 u1d8;
};

struct Type1_f0
{
	char pad00[0x20];
	unsigned short u20;
};

unsigned __int64 FUN_1403ef8a0(Object*);
unsigned __int64 FUN_140078040(unsigned __int64);

void FUN_140fcdf10(Object* apThis)
{
	Type1_f0* v0 = apThis->pf0;
	if (v0)
	{
	v0->u20 = v0->u20 & 0xfffe;
	}
	unsigned __int64 r0 = FUN_1403ef8a0(apThis);
	unsigned __int64 v1 = apThis->u1c8;
	if (v1)
	{
	unsigned __int64 r1 = FUN_140078040(v1);
	unsigned __int64 v2 = r1;
	apThis->u1d8 = v2;
	return;
	}
	unsigned __int64 v3 = r0;
	apThis->u1d8 = 0;
}
}   // namespace f4m_140fcdf10

// @f4 0x140fcdf70
namespace f4m_140fcdf70 {
struct Entry_140fcdf70 { char pad[0x60]; };
struct Manager_140fcdf70;

class Projectile;
void FUN_1403ef9b0(Projectile* self, void* arg);
void FUN_140fc8800(Entry_140fcdf70* entry, void* arg);
bool FUN_140fddd10(Manager_140fcdf70* mgr, Projectile* p);
void FUN_140fc91f0(Manager_140fcdf70* mgr, Projectile* p);
extern Manager_140fcdf70* DAT_1458d32f0;

class Projectile
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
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
    virtual void FUN_140fcdf70(void* arg);
    virtual void v021();
    virtual void v022();
    virtual void v023();
    virtual void v024();
    virtual void v025();
    virtual void v026();
    virtual void v027();
    virtual void v028();
    virtual void v029();
    virtual void v030();
    virtual void v031();
    virtual void v032();
    virtual void v033();
    virtual void v034();
    virtual void v035();
    virtual void v036();
    virtual void v037();
    virtual void v038();
    virtual void v039();
    virtual void v040();
    virtual void v041();
    virtual void v042();
    virtual void v043();
    virtual void v044();
    virtual void v045();
    virtual void v046();
    virtual void v047();
    virtual void v048();
    virtual void v049();
    virtual void v050();
    virtual void v051();
    virtual void v052();
    virtual void v053();
    virtual void v054();
    virtual void v055();
    virtual void v056();
    virtual void v057();
    virtual void v058();
    virtual void v059();
    virtual void v060();
    virtual void v061();
    virtual void v062();
    virtual void v063();
    virtual void v064();
    virtual void v065();
    virtual void v066();
    virtual void v067();
    virtual void v068();
    virtual void v069();
    virtual void v070();
    virtual void v071();
    virtual void v072();
    virtual void v073();
    virtual void v074();
    virtual void v075();
    virtual void v076();
    virtual void v077();
    virtual void v078();
    virtual void v079();
    virtual void v080();
    virtual void v081();
    virtual void v082();
    virtual void v083();
    virtual void v084();
    virtual void v085();
    virtual void v086();
    virtual void v087();
    virtual void v088();
    virtual void v089();
    virtual void v090();
    virtual void v091();
    virtual void v092();
    virtual void v093();
    virtual void v094();
    virtual void v095();
    virtual void v096();
    virtual void v097();
    virtual void v098();
    virtual void v099();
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
    virtual void* Slot140();

    char pad08[0x110 - 0x08];
    Entry_140fcdf70* entries;   // 0x110
    char pad118[8];
    uint32_t count;             // 0x120
    char pad124[0x260 - 0x124];
    uint64_t flags;             // 0x260
    Entry_140fcdf70* begin() const { return count == 0 ? 0 : entries; }
    Entry_140fcdf70* end() const { return count == 0 ? 0 : entries + count; }
    bool IsBit16() const { return (flags >> 16) & 1; }
};

void Projectile::FUN_140fcdf70(void* arg)
{
    FUN_1403ef9b0(this, arg);
    Entry_140fcdf70* it = begin();
    Entry_140fcdf70* last = end();
    for (; it != last; ++it)
        FUN_140fc8800(it, arg);
    if (!Slot140())
        flags &= ~0x100ull;
    if (!IsBit16()) {
        Manager_140fcdf70* mgr = DAT_1458d32f0;
        if (!FUN_140fddd10(mgr, this))
            FUN_140fc91f0(mgr, this);
    }
}
}   // namespace f4m_140fcdf70
