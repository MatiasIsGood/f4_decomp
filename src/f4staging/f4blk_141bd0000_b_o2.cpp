// src/f4staging/f4blk_141bd0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x141bdb030
namespace f4m_141bdb030 {
void FUN_141bae5f0();

void FUN_141bdb030(void)
{
    FUN_141bae5f0();
    return;
}
}   // namespace f4m_141bdb030

// @f4 0x141bdb040
namespace f4m_141bdb040 {
void FUN_141bae650();

void FUN_141bdb040(void)
{
    FUN_141bae650();
    return;
}
}   // namespace f4m_141bdb040

// @f4 0x141bdb050
namespace f4m_141bdb050 {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x30
    uint64_t position;
};

// The file's stream sits at +0x3a0.  src: reasoned name
struct File {
    char unknown000[0x3a0];
    Stream* stream;
};

// A record with a 2-byte field at +0x70.  src: reasoned name
struct Record {
    char unknown000[0x70];
    uint16_t value;

    void FUN_141bdb050(File* file);
};

void FUN_141bae6b0(Record* record, File* file);

// Reads the field from the file after the shared setup.
void Record::FUN_141bdb050(File* file)
{
    FUN_141bae6b0(this, file);
    Stream* s = file->stream;
    s->position += s->Read(&value, 2);
}
}   // namespace f4m_141bdb050

// @f4 0x141bdb0a0
namespace f4m_141bdb0a0 {
extern uint64_t FUN_141bae950(void);

uint8_t FUN_141bdb0a0(int64_t argument1,int64_t argument2)
{
  uint64_t value1;

  value1 = FUN_141bae950();
  if ((char)value1 == '\0') {
    return (uint8_t)(value1);
  }
  return (*(short *)(argument1 + 0x70) == *(short *)(argument2 + 0x70));
}
}   // namespace f4m_141bdb0a0

// @f4 0x141bdb0e0
namespace f4m_141bdb0e0 {
struct DispatchObject141bdb0e0 { const void* dispatch; };
extern const char DAT_142e1bb38[];
void FUN_141baec60(DispatchObject141bdb0e0* self);

void FUN_141bdb0e0(DispatchObject141bdb0e0* self)
{
    self->dispatch = DAT_142e1bb38;
    FUN_141baec60(self);
}
}   // namespace f4m_141bdb0e0

// @f4 0x141bdb100
namespace f4m_141bdb100 {
class NiTriBasedGeomData;

void FUN_141bdb100(NiTriBasedGeomData*)
{
}
}   // namespace f4m_141bdb100

// @f4 0x141bdb110
namespace f4m_141bdb110 {
class NiTriBasedGeomData;

void FUN_141bdb110(NiTriBasedGeomData*)
{
}
}   // namespace f4m_141bdb110

// @f4 0x141bdb120
namespace f4m_141bdb120 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x68];
	unsigned short u70;
};

extern void* DAT_142e1bb38[];
void FUN_141bafc20(Object*, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned short, unsigned int);

Object* FUN_141bdb120(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4, unsigned __int64 auiArg5, unsigned short auiArg6, unsigned int auiArg7, unsigned short auiArg8)
{
	FUN_141bafc20(apThis, auiArg1, auiArg2, auiArg3, auiArg4, auiArg5, (unsigned short)((unsigned short)auiArg6), (unsigned int)auiArg7);
	apThis->pVtable = DAT_142e1bb38;
	apThis->u70 = (unsigned short)((unsigned short)auiArg8);
	return apThis;
}
}   // namespace f4m_141bdb120

// @f4 0x141bdb180
namespace f4m_141bdb180 {
struct Object
{
	void** pVtable;
	char pad08[0x68];
	unsigned short u70;
};
extern void* DAT_142e1bb38[];
void FUN_141bafd40(Object* apThis);

Object* FUN_141bdb180(Object* apThis)
{
	FUN_141bafd40(apThis);
	apThis->pVtable = DAT_142e1bb38;
	apThis->u70 = 0;
	return apThis;
}
}   // namespace f4m_141bdb180

// @f4 0x141bdb1b0
namespace f4m_141bdb1b0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_141baec60(void* object);

// src: RTTI (NiTriBasedGeomData, vtable slot 0 is its scalar deleting destructor)
class NiTriBasedGeomData
{
public:
	virtual ~NiTriBasedGeomData() { FUN_141baec60(this); }

	void* FUN_141bdb1b0(unsigned int flags);
};

void* NiTriBasedGeomData::FUN_141bdb1b0(unsigned int flags)
{
	this->NiTriBasedGeomData::~NiTriBasedGeomData();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141bdb1b0

// @f4 0x141bdb210
namespace f4m_141bdb210 {
struct NiRTTI;
extern const NiRTTI DAT_145c0a680;

class NiTriBasedGeomData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiTriBasedGeomData::GetRTTI() const
{
    return &DAT_145c0a680;
}
}   // namespace f4m_141bdb210

// @f4 0x141bdb220
namespace f4m_141bdb220 {
extern unsigned* DAT_145c0a2f0;extern const float DAT_142c48d60;
inline float ReciprocalLength(float f){unsigned* bits=reinterpret_cast<unsigned*>(&f);float reciprocal;if(*bits==0)reciprocal=0;else{short exponent=(short)((*bits>>23)-0x7f);*bits&=0x7fffff;if(exponent&1)*bits|=0x800000;exponent>>=1;*bits=DAT_145c0a2f0[*bits>>16]|((exponent+0x7f)<<23);reciprocal=1.0f/f;}return reciprocal;}
struct Point{float x,y,z;Point(){}Point(float a,float b,float c):x(a),y(b),z(c){}Point operator-(const Point& b)const{return Point(x-b.x,y-b.y,z-b.z);}Point Cross(const Point& b)const{return Point(y*b.z-z*b.y,z*b.x-x*b.z,x*b.y-y*b.x);}void Unitize(){float r=ReciprocalLength(x*x+y*y+z*z);x*=r;y*=r;z*=r;}void operator+=(const Point& b){x+=b.x;y+=b.y;z+=b.z;}};
void FUN_141bc5580(Point*,unsigned,unsigned);
struct Triangle{unsigned short a,b,c;};
struct Object{virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual void v4();virtual void v5();virtual void v6();virtual void v7();virtual void v8();virtual void v9();virtual void v10();virtual void v11();virtual void v12();virtual void v13();virtual void v14();virtual void v15();virtual void v16();virtual void v17();virtual void v18();virtual void v19();virtual void v20();virtual void v21();virtual void v22();virtual void v23();virtual void v24();virtual void v25();virtual void v26();virtual void v27();virtual void v28();virtual void v29();virtual void v30();virtual void v31();virtual void v32();virtual void v33();virtual void v34();virtual void v35();virtual void v36();virtual void v37();virtual void v38();virtual void v39();virtual void v40();virtual unsigned short GetVertexCount();virtual void v42();virtual void v43();virtual void v44();virtual void v45();virtual unsigned short GetTriangleCount();char fields8[0x28];Point* positions;Point* normals;char fields40[0x48];unsigned short* triangles;void FUN_141baee60(bool);void FUN_141baf520(unsigned);void FUN_141bdb220();};
void Object::FUN_141bdb220(){FUN_141baee60(true);unsigned short* triangle=triangles;unsigned short count=GetTriangleCount();Point* vertices=positions;Point* outputs=normals;for(unsigned short i=0;i<count;++i){unsigned short a=*triangle++,b=*triangle++,c=*triangle++;Point edge=vertices[b]-vertices[a];Point edge2=vertices[c]-vertices[b];Point normal=edge.Cross(edge2);normal.Unitize();outputs[a]+=normal;outputs[b]+=normal;outputs[c]+=normal;}FUN_141bc5580(outputs,GetVertexCount(),12);FUN_141baf520(2);}
}   // namespace f4m_141bdb220

// @f4 0x141bdb4c0
namespace f4m_141bdb4c0 {
// Source: FNV nitristripsdata_console.cpp; target lookup-table normalization.
extern unsigned int* DAT_145c0a2f0;
class NiPoint3_S
{
  public:
    float x, y, z;
    NiPoint3_S()
    {}
    NiPoint3_S(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ)
    {}
    NiPoint3_S operator-(const NiPoint3_S& pt) const
    {
        return NiPoint3_S(x - pt.x, y - pt.y, z - pt.z);
    }
    NiPoint3_S& operator+=(const NiPoint3_S& pt)
    {
        x += pt.x;
        y += pt.y;
        z += pt.z;
        return *this;
    }
    NiPoint3_S Cross(const NiPoint3_S& pt) const
    {
        return NiPoint3_S(y * pt.z - z * pt.y, z * pt.x - x * pt.z, x * pt.y - y * pt.x);
    }
    void Normalize(){
        union Bits {float f;unsigned int u;} bits;
        bits.f=x*x+y*y+z*z;
        float inverse;
        if(bits.u==0)inverse=0.0f;
        else {
            short exponent=(short)((bits.u>>23)-127);
            unsigned int mantissa=bits.u&0x7fffff;
            if(exponent&1)mantissa|=0x800000;
            bits.u=DAT_145c0a2f0[mantissa>>16]|((((int)exponent<<22)&(int)0xff800000)+0x3f800000);
            inverse=1.0f/bits.f;
        }
        x*=inverse;y*=inverse;z*=inverse;
    }
};


void FUN_141bc5580(NiPoint3_S*,unsigned int,unsigned int);
struct StripData {void* vtable;int refCount,field0c;unsigned short m_usVertices,field12;
unsigned int field14;
unsigned int field18;
unsigned int field1c;
unsigned int field20;
unsigned int field24;
unsigned int field28;
unsigned int field2c;
NiPoint3_S *m_pkVertex,*m_pkNormal;
unsigned int field40;
unsigned int field44;
unsigned int field48;
unsigned int field4c;
unsigned int field50;
unsigned int field54;
unsigned int field58;
unsigned int field5c;
unsigned int field60;
unsigned int field64;
unsigned int field68;
unsigned int field6c;
unsigned int field70;
unsigned int field74;
unsigned int field78;
unsigned int field7c;
unsigned short m_usStrips,field82;unsigned int field84;unsigned short *m_pusStripLengths,*m_pusStripLists;
void FUN_141baee60(bool);void FUN_141baf520(int);void FUN_141bdb4c0();};
void StripData::FUN_141bdb4c0()

{

    FUN_141baee60(true);



    unsigned short* pusStripList = m_pusStripLists;
    NiPoint3_S* vertices=m_pkVertex;NiPoint3_S* normals=m_pkNormal;

    for (unsigned short usStrip = 0; usStrip < m_usStrips; usStrip++)

    {

        for (unsigned short usIndex = 2; usIndex < m_pusStripLengths[usStrip]; usIndex++)

        {

            unsigned short usIndex0, usIndex1, usIndex2;

            if (usIndex % 2 == 0)

            {

                usIndex0 = pusStripList[usIndex - 2];

                usIndex1 = pusStripList[usIndex - 1];

                usIndex2 = pusStripList[usIndex];

            }

            else

            {

                usIndex0 = pusStripList[usIndex - 2];

                usIndex1 = pusStripList[usIndex];

                usIndex2 = pusStripList[usIndex - 1];

            }



            if (usIndex0 == usIndex1 || usIndex1 == usIndex2 || usIndex2 == usIndex0)

                continue;



            const NiPoint3_S& kVertex0 = vertices[usIndex0];

            const NiPoint3_S& kVertex1 = vertices[usIndex1];

            const NiPoint3_S& kVertex2 = vertices[usIndex2];

            NiPoint3_S kEdge1 = kVertex1 - kVertex0;

            NiPoint3_S kEdge2 = kVertex2 - kVertex1;

            NiPoint3_S kNormal = kEdge1.Cross(kEdge2);

            kNormal.Normalize();



            normals[usIndex0] += kNormal;

            normals[usIndex1] += kNormal;

            normals[usIndex2] += kNormal;

        }

        pusStripList += m_pusStripLengths[usStrip];

    }



    FUN_141bc5580(normals, m_usVertices, sizeof(NiPoint3_S));

    FUN_141baf520(2);

}
}   // namespace f4m_141bdb4c0

// @f4 0x141bdb810
namespace f4m_141bdb810 {
extern const unsigned char DAT_142e1bd08[];
extern const unsigned char DAT_142e1bd28[];

extern "C" void* FUN_142971b60(unsigned int byteCount);

class NiAVObject_bdb810
{
public:
    virtual void Release() = 0;
    virtual void DeleteThis() = 0;

    long m_uiRefCount;
};

class NiPointerRoot
{
    NiAVObject_bdb810* m_pObject;

public:
    NiPointerRoot() : m_pObject(nullptr) {}

    NiPointerRoot& operator=(decltype(nullptr))
    {
        NiAVObject_bdb810* previous = m_pObject;
        if (previous != nullptr)
        {
            m_pObject = nullptr;
            if (_InterlockedDecrement(&previous->m_uiRefCount) == 0)
                previous->DeleteThis();
        }
        return *this;
    }
};

struct NiPickResults
{
    const void* m_vftable;
    void* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
    unsigned int m_uiValidResults;

    NiPickResults(unsigned int initialSize, unsigned int growBy);
};

inline NiPickResults::NiPickResults(unsigned int initialSize, unsigned int growBy)
{
    unsigned int count = (unsigned short)initialSize;
    m_vftable = &DAT_142e1bd08;
    m_usMaxSize = (unsigned short)initialSize;
    m_usGrowBy = (unsigned short)growBy;
    m_usSize = 0;
    m_usESize = 0;
    if ((unsigned short)initialSize != 0)
    {
        count = (unsigned short)initialSize;
        m_pBase = FUN_142971b60(count + count + count + count + count + count + count + count);
    }
    else
        m_pBase = nullptr;
    m_uiValidResults = 0;
    m_vftable = &DAT_142e1bd28;
}

class NiPick
{
    int m_ePickType;
    int m_eSortType;
    int m_eIntersectType;
    int m_eCoordinateType;
    bool m_bFrontOnly;
    bool m_bObserveAppCullFlag;
    unsigned char m_pad0[6];
    NiPointerRoot m_spRoot;
    NiPickResults m_pickResults;
    void* m_pLastAddedRecord;
    bool m_bReturnTexture;
    bool m_bReturnNormal;
    bool m_bReturnSmoothNormal;
    bool m_bReturnColor;
    unsigned char m_pad1[4];

public:
    NiPick(unsigned int uiResultsInitialSize, unsigned int uiResultsGrowBy);
};

// src: PC_PDB_2019 0x141bdb810
NiPick::NiPick(unsigned int uiResultsInitialSize, unsigned int uiResultsGrowBy)
    : m_pickResults(uiResultsInitialSize, uiResultsGrowBy)
{
    m_ePickType = 0;
    m_eSortType = 0;
    m_eIntersectType = 1;
    m_eCoordinateType = 1;
    m_bFrontOnly = true;
    m_bObserveAppCullFlag = false;

    m_spRoot = nullptr;

    m_bReturnTexture = false;
    m_bReturnNormal = false;
    m_bReturnSmoothNormal = true;
    m_bReturnColor = false;
    m_pLastAddedRecord = nullptr;
}
}   // namespace f4m_141bdb810

// @f4 0x141bdb8c0
namespace f4m_141bdb8c0 {
extern "C" void FUN_141bdbd40(void* self);

struct RefCounted_141bdb8c0 {
    void** vtable;
    volatile long refCount;
};

struct Cls_141bdb8c0 {
    uint8_t unk00[0x18];
    RefCounted_141bdb8c0* refObj;
};

extern "C" void FUN_141bdb8c0(Cls_141bdb8c0* self)
{
    FUN_141bdbd40(reinterpret_cast<uint8_t*>(self) + 0x20);
    RefCounted_141bdb8c0* p = self->refObj;
    if (p != nullptr) {
        if (_InterlockedDecrement(&p->refCount) == 0) {
            typedef void (*ReleaseFn)(RefCounted_141bdb8c0*);
            ReleaseFn fn = reinterpret_cast<ReleaseFn>(p->vtable[1]);
            fn(p);
        }
    }
}
}   // namespace f4m_141bdb8c0

// @f4 0x141bdb900
namespace f4m_141bdb900 {
// src: PC_PDB_2019 0x141bdb900 (symbol map: NiPick::PickObjects, NiCollisionTraversals::FindIntersections,
//      NiPick::Results::SortResults and FindClosest; the NiPick ctor at 0x141bdb810 gives the layout: four enums,
//      the root NiPointer at +0x18 and the Results array at +0x20 with its valid-result count at +0x38;
//      Results::ClearArray(bool) is the header inline whose out-of-line copy is at 0x141bdbfd0)

class NiPoint3;
class NiAVObject;

template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class NiPick;

namespace NiCollisionTraversals
{
    bool FindIntersections(const NiPoint3& kOrigin, const NiPoint3& kDir, NiPick& kPick, NiAVObject* pkRoot);
}

class NiPick
{
public:
    enum PickType
    {
        FIND_ALL,
        FIND_FIRST
    };

    enum SortType
    {
        SORT,
        NO_SORT
    };

    enum IntersectType
    {
        BOUND_INTERSECT,
        TRIANGLE_INTERSECT
    };

    enum CoordinateType
    {
        MODEL_COORDINATES,
        WORLD_COORDINATES
    };

    class Record
    {
    public:
        ~Record();
        static void operator delete(void* pvMem);
    };

    class Results
    {
    public:
        unsigned int GetSize() const { return m_uiValidResults; }
        void RemoveAll()
        {
            for (unsigned short i = 0; i < m_usSize; i++)
            {
                m_pBase[i] = 0;
            }
            m_usSize = 0;
            m_usESize = 0;
        }

        void ClearArray(bool bDeleteRecords)
        {
            m_uiValidResults = 0;
            if (bDeleteRecords)
            {
                for (int i = 0; i < m_usSize; i++)
                {
                    delete m_pBase[i];
                }
                RemoveAll();
            }
        }

        void SortResults();
        void FindClosest();

        void* m_vtable;                // 00
        Record** m_pBase;              // 08
        unsigned short m_usMaxSize;    // 10
        unsigned short m_usSize;       // 12
        unsigned short m_usESize;      // 14
        unsigned short m_usGrowBy;     // 16
        unsigned int m_uiValidResults; // 18
    };

    bool PickObjects(const NiPoint3& kOrigin, const NiPoint3& kDir, bool bAppend);

    PickType m_ePickType;               // 00
    SortType m_eSortType;               // 04
    IntersectType m_eIntersectType;     // 08
    CoordinateType m_eCoordinateType;   // 0C
    bool m_bFrontOnly;                  // 10
    bool m_bObserveAppCullFlag;         // 11
    NiPointer<NiAVObject> m_spRoot;     // 18
    Results m_kPickResults;             // 20
};

bool NiPick::PickObjects(const NiPoint3& kOrigin, const NiPoint3& kDir, bool bAppend)
{
    if (!bAppend)
    {
        m_kPickResults.ClearArray(false);
    }

    bool bFound = NiCollisionTraversals::FindIntersections(kOrigin, kDir, *this, m_spRoot);
    if (bFound && m_kPickResults.GetSize() > 0)
    {
        if (m_eSortType != NO_SORT && m_eIntersectType != BOUND_INTERSECT && m_kPickResults.GetSize() > 1)
        {
            if (m_ePickType == FIND_ALL)
            {
                m_kPickResults.SortResults();
            }
            else
            {
                m_kPickResults.FindClosest();
            }
        }
        return true;
    }
    return false;
}
}   // namespace f4m_141bdb900

// @f4 0x141bdb990
namespace f4m_141bdb990 {
// src: PC_PDB_2019 0x141bdb990
template <class T> class NiTArray
{
public:
    virtual ~NiTArray();
    T GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }
    void SetAt(unsigned int uiIndex, const T& element)
    {
        if (uiIndex >= m_usSize)
        {
            m_usSize = (unsigned short)(uiIndex + 1);
            if (element != T(0))
                m_usESize++;
        }
        else
        {
            if (element != T(0))
            {
                if (m_pBase[uiIndex] == T(0))
                    m_usESize++;
            }
            else
            {
                if (m_pBase[uiIndex] != T(0))
                    m_usESize--;
            }
        }
        m_pBase[uiIndex] = element;
    }
    T* m_pBase;              // +0x08
    unsigned short m_usMaxSize; // +0x10
    unsigned short m_usSize;    // +0x12
    unsigned short m_usESize;   // +0x14
    unsigned short m_usGrowBy;  // +0x16
};

template <class T> class NiTScrapArray : public NiTArray<T> {};

class NiPick
{
public:
    class Record
    {
    public:
        char pad00[0x20];
        float m_fDistance; // +0x20
    };

    class Results : public NiTScrapArray<Record*>
    {
    public:
        void SortResults();
        unsigned int m_uiValidResults; // +0x18
    };
};

void NiPick::Results::SortResults()
{
    for (unsigned int i = 0; i < m_uiValidResults; i++)
    {
        Record* pkI = GetAt(i);
        for (unsigned int j = i + 1; j < m_uiValidResults; j++)
        {
            Record* pkJ = GetAt(j);
            if (pkI->m_fDistance > pkJ->m_fDistance)
            {
                SetAt(j, pkI);
                SetAt(i, pkJ);
                pkI = pkJ;
            }
        }
    }
}
}   // namespace f4m_141bdb990

// @f4 0x141bdbb90
namespace f4m_141bdbb90 {
struct NiPickRecordArray {
    const void* const* vtable;
    void** data;
    uint16_t capacity;
    uint16_t firstFreeEntry;
    uint16_t effectiveSize;
    uint16_t growBy;
};

extern const void* const DAT_142e1bd08[];

extern "C" void* FUN_142971b60(unsigned int bytes);

// src: PC_PDB_2019 0x141bdbb90
NiPickRecordArray* FUN_141bdbb90(NiPickRecordArray* array, unsigned int uiMaxSize, unsigned int uiGrowBy)
{
    array->capacity = static_cast<uint16_t>(uiMaxSize);
    array->vtable = DAT_142e1bd08;
    uint32_t zero = 0;
    array->growBy = static_cast<uint16_t>(uiGrowBy);
    array->firstFreeEntry = static_cast<uint16_t>(zero);
    array->effectiveSize = static_cast<uint16_t>(zero);
    if (static_cast<uint16_t>(uiMaxSize)) {
        unsigned int count = static_cast<uint16_t>(uiMaxSize);
        unsigned int bytes = count + count + count + count + count + count + count + count;
        array->data = static_cast<void**>(FUN_142971b60(bytes));
    } else {
        array->data = reinterpret_cast<void**>(zero);
    }
    return array;
}
}   // namespace f4m_141bdbb90

// @f4 0x141bdbbe0
namespace f4m_141bdbbe0 {
// src: RTTI NiTScrapArray<NiPick::Record*>; FNV capacity/growth constructor reference.
class NiPick{public:class Record;};void* FUN_142971b60(unsigned);
template<class T>class NiTScrapHeapInterface{public:static T* Allocate(unsigned count){return (T*)FUN_142971b60(count*sizeof(T));}};
template<class T,class Allocator>class NiTArray{public:virtual ~NiTArray();T* data;unsigned short capacity,size,occupied,growth;NiTArray(unsigned cap,unsigned grow){capacity=(unsigned short)cap;growth=(unsigned short)grow;size=0;occupied=0;if(capacity)data=Allocator::Allocate(capacity);else data=0;}};
template<class T>class NiTScrapArray:public NiTArray<T,NiTScrapHeapInterface<T>>{public:NiTScrapArray(unsigned cap,unsigned grow);virtual ~NiTScrapArray();};
template<class T>NiTScrapArray<T>::NiTScrapArray(unsigned cap,unsigned grow):NiTArray<T,NiTScrapHeapInterface<T>>(cap,grow){}
template NiTScrapArray<NiPick::Record*>::NiTScrapArray(unsigned,unsigned);
}   // namespace f4m_141bdbbe0

// @f4 0x141bdbc50
namespace f4m_141bdbc50 {
void* FUN_142971b60(uint32_t size);

template<class T> class NiTScrapHeapInterface {
public:
    static __forceinline T* Allocate(uint32_t count) {
        return static_cast<T*>(FUN_142971b60(count * sizeof(T)));
    }
};

template<class T, class Alloc> class NiTArray {
public:
    __forceinline NiTArray(uint32_t maxSize, uint32_t growBy) : m_usMaxSize(static_cast<uint16_t>(maxSize)), m_usSize(0), m_usESize(0), m_usGrowBy(static_cast<uint16_t>(growBy)) {
        if (m_usMaxSize > 0) {
            m_pBase = Alloc::Allocate(m_usMaxSize);
        } else {
            m_pBase = 0;
        }
    }
    virtual ~NiTArray();

    T* m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

class NiPick {
public:
    class Record;

    class Results : public NiTArray<Record*, NiTScrapHeapInterface<Record*> > {
    public:
        __forceinline Results(uint32_t maxSize, uint32_t growBy) : NiTArray<Record*, NiTScrapHeapInterface<Record*> >(maxSize, growBy), m_uiValidResults(0) {}
        virtual ~Results();

        Results* FUN_141bdbc50(uint32_t maxSize, uint32_t growBy);

        uint32_t m_uiValidResults;
    };
};

// Constructs a pick result array in place.
NiPick::Results* NiPick::Results::FUN_141bdbc50(uint32_t maxSize, uint32_t growBy) {
    this->Results::Results(maxSize, growBy);
    return this;
}
}   // namespace f4m_141bdbc50

// @f4 0x141bdbcf0
namespace f4m_141bdbcf0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// Two reference-counted pointers, at +0 and +0x30; FUN_141bdbcf0 releases both, the one at +0x30 first.
struct PointerPair_141bdbcf0
{
	NiPointer<NiRefObject> m_first;   // 00
	void* m_unk08;                    // 08
	void* m_unk10;                    // 10
	void* m_unk18;                    // 18
	void* m_unk20;                    // 20
	void* m_unk28;                    // 28
	NiPointer<NiRefObject> m_second;  // 30

	void FUN_141bdbcf0();
};

void PointerPair_141bdbcf0::FUN_141bdbcf0()
{
	m_second.Release();
	m_first.Release();
}
}   // namespace f4m_141bdbcf0

// @f4 0x141bdbd40
namespace f4m_141bdbd40 {
namespace NiBSScrapAdapter { void DeallocateFromScrap(void *); }
void FUN_141bdbd40(uint8_t *self);

extern uint8_t DAT_142e1bd08;
extern uint8_t DAT_142e1bd28;

inline uint32_t decref_11(int64_t * v1, int64_t * v3)
{
    uint32_t count = _InterlockedDecrement((long *)&*(int *)v1);
    if (count == 0) {
        (*(void (**)(int64_t *))(*v3 + 8))(v3);
    }
    return count;
}

void FUN_141bdbd40(uint8_t *self)
{
    int64_t *v1;
    int64_t *v2;
    int64_t *v3;
    uint32_t v4;

    *(uint8_t ***)self = (uint8_t **)(&DAT_142e1bd28);
    for (v4 = 0; v4 < *(uint16_t *)(self + 0x12); v4 = v4 + 1) {
        v2 = *(int64_t **)((uint64_t)v4 * 8 + *(int64_t *)(self + 8));
        v3 = (int64_t *)v2[6];
        if (v3 != (int64_t *)0x0) {
            v1 = v3 + 1;
            decref_11(v1, v3);
        }
        v2 = (int64_t *)*v2;
        if (v2 != (int64_t *)0x0) {
            v3 = v2 + 1;
            if (_InterlockedDecrement((long *)&*(int *)v3) == 0) {
                (*(void (**)(int64_t *))(*v2 + 8))(v2);
            }
        }
        NiBSScrapAdapter::DeallocateFromScrap((void *)(*(uint8_t **)((uint64_t)v4 * 8 + *(int64_t *)(self + 8))));
    }
    *(uint8_t ***)self = (uint8_t **)(&DAT_142e1bd08);
    NiBSScrapAdapter::DeallocateFromScrap((void *)(*(uint8_t **)(self + 8)));
    return;
}
}   // namespace f4m_141bdbd40

// @f4 0x141bdbdf0
namespace f4m_141bdbdf0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142e1bd08[];
void FUN_142971bc0(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_141bdbdf0(void** self, uint32_t flags) {
    self[0] = DAT_142e1bd08;
    FUN_142971bc0(self[1]);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141bdbdf0

// @f4 0x141bdbe60
namespace f4m_141bdbe60 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142e1bd08[];
void FUN_142971bc0(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_141bdbe60(void** self, uint32_t flags) {
    self[0] = DAT_142e1bd08;
    FUN_142971bc0(self[1]);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141bdbe60

// @f4 0x141bdbed0
namespace f4m_141bdbed0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object3* m0; // +0x0
    uint8_t pad8[0x28];
    Object2* m30; // +0x30
};

struct Object2
{
    virtual void vf0();
    virtual void vf1(int);
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_141bdbed0(Object* apArg1, int apArg2)
{
    if (apArg1->m30 != 0)
    {
        Object2* value = apArg1->m30;
        long count0 = _InterlockedDecrement((long*)&apArg1->m30->m8);
        if (count0 == 0)
        {
            value->vf1(apArg2);
        }
    }
    if (apArg1->m0 != 0)
    {
        Object3* value2 = apArg1->m0;
        if (_InterlockedDecrement((long*)&apArg1->m0->m8) == 0)
        {
            value2->vf1();
        }
    }
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141bdbed0

// @f4 0x141bdbf60
namespace f4m_141bdbf60 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace NiPick {
    class Results;
}

void FUN_141bdbd40(NiPick::Results* object);  // NiPick::Results's destructor

// src: RTTI (slot 0 of NiPick::Results's vtable, .?AVResults@NiPick@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiPick::Results* object, unsigned int flags)
{
    FUN_141bdbd40(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141bdbf60

// @f4 0x141bdbfd0
namespace f4m_141bdbfd0 {
void FUN_142971bc0(void*);

struct RefObj
{
    virtual void vf0();
    virtual void vf1();
    volatile long refCount;
};

struct Record
{
    RefObj* first;
};

struct NiPick
{
    struct Results
    {
        void FUN_141bdbfd0(bool release);
    };
};

void NiPick::Results::FUN_141bdbfd0(bool release)
{
    *(uint32_t*)((uint8_t*)this + 0x18) = 0;
    if (!release)
        return;

    for (int i = 0; i < (int)*(uint16_t*)((uint8_t*)this + 0x12); ++i)
    {
        Record* record = (*(Record***)((uint8_t*)this + 8))[i];

        RefObj* first = record->first;
        if (first)
        {
            record->first = 0;
            long count0 = _InterlockedDecrement(&first->refCount);
            if (count0 == 0)
                first->vf1();
        }

        RefObj* second = *(RefObj**)((uint8_t*)record + 0x30);
        if (second)
        {
            *(RefObj**)((uint8_t*)record + 0x30) = 0;
            if (_InterlockedDecrement(&second->refCount) == 0)
                second->vf1();
        }

        record = (*(Record***)((uint8_t*)this + 8))[i];

        second = *(RefObj**)((uint8_t*)record + 0x30);
        if (second)
        {
            if (_InterlockedDecrement(&second->refCount) == 0)
                second->vf1();
        }

        first = record->first;
        if (first)
        {
            if (_InterlockedDecrement(&first->refCount) == 0)
                first->vf1();
        }

        FUN_142971bc0((*(Record***)((uint8_t*)this + 8))[i]);
    }

    for (uint16_t j = 0; j < *(uint16_t*)((uint8_t*)this + 0x12); ++j)
        (*(Record***)((uint8_t*)this + 8))[j] = 0;

    *(uint32_t*)((uint8_t*)this + 0x12) = 0;
}
}   // namespace f4m_141bdbfd0
