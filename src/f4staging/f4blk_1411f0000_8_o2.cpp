// src/f4staging/f4blk_1411f0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSPathingLocation.h"
#include <intrin.h>
#include <cstddef>
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x1411f84a0
namespace f4m_1411f84a0 {
struct Object
{
    float x;
    float y;
    float z;
};

struct Location
{
    float x; // +0x0
    float y; // +0x4
    float z; // +0x8
    void* space; // +0x10
    float radius; // +0x18
};

struct CombatFlags
{
    uint64_t value;
    uint64_t operator|(uint64_t mask) const { return value | mask; }
};

void* FUN_14040f1d0(void*, void*, float, void*);
void* FUN_1411ffb50(void*, void*, uint64_t, float);

void* FUN_1411f84a0(void* apActor, Object* apDestination, float afRadius, CombatFlags aParameters)
{
    Location location;
    void* space = FUN_14040f1d0(apActor, apDestination, afRadius, (void*)aParameters.value);
    location.x = apDestination->x;
    location.y = apDestination->y;
    location.z = apDestination->z;
    location.space = space;
    location.radius = afRadius;
    return FUN_1411ffb50(apActor, &location, aParameters | 0x400400, apDestination->z);
}
}   // namespace f4m_1411f84a0

// @f4 0x1411f8520
namespace f4m_1411f8520 {
class TESForm;

// A world position and the cell or world it belongs to: NiPoint3 at 0, the form at 0x10, 0x18 bytes.
class BGSWorldLocation
{
public:
    BGSWorldLocation() {}

    NiPoint3 kLocation;
    TESForm* pCellOrWorld;
};

class TESObjectREFR
{
public:
    BGSWorldLocation GetWorldLocation() const;
};

class Actor : public TESObjectREFR {};

template<class T>
class CombatFlagsT
{
public:
    CombatFlagsT(T flags) : Flags(flags) {}

    T Flags;
};

class CombatPathRequestRotatePath;

// A path destination: the world location at 0, the radius at 0x18, 0x20 bytes.
class CombatPathDestinationLocation
{
public:
    CombatPathDestinationLocation() {}

    BGSWorldLocation Location;
    float fRadius;
};

class BSPathingGoal
{
public:
    void SetPointToFace(const NiPoint3&, float);

    NiPoint3 PointToFace;
    float fAngle;
    BSPathingLocation Location;
};

class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    long uiRefCount;
    BSPathingLocation Start;
    float fUnknown40;
    BSPathingGoal Goal;

    void SetGoalPointToFace(const NiPoint3& point, float angle)
    {
        Goal.SetPointToFace(point, angle);
    }
};

class BGSSaveGameBuffer;
class BGSLoadGameBuffer;

class CombatPath
{
public:
    enum SPEED;

    virtual ~CombatPath();
    virtual void DeleteThis();
    virtual unsigned GetObjectType() const;
    virtual void SaveGame(BGSSaveGameBuffer*) const;
    virtual void LoadGame(BGSLoadGameBuffer*);
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual void* UnknownVirtual40(unsigned);
    virtual bool GetPathDestination(BSPathingLocation&) const;
    virtual bool GetPathDistance(float&) const;
    virtual bool CheckFinalPathSegment() const;
    virtual bool CalculatePathLocation(float, NiPoint3&) const;
    virtual void UnknownVirtual68(float);
    virtual void SetSpeed(SPEED);
    virtual void SetAccelerationDecelerationMult(float, float);
    virtual void* UnknownVirtual80(unsigned);
    virtual BSPathingRequest* GetRequest();
};

extern const float DAT_142d79a04;
extern const float DAT_14371c308;
extern const float DAT_145ada670;

class CombatPathUtilities
{
public:
    static CombatPath* CreateRotatePath(
        Actor*, const NiPoint3&, CombatFlagsT<__int64>);

protected:
    template<class Request, class Destination>
    static CombatPath* CreateCombatPath(
        Actor*, const Destination&, CombatFlagsT<__int64>);
};

// src: PC_PDB_2019 0x1411f8520
CombatPath* CombatPathUtilities::CreateRotatePath(
    Actor* apActor, const NiPoint3& arRotatePoint,
    CombatFlagsT<__int64> aParameters)
{
    CombatPathDestinationLocation location;
    // The radius is read before the first call and lives in a callee-saved XMM register across it.
    float fRadius = DAT_142d79a04;
    // Q14: the copy is made through __restrict pointers in this function: the back end may then move the loads
    // ahead of the stores (load x, y; store x; load z into the first register again; store y; copy the cell; store z).
    const BGSWorldLocation* __restrict pWorldLocation = &apActor->GetWorldLocation();
    BGSWorldLocation* __restrict pLocation = &location.Location;
    location.fRadius = fRadius;
    pLocation->kLocation.x = pWorldLocation->kLocation.x;
    pLocation->kLocation.y = pWorldLocation->kLocation.y;
    pLocation->kLocation.z = pWorldLocation->kLocation.z;
    pLocation->pCellOrWorld = pWorldLocation->pCellOrWorld;
    CombatPath* path =
        CreateCombatPath<CombatPathRequestRotatePath>(apActor, location, aParameters.Flags | 0x400400);
    path->GetRequest()->Goal.SetPointToFace(arRotatePoint, DAT_145ada670 * DAT_14371c308);
    return path;
}
}   // namespace f4m_1411f8520

// @f4 0x1411f8800
namespace f4m_1411f8800 {
// src: PDB 1.10.155
class TESObjectREFR;
class Actor;
class TESForm;

class BGSWorldLocation
{
public:
    NiPoint3 Point;
    TESForm* pSpace;
};

class CombatPath;

class CombatPathDestination
{
};

// src: PDB 1.10.155
class CombatPathDestinationLocation : public CombatPathDestination
{
public:
    BGSWorldLocation Destination;
    float fRadius;
};

// src: PDB 1.10.155
enum LANDING_TYPE
{
    LANDING_TYPE_DEFAULT = 0,
    LANDING_TYPE_HASTY = 1,
    LANDING_TYPE_CRASH = 2
};

template <class T>
class CombatFlagsT
{
public:
    T Flags;
};

// src: PDB 1.10.155
class CombatPathingRequest
{
public:
    virtual ~CombatPathingRequest();

    unsigned int refCount;  // 8
};

// src: PDB 1.10.155
class CombatPathRequestLanding
{
public:
    CombatPathRequestLanding(TESObjectREFR* apLandingRef, float afHeading, LANDING_TYPE aeLandingType,
                             float afSearchRadius);

    CombatPathingRequest* spRequest;  // 0
    unsigned int hLandingRef;         // 8
    float fHeading;                   // C
    LANDING_TYPE eLandingType;        // 10
    float fSearchRadius;              // 14
};

class CombatPathUtilities
{
public:
    static CombatPath* CreateLandingPath(Actor* apActor, const BGSWorldLocation& arDestinationWorldLoc,
                                        float afHeading, float afSearchRadius,
                                        LANDING_TYPE aeLandingType, CombatFlagsT<__int64> aParameters);

protected:
    template <class RequestType, class DestinationType>
    static CombatPath* CreateCombatPath(Actor* apActor, const RequestType& arRequest,
                                       const DestinationType& arDestination, CombatFlagsT<__int64> aParameters);
};

// src: PC_PDB_2019 0x1411f8800
CombatPath* CombatPathUtilities::CreateLandingPath(Actor* apActor, const BGSWorldLocation& arDestinationWorldLoc,
                                                  float afHeading, float afSearchRadius,
                                                  LANDING_TYPE aeLandingType, CombatFlagsT<__int64> aParameters)
{
    CombatPathDestinationLocation location;
    location.Destination.Point.x = arDestinationWorldLoc.Point.x;
    location.Destination.Point.y = arDestinationWorldLoc.Point.y;
    location.Destination.Point.z = arDestinationWorldLoc.Point.z;
    location.Destination.pSpace = arDestinationWorldLoc.pSpace;
    location.fRadius = -1.0f;

    CombatPathRequestLanding landRequest(nullptr, afHeading, aeLandingType, afSearchRadius);

    CombatFlagsT<__int64> flags = aParameters;
    CombatFlagsT<__int64>& rFlags = flags;
    rFlags.Flags |= 0x400;

    CombatPath* pPath = CreateCombatPath(apActor, landRequest, location, flags);

    CombatPathingRequest* pRequest = landRequest.spRequest;
    if (pRequest && _InterlockedDecrement((long*)&pRequest->refCount) == 0)
        delete pRequest;

    return pPath;
}
}   // namespace f4m_1411f8800

// @f4 0x1411f88b0
namespace f4m_1411f88b0 {
// src: PC_PDB_2019 0x1411f88b0


class Actor;
class CombatPath;

template<class TFlag>
class CombatFlagsT
{
public:
	__int64 Flags;
};

class BSPathingGoal
{
public:
	void* unk00;
};

class BSScrapArrayAllocator
{
public:
	void* vtbl;
};

template<class TItem, class TAllocator>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

template<class TItem>
class BSScrapArray : public BSTArray<TItem, BSScrapArrayAllocator>
{
public:
	void* unk18;
};

class RefCounted
{
public:
	virtual void Release(int iSize);
	volatile long iRefCount;
};

class Array_1407945b0
{
public:
	void* data;
	unsigned int capacity;
	unsigned int size;
};

extern "C" void FUN_1407945b0(Array_1407945b0* pArray);

class CombatPathRequestHover
{
public:
	CombatPathRequestHover(const BSScrapArray<BSPathingGoal>& arDestinationArray);

	RefCounted* m_pRequest;
	Array_1407945b0 m_goals;
};

extern "C" CombatPath* FUN_1411fe7c0(Actor* apActor, const CombatPathRequestHover& arRequest, CombatFlagsT<__int64> aParameters);

class CombatPathUtilities
{
public:
	static CombatPath* CreateHoverPath(Actor* apActor, const BSScrapArray<BSPathingGoal>& arDestinationArray, CombatFlagsT<__int64> aParameters);
};

CombatPath* CombatPathUtilities::CreateHoverPath(Actor* apActor, const BSScrapArray<BSPathingGoal>& arDestinationArray, CombatFlagsT<__int64> aParameters)
{
	CombatPathRequestHover hoverRequest(arDestinationArray);
	CombatFlagsT<__int64> flags[1];
	flags[0].Flags = aParameters.Flags | (1 << 10);
	CombatPath* pPath = FUN_1411fe7c0(apActor, hoverRequest, flags[0]);
	FUN_1407945b0(&hoverRequest.m_goals);
	RefCounted* pObject = hoverRequest.m_pRequest;
	if (pObject != NULL) {
		if (_InterlockedDecrement(&pObject->iRefCount) == 0) {
			pObject->Release(1);
		}
	}
	return pPath;
}
}   // namespace f4m_1411f88b0

// @f4 0x1411f89a0
namespace f4m_1411f89a0 {
struct Localm68;

struct Member30_Localm68
{
	char data[0x8];
};

struct Localm68
{
	char pad00[0x30];
	Member30_Localm68 k30;
	char pad38[0x28];
};

extern unsigned __int64 DAT_1458cd038;
void FUN_140768570(unsigned __int64, void*, unsigned __int64);
void FUN_142489110(void*, unsigned __int64, void*);
unsigned __int64 FUN_1411f8a10(void*, void*);
void FUN_1424891c0(void*);

unsigned __int64 FUN_1411f89a0(unsigned __int64 auiArg0, unsigned __int64 auiArg1)
{
	Localm68 kLocalm68;
	FUN_140768570(DAT_1458cd038, &kLocalm68, auiArg0);
	FUN_142489110(&kLocalm68.k30, auiArg1, &kLocalm68);
	unsigned __int64 r2 = FUN_1411f8a10(&kLocalm68, &kLocalm68.k30);
	FUN_1424891c0(&kLocalm68.k30);
	FUN_1424891c0(&kLocalm68);
	return r2;
}
}   // namespace f4m_1411f89a0

// @f4 0x1411f8a10
namespace f4m_1411f8a10 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x87];
    unsigned char m90; // +0x90
};

struct StackObj20
{
    float m0; // +0x0
    float m4; // +0x4
    float m8; // +0x8
};

extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_1407990d0(void*, void*, void*);
void* FUN_1411fd020(void*, void*, unsigned char);
void* FUN_141b0efd0(void*, int, int, int);
void* FUN_141b0f450(void*, void*);
void* FUN_142488de0(void*, void*);
Object* FUN_14249c410(void*);
void* FUN_14249cb80(Object*, int, int);

Object* FUN_1411f8a10(void* apArg1, void* apArg2)
{
    unsigned char tmp[48];
    StackObj20 tmp2;
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result2 = FUN_141b0efd0(DAT_1438cc980, 0xb0, 0, 0);
    Object* value5;
    if (result2 != 0)
    {
        Object* result3 = (Object*)FUN_14249c410(result2);
        value5 = result3;
    }
    else
    {
        value5 = 0;
    }
    void* result4 = FUN_142488de0(tmp, apArg1);
    FUN_1411fd020(&value5->m8, result4, 3);
    void* result6 = FUN_142488de0(tmp, apArg2);
    FUN_1411fd020(&value5->m8, result6, 3);
    FUN_14249cb80(value5, 0, 0 + 1);
    tmp2.m0 = DAT_145c08da0;
    tmp2.m4 = DAT_145c08da4;
    tmp2.m8 = DAT_145c08da8;
    void* result9 = FUN_142488de0(tmp, apArg1);
    FUN_1407990d0(&value5->m90, result9, &tmp2);
    tmp2.m0 = DAT_145c08da0;
    tmp2.m4 = DAT_145c08da4;
    tmp2.m8 = DAT_145c08da8;
    void* result11 = FUN_142488de0(tmp, apArg2);
    FUN_1407990d0(&value5->m90, result11, &tmp2);
    return value5;
}
}   // namespace f4m_1411f8a10

// @f4 0x1411f8b70
namespace f4m_1411f8b70 {
void FUN_142488da0(uint64_t);
uint64_t FUN_141011c00(uint64_t, uint64_t);
uint64_t FUN_142488de0(uint64_t, uint64_t);
void FUN_1411fcf60(uint64_t, uint64_t);
void FUN_1424891c0(uint64_t);

bool FUN_1411f8b70(uint64_t argument1,int64_t argument2)

{
  int value1;
  uint64_t value2;
  char value3;
  uint8_t value4 [48];
  uint8_t value5 [48];
  
  FUN_142488da0((uint64_t)(value4));
  value3 = (char)(FUN_141011c00((uint64_t)(argument1),(uint64_t)(value4)));
  if (value3 != '\0') {
    value2 = FUN_142488de0((uint64_t)(value5),(uint64_t)(value4));
    FUN_1411fcf60((uint64_t)(argument2),(uint64_t)(value2));
  }
  value1 = *(int *)(argument2 + 0x18);
  FUN_1424891c0((uint64_t)(value4));
  return value1 != 0;
}
}   // namespace f4m_1411f8b70

// @f4 0x1411f8bf0
namespace f4m_1411f8bf0 {
// src: PC_PDB_2019 0x1411f8bf0

extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

struct Element_1411f8bf0 {
    uint64_t unk00;      
    uint64_t unk08;      
    uint64_t unk10;      
    uint64_t unk18;      
    uint64_t unk20;      
    uint8_t unk28;       
    uint8_t unk29;       
    uint8_t unk2a;       
    uint8_t flags;       
    uint32_t unk2c;      
    uint64_t unk30;      
};

struct MatchList_1411f8bf0 {
    uint64_t unk00;      
    uint64_t unk08;      
    uint64_t unk10;      
    uint64_t unk18;      
    uint64_t unk20;      
    uint64_t unk28;      
    uint64_t unk30;      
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
    uint64_t unk88;      
    uint64_t unk90;      
    uint64_t unk98;      
    uint64_t unka0;      
    uint64_t unka8;      
    uint64_t unkb0;      
    uint64_t unkb8;      
    uint64_t unkc0;      
    uint64_t unkc8;      
    uint64_t unkd0;      
    uint64_t unkd8;      
    uint64_t unke0;      
    uint64_t unke8;      
    uint64_t unkf0;      
    uint64_t unkf8;      
    uint64_t unk100;     
    uint64_t unk108;     
    uint64_t unk110;     
    uint64_t unk118;     
    Element_1411f8bf0* elements; 
    uint64_t unk128;     
    uint32_t count;      
};

struct RefObject_1411f8bf0 {
    virtual void unk00();
    virtual void Release();
    long refCount;       
};

struct ResultHolder_1411f8bf0 {
    virtual void unk00();  
    virtual void unk08();  
    virtual void unk10();  
    virtual void unk18();  
    virtual void unk20();  
    virtual void unk28();  
    virtual void unk30();  
    virtual void unk38();  
    virtual void unk40();  
    virtual void unk48();  
    virtual void unk50();  
    virtual void unk58();  
    virtual void unk60();  
    virtual void unk68();  
    virtual void unk70();  
    virtual void unk78();  
    virtual void unk80();  
    virtual MatchList_1411f8bf0* findMatches(); 
};

void* FUN_1411f8e20(void* holder);
void FUN_141b0f450(void* allocator, int* state);
void* FUN_141b0efd0(void* allocator, uint32_t size, uint32_t flags, uint32_t extra);
RefObject_1411f8bf0* FUN_141011160(void* context);
bool FUN_141011ed0(void* context, RefObject_1411f8bf0* object);
void* FUN_141012de0(void* memory, RefObject_1411f8bf0* object);
void FUN_1411da5e0(void* holder, void* created);
void FUN_1411d9840(void* holder);

void FUN_1411f8bf0(void* context, ResultHolder_1411f8bf0* holder)
{
    if (FUN_1411f8e20(holder) != 0)
        return;

    MatchList_1411f8bf0* list = holder->findMatches();
    if (list == 0)
        return;

    uint32_t count = list->count;
    if (count == 0)
        return;

    void* created = 0;
    for (uint32_t index = 0; index < count; ++index)
    {
        if ((list->elements[index].flags & 4) == 0)
            continue;

        if (index + 1 == 0)
            return;

        RefObject_1411f8bf0* object = FUN_141011160(context);
        if (object != 0)
            _InterlockedIncrement(&object->refCount);

        bool bCanMantle = FUN_141011ed0(context, object);
        if (bCanMantle)
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

            void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x38, 0, 0);
            created = memory ? FUN_141012de0(memory, object) : 0;
            FUN_1411da5e0(holder, created);
        }
        else
        {
            FUN_1411d9840(holder);
        }

        if (object != 0) {
            long newRefCount = _InterlockedDecrement(&object->refCount);
            if (newRefCount == 0) object->Release();
        }
        return;
    }
}
}   // namespace f4m_1411f8bf0

// @f4 0x1411f8d30
namespace f4m_1411f8d30 {
struct StandInPathPoint { char pad[0x2b]; uint8_t flags; char pad2[0x38 - 0x2c]; };   // src: reasoned
struct StandInPathSource {
    char pad[0x120];
    StandInPathPoint* points;
    char pad2[8];
    uint32_t numPoints;
};
struct StandInCombatPath {
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual void V4(); virtual void V5(); virtual void V6(); virtual void V7();
    virtual void V8(); virtual void V9(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16();
    virtual StandInPathSource* GetPathSource();   // vtable +0x88
};

// src: PC_PDB_2019 0x1411f8d30
uint32_t FUN_1411f8d30(StandInCombatPath* apPath) {
    StandInPathSource* src = apPath->GetPathSource();
    if (!src) return 0;
    uint32_t n = src->numPoints;
    uint32_t i = 0;
    if (n == 0) return i;
    for (; i < n; i++) {
        if (src->points[i].flags & 4) return i + 1;
    }
    return 0;
}
}   // namespace f4m_1411f8d30

// @f4 0x1411f8d90
namespace f4m_1411f8d90 {
extern "C" void FUN_141b10470(void* a, const char* name, int b, int c);
extern "C" uint32_t DAT_145ada65c;
extern "C" uint32_t DAT_145ada658;

struct Cls_1411f8d90 {
    uint8_t unk00[0x198];
    uint32_t unk198;
};

extern "C" uint32_t FUN_1411f8d90(Cls_1411f8d90* self)
{
    void** vtbl = *reinterpret_cast<void***>(self);
    void* rbx = reinterpret_cast<void*(*)(void*)>(vtbl[0x11])(self);
    if (rbx != nullptr) {
        uint32_t eax = DAT_145ada65c;
        uint32_t edi;
        if ((eax & 1) == 0) {
            eax |= 1;
            uint32_t local = 0;
            DAT_145ada65c = eax;
            FUN_141b10470(&local, "CombatPathingRequestMultiGoal", 0, 0);
            edi = local;
            DAT_145ada658 = edi;
        } else {
            edi = DAT_145ada658;
        }
        void** vtbl2 = *reinterpret_cast<void***>(rbx);
        uint32_t r = reinterpret_cast<uint32_t(*)(void*)>(vtbl2[1])(rbx);
        if (r == edi) {
            return *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rbx) + 0x198);
        }
    }
    return 0;
}
}   // namespace f4m_1411f8d90

// @f4 0x1411f8f00
namespace f4m_1411f8f00 {
struct Source_1411f8f00
{
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual float GetValue();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual bool IsMax();
};

struct Owner_1411f8f00
{
    char pad[0x128];
    Source_1411f8f00 source;

    int FUN_1411f8f00();
};

float FUN_1424cbbc0(Source_1411f8f00* source, float value);
float FUN_1411dad10(int level);

int Owner_1411f8f00::FUN_1411f8f00()
{
    if (source.IsMax())
        return 7;

    float value = FUN_1424cbbc0(&source, source.GetValue());
    int result = 0;
    for (int level = 5; level >= 1; --level)
    {
        if (value >= FUN_1411dad10(level))
        {
            result = level;
            break;
        }
    }
    return result;
}
}   // namespace f4m_1411f8f00

// @f4 0x1411f8f90
namespace f4m_1411f8f90 {
extern "C" bool FUN_140db8460(void* self);
extern "C" bool FUN_140daf800(void* self);
extern "C" bool FUN_140dae8e0(void* self, void** out);
extern "C" int FUN_1411f9020();

struct RefCounted_1411f8f90 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" int FUN_1411f8f90(void* self)
{
    int result = 0;
    if (FUN_140db8460(self)) {
        return 7;
    }
    void* ptr = nullptr;
    if (FUN_140daf800(self)) {
        if (FUN_140dae8e0(self, &ptr)) {
            void* inner = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(ptr) + 0x100);
            void** vtbl = *reinterpret_cast<void***>(inner);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(inner);
            result = FUN_1411f9020();
        }
    }
    if (ptr != nullptr) {
        RefCounted_1411f8f90* rc = reinterpret_cast<RefCounted_1411f8f90*>(ptr);
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rc, 1);
        }
    }
    return result;
}
}   // namespace f4m_1411f8f90
