// src/f4staging/f4blk_141f80000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141f8a140
namespace f4m_141f8a140 {
extern void* DAT_142e8d148[]; // the class vtable (hcl link constraint set)

void FUN_141f78270(void* object, int type); // base constructor

// A Havok hkArray header: data, size, capacity with the 'not owned' bit.
struct hkArray_141f8a140
{
    void*    data;     // 0x00
    int32_t  size;     // 0x08
    uint32_t capacity; // 0x0c

    void InitCapacityFirst()
    {
        capacity = 0x80000000;
        data = NULL;
        size = 0;
    }

    void Init()
    {
        data = NULL;
        size = 0;
        capacity = 0x80000000;
    }
};

// src: RTTI (Havok cloth link constraint set)
struct ConstraintSet_141f8a140
{
    ConstraintSet_141f8a140* FUN_141f8a140(); // constructor

    void**       vtable; // 0x00
    uint8_t      unk08[0x18];
    hkArray_141f8a140   links;  // 0x20
    hkArray_141f8a140   extra;  // 0x30
};

ConstraintSet_141f8a140* ConstraintSet_141f8a140::FUN_141f8a140()
{
    FUN_141f78270(this, 0xd);
    vtable = DAT_142e8d148;
    links.InitCapacityFirst();
    extra.Init();
    return this;
}
}   // namespace f4m_141f8a140

// @f4 0x141f8a190
namespace f4m_141f8a190 {
unsigned char* FUN_141f8a190(const void* context, unsigned char* value)
{
    *value = 0x1u;
    return value;
}
}   // namespace f4m_141f8a190

// @f4 0x141f8a1a0
namespace f4m_141f8a1a0 {
class hclStandardLinkConstraintSetMx;

unsigned int FUN_141f8a1a0(const hclStandardLinkConstraintSetMx*)
{
    return 0x1u;
}
}   // namespace f4m_141f8a1a0

// @f4 0x141f8a1b0
namespace f4m_141f8a1b0 {
extern "C" {
    __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
    extern unsigned long DAT_145b02f18;
    extern const char DAT_142c630d0[];
}

struct hkMonitorStream {
    struct Command {
        const char* m_commandAndMonitor;
    };
    struct TimerCommand : Command {
        hkUint32 m_time0;
        hkUint32 m_time1;
    };

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;

    static hkMonitorStream& getInstance() {
        return *static_cast<hkMonitorStream*>(TlsGetValue(DAT_145b02f18));
    }

    bool memoryAvailable() const {
        return m_end < m_capacityMinus16;
    }

    void timerBegin(const char* name) {
        if (memoryAvailable()) {
            TimerCommand* h = reinterpret_cast<TimerCommand*>(m_end);
            h->m_commandAndMonitor = name;
            h->m_time0 = static_cast<hkUint32>(__rdtsc());
            m_end = reinterpret_cast<char*>(h + 1);
        }
    }

    void timerEnd() {
        if (memoryAvailable()) {
            TimerCommand* h = reinterpret_cast<TimerCommand*>(m_end);
            h->m_commandAndMonitor = DAT_142c630d0;
            h->m_time0 = static_cast<hkUint32>(__rdtsc());
            m_end = reinterpret_cast<char*>(h + 1);
        }
    }
};

template <class T>
struct hclMxBatchReaderCpu {};

class hclClothInstance;

class hclSimClothInstance {
public:
    uint8_t pad00[0x18];
    hkVector4f* m_particlePositions;
};

class hclStandardLinkConstraintSetMx {
public:
    struct Batch {};
    struct Single {};

    virtual void apply(hclSimClothInstance* simClothInstance, hclClothInstance const* clothInstance, int index, float constraintStiffness, bool preserveVelocity) const;

private:
    template <class T>
    void _solveBatches(hkVector4f* positions, hkSimdFloat32 const& stiffness) const;
    void _solveSingles(hkVector4f* positions, hkSimdFloat32 const& stiffness) const;
};

// src: PC_PDB_2019 0x141f79ca0
void hclStandardLinkConstraintSetMx::apply(hclSimClothInstance* simClothInstance, hclClothInstance const* clothInstance, int index, float constraintStiffness, bool preserveVelocity) const {
    (void)clothInstance;
    (void)index;
    (void)preserveVelocity;

    if (constraintStiffness > 0.0f) {
        hkVector4f* positions = simClothInstance->m_particlePositions;
        hkMonitorStream& stream = hkMonitorStream::getInstance();
        stream.timerBegin("TtStandard Links MX");

        __m128 s = _mm_set1_ps(constraintStiffness);
        {
            hkSimdFloat32 stiffness;
            stiffness.m_real = s;
            _solveBatches<hclMxBatchReaderCpu<Batch> >(positions, stiffness);
        }
        {
            hkSimdFloat32 stiffness;
            stiffness.m_real = s;
            _solveSingles(positions, stiffness);
        }

        stream.timerEnd();
    }
}
}   // namespace f4m_141f8a1b0
