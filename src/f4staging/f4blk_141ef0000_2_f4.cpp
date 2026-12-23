// src/f4staging/f4blk_141ef0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x141ef21e0
#pragma push_macro("HK_FORCE_INLINE")
namespace f4m_141ef21e0 {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (blockAlloc is slot 1)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
};
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long DAT_145b02960;
// The allocators of one thread.  src: modding community (Buffout 4 PDB)
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960)); }
    hkMemoryAllocator& heap() { return *m_heap; }
    // The stack, temp and solver allocators before the heap.  src: reasoned
    uint8_t pad00[0x58];
    hkMemoryAllocator* m_heap;
};

// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject {
public:
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject();
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject();

    // Havok objects come from the thread's heap.  src: reasoned
    void* operator new(size_t numBytes) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)numBytes); }

    // Adds one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    HK_FORCE_INLINE void addReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }
    // Drops one reference.  src: reasoned
    HK_FORCE_INLINE void removeReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((newValue & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSize;
        };
    };
};

// A counted reference to a Havok object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkRefPtr {
public:
    hkRefPtr() : m_pntr(0) {}
    HK_FORCE_INLINE hkRefPtr& operator=(T* e)
    {
        if (e)
            e->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = e;
        return *this;
    }
    HK_FORCE_INLINE hkRefPtr& operator=(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = rp.m_pntr;
        return *this;
    }
    HK_FORCE_INLINE void setAndDontIncrementRefCount(T* e)
    {
        if (m_pntr && m_pntr != e)
            m_pntr->removeReference();
        m_pntr = e;
    }
    T* val() const { return m_pntr; }
    T* operator->() const { return m_pntr; }
    operator T*() const { return m_pntr; }
    T* m_pntr;
};

class hkbVariableBindingSet : public hkReferencedObject {
};
// An object whose properties can be bound to behavior variables.  src: modding community (Buffout 4 PDB)
class hkbBindable : public hkReferencedObject {
public:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;  // +10
    uint8_t m_cachedBindables[0x10];                       // +18
    bool m_areBindablesCached;                             // +28
    bool m_hasEnableChanges;                               // +29
};
// A node of a behavior graph.  src: modding community (Buffout 4 PDB)
class hkbNode : public hkbBindable {
protected:
    // src: PC_PDB_2019 (bound name)
    hkbNode(const hkbNode& other);
public:
    uint64_t m_userData;    // +30
    const char* m_name;     // +38
    uint8_t pad40[0x10];
};
// A node that changes the pose or the character.  src: modding community (Buffout 4 PDB)
class hkbModifier : public hkbNode {
protected:
    hkbModifier(const hkbModifier& other) : hkbNode(other), m_enable(other.m_enable) {}
public:
    bool m_enable;          // +50
};
// A list of bones.  src: modding community (Buffout 4 PDB)
class hkbBoneIndexArray : public hkbBindable {
public:
    // src: PC_PDB_2019 (bound name)
    hkbBoneIndexArray(const hkbBoneIndexArray& other);
    uint8_t m_boneIndices[0x10];
};
// The gains of the keyframed-ragdoll controller.  src: PC_PDB_2019 (struct name); layout src: reasoned
// Havok's four-float vector.  src: modding community (Buffout 4 PDB)
class hkVector4f {
public:
    __m128 m_quad;
};
struct hkbRigidBodyRagdollControlData {
    hkVector4f m_keyFrameHierarchyControlData[3];
    float m_durationToBlend;
};

// Drives the ragdoll's rigid bodies towards the animation.  src: PC_PDB_2019 (class name, field names and types)
class hkbRigidBodyRagdollControlsModifier : public hkbModifier {
public:
    // src: PC_PDB_2019 0x141ef21e0
    hkbRigidBodyRagdollControlsModifier(const hkbRigidBodyRagdollControlsModifier& mod);

    hkbRigidBodyRagdollControlData m_controlData;  // +60
    hkRefPtr<hkbBoneIndexArray> m_bones;           // +A0
    float m_animationBlendFraction;                // +A8
};

// Copies the modifier; bones with bindings get their own copy.  src: PC_PDB_2019 0x141ef21e0
hkbRigidBodyRagdollControlsModifier::hkbRigidBodyRagdollControlsModifier(const hkbRigidBodyRagdollControlsModifier& mod) :
    hkbModifier(mod), m_controlData(mod.m_controlData), m_animationBlendFraction(mod.m_animationBlendFraction)
{
    m_userData |= 1;
    if (mod.m_bones) {
        if (!mod.m_bones->m_variableBindingSet)
            m_bones = mod.m_bones;
        else
            m_bones.setAndDontIncrementRefCount(new hkbBoneIndexArray(*mod.m_bones));
    }
}
}   // namespace f4m_141ef21e0
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141ef2b70
namespace f4m_141ef2b70 {
// src: PC_PDB_2019 (class name)
class hkBaseObject {
public:
    virtual ~hkBaseObject();
};

// src: PC_PDB_2019 (class name)
class hkReferencedObject : public hkBaseObject {
public:
    // Size of the object in the upper half; zero marks an object that is not reference counted.
    uint16_t getMemorySizeAndFlags() const { return static_cast<uint16_t>(m_memSizeAndRefCount >> 16); }

    void addReference() const
    {
        if (getMemorySizeAndFlags() != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = (oldValue & 0xffff0000) | ((oldValue + 1) & 0xffff);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    mutable long m_memSizeAndRefCount;
};

// src: PC_PDB_2019 (class name)
template <class T>
class hkRefPtr {
public:
    hkRefPtr(const hkRefPtr& other)
    {
        if (other.m_pntr) {
            other.m_pntr->addReference();
        }
        m_pntr = other.m_pntr;
    }

    T* m_pntr;
};

// src: PC_PDB_2019 (class name)
class hkStringPtr {
public:
    // src: PC_PDB_2019 (symbol ??0hkStringPtr@@QEAA@AEBV0@@Z)
    hkStringPtr(const hkStringPtr& other);

    const char* m_stringAndFlag;  // src: Havok
};

// src: PC_PDB_2019 (class name)
class hkbNode : public hkReferencedObject {
protected:
    hkbNode(const hkbNode& other);

public:
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
};

// src: PC_PDB_2019 (class name)
class hkbGeneratorPartitionInfo {
public:
    hkbGeneratorPartitionInfo();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

// src: PC_PDB_2019 (class name)
class hkbGeneratorSyncInfo;

// src: PC_PDB_2019 (class name)
class hkbGenerator : public hkbNode {
public:
    hkbGenerator(const hkbGenerator& other) : hkbNode(other), m_syncInfo(0) {}

    hkbGeneratorPartitionInfo m_partitionInfo;  // 50 // src: Havok
    hkbGeneratorSyncInfo* m_syncInfo;           // 78 // src: Havok
    uint64_t unk80;
};

// src: PC_PDB_2019 (class name)
class hkbScriptGenerator : public hkbGenerator {
public:
    hkbScriptGenerator(const hkbScriptGenerator& other);

    hkRefPtr<hkbGenerator> m_child;    // 88 // src: reasoned name
    hkStringPtr m_onActivateScript;    // 90 // src: reasoned name
    hkStringPtr m_onPreUpdateScript;   // 98 // src: reasoned name
    hkStringPtr m_onGenerateScript;    // a0 // src: reasoned name
    hkStringPtr m_onHandleEventScript; // a8 // src: reasoned name
    hkStringPtr m_onDeactivateScript;  // b0 // src: reasoned name
    int64_t m_state1;                  // b8 // src: reasoned name
    int64_t m_state2;                  // c0 // src: reasoned name
    int32_t m_state3;                  // c8 // src: reasoned name
    int32_t m_state4;                  // cc // src: reasoned name
};

// src: PC_PDB_2019 0x141ef2b70
hkbScriptGenerator::hkbScriptGenerator(const hkbScriptGenerator& other)
    : hkbGenerator(other),
      m_child(other.m_child),
      m_onActivateScript(other.m_onActivateScript),
      m_onPreUpdateScript(other.m_onPreUpdateScript),
      m_onGenerateScript(other.m_onGenerateScript),
      m_onHandleEventScript(other.m_onHandleEventScript),
      m_onDeactivateScript(other.m_onDeactivateScript),
      m_state1(-1),
      m_state2(-1),
      m_state3(-1),
      m_state4(0)
{
}
}   // namespace f4m_141ef2b70

// @f4 0x141ef2ca0
namespace f4m_141ef2ca0 {
class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;
};

class hkStringPtr
{
public:
    hkStringPtr(hkFinishLoadedObjectFlag flag);

private:
    const char* m_string;
};

class hkbNode
{
public:
    hkbNode(hkFinishLoadedObjectFlag flag);
    virtual ~hkbNode();

    unsigned char m_padding08_43[0x43 - 0x08];
    unsigned char m_flagsByte;
    unsigned char m_padding44_50[0x50 - 0x44];
};

class hkbGeneratorPartitionInfo
{
public:
    hkbGeneratorPartitionInfo();
    unsigned char m_storage[0x38];
};

class hkbGenerator : public hkbNode
{
public:
    hkbGenerator(hkFinishLoadedObjectFlag flag);

    hkbGeneratorPartitionInfo m_partitionInfo;
};

inline hkbGenerator::hkbGenerator(hkFinishLoadedObjectFlag flag)
    : hkbNode(flag)
{
}

class hkbScriptGenerator : public hkbGenerator
{
public:
    hkbScriptGenerator(hkFinishLoadedObjectFlag flag);

    unsigned char m_padding88_90[0x90 - 0x88];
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
};

// src: PC_PDB_2019 0x141ef2ca0
hkbScriptGenerator::hkbScriptGenerator(hkFinishLoadedObjectFlag flag)
    : hkbGenerator(flag),
      m_onActivateScript(flag),
      m_onPreUpdateScript(flag),
      m_onGenerateScript(flag),
      m_onHandleEventScript(flag),
      m_onDeactivateScript(flag)
{
    m_refOnActivate = -1;
    m_refOnPreUpdate = -1;
    m_refOnGenerate = -1;
    m_refOnHandleEvent = -1;
    m_refOnDeactivate = -1;
    m_timeStep = 0.0f;

    if (flag.m_finishing)
        m_flagsByte = 9;
}
}   // namespace f4m_141ef2ca0

// @f4 0x141ef2f90
namespace f4m_141ef2f90 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};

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
    ~hkRefPtr() {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }
    T* m_pntr;
};

class hkStringPtr { public: ~hkStringPtr(); const char* m_stringAndFlag; };
class hkbGenerator { public: virtual ~hkbGenerator(); uint8_t m_base[0x80]; };
class __declspec(novtable) hkbScriptGenerator : public hkbGenerator {
public:
    virtual ~hkbScriptGenerator();
    hkRefPtr<hkReferencedObject> m_child;   // 88
    hkStringPtr m_onActivateScript;          // 90
    hkStringPtr m_onPreUpdateScript;         // 98
    hkStringPtr m_onGenerateScript;          // a0
    hkStringPtr m_onHandleEventScript;       // a8
    hkStringPtr m_onDeactivateScript;        // b0
};

// src: PC_PDB_2019 0x141ef2f90
hkbScriptGenerator::~hkbScriptGenerator() {
}
}   // namespace f4m_141ef2f90
