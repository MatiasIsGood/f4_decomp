// src/f4staging/f4blk_140680000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <stddef.h>
#include <stdint.h>

// @f4 0x140685000
namespace f4m_140685000 {
class BSFaceGenMorphData;

int FUN_140685000(const BSFaceGenMorphData*)
{
    return 0;
}
}   // namespace f4m_140685000

// @f4 0x140685010
namespace f4m_140685010 {
class BSFaceGenMorphData;

int FUN_140685010(const BSFaceGenMorphData*)
{
    return 0;
}
}   // namespace f4m_140685010

// @f4 0x140685020
namespace f4m_140685020 {
class BSFaceGenMorphData;

int FUN_140685020(const BSFaceGenMorphData*)
{
    return 0;
}
}   // namespace f4m_140685020

// @f4 0x140685030
namespace f4m_140685030 {
class BSFaceGenMorphData;

int FUN_140685030(const BSFaceGenMorphData*)
{
    return 0;
}
}   // namespace f4m_140685030

// @f4 0x140685040
namespace f4m_140685040 {
class BSFaceGenMorphData;

int FUN_140685040(const BSFaceGenMorphData*)
{
    return 0;
}
}   // namespace f4m_140685040

// @f4 0x140685050
namespace f4m_140685050 {
class BSFaceGenMorphData;

int FUN_140685050(const BSFaceGenMorphData*)
{
    return 0;
}
}   // namespace f4m_140685050

// @f4 0x140685060
namespace f4m_140685060 {
class BSFaceGenMorphData;

int FUN_140685060(const BSFaceGenMorphData*)
{
    return 0;
}
}   // namespace f4m_140685060

// @f4 0x140685070
namespace f4m_140685070 {
class BSFaceGenMorphData;

int FUN_140685070(const BSFaceGenMorphData*)
{
    return 0;
}
}   // namespace f4m_140685070

// @f4 0x140685080
namespace f4m_140685080 {
class BSFaceGenMorphData;

int FUN_140685080(const BSFaceGenMorphData*)
{
    return 0;
}
}   // namespace f4m_140685080

// @f4 0x140685090
namespace f4m_140685090 {
class BSFaceGenMorphData;

int FUN_140685090(const BSFaceGenMorphData*)
{
    return 0;
}
}   // namespace f4m_140685090

// @f4 0x1406850a0
namespace f4m_1406850a0 {
class BSFaceGenMorphData;

int FUN_1406850a0(const BSFaceGenMorphData*)
{
    return 0;
}
}   // namespace f4m_1406850a0

// @f4 0x1406850b0
namespace f4m_1406850b0 {
class BSFaceGenMorphData;

int FUN_1406850b0(const BSFaceGenMorphData*)
{
    return 0;
}
}   // namespace f4m_1406850b0

// @f4 0x1406850c0
namespace f4m_1406850c0 {
class BSFaceGenMorphData;

int FUN_1406850c0(const BSFaceGenMorphData*)
{
    return 0;
}
}   // namespace f4m_1406850c0

// @f4 0x1406850d0
namespace f4m_1406850d0 {
class BSFaceGenMorphData;

int FUN_1406850d0(const BSFaceGenMorphData*)
{
    return 0;
}
}   // namespace f4m_1406850d0

// @f4 0x1406850e0
namespace f4m_1406850e0 {
class BSFaceGenMorphData;

int FUN_1406850e0(const BSFaceGenMorphData*)
{
    return 0;
}
}   // namespace f4m_1406850e0

// @f4 0x1406850f0
namespace f4m_1406850f0 {
class BSFaceGenMorphData;

int FUN_1406850f0(const BSFaceGenMorphData*)
{
    return 0;
}
}   // namespace f4m_1406850f0

// @f4 0x140685100
namespace f4m_140685100 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_140685100 {
    uint8_t unknown0[64];
    int value;
};

// Reads the value through argument 1.
int FUN_140685100(Owner_140685100* p) { return p->value; }
}   // namespace f4m_140685100

// @f4 0x140685110
namespace f4m_140685110 {
// Returns the object itself.
void* FUN_140685110(void* self) { return self; }
}   // namespace f4m_140685110

// @f4 0x140685120
namespace f4m_140685120 {
void FUN_141b6f1e0(void* apThis);

void* FUN_140685120(void* apThis)
{
	FUN_141b6f1e0(apThis);
	return apThis;
}
}   // namespace f4m_140685120

// @f4 0x140685150
namespace f4m_140685150 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140685150(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140685150

// @f4 0x1406851a0
namespace f4m_1406851a0 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void FUN_14000e040(DispatchSink* sink, Record* record);

bool FUN_1406851a0(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1406851a0

// @f4 0x1406852d0
namespace f4m_1406852d0 {
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
    void DecRefCount()
    {
        unsigned int uiNewRefCount = _InterlockedDecrement((long*)&m_uiRefCount);
        if (uiNewRefCount == 0)
            DeleteThis();
    }

    unsigned int m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer& operator=(const NiPointer& ptr)
    {
        return operator=(ptr.m_pObject);
    }

    NiPointer& operator=(T* pObject)
    {
        if (m_pObject != pObject)
        {
            T* pOld = m_pObject;
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};
// A matrix row. Assignment goes through the by-value setter: the game copies the first component through a general
// register and the other three through SSE registers, which is how this forwarding compiles.
class __declspec(align(16)) NiPoint4
{
public:
    NiPoint4& operator=(const NiPoint4& src)
    {
        Set(src.x, src.y, src.z, src.w);
        return *this;
    }

    void Set(float fX, float fY, float fZ, float fW)
    {
        x = fX;
        y = fY;
        z = fZ;
        w = fW;
    }

    float x;
    float y;
    float z;
    float w;
};

class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiCloningProcess;
class NiNode;

class NiObjectNET : public NiRefObject
{
public:
    const char* m_kName;
    void* m_spControllers;
    void* pExtra;
};

class NiBound
{
public:
    NiPoint3 m_kCenter;
    float m_fRadius;
};

class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    void* m_spCollisionObject;
    unsigned __int64 m_uFlags;
    unsigned __int64 uiUserData;
    float fFadeAmount;
    unsigned char eMultType;
    unsigned char cMeshLODFadingLevel;
    unsigned char ucCurrentMeshLODLevel;
    unsigned char ucPreviousMeshLODLevel;
};

// NiTObjectArray<NiPointer<NiAVObject> >
class NiAVObjectArray
{
public:
    virtual ~NiAVObjectArray();

    NiPointer<NiAVObject>* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

class NiNode : public NiAVObject
{
public:
    void CopyMembers(NiNode* apDest, NiCloningProcess& arCloneData);

    NiAVObjectArray m_kChildren;
    unsigned int DirtyState;
    float fMeshLODFadeAmount;
};

class BSFaceGenAnimationData : public NiRefObject
{
};

namespace BSModelDB
{
    struct DBTraits;
}

namespace BSResource
{
    template <class TRAITS>
    class EntryDB;

    template <class TRAITS, class DB>
    class EntryDBTraits
    {
    public:
        struct CArgs;
    };

    template <class T, class ARGS>
    class Entry
    {
    public:
        void IncRef() { _InterlockedIncrement((long*)&uiRefCount); }

        void* pNext;
        unsigned int uiState;
        unsigned int uiRefCount;
    };

    // A counted handle to a resource entry. Assigning a raw entry pointer takes over a reference the caller
    // already added.
    template <class T, class DB>
    class RHandleType
    {
    public:
        RHandleType& operator=(const RHandleType& arRHS)
        {
            T* pEntry = arRHS.pEntry;
            if (pEntry)
                pEntry->IncRef();
            return operator=(pEntry);
        }

        RHandleType& operator=(T* apEntry);

        T* pEntry;
    };
}

typedef BSResource::EntryDB<BSModelDB::DBTraits> ModelDB;
typedef BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, ModelDB>::CArgs> ModelEntry;

class BSFaceGenNiNode : public NiNode
{
public:
    void CopyMembers(BSFaceGenNiNode* apDest, NiCloningProcess& arCloneData);

    NiMatrix3 BaseRotation;
    NiPointer<BSFaceGenAnimationData> spAnimationData;
    float fLastTime;
    unsigned short usFlags;
    BSResource::RHandleType<ModelEntry, ModelDB> SourceModel;
};

// src: PC_PDB_2019 0x1406852d0
void BSFaceGenNiNode::CopyMembers(BSFaceGenNiNode* apDest, NiCloningProcess& arCloneData)
{
    if (!apDest)
        return;

    NiNode::CopyMembers(apDest, arCloneData);
    apDest->spAnimationData = spAnimationData;
    apDest->BaseRotation = BaseRotation;
    apDest->usFlags = usFlags;
    apDest->fLastTime = fLastTime;
    if (SourceModel.pEntry)
        apDest->SourceModel = SourceModel;
}
}   // namespace f4m_1406852d0

// @f4 0x140685420
namespace f4m_140685420 {
extern __declspec(align(16)) const float DAT_143848810[4];
extern __declspec(align(16)) const float DAT_143848820[4];
extern __declspec(align(16)) const float DAT_143848830[4];

struct Matrix_140685420 {
    Matrix_140685420()
    {
        _mm_store_ps(entry[0], _mm_load_ps(DAT_143848810));
        _mm_store_ps(entry[1], _mm_load_ps(DAT_143848820));
        _mm_store_ps(entry[2], _mm_load_ps(DAT_143848830));
    }

    __declspec(align(16)) float entry[3][4];
};

extern bool DAT_1437341d0;

struct AnimationPointer_140685420 {
    AnimationPointer_140685420() : object(0) {}

    void* object;
};

struct ModelHandle_140685420 {
    ModelHandle_140685420() : entry(0) {}

    void* entry;
};

// src: PC_PDB_2019 0x141b98920
class NiNode {
public:
    NiNode(uint32_t childCount);  // src: PC_PDB_2019 0x141b98920
    virtual ~NiNode(); // src: PC_PDB_2019 0x141b989c0

    char unk08[0x138];
};

// src: RTTI
class BSFaceGenNiNode : public NiNode {
public:
    BSFaceGenNiNode();

    Matrix_140685420 BaseRotation;
    AnimationPointer_140685420 spAnimationData;
    float fLastTime;
    uint16_t usFlags;
    ModelHandle_140685420 SourceModel;
};

// src: PC_PDB_2019 0x140685420
BSFaceGenNiNode::BSFaceGenNiNode()
    : NiNode(0),
      fLastTime(-1.0f),
      usFlags((DAT_1437341d0 ? 0x80 : 0) | 0xc)
{
}
}   // namespace f4m_140685420

// @f4 0x1406854b0
namespace f4m_1406854b0 {
class NiAVObject;

class NiMatrix3 { public: float m[9]; };

class NiRefObject {

public:

    virtual ~NiRefObject();

    virtual void DeleteThis();

    volatile long m_uiRefCount;

};

template <class T> class NiPointer {

public:

    T* m_pObject;

    ~NiPointer() {

        T* p = m_pObject;

        if (p) {

            uint32_t newRefCount = _InterlockedDecrement(&p->m_uiRefCount);

            if (newRefCount == 0)

                p->DeleteThis();

        }

    }

};

class BSFaceGenAnimationData : public NiRefObject {

public:

    ~BSFaceGenAnimationData();

};

class NiNode {

public:

    virtual ~NiNode();

    uint8_t unk008[0x138];

};

class DoClearMorphingData {

public:

    uint8_t unk0;

};

namespace BSVisit {

    enum BSVisitControl { BSVC_CONTINUE = 0, BSVC_SKIP = 1, BSVC_STOP = 2 };

    template <class F> BSVisitControl TraverseScenegraphGeometries(NiAVObject* apObject, F& arFunctor);

}

namespace BSModelDB { struct DBTraits {}; }

namespace BSResource {

    struct EntryBase;

    template <class D> class EntryDB;

    template <class D, class DB> struct EntryDBTraits { struct CArgs {}; };

    template <class T, class A> class Entry {};

    struct EntryDBBaseUtil {

        static bool ReleaseEntryAction(EntryBase* apEntry);

    };

    template <class T> class EntryQueue {

    public:

        void* pHead;

        void* pTail;

        uint32_t uiCount;

        void Push(T* apEntry);

    };

}

typedef BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs> ModelEntry;

namespace BSResource {

    template <class T, uint32_t N> class EntryBucketQueue {

    public:

        EntryQueue<T> Buckets[N];

        volatile uint32_t uiStep;

        // Puts the entry in the bucket before the current step.

        void Push(T* apEntry) {

            const size_t ruiPrev = uiStep + (N - 1);

            Buckets[ruiPrev & (N - 1)].Push(apEntry);

        }

    };

    template <> class EntryDB<BSModelDB::DBTraits> {

    public:

        uint8_t unk000[0x88700];

        EntryBucketQueue<ModelEntry, 512> ReleaseQueue;

    };

}

extern "C" BSResource::EntryDB<BSModelDB::DBTraits>* DAT_1458cd0a0;

namespace BSResource {

    template <class T, class DB> class RHandleType {

    public:

        T* pEntry;

        ~RHandleType() {

            T* p = this->pEntry;

            if (p) {

                DB* pDB = DAT_1458cd0a0;

                if (EntryDBBaseUtil::ReleaseEntryAction((EntryBase*)p)) {

                    pDB->ReleaseQueue.Push(p);

                }

            }

        }

    };

}

class BSFaceGenNiNode : public NiNode {

public:

    __declspec(nothrow) virtual ~BSFaceGenNiNode();

    NiMatrix3 BaseRotation;

    uint8_t unk164[0xc];

    NiPointer<BSFaceGenAnimationData> spAnimationData;

    float fLastTime;

    uint16_t usFlags;

    BSResource::RHandleType<ModelEntry, BSResource::EntryDB<BSModelDB::DBTraits> > SourceModel;

};

// src: PC_PDB_2019 0x1406854b0

BSFaceGenNiNode::~BSFaceGenNiNode() {

    DoClearMorphingData kClear;

    BSVisit::TraverseScenegraphGeometries<DoClearMorphingData>((NiAVObject*)this, kClear);

}
}   // namespace f4m_1406854b0

// @f4 0x140685560
namespace f4m_140685560 {
// A reference-counted object that frees itself.  src: reasoned name
struct RefObject {
    virtual void Unknown00();
    virtual void DeleteThis() = 0;  // vtable +0x8
    volatile long refCount;
};

// An object holding a counted pointer at +0x170.  src: reasoned name
struct Holder {
    char unknown000[0x170];
    RefObject* object;

    void FUN_140685560(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
void Holder::FUN_140685560(RefObject* other)
{
    RefObject* old = object;
    if (old != other) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
}
}   // namespace f4m_140685560

// @f4 0x1406855a0
namespace f4m_1406855a0 {
// One row of a rotation (four floats).
struct M55A0Row {
    float x;   // 00
    float y;   // 04
    float z;   // 08
    float w;   // 0C

    void Set(float newX, float newY, float newZ, float newW)
    {
        x = newX;
        y = newY;
        z = newZ;
        w = newW;
    }

    M55A0Row& operator=(const M55A0Row& other)
    {
        Set(other.x, other.y, other.z, other.w);
        return *this;
    }
};

// A rotation matrix (three rows).
struct M55A0Matrix {
    M55A0Row rows[3];   // 00
};

// The object whose rotation is set.
struct M55A0Object {
    char unk000[0x30];          // 000
    M55A0Matrix current;        // 030
    char unk060[0xE0];          // 060
    M55A0Matrix target;         // 140
    char unk170[0x0C];          // 170
    uint16_t flags;             // 17C (bit 3: rotation set)
};

// src: reasoned name (sets an object's rotation; the real name is not known yet).
// Stores the rotation as the target, marks it set and makes it the current rotation too.
void FUN_1406855a0(M55A0Object* object, const M55A0Matrix* rotation)
{
    object->target = *rotation;
    object->flags |= 8;
    object->current = object->target;
}
}   // namespace f4m_1406855a0

// @f4 0x1406856d0
namespace f4m_1406856d0 {
// Updates the face node downward: its morphs first unless it is culled, then as any node.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

class NiUpdateData;

// src: RTTI (NiAVObject); flags and GetAppCulled after CommonLibF4 NiAVObject.h
class NiAVObject
{
public:
    virtual ~NiAVObject();

    bool GetAppCulled() const { return flags & 1; }

    unsigned char unknown008[0x100];
    uint64_t flags;   // 108
};

// src: RTTI (NiNode)
class NiNode : public NiAVObject
{
public:
    void FUN_141b99210(NiUpdateData& data, uint32_t flags);   // NiNode's UpdateDownwardPass
};

// src: RTTI (BSFaceGenNiNode)
class BSFaceGenNiNode : public NiNode
{
public:
    void FUN_1406856d0(NiUpdateData& data, uint32_t updateFlags);   // UpdateDownwardPass (src: CommonLibF4 NiAVObject.h, slot 30)
    void FUN_140686040(NiUpdateData& data);                          // updates the morphs
};

void BSFaceGenNiNode::FUN_1406856d0(NiUpdateData& data, uint32_t updateFlags)
{
    if (!GetAppCulled())
        FUN_140686040(data);
    NiNode::FUN_141b99210(data, updateFlags);
}
}   // namespace f4m_1406856d0

// @f4 0x140685870
namespace f4m_140685870 {
extern unsigned char DAT_1437341e0[];
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

extern void FUN_141b0f450(unsigned char* a, unsigned int* b);
extern void* FUN_141b0e470(unsigned char* a);
extern void* FUN_141b13f70(void* heap, size_t size, unsigned int alignment);
extern void FUN_140685980(void* self, void* root, void* tri, void* map, bool warn);
extern void FUN_140686d70(void* base);

// Entry in the scatter table: the key and value precede the chain link.
struct ScatterEntry
{
    void* key;
    void* value;
    ScatterEntry* pNext;
};

// Shared scatter-table header, followed by the scrap allocator in the map.
struct ScatterBase
{
    uint32_t reserved;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    void* pTerminator;
    void* pThreadScrapHeap;
    ScatterEntry* pTable;
};

struct BoneMap
{
    void* allocator;
    ScatterBase base;

    explicit BoneMap(uint32_t minSize)
    {
        uint32_t size = 1;
        uint32_t maxShift = 31;
        while (size < minSize && maxShift--)
            size <<= 1;
        base.uiSize = size;
        base.uiFree = size;
        base.uiLastFree = size;
        base.pTerminator = (void*)DAT_1437341e0;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        base.pThreadScrapHeap = FUN_141b0e470(DAT_1438cc980);
        void* table = FUN_141b13f70(base.pThreadScrapHeap, (size_t)base.uiSize * sizeof(ScatterEntry), 16);
        base.pTable = (ScatterEntry*)table;
        if (table)
        {
            uint32_t count = base.uiSize;
            if (count)
            {
                ScatterEntry* entry = (ScatterEntry*)table;
                do
                {
                    entry->pNext = 0;
                    ++entry;
                } while (--count);
            }
        }
    }
};

// src: PC_PDB_2019 0x140685870
struct NiNode;
struct BSTriShape;
struct BSFaceGenNiNode
{
    void FixSkinInstances(NiNode* apRoot, BSTriShape* apTri, bool abWarnOnFail);
};

void BSFaceGenNiNode::FixSkinInstances(NiNode* apRoot, BSTriShape* apTri, bool abWarnOnFail)
{
    BoneMap boneMap(0x80);

    FUN_140685980(this, apRoot, apTri, &boneMap, abWarnOnFail);
    FUN_140686d70(&boneMap.base);
}
}   // namespace f4m_140685870

// @f4 0x140685980
namespace f4m_140685980 {
// addr: 0x140685980
// src: public symbol name, PC_PDB_2019 0x140685980
// BSFaceGenNiNode::FixSkinInstances(apRoot, apTri, arBoneMap, abWarnOnFail)

class NiNode_140685980;
class NiAVObject_140685980;
class NiExtraData_140685980;
class BoneMap_140685980;

struct BSFixedString_140685980
{
    void* pData;
};

extern BSFixedString_140685980 DAT_145a00ea0;

enum ForEachResult_140685980
{
    kStop_140685980 = 0,
    kContinue_140685980 = 1
};

struct BoneArray_140685980
{
    NiAVObject_140685980** data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;

    NiAVObject_140685980** range(NiAVObject_140685980**& e) { uint32_t n = size; NiAVObject_140685980** b = 0; if (n) b = data; e = 0; if (n) e = data + n; return b; }
};

class BSFaceGenNiNode_140685980;

struct BSSkinInstance_140685980
{
    char pad00[0x10];
    BoneArray_140685980 kBones;             // 0x10
    char pad28[0x20];
    BSFaceGenNiNode_140685980* pRootParent; // 0x48
};

// captures of the per-bone functor
struct FixSkinLambda_140685980
{
    NiExtraData_140685980** ppExtra;
    int* piIndex;
    BoneMap_140685980* pBoneMap;
    NiNode_140685980** ppRoot;
    BSSkinInstance_140685980** ppSkin;
};

ForEachResult_140685980 FUN_140686270(FixSkinLambda_140685980* apThis, NiAVObject_140685980*& arBone);

class BSTriShape_140685980
{
public:
    // NiObjectNET::GetExtraData
    NiExtraData_140685980* FUN_141b97a10(const BSFixedString_140685980& arName) const;
    char pad00[0x140];
    BSSkinInstance_140685980* pSkin;        // 0x140
};

class BSFaceGenNiNode_140685980
{
public:
    void FUN_140685980(NiNode_140685980* apRoot, BSTriShape_140685980* apTri, BoneMap_140685980& arBoneMap, bool abWarnOnFail);
};

void BSFaceGenNiNode_140685980::FUN_140685980(NiNode_140685980* apRoot, BSTriShape_140685980* apTri, BoneMap_140685980& arBoneMap, bool abWarnOnFail)
{
    if (apTri)
    {
        BSSkinInstance_140685980* pskin = apTri->pSkin;
        if (pskin)
        {
            int I = 0;
            NiExtraData_140685980* pextra = apTri->FUN_141b97a10(DAT_145a00ea0);
            FixSkinLambda_140685980 kFunctor;
            kFunctor.ppExtra = &pextra;
            kFunctor.piIndex = &I;
            kFunctor.pBoneMap = &arBoneMap;
            kFunctor.ppRoot = &apRoot;
            kFunctor.ppSkin = &pskin;
            NiAVObject_140685980** pEnd;
            NiAVObject_140685980** it = pskin->kBones.range(pEnd);
            for (; it != pEnd; ++it)
            {
                if (FUN_140686270(&kFunctor, *it) != kContinue_140685980)
                {
                    break;
                }
            }
            pskin->pRootParent = this;
        }
    }
}
}   // namespace f4m_140685980

// @f4 0x140685c80
namespace f4m_140685c80 {
// The morph weights of a face (54 of them, from +0x18).
struct FaceMorphWeights {
    char unk00[0x18];       // 00
    float weights[0x36];    // 18

    // A weight, or zero past the end.
    float Get(uint32_t index) const { return index < 0x36 ? weights[index] : 0.0f; }
};

// The face being morphed: its weights at +0x170.
struct FaceMorphSource {
    char unk000[0x170];             // 000
    FaceMorphWeights* morphs;       // 170
};

// The morph target: what is applied and where.
struct FaceMorphTarget {
    void* unk00;            // 00
    char unk08[0x18];       // 08
    void* target;           // 20
};

void FUN_140683c90(void* target, int64_t count, const uint32_t* indices, const float* weights, void* unk);  // applies morphs

// src: reasoned name (applies a face's active morphs; the real name is not known yet).
// Collects the morphs whose weight is above zero and at most one, then applies them to the target.
void FUN_140685c80(FaceMorphSource* source, FaceMorphTarget* target)
{
    uint32_t indices[0x36];
    float weights[0x36];
    uint32_t* index = indices;
    float* weight = weights;
    for (uint32_t i = 0; i < 0x36; ++i) {
        const float value = source->morphs->Get(i);
        if (value > 0.0f && !(value > 1.0f)) {
            *index++ = i;
            *weight++ = value;
        }
    }
    FUN_140683c90(target->target, index - indices, indices, weights, target->unk00);
}
}   // namespace f4m_140685c80

// @f4 0x140685e30
namespace f4m_140685e30 {
class BSTriShape;

class BSFaceGenMorphDataHead
{
public:
    void ApplyMorphs(unsigned int aeCount, unsigned int* apWhich, float* apValues, BSTriShape* apTri);
};

namespace BSFaceGenUtils
{
    BSFaceGenMorphDataHead* GetFaceGenMorphDataHead(BSTriShape* apTri);
}

class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual BSTriShape* AsTriShape();   // 0x50
};

class NiNode
{
public:
    char pad[0x128];
    NiAVObject** m_children;    // 0x128
    unsigned short m_capacity;  // 0x130
    unsigned short m_size;      // 0x132
};

class BSFaceGenNiNode : public NiNode
{
public:
    void ApplyMorphToChildren(unsigned int aeWhich, float afModifierValue);
};

// src: PC_PDB_2019 0x140685e30
void BSFaceGenNiNode::ApplyMorphToChildren(unsigned int aeWhich, float afModifierValue)
{
    unsigned int count = m_size;
    for (unsigned int i = 0; i < count; i++) {
        NiAVObject* child = m_children[i];
        if (child) {
            BSTriShape* tri = child->AsTriShape();
            if (tri) {
                BSFaceGenMorphDataHead* head = BSFaceGenUtils::GetFaceGenMorphDataHead(tri);
                if (head)
                    head->ApplyMorphs(1, &aeWhich, &afModifierValue, tri);
            }
        }
    }
}
}   // namespace f4m_140685e30

// @f4 0x140685ed0
namespace f4m_140685ed0 {
extern "C" void* FUN_140687d80(void* self);
extern "C" bool FUN_140683e40(void* self, uint8_t a);

struct Cls_140685ed0 {
    uint8_t unk00[0x128];
    void** unk128;
    uint8_t unk130[2];
    uint16_t unk132;
};

extern "C" bool FUN_140685ed0(Cls_140685ed0* self, uint8_t a)
{
    uint32_t count = self->unk132;
    bool found = false;
    uint32_t i = 0;
    if (count != 0) {
        do {
            void* ptr = self->unk128[i];
            if (ptr != nullptr) {
                void** vtbl = *reinterpret_cast<void***>(ptr);
                void* r = reinterpret_cast<void*(*)(void*)>(vtbl[0xa])(ptr);
                if (r != nullptr) {
                    void* r2 = FUN_140687d80(r);
                    if (r2 != nullptr) {
                        if (FUN_140683e40(r2, a)) {
                            i = count;
                            found = true;
                        }
                    }
                }
            }
            ++i;
        } while (i < count);
    }
    return found;
}
}   // namespace f4m_140685ed0

// @f4 0x140685f80
namespace f4m_140685f80 {
struct Object_140685f80 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void* unk48();
    virtual void* unk50();
};

struct Table_140685f80 {
    uint8_t unk000[0x128];
    Object_140685f80** entries;
    uint8_t unk130[0x2];
    uint16_t count;
};

extern uint8_t DAT_145a00ef0;

void* FUN_140687d80(void* object);
void* FUN_141b97a10(void* object, void* type);
void FUN_1406845c0(void* target, void* source);

void FUN_140685f80(Table_140685f80* table)
{
    uint16_t count = table->count;
    for (uint32_t i = 0; i < count; ++i)
    {
        Object_140685f80* entry = table->entries[i];
        if (entry == 0)
            continue;

        void* something = entry->unk50();
        if (something == 0)
            continue;

        void* found = FUN_140687d80(something);
        if (found == 0)
            continue;

        void* typed = FUN_141b97a10(something, &DAT_145a00ef0);
        if (typed == 0)
            continue;

        FUN_1406845c0(typed, something);
    }
}
}   // namespace f4m_140685f80
