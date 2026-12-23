// src/f4staging/f4blk_141a60000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <cstdint>

// @f4 0x141a61070
namespace f4m_141a61070 {
typedef unsigned long DWORD;
typedef unsigned short WORD;
typedef unsigned char BYTE;
typedef unsigned long long ULONGLONG;
typedef int BOOL;

struct OSVERSIONINFOEXW
{
    DWORD dwOSVersionInfoSize;
    DWORD dwMajorVersion;
    DWORD dwMinorVersion;
    DWORD dwBuildNumber;
    DWORD dwPlatformId;
    wchar_t szCSDVersion[128];
    WORD wServicePackMajor;
    WORD wServicePackMinor;
    WORD wSuiteMask;
    BYTE wProductType;
    BYTE wReserved;
};

extern "C" __declspec(dllimport) ULONGLONG __stdcall VerSetConditionMask(ULONGLONG ConditionMask, DWORD TypeMask, BYTE Condition);
extern "C" __declspec(dllimport) BOOL __stdcall VerifyVersionInfoW(OSVERSIONINFOEXW* lpVersionInformation, DWORD dwTypeMask, ULONGLONG dwlConditionMask);

namespace {
// src: PC_PDB_2019 0x141a61070
bool IsWindowsVersionOrGreater(unsigned short wMajorVersion, unsigned short wMinorVersion, unsigned short wServicePackMajor)
{
    OSVERSIONINFOEXW osvi = { sizeof(osvi), 0, 0, 0, 0, { 0 }, 0, 0 };
    ULONGLONG const dwlConditionMask = VerSetConditionMask(
        VerSetConditionMask(
            VerSetConditionMask(0, 2, 3), 1, 3), 0x20, 3);
    osvi.dwMajorVersion = wMajorVersion;
    osvi.dwMinorVersion = wMinorVersion;
    osvi.wServicePackMajor = wServicePackMajor;
    return VerifyVersionInfoW(&osvi, 0x23, dwlConditionMask) != 0;
}
}
}   // namespace f4m_141a61070

// @f4 0x141a61300
namespace f4m_141a61300 {
struct Obj_141a61300
{
    int FUN_141a61300();
};

int Obj_141a61300::FUN_141a61300()
{
    return 0;
}
}   // namespace f4m_141a61300

// @f4 0x141a61310
namespace f4m_141a61310 {
extern char DAT_142dfe6e0;
extern const char DAT_142dfe720[];

void FUN_1416de070(void* out, void* buffer, int size);
void FUN_14174d030(void* str, const char* format);
int FUN_1416de030(uint32_t id, void* buffer, const char* file, int line);
void FUN_1416de130(void* str);

void FUN_141a61310()
{
    char buffer[0x200];
    char message[0x20];

    FUN_1416de070(message, buffer, 0x200);
    FUN_14174d030(message, &DAT_142dfe6e0);

    if (FUN_1416de030(0x54e32124, buffer, DAT_142dfe720, 0x90))
        __debugbreak();

    FUN_1416de130(message);
}
}   // namespace f4m_141a61310

// @f4 0x141a61380
namespace f4m_141a61380 {
// FUN_141a61380: reports the maximum temporary buffer needed for decompression.
int FUN_141a61380()
{
    return 0;
}
}   // namespace f4m_141a61380

// @f4 0x141a61390
namespace f4m_141a61390 {
struct Obj_141a61390
{
    int FUN_141a61390();
};

int Obj_141a61390::FUN_141a61390()
{
    return 0;
}
}   // namespace f4m_141a61390

// @f4 0x141a61460
namespace f4m_141a61460 {
class hkaAnimatedReferenceFrame;

class hkaAnnotationTrack
{
public:
    struct Annotation
    {
        hkReal m_time;
        hkStringPtr m_text;
    };

    hkStringPtr m_trackName;
    hkArray<Annotation, hkContainerHeapAllocator> m_annotations;
};

class hkaAnimation : public hkReferencedObject
{
public:
    struct TrackAnnotation
    {
        hkUint16 m_trackID;
        hkaAnnotationTrack::Annotation m_annotation;
    };

    enum AnimationType : int;

    virtual hkUint32 getAnnotations(hkReal startTimeR, hkReal deltaTime, TrackAnnotation* annotations, hkUint32 maxNumAnnotations) const;

    hkEnum<AnimationType, int> m_type;
    hkReal m_duration;
    int m_numberOfTransformTracks;
    int m_numberOfFloatTracks;
    hkRefPtr<const hkaAnimatedReferenceFrame> m_extractedMotion;
    hkArray<hkaAnnotationTrack, hkContainerHeapAllocator> m_annotationTracks;
};

// src: PC_PDB_2019 0x141a61460
hkUint32 hkaAnimation::getAnnotations(hkReal startTimeR, hkReal deltaTime, TrackAnnotation* annotations, hkUint32 maxNumAnnotations) const
{
    if (maxNumAnnotations == 0)
    {
        return 0;
    }

    hkSimdFloat32 startTime;
    startTime.setFromFloat(startTimeR);
    hkSimdFloat32 delta;
    delta.setFromFloat(deltaTime);
    hkSimdFloat32 endTime;
    endTime.setAdd(startTime, delta);
    hkSimdFloat32 duration;
    duration.setFromFloat(m_duration);

    hkSimdFloat32 wrappedEnd;
    wrappedEnd.setSelect(duration.less(endTime), endTime - duration, hkSimdFloat32::getConstant<HK_QUADREAL_MINUS_MAX>());

    hkUint32 numAnnotations = 0;
    // Q14: local reference to m_annotationTracks preserves the original r14/r15 register assignment
    const hkArray<hkaAnnotationTrack, hkContainerHeapAllocator>& tracks = m_annotationTracks;
    const int numTracks = tracks.getSize();
    for (hkUint16 t = 0; t < numTracks; ++t)
    {
        const hkaAnnotationTrack& track = tracks[t];
        const int numTrackAnnotations = track.m_annotations.getSize();
        for (int a = 0; a < numTrackAnnotations; ++a)
        {
            hkSimdFloat32 annotationTime;
            annotationTime.setFromFloat(track.m_annotations[a].m_time);
            hkVector4fComparison inRange;
            inRange.setAnd(annotationTime.less(endTime), annotationTime.greaterEqual(startTime));
            inRange.setOr(inRange, annotationTime.less(wrappedEnd));
            if (inRange.anyIsSet())
            {
                TrackAnnotation& out = annotations[numAnnotations];
                out.m_trackID = t;
                out.m_annotation = track.m_annotations[a];
                // Q14: post-increment in comparison matches original ebp/esi allocation for numAnnotations and a
                if (numAnnotations++ + 1 == maxNumAnnotations)
                {
                    return numAnnotations;
                }
            }
        }
    }
    return numAnnotations;
}
}   // namespace f4m_141a61460

// @f4 0x141a61650
namespace f4m_141a61650 {
bool FUN_141a61650()
{
    return false;
}
}   // namespace f4m_141a61650

// @f4 0x141a61660
namespace f4m_141a61660 {
struct Obj_141a61660
{
    void* FUN_141a61660();
};

void* Obj_141a61660::FUN_141a61660()
{
    return 0;
}
}   // namespace f4m_141a61660

// @f4 0x141a61670
namespace f4m_141a61670 {
struct Obj_141a61670
{
    void FUN_141a61670();
};

void Obj_141a61670::FUN_141a61670()
{
}
}   // namespace f4m_141a61670

// @f4 0x141a618c0
namespace f4m_141a618c0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

void FUN_141a84440(unsigned __int64, unsigned __int64);

// hkArrayUtil::constructWithArray<hkaAnnotationTrack> in the 2019 PC symbols; placeholder name kept (template: hkArrayUtil::constructWithArray<hkaAnnotationTrack>)
void FUN_141a618c0(unsigned __int64 apArg1, int apArg2, unsigned __int64 apArg3)
{
    if (apArg2 > 0)
    {
        unsigned __int64 cur = apArg1;
        unsigned __int64 cur2 = (unsigned int)apArg2;
        do
        {
            if (cur != 0)
            {
                FUN_141a84440(cur, (apArg3 - apArg1) + cur);
            }
            cur = cur + 0x18;
            cur2 = cur2 - 1;
        } while ((cur2) != 0);
    }
}
}   // namespace f4m_141a618c0

// @f4 0x141a61920
namespace f4m_141a61920 {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
};

void FUN_1414b0180(void*, void*);

void* FUN_141a61920(Object2* apArg1, Object* apArg2)
{
    apArg1->m0 = apArg2->m0;
    FUN_1414b0180(&apArg1->m8, &apArg2->m8);
    return apArg1;
}
}   // namespace f4m_141a61920

// @f4 0x141a61bc0
namespace f4m_141a61bc0 {
// src: PC_PDB_2019 0x14165cd30 (twin 0x141a61bc0)

struct hkRefObj_141a61bc0 {
    void* vftable;
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_refAndFlags;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal + 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal - 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                typedef void (*DtorFn)(const hkRefObj_141a61bc0*);
                reinterpret_cast<DtorFn*>(vftable)[3](this);
            }
        }
    }
};

struct hkRefPtr_141a61bc0 {
    const hkRefObj_141a61bc0* m_pntr;

    void FUN_141a61bc0(const hkRefPtr_141a61bc0& rp) {
        if (rp.m_pntr) {
            rp.m_pntr->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = rp.m_pntr;
    }
};

void call_141a61bc0(hkRefPtr_141a61bc0* a, const hkRefPtr_141a61bc0& b) {
    a->FUN_141a61bc0(b);
}
}   // namespace f4m_141a61bc0

// @f4 0x141a61c60
namespace f4m_141a61c60 {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
};

void FUN_1414b0210(void*, void*);

void* FUN_141a61c60(Object2* apArg1, Object* apArg2)
{
    apArg1->m0 = apArg2->m0;
    FUN_1414b0210(&apArg1->m8, &apArg2->m8);
    return apArg1;
}
}   // namespace f4m_141a61c60

// @f4 0x141a61dc0
namespace f4m_141a61dc0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_141a61dc0 {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141a61dc0
template <>
hkResult hkArrayBase<Elem_141a61dc0>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_141a61dc0)));
    }
    return hkResult(0);
}
}   // namespace f4m_141a61dc0

// @f4 0x141a61e10
namespace f4m_141a61e10 {
struct HashSlot
{
    uint32_t value;
};

struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void FUN_1414d7140(HashSlot* slot, void* key, HashTable* table, int capacity, int mode);

HashSlot* FUN_141a61e10(HashTable* table, HashSlot* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140(slot, key, table, capacity, 0x18);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141a61e10

// @f4 0x141a61e60
namespace f4m_141a61e60 {
class hkStringPtr {
public:
    hkStringPtr& operator=(const hkStringPtr& string);

    const char* m_stringAndFlag;  // 00
};

struct Annotation_141a61e60 {
    float m_time;          // 00
    hkStringPtr m_text;    // 08
};

// src: PC_PDB_2019 0x141a61e60 (hkArrayBase<hkaAnnotationTrack::Annotation>::copy)
// Assigns n annotations from src to dst.
void FUN_141a61e60(Annotation_141a61e60* dst, const Annotation_141a61e60* src, int n)
{
    for (int i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
}
}   // namespace f4m_141a61e60
