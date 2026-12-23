// src/f4staging/f4blk_141de0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141deb050
namespace f4m_141deb050 {
// src: PC_PDB_2019 0x141deb050 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkFinishLoadedObjectFlag { public: int unk00; };

class hkStringPtr
{
public:
    hkStringPtr(hkFinishLoadedObjectFlag);
    ~hkStringPtr();

    uint8_t data[0x8];
};

namespace hkbBehaviorInfo {
class IdToNamePair
{
public:
    IdToNamePair(hkFinishLoadedObjectFlag);

    hkStringPtr m_behaviorName;   // 00
    hkStringPtr m_nodeName;   // 08
    uint8_t m_toolType[0x2];   // 10 hkEnum<enum hkbToolNodeType::NodeType,unsigned short>
    unsigned short m_id;   // 12
};
}


hkbBehaviorInfo::IdToNamePair::IdToNamePair(hkFinishLoadedObjectFlag flag)
    : m_behaviorName(flag), m_nodeName(flag)
{
}
}   // namespace f4m_141deb050

// @f4 0x141deb110
namespace f4m_141deb110 {
// src: PC_PDB_2019 0x141deb110 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkFinishLoadedObjectFlag { public: int unk00; };

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    uint8_t pad08[0x8];
};

class hkStringPtr
{
public:
    hkStringPtr(hkFinishLoadedObjectFlag);
    ~hkStringPtr();

    uint8_t data[0x8];
};

class hkbCharacterAddedInfo : public hkReferencedObject
{
public:
    hkbCharacterAddedInfo(hkFinishLoadedObjectFlag);

    unsigned __int64 m_characterId;   // 10
    hkStringPtr m_instanceName;   // 18
    hkStringPtr m_templateName;   // 20
    hkStringPtr m_fullPathToProject;   // 28
    hkStringPtr m_localScriptsPath;   // 30
    hkStringPtr m_remoteScriptsPath;   // 38
    uint8_t m_skeleton[0x10];   // 40 hkRefPtr<hkaSkeleton>
    uint8_t m_worldFromModel[0x30];   // 50 hkQsTransformf
    uint8_t m_poseModelSpace[0x10];   // 80 hkArray<hkQsTransformf,hkContainerHeapAllocator>
};

hkbCharacterAddedInfo::hkbCharacterAddedInfo(hkFinishLoadedObjectFlag flag)
    : m_instanceName(flag), m_templateName(flag), m_fullPathToProject(flag), m_localScriptsPath(flag), m_remoteScriptsPath(flag)
{
}
}   // namespace f4m_141deb110

// @f4 0x141deb1c0
namespace f4m_141deb1c0 {
// src: PC_PDB_2019 0x141deb1c0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkFinishLoadedObjectFlag { public: int unk00; };

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    uint8_t pad08[0x8];
};

class hkStringPtr
{
public:
    hkStringPtr(hkFinishLoadedObjectFlag);
    ~hkStringPtr();

    uint8_t data[0x8];
};

class hkbEventRaisedInfo : public hkReferencedObject
{
public:
    hkbEventRaisedInfo(hkFinishLoadedObjectFlag);

    unsigned __int64 m_characterId;   // 10
    hkStringPtr m_eventName;   // 18
    uint8_t m_raisedBySdk[0x4];   // 20 hkBool
    int m_senderId;   // 24
    int m_padding;   // 28
};

hkbEventRaisedInfo::hkbEventRaisedInfo(hkFinishLoadedObjectFlag flag)
    : m_eventName(flag)
{
}
}   // namespace f4m_141deb1c0

// @f4 0x141deb240
namespace f4m_141deb240 {
// src: PC_PDB_2019 0x141deb240 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkFinishLoadedObjectFlag { public: int unk00; };

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    uint8_t pad08[0x8];
};

class hkStringPtr
{
public:
    hkStringPtr(hkFinishLoadedObjectFlag);
    ~hkStringPtr();

    uint8_t data[0x8];
};

class hkbSetNodePropertyCommand : public hkReferencedObject
{
public:
    hkbSetNodePropertyCommand(hkFinishLoadedObjectFlag);

    unsigned __int64 m_characterId;   // 10
    hkStringPtr m_nodeName;   // 18
    hkStringPtr m_propertyName;   // 20
    uint8_t m_propertyValue[0x4];   // 28 hkbVariableValue
    int m_padding;   // 2C
};

hkbSetNodePropertyCommand::hkbSetNodePropertyCommand(hkFinishLoadedObjectFlag flag)
    : m_nodeName(flag), m_propertyName(flag)
{
}
}   // namespace f4m_141deb240

// @f4 0x141deb290
namespace f4m_141deb290 {
// src: PC_PDB_2019 0x141deb290 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkFinishLoadedObjectFlag { public: int unk00; };

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    uint8_t pad08[0x8];
};

class hkStringPtr
{
public:
    hkStringPtr(hkFinishLoadedObjectFlag);
    ~hkStringPtr();

    uint8_t data[0x8];
};

class hkbSetWordVariableCommand : public hkReferencedObject
{
public:
    hkbSetWordVariableCommand(hkFinishLoadedObjectFlag);

    unsigned __int64 m_characterId;   // 10
    hkStringPtr m_variableName;   // 18
    uint8_t m_value[0x10];   // 20 hkbVariableValue
    uint8_t m_quadValue[0x10];   // 30 hkVector4f
    uint8_t m_type[0x1];   // 40 hkEnum<enum hkbVariableInfo::VariableType,unsigned char>
    uint8_t m_global[0xf];   // 41 hkBool
};

hkbSetWordVariableCommand::hkbSetWordVariableCommand(hkFinishLoadedObjectFlag flag)
    : m_variableName(flag)
{
}
}   // namespace f4m_141deb290

// @f4 0x141deb2e0
namespace f4m_141deb2e0 {
// src: PC_PDB_2019 0x141deb2e0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator DAT_14382a4d0;

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

struct Elem_141deb2e0
{
	hkStringPtr m_name;
	hkStringPtr m_value;
	char m_tail[8];

	~Elem_141deb2e0() {}
};

template <typename T, typename A>
class hkArray_141deb2e0
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray_141deb2e0();
};

// src: PC_PDB_2019 0x141deb2e0
template <typename T, typename A>
hkArray_141deb2e0<T, A>::~hkArray_141deb2e0()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = DAT_14382a4d0;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArray_141deb2e0<Elem_141deb2e0, hkContainerHeapAllocator>::~hkArray_141deb2e0();
}   // namespace f4m_141deb2e0

// @f4 0x141deb730
namespace f4m_141deb730 {
// src: PC_PDB_2019 0x141deb730

class hkMemoryAllocator {
public:
    virtual void f00();
    virtual void f08();
    virtual void f10();
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern "C" char DAT_14382a4d0[];

struct hkContainerHeapAllocator {
    static __forceinline hkMemoryAllocator& get() {
        return *reinterpret_cast<hkMemoryAllocator*>(DAT_14382a4d0);
    }
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject {
public:
    virtual void vfn08();
    virtual void vfn10();
    virtual void deleteThis() const;

    union {
        long m_refCountAndSize;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };

    __forceinline void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refCountAndSize), nextVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(nextVal) == 0) {
                deleteThis();
            }
        }
    }
};

template <class T>
struct hkRefPtr {
    T* m_pntr;

    __forceinline ~hkRefPtr() {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }
};

template <class T>
struct hkPodArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkPodArray() {
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

template <class T>
struct hkObjArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkObjArray() {
        T* data = m_data;
        for (int32_t i = m_size - 1; i >= 0; --i) {
            data[i].~T();
        }
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

class __declspec(novtable) hkbBehaviorGraphInternalStateInfo : public hkReferencedObject {
public:
    virtual ~hkbBehaviorGraphInternalStateInfo();
    uint64_t unk10;                                   // +0x10
    hkRefPtr<hkReferencedObject> m_unk18;             // +0x18
    hkObjArray<hkRefPtr<hkReferencedObject> > m_unk20; // +0x20
    hkPodArray<uint16_t> m_unk30;                     // +0x30
    hkPodArray<uint16_t> m_unk40;                     // +0x40
};

hkbBehaviorGraphInternalStateInfo::~hkbBehaviorGraphInternalStateInfo() {
}
}   // namespace f4m_141deb730

// @f4 0x141deb9a0
namespace f4m_141deb9a0 {
// src: PC_PDB_2019 0x141deb9a0

class hkMemoryAllocator {
public:
    virtual void f00();
    virtual void f08();
    virtual void f10();
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern "C" char DAT_14382a4d0[];

struct hkContainerHeapAllocator {
    static __forceinline hkMemoryAllocator& get() {
        return *reinterpret_cast<hkMemoryAllocator*>(DAT_14382a4d0);
    }
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject {
public:
    virtual void vfn08();
    virtual void vfn10();
    virtual void deleteThis() const;
    uint32_t m_memAndRef;
    uint32_t m_pad0C;
};

template <class T>
struct hkPodArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkPodArray() {
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

template <class T>
struct hkObjArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkObjArray() {
        T* data = m_data;
        for (int32_t i = m_size - 1; i >= 0; --i) {
            data[i].~T();
        }
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

class hkStringPtr {
public:
    const char* m_stringAndFlag;
    ~hkStringPtr();
};

struct Elem16 {
    uint8_t b[16];
};

class __declspec(novtable) hkbCameraVariablesChangedCommand : public hkReferencedObject {
public:
    virtual ~hkbCameraVariablesChangedCommand();
    hkObjArray<hkStringPtr> m_unk10;      // +0x10
    hkPodArray<uint32_t> m_unk20;         // +0x20
    hkObjArray<hkStringPtr> m_unk30;      // +0x30
    hkPodArray<Elem16> m_unk40;           // +0x40
};

hkbCameraVariablesChangedCommand::~hkbCameraVariablesChangedCommand() {
}
}   // namespace f4m_141deb9a0

// @f4 0x141debb00
namespace f4m_141debb00 {
// src: PC_PDB_2019 0x141debb00

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern char DAT_14382a4d0[];

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject {
public:
    virtual void calcContentStatistics(void*, void*) const;
    virtual void* getClassType() const;
    virtual void deleteThis();

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            uint32_t oldVal;
            uint32_t newVal;
            do {
                oldVal = static_cast<uint32_t>(m_memSizeAndRefCount);
                newVal = (oldVal & 0xFFFF0000u) | ((oldVal - 1u) & 0xFFFFu);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, static_cast<long>(newVal), static_cast<long>(oldVal)) != static_cast<long>(oldVal));
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteThis();
            }
        }
    }

    union {
        struct {
            mutable uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        mutable volatile long m_memSizeAndRefCount;
    };
    uint32_t m_pad0C;
};

class hkStringPtr {
public:
    ~hkStringPtr();
    const char* m_stringAndFlag;
};

class hkaSkeleton : public hkReferencedObject {};

template <class T>
class hkRefPtr {
public:
    ~hkRefPtr() {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
};

struct hkQsTransformf {
    float data[12];
};

template <class T>
class hkArray {
public:
    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(DAT_14382a4d0)->bufFree(m_data, static_cast<int>((m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkbCharacterAddedInfo : public hkReferencedObject {
public:
    uint64_t m_characterId;
    hkStringPtr m_instanceName;
    hkStringPtr m_templateName;
    hkStringPtr m_fullPathToProject;
    hkStringPtr m_localScriptsPath;
    hkStringPtr m_remoteScriptsPath;
    hkRefPtr<hkaSkeleton> m_skeleton;
    uint64_t m_pad48;
    hkQsTransformf m_worldFromModel;
    hkArray<hkQsTransformf> m_poseModelSpace;
};

inline void destroyCharacterAddedInfo(hkbCharacterAddedInfo* p) {
    p->hkbCharacterAddedInfo::~hkbCharacterAddedInfo();
}

void (*g_keepDtor)(hkbCharacterAddedInfo*) = &destroyCharacterAddedInfo;
}   // namespace f4m_141debb00

// @f4 0x141debea0
namespace f4m_141debea0 {
// src: PC_PDB_2019 0x141debea0

class hkMemoryAllocator {
public:
    virtual void f00();
    virtual void f08();
    virtual void f10();
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern "C" char DAT_14382a4d0[];

struct hkContainerHeapAllocator {
    static __forceinline hkMemoryAllocator& get() {
        return *reinterpret_cast<hkMemoryAllocator*>(DAT_14382a4d0);
    }
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject {
public:
    virtual void vfn08();
    virtual void vfn10();
    virtual void deleteThis() const;

    union {
        long m_refCountAndSize;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };

    __forceinline void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refCountAndSize), nextVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(nextVal) == 0) {
                deleteThis();
            }
        }
    }
};

template <class T>
struct hkRefPtr {
    T* m_pntr;

    __forceinline ~hkRefPtr() {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }
};

template <class T>
struct hkObjArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkObjArray() {
        T* data = m_data;
        for (int32_t i = m_size - 1; i >= 0; --i) {
            data[i].~T();
        }
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

class __declspec(novtable) hkbSetBehaviorCommand : public hkReferencedObject {
public:
    virtual ~hkbSetBehaviorCommand();
    uint64_t unk10;                                   // +0x10
    hkRefPtr<hkReferencedObject> m_unk18;             // +0x18
    hkRefPtr<hkReferencedObject> m_unk20;             // +0x20
    hkObjArray<hkRefPtr<hkReferencedObject> > m_unk28; // +0x28
};

hkbSetBehaviorCommand::~hkbSetBehaviorCommand() {
}
}   // namespace f4m_141debea0
