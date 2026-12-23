// src/f4staging/f4blk_1404f0000_5_f5_mbstarray-nipoint3a-nipoint3math-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "OBJ_REFR.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include <string.h>
#include "BSUntypedPointerHandle_21_5.h"
#include "SCRIPT_PARAMETER.h"
#include "ScriptLocals.h"
#include "TESObjectREFR.h"
#include "NiPointer.h"

// @f4 0x1404f56d0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1404f56d0 {
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS

template<class T0, class T1> class BSPointerHandle : public T1
{
public:
    BSPointerHandle(const BSPointerHandle& other) : T1(other) {}
    ~BSPointerHandle() {}
};

class TESObjectCELL;
class TESWorldSpace;
class DoorTeleportData;
struct REFR_LOCK;
class BSPathingLocation;
class PathingLockData;
struct BSScrapNavmeshInfoPath;
class BSNavmeshInfo;
class TeleportPath;
class BSPathingDoor;
class Actor;

struct FindTriangleForLocationFilter;

template<> class BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>
{
public:
    BSPathingDoor* pPtr;
};

// Q14: stand-in for the engine's array wrapper used by TeleportPath (buffer accessor and inline destructor).
template<class T, class Allocator> class PathArray : public BSTArray<T, Allocator>
{
public:
    ~PathArray()
    {
        if (this->data != NULL)
        {
            this->Deallocate();
            this->size = 0;
        }
    }
    T* QBuffer() { return (T*)this->data; }
    const T* QBuffer() const { return (const T*)this->data; }
    T& operator[](unsigned int uiIndex) { return QBuffer()[uiIndex]; }
    const T& operator[](unsigned int uiIndex) const { return QBuffer()[uiIndex]; }
};

template<> class BSTArray<BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator> : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    ~BSTArray();
    BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>* QBuffer() { return (BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>*)this->data; }
    BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>& operator[](unsigned int uiIndex) { return QBuffer()[uiIndex]; }
};

DoorTeleportData* FUN_14047fc20(const TESObjectREFR*);
REFR_LOCK* FUN_14047fee0(const TESObjectREFR*);
bool FUN_1403f4ce0(const TESObjectREFR*);
static_assert(offsetof(TESForm, iFormID) == 0x14, "form id");
static_assert(offsetof(TESObjectREFR, data) + offsetof(OBJ_REFR, Location) == 0xD0, "reference position");
static_assert(sizeof(((NiPoint3*)nullptr)->x) == 4 && offsetof(NiPoint3, y) == 4 && offsetof(NiPoint3, z) == 8, "coordinate layout");

class TESWorldSpace : public TESForm
{
};

class TESObjectCELL : public TESForm
{
};

class Actor : public TESObjectREFR
{
public:
    unsigned char GetTraversalFlags() const;
    float GetMoveModeSpeed() const;
};

class DoorTeleportData
{
public:
    uint64_t unk00;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > linkedDoor;
};

struct REFR_LOCK
{
    uint64_t unk00;
    uint64_t unk08;
    unsigned char uiFlags;
};

const NiPoint3& FUN_14047fc40(TESObjectREFR* pDoorRef); 
TESForm* FUN_140152c90(unsigned int uiFormID);


class HandleManager;

template<class Handle> class BSPointerHandleManager;
template<>
class BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

template<class T, class TManager> class BSPointerHandleManagerInterface
{
public:
    // The look-up through a const handle.
    // @f4-second-body 0x14000ac90
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& handle, NiPointer<T>& result)
    {
        const unsigned int bits = handle.iBits;
        if (bits) {
            const unsigned int index = bits & 0x1fffff;
            const unsigned int age = bits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& entry = DAT_1438cd030[index];
            BSHandleRefObject* object = entry.spPointer;
            result = static_cast<T*>(object);
            if (!(entry.iHandleEntryBits & 0x4000000) || (entry.iHandleEntryBits & 0x3e00000) != age
                || (result->m_uiRefCount >> 11) != index)
                result = nullptr;
        } else {
            result = nullptr;
        }
        return result != nullptr;
    }
};

// The game's free wrapper (name ours): the pointer is read before MemoryManager::Instance() runs.
// proven body, kept copy 0x140043380
inline void FreeMemory(void* apMemory)
{
    MemoryManager::Instance().Deallocate(apMemory, false);
}

// The PDB's policy template DynamicMemoryManagementPol<char,-1>; BSStringT takes it as a template template argument,
// which mangles as the game's BSStringT<char,-1,DynamicMemoryManagementPol>.
template <class CharT, int Size>
class DynamicMemoryManagementPol
{
protected:
    // @f4-second-body 0x140043110
    unsigned __int64 Allocate(unsigned __int64 auiSize, CharT*& arpString)
    {
        if (auiSize > (unsigned __int64)Size)
            auiSize = (unsigned __int64)Size;
        arpString = (CharT*)MemoryManager::Instance().Allocate(auiSize, 0, false);
        return arpString ? auiSize : 0;
    }
    // proven body, kept copy 0x140043380
    void Deallocate(CharT*& arpArray)
    {
        FreeMemory(arpArray);
        arpArray = 0;
    }
};

// The string's own bodies are visible here, as they are to the game's unit: with them the compiler sees that the
// local string's address does not escape through operator+=.
template <class CharT, int Size, template <class, int> class AllocPol>
class BSStringT : public AllocPol<CharT, Size>
{
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    // proven body (destructor), kept copy 0x14006de70
    ~BSStringT()
    {
        if (pString)
        {
            AllocPol<CharT, Size>::Deallocate(pString);
        }
    }
    bool Set(const CharT* apText, unsigned __int64 auiMaxSize);
    BSStringT& operator+=(const CharT* apText);
    unsigned int QLength() const
    {
        if (sLen == 0xFFFF)
            return (unsigned int)strlen(pString);
        return sLen;
    }
    const CharT* c_str() const { return pString != 0 ? pString : ""; }

    CharT* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

// @f4-second-body 0x140044040
template <class CharT, int Size, template <class, int> class AllocPol>
bool BSStringT<CharT, Size, AllocPol>::Set(const CharT* apText, unsigned __int64 auiMaxSize)
{
    unsigned __int64 uiLength = apText ? strlen(apText) : 0;
    if (!auiMaxSize)
        auiMaxSize = uiLength + 1;
    else
        ++auiMaxSize;
    CharT* pOldString = pString;
    if (auiMaxSize > sMaxLen)
    {
        unsigned __int64 uiAllocated = AllocPol<CharT, Size>::Allocate(auiMaxSize, pString);
        sMaxLen = uiAllocated <= 0xFFFF ? (unsigned short)uiAllocated : (unsigned short)0xFFFF;
        if (sMaxLen < auiMaxSize)
            auiMaxSize = sMaxLen;
    }
    if (auiMaxSize <= uiLength)
        uiLength = auiMaxSize - 1;
    if (pString)
    {
        if (apText)
        {
            if (sMaxLen >= 1)
            {
                unsigned __int64 uiCopySize = sMaxLen < uiLength ? sMaxLen : uiLength;
                if (apText + uiLength > pString && pString + uiCopySize > apText)
                    memmove_s(pString, uiCopySize, apText, uiLength);
                else
                    memcpy_s(pString, uiCopySize, apText, uiLength);
                pString[uiLength] = 0;
                sLen = uiLength <= 0xFFFF ? (unsigned short)uiLength : (unsigned short)0xFFFF;
            }
            else
            {
                sLen = 0;
            }
        }
        else if (auiMaxSize)
        {
            pString[0] = 0;
            sLen = 0;
        }
        else
        {
            pString = 0;
            sLen = 0;
            sMaxLen = 0;
        }
        if (pOldString != pString && pOldString)
            AllocPol<CharT, Size>::Deallocate(pOldString);
    }
    return uiLength != 0;
}

// @f4-second-body 0x14006e150
template <class CharT, int Size, template <class, int> class AllocPol>
BSStringT<CharT, Size, AllocPol>& BSStringT<CharT, Size, AllocPol>::operator+=(const CharT* apText)
{
    if (apText)
    {
        unsigned __int64 uiAddLength = strlen(apText);
        unsigned __int64 uiNewLength = QLength() + uiAddLength;
        if (uiNewLength >= sMaxLen)
        {
            Set(pString, uiNewLength);
            unsigned __int64 uiMaxLength = (unsigned __int64)sMaxLen - 1;
            uiNewLength = uiNewLength < uiMaxLength ? uiNewLength : uiMaxLength;
            uiAddLength = uiNewLength - QLength();
        }
        if (pString)
        {
            unsigned int uiOldLength = QLength();
            CharT* pDest = pString + uiOldLength;
            unsigned __int64 uiRoom = (unsigned __int64)sMaxLen - uiOldLength;
            unsigned __int64 uiCopySize = uiRoom < uiAddLength ? uiRoom : uiAddLength;
            if (apText + uiAddLength > pDest && pString + uiCopySize > apText)
                memmove_s(pDest, uiCopySize, apText, uiAddLength);
            else
                memcpy_s(pDest, uiCopySize, apText, uiAddLength);
            pString[uiNewLength] = 0;
            sLen = uiNewLength <= 0xFFFF ? (unsigned short)uiNewLength : (unsigned short)0xFFFF;
        }
        else
        {
            Set(apText, 0);
        }
    }
    return *this;
}

class ConsoleLog
{
public:
    void PrintLine(const char* pcFormat, ...);
};

class BSPathingLocation
{
public:
    BSPathingLocation(const BSPathingLocation& other);
    ~BSPathingLocation();
    bool ResolveNavMeshInfo(FindTriangleForLocationFilter& filter);
    const BSNavmeshInfo* GetBestNavMeshInfo() const;

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const void* pNavMeshes;
    void* spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};

class ScriptLocals;
struct SCRIPT_PARAMETER;

class Script : public TESForm
{
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, unsigned int& auiOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, ...);
    static bool CalcLowPathToPointFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);
};

class Pathing;
extern Pathing* DAT_1458cd038;
extern Actor* DAT_145aa4388;
extern ConsoleLog* DAT_1458e0ae0;
extern BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > DAT_145aa4390;

class BSPathingLockData
{
public:
    virtual ~BSPathingLockData();
};

// Q14: stand-in layout, 0x48 bytes (fields unknown); the size decides the frame order.
class PathingLockData : public BSPathingLockData
{
public:
    PathingLockData(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > handle, bool bIgnoreLocks);
    virtual ~PathingLockData();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
};

class BSPathingDoor
{
public:
    bool bWorldspace;
    TESWorldSpace* pWorldSpace;
    TESObjectCELL* pCell;
};

struct TeleportDoorEntry
{
    TESObjectREFR* pDoorRef;
    NiPoint3 position;
};

// Q14: stand-in layout, 0x50 bytes (two arrays, start and end points, one unknown field); the size decides the frame order.
class TeleportPath
{
public:
    TeleportPath();
    ~TeleportPath();
    float ComputeLength();

    PathArray<BSPathingDoor, BSTArrayHeapAllocator> doors;
    PathArray<TeleportDoorEntry, BSTArrayHeapAllocator> doorPositions;
    NiPoint3 startPosition;
    NiPoint3 endPosition;
    uint64_t unk48;
};

class BSPathing
{
public:
    enum DOOR_LOCK_DISPOSITION
    {
        DoorLockRespect = 0,
        DoorLockIgnore = 1
    };
};

class Pathing : public BSPathing
{
public:
    BSPathingLocation MakePathingLocation(const Actor* pActor);
    BSPathingLocation MakePathingLocation(const TESObjectREFR* pRef);
    BSPathingLocation MakePathingLocation(const NiPoint3& point, TESObjectCELL* pCell, TESWorldSpace* pWorldSpace);
    bool BuildLowPath(BSPathingLocation& start, BSPathingLocation& goal, TeleportPath* pTeleportPath, BSPathingLockData* pLockData, BSPathing::DOOR_LOCK_DISPOSITION eDisposition, bool bAllowDisabled);
};

struct FindTriangleForLocationFilter
{
    virtual ~FindTriangleForLocationFilter() {}

    uint64_t unk08;
    uint64_t unk10;
};

struct FindTriangleForLocationTraversableFilter : public FindTriangleForLocationFilter
{
    FindTriangleForLocationTraversableFilter(unsigned char ucTraversalFlags, float fMinHeight, float fMaxHeight);
    ~FindTriangleForLocationTraversableFilter() {}
};

struct BSScrapNavmeshInfoPath
{
    BSScrapNavmeshInfoPath();

    PathArray<BSPathingDoor*, BSScrapArrayAllocator> paths;
    BSTArray<BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator> doors;
};

class BSNavmeshInfoSearch
{
public:
    BSNavmeshInfoSearch();
    virtual ~BSNavmeshInfoSearch();
    bool Pathfind(BSPathingLockData* pLockData, const NiPoint3& startPoint, const BSNavmeshInfo* pStartInfo, const NiPoint3& goalPoint, const BSNavmeshInfo* pGoalInfo, BSScrapNavmeshInfoPath& path, BSPathing::DOOR_LOCK_DISPOSITION eDisposition, bool bIgnoreLocks);

    uint64_t unk008, unk010, unk018, unk020, unk028, unk030, unk038, unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078, unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8, unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8, unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138, unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188, unk190, unk198, unk1a0, unk1a8, unk1b0, unk1b8, unk1c0, unk1c8, unk1d0, unk1d8, unk1e0, unk1e8, unk1f0, unk1f8, unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
};



extern const __m128 DAT_142c4a520;
// Q14: our helper for the engine's inline SIMD length of an aligned point (zero length stays zero).
inline float AlignedLengthXYZ(const NiPoint3A& point)
{
    __m128 square = _mm_mul_ps(point, point);
    __m128 zy = _mm_shuffle_ps(square, square, _MM_SHUFFLE(1, 2, 1, 2));
    __m128 sumXZ = _mm_add_ss(square, zy);
    __m128 sumXYZ = _mm_add_ss(sumXZ, _mm_shuffle_ps(zy, zy, _MM_SHUFFLE(1, 1, 1, 1)));
    __m128 root = _mm_sqrt_ps(_mm_shuffle_ps(sumXYZ, sumXYZ, _MM_SHUFFLE(0, 0, 0, 0)));
    return _mm_cvtss_f32(_mm_and_ps(_mm_cmpneq_ps(root, DAT_142c4a520), root));
}

class TESGlobal : public TESForm
{
public:
    uint64_t unk20;
    uint64_t unk28;
    float fValue;
};

// src: PC_PDB_2019 0x1404f56d0
bool Script::CalcLowPathToPointFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    int iignorelocks = 0;
    int iallowdisabled = 0;
    int iignoreminuse = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &iignorelocks, &iallowdisabled, &iignoreminuse))
        return false;

    TeleportPath teleportPath;
    PathingLockData lockData(DAT_145aa4390, true);
    BSPathingLocation startLoc = DAT_1458cd038->MakePathingLocation(DAT_145aa4388);
    BSPathingLocation goalLoc = DAT_1458cd038->MakePathingLocation(apRefObject);
    if (DAT_1458cd038->BuildLowPath(startLoc, goalLoc, &teleportPath, &lockData, (BSPathing::DOOR_LOCK_DISPOSITION)(iignorelocks != 0), true))
    {
        unsigned int uiDoorIndex = 0;
        for (; uiDoorIndex < teleportPath.doorPositions.size; ++uiDoorIndex)
        {
            if (teleportPath.doors[uiDoorIndex].bWorldspace)
                {
                    ConsoleLog* log = DAT_1458e0ae0;
                    unsigned int formID = teleportPath.doors[uiDoorIndex].pWorldSpace->iFormID;
                    log->PrintLine("Worldspace %s (%08x)", teleportPath.doors[uiDoorIndex].pWorldSpace->GetFormEditorID(), formID);
                }
            else
                {
                    ConsoleLog* log = DAT_1458e0ae0;
                    unsigned int formID = teleportPath.doors[uiDoorIndex].pCell->iFormID;
                    log->PrintLine("Interior cell %s (%08x)", teleportPath.doors[uiDoorIndex].pCell->GetFormEditorID(), formID);
                }

            BSPathingLocation startLoc2 = (uiDoorIndex == 0) ? DAT_1458cd038->MakePathingLocation(DAT_145aa4388) : DAT_1458cd038->MakePathingLocation(teleportPath.doorPositions[uiDoorIndex - 1].position, teleportPath.doors[uiDoorIndex].pCell, teleportPath.doors[uiDoorIndex].pWorldSpace);
            Pathing* pPathing = DAT_1458cd038;
            BSPathingLocation goalLoc2 = pPathing->MakePathingLocation(FUN_14047fc40(teleportPath.doorPositions[uiDoorIndex].pDoorRef), teleportPath.doors[uiDoorIndex].pCell, teleportPath.doors[uiDoorIndex].pWorldSpace);
            bool bSegmentFound = true;
            FindTriangleForLocationTraversableFilter filter(DAT_145aa4388->GetTraversalFlags(), 0.0f, 64.0f);
            if (startLoc2.ResolveNavMeshInfo(filter) && goalLoc2.ResolveNavMeshInfo(filter))
            {
                BSNavmeshInfoSearch infoSearch;
                BSScrapNavmeshInfoPath infoPath;
                if (!infoSearch.Pathfind(&lockData, startLoc2.Location, startLoc2.GetBestNavMeshInfo(), goalLoc2.Location, goalLoc2.GetBestNavMeshInfo(), infoPath, (BSPathing::DOOR_LOCK_DISPOSITION)(iignorelocks != 0), false))
                    bSegmentFound = false;
                else
                {
                    for (unsigned int uiIndex = 0; uiIndex < infoPath.doors.size; ++uiIndex)
                    {
                        if (infoPath.doors[uiIndex].pPtr != NULL)
                            bSegmentFound = false;
                    }
                }
            }
            else
                bSegmentFound = false;
            if (!bSegmentFound)
            {
                if (uiDoorIndex > 0)
                {
                    ConsoleLog* log = DAT_1458e0ae0;
                    TESObjectREFR* pCurrentDoor = teleportPath.doorPositions[uiDoorIndex].pDoorRef;
                    TESObjectREFR* pPreviousDoor = teleportPath.doorPositions[uiDoorIndex - 1].pDoorRef;
                    unsigned int curID = pCurrentDoor->iFormID;
                    unsigned int prevID = pPreviousDoor->iFormID;
                    log->PrintLine("Could not find navmesh path from Door %s (0x%08x) to Door %s (0x%08x)", pPreviousDoor->GetFormEditorID(), prevID, pCurrentDoor->GetFormEditorID(), curID);
                }
                else
                {
                    ConsoleLog* log = DAT_1458e0ae0;
                    TESObjectREFR* pDoor = teleportPath.doorPositions[uiDoorIndex].pDoorRef;
                    unsigned int fid = pDoor->iFormID;
                    log->PrintLine("Could not find navmesh path from the Start to Door %s (0x%08x)", pDoor->GetFormEditorID(), fid);
                }
                DAT_1458e0ae0->PrintLine("Make sure that the navmeshes on the way are finalized and connected");
            }

            float fSegmentLength;
            if (uiDoorIndex > 0)
            {
                const NiPoint3& doorPos = teleportPath.doorPositions[uiDoorIndex].pDoorRef->data.Location;
                const NiPoint3& prevPos = teleportPath.doorPositions[uiDoorIndex - 1].position;
                __declspec(align(16)) NiPoint3A segmentOffset;   // the game keeps this point 16-byte aligned (header question: NiPoint3A declares no alignment)
                segmentOffset.x = prevPos.x - doorPos.x;
                segmentOffset.y = prevPos.y - doorPos.y;
                segmentOffset.z = prevPos.z - doorPos.z;
                fSegmentLength = AlignedLengthXYZ(segmentOffset);
            }
            else
            {
                const NiPoint3& doorPos = teleportPath.doorPositions[uiDoorIndex].pDoorRef->data.Location;
                __declspec(align(16)) NiPoint3A segmentOffset;
                segmentOffset.x = teleportPath.startPosition.x - doorPos.x;
                segmentOffset.y = teleportPath.startPosition.y - doorPos.y;
                segmentOffset.z = teleportPath.startPosition.z - doorPos.z;
                fSegmentLength = AlignedLengthXYZ(segmentOffset);
            }
            DAT_1458e0ae0->PrintLine("Travel %f units", fSegmentLength);

            TESObjectREFR* pDoorRef = teleportPath.doorPositions[uiDoorIndex].pDoorRef;
            DoorTeleportData* pTeleport = FUN_14047fc20(pDoorRef);
            BSStringT<char, -1, DynamicMemoryManagementPol> flagtext;
            if (FUN_14047fee0(pDoorRef) != NULL && (FUN_14047fee0(pDoorRef)->uiFlags & 1) != 0)
                flagtext += "-Locked";
            NiPointer<TESObjectREFR> splinkedDoor;
            // Q14: the linked-door handle is passed as a temporary copy, as the listing shows.
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >(pTeleport->linkedDoor), splinkedDoor);
            if (((unsigned char)(pDoorRef->iFormFlags >> 11) & 1) != 0 || (splinkedDoor != NULL && ((unsigned char)(splinkedDoor->iFormFlags >> 11) & 1) != 0))
                flagtext += "-Disabled";
            if (FUN_1403f4ce0(pDoorRef) || FUN_1403f4ce0(splinkedDoor))
                flagtext += "-MinUse";
            {
                TESObjectREFR* pActivateDoor = teleportPath.doorPositions[uiDoorIndex].pDoorRef;
                const char* pcFlags = flagtext.c_str();
                unsigned int formID = pActivateDoor->iFormID;
                ConsoleLog* log = DAT_1458e0ae0;
                log->PrintLine("Activate Door %s (%08x) (%s)", pActivateDoor->GetFormEditorID(), formID, pcFlags);
            }
        }

        if (teleportPath.doors[uiDoorIndex].bWorldspace)
            {
                ConsoleLog* log = DAT_1458e0ae0;
                unsigned int formID = teleportPath.doors[uiDoorIndex].pWorldSpace->iFormID;
                log->PrintLine("Worldspace %s (%08x)", teleportPath.doors[uiDoorIndex].pWorldSpace->GetFormEditorID(), formID);
            }
        else
            {
                ConsoleLog* log = DAT_1458e0ae0;
                unsigned int formID = teleportPath.doors[uiDoorIndex].pCell->iFormID;
                log->PrintLine("Interior cell %s (%08x)", teleportPath.doors[uiDoorIndex].pCell->GetFormEditorID(), formID);
            }

        BSPathingLocation startLoc3 = (uiDoorIndex == 0) ? DAT_1458cd038->MakePathingLocation(DAT_145aa4388) : DAT_1458cd038->MakePathingLocation(teleportPath.doorPositions[uiDoorIndex - 1].position, teleportPath.doors[uiDoorIndex].pCell, teleportPath.doors[uiDoorIndex].pWorldSpace);
        BSPathingLocation goalLoc3 = DAT_1458cd038->MakePathingLocation(apRefObject);
        bool bGoalFound = true;
        FindTriangleForLocationTraversableFilter filter(DAT_145aa4388->GetTraversalFlags(), 0.0f, 64.0f);
        if (startLoc3.ResolveNavMeshInfo(filter) && goalLoc3.ResolveNavMeshInfo(filter))
        {
            BSNavmeshInfoSearch infoSearch;
            BSScrapNavmeshInfoPath infoPath;
            if (!infoSearch.Pathfind(&lockData, startLoc3.Location, startLoc3.GetBestNavMeshInfo(), goalLoc3.Location, goalLoc3.GetBestNavMeshInfo(), infoPath, (BSPathing::DOOR_LOCK_DISPOSITION)(iignorelocks != 0), false))
                bGoalFound = false;
        }
        else
            bGoalFound = false;
        if (!bGoalFound)
        {
            if (uiDoorIndex != 0)
            {
                TESObjectREFR* pPreviousDoor = teleportPath.doorPositions[uiDoorIndex - 1].pDoorRef;
                {
                    ConsoleLog* log = DAT_1458e0ae0;
                    unsigned int formID = pPreviousDoor->iFormID;
                    log->PrintLine("Could not find navmesh path from Door %s (0x%08x) to Goal", pPreviousDoor->GetFormEditorID(), formID);
                }
            }
            else
                DAT_1458e0ae0->PrintLine("Could not find navmesh path from the Start to Goal");
            DAT_1458e0ae0->PrintLine("Make sure that the navmeshes on the way are finalized and connected");
        }

        float fFinalLength;
        if (teleportPath.doorPositions.size == 0)
            fFinalLength = (teleportPath.startPosition - teleportPath.endPosition).Length();
        else
            fFinalLength = (teleportPath.doorPositions[uiDoorIndex - 1].position - teleportPath.endPosition).Length();
        DAT_1458e0ae0->PrintLine("Travel %f units", fFinalLength);

        float fTotalDistance = teleportPath.ComputeLength();
        TESGlobal* pTimeScale = static_cast<TESGlobal*>(FUN_140152c90(0x3a));
        float fPlayerSpeed = DAT_145aa4388->GetMoveModeSpeed();
        float fRealHours = fTotalDistance / fPlayerSpeed / 3600.0f;
        float fTimeScale = pTimeScale->fValue;
        DAT_1458e0ae0->PrintLine("--Total distance: %.0f units.", fTotalDistance);
        DAT_1458e0ae0->PrintLine("--Estimated Travel Time: %.2f game hours.", fTimeScale * fRealHours);
    }
    else
    {
        DAT_1458e0ae0->PrintLine("No Path found.");
    }
    return true;
}
}   // namespace f4m_1404f56d0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
