// src/f4staging/f4blk_140730000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <xmmintrin.h>
#include "TESForm.h"
#include <emmintrin.h>

// @f4 0x140732200
namespace f4m_140732200 {
// addr: 0x140732200
// src: public symbol PC_PDB_2019 0x140732200
// BSTempEffectGeometryDecal::DetachFromWorld()

class NiAVObject;

class NiRefObject_140732200
{
public:
    virtual ~NiRefObject_140732200();
    virtual void DeleteThis() throw();

    long m_uiRefCount;

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&m_uiRefCount) == 0)
            DeleteThis();
    }
};

template <class T>
class NiPointer_140732200
{
public:
    NiPointer_140732200(T* p) : m_pObject(p)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer_140732200()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer_140732200& operator=(T* p)
    {
        if (m_pObject != p)
        {
            T* old = m_pObject;
            m_pObject = p;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class NiNode;

class NiAVObject : public NiRefObject_140732200
{
public:
    char pad10[0x28 - 0x10];
    NiNode* m_pkParent;
    char pad30[0x108 - 0x30];
    unsigned long long m_uFlags;
    char pad110[0x134 - 0x110];
    unsigned short m_usFadeState;
};

class NiNode : public NiAVObject
{
public:
    virtual void V02(); virtual void V03(); virtual void V04(); virtual void V05();
    virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V0A(); virtual void V0B(); virtual void V0C(); virtual void V0D();
    virtual void V0E(); virtual void V0F(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V1A(); virtual void V1B(); virtual void V1C(); virtual void V1D();
    virtual void V1E(); virtual void V1F(); virtual void V20(); virtual void V21();
    virtual void V22(); virtual void V23(); virtual void V24(); virtual void V25();
    virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29();
    virtual void V2A(); virtual void V2B(); virtual void V2C(); virtual void V2D();
    virtual void V2E(); virtual void V2F(); virtual void V30(); virtual void V31();
    virtual void V32(); virtual void V33(); virtual void V34(); virtual void V35();
    virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V3A(); virtual void V3B(); virtual void V3C();
    virtual void DetachChild(NiAVObject* pkChild) throw();
};

class BSFadeNode : public NiNode
{
public:
    static BSFadeNode* FindParentFadeNode(NiAVObject* pkObject) throw();
    bool AtomicUpdateGeomArray(bool bForce) throw();
};

class BSTempEffectGeometryDecal_140732200
{
public:
    void FUN_140732200();

    char pad00[0x40];
    NiPointer_140732200<NiAVObject> spGeometry;
    char pad48[0x60 - 0x48];
    NiPointer_140732200<NiNode> spAttachNode;
};

void BSTempEffectGeometryDecal_140732200::FUN_140732200()
{
    spAttachNode->DetachChild(spGeometry);
    BSFadeNode* spFadeNode = BSFadeNode::FindParentFadeNode(spAttachNode);
    if (spFadeNode)
        spFadeNode->IncRefCount();
    NiNode* pkNode = spAttachNode;
    NiNode* pkParent = pkNode->m_pkParent;
    if (pkParent && pkNode->m_usFadeState == 0)
        pkParent->DetachChild(pkNode);
    if (spFadeNode)
    {
        spFadeNode->m_uFlags &= ~0x40000000ULL;
        spFadeNode->AtomicUpdateGeomArray(false);
    }
    spAttachNode = 0;
    spGeometry = 0;
    if (spFadeNode)
    {
        long lCount = _InterlockedDecrement(&spFadeNode->m_uiRefCount);
        if (lCount == 0)
            spFadeNode->DeleteThis();
    }
}
}   // namespace f4m_140732200

// @f4 0x140732900
namespace f4m_140732900 {
class NiMatrix3 {
public:
  __m128 m_pEntry[3];
};

class BGSSaveGameBuffer {
public:
  virtual ~BGSSaveGameBuffer();
  void SaveFormID(const TESForm *apForm, unsigned aiUnusuedMetaDataArg) throw();
  void SaveData(const NiMatrix3 *, unsigned, unsigned);
  void SaveDataEndian(const void *apData, unsigned auiSize,
                      unsigned auiElementSize, unsigned aiUnusuedMetaDataArg);
  template <class T>
  void SaveData(const T *apData, unsigned auiSize,
                unsigned aiUnusuedMetaDataArg = 0) {
    if (auiSize == sizeof(T)) {
      T value = *apData;
      unsigned end = iBufferPosition + sizeof(T);
      if (end > iBufferSize)
        ExpandBuffer(end);
      *reinterpret_cast<T *>(Buffer + iBufferPosition) = value;
      iBufferPosition = end;
    } else {
      SaveDataEndian(apData, auiSize, sizeof(T), aiUnusuedMetaDataArg);
    }
  }

  __forceinline void SaveData(const NiPoint3 *point, unsigned size,
                              unsigned metadata = 0) {
    const NiPoint3 &aPoint = *point;
    if (size == sizeof(NiPoint3)) {
      unsigned uiEnd = iBufferPosition + sizeof(NiPoint3);
      float fX = aPoint.x;
      float fY = aPoint.y;
      float fZ = aPoint.z;
      if (uiEnd > iBufferSize)
        ExpandBuffer(uiEnd);
      float *pDest = reinterpret_cast<float *>(Buffer + iBufferPosition);
      pDest[0] = fX;
      pDest[1] = fY;
      pDest[2] = fZ;
      iBufferPosition = uiEnd;
    } else {
      SaveDataEndian(point, size, sizeof(float), metadata);
    }
  }

protected:
  void ExpandBuffer(unsigned auiMinSize);

public:
  char *Buffer;
  unsigned iBufferSize;
  unsigned iBufferPosition;
};

class NiAVObject {};
class BSTriShape : public NiAVObject {};
class NiNode : public NiAVObject {};
class NiTexture {
public:
  char textureState[0x42];
  unsigned char m_bIsDDX : 1;
  unsigned char m_bIsSRGB : 1;
  static unsigned QLoadLevel();
};
namespace BSGraphics {
class Renderer {
public:
  bool IsTextureCubeMap(NiTexture *);
};
} // namespace BSGraphics
extern BSGraphics::Renderer DAT_1461e0900;
namespace BSResource {
struct FileID {
  unsigned uiFile, uiExt;
  FileID(const FileID &other) : uiFile(other.uiFile), uiExt(other.uiExt) {}
};
struct ID : FileID {
  unsigned uiDir;
  ID(const ID &other) : FileID(other), uiDir(other.uiDir) {}
};
} // namespace BSResource

struct TextureEntry {
  BSResource::ID id;
  char entryState[0x14];
  NiTexture *Data;
};
class BSTempEffect {
public:
  virtual void SaveGame(BGSSaveGameBuffer *);
  char effectState[0x10];
  TESForm *pCell;
  char timing[0x10];
};
class BSTempEffectGeometryDecal : public BSTempEffect {
public:
  struct SkinnedDecalCSData *pCSData;
  TextureEntry *hBaseTexture;
  class BSGeometry *spDecalGeometry;
  BSTriShape *spGeometry;
  unsigned short *pOldIndex;
  NiNode *spParent, *spDecalParent;
  NiMatrix3 kProjection;
  NiPoint3 pOrigin, pVector;
  float fScale;
  int iNumVerts;
  unsigned iBodyParts;
  float fDecalRotation;
  unsigned char SubTex;
  bool bDecalLoaded, bFading;
  virtual void SaveGame(BGSSaveGameBuffer *);
};
extern void BSSaveGameAVObject(BGSSaveGameBuffer *, NiAVObject const *, bool,
                               bool, unsigned);

// src: PC_PDB_2019 0x140732900
void BSTempEffectGeometryDecal::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) {
  BSTempEffect::SaveGame(apSaveGameBuffer);
  apSaveGameBuffer->SaveFormID(pCell, 0);
  apSaveGameBuffer->SaveData(&pOrigin, sizeof(pOrigin));
  apSaveGameBuffer->SaveData(&pVector, sizeof(pVector));
  apSaveGameBuffer->SaveData(&fScale, sizeof(fScale));
  apSaveGameBuffer->SaveData(&kProjection, sizeof(kProjection), 0);
  apSaveGameBuffer->SaveData(&iBodyParts, sizeof(iBodyParts));
  apSaveGameBuffer->SaveData(&fDecalRotation, sizeof(fDecalRotation));
  apSaveGameBuffer->SaveData(&SubTex, sizeof(SubTex));
  bool validTexture = hBaseTexture != 0;
  apSaveGameBuffer->SaveData(&validTexture, sizeof(validTexture));
  if (validTexture) {
    BSResource::ID key = hBaseTexture->id;
    unsigned dir = key.uiDir;
    unsigned file = key.uiFile;
    unsigned ext = key.uiExt;
    apSaveGameBuffer->SaveData(&dir, sizeof(dir));
    apSaveGameBuffer->SaveData(&file, sizeof(file));
    apSaveGameBuffer->SaveData(&ext, sizeof(ext));
    NiTexture *texture = hBaseTexture->Data;
    unsigned loadLevel = NiTexture::QLoadLevel();
    apSaveGameBuffer->SaveData(&loadLevel, sizeof(loadLevel));
    bool isSRGB = texture->m_bIsSRGB != 0;
    apSaveGameBuffer->SaveData(&isSRGB, sizeof(isSRGB));
    bool isCubeMap = DAT_1461e0900.IsTextureCubeMap(texture);
    apSaveGameBuffer->SaveData(&isCubeMap, sizeof(isCubeMap));
  }
  BSSaveGameAVObject(apSaveGameBuffer, spGeometry, true, true, 0);
  BSSaveGameAVObject(apSaveGameBuffer, spDecalParent, true, false, 0);
}
}   // namespace f4m_140732900

// @f4 0x140732c30
namespace f4m_140732c30 {
class TESObjectCELL : public TESForm {};
class NiNode;
class NiAVObject {
public:
  virtual ~NiAVObject();
  virtual void DeleteThis();
  long m_uiRefCount;
  void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
  void DecRefCount() {
    long remaining = _InterlockedDecrement(&m_uiRefCount);
    if (!remaining)
      DeleteThis();
  }
  char namedObjectData[28];
  NiNode *m_pkParent;
};
class BSTriShape : public NiAVObject {};
class NiNode : public NiAVObject {};
template <class T> class NiPointer {
public:
  T *ptr;
  void operator=(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        value->IncRefCount();
      ptr = value;
      if (old)
        old->DecRefCount();
    }
  }
};
class NiMatrix3 {
public:
  float rows[3][4];
};
class BGSLoadGameBuffer {
public:
  virtual ~BGSLoadGameBuffer();
  virtual unsigned char GetVersion();
  template <class T> bool LoadFormID(T *&form);
  template <class T> void LoadData(T *value, unsigned size);
  void LoadData(NiPoint3 *value, unsigned size);
  void LoadData(NiMatrix3 *value, unsigned size);
};
class BSTempEffect;
extern void FUN_14072e730(BSTempEffect *, BGSLoadGameBuffer *);
extern bool FUN_140d06bc0(BGSLoadGameBuffer *, unsigned int &);
extern TESForm *FUN_140152c90(unsigned);
extern void FUN_140d06e20(BGSLoadGameBuffer *, void *, unsigned, unsigned);
extern void FUN_140d06e60(BGSLoadGameBuffer *, NiMatrix3 *, unsigned);
extern int FUN_141c961e0(void *, void *, bool, unsigned, unsigned, bool, bool,
                         bool);
extern bool FUN_140ce84e0(BGSLoadGameBuffer *, NiAVObject *&, bool, bool);
template <class T> inline bool BGSLoadGameBuffer::LoadFormID(T *&form) {
  unsigned id = 0;
  bool result = FUN_140d06bc0(this, id);
  form = dynamic_cast<T *>(FUN_140152c90(id));
  return result;
}
template <class T>
inline void BGSLoadGameBuffer::LoadData(T *value, unsigned size) {
  FUN_140d06e20(this, value, size, sizeof(T));
}
inline void BGSLoadGameBuffer::LoadData(NiPoint3 *value, unsigned size) {
  FUN_140d06e20(this, value, size, sizeof(float));
}
inline void BGSLoadGameBuffer::LoadData(NiMatrix3 *value, unsigned size) {
  FUN_140d06e60(this, value, size);
}
template <class T>
inline bool BSLoadGameAVObject(BGSLoadGameBuffer *buffer, T *&out,
                               bool ignoreDecal, bool ignoreSkinnedDecal) {
  NiAVObject *object = 0;
  bool loaded = FUN_140ce84e0(buffer, object, ignoreDecal, ignoreSkinnedDecal);
  out = dynamic_cast<T *>(object);
  return loaded;
}
template <class T>
inline bool BSLoadGameAVObject(BGSLoadGameBuffer *buffer, NiPointer<T> &out,
                               bool ignoreDecal, bool ignoreSkinnedDecal) {
  T *object = 0;
  bool loaded =
      BSLoadGameAVObject(buffer, object, ignoreDecal, ignoreSkinnedDecal);
  out = object;
  return loaded;
}
namespace BSResource {
class FileID {
public:
  unsigned uiFile, uiExt;
  FileID(unsigned, unsigned);
};
class ID : public FileID {
public:
  unsigned uiDir;
  ID(unsigned dir, unsigned file, unsigned ext)
      : FileID(file, ext), uiDir(dir) {}
};
} // namespace BSResource
struct EffectVTable {
  void (*operations[40])();
  void (*initialize)(BSTempEffect *);
};
class BSTempEffect {
public:
  virtual void LoadGame(BGSLoadGameBuffer *);
  char effectBase[8];
  float fLifetime;
  TESObjectCELL *pCell;
  float fAge;
  bool bInitialized;
  unsigned uiEffectID;
  unsigned reserved;
};
class BSTempEffectGeometryDecal : public BSTempEffect {
public:
  void *pCSData, *hBaseTexture, *spDecalGeometry;
  NiPointer<BSTriShape> spGeometry;
  unsigned short *pOldIndex;
  NiPointer<NiNode> spParent, spDecalParent;
  __declspec(align(16)) NiMatrix3 kProjection;
  NiPoint3 pOrigin, pVector;
  float fScale;
  int iNumVerts;
  unsigned iBodyParts;
  float fDecalRotation;
  unsigned char SubTex;
  bool bDecalLoaded, bFading;
  virtual void LoadGame(BGSLoadGameBuffer *);
};
// src: PC_PDB_2019 0x140732c30
void BSTempEffectGeometryDecal::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
  FUN_14072e730(this, apLoadGameBuffer);
  apLoadGameBuffer->LoadFormID(pCell);
  bInitialized = false;
  apLoadGameBuffer->LoadData(&pOrigin, sizeof(pOrigin));
  apLoadGameBuffer->LoadData(&pVector, sizeof(pVector));
  apLoadGameBuffer->LoadData(&fScale, sizeof(fScale));
  apLoadGameBuffer->LoadData(&kProjection, sizeof(kProjection));
  apLoadGameBuffer->LoadData(&iBodyParts, sizeof(iBodyParts));
  apLoadGameBuffer->LoadData(&fDecalRotation, sizeof(fDecalRotation));
  if (apLoadGameBuffer->GetVersion() >= 15)
    apLoadGameBuffer->LoadData(&SubTex, sizeof(SubTex));
  bool validTexture;
  apLoadGameBuffer->LoadData(&validTexture, sizeof(validTexture));
  if (validTexture) {
    unsigned dir, file, ext, loadLevel;
    bool isSRGB, isCubeMap;
    apLoadGameBuffer->LoadData(&dir, sizeof(dir));
    apLoadGameBuffer->LoadData(&file, sizeof(file));
    apLoadGameBuffer->LoadData(&ext, sizeof(ext));
    apLoadGameBuffer->LoadData(&loadLevel, sizeof(loadLevel));
    apLoadGameBuffer->LoadData(&isSRGB, sizeof(isSRGB));
    apLoadGameBuffer->LoadData(&isCubeMap, sizeof(isCubeMap));
    BSResource::ID resource(dir, file, ext);
    FUN_141c961e0(&resource, &hBaseTexture, isCubeMap, loadLevel, 0, false,
                  isSRGB, true);
  }
  BSLoadGameAVObject(apLoadGameBuffer, spGeometry, true, true);
  if (spGeometry.ptr)
    spParent = spGeometry.ptr->m_pkParent;
  BSLoadGameAVObject(apLoadGameBuffer, spDecalParent, true, false);
  if (spGeometry.ptr && spDecalParent.ptr)
    (*reinterpret_cast<EffectVTable **>(this))->initialize(this);
  bDecalLoaded = true;
}
}   // namespace f4m_140732c30

// @f4 0x140732f40
namespace f4m_140732f40 {
typedef __m128 Vector;
typedef const Vector &VectorRef;

extern const Vector DAT_142c5b760;
extern const Vector DAT_142cebc90;
extern const Vector DAT_142cfd530;
extern const __m128i DAT_142c5af10;

static inline Vector fromBits(const __m128i &v) { return reinterpret_cast<const Vector &>(v); }
static inline __m128i toBits(VectorRef v) { return reinterpret_cast<const __m128i &>(v); }
static inline Vector bitOr(Vector a, Vector b) { return fromBits(_mm_or_si128(toBits(a), toBits(b))); }
static inline Vector equalBits(VectorRef a, VectorRef b) { return fromBits(_mm_cmpeq_epi32(toBits(a), toBits(b))); }
static inline Vector flagBits(unsigned n) { return fromBits(_mm_set1_epi32(n)); }

static inline Vector selectMask(int a, int b, int c, int d) {
    return fromBits(_mm_cmpgt_epi32(_mm_set_epi32(d, c, b, a), DAT_142c5af10));
}
static inline Vector selectLanes(VectorRef a, VectorRef b, VectorRef mask) {
    Vector first = _mm_andnot_ps(mask, a);
    Vector second = _mm_and_ps(b, mask);
    return _mm_or_ps(first, second);
}
static inline Vector laneX(VectorRef v) { return _mm_shuffle_ps(v, v, 0); }
static inline Vector laneY(VectorRef v) { return _mm_shuffle_ps(v, v, 0x55); }
static inline Vector laneZ(VectorRef v) { return _mm_shuffle_ps(v, v, 0xaa); }
static inline Vector absolute(VectorRef v) { return _mm_max_ps(_mm_sub_ps(_mm_setzero_ps(), v), v); }

static inline Vector packAxis(VectorRef a, VectorRef b, VectorRef c) {
    Vector ab = selectLanes(a, b, selectMask(0, 1, 1, 1));
    return selectLanes(ab, c, selectMask(0, 0, 1, 1));
}
static inline bool hasDepth(__m128 flags, __m128 mask) {
    __m128 value = selectLanes(_mm_setzero_ps(), flags, mask);
    __m128 sign = _mm_and_ps(value, DAT_142cebc90);
    __m128 low = _mm_cvtepi32_ps(_mm_castps_si128(_mm_xor_ps(value, sign)));
    __m128 high = _mm_and_ps(_mm_castsi128_ps(_mm_srai_epi32(_mm_castps_si128(sign), 31)), DAT_142cfd530);
    __m128 number = _mm_mul_ps(_mm_add_ps(high, low), _mm_castsi128_ps(_mm_set1_epi32(0x3f800000)));
    int lanes = _mm_movemask_ps(_mm_cmpgt_ps(number, _mm_setzero_ps())) & 7;
    unsigned condition = lanes == 7 ? 128 : lanes == 0 ? 32 : 0;
    return (condition & 32) == 0;
}

// Test the three vertices against the planar bounds and depth threshold.
bool FUN_140732f40(VectorRef a, VectorRef b, VectorRef c) {
    const Vector bothX = flagBits(3);
    const Vector bothY = flagBits(12);
    Vector one = DAT_142c5b760;
    Vector zero = _mm_setzero_ps();
    Vector x = packAxis(laneX(a), laneX(b), laneX(c));
    Vector y = packAxis(laneY(a), laneY(b), laneY(c));
    Vector z = packAxis(laneZ(a), laneZ(b), laneZ(c));
    Vector left = _mm_cmplt_ps(x, zero);
    Vector bottom = _mm_cmplt_ps(y, zero);
    Vector right = _mm_cmpgt_ps(x, one);
    Vector top = _mm_cmpgt_ps(y, one);
    Vector outsideDepth = _mm_cmpgt_ps(absolute(z), _mm_set1_ps(0.05f));
    Vector rightFlag = selectLanes(zero, flagBits(2), right);
    Vector leftFlag = selectLanes(zero, flagBits(1), left);
    Vector xFlags = bitOr(leftFlag, rightFlag);
    Vector topFlag = selectLanes(zero, flagBits(8), top);
    Vector bottomFlag = selectLanes(zero, flagBits(4), bottom);
    Vector yFlags = bitOr(bottomFlag, topFlag);
    Vector depth = selectLanes(zero, flagBits(16), outsideDepth);
    Vector flags = bitOr(xFlags, yFlags);
    bool inside = hasDepth(equalBits(flags, zero), depth);
    Vector combined = bitOr(bitOr(laneY(flags), laneZ(flags)), laneX(flags));
    Vector yMask = _mm_and_ps(combined, bothY);
    Vector xMask = _mm_and_ps(combined, bothX);
    bool crossesX = hasDepth(fromBits(_mm_cmpeq_epi32(toBits(xMask), toBits(bothX))), depth);
    bool crossesY = hasDepth(fromBits(_mm_cmpeq_epi32(toBits(yMask), toBits(bothY))), depth);
    return inside | (crossesX | crossesY);
}
}   // namespace f4m_140732f40
