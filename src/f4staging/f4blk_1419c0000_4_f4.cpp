// src/f4staging/f4blk_1419c0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1419c42b0
namespace f4m_1419c42b0 {
// src: PC_PDB_2019 0x1419c42b0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkReferencedObject
{
public:
    hkReferencedObject() : unk08((uint32_t)0xffff0001) {}
    virtual ~hkReferencedObject();

    uint32_t unk08;   // 08
    uint8_t pad0C[0x4];
};

class hkStringPtr
{
public:
    hkStringPtr();
    ~hkStringPtr();

    uint8_t data[0x8];
};

struct hkArray_short_hkContainerHeapAllocator
{
    hkArray_short_hkContainerHeapAllocator() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_hkaBone_hkContainerHeapAllocator
{
    hkArray_hkaBone_hkContainerHeapAllocator() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_hkQsTransformf_hkContainerHeapAllocator
{
    hkArray_hkQsTransformf_hkContainerHeapAllocator() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_float_hkContainerHeapAllocator
{
    hkArray_float_hkContainerHeapAllocator() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_hkStringPtr_hkContainerHeapAllocator
{
    hkArray_hkStringPtr_hkContainerHeapAllocator() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_hkaSkeleton_LocalFrameOnBone_hkContainer_7a27
{
    hkArray_hkaSkeleton_LocalFrameOnBone_hkContainer_7a27() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_hkaSkeleton_Partition_hkContainerHeapAll_6810
{
    hkArray_hkaSkeleton_Partition_hkContainerHeapAll_6810() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

class hkaSkeleton : public hkReferencedObject
{
public:
    hkaSkeleton();

    hkStringPtr m_name;   // 10
    hkArray_short_hkContainerHeapAllocator m_parentIndices;   // 18 hkArray<short,hkContainerHeapAllocator>
    hkArray_hkaBone_hkContainerHeapAllocator m_bones;   // 28 hkArray<hkaBone,hkContainerHeapAllocator>
    hkArray_hkQsTransformf_hkContainerHeapAllocator m_referencePose;   // 38 hkArray<hkQsTransformf,hkContainerHeapAllocator>
    hkArray_float_hkContainerHeapAllocator m_referenceFloats;   // 48 hkArray<float,hkContainerHeapAllocator>
    hkArray_hkStringPtr_hkContainerHeapAllocator m_floatSlots;   // 58 hkArray<hkStringPtr,hkContainerHeapAllocator>
    hkArray_hkaSkeleton_LocalFrameOnBone_hkContainer_7a27 m_localFrames;   // 68 hkArray<hkaSkeleton::LocalFrameOnBone,hkContainerHeapAllocator>
    hkArray_hkaSkeleton_Partition_hkContainerHeapAll_6810 m_partitions;   // 78 hkArray<hkaSkeleton::Partition,hkContainerHeapAllocator>
};

hkaSkeleton::hkaSkeleton()
    : m_name(), m_parentIndices(), m_bones(), m_referencePose(), m_referenceFloats(), m_floatSlots(), m_localFrames(), m_partitions()
{
}
}   // namespace f4m_1419c42b0

// @f4 0x1419c49d0
namespace f4m_1419c49d0 {
class hkBool
{
public:
    hkBool() : m_bool(0) {}

private:
    char m_bool;
};

class hkStringPtr
{
public:
    hkStringPtr();

private:
    const char* m_stringAndFlag;
};

class hkaBone
{
public:
    hkStringPtr m_name;
    hkBool m_lockTranslation;
};

class hkMemoryAllocator;
extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator {};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    Element& expandOne();
};

// src: PC_PDB_2019 0x1419c49d0
template <>
hkaBone& hkArray<hkaBone, hkContainerHeapAllocator>::expandOne()
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(DAT_14382a4d0, this, sizeof(hkaBone));
    new (m_data + m_size) hkaBone;
    return m_data[m_size++];
}
}   // namespace f4m_1419c49d0

// @f4 0x1419c4de0
namespace f4m_1419c4de0 {
extern hkError *DAT_145b03130;
class hkSocket;
class hkProcessContext;
class hkServerProcessHandler;
class hkVtableClassRegistry : public hkReferencedObject {};
struct hkVisualDebuggerClient {
  hkSocket *m_socket;
  hkServerProcessHandler *m_processHandler;
};
struct hkVisualDebuggerTrackedObject {
  void *m_ptr;
  const hkClass *m_class;
  hkUlong m_tag;
};
struct hkStopwatch {
  hkUint64 m_ticks_at_start, m_ticks_total, m_ticks_at_split, m_split_total;
  hkBool m_running_flag;
  int m_num_timings;
  const char *m_name;
  hkStopwatch(const char *name) : m_name(name) {
    m_ticks_at_start = 0;
    m_ticks_total = 0;
    m_ticks_at_split = 0;
    m_split_total = 0;
    m_running_flag = false;
    m_num_timings = 0;
  }
};
class hkProcessRegisterUtil {
public:
  static void registerAllCommonProcesses();
};
class hkVisualDebugger : public hkReferencedObject {
  hkSocket *m_server;
  bool s_SuppressPollForNewClients;
  hkArray<hkVisualDebuggerClient> m_clients;
  hkArray<hkProcessContext *> m_contexts;
  hkArray<hkVisualDebuggerTrackedObject> m_trackedObjects;
  typedef void (*TrackCallback)(void *, const hkClass *, hkBool, hkUlong,
                                void *);
  hkArray<TrackCallback> m_trackCallbacks;
  hkArray<void *> m_trackCallbackHandles;
  const hkVtableClassRegistry *m_classReg;
  hkArray<hkStringPtr> m_defaultProcesses, m_requiredProcesses;
  hkBool m_amTimingFrame;
  hkStopwatch m_frameTimer;
  hkBool m_overrideFrameTimeIfZero;

public:
  hkVisualDebugger(const hkArray<hkProcessContext *> &contexts,
                   const hkVtableClassRegistry *classReg);
  virtual ~hkVisualDebugger();
  void addContext(hkProcessContext *);
  void addDefaultProcess(const char *);
};
// src: PC_PDB_2019 0x1419c4de0
hkVisualDebugger::hkVisualDebugger(const hkArray<hkProcessContext *> &contexts,
                                   const hkVtableClassRegistry *classReg)
    : m_server(0), s_SuppressPollForNewClients(false), m_classReg(classReg),
      m_amTimingFrame(false), m_frameTimer("Frame Timer"),
      m_overrideFrameTimeIfZero(true) {
  for (int i = 0; i < contexts.getSize(); ++i)
    addContext(contexts[i]);
  DAT_145b03130->sectionBegin(0x1293adef, "Visual Debugger");
  {
    char reportBuf[512];
    hkErrStream ostr(reportBuf, sizeof(reportBuf));
    ostr << "VDB Server instance has been created";
    hkError::messageReport(-1, reportBuf, "hkVisualDebugger.cpp", 37);
  }
  hkProcessRegisterUtil::registerAllCommonProcesses();
  addDefaultProcess("Debug Display");
  addDefaultProcess("Shapes");
  addDefaultProcess("Mouse Picking");
  addDefaultProcess("RemoteObject");
  if (m_classReg)
    m_classReg->addReference();
  DAT_145b03130->sectionEnd();
}
}   // namespace f4m_1419c4de0
