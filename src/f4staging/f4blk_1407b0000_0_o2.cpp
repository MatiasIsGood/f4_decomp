// src/f4staging/f4blk_1407b0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x1407b0040
namespace f4m_1407b0040 {
struct Local10;
struct Local8;
struct Object;
struct Type3_78;

struct Local10
{
	unsigned int u0;
	char pad04[0x4];
};

struct Local8
{
	unsigned int u0;
	char pad04[0x4];
};

struct Object
{
	char pad00[0x78];
	Type3_78* p78;
	unsigned char u80;
};

struct Type3_78
{
	unsigned __int64 u0;
	char pad08[0x40];
	short u48;
	short u4a;
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_1407c1fe0(unsigned __int64, void*, void*);

void FUN_1407b0040(Object* apThis)
{
	Local8 kLocal8;
	Local10 kLocal10;
	unsigned int v0 = DAT_146a8c9c0;
	DAT_146a8c9c0 = 0x53;
	apThis->u80 = 1;
	Type3_78* v1 = apThis->p78;
	kLocal8.u0 = apThis->p78->u4a;
	kLocal10.u0 = v1->u48;
	FUN_1407c1fe0(v1->u0, &kLocal10, &kLocal8);
	DAT_146a8c9c0 = v0;
}
}   // namespace f4m_1407b0040

// @f4 0x1407b03a0
namespace f4m_1407b03a0 {
void FUN_1407afe80();

void FUN_1407b03a0(void)
{
    FUN_1407afe80();
    return;
}
}   // namespace f4m_1407b03a0

// @f4 0x1407b03b0
namespace f4m_1407b03b0 {
struct Object;
struct Arg1;

struct Object
{
	float f0;
	float f4;
	float f8;
	float fc;
	float f10;
	unsigned int u14;
	char pad18[0x4];
	unsigned char u1c;
};

struct Arg1
{
	unsigned int u0;
	unsigned short u4;
	unsigned short u6;
	unsigned short u8;
	unsigned short ua;
	unsigned short uc;
	unsigned char ue;
};

unsigned short FUN_141c94510(float);

void FUN_1407b03b0(Object* apThis, Arg1* apArg1)
{
	unsigned short r0 = FUN_141c94510(apThis->f0);
	apArg1->u4 = (unsigned short)r0;
	unsigned __int64 v0 = r0;
	unsigned short r1 = FUN_141c94510(apThis->f4);
	apArg1->u6 = (unsigned short)r1;
	unsigned __int64 v1 = r1;
	unsigned short r2 = FUN_141c94510(apThis->f8);
	apArg1->u8 = (unsigned short)r2;
	unsigned __int64 v2 = r2;
	unsigned short r3 = FUN_141c94510(apThis->f10);
	apArg1->uc = (unsigned short)r3;
	unsigned __int64 v3 = r3;
	float v4 = apThis->fc;
	unsigned short r4 = FUN_141c94510(v4);
	apArg1->ua = (unsigned short)r4;
	apArg1->u0 = apThis->u14;
	unsigned char v5 = apThis->u1c;
	apArg1->ue = (unsigned char)v5;
}
}   // namespace f4m_1407b03b0

// @f4 0x1407b0430
namespace f4m_1407b0430 {
float FUN_141c94520(uint32_t);

uint32_t FUN_1407b0430(uint64_t arg1, uint64_t arg2)
{
    const uint16_t value1 = *reinterpret_cast<const uint16_t*>(arg1 + 0x4);
    const float callResult1 = FUN_141c94520(static_cast<uint32_t>(value1));
    *reinterpret_cast<float*>(arg2) = callResult1;
    const uint16_t value4 = *reinterpret_cast<const uint16_t*>(arg1 + 0x6);
    const float callResult2 = FUN_141c94520(static_cast<uint32_t>(value4));
    *reinterpret_cast<float*>(arg2 + 0x4) = callResult2;
    const uint16_t value7 = *reinterpret_cast<const uint16_t*>(arg1 + 0x8);
    const float callResult3 = FUN_141c94520(static_cast<uint32_t>(value7));
    *reinterpret_cast<float*>(arg2 + 0x8) = callResult3;
    const uint16_t value10 = *reinterpret_cast<const uint16_t*>(arg1 + 0xc);
    const float callResult4 = FUN_141c94520(static_cast<uint32_t>(value10));
    *reinterpret_cast<float*>(arg2 + 0x10) = callResult4;
    const uint16_t value13 = *reinterpret_cast<const uint16_t*>(arg1 + 0xa);
    const float callResult5 = FUN_141c94520(static_cast<uint32_t>(value13));
    *reinterpret_cast<float*>(arg2 + 0xc) = callResult5;
    const uint32_t value16 = *reinterpret_cast<const uint32_t*>(arg1);
    *reinterpret_cast<uint32_t*>(arg2 + 0x14) = value16;
    const uint8_t value18 = *reinterpret_cast<const uint8_t*>(arg1 + 0xe);
    *reinterpret_cast<uint8_t*>(arg2 + 0x1c) = static_cast<uint8_t>(static_cast<uint32_t>(value18));
    return static_cast<uint32_t>(value18);
}
}   // namespace f4m_1407b0430

// @f4 0x1407b0940
namespace f4m_1407b0940 {
extern "C" void FUN_1407b1290(void* self, void* item);

struct Cls_1407b0940 {
    void** data;
    uint8_t unk08[8];
    uint32_t count;
};

struct Cls_1407b0940_item {
    void* unk00;
    uint8_t unk08[0x1c];
    uint8_t unk24;
};

struct Cls_1407b0940_sub {
    uint8_t unk00[0x180];
    uint32_t unk180;
};

extern "C" void FUN_1407b0940(Cls_1407b0940* self)
{
    uint32_t i = 0;
    if (self->count <= i) {
        return;
    }
    do {
        Cls_1407b0940_item* item = static_cast<Cls_1407b0940_item*>(self->data[i]);
        if (item->unk24 == 0) {
            Cls_1407b0940_sub* sub = static_cast<Cls_1407b0940_sub*>(item->unk00);
            if (sub != nullptr && sub->unk180 > 0) {
                void** vtbl = *reinterpret_cast<void***>(sub);
                reinterpret_cast<void(*)(void*, uint32_t)>(vtbl[0x238 / 8])(sub, 0);
                FUN_1407b1290(self, item);
            }
        }
        ++i;
    } while (i < self->count);
}
}   // namespace f4m_1407b0940

// @f4 0x1407b09c0
namespace f4m_1407b09c0 {
// A part of a base object: flags at +0x108 (bit 0).
struct B09C0Part {
    char unk000[0x108];   // 000
    uint8_t flags;        // 108
};

// The type data of a base object: its kind at +0x44.
struct B09C0TypeData {
    char unk00[0x44];     // 00
    uint8_t kind;         // 44
};

// A base object: form flags at +0x10 (bits 5 and 11) and type data at +0xB8; slot 140 (vtable offset 0x460) gives
// its part.
class B09C0Base {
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
    virtual void Unk50();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk080();
    virtual void Unk081();
    virtual void Unk082();
    virtual void Unk083();
    virtual void Unk084();
    virtual void Unk085();
    virtual void Unk086();
    virtual void Unk087();
    virtual void Unk088();
    virtual void Unk089();
    virtual void Unk090();
    virtual void Unk091();
    virtual void Unk092();
    virtual void Unk093();
    virtual void Unk094();
    virtual void Unk095();
    virtual void Unk096();
    virtual void Unk097();
    virtual void Unk098();
    virtual void Unk099();
    virtual void Unk100();
    virtual void Unk101();
    virtual void Unk102();
    virtual void Unk103();
    virtual void Unk104();
    virtual void Unk105();
    virtual void Unk106();
    virtual void Unk107();
    virtual void Unk108();
    virtual void Unk109();
    virtual void Unk110();
    virtual void Unk111();
    virtual void Unk112();
    virtual void Unk113();
    virtual void Unk114();
    virtual void Unk115();
    virtual void Unk116();
    virtual void Unk117();
    virtual void Unk118();
    virtual void Unk119();
    virtual void Unk120();
    virtual void Unk121();
    virtual void Unk122();
    virtual void Unk123();
    virtual void Unk124();
    virtual void Unk125();
    virtual void Unk126();
    virtual void Unk127();
    virtual void Unk128();
    virtual void Unk129();
    virtual void Unk130();
    virtual void Unk131();
    virtual void Unk132();
    virtual void Unk133();
    virtual void Unk134();
    virtual void Unk135();
    virtual void Unk136();
    virtual void Unk137();
    virtual void Unk138();
    virtual void Unk139();
    virtual B09C0Part* GetPart();  // 140

    char unk08[0x08];             // 08
    uint32_t flags;               // 10
    char unk14[0xA4];             // 14
    B09C0TypeData* typeData;      // B8
};

// A form as looked up: slot 51 (vtable offset 0x198) gives its base object.
class B09C0Form {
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
    virtual void Unk50();
    virtual B09C0Base* GetBase();  // 51
};

// A slot of a group (16 bytes): the form id and a cached flag at +0x0E.
struct B09C0Slot {
    uint32_t formID;      // 00
    char unk04[0x0A];     // 04
    uint8_t flag;         // 0E
    char unk0F[0x01];     // 0F
};

// A group of slots: the slots at +0x08, their count at +0x18 and a dirty flag at +0x24.
struct B09C0Group {
    char unk00[0x08];     // 00
    B09C0Slot* slots;     // 08
    char unk10[0x08];     // 10
    uint32_t count;       // 18
    char unk1C[0x08];     // 1C
    uint8_t clean;        // 24
};

// The owner of the groups: the groups, their count and a clean flag at +0x82.
struct B09C0Owner {
    B09C0Group** groups;  // 00
    char unk08[0x08];     // 08
    uint32_t count;       // 10
    char unk14[0x6E];     // 14
    uint8_t clean;        // 82
};

// The data handler: the number of loaded files at +0xFD0.
struct B09C0DataHandler {
    char unk000[0xFD0];   // 000
    uint32_t fileCount;   // FD0
};

extern B09C0DataHandler* DAT_1458cf080;  // the data handler

B09C0Form* FUN_140152c90(uint32_t formID);  // looks a form up

// Whether a bit is set.
inline bool B09C0Bit(uint32_t value, int bit)
{
    return (value >> bit) & 1;
}

// src: reasoned name (refreshes cached slot flags; the real name is not known yet).
// For every slot of every group: finds the slot's base object (trying the form id under each loaded file index), then
// sets the slot's flag when the base is of kind 8 without its part's bit 0, or has form flag 11 or 5. A changed flag
// marks the group dirty; any set flag marks the owner dirty.
void FUN_1407b09c0(B09C0Owner* owner)
{
    for (uint32_t i = 0; i < owner->count; ++i) {
        B09C0Group* group = owner->groups[i];
        for (uint32_t j = 0; j < group->count; ++j) {
            B09C0Slot* slot = &group->slots[j];
            B09C0Base* base = NULL;
            for (uint32_t file = 0; file < DAT_1458cf080->fileCount && !base; ++file) {
                B09C0Form* form = FUN_140152c90((slot->formID & 0xFFFFFF) | (file << 24));
                base = form ? form->GetBase() : NULL;
            }
            const uint8_t old = slot->flag;
            bool flag = false;
            if (base) {
                if (base->GetPart() && !B09C0Bit(base->GetPart()->flags, 0)) {
                    if (base->typeData->kind == 8) {
                        flag = true;
                    }
                }
                if (B09C0Bit(base->flags, 11) || B09C0Bit(base->flags, 5)) {
                    flag = true;
                }
            }
            if (static_cast<uint8_t>(flag) != old) {
                slot->flag = flag;
                group->clean = 0;
            }
            if (flag) {
                owner->clean = 0;
            }
        }
    }
}
}   // namespace f4m_1407b09c0

// @f4 0x1407b0b50
namespace f4m_1407b0b50 {
struct Cls_1407b0b50 {
    void** data;
    uint8_t unk08[8];
    uint32_t count;
};

extern "C" void FUN_1407b0b50(Cls_1407b0b50* self, uint8_t flag)
{
    uint32_t i = 0;
    if (self->count > 0) {
        do {
            void* item = self->data[i];
            void* obj = *reinterpret_cast<void**>(item);
            if (obj != nullptr) {
                void** vtbl = *reinterpret_cast<void***>(obj);
                typedef void (*Fn)(void*, uint8_t);
                Fn fn = reinterpret_cast<Fn>(vtbl[0x2d]);
                fn(obj, flag);
            }
            ++i;
        } while (i < self->count);
    }
}
}   // namespace f4m_1407b0b50

// @f4 0x1407b0fd0
namespace f4m_1407b0fd0 {
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct ScrapHeap {
  void *FUN_141b13f70(size_t bytes, size_t alignment);
  void FUN_141b14580(void *);
};
struct MemoryManager {
  void FUN_141b0f450(unsigned *);
  ScrapHeap *FUN_141b0e470();
};
extern unsigned DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned category) : previous(DAT_146a8c9c0) {
    DAT_146a8c9c0 = category;
  }
  void restore() const { DAT_146a8c9c0 = previous; }
};
struct Point {
  float x, y, z;
  Point &operator=(const Point &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  Point(float x, float y, float z) : x(x), y(y), z(z) {}
};
struct TexCoord {
  float u, v;
  void set(float a, float b) {
    u = a;
    v = b;
  }
};
struct Geometry {
  virtual ~Geometry();
  virtual void DeleteThis();
  long references;
  unsigned release() {
    unsigned remaining = _InterlockedDecrement(&references);
    if (!remaining)
      DeleteThis();
    return remaining;
  }
};
extern Geometry *FUN_141d26960(unsigned triangles, unsigned short *indices,
                               unsigned vertices, Point *positions,
                               TexCoord *uv, void *, void *, void *, void *,
                               void *, void *, void *, void *, void *, void *,
                               bool);
struct GeometryRef {
  Geometry *ptr;
  void operator=(Geometry *mesh) {
    Geometry *old = ptr;
    if (old != mesh) {
      if (mesh)
        _InterlockedIncrement(&mesh->references);
      ptr = mesh;
      if (old)
        old->release();
    }
  }
};
struct CrossedQuads {
  unsigned flags;
  float width, height, left, top, right, bottom;
  GeometryRef geometry;
};

void FUN_1407b0fd0(CrossedQuads *quads) {
  Point *positions;
  TexCoord *uv;
  unsigned short *indices;
  MemoryContext context(83);
  if (DAT_1438cce00 != 2)
    DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);
  ScrapHeap *heap = DAT_1438cc980.FUN_141b0e470();
  positions = static_cast<Point *>(heap->FUN_141b13f70(8 * sizeof(Point), 8));
  uv = static_cast<TexCoord *>(heap->FUN_141b13f70(8 * sizeof(TexCoord), 8));
  indices = static_cast<unsigned short *>(
      heap->FUN_141b13f70(12 * sizeof(unsigned short), 8));
  float half = quads->width * .5f, height = quads->height;
  float left = quads->left, top = quads->top, right = quads->right,
        bottom = quads->bottom;
  positions[0] = Point(-half, 0, height);
  uv[0].set(left, top);
  positions[1] = Point(half, 0, height);
  uv[1].set(right, top);
  positions[2] = Point(-half, 0, 0);
  uv[2].set(left, bottom);
  positions[3] = Point(half, 0, 0);
  uv[3].set(right, bottom);
  positions[4] = Point(0, -half, height);
  uv[4].set(left, top);
  positions[5] = Point(0, half, height);
  uv[5].set(right, top);
  positions[6] = Point(0, -half, 0);
  uv[6].set(left, bottom);
  positions[7] = Point(0, half, 0);
  uv[7].set(right, bottom);
  unsigned short base = 0;
  for (unsigned i = 0; i < 2; ++i) {
    indices[i * 6] = base;
    indices[i * 6 + 1] = base + 1;
    indices[i * 6 + 2] = base + 2;
    indices[i * 6 + 3] = base + 1;
    indices[i * 6 + 4] = base + 3;
    indices[i * 6 + 5] = base + 2;
    base += 4;
  }
  Geometry *mesh = FUN_141d26960(4, indices, 8, positions, uv, 0, 0, 0, 0, 0, 0,
                                 0, 0, 0, 0, false);
  quads->geometry = mesh;
  heap->FUN_141b14580(indices);
  heap->FUN_141b14580(uv);
  heap->FUN_141b14580(positions);
  context.restore();
}
}   // namespace f4m_1407b0fd0
