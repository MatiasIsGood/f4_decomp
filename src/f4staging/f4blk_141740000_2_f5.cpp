// src/f4staging/f4blk_141740000_2_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "havok_base.h"
#include <new>

// @f4 0x1417422c0
namespace f4m_1417422c0 {
class hkbContext;
struct hkbNode;
struct hkbNodeInfo;
struct hkbGeneratorSyncInfo;

struct hkbNodeChildInfo
{
    hkbNode* m_node;
    hkbNode* m_nodeClone;
    char pad[0x18 - 0x10];
};

struct hkNodeChildren
{
    hkbNodeChildInfo* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct NodeFlags
{
    signed char m_storage;

    __forceinline void orWith(signed char mask) { m_storage |= mask; }
};

struct hkbNodeInfo
{
    hkbNode* m_nodeTemplate;
    hkbNode* m_nodeClone;
    char pad0[0x28 - 0x10];
    hkNodeChildren m_activeChildren;
    char pad1[0x3c - 0x38];
    NodeFlags m_flags;
};

struct hkbGeneratorSyncInfo
{
    char m_syncPoints[0x80];
    float m_duration;            // 0x80
    float m_localTime;           // 0x84
    char pad0[0xa0 - 0x88];
    float m_activeFraction;      // 0xa0
    char pad1[0xa8 - 0xa4];

    hkbGeneratorSyncInfo();
};

extern "C" bool FUN_1418bbc50(hkbGeneratorSyncInfo* self, const hkbGeneratorSyncInfo& other, bool force);

struct hkbNode
{
    virtual void firstVirtual() = 0;                                              // 00
    virtual void secondVirtual() = 0;                                             // 08
    virtual const void* getClassType() const = 0;                                 // 10
    virtual void deleteThisReferencedObject() const = 0;                          // 18
    virtual void collectBindables(void*) = 0;                                     // 20
    virtual unsigned copyVariablesToMembers(void*, void*, bool) = 0;              // 28
    virtual void copyVariableToEnable(void*, void*) = 0;                          // 30
    virtual void activate(const hkbContext&) = 0;                                 // 38
    virtual void update(const hkbContext&, float) = 0;                            // 40
    virtual void handleEvent(const hkbContext&, const void*) = 0;                 // 48
    virtual void deactivate(const hkbContext&) = 0;                               // 50
    virtual int getMaxNumChildren(int) = 0;                                       // 58
    virtual void getChildren(int, void*) = 0;                                     // 60
    virtual bool isValid(const void*, void*) = 0;                                 // 68
    virtual void precompute(const hkbContext&) = 0;                               // 70
    virtual hkbNode* cloneNode(void*) = 0;                                        // 78
    virtual void* createInternalState() = 0;                                      // 80
    virtual void getInternalState(void*) = 0;                                     // 88
    virtual void getInternalStateUser(const void*, void*) = 0;                    // 90
    virtual void setInternalState(const void*) = 0;                               // 98
    virtual void setInternalStateUser(const hkbContext*, const void*, void*) = 0; // a0
    virtual void getActiveEvents(void*) = 0;                                      // a8
    virtual void getActiveVariablesSpecial(void*) = 0;                            // b0
    virtual void generate(const hkbContext&, const void**, void*, float) = 0;     // b8
    virtual bool canRecycleOutput() = 0;                                          // c0
    virtual void updateSync(const hkbContext&) = 0;                               // c8
    virtual void setLocalTime(const hkbContext& context, float localTime) = 0;    // d0

    char pad0[0x43 - 0x08];
    unsigned char m_type;                        // 0x43
    char pad1[0x48 - 0x44];
    hkbNodeInfo* m_nodeInfo;                     // 0x48
    char pad2[0x78 - 0x50];
    hkbGeneratorSyncInfo* m_syncInfo;            // 0x78
};

class hkbBehaviorGraph
{
private:
    void setActiveGeneratorLocalTimeInternal(const hkbContext& context, hkbNodeInfo& nodeInfo, float localTime);
};

// src: PC_PDB_2019 0x1417422c0
void hkbBehaviorGraph::setActiveGeneratorLocalTimeInternal(
    const hkbContext& context, hkbNodeInfo& nodeInfo, float localTime)
{
    unsigned int flags = static_cast<unsigned int>(static_cast<int>(nodeInfo.m_flags.m_storage));
    if ((static_cast<unsigned char>(flags >> 5) & 1u) != 0)
        return;

    hkbNode* nodeClone = nodeInfo.m_nodeClone;
    if (nodeClone->m_syncInfo == nullptr)
    {
        void* memory = hkMemoryRouter::getInstance().heap().blockAlloc(0xa8);
        nodeClone->m_syncInfo = memory ? new (memory) hkbGeneratorSyncInfo() : nullptr;
    }
    hkbGeneratorSyncInfo* other = nodeClone->m_syncInfo;

    other->m_activeFraction = -1.0f;
    other->m_localTime = localTime;
    nodeInfo.m_flags.orWith(0x20);

    if (nodeInfo.m_activeChildren.m_size > 0 && other->m_duration != 0.0f)
    {
        __int64 remaining = nodeInfo.m_activeChildren.m_size;
        if (remaining > 0)
        {
            __int64 index = 0;
            do
            {
                if (static_cast<unsigned char>(nodeInfo.m_activeChildren.m_data[index].m_node->m_type - 1) <= 0x3e)
                {
                    hkbNode* childClone = nodeInfo.m_activeChildren.m_data[index].m_nodeClone;
                    if (childClone->m_syncInfo == nullptr)
                    {
                        void* memory = hkMemoryRouter::getInstance().heap().blockAlloc(0xa8);
                        childClone->m_syncInfo = memory ? new (memory) hkbGeneratorSyncInfo() : nullptr;
                    }
                    hkbGeneratorSyncInfo* childSync = childClone->m_syncInfo;
                    if (childSync->m_duration != 0.0f)
                    {
                        if (!FUN_1418bbc50(childSync, *other, true))
                            childSync->m_duration = 0.0f;
                        setActiveGeneratorLocalTimeInternal(context, *childClone->m_nodeInfo, childSync->m_localTime);
                    }
                }
                ++index;
            } while (--remaining != 0);
        }
    }
    nodeClone->setLocalTime(context, localTime);
}
}   // namespace f4m_1417422c0
