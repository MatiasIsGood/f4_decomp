// src/f4staging/f4blk_141fd0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "havok_base.h"

// @f4 0x141fd3470
namespace f4m_141fd3470 {
// src: PC_PDB_2019 0x141fd3470 hkbMoveCharacterModifierInternalState allocation helper (heap blockAlloc + placement construct)
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
class hkMemoryAllocator {
public:
  virtual void v0();
  virtual void* blockAlloc(int numBytes);
};
class hkbMoveCharacterModifierInternalState {
public:
  virtual ~hkbMoveCharacterModifierInternalState();
  unsigned int m_memSizeAndRefCount;
  hkbMoveCharacterModifierInternalState() : m_memSizeAndRefCount(0xffff0001) {}
};
hkbMoveCharacterModifierInternalState* FUN_141fd3470()
{
  char* tls = (char*)TlsGetValue(DAT_145b02960);
  hkMemoryAllocator* heap = *(hkMemoryAllocator**)(tls + 0x58);
  void* p = heap->blockAlloc(0x18);
  hkbMoveCharacterModifierInternalState* r = 0;
  if (p) r = new (p) hkbMoveCharacterModifierInternalState();
  return r;
}
}   // namespace f4m_141fd3470

// @f4 0x141fd34c0
namespace f4m_141fd34c0 {
struct Source_141fd34c0 { unsigned __int64 prefix[14]; unsigned int value; };
struct Destination_141fd34c0 { unsigned __int64 prefix[2]; unsigned int value; };
void FUN_141fd34c0(const Source_141fd34c0* source, Destination_141fd34c0* destination) { destination->value = source->value; }
}   // namespace f4m_141fd34c0

// @f4 0x141fd34d0
namespace f4m_141fd34d0 {
class hkReferencedObject { public: unsigned __int64 baseData[2]; };
class hkbMoveCharacterModifierInternalState : public hkReferencedObject { public: unsigned int movementState; };
class hkbMoveCharacterModifier { public: unsigned __int64 prefix[13]; unsigned int movementState; virtual void setInternalState(const hkReferencedObject& internalStateIn); };
// src: PC_PDB_2019 0x141fd34d0
void hkbMoveCharacterModifier::setInternalState(const hkReferencedObject& internalStateIn) {
 movementState = static_cast<const hkbMoveCharacterModifierInternalState&>(internalStateIn).movementState;
}
}   // namespace f4m_141fd34d0

// @f4 0x141fd34e0
namespace f4m_141fd34e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
};

extern unsigned char DAT_142e596c0[];

Object* FUN_141fd34e0(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = DAT_142e596c0;
    return apArg1;
}
}   // namespace f4m_141fd34e0

// @f4 0x141fd3500
namespace f4m_141fd3500 {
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

void FUN_141fd3500(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141fd3500

// @f4 0x141fd3530
namespace f4m_141fd3530 {
struct hkbGeneratorOutputTracks
{
    uint8_t pad0[0x14];
    int16_t m14;
    uint8_t pad16[8];
};

struct hkbGeneratorOutput
{
    hkbGeneratorOutputTracks* m_tracks;
    bool m_deleteTracks;
};

struct hkbModifier;

struct hkbMoveCharacterModifier
{
    hkbModifier* base;
    uint8_t pad8[0x58];
    __m128 m_offsetPerSecondMS;
    float m_timeSinceLastModify;
};

struct hkbMoveCharacterModifierUtils
{
    static void modifyInternal(hkbMoveCharacterModifier& mod, hkbGeneratorOutput& inOut, float timeOffset);
};

extern "C" void FUN_1416541e0(hkVector4f* result, const hkQuaternionf* rot, const hkVector4f* dir);

// src: PC_PDB_2019 0x141fd3530
void hkbMoveCharacterModifierUtils::modifyInternal(hkbMoveCharacterModifier& mod, hkbGeneratorOutput& inOut, float timeOffset)
{
    float elapsed = mod.m_timeSinceLastModify;
    if (!(elapsed > 0.0f))
        return;

    elapsed += timeOffset;
    __m128 wide = _mm_set1_ps(elapsed);
    __m128 offsetMS = _mm_mul_ps(wide, mod.m_offsetPerSecondMS);
    hkbGeneratorOutputTracks* tracks = inOut.m_tracks;
    hkQuaternionf* rot = (hkQuaternionf*)((uint8_t*)tracks + 0x10 + tracks->m14);
    hkVector4f offsetWS;
    FUN_1416541e0(&offsetWS, rot, (const hkVector4f*)&offsetMS);
    hkbGeneratorOutputTracks* outTracks = inOut.m_tracks;
    __m128* dst = (__m128*)((uint8_t*)outTracks + outTracks->m14);
    _mm_store_ps((float*)dst, _mm_add_ps(_mm_load_ps((const float*)dst), *(__m128*)&offsetWS));
}
}   // namespace f4m_141fd3530

// @f4 0x141fd35a0
namespace f4m_141fd35a0 {
// src: PC_PDB_2019 0x141fd35a0 hkbRotateCharacterModifierInternalState allocation helper (heap blockAlloc + placement construct)
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
class hkMemoryAllocator {
public:
  virtual void v0();
  virtual void* blockAlloc(int numBytes);
};
class hkbRotateCharacterModifierInternalState {
public:
  virtual ~hkbRotateCharacterModifierInternalState();
  unsigned int m_memSizeAndRefCount;
  hkbRotateCharacterModifierInternalState() : m_memSizeAndRefCount(0xffff0001) {}
};
hkbRotateCharacterModifierInternalState* FUN_141fd35a0()
{
  char* tls = (char*)TlsGetValue(DAT_145b02960);
  hkMemoryAllocator* heap = *(hkMemoryAllocator**)(tls + 0x58);
  void* p = heap->blockAlloc(0x18);
  hkbRotateCharacterModifierInternalState* r = 0;
  if (p) r = new (p) hkbRotateCharacterModifierInternalState();
  return r;
}
}   // namespace f4m_141fd35a0

// @f4 0x141fd35f0
namespace f4m_141fd35f0 {
struct hkbRotateCharacterModifier {
    uint8_t pad_00[0x70];
    uint32_t field_70;
};

struct RotateCharacterState {
    uint8_t pad_00[0x10];
    uint32_t field_10;
};

void FUN_141fd35f0(const hkbRotateCharacterModifier* self, RotateCharacterState* out) {
    out->field_10 = self->field_70;
}
}   // namespace f4m_141fd35f0

// @f4 0x141fd3600
namespace f4m_141fd3600 {
// src: PC_PDB_2019 0x141fd3600

class hkReferencedObject
{
public:
    void* vfptr;
    unsigned int m_memSizeAndRefCount;
    unsigned int unk0C;
};

class hkbRotateCharacterModifierInternalState : public hkReferencedObject
{
public:
    float m_angle;
};

class hkbRotateCharacterModifier
{
public:
    virtual void setInternalState(hkReferencedObject const& internalStateIn);

    unsigned __int64 unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    unsigned __int64 unk40, unk48, unk50, unk58, unk60, unk68;
    float m_angle;
};

void hkbRotateCharacterModifier::setInternalState(hkReferencedObject const& internalStateIn)
{
    hkbRotateCharacterModifierInternalState const& state =
        static_cast<hkbRotateCharacterModifierInternalState const&>(internalStateIn);
    m_angle = state.m_angle;
}
}   // namespace f4m_141fd3600

// @f4 0x141fd3610
namespace f4m_141fd3610 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
};

extern unsigned char DAT_142e5a970[];

Object* FUN_141fd3610(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = DAT_142e5a970;
    return apArg1;
}
}   // namespace f4m_141fd3610

// @f4 0x141fd3630
namespace f4m_141fd3630 {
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

void FUN_141fd3630(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141fd3630

// @f4 0x141fd3b10
namespace f4m_141fd3b10 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02f18;
extern const char DAT_142e3d85c[];
extern const char DAT_142c630d0[];

class hkbContext {};

extern "C" int FUN_141fd4340(uint64_t generatorState, void* data, unsigned int state,
                             const hkbContext& context, uint64_t a, uint64_t b, float c);

class hkMonitorStream
{
public:
    struct TimerCommand
    {
        void setTime() { m_time0 = static_cast<uint32_t>(__rdtsc()); }
        const char* m_commandAndMonitor;
        uint32_t m_time0;
        uint32_t m_pad;
    };

    struct TimerCommandWithData
    {
        void setTime() { m_time0 = static_cast<uint32_t>(__rdtsc()); }
        const char* m_commandAndMonitor;
        uint32_t m_time0;
        uint32_t m_pad;
        void* m_data;
    };

    static hkMonitorStream& getInstance() { return *static_cast<hkMonitorStream*>(TlsGetValue(DAT_145b02f18)); }
    bool memoryAvailable() const { return m_end < m_capacityMinus16; }

    void endTimer(const char* name)
    {
        if (memoryAvailable())
        {
            TimerCommand* h = reinterpret_cast<TimerCommand*>(m_end);
            h->m_commandAndMonitor = name;
            h->setTime();
            m_end = reinterpret_cast<char*>(h + 1);
        }
    }

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
};

class hkbScriptGenerator
{
public:
    virtual void activate(const hkbContext& context);

    void beginMonitor(const char* name)
    {
        hkMonitorStream::TimerCommandWithData* h = reinterpret_cast<hkMonitorStream::TimerCommandWithData*>(
            hkMonitorStream::getInstance().m_end);
        h->m_commandAndMonitor = name;
        uint64_t state = *reinterpret_cast<uint64_t*>(reinterpret_cast<char*>(this) + 0x38);
        h->m_data = reinterpret_cast<void*>(state & ~1ui64);
        uint32_t stamp = static_cast<uint32_t>(__rdtsc());
        unsigned long index = DAT_145b02f18;
        h += 1;
        (h - 1)->m_time0 = stamp;
        void* tls = TlsGetValue(index);
        *reinterpret_cast<char**>(reinterpret_cast<char*>(tls) + 8) = reinterpret_cast<char*>(h);
    }
};

// src: PC_PDB_2019 0x141fd3b10
void hkbScriptGenerator::activate(const hkbContext& context)
{
    hkMonitorStream& stream = hkMonitorStream::getInstance();
    if (stream.memoryAvailable())
    {
        hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(stream.m_end);
        h->m_commandAndMonitor = "TthkbScriptGenerator::activate";
        h->setTime();
        stream.m_end = reinterpret_cast<char*>(h + 1);
    }

    if (hkMonitorStream::getInstance().memoryAvailable())
    {
        beginMonitor(DAT_142e3d85c);
    }

    char* self = reinterpret_cast<char*>(this);
    uint64_t state = *reinterpret_cast<uint64_t*>(self + 0x38);
    unsigned int value = *reinterpret_cast<unsigned int*>(self + 0xb8);
    *reinterpret_cast<unsigned int*>(self + 0xb8) = FUN_141fd4340(
        state & ~1ui64, self + 0x90, value, context, 0ui64, 0ui64, 0.0f);

    hkMonitorStream::getInstance().endTimer(DAT_142c630d0);
    hkMonitorStream::getInstance().endTimer(DAT_142c630d0);
}
}   // namespace f4m_141fd3b10

// @f4 0x141fd3c70
namespace f4m_141fd3c70 {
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
class hkbEvent;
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
    virtual void deactivate(const hkbContext &);
};

// src: PC_PDB_2019 0x141fd3c70
void hkbScriptGenerator::deactivate(const hkbContext &context) {
    hkMonitorStream::getInstance().timer("TthkbScriptGenerator::deactivate");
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
    m_refOnDeactivate = FUN_141fd4340(m_name.cString(), m_onDeactivateScript, m_refOnDeactivate, context, 0, 0, 0.0f);
    hkbLuaBase::LuaOptions options(&context);
    options.m_internalData = 0x7344ee80;
    options.m_script = m_onActivateScript.cString();
    options.m_refId = m_refOnActivate;
    m_refOnActivate = hkbLuaBase::unloadScript(&options);
    options.m_script = m_onPreUpdateScript.cString();
    options.m_refId = m_refOnPreUpdate;
    m_refOnPreUpdate = hkbLuaBase::unloadScript(&options);
    options.m_script = m_onGenerateScript.cString();
    options.m_refId = m_refOnGenerate;
    m_refOnGenerate = hkbLuaBase::unloadScript(&options);
    options.m_script = m_onHandleEventScript.cString();
    options.m_refId = m_refOnHandleEvent;
    m_refOnHandleEvent = hkbLuaBase::unloadScript(&options);
    options.m_script = m_onDeactivateScript.cString();
    options.m_refId = m_refOnDeactivate;
    m_refOnDeactivate = hkbLuaBase::unloadScript(&options);
    hkMonitorStream::getInstance().timer(DAT_142c630d0);
    hkMonitorStream::getInstance().timer(DAT_142c630d0);
}
}   // namespace f4m_141fd3c70

// @f4 0x141fd3ec0
namespace f4m_141fd3ec0 {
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
    virtual void handleEvent(const hkbContext &, hkbEvent);
};

// src: PC_PDB_2019 0x141fd3ec0
void hkbScriptGenerator::handleEvent(const hkbContext &context, hkbEvent e) {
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
    m_refOnHandleEvent = FUN_141fd4340(m_name.cString(), m_onHandleEventScript, m_refOnHandleEvent, context, 0, &e, 0.0f);
    hkMonitorStream::getInstance().timer(DAT_142c630d0);
    hkMonitorStream::getInstance().timer(DAT_142c630d0);
}
}   // namespace f4m_141fd3ec0
