// src/f4staging/f4blk_141730000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "havok_base.h"

// @f4 0x14173b170
namespace f4m_14173b170 {
extern void* (__stdcall *DAT_142c175d0)(unsigned long index);   // TlsGetValue import slot

extern unsigned long DAT_145b02960;     // hkMemoryRouter::s_memoryRouter (TLS index)

// src: Havok SDK (hkMemoryAllocator virtual order)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);     // 0x10
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)DAT_142c175d0(DAT_145b02960); }
    hkMemoryAllocator& heap() { return *m_heap; }

    char pad00[0x58];
    hkMemoryAllocator* m_heap;          // 0x58
};

class hkbNode;
class hkbBehaviorGraph;
class hkbNodeInfo;
class hkbNodeInternalStateInfo;

template <class K, class V, class A> class hkPointerMap;
struct hkContainerHeapAllocator;

class hkbCharacter
{
public:
    char pad00[0x80];
    hkbBehaviorGraph* m_behaviorGraph;      // 0x80
};

class hkbContext
{
public:
    hkbCharacter* m_character;              // 0x00
    hkbBehaviorGraph* m_rootBehavior;       // 0x08
    hkbBehaviorGraph* m_behavior;           // 0x10
};

class hkbListener
{
public:
    virtual void v0();
    virtual void v1();
    virtual void OnBehaviorActivated(const hkbContext& context, hkbBehaviorGraph* graph);   // 0x10
};
extern hkbListener* DAT_145b072d8;

template <class T>
struct hkArrayOfPointers
{
    hkArrayOfPointers() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000u) {}

    // HK_DECLARE_CLASS_ALLOCATOR: allocates from the thread's Havok heap.
    static void* operator new(size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)nbytes); }

    T** m_data;
    int m_size;
    uint32_t m_capacityAndFlags;
};

class hkbGenerator_stand_in
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    char pad08[0x30 - 0x8];
    void* m_nodeTemplate;                   // 0x30
    char pad38[0xc0 - 0x38];
};

template <class T>
class hkRefPtr
{
public:
    operator T*() const { return m_pntr; }
    T* val() const { return m_pntr; }
    T* m_pntr;
};

struct hkBool
{
    hkBool& operator=(bool b) { m_bool = b ? 1 : 0; return *this; }
    char m_bool;
};

class hkbBehaviorGraph : public hkbGenerator_stand_in
{
public:
    virtual void activate(const hkbContext& context);

    void initVariablesBeforeActivate();
private:
    void updateSyncOnActiveNodes(const hkbContext& context);
    void initCachedIdMaps(hkbCharacter& character, hkbBehaviorGraph& root);
    void addRootNodeReference(const hkbContext& context, hkbNode* node);
    void updateActiveNodes(const hkbContext& context, hkPointerMap<short, const hkbNodeInternalStateInfo*, hkContainerHeapAllocator>* map);
public:

    hkRefPtr<hkbNode> m_rootGenerator;      // 0xc0
    void* m_data;                           // 0xc8
    char padd0[0xe0 - 0xd0];
    hkArrayOfPointers<hkbNodeInfo>* m_activeNodes;  // 0xe0
    char pade8[0x1aa - 0xe8];
    hkBool m_isActive;                      // 0x1aa
};

// src: PC_PDB_2019 0x14173b170
void hkbBehaviorGraph::activate(const hkbContext& context)
{
    hkbBehaviorGraph* root = context.m_rootBehavior;
    if (!root)
        root = context.m_character->m_behaviorGraph;
    initCachedIdMaps(*context.m_character, *root);
    if (context.m_behavior == 0)
    {
        if (m_data)
            initVariablesBeforeActivate();
        hkArrayOfPointers<hkbNodeInfo>* activeNodes = new hkArrayOfPointers<hkbNodeInfo>();
        m_activeNodes = activeNodes;
        m_isActive = true;
        addRootNodeReference(context, m_rootGenerator);
        updateActiveNodes(context, 0);
        updateSyncOnActiveNodes(context);
    }
    else if (m_nodeTemplate)
    {
        if (DAT_145b072d8)
            DAT_145b072d8->OnBehaviorActivated(context, this);
    }
}
}   // namespace f4m_14173b170

// @f4 0x14173b980
namespace f4m_14173b980 {
struct CheckData_14173b980 {
    uint64_t unk00;    
    uint64_t unk08;    
    uint64_t unk10;    
};

struct ValueData_14173b980 {
    uint32_t unk00;    
    uint64_t unk08;    
    uint64_t unk10;    
};

void FUN_141740140(void* context, CheckData_14173b980* check, ValueData_14173b980* data);

void FUN_14173b980(void* context, CheckData_14173b980* check, ValueData_14173b980* source)
{
    if (check->unk10 != 0)
        return;

    ValueData_14173b980 data;
    data.unk00 = source->unk00;
    data.unk08 = source->unk08;
    data.unk10 = source->unk10;
    FUN_141740140(context, check, &data);
}
}   // namespace f4m_14173b980

// @f4 0x14173b9c0
namespace f4m_14173b9c0 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void v1();
    virtual void v2();
    virtual void deleteThisReferencedObject() const;   // 18
    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long lOld, lNew;
            do {
                lOld = m_refCountWord;
                lNew = (((lOld - 1) ^ lOld) & 0xffff) ^ lOld;
            } while (_InterlockedCompareExchange(&m_refCountWord, lNew, lOld) != lOld);
            if (static_cast<uint16_t>(lNew) == 0)
                deleteThisReferencedObject();
        }
    }
    union {
        mutable volatile long m_refCountWord;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };
};
template <class T>
class hkRefPtr {
public:
    __forceinline hkRefPtr& operator=(T* p) {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = p;
        return *this;
    }
    operator T*() const { return m_pntr; }
    T* m_pntr;
};
class hkbContext {
public:
    uint64_t unk00;
    uint64_t unk08;
    mutable void* m_behavior;   // 10
};
class hkbNode : public hkReferencedObject {
public:
    virtual void deactivate(const hkbContext& context);
};
class hkbGenerator : public hkbNode {
};
class hkbVariableValueSet : public hkReferencedObject {};
class hkbBehaviorGraphListener {
public:
    virtual void VUnk000();
    virtual void VUnk001();
    virtual void VUnk002();
    virtual void deactivated(const hkbContext& context, class hkbBehaviorGraph* graph);
};
extern hkbBehaviorGraphListener* DAT_145b072d8;

class hkbBehaviorGraph : public hkbGenerator {
public:
    enum VariableMode { VARIABLE_MODE_DISCARD_WHEN_INACTIVE = 0, VARIABLE_MODE_MAINTAIN_VALUES_WHEN_INACTIVE = 1 };
    virtual void deactivate(const hkbContext& context);
    hkbNode* getNodeClone(hkbNode* nodeTemplate) const;
private:
    void removeRootNodeReference(const hkbContext& context, hkbNode* rootNode);
    void deleteOnDeactivate();
public:
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void* m_activeListener;                       // 30
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    signed char m_variableMode;                   // 88
    uint8_t unk89;
    uint16_t unk8a;
    uint32_t unk8c;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    hkRefPtr<hkbGenerator> m_rootGenerator;       // c0
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    hkRefPtr<hkbVariableValueSet> m_variableValueSet;   // 110
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    int m_numActive180;                           // 180
    int unk184;
    uint64_t unk188;
    int m_numActive190;                           // 190
    int unk194;
    uint64_t unk198;
    int m_numActive1a0;                           // 1a0
    int unk1a4;
    uint16_t unk1a8;
    bool m_isActive;                              // 1aa
};

// src: PC_PDB_2019 0x14173b9c0
void hkbBehaviorGraph::deactivate(const hkbContext& context) {
    if (!context.m_behavior) {
        removeRootNodeReference(context, getNodeClone(m_rootGenerator));
        m_isActive = false;
        deleteOnDeactivate();
        if (m_variableMode == VARIABLE_MODE_DISCARD_WHEN_INACTIVE && m_variableValueSet)
            m_variableValueSet = 0;
        context.m_behavior = 0;
    } else if (m_activeListener && DAT_145b072d8) {
        DAT_145b072d8->deactivated(context, this);
    }
    m_numActive180 = 0;
    m_numActive1a0 = 0;
    m_numActive190 = 0;
}
}   // namespace f4m_14173b9c0

// @f4 0x14173bab0
namespace f4m_14173bab0 {
extern "C" {
extern void* DAT_14382a4d0;
void __fastcall FUN_1414d7140(void* result, void* alloc, void* arr, int reqCap, int elemSize);
}

struct ChildInfo_14173bab0 {
    void* m_node;
    void* m_propertyBag;
    uint16_t m_flags;
    uint8_t m_syncToParent;
    uint8_t m_ignoreEvents;
    uint32_t pad14;
    ChildInfo_14173bab0() : m_node(0), m_propertyBag(0), m_flags(0), m_syncToParent(0), m_ignoreEvents(0) {}
};

__forceinline void construct_14173bab0(ChildInfo_14173bab0* p, int n) {
    for (int i = 0; i < n; ++i) {
        new (&p[i]) ChildInfo_14173bab0();
    }
}

struct ChildInfoArray_14173bab0 {
    ChildInfo_14173bab0* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline void setSize(int n) {
        int cap = m_capacityAndFlags & 0x3fffffff;
        if (cap < n) {
            int cap2 = cap + cap;
            int newCap = (cap2 > n) ? cap2 : n;
            int res;
            FUN_1414d7140(&res, &DAT_14382a4d0, this, newCap, (int)sizeof(ChildInfo_14173bab0));
        }
        construct_14173bab0(m_data + m_size, n - m_size);
        m_size = n;
    }
};

struct ChildrenInfo_14173bab0 {
    ChildInfoArray_14173bab0* m_childInfos;
};

struct Node_14173bab0 {
    uint8_t pad00[0xc0];
    void* m_rootGenerator;

    void getChildren(int flags, ChildrenInfo_14173bab0& childrenInfo);
};

// Populates the child info list with the behavior graph's root generator.
// src: PC_PDB_2019 0x14173bab0
void Node_14173bab0::getChildren(int flags, ChildrenInfo_14173bab0& childrenInfo) {
    childrenInfo.m_childInfos->setSize(1);
    childrenInfo.m_childInfos->m_data[0].m_node = m_rootGenerator;
    if (flags & 1) {
        childrenInfo.m_childInfos->m_data[0].m_syncToParent = 1;
    }
}
}   // namespace f4m_14173bab0

// @f4 0x14173bb90
namespace f4m_14173bb90 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x58];
    Object2* m58; // +0x58
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1(int);
};

struct Object3
{
    uint8_t pad0[0x30];
    void* m30; // +0x30
};

struct Object4
{
    virtual void vf0();
    virtual void vf1(void*, void*, void*);
};

extern Object4* DAT_145b072d8;
extern int DAT_145b02960;
void* FUN_14173a500(void*, void*);
extern "C" __declspec(dllimport) Object* __stdcall TlsGetValue(int, void*);

void* FUN_14173bb90(Object3* apArg1, void* apArg2)
{
    Object* result = (Object*)(TlsGetValue(DAT_145b02960, apArg2));
    void* result2 = result->m58->vf1(0x1b0);
    void* value5;
    if (result2 != 0)
    {
        void* result3 = FUN_14173a500(result2, apArg1);
        value5 = result3;
    }
    else
    {
        value5 = 0;
    }
    if ((apArg1->m30 != 0 && value5 != 0) && DAT_145b072d8 != 0)
    {
        DAT_145b072d8->vf1(apArg2, apArg1, value5);
    }
    return value5;
}
}   // namespace f4m_14173bb90

// @f4 0x14173bc20
namespace f4m_14173bc20 {
void FUN_14188b200(void* a, void* b);

void FUN_14173bc20(void* unused1, void* unused2, void** slot, void* value)
{
    void* current = *slot;
    if (value != current)
        FUN_14188b200(current, value);
}
}   // namespace f4m_14173bc20

// @f4 0x14173bc40
namespace f4m_14173bc40 {
// src: PC_PDB_2019 (hkbBehaviorGraph), 432 bytes
class hkbBehaviorGraph {
public:
    virtual bool canRecycleOutput() const;
};

// The graph recycles every output it produces.
// src: PC_PDB_2019 0x14173bc40
bool hkbBehaviorGraph::canRecycleOutput() const
{
    return true;
}
}   // namespace f4m_14173bc40

// @f4 0x14173bc50
namespace f4m_14173bc50 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Object;
struct Object2;
struct hkbBehaviorGraph;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    Object2* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x80];
    void* m80; // +0x80
};

struct hkbBehaviorGraph
{
    void updateSync(Object* context);
    uint8_t pad0[0x78];
    Object7* m78; // +0x78
    uint8_t pad80[0x40];
    void* mc0; // +0xc0
};

struct Object4
{
    uint8_t pad0[0x78];
    void* m78; // +0x78
};

struct Object5
{
    uint8_t pad0[0x58];
    Object6* m58; // +0x58
};

struct Object6
{
    virtual void vf0();
    virtual void* vf1(int);
};

struct Object7
{
    uint8_t pad0[0x8e];
    unsigned char m8e; // +0x8e
};

extern int DAT_145b02960;
void* FUN_1416550a0(void*, void*, int);
Object4* FUN_14173d880(void*, void*);
void* FUN_1418bba60(void*);
extern "C" __declspec(dllimport) Object5* __stdcall TlsGetValue(int);

// src: PC_PDB_2019 0x14173bc50
void hkbBehaviorGraph::updateSync(Object* context)
{
    void* value = context->m8;
    if (context->m8 == 0)
    {
        value = context->m0->m80;
    }
    Object4* result = (Object4*)(FUN_14173d880(value, this->mc0));
    void* value8 = result->m78;
    if (this->m78 == 0)
    {
        void* value3 = result->m78;
        Object5* result2 = (Object5*)TlsGetValue(DAT_145b02960);
        void* result3 = result2->m58->vf1(0xa8);
        void* value7 = result3;
        if (result3 != 0)
        {
            void* result4 = FUN_1418bba60(result3);
            value7 = result4;
        }
        this->m78 = (Object7*)value7;
        value8 = value3;
    }
    Object7* value9 = this->m78;
    FUN_1416550a0(this->m78, value8, 0xa8);
    value9->m8e = 0;
}
}   // namespace f4m_14173bc50

// @f4 0x14173bfa0
namespace f4m_14173bfa0 {
class hkbNode;
class hkbBehaviorGraph_73bfa0;
class hkContainerTempAllocator;

struct NodeBehaviorPair
{
    hkbNode* node;
    void* behavior;
};

template <class T, class A>
struct hkArrayLocal
{
    T* data;
    int size;
    int capacityAndFlags;
};

void FUN_1418821c0(hkbNode* root, const hkbBehaviorGraph_73bfa0* graph, int includeRoot,
                   hkArrayLocal<NodeBehaviorPair, hkContainerTempAllocator>& nodes);

extern unsigned char DAT_14382a4c8[];

class hkbBehaviorGraph_73bfa0
{
public:
    uint8_t pad08[0xc0];
    hkbNode* m_rootGeneratorClone;
    uint8_t padc8[0x3d8];

    // src: PC_PDB_2019 0x14173bfa0
    void setToCloneStateDefault();
};

// src: PC_PDB_2019 0x14173bfa0
void hkbBehaviorGraph_73bfa0::setToCloneStateDefault()
{
    hkArrayLocal<NodeBehaviorPair, hkContainerTempAllocator> nodeInfo;
    nodeInfo.data = 0;
    nodeInfo.size = 0;
    nodeInfo.capacityAndFlags = 0x80000000;

    FUN_1418821c0(m_rootGeneratorClone, this, 0, nodeInfo);

    int64_t count = nodeInfo.size;
    if (count > 0)
    {
        int index = 0;
        do
        {
            index += 0x10;
            hkbNode* node = *reinterpret_cast<hkbNode**>(reinterpret_cast<uint8_t*>(nodeInfo.data) + index - 0x10);
            reinterpret_cast<uint8_t*>(node)[0x42] = 0;
            --count;
        } while (count != 0);
    }

    int capacityAndFlags = nodeInfo.capacityAndFlags;
    nodeInfo.size = 0;
    if (capacityAndFlags >= 0)
    {
        reinterpret_cast<hkMemoryAllocator*>(DAT_14382a4c8)->bufFree(nodeInfo.data, (capacityAndFlags & 0x3fffffff) * 16);
    }
}
}   // namespace f4m_14173bfa0
