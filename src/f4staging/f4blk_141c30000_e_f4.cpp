// src/f4staging/f4blk_141c30000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <stdlib.h>

// @f4 0x141c3e4c0
namespace f4m_141c3e4c0 {
extern __declspec(thread) int32_t DAT_146a8c9c0;
struct MemoryContextScope {
    MemoryContextScope(int32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    int32_t saved;
};

struct MemAccess;
class MemoryManager {
public:
    friend struct MemAccess;
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
protected:
    static void UpdateInitState(char* mgr, unsigned int* state);
};

extern char DAT_1438cc980;
extern unsigned int DAT_1438cce00;

struct MemAccess {
    static void Update() { MemoryManager::UpdateInitState(&DAT_1438cc980, &DAT_1438cce00); }
};

class NiObject {
public:
    virtual void Slot0();
    char pad[8];
};
class NiAVObject;
class NiInterpolator : public NiObject {
public:
    char pad1[8];
};

class NiLookAtInterpolator : public NiInterpolator {
public:
    enum Axis { X, Y, Z };
    NiLookAtInterpolator(NiAVObject* apLookAt, Axis aeAxis, bool abFlip) throw();
    static NiObject* CreateObject();
    static void* operator new(size_t size) {
        if (DAT_1438cce00 != 2)
            MemAccess::Update();
        return ((MemoryManager*)&DAT_1438cc980)->Allocate(size, 0, false);
    }
    char pad2[0x68 - 24];
};

// src: PC_PDB_2019 0x141c3e4c0
NiObject* NiLookAtInterpolator::CreateObject()
{
    MemoryContextScope scope(0x74);
    return new NiLookAtInterpolator(0, X, false);
}
}   // namespace f4m_141c3e4c0

// @f4 0x141c3e560
namespace f4m_141c3e560 {
class NiAVObject;
class BSFixedString {
    const char* text;
public:
    BSFixedString();
    ~BSFixedString();
};
class NiInterpolator {
public:
protected:
    NiInterpolator();
public:
    virtual ~NiInterpolator();
    virtual void DeleteThis();
    long m_uiRefCount;
    void DecRefCount() {
        unsigned newRefCount = _InterlockedDecrement(&m_uiRefCount);
        if (newRefCount == 0) DeleteThis();
    }
    char state[12];
};
template<class T> class NiPointer {
    T* m_pObject;
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    void operator=(T* value) {
        if (value != m_pObject) {
            T* previous = m_pObject;
            m_pObject = value;
            if (value) _InterlockedIncrement(&value->m_uiRefCount);
            if (previous) previous->DecRefCount();
        }
    }
};
struct NiPoint3 {
    float x, y, z;
    NiPoint3& operator=(const NiPoint3& rhs) {
        x = rhs.x; y = rhs.y; z = rhs.z; return *this;
    }
};
struct NiQuaternion { float w, x, y, z; };
extern const NiPoint3 DAT_14384a538;
extern const NiQuaternion DAT_145c0a848;
extern const float DAT_142e1ce4c;
struct NiQuatTransform {
    NiPoint3 translation;
    NiQuaternion rotation;
    float scale;
    NiQuatTransform() {
        translation = DAT_14384a538;
        rotation = DAT_145c0a848;
        scale = DAT_142e1ce4c;
    }
};
template<class T, class Owner> struct NiTFlags {
    T flags;
    explicit NiTFlags(T value) : flags(value) {}
};
class NiLookAtInterpolator : public NiInterpolator {
public:
    enum Axis { X, Y, Z };
    virtual ~NiLookAtInterpolator();
    NiTFlags<unsigned short, NiLookAtInterpolator> m_uFlags;
    NiAVObject* m_pkLookAt;
    BSFixedString m_kLookAtName;
    NiQuatTransform m_kTransformValue;
    NiPointer<NiInterpolator> m_aspInterpolators[3];
    NiLookAtInterpolator(NiAVObject*, Axis, bool);
};

// src: PC_PDB_2019 0x141c3e560
NiLookAtInterpolator::NiLookAtInterpolator(NiAVObject* pkLookAt, Axis eAxis, bool bFlip)
    : m_uFlags(0), m_pkLookAt(pkLookAt)
{
    if (bFlip) m_uFlags.flags |= 1;
    else m_uFlags.flags &= ~1;
    m_uFlags.flags = static_cast<unsigned short>((m_uFlags.flags & ~6) | (eAxis << 1));
    m_aspInterpolators[0] = 0;
    m_aspInterpolators[1] = 0;
    m_aspInterpolators[2] = 0;
}
}   // namespace f4m_141c3e560

// @f4 0x141c3e6a0
namespace f4m_141c3e6a0 {
class BSFixedString {
public:
    const char* data;
    BSFixedString(const char*);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString&);
};
extern unsigned int DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
extern const char DAT_142c4bb83[];
extern void DAT_142b57d10();
class NiObject {
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    long m_uiRefCount;
    void DecRefCount() {
        unsigned int newRefCount = _InterlockedDecrement(&m_uiRefCount);
        if (newRefCount == 0) DeleteThis();
    }
};
class NiInterpolator : public NiObject {
public:
    float m_fLastTime;
    virtual ~NiInterpolator();
};
template<class T> class NiPointer {
public:
    T* pObject;
    ~NiPointer() { T* object = pObject; if(object) object->DecRefCount(); }
};
class NiAVObject;
struct NiQuatTransform { float rotation[4]; float translation[3]; float scale; };
class NiLookAtInterpolator : public NiInterpolator {
public:
    unsigned short m_uFlags;
    NiAVObject* m_pkLookAt;
    BSFixedString m_kLookAtName;
    NiQuatTransform m_kTransformValue;
    NiPointer<NiInterpolator> m_aspInterpolators[3];
    virtual ~NiLookAtInterpolator();
};
// src: PC_PDB_2019 0x141c3e6a0
NiLookAtInterpolator::~NiLookAtInterpolator()
{
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        new(&DAT_1458d4170) BSFixedString(DAT_142c4bb83);
        atexit(DAT_142b57d10);
    }
    m_kLookAtName = DAT_1458d4170;
}


}   // namespace f4m_141c3e6a0
