// src/f4staging/f4blk_141fd0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <new>
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x141fd4030
namespace f4m_141fd4030 {
class hkMonitorStream;
// hkMonitorStream::m_instance
extern hkThreadLocalData<hkMonitorStream*> DAT_145b02f18;

// src: Havok (hkMonitorStream)
class hkMonitorStream
{
public:
    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : public Command
    {
        void setTime() { m_time0 = (unsigned int)__rdtsc(); }

        unsigned int m_time0;
    };

    struct TimerBeginObjectNameCommand : public TimerCommand
    {
        const char* m_objectName;
    };

    static hkMonitorStream& getInstance() { return *DAT_145b02f18.getData(); }

    char* getEnd() { return m_end; }
    void setEnd(char* ptr) { m_end = ptr; }
    bool memoryAvailable() const { return m_end < m_capacityMinus16; }

    // HK_TIMER_BEGIN / HK_TIMER_END
    void timerCommand(const char* name)
    {
        if (memoryAvailable())
        {
            TimerCommand* h = reinterpret_cast<TimerCommand*>(m_end);
            h->m_commandAndMonitor = name;
            h->setTime();
            m_end = (char*)(h + 1);
        }
    }

    char* m_start;              // 00
    char* m_end;                // 08
    char* m_capacity;           // 10
    char* m_capacityMinus16;    // 18
};

class hkbContext;
class hkbEvent;

// src: Havok (hkbGeneratorOutput)
class hkbGeneratorOutput
{
public:
    struct Tracks;

    Tracks* m_tracks;       // 00
    bool m_deleteTracks;    // 08
};

// src: PC_PDB_2019 (hkbGeneratorOutputUtils)
class hkbGeneratorOutputUtils
{
public:
    static void copyGeneratorOutput(const hkbGeneratorOutput& from, hkbGeneratorOutput& to);
};

// src: Havok (hkbBindable)
class hkbBindable : public hkReferencedObject
{
public:
    void* m_variableBindingSet;         // 10
    void* m_cachedBindables;            // 18
    int m_cachedBindablesSize;          // 20
    int m_cachedBindablesCapacity;      // 24
    bool m_areBindablesCached;          // 28
    bool m_hasEnableChanged;            // 29
};

// src: Havok (hkbNode, reduced)
class hkbNode : public hkbBindable
{
public:
    // hkStringPtr::cString(): the name pointer without the ownership flag in bit 0
    const char* getName() const { return reinterpret_cast<const char*>(m_name & ~hkUlong(1)); }

    hkUlong m_userData;         // 30
    hkUlong m_name;             // 38 hkStringPtr (string pointer, ownership flag in bit 0)
    char m_nodeData[0x48];      // 40
};

// src: Havok (hkbGenerator)
class hkbGenerator : public hkbNode
{
};

// file-local Lua call helper of hkbScriptGeneratorInternal.cpp
int FUN_141fd4340(const char* nodeName, const hkUlong& script, int scriptRef, const hkbContext& context,
                  const hkbGeneratorOutput* output, const hkbEvent* evt, float timeStep);

// src: PC_PDB_2019 (hkbScriptGenerator)
class hkbScriptGenerator : public hkbGenerator
{
public:
    virtual void generate(const hkbContext& context, const hkbGeneratorOutput** activeChildrenOutput, hkbGeneratorOutput& output,
                          float timeOffset) const;

    void* m_child;                          // 88
    hkUlong m_onActivateScript;               // 90
    hkUlong m_onPreUpdateScript;              // 98
    hkUlong m_onGenerateScript;               // a0
    hkUlong m_onHandleEventScript;            // a8
    hkUlong m_onDeactivateScript;             // b0
    int m_refOnActivate;                    // b8
    int m_refOnPreUpdate;                   // bc
    mutable int m_refOnGenerate;            // c0
    int m_refOnHandleEvent;                 // c4
    int m_refOnDeactivate;                  // c8
    float m_timeStep;                       // cc
};

// src: PC_PDB_2019 0x141fd4030
void hkbScriptGenerator::generate(const hkbContext& context, const hkbGeneratorOutput** activeChildrenOutput,
                                  hkbGeneratorOutput& output, float timeOffset) const
{
    hkMonitorStream::getInstance().timerCommand("TthkbScriptGenerator::generate");
    if (hkMonitorStream::getInstance().memoryAvailable())
    {
        hkMonitorStream::TimerBeginObjectNameCommand* __restrict h =
            reinterpret_cast<hkMonitorStream::TimerBeginObjectNameCommand*>(hkMonitorStream::getInstance().getEnd());
        h->m_commandAndMonitor = "Ot";
        h->m_objectName = getName();
        h->setTime();
        hkMonitorStream::getInstance().setEnd(reinterpret_cast<char*>(h + 1));
    }

    if (&output != activeChildrenOutput[0])
        hkbGeneratorOutputUtils::copyGeneratorOutput(*activeChildrenOutput[0], output);

    m_refOnGenerate = FUN_141fd4340(getName(), m_onGenerateScript, m_refOnGenerate, context, &output, 0, m_timeStep);

    hkMonitorStream::getInstance().timerCommand("Et");
    hkMonitorStream::getInstance().timerCommand("Et");
}
}   // namespace f4m_141fd4030

// @f4 0x141fd41d0
namespace f4m_141fd41d0 {
class hkMonitorStream;
extern hkThreadLocalData<hkMonitorStream *> DAT_145b02f18;
extern const char DAT_142c630d0[];
class hkMonitorStream {
public:
    struct Command { const char *m_command; };
    struct TimerCommand : Command {
        unsigned m_time0, m_time1;
    };
    struct TimerBeginObjectNameCommand : TimerCommand { const char *m_objectName; };
    hkPadSpu<char *> m_start, m_end, m_capacity, m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;
    static hkMonitorStream &getInstance() {
        return *DAT_145b02f18.getData();
    }
    void timer(const char *label) {
        if (m_end < m_capacityMinus16) {
            TimerCommand *command = reinterpret_cast<TimerCommand *>(m_end.val());
            command->m_command = label;
            command->m_time0 = static_cast<unsigned>(__rdtsc());
            m_end = reinterpret_cast<char *>(command + 1);
        }
    }
};


extern const char DAT_142e3d85c[];
class hkbContext;
class hkbEvent {
public:
  int m_id;
  void *m_payload;
  void *m_sender;
};
class hkbGeneratorOutput;
class hkbLuaBase {
public:
    class LuaOptions {
    public:
        const char *m_script, *m_rootPath;
        const hkbContext *m_context;
        hkbGeneratorOutput *m_output;
        const hkbEvent *m_event;
        void *m_queryInterface;
        float m_timestep;
        int m_refId;
        unsigned m_internalData;
        const char *m_callerName;
        LuaOptions(const hkbContext *);
    };
    static int unloadScript(const LuaOptions *);
};
int FUN_141fd4340(const char *, const hkStringPtr &, int, const hkbContext &, hkbGeneratorOutput *, const hkbEvent *, float);
class hkbScriptGenerator {
    char m_nodeState[0x30];
    hkStringPtr m_name;
    char m_generatorState[0x48];
    void *m_child;
    hkStringPtr m_onActivateScript;
    hkStringPtr m_onPreUpdateScript;
    hkStringPtr m_onGenerateScript;
    hkStringPtr m_onHandleEventScript;
    hkStringPtr m_onDeactivateScript;
    int m_refOnActivate;
    int m_refOnPreUpdate;
    int m_refOnGenerate;
    int m_refOnHandleEvent;
    int m_refOnDeactivate;
    float m_timeStep;
public:
    virtual void preUpdate(const hkbContext &, float);
};

// src: PC_PDB_2019 0x141fd41d0
void hkbScriptGenerator::preUpdate(const hkbContext &context, float timestep) {
    hkMonitorStream::getInstance().timer("TthkbScriptGenerator::preUpdate");
    hkMonitorStream &monitor = hkMonitorStream::getInstance();
    if (monitor.m_end < monitor.m_capacityMinus16) {
        hkMonitorStream::TimerBeginObjectNameCommand *cmd = reinterpret_cast<hkMonitorStream::TimerBeginObjectNameCommand *>(hkMonitorStream::getInstance().m_end.val());
        cmd->m_command = DAT_142e3d85c;
        cmd->m_objectName = m_name.cString();
        unsigned time = static_cast<unsigned>(__rdtsc());
        const unsigned long slot = DAT_145b02f18.m_slotID;
        cmd->m_time0 = time;
        static_cast<hkMonitorStream *>(TlsGetValue(slot))->m_end = reinterpret_cast<char *>(cmd + 1);
    }
    m_timeStep = timestep;
    m_refOnPreUpdate = FUN_141fd4340(m_name.cString(), m_onPreUpdateScript, m_refOnPreUpdate, context, 0, 0, timestep);
    hkMonitorStream::getInstance().timer(DAT_142c630d0);
    hkMonitorStream::getInstance().timer(DAT_142c630d0);
}
}   // namespace f4m_141fd41d0

// @f4 0x141fd4340
namespace f4m_141fd4340 {
// src: PC_PDB_2019 0x141fd4340
extern "C" void FUN_1419f82c0(void* self, void* context);
extern "C" int FUN_1419f8440(void* options, bool a, bool b);
struct Options {
    uint64_t flags;   // +0
    uint8_t pad[0x10];
    uint64_t p5;      // +0x18
    uint64_t p6;      // +0x20
    uint8_t pad2[8];
    float f7;         // +0x30
    uint32_t n3;      // +0x34
    uint32_t pConst;  // +0x38
    void* self;       // +0x40
};
uint32_t FUN_141fd4340(void* self, uint64_t* p2, uint32_t n3, void* context, uint64_t p5, uint64_t p6, float f7)
{
    Options opts;
    FUN_1419f82c0(&opts, context);
    opts.flags = *p2 & ~1ULL;
    opts.p5 = p5;
    opts.p6 = p6;
    opts.f7 = f7;
    opts.n3 = n3;
    opts.pConst = 0x7344ee80u;
    opts.self = self;
    return FUN_1419f8440(&opts, true, false);
}
}   // namespace f4m_141fd4340

// @f4 0x141fd43d0
namespace f4m_141fd43d0 {
// src: PC_PDB_2019 0x141fd43d0 hkbTimerModifierInternalState allocation helper (heap blockAlloc + placement construct)
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
class hkMemoryAllocator {
public:
  virtual void v0();
  virtual void* blockAlloc(int numBytes);
};
class hkbTimerModifierInternalState {
public:
  virtual ~hkbTimerModifierInternalState();
  unsigned int m_memSizeAndRefCount;
  hkbTimerModifierInternalState() : m_memSizeAndRefCount(0xffff0001) {}
};
hkbTimerModifierInternalState* FUN_141fd43d0()
{
  char* tls = (char*)TlsGetValue(DAT_145b02960);
  hkMemoryAllocator* heap = *(hkMemoryAllocator**)(tls + 0x58);
  void* p = heap->blockAlloc(0x18);
  hkbTimerModifierInternalState* r = 0;
  if (p) r = new (p) hkbTimerModifierInternalState();
  return r;
}
}   // namespace f4m_141fd43d0

// @f4 0x141fd4420
namespace f4m_141fd4420 {
// hkbTimerModifier virtual function slot 17. Copies a 32-bit field to the event output.
struct OutputEvent {
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int value;
};

struct TimerModifier {
    int unk00[28];
    int unk70;
};

void FUN_141fd4420(TimerModifier* self, OutputEvent* out) {
    out->value = self->unk70;
}
}   // namespace f4m_141fd4420

// @f4 0x141fd4430
namespace f4m_141fd4430 {
// hkbTimerModifier::setInternalState(hkReferencedObject const& internalStateIn)
// Copies the elapsed-time field from the internal state object into the modifier.
// src: PC_PDB_2019 0x141fd4430
void FUN_141fd4430(void* this_ptr, const void* internalStateIn)
{
    *(int32_t*)((char*)this_ptr + 0x70) = *(const int32_t*)((const char*)internalStateIn + 0x10);
}
}   // namespace f4m_141fd4430

// @f4 0x141fd4440
namespace f4m_141fd4440 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
};

extern unsigned char DAT_142e5e750[];

Object* FUN_141fd4440(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = DAT_142e5e750;
    return apArg1;
}
}   // namespace f4m_141fd4440

// @f4 0x141fd4460
namespace f4m_141fd4460 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void FUN_141fd4460(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141fd4460

// @f4 0x141fd4490
namespace f4m_141fd4490 {
// src: PC_PDB_2019 0x141fd4490 hkbTransformVectorModifierInternalState allocation helper (heap blockAlloc + placement construct)
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
class hkMemoryAllocator {
public:
  virtual void v0();
  virtual void* blockAlloc(int numBytes);
};
class hkbTransformVectorModifierInternalState {
public:
  virtual ~hkbTransformVectorModifierInternalState();
  unsigned int m_memSizeAndRefCount;
  hkbTransformVectorModifierInternalState() : m_memSizeAndRefCount(0xffff0001) {}
};
hkbTransformVectorModifierInternalState* FUN_141fd4490()
{
  char* tls = (char*)TlsGetValue(DAT_145b02960);
  hkMemoryAllocator* heap = *(hkMemoryAllocator**)(tls + 0x58);
  void* p = heap->blockAlloc(0x20);
  hkbTransformVectorModifierInternalState* r = 0;
  if (p) r = new (p) hkbTransformVectorModifierInternalState();
  return r;
}
}   // namespace f4m_141fd4490

// @f4 0x141fd44e0
namespace f4m_141fd44e0 {
struct Source_141fd44e0
{
    uint8_t unk00[0x90];   
    __m128 value;          
};

struct Dest_141fd44e0
{
    uint8_t unk00[0x10];   
    __m128 value;          
};

void FUN_141fd44e0(Source_141fd44e0* src, Dest_141fd44e0* dst)
{
    dst->value = src->value;
}
}   // namespace f4m_141fd44e0

// @f4 0x141fd4500
namespace f4m_141fd4500 {
struct Target_141fd4500
{
    uint8_t unk00[0x90];   
    __m128 value;          
};

void FUN_141fd4500(Target_141fd4500* target, const uint8_t* source)
{
    target->value = *reinterpret_cast<const __m128*>(source + 0x10);
}
}   // namespace f4m_141fd4500

// @f4 0x141fd4510
namespace f4m_141fd4510 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
};

extern unsigned char DAT_142e5f490[];

Object* FUN_141fd4510(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = DAT_142e5f490;
    return apArg1;
}
}   // namespace f4m_141fd4510

// @f4 0x141fd4530
namespace f4m_141fd4530 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void FUN_141fd4530(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141fd4530

// @f4 0x141fd4560
namespace f4m_141fd4560 {
// src: PC_PDB_2019 0x141fd4560
class hkQuaternionf;
class hkQsTransformf;

class hkVector4f
{
public:
    __m128 m_quad;
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }
    void setRotatedDir(const hkQuaternionf& quat, const hkVector4f& vec);
    void setRotatedInverseDir(const hkQuaternionf& quat, const hkVector4f& vec);
    void setTransformedPos(const hkQsTransformf& a, const hkVector4f& b);
    void setTransformedInversePos(const hkQsTransformf& a, const hkVector4f& b);
};

class hkQuaternionf { public: hkVector4f m_vec; void operator=(const hkQuaternionf& q) { m_vec = q.m_vec; } };

class hkQsTransformf
{
public:
    hkVector4f m_translation;
    hkQuaternionf m_rotation;
    hkVector4f m_scale;
};

extern hkVector4f DAT_142c66aa0; // (1,1,1,1)

struct hkBool { char m_bool; operator bool() const { return m_bool != 0; } };

class hkbTransformVectorModifier
{
public:
    char pad[0x60];
    hkQuaternionf m_rotation;
    hkVector4f m_translation;
    hkVector4f m_vectorIn;
    hkVector4f m_vectorOut;
    hkBool m_rotateOnly;
    hkBool m_inverse;
    hkBool m_computeOnActivate;
    hkBool m_computeOnModify;
};

class hkbTransformVectorModifierUtils
{
public:
    static void modifyInternal(hkbTransformVectorModifier& mod);
};

void hkbTransformVectorModifierUtils::modifyInternal(hkbTransformVectorModifier& mod)
{
    if (mod.m_rotateOnly)
    {
        if (mod.m_inverse)
            mod.m_vectorOut.setRotatedInverseDir(mod.m_rotation, mod.m_vectorIn);
        else
            mod.m_vectorOut.setRotatedDir(mod.m_rotation, mod.m_vectorIn);
    }
    else
    {
        hkQsTransformf qst;
        qst.m_translation = mod.m_translation;
        qst.m_rotation = mod.m_rotation;
        qst.m_scale = DAT_142c66aa0;
        if (mod.m_inverse)
            mod.m_vectorOut.setTransformedInversePos(qst, mod.m_vectorIn);
        else
            mod.m_vectorOut.setTransformedPos(qst, mod.m_vectorIn);
    }
}
}   // namespace f4m_141fd4560

// @f4 0x141fd4690
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_141fd4690 {
#define g_vectorfConstants DAT_143828450
#define hkSse_floatTwo DAT_142db9e90
#define hkSse_floatHalf DAT_142db9eb0
#define hkSse_floatThree DAT_142db9ea0

extern int FUN_141747590(const hkUint32 *words,
                         int numBits); // hkBitField::countOnes

class hkaSkeleton : public hkReferencedObject {
public:
  char m_pad[0x38 - 0x10];
  hkArray<hkQsTransformf> m_referencePose; // 38
};

class hkbGeneratorPartitionInfo {
public:
  __forceinline bool hasPartitions() const { return m_numMaxPartitions > 0; }
  __forceinline hkInt16 getTrackIndexFromBoneIndex(hkInt16 boneIndex) const {
    if (boneIndex == 0) {
      return 0;
    }
    return !hasPartitions() ? boneIndex
                            : (hkInt16)FUN_141747590(m_boneMask, boneIndex);
  }

private:
  hkUint32 m_boneMask[(256 + 31) / 32];     // 00
  hkUint32 m_partitionMask[(32 + 31) / 32]; // 20
  hkInt16 m_numBones;                       // 24
  hkInt16 m_numMaxPartitions;               // 26
};

class hkbGeneratorOutput {
public:
  enum StandardTracks {
    TRACK_WORLD_FROM_MODEL,
    TRACK_EXTRACTED_MOTION,
    TRACK_POSE
  };

  struct TrackHeader {
    hkInt16 m_capacity;
    hkInt16 m_numData;
    hkInt16 m_dataOffset;
    hkInt16 m_elementSizeBytes;
    hkFloat32 m_onFraction;
    hkInt8 m_flags;
    hkInt8 m_type;
  };
  struct Tracks {
    int m_numBytes;
    int m_numTracks;
    char m_masterAlignment[8];
    TrackHeader m_trackHeaders[1];
  };

  __forceinline bool trackExists(int trackId) const {
    return (m_tracks->m_numTracks > trackId) &&
           !(m_tracks->m_trackHeaders[trackId].m_flags & 0x10);
  }
  __forceinline hkQsTransformf *accessTrackDataQsTransform(int trackId) {
    return reinterpret_cast<hkQsTransformf *>(
        reinterpret_cast<char *>(m_tracks) +
        m_tracks->m_trackHeaders[trackId].m_dataOffset);
  }
  __forceinline int getNumPoseLocal() const {
    if (trackExists(TRACK_POSE)) {
      return m_tracks->m_trackHeaders[TRACK_POSE].m_numData;
    }
    return 0;
  }
  __forceinline int getNumBoneWeights() const {
    if (trackExists(TRACK_POSE)) {
      return m_tracks->m_trackHeaders[TRACK_POSE].m_numData + 1;
    }
    return 0;
  }
  __forceinline hkQsTransformf *accessPoseLocal() {
    return accessTrackDataQsTransform(TRACK_POSE);
  }
  class Track {
  public:
    __forceinline Track(TrackHeader *header, hkFloat32 *data)
        : m_header(header), m_data(data) {}
    __forceinline hkQsTransformf *accessDataQsTransform() {
      return reinterpret_cast<hkQsTransformf *>(m_data);
    }
    __forceinline int getNumData() const { return m_header->m_numData; }

    TrackHeader *m_header;
    hkFloat32 *m_data;
  };
  __forceinline Track accessTrack(int trackId) {
    TrackHeader *header = &(m_tracks->m_trackHeaders[trackId]);
    hkFloat32 *data = reinterpret_cast<hkFloat32 *>(
        reinterpret_cast<char *>(m_tracks) +
        m_tracks->m_trackHeaders[trackId].m_dataOffset);
    return Track(header, data);
  }
  __forceinline hkFloat32 *accessBoneWeights() {
    Track trackInfo = accessTrack(TRACK_POSE);
    return reinterpret_cast<hkFloat32 *>(trackInfo.accessDataQsTransform() +
                                         trackInfo.getNumData());
  }
  __forceinline hkbGeneratorPartitionInfo &accessPartitionInfo() {
    return *reinterpret_cast<hkbGeneratorPartitionInfo *>(
        accessBoneWeights() + ((getNumBoneWeights() + 3) & ~3));
  }

  Tracks *m_tracks;
};

class hkbGeneratorOutputUtils {
public:
  static void __cdecl forceDensePose(hkbGeneratorOutput &inOut,
                                     const hkQsTransformf *referencePose);
  static bool __cdecl isBoneWithinRange(const hkbGeneratorOutput &output,
                                        const hkaSkeleton &skeleton,
                                        hkInt16 endBoneIndex,
                                        hkInt16 startBoneIndex);
};

class hkbTwistModifier {
public:
  enum SetAngleMethod { LINEAR, RAMPED };
  enum RotationAxisCoordinates {
    ROTATION_AXIS_IN_MODEL_COORDINATES = 0,
    ROTATION_AXIS_IN_PARENT_COORDINATES,
    ROTATION_AXIS_IN_LOCAL_COORDINATES,
  };

  char m_pad[0x60];
  hkVector4f m_axisOfRotation;          // 60
  hkReal m_twistAngle;                  // 70
  hkInt16 m_startBoneIndex;             // 74
  hkInt16 m_endBoneIndex;               // 76
  hkUint8 m_setAngleMethod;             // 78
  hkUint8 m_rotationAxisCoordinates;    // 79
  hkBool m_isAdditive;                  // 7a
  hkArray<hkInt16> m_boneChainIndices;  // 80
  hkArray<hkInt16> m_parentBoneIndices; // 90

protected:
  void getBonesForChain(hkInt16 &startBoneIndex, hkInt16 &endBoneIndex) const;

  friend class hkbTwistModifierUtils;
};

class hkbTwistModifierUtils {
public:
  static void __cdecl modifyInternal(hkbTwistModifier &mod,
                                     const hkaSkeleton *animationSkeleton,
                                     hkbGeneratorOutput &inOut);
};

// src: PC_PDB_2019 0x141fd4690
void __cdecl hkbTwistModifierUtils::modifyInternal(
    hkbTwistModifier &mod, const hkaSkeleton *animationSkeleton,
    hkbGeneratorOutput &inOut) {
  hkInt16 startBoneIndex;
  hkInt16 endBoneIndex;
  mod.getBonesForChain(startBoneIndex, endBoneIndex);

  if (inOut.getNumPoseLocal() != 0 && startBoneIndex >= 0 &&
      endBoneIndex >= 0 && mod.m_boneChainIndices.getSize() > 0 &&
      hkbGeneratorOutputUtils::isBoneWithinRange(
          inOut, *animationSkeleton, endBoneIndex, startBoneIndex) &&
      (mod.m_rotationAxisCoordinates !=
           hkbTwistModifier::ROTATION_AXIS_IN_MODEL_COORDINATES ||
       hkbGeneratorOutputUtils::isBoneWithinRange(inOut, *animationSkeleton,
                                                  startBoneIndex, 0))) {
    hkbGeneratorOutputUtils::forceDensePose(
        inOut, animationSkeleton->m_referencePose.begin());

    hkQsTransformf *poseLocal = inOut.accessPoseLocal();
    hkbGeneratorPartitionInfo &partitionInfo = inOut.accessPartitionInfo();

    hkQuaternionf parentRotation;
    parentRotation.setIdentity();
    hkUint8 coordinates = mod.m_rotationAxisCoordinates;
    if (coordinates == hkbTwistModifier::ROTATION_AXIS_IN_MODEL_COORDINATES) {
      const hkLong numParents = mod.m_parentBoneIndices.getSize();
      if (numParents > 0) {
        const hkInt16 *parentBone = mod.m_parentBoneIndices.begin();
        for (hkLong i = 0; i < numParents; i++) {
          const hkInt16 trackIndex =
              partitionInfo.getTrackIndexFromBoneIndex(*parentBone++);
          const hkQuaternionf& bone = poseLocal[trackIndex].m_rotation;
          const hkSimdFloat32 leftW = bone.getRealPart(), rightW = parentRotation.getRealPart();
          const hkVector4f left = bone.getImag(), right = parentRotation.getImag();
          hkVector4f axis;
          axis.setCross(left, right);
          axis.addMul(leftW, right);
          axis.addMul(rightW, left);
          const hkSimdFloat32 w = leftW * rightW - left.dot<3>(right);
          parentRotation.m_vec.setXYZ_W(axis, w);
        }
      }
    }

    const int numChain = mod.m_boneChainIndices.getSize();
    const hkReal invNum = 1.0f / (hkReal)numChain;
    hkReal angle = mod.m_twistAngle * 0.017453292f * invNum;
    if (mod.m_setAngleMethod == hkbTwistModifier::RAMPED) {
      angle *= invNum * 2.0f;
    }

    for (int i = 0; i < numChain; i++) {
      if (mod.m_setAngleMethod == hkbTwistModifier::RAMPED) {
        angle /= ((hkReal)i + 0.5f);
      }

      hkVector4f twistAxis = mod.m_axisOfRotation;
      if (coordinates == hkbTwistModifier::ROTATION_AXIS_IN_MODEL_COORDINATES) {
        hkQuaternionf localFromModel;
        localFromModel.setInverse(parentRotation);
        twistAxis.setRotatedDir(localFromModel, twistAxis);
      }
      twistAxis.normalize<3>();

      hkQuaternionf twistRotation;
      twistRotation.setAxisAngle(twistAxis, angle);

      const hkInt16 trackIndex =
          partitionInfo.getTrackIndexFromBoneIndex(mod.m_boneChainIndices[i]);
      hkQuaternionf rotation = poseLocal[trackIndex].m_rotation;
      if (mod.m_isAdditive) {
        switch (mod.m_rotationAxisCoordinates) {
        case hkbTwistModifier::ROTATION_AXIS_IN_LOCAL_COORDINATES: {
          const hkSimdFloat32 leftW = rotation.getRealPart(), rightW = twistRotation.getRealPart();
          const hkVector4f left = rotation.getImag(), right = twistRotation.getImag();
          hkVector4f axis;
          axis.setCross(left, right);
          axis.addMul(leftW, right);
          axis.addMul(rightW, left);
          const hkSimdFloat32 w = leftW * rightW - left.dot<3>(right);
          rotation.m_vec.setXYZ_W(axis, w);
          break;
        }
        case hkbTwistModifier::ROTATION_AXIS_IN_MODEL_COORDINATES:
        case hkbTwistModifier::ROTATION_AXIS_IN_PARENT_COORDINATES: {
          const hkSimdFloat32 leftW = twistRotation.getRealPart(), rightW = rotation.getRealPart();
          const hkVector4f left = twistRotation.getImag(), right = rotation.getImag();
          hkVector4f axis;
          axis.setCross(left, right);
          axis.addMul(leftW, right);
          axis.addMul(rightW, left);
          const hkSimdFloat32 w = leftW * rightW - left.dot<3>(right);
          rotation.m_vec.setXYZ_W(axis, w);
          break;
        }
        }
      } else {
        rotation = twistRotation;
      }
      poseLocal[trackIndex].m_rotation = rotation;

      coordinates = mod.m_rotationAxisCoordinates;
      if (coordinates == hkbTwistModifier::ROTATION_AXIS_IN_MODEL_COORDINATES) {
        const hkSimdFloat32 leftW = parentRotation.getRealPart(), rightW = rotation.getRealPart();
        const hkVector4f left = parentRotation.getImag(), right = rotation.getImag();
        hkVector4f axis;
        axis.setCross(left, right);
        axis.addMul(leftW, right);
        axis.addMul(rightW, left);
        const hkSimdFloat32 w = leftW * rightW - left.dot<3>(right);
        parentRotation.m_vec.setXYZ_W(axis, w);
      }
    }
  }
}
}   // namespace f4m_141fd4690
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141fd4c20
namespace f4m_141fd4c20 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};


Object* FUN_141fd4c20(Object* apArg1)
{
    apArg1->m8 = 0;
    return apArg1;
}
}   // namespace f4m_141fd4c20

// @f4 0x141fd4c40
namespace f4m_141fd4c40 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_141fd4c40(int64_t argument1)
{
  int64_t value1;

  if (*(int64_t *)(argument1 + 8) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(*(uint64_t *)(argument1 + 8)), (uint64_t)(0x9c0));
    *(uint64_t *)(argument1 + 8) = 0;
  }
  return;
}
}   // namespace f4m_141fd4c40

// @f4 0x141fd4c90
namespace f4m_141fd4c90 {
// src: PC_PDB_2019 0x141fd4c90 (Havok/Common/Base/Algorithm/PseudoRandom/hkMT19937RandomGenerator.cpp)
// hkMT19937RandomGenerator::initialize: allocates the 624-word state on first use and seeds it with the standard
// Mersenne Twister initialisation (multiplier 1812433253).

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern unsigned long DAT_145b02960;  // hkMemoryRouter::s_memoryRouter (TLS slot of the thread's router)

typedef unsigned int hkUint32;
typedef unsigned short hkUint16;

// src: Havok (hkMemoryAllocator)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

// src: Havok (hkMemoryRouter, one per thread, found through a TLS slot)
class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(DAT_145b02960); }
    hkMemoryAllocator& heap() { return *m_heap; }

    void* m_stack[11];          // 00 hkMemoryRouter::Stack, not used here
    hkMemoryAllocator* m_heap;  // 58
};

// src: Havok (hkMemHeapBlockAlloc)
template <class T>
inline T* hkMemHeapBlockAlloc(int n)
{
    return static_cast<T*>(hkMemoryRouter::getInstance().heap().blockAlloc(n * sizeof(T)));
}

// src: PC_PDB_2019 (hkMT19937RandomGenerator)
class hkMT19937RandomGenerator
{
public:
    enum { N = 624 };

    void initialize(hkUint32 seed);

    hkUint16 m_index;    // 00
    hkUint32* m_state;   // 08
};

// src: PC_PDB_2019 0x141fd4c90
void hkMT19937RandomGenerator::initialize(hkUint32 seed)
{
    if (!m_state)
        m_state = hkMemHeapBlockAlloc<hkUint32>(N);

    m_state[0] = seed;
    for (hkUint32 i = 1; i < N; i++)
        m_state[i] = 1812433253 * (m_state[i - 1] ^ (m_state[i - 1] >> 30)) + i;
    m_index = 0;
}
}   // namespace f4m_141fd4c90

// @f4 0x141fd4d30
namespace f4m_141fd4d30 {
class hkMT19937RandomGenerator
{
public:
    unsigned int getRand();

protected:
    void generateNumbers();

    unsigned short m_index;     // 0x00
    unsigned int* m_state;      // 0x08
};

// src: PC_PDB_2019 0x141fd4d30
unsigned int hkMT19937RandomGenerator::getRand()
{
    if (m_index == 0)
        generateNumbers();

    unsigned int y = m_state[m_index];

    y ^= (y >> 11);
    y ^= (y << 7) & 0x9d2c5680u;
    y ^= (y << 15) & 0xefc60000u;
    m_index = (unsigned int)(m_index + 1u) % 624u;
    return y ^ (y >> 18);
}
}   // namespace f4m_141fd4d30

// @f4 0x141fd4db0
namespace f4m_141fd4db0 {
class hkMT19937RandomGenerator;
class hkMT19937RandomGenerator {
protected:
    void generateNumbers();
};

// src: PC_PDB_2019 0x141fd4db0
void hkMT19937RandomGenerator::generateNumbers()
{
    uint8_t *self = (uint8_t *)this;
    for (uint32_t i = 0; i < 0x270; i++) {
        uint32_t *mt = *(uint32_t **)(self + 8);
        uint32_t y = (mt[(i + 1) % 0x270] ^ mt[i]) & 0x7fffffff ^ mt[i];
        mt[i] = mt[(i + 0x18d) % 0x270] ^ (y >> 1);
        if ((y & 1) != 0) {
            (*(uint32_t **)(self + 8))[i] ^= 0x9908b0df;
        }
    }
}
}   // namespace f4m_141fd4db0

// @f4 0x141fd4f10
namespace f4m_141fd4f10 {
// src: PC_PDB_2019 0x141ffccc0

extern "C" __m128i FUN_141fd4f10(__m128i a, __m128i b)
{
    __m128i sa = _mm_shuffle_epi32(_mm_srai_epi32(a, 31), 0xf5);
    __m128i sb = _mm_shuffle_epi32(_mm_srai_epi32(b, 31), 0xf5);
    __m128i diff = _mm_sub_epi64(a, b);
    __m128i diffsign = _mm_xor_si128(sb, sa);
    __m128i sd = _mm_shuffle_epi32(_mm_srai_epi32(diff, 31), 0xf5);
    __m128i t0 = _mm_and_si128(b, sd);
    __m128i t1 = _mm_and_si128(b, sa);
    __m128i t2 = _mm_andnot_si128(sa, a);
    __m128i t3 = _mm_andnot_si128(sd, a);
    __m128i r0 = _mm_or_si128(t3, t0);
    __m128i r1 = _mm_or_si128(t2, t1);
    return _mm_or_si128(_mm_andnot_si128(diffsign, r0), _mm_and_si128(r1, diffsign));
}
}   // namespace f4m_141fd4f10
