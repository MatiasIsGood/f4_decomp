// src/f4staging/f4blk_141ec0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>

// @f4 0x141ecaa70
namespace f4m_141ecaa70 {
class hkbContext;
class hkbBindable : public hkReferencedObject {
    class hkbVariableBindingSet* m_variableBindingSet;
    hkArray<hkbBindable*> m_cachedBindables;
    hkBool m_areBindablesCached, m_hasEnableChanged;
};
class hkbNode : public hkbBindable {
    hkUint64 m_userData;
    hkStringPtr m_name;
    hkUint16 m_id;
    hkInt8 m_cloneState;
    hkUint8 m_type;
    class hkbNodeInfo* m_nodeInfo;
protected:
    hkbNode(const hkbNode&);
};
class hkbModifier : public hkbNode {
    hkBool m_enable, m_padModifier[3];
protected:
    hkbModifier(const hkbModifier& mod) : hkbNode(mod), m_enable(mod.m_enable) {}
    virtual ~hkbModifier();
};

class hkbEventProperty {
public:
    int m_id;
    hkRefPtr<class hkbEventPayload> m_payload;
    hkbEventProperty() : m_id(-1) {}

};
class hkbEventPayload : public hkReferencedObject {};
class hkbAttachmentSetup : public hkReferencedObject {
    float m_blendInTime, m_moveAttacherFraction, m_gain, m_extrapolationTimeStep, m_fixUpGain;
    float m_maxLinearDistance, m_maxAngularDistance;
    signed char m_attachmentType;
public:
    hkbAttachmentSetup(const hkbAttachmentSetup&);
};
class hkbAttachmentModifier : public hkbModifier {
    hkbEventProperty m_sendToAttacherOnAttach, m_sendToAttacheeOnAttach, m_sendToAttacherOnDetach, m_sendToAttacheeOnDetach;
    hkRefPtr<hkbAttachmentSetup> m_attachmentSetup;
    class hkbHandle *m_attacherHandle, *m_attacheeHandle;
    int m_attacheeLayer;
    hkRefPtr<hkReferencedObject> m_attacheeRB;
    unsigned char m_oldMotionType;
    int m_oldFilterInfo;
    class hkbAttachmentInstance* m_attachment;
protected:
    hkbAttachmentModifier(const hkbAttachmentModifier& mod);
    virtual ~hkbAttachmentModifier();
};
extern void FUN_1416550a0(void* dst, const void* src, int bytes);

// src: PC_PDB_2019 0x141ecaa70
hkbAttachmentModifier::hkbAttachmentModifier(const hkbAttachmentModifier& mod) :
    hkbModifier(mod), m_attacherHandle(0), m_attacheeHandle(0), m_oldMotionType(0xff), m_oldFilterInfo(0), m_attachment(0) {
    FUN_1416550a0(&m_attachmentSetup, &mod.m_attachmentSetup, 28);
    m_sendToAttacherOnAttach.m_id=mod.m_sendToAttacherOnAttach.m_id;
    m_sendToAttacherOnAttach.m_payload=mod.m_sendToAttacherOnAttach.m_payload.val();
    m_sendToAttacheeOnAttach.m_id=mod.m_sendToAttacheeOnAttach.m_id;
    m_sendToAttacheeOnAttach.m_payload=mod.m_sendToAttacheeOnAttach.m_payload.val();
    m_sendToAttacherOnDetach.m_id=mod.m_sendToAttacherOnDetach.m_id;
    m_sendToAttacherOnDetach.m_payload=mod.m_sendToAttacherOnDetach.m_payload.val();
    m_sendToAttacheeOnDetach.m_id=mod.m_sendToAttacheeOnDetach.m_id;
    m_sendToAttacheeOnDetach.m_payload=mod.m_sendToAttacheeOnDetach.m_payload.val();
    if (mod.m_attachmentSetup) {
        mod.m_attachmentSetup->addReference();
        m_attachmentSetup.setAndDontIncrementRefCount(new hkbAttachmentSetup(*mod.m_attachmentSetup));
    }
}
}   // namespace f4m_141ecaa70

// @f4 0x141ecae00
#pragma push_macro("HK_FORCE_INLINE")
namespace f4m_141ecae00 {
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
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* buffer, int numBytes);
};
// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator hkArray grows through)
extern hkMemoryAllocator DAT_14382a4d0;
// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
// The result of a Havok operation.  src: modding community (Buffout 4 PDB)
enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult {
    hkResult(hkResultEnum b) : m_enum(b) {}
    hkResultEnum m_enum;
};
// Havok's untyped array helpers.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // src: PC_PDB_2019 (bound name)
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    // src: PC_PDB_2019 (bound name)
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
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

// The root of Havok's classes with virtual functions.  src: modding community (Buffout 4 PDB)
class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject : public hkBaseObject {
public:
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject() {}
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject();

    // A new object holds one reference and has no size of its own until the heap gives one.  src: reasoned
    HK_FORCE_INLINE hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}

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

    // Drops one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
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
            unsigned short m_referenceCount;
            unsigned short m_memSize;
        };
    };
};

// A counted reference to a Havok object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkRefPtr {
public:
    hkRefPtr() : m_pntr(0) {}
    HK_FORCE_INLINE hkRefPtr(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        m_pntr = rp.m_pntr;
    }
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
    HK_FORCE_INLINE ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }
    T* val() const { return m_pntr; }
    T* operator->() const { return m_pntr; }
    operator T*() const { return m_pntr; }
    T* m_pntr;
};


// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
    HK_FORCE_INLINE hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    HK_FORCE_INLINE ~hkArray() { clearAndDeallocate(); }
    HK_FORCE_INLINE int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    // Destroys the elements, last first.  src: modding community (Havok headers)
    HK_FORCE_INLINE void clear()
    {
        destruct(m_data, m_size);
        m_size = 0;
    }
    // Destroys n elements, last first.  src: modding community (Havok headers)
    static HK_FORCE_INLINE void destruct(T* p, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            p[i].~T();
    }
    HK_FORCE_INLINE void clearAndDeallocate()
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(m_data, getCapacity() * (int)sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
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
// The kinds of behavior nodes.  src: modding community (Havok headers)
enum hkbNodeType {
    HKB_NODE_TYPE_INVALID = 0,
    HKB_NODE_TYPE_FIRST_GENERATOR = 1,
    HKB_NODE_TYPE_BEHAVIOR_GRAPH = HKB_NODE_TYPE_FIRST_GENERATOR,
    // src: reasoned (the value the constructor passes)
    HKB_NODE_TYPE_ATTACHMENT_MODIFIER = 0x40
};
class hkbNode : public hkbBindable {
public:
    // src: PC_PDB_2019 (bound name)
    hkbNode(hkbNodeType nodeType);
    // src: PC_PDB_2019 (bound name)
    virtual ~hkbNode();
    uint64_t m_userData;    // +30
    const char* m_name;     // +38
    uint8_t pad40[0x10];
};
// A node that changes the pose or the character.  src: modding community (Buffout 4 PDB)
class hkbModifier : public hkbNode {
protected:
    HK_FORCE_INLINE hkbModifier(hkbNodeType nodeType) : hkbNode(nodeType), m_enable(true) {}
public:
    bool m_enable;          // +50
};
// Havok's four-float vector.  src: modding community (Buffout 4 PDB)
class hkVector4f {
public:
    __m128 m_quad;
};
// Havok's one-byte boolean.  src: modding community (Buffout 4 PDB)
class hkBool {
public:
    HK_FORCE_INLINE hkBool() {}
    HK_FORCE_INLINE hkBool(bool b) { m_bool = static_cast<char>(b); }
    HK_FORCE_INLINE operator bool() const { return m_bool != 0; }
    char m_bool;
};
// Havok's enum stored in a smaller integer.  src: modding community (Havok headers)
template <typename ENUM, typename STORAGE>
class hkEnum {
public:
    HK_FORCE_INLINE hkEnum() {}
    HK_FORCE_INLINE hkEnum(ENUM e) { m_storage = static_cast<STORAGE>(e); }
    STORAGE m_storage;
};
// Havok's string pointer (the low bit marks an owned copy).  src: modding community (Buffout 4 PDB)
class hkStringPtr {
public:
    // src: PC_PDB_2019 (bound name)
    ~hkStringPtr();
    const char* m_stringAndFlag;
};
class hkLocalFrame;
class hkbCharacter;
class hkbRigidBody : public hkReferencedObject {
};
// Something a character can reach for: a local frame, a rigid body or a bone.  src: PC_PDB_2019 (class name)
class hkbHandle : public hkReferencedObject {
public:
    HK_FORCE_INLINE hkbHandle() {}
    // Points at nothing.  src: reasoned
    HK_FORCE_INLINE void clear()
    {
        m_frame = 0;
        m_rigidBody = 0;
        m_animationBoneIndex = -1;
        m_character = 0;
    }
    hkLocalFrame* m_frame;                  // +10
    hkRefPtr<hkbRigidBody> m_rigidBody;     // +18  name and type src: reasoned
    hkbCharacter* m_character;              // +20
    short m_animationBoneIndex;             // +28
};

// The payload an event may carry.  src: modding community (Buffout 4 PDB)
class hkbEventPayload : public hkReferencedObject {
};
// An event: its id and an optional payload.  src: modding community (Buffout 4 PDB)
class hkbEventBase {
public:
    int m_id;                                // +00
    hkRefPtr<hkbEventPayload> m_payload;     // +08
};
// An event as a property of a node.  src: modding community (Buffout 4 PDB)
class hkbEventProperty : public hkbEventBase {
};

class hkbAttachmentSetup : public hkReferencedObject {
};
class hkbAttachmentInstance;
// How a rigid body moves.  src: modding community (Havok headers)
class hkbRigidBodySetup {
public:
    enum Type {
        INVALID = -1,
        KEYFRAMED = 0,
        DYNAMIC = 1,
        FIXED = 2
    };
};

// Attaches one character or body to another when an event arrives.  src: PC_PDB_2019 (class name)
class hkbAttachmentModifier : public hkbModifier {
public:
    // src: PC_PDB_2019 (bound name)
    virtual ~hkbAttachmentModifier();

    hkbEventProperty m_sendToAttacherOnAttach;        // +58
    hkbEventProperty m_sendToAttacheeOnAttach;        // +68
    hkbEventProperty m_sendToAttacherOnDetach;        // +78
    hkbEventProperty m_sendToAttacheeOnDetach;        // +88
    hkRefPtr<hkbAttachmentSetup> m_attachmentSetup;   // +98
    hkbHandle* m_attacherHandle;                      // +A0
    hkbHandle* m_attacheeHandle;                      // +A8
    int m_attacheeLayer;                              // +B0
    hkRefPtr<hkReferencedObject> m_attacheeRB;                        // +B8
    hkEnum<hkbRigidBodySetup::Type, unsigned char> m_oldMotionType;   // +C0
    int m_oldFilterInfo;                                              // +C4
    hkbAttachmentInstance* m_attachment;                              // +C8
};

// The members release their events, setup and body.  src: PC_PDB_2019 0x141ecae00
hkbAttachmentModifier::~hkbAttachmentModifier()
{
}
}   // namespace f4m_141ecae00
#pragma pop_macro("HK_FORCE_INLINE")
