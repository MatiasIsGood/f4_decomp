// src/f4staging/f4blk_141ec0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>

// @f4 0x141ecb280
namespace f4m_141ecb280 {
class hkLocalFrame;
class hkbSymbolIdMap;
class hkbRagdollDriver;
class hkbAttachmentManager;
class hkbEventPayload;
class hkbRagdollInterface;
class hkbCharacterSetup;
class hkRootLevelContainer;
class hkbCharacterController;
struct hkbCharacterControllerSetup;
struct hkbCharacterControllerInstanceSetup;
class hkbRagdollController;
struct hkbRagdollControllerSetup;
struct hkbRagdollControllerInstanceSetup;
struct hkbConstraintSetup;
struct hkbConstraintInstanceSetup;
struct hkSimplePropertyValue;
struct hkbRigidBodySetup {
  enum Type : int;
};

class hkbSymbolIdMap : public hkReferencedObject {};
class hkbRagdollDriver : public hkReferencedObject {};
class hkbCharacter {
public:
  char m_characterState[0x40];
  hkRefPtr<hkbRagdollDriver> m_ragdollDriver;
};
class hkbBehaviorGraph {
public:
  char m_graphState[0xf0];
  hkRefPtr<hkbSymbolIdMap> m_eventIdMap;
  hkbSymbolIdMap *getEventIdMap() const { return m_eventIdMap; }
};
class hkbEventBase {
public:
  int m_id;
  hkbEventPayload *m_payload;
  hkbEventBase(int id = -1, hkbEventPayload *p = 0) : m_id(id), m_payload(p) {}
  hkbEventBase(const hkbEventBase &e) : m_id(e.m_id), m_payload(e.m_payload) {}
  bool isValid() const { return m_id != -1; }
};
struct hkbEventProperty : public hkbEventBase {};
class hkbNode;
class hkbEvent : public hkbEventBase {
public:
  hkbNode *m_sender;
  hkbEvent(int id, hkbEventPayload *p, hkbNode *sender) : m_sender(sender) {
    m_payload = p;
    m_id = id;
  }
};
class hkbContext {
public:
  hkbCharacter *m_character;
  void *m_nodeToIndexMap;
  hkbBehaviorGraph *m_behavior;
  hkbBehaviorGraph *getBehavior() const { return m_behavior; }
  void sendEventToCharacter(hkbEvent, hkbCharacter *, hkbSymbolIdMap *) const
      throw();
};
class hkbHandle : public hkReferencedObject {
public:
  const hkLocalFrame *m_frame;
  hkRefPtr<hkReferencedObject> m_rigidBody;
  __forceinline bool isValid() const {
    return m_rigidBody != 0 || m_character != 0;
  }
  hkbCharacter *m_character;
  short m_animationBoneIndex;
  __forceinline void operator=(const hkbHandle &handle) {
    m_frame = handle.m_frame;
    m_rigidBody = handle.m_rigidBody;
    m_character = handle.m_character;
    m_animationBoneIndex = handle.m_animationBoneIndex;
  }
};

struct hkbAttachmentTargets {
  hkbAttachmentTargets() throw();
  ~hkbAttachmentTargets() throw();
  hkbHandle m_attacherHandle;
  hkbHandle m_attacheeHandle;
};

struct hkbAttachmentInstance {
  void *m_setup;
  hkbAttachmentTargets m_targets;
};
class hkbAttachmentSetup : public hkReferencedObject {
public:
  char m_pad0[0x2c - 0x10];
  unsigned char m_attachmentType;
};

struct hkbSpatialQueryInterface {
  virtual ~hkbSpatialQueryInterface();
  virtual hkBool castRay(hkVector4f const &, hkVector4f const &, float &,
                         hkVector4f &) = 0;
  virtual hkBool castRay(hkVector4f const &, hkVector4f const &, unsigned int,
                         float &, hkVector4f &) = 0;
  virtual void getNearbyRigidBodies(
      hkVector4f const &, float, unsigned int,
      hkArray<hkReferencedObject *, hkContainerHeapAllocator> &) const = 0;
  virtual void lock() = 0;
  virtual void unlock() = 0;
};

class hkbPhysicsInterface : public hkReferencedObject,
                            public hkbSpatialQueryInterface {
public:
  virtual hkbRagdollInterface *
  createRagdollInterface(hkbCharacterSetup const *,
                         hkRootLevelContainer const &) const = 0;
  virtual hkbCharacterController *createCharacterController(
      hkbCharacterControllerSetup const &,
      hkbCharacterControllerInstanceSetup const &) const = 0;
  virtual hkbRagdollController *
  createRagdollController(hkbRagdollControllerSetup const &,
                          hkbRagdollControllerInstanceSetup const &) const = 0;
  virtual hkBool isRigidBodyInWorld(hkReferencedObject *) const = 0;
  virtual hkBool isCollisionEnabled(unsigned int, unsigned int) const = 0;
  virtual void getGravity(hkVector4f &) const = 0;
  virtual void step(float) = 0;
  virtual void endFrame() = 0;
  virtual void getRigidBodyCenterOfMassImpl(hkReferencedObject *,
                                            hkVector4f &) const = 0;
  virtual void setRigidBodyTransformImpl(hkReferencedObject *,
                                         hkQsTransformf const &) const = 0;
  virtual void getRigidBodyTransformImpl(hkReferencedObject *,
                                         hkQsTransformf &) const = 0;
  virtual void getRigidBodyFutureTransformImpl(hkReferencedObject *, float,
                                               hkQsTransformf &) const = 0;
  virtual hkLocalFrame const *
  getRigidBodyLocalFrameImpl(hkReferencedObject *) const = 0;
  virtual void setRigidBodyLinearVelocityImpl(hkReferencedObject *,
                                              hkVector4f const &) const = 0;
  virtual void getRigidBodyLinearVelocityImpl(hkReferencedObject *,
                                              hkVector4f &) const = 0;
  virtual void setRigidBodyAngularVelocityImpl(hkReferencedObject *,
                                               hkVector4f const &) const = 0;
  virtual void getRigidBodyAngularVelocityImpl(hkReferencedObject *,
                                               hkVector4f &) const = 0;
  virtual hkbRigidBodySetup::Type
  getRigidBodyTypeImpl(hkReferencedObject *) const = 0;
  virtual void setRigidBodyTypeImpl(hkReferencedObject *,
                                    hkbRigidBodySetup::Type,
                                    hkbRagdollInterface *) const = 0;
  virtual unsigned int
  getRigidBodyCollisionFilterInfoImpl(hkReferencedObject *) const = 0;
  virtual void setRigidBodyCollisionFilterInfoImpl(hkReferencedObject *,
                                                   unsigned int) const = 0;
  virtual void disableRigidBodyCollisionImpl(hkReferencedObject *,
                                             hkReferencedObject *,
                                             int) const = 0;
};

static __forceinline bool inWorld(hkbPhysicsInterface *p,
                                  hkReferencedObject *rb) throw() {
  return p->isRigidBodyInWorld(rb);
}
static __forceinline void lockPhysics(hkbPhysicsInterface *p) throw() {
  p->lock();
}
static __forceinline void unlockPhysics(hkbPhysicsInterface *p) throw() {
  p->unlock();
}
static __forceinline hkbRigidBodySetup::Type
getType(hkbPhysicsInterface *p, hkReferencedObject *rb) throw() {
  return p->getRigidBodyTypeImpl(rb);
}
static __forceinline void setType(hkbPhysicsInterface *p,
                                  hkReferencedObject *rb,
                                  hkbRigidBodySetup::Type t) throw() {
  p->setRigidBodyTypeImpl(rb, t, 0);
}
static __forceinline unsigned int getFilter(hkbPhysicsInterface *p,
                                            hkReferencedObject *rb) throw() {
  return p->getRigidBodyCollisionFilterInfoImpl(rb);
}
static __forceinline void disableCollision(hkbPhysicsInterface *p,
                                           hkReferencedObject *a,
                                           hkReferencedObject *b,
                                           int layer) throw() {
  p->disableRigidBodyCollisionImpl(a, b, layer);
}

extern hkbPhysicsInterface *FUN_141720620(const hkbContext *self) throw();
extern void FUN_1416ff6a0(hkbRagdollDriver *self,
                          hkReferencedObject *rb) throw();
extern hkbAttachmentManager *FUN_141720680(const hkbContext *self) throw();
extern hkbAttachmentInstance *
FUN_1418c6a30(hkbAttachmentManager *self, hkbAttachmentSetup *setup,
              const hkbAttachmentTargets &targets) throw();

static __forceinline void sendIfValid(const hkbContext &context,
                                      const hkbEventProperty &e,
                                      hkbCharacter *character,
                                      hkbSymbolIdMap *eventIdMap) throw() {
  if (e.isValid() && character) {
    context.sendEventToCharacter(hkbEvent(e.m_id, e.m_payload, 0), character,
                                 eventIdMap);
  }
}

class hkbAttachmentModifier {
private:
  void attach(const hkbContext &context);

  char m_pad0[0x58];
  hkbEventProperty m_sendToAttacherOnAttach;
  hkbEventProperty m_sendToAttacheeOnAttach;
  hkbEventProperty m_sendToAttacherOnDetach;
  hkbEventProperty m_sendToAttacheeOnDetach;
  hkRefPtr<hkbAttachmentSetup> m_attachmentSetup;
  hkbHandle *m_attacherHandle;
  hkbHandle *m_attacheeHandle;
  int m_attacheeLayer;
  hkRefPtr<hkReferencedObject> m_attacheeRB;
  unsigned char m_oldMotionType;
  unsigned int m_oldFilterInfo;
  hkbAttachmentInstance *m_attachment;
};

// src: PC_PDB_2019 0x141ecb280
void hkbAttachmentModifier::attach(const hkbContext &context) {
  if (!m_attacherHandle || !m_attacheeHandle) {
    return;
  }
  if (!m_attacherHandle->isValid() || !m_attacheeHandle->isValid()) {
    return;
  }
  unsigned char type = m_attachmentSetup->m_attachmentType;
  if (type == 1 || type == 2) {
    if (!m_attacherHandle->m_rigidBody || !m_attacheeHandle->m_rigidBody) {
      return;
    }
  }
  if (type == 3) {
    if (!m_attacherHandle->m_character || !m_attacheeHandle->m_character) {
      return;
    }
  }

  hkbPhysicsInterface *physics = FUN_141720620(&context);
  m_attacheeRB = m_attacheeHandle->m_rigidBody;
  if (physics && m_attacheeRB) {
    if (!inWorld(physics, m_attacheeRB)) {
      m_attacheeRB = 0;
      return;
    }
    hkReferencedObject *attacherRB = m_attacherHandle->m_rigidBody;
    if (attacherRB && !inWorld(physics, attacherRB)) {
      return;
    }
    lockPhysics(physics);
    if (m_attachmentSetup->m_attachmentType == 0) {
      hkbRigidBodySetup::Type oldType = getType(physics, m_attacheeRB);
      if (oldType) {
        m_oldMotionType = (unsigned char)oldType;
        setType(physics, m_attacheeRB, (hkbRigidBodySetup::Type)0);
      }
    }
    if (m_attacheeHandle->m_character &&
        m_attacheeHandle->m_character->m_ragdollDriver) {
      FUN_1416ff6a0(m_attacheeHandle->m_character->m_ragdollDriver,
                    m_attacheeRB);
    }
    m_oldFilterInfo = getFilter(physics, m_attacheeRB);
    disableCollision(physics, m_attacheeRB, m_attacherHandle->m_rigidBody,
                     m_attacheeLayer);
    unlockPhysics(physics);
  }

  {
    hkbAttachmentTargets targets;
    targets.m_attacherHandle = *m_attacherHandle;
    targets.m_attacheeHandle = *m_attacheeHandle;
    m_attachment =
        FUN_1418c6a30(FUN_141720680(&context), m_attachmentSetup, targets);
  }

  hkbSymbolIdMap *eventIdMap = context.getBehavior()->getEventIdMap();
  hkbAttachmentInstance *attachment = m_attachment;
  sendIfValid(context, m_sendToAttacheeOnAttach,
              attachment->m_targets.m_attacheeHandle.m_character, eventIdMap);
  sendIfValid(context, m_sendToAttacherOnAttach,
              attachment->m_targets.m_attacherHandle.m_character, eventIdMap);
}
}   // namespace f4m_141ecb280

// @f4 0x141ecbd30
#pragma push_macro("HK_FORCE_INLINE")
namespace f4m_141ecbd30 {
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

// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject {
public:
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject();
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject() const;

    hkReferencedObject(const hkReferencedObject&) : m_memSizeAndRefCount(0xffff0001) {}

    // Havok objects come from the thread's heap.  src: reasoned
    void* operator new(size_t numBytes) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)numBytes); }

    // Adds one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    HK_FORCE_INLINE void addReference() const
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_memSizeAndRefCount), newValue, oldValue) != oldValue);
        }
    }
    // Drops one reference.  src: reasoned
    HK_FORCE_INLINE void removeReference() const
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_memSizeAndRefCount), newValue, oldValue) != oldValue);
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
// Havok's four-float vector.  src: modding community (Buffout 4 PDB)
class hkVector4f {
public:
    HK_FORCE_INLINE hkVector4f() {}
    HK_FORCE_INLINE hkVector4f(const hkVector4f& v) { m_quad = v.m_quad; }
    HK_FORCE_INLINE void operator=(const hkVector4f& v) { m_quad = v.m_quad; }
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
// A rotation.  src: modding community (Buffout 4 PDB)
class hkQuaternionf {
public:
    hkVector4f m_vec;
};
// A translation, rotation and scale.  src: modding community (Buffout 4 PDB)
class hkQsTransformf {
public:
    hkVector4f m_translation;
    hkQuaternionf m_rotation;
    hkVector4f m_scale;
};
// Whether Havok copies a type as plain memory.  src: modding community (Havok headers)
struct hkTypeIsPod {};
struct hkTypeIsClass {};
template <class T> struct hkIsPodType { typedef hkTypeIsClass type; };
template <class T> struct hkIsPodType<T*> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<bool> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<hkBool> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<signed char> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned char> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<short> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned short> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<int> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned int> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<float> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<hkQsTransformf> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<hkVector4f> { typedef hkTypeIsPod type; };

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    int getSize() const { return m_size; }
    HK_FORCE_INLINE hkArray& operator=(const hkArray& a)
    {
        copyFromArray(a, typename hkIsPodType<T>::type());
        return *this;
    }
    // Plain elements: a new buffer when the old one is too small, then a plain copy.  src: reasoned
    HK_FORCE_INLINE void copyFromArray(const hkArray& a, hkTypeIsPod)
    {
        if (getCapacity() < a.m_size) {
            if (m_capacityAndFlags >= 0)
                Allocator::get().bufFree(m_data, getCapacity() * (int)sizeof(T));
            int n = a.m_size * (int)sizeof(T);
            m_data = static_cast<T*>(Allocator::get().bufAlloc(n));
            m_capacityAndFlags = n / (int)sizeof(T);
        }
        m_size = a.m_size;
        copy(m_data, a.m_data, m_size);
    }
    // Elements with their own copy code: assign the overlap, construct the rest.  src: reasoned
    HK_FORCE_INLINE void copyFromArray(const hkArray& a, hkTypeIsClass)
    {
        const int n = a.m_size;
        const int oldSize = m_size;
        const int numAssigned = n > oldSize ? oldSize : n;
        if (getCapacity() < n) {
            int capacity = 2 * getCapacity();
            hkArrayUtil::_reserve(Allocator::get(), &m_data, n < capacity ? capacity : n, sizeof(T));
        }
        destruct(m_data + n, oldSize - n);
        copy(m_data, a.m_data, numAssigned);
        copyConstruct(m_data + numAssigned, a.m_data + numAssigned, n - numAssigned);
        m_size = n;
    }
    static HK_FORCE_INLINE void destruct(T* p, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            p[i].~T();
    }
    static HK_FORCE_INLINE void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }
    static HK_FORCE_INLINE void copyConstruct(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            new (dst + i) T(src[i]);
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Sets attributes of the character to values.  src: PC_PDB_2019 (class name)
class hkbAttributeModifier : public hkbModifier {
public:
    // One attribute and its new value.  src: PC_PDB_2019 (struct name)
    struct Assignment {
        int m_attributeIndex;      // +00
        float m_attributeValue;    // +04
    };

    // src: PC_PDB_2019 0x141ecbd30
    hkbAttributeModifier(const hkbAttributeModifier& mod);

    hkArray<Assignment, hkContainerHeapAllocator> m_assignments;  // +58
};

// src: PC_PDB_2019 0x141ecbd30
hkbAttributeModifier::hkbAttributeModifier(const hkbAttributeModifier& mod) : hkbModifier(mod)
{
    m_assignments = mod.m_assignments;
}
}   // namespace f4m_141ecbd30
#pragma pop_macro("HK_FORCE_INLINE")
