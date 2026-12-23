// src: PC_PDB_2019 0x1418e4220
#include "hkPlanarPrelude.h"

namespace hkaQuantizedAnimationBuilder { struct Range { uint8_t d[16]; }; }
namespace hkRadixSort { struct SortData32 { uint32_t a, b; }; }
namespace hkTaskScheduler { struct TaskInfo { uint8_t d[24]; }; }
struct hkMassElement { uint8_t d[80]; };
namespace hknpShapeScalingUtil { struct ShapePair { uint8_t d[16]; }; }
struct hknpMotion { uint8_t d[160]; };

static auto s_fn = &hkArrayBase<int>::_trySetSize;
extern "C" void* g_ref = &s_fn;
