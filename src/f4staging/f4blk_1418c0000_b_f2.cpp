// src/f4staging/f4blk_1418c0000_b_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1418cba00
namespace f4m_1418cba00 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02f18;
extern const char DAT_142c630d0[];
struct TimerRecord {
    const char* name;
    unsigned ticks;
};
struct Monitor {
    void* start;
    char* end;
    void* capacity;
    char* limit;
    void timer(const char* name) { timerAt(name,end,limit); }
    void timerAt(const char* name, char* cursor, char* cap) {
        TimerRecord* command = reinterpret_cast<TimerRecord*>(cursor);
        if (cursor < cap) {
            command->name = name;
            command->ticks = static_cast<unsigned>(__rdtsc());
            end = reinterpret_cast<char*>(command + 1);
        }
    }
};

class hkbContext;
class hkbGeneratorSyncInfo {
public:
    hkbGeneratorSyncInfo() throw();
    static void* operator new(size_t n) throw() {
        return hkMemoryRouter::getInstance().heap().blockAlloc(int(n));
    }
    char m_syncPoints[0x80];
    float m_duration;
    float m_localTime;
    float m_playbackSpeed;
    char m_rest[0x1c];
};
class hkbNode;
class hkbBehaviorGraph {
public:
    void requestUpdateActiveNodes(const hkbContext&,hkbNode*,bool);
};
class hkbCharacter { public: char state[128]; hkbBehaviorGraph* m_behaviorGraph; };
class hkbContext {
public:
    hkbCharacter* m_character;
    hkbBehaviorGraph* m_rootBehavior;
    hkbBehaviorGraph* getRootBehavior() const {
        return m_rootBehavior ? m_rootBehavior : m_character->m_behaviorGraph;
    }
};
class hkbNode { public: virtual void update(const hkbContext&, float); };
class hkbBlenderGenerator : public hkbNode {
public:
    char nodeData[0x70];
    hkbGeneratorSyncInfo* m_syncInfo;
    virtual void update(const hkbContext&, float);
private:
    bool updateChildrenActiveFlags();
};

// src: PC_PDB_2019 0x1418cba00
void hkbBlenderGenerator::update(const hkbContext& context, float timestep)
{
    static_cast<Monitor*>(TlsGetValue(DAT_145b02f18))->timer("TthkbBlenderGenerator::update");
    if (!m_syncInfo)
    {
        m_syncInfo = new hkbGeneratorSyncInfo();
    }
    hkbGeneratorSyncInfo& sync = *m_syncInfo;
    sync.m_localTime += timestep;
    if (sync.m_duration != 0.0f && sync.m_localTime > sync.m_duration)
    {
        sync.m_localTime -= static_cast<float>(static_cast<int>(sync.m_localTime / sync.m_duration)) * sync.m_duration;
    }
    if (updateChildrenActiveFlags())
    {
        context.getRootBehavior()->requestUpdateActiveNodes(context, this, true);
    }
    static_cast<Monitor*>(TlsGetValue(DAT_145b02f18))->timer(DAT_142c630d0);
}
}   // namespace f4m_1418cba00

// @f4 0x1418cbdc0
namespace f4m_1418cbdc0 {
extern const char DAT_142dd05a0[];      // non-parametric blend weight message

class hkStringPtr
{
public:
    hkStringPtr& operator=(const char* string);
    const char* m_stringAndFlag;
};

class hkbCharacter;

class hkbGenerator
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual bool isValid(const hkbCharacter* character, hkStringPtr& errorString) const;
    char pad08[0x88 - 8];
};

class hkbBlenderGeneratorChild
{
public:
    char pad00[0x30];
    void* m_generator;                  // 0x30
    char pad38[8];
    float m_weight;                     // 0x40
    float m_worldFromModelWeight;       // 0x44
};

class hkbBlenderGenerator : public hkbGenerator
{
public:
    virtual bool isValid(const hkbCharacter* character, hkStringPtr& errorString) const;

    char pad88[0x9a - 0x88];
    short m_flags;                      // 0x9a
    char pad9c[0xa0 - 0x9c];
    hkbBlenderGeneratorChild** m_childrenData;      // 0xa0
    int m_childrenSize;                 // 0xa8
};

// src: PC_PDB_2019 0x1418cbdc0
bool hkbBlenderGenerator::isValid(const hkbCharacter* character, hkStringPtr& errorString) const
{
    if (m_childrenSize == 0) {
        errorString = "A blender must have at least one child.";
        return false;
    }
    for (int i = 0; i < m_childrenSize; ++i) {
        hkbBlenderGeneratorChild* child = m_childrenData[i];
        if (!child || !child->m_generator) {
            errorString = "One of the children is unspecified";
            return false;
        }
        if (child->m_worldFromModelWeight < 0.0f || child->m_worldFromModelWeight > 1.0f) {
            errorString = "Motion weight needs to be between 0 and 1.0";
            return false;
        }
        if (!(m_flags & 0x10)) {
            if (child->m_weight < 0.0f || child->m_weight > 1.0f) {
                errorString = DAT_142dd05a0;
                return false;
            }
        }
    }
    return true;
}
}   // namespace f4m_1418cbdc0

// @f4 0x1418cbf40
namespace f4m_1418cbf40 {
uint8_t FUN_1418cbf40(int64_t argument1)
{
  if ((*(int *)(argument1 + 0xd4) == 1) && (*(float *)(argument1 + 0x88) == 0.0)) {
    return 1;
  }
  return 0;
}
}   // namespace f4m_1418cbf40
