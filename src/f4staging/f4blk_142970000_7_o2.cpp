// src/f4staging/f4blk_142970000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1429770a0
namespace f4m_1429770a0 {
// Reference: saved FNV niconsoledirect3dtexture.cpp owned-resource deleting teardown; own target RTTI, two resource paths and allocator mode independently resolved.
struct Service {
virtual void slot0();
virtual void slot1();
virtual void slot2();
virtual void slot3();
virtual void slot4();
virtual void slot5();
virtual void slot6();
virtual void slot7();
virtual void slot8();
virtual void slot9();
virtual void slot10();
virtual void slot11();
virtual void slot12();
virtual void slot13();
virtual void slot14();
virtual void slot15();
virtual void slot16();
virtual void slot17();
virtual void slot18();
virtual void slot19();
virtual void slot20();
virtual void slot21();
virtual void slot22();
virtual void slot23();
virtual void slot24();
virtual void Release(void*);};extern Service* DAT_145c08f08;extern void NiFree(void*);
struct MemoryManager {void FUN_141b0f450(int*);void Deallocate(void*,bool);};extern MemoryManager DAT_1438cc980;extern int DAT_1438cce00;extern const unsigned char DAT_1430a3338[];
// src: RTTI BSDynamicLines. Explicit ABI storage view; component headers remain unknown.
struct BSDynamicLines {const void* vtable;
void* field8;
void* field10;
void* field18;
void* field20;
void* field28;
void* field30;
void* field38;
void* field40;
void* field48;
void* field50;
void* field58;
void* field60;
void* field68;
void* field70;
void* field78;
void* field80;
void* field88;
void* field90;
void* field98;
void* fielda0;
void* fielda8;
void* fieldb0;
void* fieldb8;
void* fieldc0;
void* fieldc8;
void* fieldd0;
void* fieldd8;
void* fielde0;
void* fielde8;
void* fieldf0;
void* fieldf8;
void* field100;
void* field108;
void* field110;
void* field118;
void* field120;
void* field128;
void* field130;
void* field138;
void* field140;
void* resource;
void* field150;
void* field158;
void* field160;
void* field168;
void* field170;
void* field178;
void* buffer;void FUN_141bb15e0(void*);void FUN_142976710();BSDynamicLines* FUN_1429770a0(unsigned);};
BSDynamicLines* BSDynamicLines::FUN_1429770a0(unsigned flags){vtable=DAT_1430a3338;if(buffer)NiFree(buffer);if(resource){DAT_145c08f08->Release(resource);FUN_141bb15e0(0);}FUN_142976710();if(flags&1){if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);DAT_1438cc980.Deallocate(this,true);}return this;}
}   // namespace f4m_1429770a0

// @f4 0x142977140
namespace f4m_142977140 {
class NiRTTI;
class BSDynamicLines;
extern const NiRTTI DAT_1467362c0;

// src: RTTI identifies the receiver of FUN_142977140. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSDynamicLines_GetRTTI(const BSDynamicLines*)
{
    return &DAT_1467362c0;
}
}   // namespace f4m_142977140

// @f4 0x142977150
namespace f4m_142977150 {
struct Object
{
	void** pVtable;
	char pad08[0x28];
	void** pVtable30;
};
extern void* DAT_142eb9108[];
extern void* DAT_142eb9148[];
void FUN_142971890(void* apThis);
void FUN_141b93a00(Object* apThis);

void FUN_142977150(Object* apThis)
{
	apThis->pVtable = DAT_142eb9108;
	apThis->pVtable30 = DAT_142eb9148;
	FUN_142971890(&apThis->pVtable30);
	FUN_141b93a00(apThis);
}
}   // namespace f4m_142977150

// @f4 0x142977190
namespace f4m_142977190 {
class BSResourceNiBinaryStream {
public:
    virtual ~BSResourceNiBinaryStream();
    char pad[0x28];
    bool IsValid();
};

class BSStreamParserData {
public:
    virtual ~BSStreamParserData();
    virtual bool Begin() = 0;
};

class BSResourceStreamParser : public BSResourceNiBinaryStream, public BSStreamParserData {
public:
    virtual bool Begin();
};

// src: PC_PDB_2019 0x142977190
bool BSResourceStreamParser::Begin() {
    return BSResourceNiBinaryStream::IsValid();
}
}   // namespace f4m_142977190

// @f4 0x1429771a0
namespace f4m_1429771a0 {
class BSResourceStreamParser;

void FUN_1429771a0(BSResourceStreamParser*)
{
}
}   // namespace f4m_1429771a0

// @f4 0x1429771b0
namespace f4m_1429771b0 {
void *FUN_1429771b0(void *object) { return static_cast<char *>(object) - 0x30; }
}   // namespace f4m_1429771b0

// @f4 0x1429771c0
namespace f4m_1429771c0 {
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

class CullingProcessBase_FUN_141ccde90 {
public:
    CullingProcessBase_FUN_141ccde90();
    virtual void Slot0();
    void* field008;
    void* field010;
    void* field018;
    void* field020;
    void* field028;
    void* field030;
    void* field038;
    void* field040;
    void* field048;
    void* field050;
    void* field058;
    void* field060;
    void* field068;
    void* field070;
    void* field078;
    void* field080;
    void* field088;
    void* field090;
    void* field098;
    void* field0a0;
    void* field0a8;
    void* field0b0;
    void* field0b8;
    void* field0c0;
    void* field0c8;
    void* field0d0;
    void* field0d8;
    void* field0e0;
    void* field0e8;
    void* field0f0;
    void* field0f8;
    void* field100;
    void* field108;
    void* field110;
    void* field118;
    void* field120;
    void* field128;
    void* field130;
    void* field138;
    void* field140;
    void* field148;
    void* field150;
    void* field158;
    void* field160;
    void* field168;
    void* field170;
    void* field178;
    void* field180;
    void* field188;
    void* field190;
    void* field198;
    void* field1a0;
};

struct CullingBounds_FUN_141baac60 {
    CullingBounds_FUN_141baac60();
    uint64_t data[2];
};

struct ScaleSet {
    ScaleSet() : x(DAT_145c08da0), y(DAT_145c08da4), z(DAT_145c08da8) {}
    float x;
    float y;
    float z;
};

struct ZeroPtr {
    ZeroPtr() : value(0) {}
    void* value;
};

struct ZeroPair {
    ZeroPair() : a(0), b(0) {}
    uint32_t a;
    uint32_t b;
};

class BSParabolicCullingProcess : public CullingProcessBase_FUN_141ccde90 {
public:
    BSParabolicCullingProcess();
    virtual void Slot0();
    ZeroPtr field1a8;
    CullingBounds_FUN_141baac60 bounds;
    ScaleSet scale;
    ZeroPair zeroA;
    uint32_t field1d4;
    ZeroPair zeroB;
};

// src: BSParabolicCullingProcess, named by its vtable symbol
BSParabolicCullingProcess::BSParabolicCullingProcess()
{
}
}   // namespace f4m_1429771c0

// @f4 0x142977250
namespace f4m_142977250 {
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

// src: RTTI (??_7BSParabolicCullingProcess@@6B@ at DAT_1430a3568, the vtable this teardown installs).
extern const void* DAT_1430a3568;

// A BSParabolicCullingProcess: the culling-process base part (torn down by FUN_141ccdf10) up to +0x1a8, then two
// reference-counted pointers of its own.
struct BSParabolicCullingProcess
{
	const void* m_vtable;  // 000
	uint64_t unk008, unk010, unk018, unk020, unk028, unk030, unk038, unk040;  // 008-047
	uint64_t unk048, unk050, unk058, unk060, unk068, unk070, unk078, unk080;  // 048-087
	uint64_t unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8, unk0C0;  // 088-0C7
	uint64_t unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8, unk100;  // 0C8-107
	uint64_t unk108, unk110, unk118, unk120, unk128, unk130, unk138, unk140;  // 108-147
	uint64_t unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180;  // 148-187
	uint64_t unk188, unk190, unk198, unk1A0;                                  // 188-1A7
	NiPointer<NiRefObject> m_object1A8;  // 1A8
	uint64_t unk1B0, unk1B8, unk1C0, unk1C8, unk1D0;  // 1B0-1D7
	NiPointer<NiRefObject> m_object1D8;  // 1D8

	void FUN_142977250();
	void FUN_141ccdf10();
};

// The destructor written out: installs the class's vtable, releases the pointers at +0x1d8 and +0x1a8, then the
// base part's teardown.
void BSParabolicCullingProcess::FUN_142977250()
{
	m_vtable = &DAT_1430a3568;
	m_object1D8.Release();
	m_object1A8.Release();
	FUN_141ccdf10();
}
}   // namespace f4m_142977250

// @f4 0x1429772b0
namespace f4m_1429772b0 {
struct NiBound {
  float center[3];
  union {
    float radius;
    unsigned radiusBits;
  };
};
class BSCullingProcess;
class NiAVObject {
public:
  struct Methods {
    void *baseMethods[57];
    void (*OnVisible)(NiAVObject *, BSCullingProcess *);
  } *methods;
  char objectAndTransforms[168];
  NiBound m_kWorldBound;
  char m_kPreviousWorld[64];
  void *m_spCollisionObject;
  uint64_t m_uFlags;

  bool flag(unsigned bit) const { return ((m_uFlags >> bit) & 1) != 0; }
  void accumulated(bool value) {
    if (value)
      m_uFlags |= uint64_t(1) << 42;
    else
      m_uFlags &= ~(uint64_t(1) << 42);
  }
};
struct NiFrustumPlanes {
  float m_akCullingPlanes[6][4];
  unsigned m_uiActivePlanes, m_uiBasePlaneStates, m_Pad[2];
};
class NiCullingProcess {
public:
  struct Methods {
    void *baseMethods[31];
    bool (*TestBaseVisibility)(NiCullingProcess *, const NiBound &);
  };
  virtual void Process(NiAVObject *);
  const Methods *dispatchTable() const {
    return *reinterpret_cast<const Methods *const *>(this);
  }
  bool m_bUseVirtualAppend;
  void *m_pkVisibleSet;
  const void *m_pkCamera;
  float m_kFrustum[7];
  NiFrustumPlanes m_kPlanes, kCustomCullPlanes;
  bool m_bCameraRelatedUpdates, bUpdateAccumulateFlag, bIgnorePreprocess,
      bCustomCullPlanes;

protected:
  void DoCulling(NiAVObject *);
};
struct BSCompoundFrustum {
  char kPlanes[24], kFunctionOperators[24];
  NiFrustumPlanes kViewFrustum;
  float kViewPosition[3];
  void *pCamera;
  void *pCPUFeatures;
  int iFreePlane, iFreeOp, iFirstOp;
  bool bSkipViewFrustum;
};
extern void FUN_141cf2770(BSCompoundFrustum *, int *__restrict, unsigned);
extern bool FUN_141cf0eb0(BSCompoundFrustum *, NiAVObject *);
extern void FUN_141cf27c0(BSCompoundFrustum *, int *, unsigned);
class BSCullingProcess : public NiCullingProcess {
protected:
  char kRoomSharedMap[48];
  void *pPortalGraphEntry;
  unsigned kCullMode, eTypeStackA[10], iCTStackIndex;
  BSCompoundFrustum *pCompoundFrustum;
  void *spAccumulator;
  bool bRecurseToGeometry;

public:
  virtual void Process(NiAVObject *);
};


class BSParabolicCullingProcess : public BSCullingProcess {
  float fCameraRadius;
  void *spBackAccumulator;
  float kCameraPlane[4];
  NiBound kCameraBound;
  unsigned uiAppendState;

public:
  virtual void Process(NiAVObject *);
};
extern unsigned FUN_142977950(BSParabolicCullingProcess *, const NiBound &);
extern void FUN_142977750(BSParabolicCullingProcess *, NiAVObject *);

// src: PC_PDB_2019 0x1429772b0
void BSParabolicCullingProcess::Process(NiAVObject *apObject) {
  if (kCullMode == 1 || kCullMode == 2) {
    if (kCullMode == 1) {
      apObject->methods->OnVisible(apObject, this);
      if (bUpdateAccumulateFlag) apObject->accumulated(true);
    } else if (bUpdateAccumulateFlag) apObject->accumulated(false);
  } else if (apObject->flag(26) && !bIgnorePreprocess) {
    if (!apObject->flag(39)) {
      apObject->methods->OnVisible(apObject, this);
      if (bUpdateAccumulateFlag) apObject->accumulated(true);
    } else if (bUpdateAccumulateFlag) apObject->accumulated(false);
  } else if (pCompoundFrustum && pCompoundFrustum->iFreeOp && kCullMode != 3) {
    if (!apObject->flag(11)) {
      int puisaveActive[256];
      FUN_141cf2770(pCompoundFrustum, puisaveActive, 256);
      BSCompoundFrustum *frustum = pCompoundFrustum;
      if (frustum->bSkipViewFrustum) {
        if (FUN_141cf0eb0(frustum, apObject)) FUN_142977750(this, apObject);
      } else {
        unsigned state = FUN_142977950(this, apObject->m_kWorldBound);
        if (state && FUN_141cf0eb0(frustum, apObject)) {
          uiAppendState = state;
          apObject->methods->OnVisible(apObject, this);
          if (bUpdateAccumulateFlag) apObject->accumulated(true);
        } else if (bUpdateAccumulateFlag) apObject->accumulated(false);
      }
      FUN_141cf27c0(pCompoundFrustum, puisaveActive, 256);
    } else {
      uiAppendState = 3;
      apObject->methods->OnVisible(apObject, this);
      if (bUpdateAccumulateFlag) apObject->accumulated(true);
    }
  } else if (apObject->flag(11)) {
    uiAppendState = 3;
    apObject->methods->OnVisible(apObject, this);
    if (bUpdateAccumulateFlag) apObject->accumulated(true);
  } else FUN_142977750(this, apObject);
}
}   // namespace f4m_1429772b0

// @f4 0x142977510
namespace f4m_142977510 {
struct Worker { char fields[0x160]; char view; };
struct Hook { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void Apply(Worker*); };
struct Context;
struct Handler { void FUN_141ba4740(Context*); };
struct Context {
 void* p0; void* p8; void* temporary; Worker* worker;
 char fields20[0x7c]; unsigned count; char fieldsa0[0xf0]; Hook* hook;
 void FUN_141bc4b70(void*);
 void FUN_142977510(Worker* current,Handler* handler,void* replacement);
};
// src: ordered context save/invoke/restore structure corroborated by NiCullingProcess reference.
void Context::FUN_142977510(Worker* current,Handler* handler,void* replacement) {
 if(current && handler) {
  worker=current;
  FUN_141bc4b70(&current->view);
  void* previous=0;
  count=0;
  if(replacement) { previous=temporary; temporary=replacement; }
  if(!temporary && hook)hook->Apply(current);
  handler->FUN_141ba4740(this);
  if(replacement)temporary=previous;
 }
}
}   // namespace f4m_142977510

// @f4 0x1429775c0
namespace f4m_1429775c0 {
// src: PC_PDB_2019 0x1429775c0

class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}

    float x;
    float y;
    float z;
};

class NiMatrix3
{
public:
    float m_pfEntries[3][4];
};

class NiTransform
{
public:
    NiMatrix3 m_kRotate;
    NiPoint3 m_kTranslate;
    float m_fScale;
};

class NiPlane
{
public:
    NiPlane(const NiPoint3& akNormal, const NiPoint3& akPoint);

    NiPoint3 m_kNormal;
    float m_fConstant;
};

class NiBound
{
public:
    NiPoint3 m_kCenter;
    float m_fRadius;
};

class NiRefObject
{
public:
    virtual void Unused();

    long m_uiRefCount;
};

class NiObjectNET : public NiRefObject
{
public:
    unsigned long long unk10;
    unsigned long long unk18;
    unsigned long long unk20;
    unsigned long long unk28;
};

class NiAVObject : public NiObjectNET
{
public:
    NiTransform m_kLocal;
    NiTransform m_kWorld;
};

class NiCamera : public NiAVObject
{
};

template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                _InterlockedIncrement(&apObject->m_uiRefCount);
            m_pObject = apObject;
        }
        return *this;
    }

    T* m_pObject;
};

class BSParabolicCullingProcess
{
public:
    void SetCamera(NiCamera* apCamera, float afRadius, bool abOwnCamera);

    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    NiCamera* spCamera;
    unsigned long long unk20;
    unsigned long long unk28;
    unsigned long long unk30;
    unsigned long long unk38;
    unsigned long long unk40;
    unsigned long long unk48;
    unsigned long long unk50;
    unsigned long long unk58;
    unsigned long long unk60;
    unsigned long long unk68;
    unsigned long long unk70;
    unsigned long long unk78;
    unsigned long long unk80;
    unsigned long long unk88;
    unsigned long long unk90;
    unsigned int unk98;
    unsigned int unk9c;
    unsigned long long unkA0;
    unsigned long long unkA8;
    unsigned long long unkB0;
    unsigned long long unkB8;
    unsigned long long unkC0;
    unsigned long long unkC8;
    unsigned long long unkD0;
    unsigned long long unkD8;
    unsigned long long unkE0;
    unsigned long long unkE8;
    unsigned long long unkF0;
    unsigned long long unkF8;
    unsigned long long unk100;
    unsigned long long unk108;
    unsigned long long unk110;
    unsigned long long unk118;
    unsigned long long unk120;
    unsigned long long unk128;
    unsigned long long unk130;
    unsigned long long unk138;
    unsigned long long unk140;
    unsigned long long unk148;
    unsigned long long unk150;
    unsigned long long unk158;
    unsigned long long unk160;
    unsigned long long unk168;
    unsigned long long unk170;
    unsigned long long unk178;
    unsigned long long unk180;
    unsigned long long unk188;
    unsigned long long unk190;
    unsigned long long unk198;
    float fCameraRadius;
    unsigned long long spBackAccumulator;
    NiPlane kCameraPlane;
    NiBound kCameraBound;
    unsigned int uiAppendState;
    unsigned int unk1d4;
    NiPointer<NiCamera> spOwnedCamera;
};

void BSParabolicCullingProcess::SetCamera(NiCamera* apCamera, float afRadius, bool abOwnCamera)
{
    spCamera = apCamera;

    if (abOwnCamera && spOwnedCamera.m_pObject == 0)
        spOwnedCamera = apCamera;

    kCameraPlane = NiPlane(NiPoint3(apCamera->m_kWorld.m_kRotate.m_pfEntries[0][0],
                                    apCamera->m_kWorld.m_kRotate.m_pfEntries[0][1],
                                    apCamera->m_kWorld.m_kRotate.m_pfEntries[0][2]),
                           apCamera->m_kWorld.m_kTranslate);
    kCameraBound.m_kCenter = apCamera->m_kWorld.m_kTranslate;
    (&kCameraBound.m_fRadius)[0] = afRadius;
    fCameraRadius = afRadius;
    unk9c = 0;
    (void)apCamera->m_kWorld.m_kRotate.m_pfEntries[0][3];
}
}   // namespace f4m_1429775c0

// @f4 0x1429776a0
namespace f4m_1429776a0 {
// A reference-counted object that frees itself.  src: reasoned name
struct RefObject {
    virtual void Unknown00();
    virtual void DeleteThis() = 0;  // vtable +0x8
    volatile long refCount;
};

// An object holding a counted pointer at +0x1a8.  src: reasoned name
struct Holder {
    char unknown000[0x1a8];
    RefObject* object;

    void FUN_1429776a0(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
void Holder::FUN_1429776a0(RefObject* other)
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
}   // namespace f4m_1429776a0

// @f4 0x1429776e0
namespace f4m_1429776e0 {
class NiAVObject;

// src: reasoned. One of the two hemisphere cullers; vtable slot 45 processes an object.
class ParabolicHemisphereCuller {
public:
    virtual ~ParabolicHemisphereCuller();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Process(NiAVObject* object);
};

// src: RTTI (.?AVBSParabolicCullingProcess@@); fields from this function
class BSParabolicCullingProcess {
public:
    virtual ~BSParabolicCullingProcess();

    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    void* unk170;
    void* unk178;
    void* unk180;
    void* unk188;
    ParabolicHemisphereCuller* frontCuller;   // 190
    void* unk198;
    void* unk1A0;
    ParabolicHemisphereCuller* backCuller;    // 1A8
    void* unk1B0;
    void* unk1B8;
    void* unk1C0;
    void* unk1C8;
    uint32_t hemispheres;                     // 1D0 (1 front, 2 back, 3 both)
};

// src: RTTI (slot 27 of BSParabolicCullingProcess's vtable) and a reasoned name. Hands the object to the front and/or
// back hemisphere culler, as the process is set up.
void Process(BSParabolicCullingProcess* process, NiAVObject* object)
{
    if (process->hemispheres == 1 || process->hemispheres == 3) {
        if (process->frontCuller) {
            process->frontCuller->Process(object);
        }
    }
    if (process->hemispheres == 2 || process->hemispheres == 3) {
        if (process->backCuller) {
            process->backCuller->Process(object);
        }
    }
}
}   // namespace f4m_1429776e0

// @f4 0x142977750
namespace f4m_142977750 {
extern "C" int FUN_142977950(void* self, void* arg);

struct Cls_142977750 {
    uint8_t unk00[0x11d];
    uint8_t f11d;
    uint8_t unk11e[0xb2];
    int f1d0;
};

struct Cls_142977750_arg {
    uint8_t unk00[0x108];
    uint64_t f108;
};

extern "C" void FUN_142977750(Cls_142977750* self, Cls_142977750_arg* arg)
{
    int result = FUN_142977950(self, reinterpret_cast<uint8_t*>(arg) + 0xb0);
    self->f1d0 = result;
    if (result != 0) {
        void** vtable = *reinterpret_cast<void***>(arg);
        typedef void (*Fn)(void*, void*);
        Fn fn = reinterpret_cast<Fn>(vtable[0x1c8 / 8]);
        fn(arg, self);
        if (self->f11d != 0) {
            arg->f108 |= 0x40000000000ULL;
        }
    }
}
}   // namespace f4m_142977750

// @f4 0x142977870
namespace f4m_142977870 {
// The two-float extent pair stored at offset 0x60 of the input record.
struct Extents { float first, second; };

// Input record, reconstructed from the field offsets this function reads.
struct CullInput {
    char reserved0[0x10];
    float position[3];       // 0x10
    char reserved1[0x44];    // up to 0x60
    Extents extents;         // 0x60
};

// The bounding sphere handed to the next culling stage.
struct CullSphere {
    float x, y, z;
    float radius;
};

struct CullVtable {
    void* slots[31];
    void (*accept)(void*, const CullSphere&);
};

// BSParabolicCullingProcess.  src: RTTI (class key ??_R0?AVBSParabolicCullingProcess@@@8,
// vtable ??_7BSParabolicCullingProcess@@6B@); this is virtual slot 30.
struct BSParabolicCullingProcess {
    CullVtable* vtable;

    void Process(const CullInput* input);
};

// Take the larger of the two extents as the sphere radius.
static inline float largerExtent(Extents e) {
    return e.first > e.second ? e.first : e.second;
}

void BSParabolicCullingProcess::Process(const CullInput* input) {
    float radius = largerExtent(input->extents);

    CullSphere sphere;
    sphere.x = input->position[0];
    sphere.y = input->position[1];
    sphere.z = input->position[2];
    sphere.radius = radius;

    vtable->accept(this, sphere);
}
}   // namespace f4m_142977870

// @f4 0x1429778e0
namespace f4m_1429778e0 {
// src: modding community (NiPoint3); the query block is a reasoned layout (a point and a zeroed word)
struct ParabolicPoint3 {
    float x;
    float y;
    float z;
};

struct ParabolicQuery {
    ParabolicPoint3 center;  // 00
    uint32_t unk0C;          // 0C (zeroed)
};

extern ParabolicPoint3 DAT_145c08da0;  // the point every query starts from

// src: modding community (NiAVObject: slot 46 fills the query block)
class ParabolicCulledObject {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46(ParabolicQuery& query);  // slot 46
};

// src: reasoned layout from this function: the argument, its object at +0x18
struct ParabolicCullArgument {
    uint8_t unk00[0x18];
    ParabolicCulledObject* object;  // 18
};

// src: RTTI (.?AVBSParabolicCullingProcess@@, a BSCullingProcess); slot 31 takes the query
class ParabolicCullingProcessView {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31(ParabolicQuery& query);  // slot 31
};

// src: RTTI (slot 29 of BSParabolicCullingProcess's vtable); the function's name is not known. Builds the argument
// object's query block from the start point (slot 46) and hands it to the process's slot 31.
void FUN_1429778e0(ParabolicCullingProcessView* process, ParabolicCullArgument* argument)
{
    ParabolicQuery query;
    query.unk0C = 0;
    query.center.x = DAT_145c08da0.x;
    query.center.y = DAT_145c08da0.y;
    query.center.z = DAT_145c08da0.z;
    argument->object->Slot46(query);
    process->Slot31(query);
}
}   // namespace f4m_1429778e0

// @f4 0x142977a40
namespace f4m_142977a40 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);

// A reference-counted object released through its second virtual.
struct RefCountedObject
{
    virtual ~RefCountedObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

inline void ReleaseReference(RefCountedObject* object)
{
    if (object)
    {
        long count = _InterlockedDecrement(&object->refCount);
        if (count == 0)
            object->DeleteThis();
    }
}

struct BSParabolicCullingProcess;
void FUN_141ccdf10(BSParabolicCullingProcess* process);

extern const void* DAT_1430a3568[];

// src: RTTI (class name from the vtable)
struct BSParabolicCullingProcess
{
    const void* const* vtable;  // 000

    // A held reference at a byte offset into the object (the members between are not modelled).
    RefCountedObject*& GetMember(uint32_t offset) { return *reinterpret_cast<RefCountedObject**>(reinterpret_cast<uint8_t*>(this) + offset); }

    BSParabolicCullingProcess* FUN_142977a40(uint32_t flags);
};

// Scalar deleting destructor: releases the two held references, runs the base destructor and frees the block on bit 0.
BSParabolicCullingProcess* BSParabolicCullingProcess::FUN_142977a40(uint32_t flags)
{
    vtable = DAT_1430a3568;
    ReleaseReference(GetMember(0x1d8));
    ReleaseReference(GetMember(0x1a8));
    FUN_141ccdf10(this);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_142977a40

// @f4 0x142977ae0
namespace f4m_142977ae0 {
extern char DAT_1467362d0;

char *FUN_142977ae0() { return &DAT_1467362d0; }
}   // namespace f4m_142977ae0

// @f4 0x142977b10
namespace f4m_142977b10 {
struct Object;

#pragma pack(push, 1)
struct Object
{
	void** pVtable;
	char pad08[0x198];
	BSTArrayHeapAllocator k1a0;
	unsigned int u1b0;
	char pad1b4[0x4];
	BSTArrayHeapAllocator k1b8;
	unsigned int u1c8;
	char pad1cc[0x4];
	BSTArrayHeapAllocator k1d0;
	unsigned int u1e0;
	char pad1e4[0x4];
	BSTArrayHeapAllocator k1e8;
	unsigned int u1f8;
	char pad1fc[0x4];
	BSTArrayHeapAllocator k200;
	unsigned int u210;
};
#pragma pack(pop)

extern void* DAT_143097f98[];
void FUN_141b10fc0(void*);
void FUN_141b11250(void*);
void FUN_141ccdf10(Object*);

void FUN_142977b10(Object* apThis)
{
	apThis->pVtable = DAT_143097f98;
	if (apThis->k200.data)
	{
	apThis->k200.Deallocate();
	apThis->u210 = 0;
	}
	FUN_141b10fc0(&apThis->u210);
	FUN_141b11250(&apThis->k200);
	if (apThis->k1e8.data)
	{
	apThis->k1e8.Deallocate();
	apThis->u1f8 = 0;
	}
	FUN_141b10fc0(&apThis->u1f8);
	FUN_141b11250(&apThis->k1e8);
	if (apThis->k1d0.data)
	{
	apThis->k1d0.Deallocate();
	apThis->u1e0 = 0;
	}
	FUN_141b10fc0(&apThis->u1e0);
	FUN_141b11250(&apThis->k1d0);
	if (apThis->k1b8.data)
	{
	apThis->k1b8.Deallocate();
	apThis->u1c8 = 0;
	}
	FUN_141b10fc0(&apThis->u1c8);
	FUN_141b11250(&apThis->k1b8);
	if (apThis->k1a0.data)
	{
	apThis->k1a0.Deallocate();
	apThis->u1b0 = 0;
	}
	FUN_141b10fc0(&apThis->u1b0);
	FUN_141b11250(&apThis->k1a0);
	FUN_141ccdf10(apThis);
}
}   // namespace f4m_142977b10

// @f4 0x142977c50
namespace f4m_142977c50 {
class BSGeometry;
struct NiBound;

class NiBoundPtrArray {
public:
    unsigned Add(NiBound* const& bound);

private:
    unsigned char arrayData[0x18];
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    T& operator[](unsigned index) { return static_cast<T*>(data)[index]; }
    unsigned GetSize() const { return size; }

    void PushBack(const T& value)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        unsigned index = AddUninitialized(allocator, capacity, sizeof(T));
        if (index != ~0u)
            new (static_cast<T*>(data) + index) T(value);
    }

    void EmplaceBack(T value)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        unsigned index = AddUninitialized(allocator, capacity, sizeof(T));
        new (static_cast<T*>(data) + index) T(value);
    }
};

class NiVisibleArray;

class BSCullingProcess {
public:
    virtual ~BSCullingProcess();
    virtual void AppendVirtual(BSGeometry& geometry);

protected:
    unsigned char cullingData[0x188];
    NiVisibleArray* visibleArray;
    unsigned char visibilityState[8];
};

class BSGeometryListCullingProcess : public BSCullingProcess {
public:
    virtual void AppendVirtual(BSGeometry& geometry);

private:
    BSTArray<BSGeometry*> geometries;
    BSTArray<unsigned> groupStarts;
    BSTArray<unsigned> groupEnds;
    NiBoundPtrArray groupBounds;
    BSTArray<bool> groupFlags;
    NiBound* currentBound;
    unsigned currentGroup;
    bool currentGroupFlag;
    bool collectGroups;
};

// src: PC_PDB_2019 0x142977c50
void BSGeometryListCullingProcess::AppendVirtual(BSGeometry& geometry)
{
    if (collectGroups) {
        if (currentGroup == ~0u) {
            currentGroup = groupStarts.GetSize();
            groupStarts.EmplaceBack(geometries.GetSize());
            groupEnds.EmplaceBack(geometries.GetSize());
            groupBounds.Add(currentBound);
            groupFlags.PushBack(currentGroupFlag);
        } else {
            ++groupEnds[currentGroup];
        }
    }
    geometries.PushBack(&geometry);
    if (visibleArray)
        BSCullingProcess::AppendVirtual(geometry);
}
}   // namespace f4m_142977c50

// @f4 0x142977df0
namespace f4m_142977df0 {
// src: modding community (Gamebryo NiAVObject); slot 8 hands back the object as a node-like type, or null
class CulledObject {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual CulledObject* Slot08();  // slot 8
};

// src: modding community (BSTArray<NiAVObject*>: heap block, then the count; PushBack inlined)
struct CulledObjectArray {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10

    void PushBack(CulledObject* const& object)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(CulledObject*));
        new (&static_cast<CulledObject**>(allocator.data)[index]) CulledObject*(object);
    }
};

// src: RTTI (.?AVBSGeometryListCullingProcess@@, a BSCullingProcess); fields from this function
class GeometryListCullingView {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27(CulledObject* object);  // slot 27

    void FUN_142977df0(CulledObject* object);

    uint8_t unk008[0x1a0 - 8];
    CulledObjectArray geometry;  // 1A0 the collected objects
};

// src: RTTI (slot 28 of BSGeometryListCullingProcess's vtable); the function's name is not known. Objects that
// answer slot 8 go to slot 27 with that answer; the rest are appended to the list at +0x1A0.
void GeometryListCullingView::FUN_142977df0(CulledObject* object)
{
    CulledObject* node = object->Slot08();
    if (node) {
        Slot27(node);
        return;
    }
    geometry.PushBack(object);
}
}   // namespace f4m_142977df0

// @f4 0x142977e80
namespace f4m_142977e80 {
struct Array_142977e80 {
    void* data;      // 00
    char pad08[8];
    uint32_t size;   // 10
    char pad14[4];
};
struct Object_142977e80 {
    char pad00[0x1a0];
    Array_142977e80 arrays[5];  // 1A0
};

// Empties the five arrays at +0x1a0 that have storage.
void FUN_142977e80(Object_142977e80* object)
{
    if (object->arrays[0].data) {
        object->arrays[0].size = 0;
    }
    if (object->arrays[1].data) {
        object->arrays[1].size = 0;
    }
    if (object->arrays[2].data) {
        object->arrays[2].size = 0;
    }
    if (object->arrays[3].data) {
        object->arrays[3].size = 0;
    }
    if (object->arrays[4].data) {
        object->arrays[4].size = 0;
    }
}
}   // namespace f4m_142977e80

// @f4 0x142977ee0
namespace f4m_142977ee0 {
class GroupedItemVisitor
{
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Unknown13();
    virtual void Unknown14();
    virtual void Unknown15();
    virtual void Unknown16();
    virtual void Unknown17();
    virtual void Unknown18();
    virtual void Unknown19();
    virtual void Unknown20();
    virtual void Unknown21();
    virtual void Unknown22();
    virtual void Unknown23();
    virtual void Unknown24();
    virtual void Unknown25();
    virtual void Unknown26();
    virtual void Unknown27();
    virtual void Unknown28();
    virtual void Unknown29();
    virtual void Unknown30();
    virtual void Unknown31();
    virtual void Unknown32();
    virtual void Unknown33();
    virtual void Unknown34();
    virtual void Unknown35();
    virtual void Unknown36();
    virtual void Unknown37();
    virtual void Unknown38();
    virtual void Unknown39();
    virtual void Unknown40();
    virtual void Unknown41();
    virtual void Unknown42();
    virtual void BeginGroup(void* group, uint8_t flags);
    virtual void EndGroup();
    virtual void VisitItem(void* item);
};

// Items with groups laid over them: group g spans items groupBegin[g] to groupEnd[g]. Each list is a BSTArray.
struct GroupedItemList {
    uint8_t unknown000[0x1a0];
    BSTArrayHeapAllocator items;       // void*
    BSTArrayBase itemCount;
    BSTArrayHeapAllocator groupBegin;  // uint32_t
    BSTArrayBase groupCount;
    BSTArrayHeapAllocator groupEnd;    // uint32_t
    BSTArrayBase groupEndCount;
    BSTArrayHeapAllocator groups;      // void*
    BSTArrayBase groupsCount;
    BSTArrayHeapAllocator groupFlags;  // uint8_t
};

// src: reasoned name (walks the items in order, opening and closing each group around the items it spans)
void FUN_142977ee0(GroupedItemList* list, GroupedItemVisitor* visitor)
{
    uint32_t group = 0;
    for (uint32_t i = 0; i < list->itemCount.size; ++i) {
        if (group < list->groupCount.size && i == static_cast<uint32_t*>(list->groupBegin.data)[group]) {
            visitor->BeginGroup(static_cast<void**>(list->groups.data)[group], static_cast<uint8_t*>(list->groupFlags.data)[group]);
        }
        visitor->VisitItem(static_cast<void**>(list->items.data)[i]);
        if (group < list->groupCount.size && i == static_cast<uint32_t*>(list->groupEnd.data)[group]) {
            visitor->EndGroup();
            ++group;
        }
    }
}
}   // namespace f4m_142977ee0

// @f4 0x142977fb0
namespace f4m_142977fb0 {
struct BSCullingProcess;
struct NiAVObject;

struct CullerVtbl
{
    char pad[0xc8];
    void (*addObject)(BSCullingProcess*, NiAVObject*);
    void (*processFirst)(BSCullingProcess*, void*, NiAVObject*, int);
};

struct Culler
{
    CullerVtbl* vptr;
    char pad[0x10];
    void* field18;
};

struct ObjectArray
{
    NiAVObject** data;
    char pad[8];
    unsigned int size;
};

struct BSGeometryListCullingProcess
{
    char pad[0x1a0];
    ObjectArray objects;

    // src: PC_PDB_2019 0x142977fb0
    void CullCollectedGeometry(BSCullingProcess* apCuller) const;
};

void BSGeometryListCullingProcess::CullCollectedGeometry(BSCullingProcess* apCuller) const
{
    unsigned int n = objects.size;
    if (n)
    {
        Culler* c = (Culler*)apCuller;
        NiAVObject* first = objects.data[0];
        void* p = c->field18;
        c->vptr->processFirst(apCuller, p, first, 0);
        for (unsigned int i = 1; i < n; ++i)
        {
            Culler* cv = (Culler*)apCuller;
            NiAVObject* obj = objects.data[i];
            cv->vptr->addObject(apCuller, obj);
        }
    }
}
}   // namespace f4m_142977fb0
