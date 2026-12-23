// src/f4staging/f4blk_1403b0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiMatrix3.h"
#include "TESForm.h"
#include <xmmintrin.h>

// @f4 0x1403be460
namespace f4m_1403be460 {
struct Flags
{
	char pad00[0x40];
	unsigned char ucLow : 4;
	unsigned char ucField : 1;
};

bool FUN_1403be460(const Flags* apThis)
{
	return apThis->ucField;
}
}   // namespace f4m_1403be460

// @f4 0x1403be470
namespace f4m_1403be470 {
// An object with 16-bit flags at +0x40.  src: reasoned name
struct Flags {
    char unknown000[0x40];
    uint16_t bits;

    void FUN_1403be470(bool on);
};

// Turns flag 0x10 on or off.
void Flags::FUN_1403be470(bool on)
{
    if (on)
        bits |= 0x10;
    else
        bits &= ~0x10;
}
}   // namespace f4m_1403be470

// @f4 0x1403be490
namespace f4m_1403be490 {
class TESFile;
class TESForm;
class TESObjectCELL;
int BSsprintf(char *, unsigned __int64, char const *, ...);
class TESForm {
public:
    TESFile * GetFile(int);
};
class TESObjectCELL {
public:
    void GetVisibilityFilename(char * apOutBuffer, unsigned int auiBufferSize) const;
};

inline bool bit_7(uint32_t f) { return (f >> 7) & 1; }

// src: PC_PDB_2019 0x1403be490
void TESObjectCELL::GetVisibilityFilename(char * apOutBuffer, unsigned int auiBufferSize) const
{
    uint8_t *self = (uint8_t *)this;
    uint8_t *v1;
    uint32_t v2;

    if ((apOutBuffer != (char *)0x0) && (auiBufferSize != 0)) {
        v1 = ((uint8_t *)(((TESForm *)((uint8_t *)self))->GetFile(0)));
        if ((v1 != (uint8_t *)0x0) && (!bit_7(*(uint32_t *)(self + 0x10)))) {
            v2 = *(uint32_t *)(self + 0xe8);
            if (v2 == 0xffffffff) {
                v2 = *(uint32_t *)(self + 0x14);
            }
            BSsprintf(apOutBuffer, auiBufferSize, (char const *)("Data\\Vis\\%s\\%08X.uvd"), v1 + 0x70, v2 & 0xffffff);
            return;
        }
        *apOutBuffer = '\0';
    }
    return;
}
}   // namespace f4m_1403be490

// @f4 0x1403be530
namespace f4m_1403be530 {
class TESFile
{
public:
    char pad00[0x70];
    char filename[0x104];       // 0x70
};

class TESForm
{
public:
    TESFile* GetFile(int index);

    bool IsFlag80() const { return (flags >> 7) & 1; }

    void* vtable;               // 0x00
    char pad08[0x10 - 0x8];
    uint32_t flags;             // 0x10
    uint32_t formID;            // 0x14
};

int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

// Streamed resource entry; bits 28-30 of the flags are its state.
struct ResourceEntry_1403be530
{
    char pad00[0xC];
    volatile uint32_t flags;    // 0x0C: updated by the loader threads
    char pad10[0x20 - 0x10];

    bool IsLoaded() const
    {
        uint32_t state = flags & 0x70000000;
        return state == 0x30000000 || state == 0x40000000;
    }
};

int FUN_1427b69c0(const char* path, ResourceEntry_1403be530** entry, uint32_t flag);

class VisibilityOwner_1403be530 : public TESForm
{
public:
    void FUN_1403be530();

    char pad18[0xE0 - 0x18];
    ResourceEntry_1403be530* visibility;    // 0xE0
    uint32_t visibilityID;                  // 0xE8
    uint16_t field_ec;                      // 0xEC
};

void VisibilityOwner_1403be530::FUN_1403be530()
{
    if (!visibility || !visibility->IsLoaded())
    {
        TESFile* file = GetFile(0);
        if (file && !IsFlag80())
        {
            uint32_t id = visibilityID;
            if (id == 0xFFFFFFFF)
                id = formID;
            char path[0x104];
            FormatTextBuffer(path, sizeof(path), "Data\\Vis\\%s\\%08X.uvd", file->filename, id & 0xFFFFFF);
            if (path[0] && FUN_1427b69c0(path, &visibility, 1) != 1)
                return;
        }
        field_ec = 0;
    }
}
}   // namespace f4m_1403be530

// @f4 0x1403be5f0
namespace f4m_1403be5f0 {
class TESFile
{
public:
    char pad00[0x70];
    char filename[0x104];       // 0x70
};

class TESForm
{
public:
    TESFile* GetFile(int index);

    bool IsFlag80() const { return (flags >> 7) & 1; }

    void* vtable;               // 0x00
    char pad08[0x10 - 0x8];
    uint32_t flags;             // 0x10
    uint32_t formID;            // 0x14
};

int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

// Streamed resource entry; bits 28-30 of the flags are its state.
struct ResourceEntry_1403be5f0
{
    char pad00[0xC];
    volatile uint32_t flags;    // 0x0C: updated by the loader threads
    char pad10[0x20 - 0x10];
    void* data;                 // 0x20

    bool IsLoaded() const
    {
        uint32_t state = flags & 0x70000000;
        return state == 0x30000000 || state == 0x40000000;
    }
};

void FUN_1427b6b20(const char* path, ResourceEntry_1403be5f0** entry);
void FUN_1427af130(void* manager, uint32_t formID, void** data);

extern void* DAT_1458d0aa8;

class VisibilityOwner_1403be5f0 : public TESForm
{
public:
    void FUN_1403be5f0();

    char pad18[0xE0 - 0x18];
    ResourceEntry_1403be5f0* visibility;    // 0xE0
    uint32_t visibilityID;                  // 0xE8: -1 = use the form ID
};

// Requests the form's precomputed visibility file (Data\Vis\<plugin>\<id>.uvd) and registers it once loaded.
void VisibilityOwner_1403be5f0::FUN_1403be5f0()
{
    if (!visibility || !visibility->IsLoaded())
    {
        TESFile* file = GetFile(0);
        if (file && !IsFlag80())
        {
            uint32_t id = visibilityID;
            if (id == 0xFFFFFFFF)
                id = formID;
            char path[0x104];
            FormatTextBuffer(path, sizeof(path), "Data\\Vis\\%s\\%08X.uvd", file->filename, id & 0xFFFFFF);
            if (path[0])
                FUN_1427b6b20(path, &visibility);
        }
    }
    if (visibility && visibility->IsLoaded() && visibility->data)
        FUN_1427af130(DAT_1458d0aa8, formID, &visibility->data);
}
}   // namespace f4m_1403be5f0

// @f4 0x1403be700
namespace f4m_1403be700 {
struct Target_1403be700
{
    uint8_t  unk000[0x1b8];
    uint32_t unk1B8; // 0x1b8
};

struct Data_1403be700
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual Target_1403be700* GetTarget(); // slot 6

    uint8_t  unk008[0x100];
    uint64_t flags; // 0x108
};

struct Source_1403be700
{
    Data_1403be700* GetData() { return ((Data_1403be700* (*)(Source_1403be700*))(*(void***)this)[140])(this); }
};

struct Object_1403be700
{
    void FUN_1403be700(Source_1403be700* source);
};

void Object_1403be700::FUN_1403be700(Source_1403be700* source)
{
    Data_1403be700* data = source->GetData();
    if ((uint8_t)(data->flags >> 14) & 1)
    {
        Target_1403be700* target = data->GetTarget();
        if (target)
        {
            target->unk1B8 = 0;
        }
    }
}
}   // namespace f4m_1403be700

// @f4 0x1403be750
namespace f4m_1403be750 {
struct Object;
struct Type1_d0;

struct Object
{
	char pad00[0xd0];
	Type1_d0* pd0;
};

struct Type1_d0
{
	char pad00[0x1f8];
	unsigned __int64 u1f8;
	char pad200[0x10];
	unsigned int u210;
};

extern unsigned __int64 DAT_145b5b6d8;

unsigned char FUN_1403be750(Object* apThis)
{
	Type1_d0* v0 = apThis->pd0;
	if (v0)
	{
	unsigned __int64 v1 = v0->u1f8;
	if (DAT_145b5b6d8 > v1)
	{
	if (v0->u210)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace f4m_1403be750

// @f4 0x1403be920
namespace f4m_1403be920 {
// Thread-local byte holding the cell's temporary loading data.  // src: PDB 1.10.155
extern __declspec(thread) unsigned char DAT_146a8c709;

// TESObjectCELL::GetLoadingTempData  // src: PDB 1.10.155
unsigned char FUN_1403be920()
{
    return DAT_146a8c709;
}
}   // namespace f4m_1403be920

// @f4 0x1403be950
namespace f4m_1403be950 {
extern __declspec(thread) uint8_t DAT_146a8c709;
// src: reasoned — assigns the thread-local processing flag.
void SetThreadProcessingFlag(uint8_t value) { DAT_146a8c709 = value; }
}   // namespace f4m_1403be950

// @f4 0x1403be980
namespace f4m_1403be980 {
// src: reasoned name
struct Limits {
    uint32_t first;
    uint32_t second;
    uint32_t third;
    uint32_t fourth;
    int64_t last;
    uint32_t count;

    Limits* FUN_1403be980();
};

// Starts with the default limits.
Limits* Limits::FUN_1403be980()
{
    first = 1200;
    second = 800000;
    third = 100;
    fourth = 15;
    last = -1;
    count = 8;
    return this;
}
}   // namespace f4m_1403be980

// @f4 0x1403be9c0
namespace f4m_1403be9c0 {
void FUN_1403bf430();

class TESObjectCELL {
public:
    struct RENDER_DATA {
        int32_t unk00;
        int32_t unk04;
        int32_t unk08;
        int32_t unk0C;
        int64_t unk10;
        int32_t unk18;
        int32_t unk1C;

        RENDER_DATA()
            : unk00(0x4B0)
            , unk04(0xC3500)
            , unk08(0x64)
            , unk0C(0x0F)
            , unk10(-1)
            , unk18(8)
        {}
    };

    struct RENDER_TEST_DATA {
        RENDER_DATA Thresholds;
        void (*pFailureCallbackFunc)();
        void* pFailureCallbackData;

        RENDER_TEST_DATA();
    };
};

// src: PC_PDB_2019 0x1403be9c0
TESObjectCELL::RENDER_TEST_DATA::RENDER_TEST_DATA()
    : Thresholds()
    , pFailureCallbackFunc(&FUN_1403bf430)
    , pFailureCallbackData(0)
{}
}   // namespace f4m_1403be9c0

// @f4 0x1403bef30
namespace f4m_1403bef30 {
namespace DirectX {
void XMScalarSinCos(float *sine, float *cosine, float radians);
}
extern const __m128 DAT_142c5aed0, DAT_142c5aeb0, DAT_142c5af30, DAT_142c86a60;

static inline void makeZRotation(NiMatrix3 &rot, float angle) {
    float sinAngle, cosAngle;
    DirectX::XMScalarSinCos(&sinAngle, &cosAngle, angle);
    __m128 c = _mm_set_ss(cosAngle), s = _mm_set_ss(sinAngle);
    __m128 x = _mm_unpacklo_ps(c, s);
    _mm_store_ps(rot.m_pEntry[0].m_pt, x);
    _mm_store_ps(rot.m_pEntry[1].m_pt, _mm_mul_ps(_mm_shuffle_ps(x, x, 0xe1), DAT_142c5af30));
    _mm_store_ps(rot.m_pEntry[2].m_pt, DAT_142c5aed0);
}

static inline void makeXRotation(NiMatrix3 &rot, float angle) {
    float sinAngle, cosAngle;
    DirectX::XMScalarSinCos(&sinAngle, &cosAngle, angle);
    const __m128 &c = _mm_set_ss(cosAngle);
    const __m128 &s = _mm_set_ss(sinAngle);
    const __m128 &y = _mm_shuffle_ps(c, s, 0xc3);
    _mm_store_ps(rot.m_pEntry[0].m_pt, DAT_142c5aeb0);
    _mm_store_ps(rot.m_pEntry[1].m_pt, y);
    _mm_store_ps(rot.m_pEntry[2].m_pt, _mm_mul_ps(_mm_shuffle_ps(y, y, 0xd8), DAT_142c86a60));
}

static inline __m128 rotateRow(__m128 row, const __m128 &xAxis, const __m128 &yAxis, const __m128 &zAxis) {
    const __m128 &xLane = _mm_shuffle_ps(row, row, 0);
    const __m128 &yLane = _mm_shuffle_ps(row, row, 0x55);
    const __m128 &zLane = _mm_shuffle_ps(row, row, 0xaa);
    __m128 x = _mm_mul_ps(xLane, xAxis);
    __m128 y = _mm_mul_ps(yLane, yAxis);
    __m128 z = _mm_mul_ps(zLane, zAxis);
    return _mm_add_ps(_mm_add_ps(y, x), z);
}

static inline void copyRotation(NiMatrix3 &dest, const NiMatrix3 &src) {
    _mm_store_ps(dest.m_pEntry[0].m_pt, _mm_load_ps(src.m_pEntry[0].m_pt));
    _mm_store_ps(dest.m_pEntry[1].m_pt, _mm_load_ps(src.m_pEntry[1].m_pt));
    _mm_store_ps(dest.m_pEntry[2].m_pt, _mm_load_ps(src.m_pEntry[2].m_pt));
}

extern float DAT_1436e9b00;
class TESObjectCELL : public TESForm {
public:
  struct RENDER_TEST_DATA;
  static bool RenderTestPosRot(TESObjectCELL *, const NiPoint3 &,
                               const NiMatrix3 &, RENDER_TEST_DATA *);
  static bool RenderTestPos(TESObjectCELL *, const NiPoint3 &,
                            RENDER_TEST_DATA *);
};

// src: PC_PDB_2019 0x1403bef30
bool TESObjectCELL::RenderTestPos(TESObjectCELL *apCell,
                                  const NiPoint3 &aTestPos,
                                  RENDER_TEST_DATA *apTestData) {
  bool passed = true;
  int pitch = 45;
  for (size_t elevations = 3; elevations; --elevations) {
    float radiansPerDegree = DAT_1436e9b00;
    NiMatrix3 pitchRotation;
    const float &pitchRadians = -(pitch * radiansPerDegree);
    makeXRotation(pitchRotation, pitchRadians);
    pitch -= 45;

    int yaw = 0;
    size_t directions = 8;
    for (;;) {
      NiMatrix3 yawRotation;
      makeZRotation(yawRotation, -(yaw * radiansPerDegree));
      NiMatrix3 testrot;
      copyRotation(testrot, pitchRotation);

      yaw += 45;

      NiMatrix3 product;
      const __m128 xAxis = _mm_load_ps(yawRotation.m_pEntry[0].m_pt);
      const __m128 yAxis = _mm_load_ps(yawRotation.m_pEntry[1].m_pt);
      const __m128 zAxis = _mm_load_ps(yawRotation.m_pEntry[2].m_pt);
      _mm_store_ps(product.m_pEntry[0].m_pt,
                   rotateRow(_mm_load_ps(testrot.m_pEntry[0].m_pt), xAxis, yAxis, zAxis));
      _mm_store_ps(product.m_pEntry[1].m_pt,
                   rotateRow(_mm_load_ps(testrot.m_pEntry[1].m_pt), xAxis, yAxis, zAxis));
      {
        const __m128 row = _mm_load_ps(testrot.m_pEntry[2].m_pt);
        __m128 x = _mm_mul_ps(_mm_shuffle_ps(row, row, 0), xAxis);
        __m128 y = _mm_mul_ps(_mm_shuffle_ps(row, row, 0x55), yAxis);
        __m128 z = _mm_mul_ps(_mm_shuffle_ps(row, row, 0xaa), zAxis);
        _mm_store_ps(product.m_pEntry[2].m_pt, _mm_add_ps(_mm_add_ps(y, x), z));
      }
      copyRotation(testrot, product);

      if (!RenderTestPosRot(apCell, aTestPos, testrot, apTestData))
        passed = false;
      if (!--directions)
        break;
      radiansPerDegree = DAT_1436e9b00;
    }
  }
  return passed;
}
}   // namespace f4m_1403bef30
