// src/f4staging/f4blk_141d80000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>

// @f4 0x141d8c200
namespace f4m_141d8c200 {
class hknpBSMaterial : public hkReferencedObject {
public:
    int m_10;
    int m_14;

    hknpBSMaterial() : m_10(0), m_14(0) {}
};

struct Obj_141d8c200 {
    char pad[0x10];
    hkArray<hknpBSMaterial> m_materials;

    hkUint16 FUN_141d8c200(int id);
};

hkUint16 Obj_141d8c200::FUN_141d8c200(int id) {
    hkUint16 found = 0xffff;
    for (hkUint16 i = 0; found == 0xffff && i < m_materials.getSize(); ++i) {
        if (id == m_materials[i].m_14) {
            found = i;
        }
    }
    if (found == 0xffff) {
        found = (hkUint16)m_materials.getSize();
        hknpBSMaterial& mat = m_materials.expandOne();
        mat.m_14 = id;
    }
    return found;
}
}   // namespace f4m_141d8c200

// @f4 0x141d8c540
namespace f4m_141d8c540 {
extern __declspec(thread) char DAT_146a8d539;

struct Locked_141d8c540
{
    char pad00[0x60];
    void* lockTarget;               // 0x60
};

void FUN_141d6d890(void* target);
void FUN_141d6d8b0(void* target);
void FUN_141d6d8f0(void* target);

struct Owner_141d8c540
{
    void FUN_141d920c0(Locked_141d8c540** item);
    void FUN_141d8c540(Locked_141d8c540* item);
};

void Owner_141d8c540::FUN_141d8c540(Locked_141d8c540* item)
{
    int mode = 1;
    void* target;
    if (!DAT_146a8d539)
    {
        if (item)
        {
            target = item->lockTarget;
            if (target)
                FUN_141d6d890(target);
        }
        else
            target = 0;
    }
    else
    {
        mode = 2;
        target = 0;
    }
    Locked_141d8c540* arg = item;
    FUN_141d920c0(&arg);
    if (target)
    {
        if (mode == 0)
            FUN_141d6d8f0(target);
        else
            FUN_141d6d8b0(target);
    }
}
}   // namespace f4m_141d8c540

// @f4 0x141d8c5f0
namespace f4m_141d8c5f0 {
void* FUN_141d7f280(void* map, const uint32_t* key);

// Looks the key up with FUN_141d7f280 and returns the found entry's value (+0x10), or null.
void* FUN_141d8c5f0(void* map, uint32_t key)
{
    char* entry = static_cast<char*>(FUN_141d7f280(map, &key));
    if (entry) {
        return *reinterpret_cast<void**>(entry + 0x10);
    }
    return 0;
}
}   // namespace f4m_141d8c5f0

// @f4 0x141d8c7a0
namespace f4m_141d8c7a0 {
void FUN_141d91a30();

void FUN_141d8c7a0(void)
{
    FUN_141d91a30();
    return;
}
}   // namespace f4m_141d8c7a0

// @f4 0x141d8c7b0
namespace f4m_141d8c7b0 {
void FUN_141d91480();

void FUN_141d8c7b0(void)
{
    FUN_141d91480();
    return;
}
}   // namespace f4m_141d8c7b0

// @f4 0x141d8ce00
namespace f4m_141d8ce00 {
struct Arguments_141d8ce00 {
    uint32_t* count;
    __m128* sum;
};

void FUN_141d92890(void* object, Arguments_141d8ce00* arguments);

// Clears the count and the sum, then lets FUN_141d92890 accumulate into them through a local argument record.
void FUN_141d8ce00(void* object, __m128* sum, uint32_t* count)
{
    *count = 0;
    Arguments_141d8ce00 arguments;
    arguments.sum = sum;
    arguments.count = count;
    *sum = _mm_setzero_ps();
    FUN_141d92890(object, &arguments);
}
}   // namespace f4m_141d8ce00

// @f4 0x141d8ce30
namespace f4m_141d8ce30 {
// Second argument points at an 8-byte value the callee reads.
void FUN_141d92970(void* owner, void* value);

void FUN_141d8ce30(void* owner, void* value)
{
    void* saved = value;
    FUN_141d92970(owner, &saved);
}
}   // namespace f4m_141d8ce30

// @f4 0x141d8ce50
namespace f4m_141d8ce50 {
// Second argument points at an 8-byte value the callee reads.
void FUN_141d92600(void* owner, void* value);

void FUN_141d8ce50(void* owner, void* value)
{
    void* saved = value;
    FUN_141d92600(owner, &saved);
}
}   // namespace f4m_141d8ce50

// @f4 0x141d8ce70
namespace f4m_141d8ce70 {
// The callee writes the result through the back-pointer slot.
void FUN_141d92a50(void* context, void** slot);

void* FUN_141d8ce70(void* context) {
    void* result = 0;
    void* back = &result;
    FUN_141d92a50(context, &back);
    return result;
}
}   // namespace f4m_141d8ce70

// @f4 0x141d8ceb0
namespace f4m_141d8ceb0 {
struct ActionContext;

struct ActionParams {
    uint64_t handle;
    bool* flag;
};

extern void FUN_141d92cf0(ActionContext* context, const ActionParams& params);

// FUN_141d8ceb0: 39 bytes.
// src: staging blob f4blk_141d80000; no named symbol recovered, so FUN_141d8ceb0.
void FUN_141d8ceb0(ActionContext* context, uint64_t handle, bool flag)
{
    ActionParams params;
    params.handle = handle;
    params.flag = &flag;
    FUN_141d92cf0(context, params);
}
}   // namespace f4m_141d8ceb0

// @f4 0x141d8cee0
namespace f4m_141d8cee0 {
extern float DAT_146543db8;

struct Vector3
{
    float x;
    float y;
    float z;
};

struct Vector4
{
    float x;
    float y;
    float z;
    float w;
};

void FUN_141d92cf0(void* object, void** results);

void FUN_141d8cee0(void* object, Vector3* source, uint8_t flag)
{
    float scale = DAT_146543db8;
    Vector4 result;
    void* results[2];
    results[0] = &result;
    uint8_t flagValue = flag;
    result.x = scale * source->x;
    result.y = scale * source->y;
    result.z = scale * source->z;
    result.w = 0.0f;
    results[1] = &flagValue;
    FUN_141d92cf0(object, results);
}
}   // namespace f4m_141d8cee0

// @f4 0x141d8cf50
namespace f4m_141d8cf50 {
struct Arguments_141d8cf50 {
    void* value;
    bool* flag;
};

void FUN_141d92b30(void* object, Arguments_141d8cf50* arguments);

// Packs the value and the address of the flag into a local record for FUN_141d92b30.
void FUN_141d8cf50(void* object, void* value, bool flag)
{
    Arguments_141d8cf50 arguments;
    arguments.value = value;
    arguments.flag = &flag;
    FUN_141d92b30(object, &arguments);
}
}   // namespace f4m_141d8cf50

// @f4 0x141d8cf80
namespace f4m_141d8cf80 {
extern float DAT_146543db8;

struct Vector3
{
    float x;
    float y;
    float z;
};

struct Vector4
{
    float x;
    float y;
    float z;
    float w;
};

void FUN_141d92b30(void* object, void** results);

void FUN_141d8cf80(void* object, Vector3* source, uint8_t flag)
{
    float scale = DAT_146543db8;
    Vector4 result;
    void* results[2];
    results[0] = &result;
    uint8_t flagValue = flag;
    result.x = scale * source->x;
    result.y = scale * source->y;
    result.z = scale * source->z;
    result.w = 0.0f;
    results[1] = &flagValue;
    FUN_141d92b30(object, results);
}
}   // namespace f4m_141d8cf80

// @f4 0x141d8cff0
namespace f4m_141d8cff0 {
void FUN_141d927b0(void* apThis, bool** appResult);

bool FUN_141d8cff0(void* apThis)
{
	bool bResult = false;
	bool* pResult = &bResult;
	FUN_141d927b0(apThis, &pResult);
	return bResult;
}
}   // namespace f4m_141d8cff0
