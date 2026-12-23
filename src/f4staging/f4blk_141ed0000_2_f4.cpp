// src/f4staging/f4blk_141ed0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <new>
#include <intrin.h>
#include "havok_base.h"

// @f4 0x141ed23a0
#pragma push_macro("s_alloc")
namespace f4m_141ed23a0 {
extern "C" unsigned char DAT_14382a4d0[];
#define s_alloc DAT_14382a4d0

struct hkbExpressionData
{
	hkStringPtr m_expression;
	int m_i0;
	int m_i1;
	char m_c0;
	char m_c1;
	char m_c2;
};

// src: PC_PDB_2019 0x141ed23a0
hkArray<hkbExpressionData,hkContainerHeapAllocator>& FUN_141ed23a0(hkArray<hkbExpressionData,hkContainerHeapAllocator>* self, hkArray<hkbExpressionData,hkContainerHeapAllocator> const* a)
{
	*self = *a;
	return *self;
}
}   // namespace f4m_141ed23a0
#pragma pop_macro("s_alloc")

// @f4 0x141ed27c0
namespace f4m_141ed27c0 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int32_t numBytes) = 0;
    virtual void blockFree(void* p, int32_t numBytes) = 0;
    virtual void* bufAlloc(int32_t& reqNumBytesInOut) = 0;
    virtual void bufFree(void* p, int32_t numBytes) = 0;
};

struct hkResult {
    int32_t m_enum;
    hkResult() {}
};

struct hkArrayUtil {
    static hkResult __cdecl _reserve(hkMemoryAllocator& a, void* array, int32_t reqElem, int32_t sizeElem);
};

class hkStringPtr {
public:
    const char* m_stringAndFlag;
    hkStringPtr();
    hkStringPtr(const hkStringPtr& other);
    ~hkStringPtr();
    hkStringPtr& operator=(const hkStringPtr& other);
};

namespace hkTrait {
template <bool B>
struct TraitBool {};
}

template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}

    static __forceinline void destruct(T* p, int32_t n)
    {
        for (int32_t i = n - 1; i >= 0; --i) {
            p[i].~T();
        }
    }

    static __forceinline void copy(T* dst, const T* src, int32_t n)
    {
        for (int32_t i = 0; i < n; ++i) {
            dst[i] = src[i];
        }
    }

    static __forceinline void construct(T* dst, const T* src, int32_t n)
    {
        for (int32_t i = 0; i < n; ++i) {
            new (&dst[i]) T(src[i]);
        }
    }

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& a, const hkArrayBase& other, hkTrait::TraitBool<false>);
    hkArrayBase& copyFromArray(hkMemoryAllocator& a, const hkArrayBase& other, hkTrait::TraitBool<true>);
};

struct hkbExpressionData {
    hkStringPtr m_expression;
    int32_t m_assignmentVariableIndex;
    int32_t m_assignmentEventIndex;
    uint8_t m_eventMode;
    uint8_t m_raisedEvent;
    uint8_t m_wasTrueInPreviousFrame;
};

// src: PC_PDB_2019 0x141ed27c0
template <>
hkArrayBase<hkbExpressionData>&
hkArrayBase<hkbExpressionData>::copyFromArray(
    hkMemoryAllocator& a,
    const hkArrayBase<hkbExpressionData>& other,
    hkTrait::TraitBool<false>)
{
    int32_t oldSize = m_size;
    int32_t newSize = other.m_size;
    int32_t common = (newSize > oldSize) ? oldSize : newSize;
    int32_t cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < newSize) {
        int32_t cap2 = 2 * cap;
        int32_t nextCap = (newSize < cap2) ? cap2 : newSize;
        hkArrayUtil::_reserve(a, this, nextCap, sizeof(hkbExpressionData));
    }
    destruct(m_data + newSize, oldSize - newSize);
    copy(m_data, other.m_data, common);
    construct(m_data + common, other.m_data + common, newSize - common);
    m_size = newSize;
    return *this;
}
}   // namespace f4m_141ed27c0

// @f4 0x141ed2c10
namespace f4m_141ed2c10 {
// src: Havok (hkBaseObject)
class hkBaseObject
{
public:
	virtual ~hkBaseObject() {}
};

// src: Havok (hkReferencedObject, reduced: 16-bit reference count in the low half of the word at +8, memory size
// and flags in the high half; a size of 0 marks an object that is never freed)
class hkReferencedObject : public hkBaseObject
{
public:
	virtual void Unk01();
	virtual void Unk02();
	virtual void deleteThisReferencedObject() const;   // slot 3

	void removeReference() const
	{
		if (m_memSizeAndFlags != 0)
		{
			long oldValue;
			long newValue;
			do
			{
				oldValue = m_countAndSize;
				newValue = ((oldValue - 1) ^ oldValue) & 0xffff ^ oldValue;
			} while (_InterlockedCompareExchange(&m_countAndSize, newValue, oldValue) != oldValue);
			if ((short)newValue == 0)
				deleteThisReferencedObject();
		}
	}

	union
	{
		mutable volatile long m_countAndSize;
		struct
		{
			short m_referenceCount;
			unsigned short m_memSizeAndFlags;
		};
	};
};

// src: Havok (hkRefPtr<T>)
template <class T>
class hkRefPtr
{
public:
	~hkRefPtr()
	{
		if (m_pntr)
			m_pntr->removeReference();
		m_pntr = 0;
	}

	T* m_pntr;
};

class hkLocalFrame;
class hkbCharacter;

class hkbHandle : public hkReferencedObject
{
public:
	hkLocalFrame* m_frame;
	hkRefPtr<hkReferencedObject> m_rigidBody;
	hkbCharacter* m_character;
	short m_animationBoneIndex;
};

class hkbNode
{
public:
	virtual ~hkbNode();

	char pad008[0x50];
};

class hkbModifier : public hkbNode
{
};

class hkbEvaluateHandleModifier : public hkbModifier
{
public:
	virtual ~hkbEvaluateHandleModifier();

	hkRefPtr<hkbHandle> m_handle;
	__m128 m_handlePositionOut;
	__m128 m_handleRotationOut;
	bool m_isValidOut;
	float m_extrapolationTimeStep;
	float m_handleChangeSpeed;
	signed char m_handleChangeMode;
	hkbHandle m_oldHandle;
	__m128 m_oldHandlePosition;
	__m128 m_oldHandleRotation;
	float m_timeSinceLastModify;
	bool m_smoothlyChangingHandles;
};

// src: PC_PDB_2019 0x141ed2c10
hkbEvaluateHandleModifier::~hkbEvaluateHandleModifier()
{
}
}   // namespace f4m_141ed2c10

// @f4 0x141ed2e80
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_141ed2e80 {
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0

class hkbPhysicsInterface;
class hkbCharacter;

class hkbGeneratorOutput {
public:
  struct TrackHeader {
    short m_capacity, m_numData, m_dataOffset, m_elementSizeBytes;
    float m_onFraction;
    signed char m_flags, m_type;
  };
  struct Tracks {
    int m_numBytes, m_numTracks;
    char masterAlignment[8];
    TrackHeader m_trackHeaders[1];
  } *m_tracks;
};

class hkbContext {
public:
  hkbCharacter *m_character;
  hkbPhysicsInterface *getPhysicsInterface() const;
};

class hkbHandle : public hkReferencedObject {
public:
  void getExtrapolatedWorldFromHandle(hkbPhysicsInterface *physicsInterface, hkTransformf &worldFromHandle,
                                      float timeStep) const;
  void getWorldFromHandleTransform(hkbPhysicsInterface *physicsInterface, hkTransformf &worldFromHandle,
                                   const hkPointerMap<hkbCharacter *, hkbGeneratorOutput *, hkContainerHeapAllocator> *characterOutputs) const;
  static bool areHandlesSame(const hkbHandle &a, const hkbHandle &b);
  __forceinline void operator=(const hkbHandle &handle) {
    m_frame = handle.m_frame;
    m_rigidBody = handle.m_rigidBody;
    m_character = handle.m_character;
    m_animationBoneIndex = handle.m_animationBoneIndex;
  }
  const void *m_frame;
  hkRefPtr<hkReferencedObject> m_rigidBody;
  hkbCharacter *m_character;
  hkInt16 m_animationBoneIndex;
};

class hkbEvaluateHandleModifier : public hkReferencedObject {
public:
  virtual void modify(const hkbContext &context, hkbGeneratorOutput &inOut);

  char m_pad[0x58 - 0x10];
  hkRefPtr<hkbHandle> m_handle;
  hkVector4f m_handlePositionOut;
  hkQuaternionf m_handleRotationOut;
  hkBool m_isValidOut;
  float m_extrapolationTimeStep;
  float m_handleChangeSpeed;
  hkInt8 m_handleChangeMode;
  hkbHandle m_oldHandle;
  hkVector4f m_oldHandlePosition;
  hkQuaternionf m_oldHandleRotation;
  float m_timeSinceLastModify;
  hkBool m_smoothlyChangingHandles;

private:
  __forceinline void clearOldHandle() {
    m_oldHandle.m_frame = 0;
    m_oldHandle.m_rigidBody = (hkReferencedObject *)0;
    m_oldHandle.m_character = 0;
    m_oldHandle.m_animationBoneIndex = -1;
  }
};

// src: PC_PDB_2019 0x141ed2e80
void hkbEvaluateHandleModifier::modify(const hkbContext &context, hkbGeneratorOutput &inOut) {
  hkbHandle *handle = m_handle;
  if (handle && (handle->m_rigidBody || handle->m_character)) {
    hkTransformf worldFromHandle;
    if (m_handle->m_rigidBody && m_extrapolationTimeStep > 0.0f) {
      handle->getExtrapolatedWorldFromHandle(context.getPhysicsInterface(), worldFromHandle,
                                             m_extrapolationTimeStep);
    } else if (handle->m_character == context.m_character && inOut.m_tracks->m_numTracks > 2 &&
               !(inOut.m_tracks->m_trackHeaders[2].m_flags & 0x10)) {
      hkPointerMap<hkbCharacter *, hkbGeneratorOutput *, hkContainerHeapAllocator> characterOutputs;
      characterOutputs.insert(handle->m_character, &inOut);
      m_handle->getWorldFromHandleTransform(context.getPhysicsInterface(), worldFromHandle, &characterOutputs);
    } else {
      handle->getWorldFromHandleTransform(context.getPhysicsInterface(), worldFromHandle, 0);
    }
    if (m_handleChangeMode == 0) {
      m_smoothlyChangingHandles = false;
      clearOldHandle();
      m_handlePositionOut = worldFromHandle.getTranslation();
      m_handleRotationOut.set(worldFromHandle.getRotation());
    } else {
      hkbHandle *oldHandle = &m_oldHandle;
      if (!oldHandle->m_rigidBody && !oldHandle->m_character) {
        *oldHandle = *m_handle;
      }
      bool same = hkbHandle::areHandlesSame(*oldHandle, *m_handle);
      if (same && !m_smoothlyChangingHandles) {
        m_handlePositionOut = worldFromHandle.getTranslation();
        m_handleRotationOut.set(worldFromHandle.getRotation());
      } else {
        hkVector4f diff;
        diff.setSub(worldFromHandle.getTranslation(), m_oldHandlePosition);
        float len = diff.length<3>().getReal();
        float maxStep = m_timeSinceLastModify * m_handleChangeSpeed;
        float step = hkMath::min2(maxStep, len);
        if (hkMath::equal(len, step, 1e-3f)) {
          m_handlePositionOut = worldFromHandle.getTranslation();
          m_handleRotationOut.set(worldFromHandle.getRotation());
          m_smoothlyChangingHandles = false;
        } else {
          hkVector4f dir = diff;
          dir.normalize<3>();
          m_handlePositionOut.setAddMul(m_oldHandlePosition, dir, hkSimdFloat32(step));
          hkQuaternionf target;
          target.set(worldFromHandle.getRotation());
          hkSimdFloat32 t = hkSimdFloat32(step / len);
          m_handleRotationOut.setSlerp(m_oldHandleRotation, target, t);
          m_smoothlyChangingHandles = true;
        }
        if (!same) {
          *oldHandle = *m_handle;
        }
      }
    }
    m_oldHandlePosition = m_handlePositionOut;
    m_oldHandleRotation = m_handleRotationOut;
    m_isValidOut = true;
  } else {
    m_isValidOut = false;
    m_smoothlyChangingHandles = false;
    clearOldHandle();
  }
  m_timeSinceLastModify = 0.0f;
}
}   // namespace f4m_141ed2e80
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
