// src/f4staging/f4blk_140090000_a_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x14009a330
namespace f4m_14009a330 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

void FUN_141b0f450(void* manager, int* state);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);

struct Vec3_14009a330
{
    float x, y, z;
};

class Node_FUN_1400aa320
{
public:
    Node_FUN_1400aa320() throw();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }

    char pad[0x64];
    float x, y, z;
};

class Owner_14009a330
{
public:
    Node_FUN_1400aa320* FUN_1400436a0(uint8_t type);
    void FUN_140042fa0(Node_FUN_1400aa320* node);
    void FUN_14009a330(const Vec3_14009a330* v);
};

void Owner_14009a330::FUN_14009a330(const Vec3_14009a330* v)
{
    Node_FUN_1400aa320* node = FUN_1400436a0(0xab);
    if (!node)
    {
        if (v->x == DAT_145c08da0 && v->y == DAT_145c08da4 && v->z == DAT_145c08da8)
            return;
        node = new Node_FUN_1400aa320();
        FUN_140042fa0(node);
        if (!node)
            return;
    }
    node->x = v->x;
    node->y = v->y;
    node->z = v->z;
}
}   // namespace f4m_14009a330

// @f4 0x14009a400
namespace f4m_14009a400 {
// The global memory manager instance.  src: reasoned name
extern "C" MemoryManager DAT_1438cc980;
// Its one-time-init state.  src: reasoned name
extern "C" int DAT_1438cce00;
// The one-time initialiser.  src: reasoned name
extern "C" void FUN_141b0f450(void* aOnce, void* aState);

// Looks the object up by kind.  src: reasoned name
extern "C" void* FUN_1400436a0(void* aSelf, unsigned char aKind);
// Constructs the object in the allocated memory.  src: reasoned name
extern "C" void* FUN_1400aa320(void* aMemory);
// Stores the result on the target.  src: reasoned name
extern "C" void FUN_140042fa0(void* aTarget, void* aValue);

// The default vector the new object is compared against.
// src: data in the executable
extern "C" float DAT_145c08da0;
extern "C" float DAT_145c08da4;
extern "C" float DAT_145c08da8;

// The object the vector is stored on.
// src: reasoned name
struct VectorObject
{
    char pad0[0x58];
    float m_fField58;  // +0x58
    float m_fField5C;  // +0x5C
    float m_fField60;  // +0x60
};

// Looks the object up and stores the vector on it, creating it when absent.
// src: reasoned name
void FUN_14009a400(void* self, const float* aVec)
{
    VectorObject* obj = (VectorObject*)FUN_1400436a0(self, 0xAB);

    if (!obj)
    {
        if (DAT_145c08da0 == aVec[0] &&
            DAT_145c08da4 == aVec[1] &&
            DAT_145c08da8 == aVec[2])
            return;

        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

        void* memory = DAT_1438cc980.Allocate(0x70, 0, false);
        obj = memory ? (VectorObject*)FUN_1400aa320(memory) : NULL;
        FUN_140042fa0(self, obj);
        if (!obj)
            return;
    }

    obj->m_fField58 = aVec[0];
    obj->m_fField5C = aVec[1];
    obj->m_fField60 = aVec[2];
}
}   // namespace f4m_14009a400

// @f4 0x14009af60
namespace f4m_14009af60 {
// src: PC_PDB_2019 0x14009af60
// ExtraDataList::SetProjectedDecalWidthScale(float afScale)

extern "C" {
    void* FUN_1400436a0(void*, unsigned char) throw();
    void* FUN_140080530(void*, unsigned char) throw();
    void  FUN_141b109b0(void*) throw();
    void  FUN_141b10c00(void*) throw();
    void  FUN_141b0f450(char*, unsigned int*) throw();
    void* FUN_141b0efd0(void*, unsigned long long, unsigned int, bool) throw();
    void* FUN_140042fa0(void*, void*) throw();
    char  DAT_142c52908[];
}
extern float DAT_142c48d60;
extern char  DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

struct ExtraProjectedDecalData {
    void**        vtbl;
    unsigned long long refCount;
    unsigned short flags;
    unsigned char  type;
    unsigned char  pad13;
    unsigned int   pad14;
    float          width;
    float          height;
};

struct WriteGuard {
    void* p;
    WriteGuard(void* p) : p(p) { FUN_141b109b0(p); }
    ~WriteGuard() throw() { if (p) FUN_141b10c00(p); }
};

class ExtraDataList {
public:
    void SetProjectedDecalWidthScale(float afScale) throw();
private:
    char pad0[8];
    char extraData[0x18];
    char lock[8];
};

void ExtraDataList::SetProjectedDecalWidthScale(float afScale) throw()
{
    ExtraProjectedDecalData* d = (ExtraProjectedDecalData*)FUN_1400436a0(this, 0xbe);
    if (d) {
        float one = DAT_142c48d60;
        d->width = afScale;
        if (afScale == one && d->height == one) {
            WriteGuard guard(&this->lock);
            void* unlinked = FUN_140080530(&this->extraData, d->type);
            if (unlinked) {
                void** vt = *(void***)unlinked;
                ((void (*)(void*, int))vt[0])(unlinked, 1);
            }
        }
        return;
    }
    if (afScale == DAT_142c48d60)
        return;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    void* p = FUN_141b0efd0(DAT_1438cc980, 0x20, 0, false);
    ExtraProjectedDecalData* nd;
    if (p) {
        nd = (ExtraProjectedDecalData*)p;
        nd->refCount = 0;
        nd->flags = 0;
        unsigned char* ptype = &nd->type;
        *ptype = 0xbe;
        void*** pvt = &nd->vtbl;
        *pvt = (void**)DAT_142c52908;
        nd->height = 1.0f;
        nd->width = 1.0f;
    } else {
        nd = 0;
    }
    nd->width = afScale;
    FUN_140042fa0(this, nd);
}
}   // namespace f4m_14009af60
