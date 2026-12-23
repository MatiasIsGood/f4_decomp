// src/f4staging/f4blk_141280000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x14128bf60
namespace f4m_14128bf60 {
extern const __m128 DAT_142c49380,DAT_142c49390;

inline __m128 ComposeMatrixColumn(const __m128& a,const __m128& b,const __m128& c,const __m128& column)
{
    return _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(column,column,0),a),
        _mm_mul_ps(_mm_shuffle_ps(column,column,0x55),b)),
        _mm_mul_ps(_mm_shuffle_ps(column,column,0xaa),c));
}
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float a,float b,float c) : x(a),y(b),z(c) {}
    NiPoint3(const NiPoint3& p) : x(p.x),y(p.y),z(p.z) {}
    NiPoint3& operator=(const NiPoint3& p) { x=p.x;y=p.y;z=p.z;return *this; }
    NiPoint3 operator-(const NiPoint3& p) const { return NiPoint3(x-p.x,y-p.y,z-p.z); }
    NiPoint3 operator+(const NiPoint3& p) const { return NiPoint3(x+p.x,y+p.y,z+p.z); }
    NiPoint3 operator-() const { return NiPoint3(-x,-y,-z); }
    NiPoint3& operator+=(const NiPoint3& p) { x+=p.x;y+=p.y;z+=p.z;return *this; }
    float x,y,z;
};
extern const NiPoint3 DAT_145c08da0;
class NiPoint2 { public: NiPoint2(const NiPoint2& p) : x(p.x),y(p.y) {} float x,y; };
// Sixteen-byte ABI alignment is required by the native transform helpers' aligned accesses.
class __declspec(align(16)) NiPoint4
{
public:
    struct NiPoint4Struct { float x,y,z,w; };
    union { NiPoint4Struct v;float m_pt[4]; };
    const __m128& GetSIMD() const { return *reinterpret_cast<const __m128*>(m_pt); }
    void SetSIMD(const __m128& value) { _mm_store_ps(m_pt,value); }
    NiPoint4() {}
    NiPoint4& operator=(const NiPoint4& p)
    { Set(p.v.x,p.v.y,p.v.z,p.v.w);return *this; }
    void Set(float x,float y,float z,float w) { v.x=x;v.y=y;v.z=z;v.w=w; }
};
class NiMatrix3
{
public:
    void FromEulerAnglesZYX(float,float,float);
    __m128 TransformSIMDVector(const __m128& value) const
    {
        return _mm_add_ps(_mm_add_ps(
            _mm_mul_ps(_mm_shuffle_ps(value,value,0x00),m_pEntry[0].GetSIMD()),
            _mm_mul_ps(_mm_shuffle_ps(value,value,0x55),m_pEntry[1].GetSIMD())),
            _mm_mul_ps(_mm_shuffle_ps(value,value,0xaa),m_pEntry[2].GetSIMD()));
    }
    NiPoint4 m_pEntry[3];
};
class NiTransform
{
public:
    NiTransform() : m_fScale(1.0f) {}
    void MakeIdentity();
    const __m128& GetTranslateScale() const
    { return reinterpret_cast<const NiPoint4*>(&m_Translate)->GetSIMD(); }
    void SetTranslateScale(const __m128& value)
    { reinterpret_cast<NiPoint4*>(&m_Translate)->SetSIMD(value); }
    // Reconstructed genuine transform composition; no forced inlining or register controls.
    NiTransform operator*(const NiTransform& rhs) const
    {
        const __m128 a=m_Rotate.m_pEntry[0].GetSIMD();
        const __m128 b=m_Rotate.m_pEntry[1].GetSIMD();
        const __m128 c=m_Rotate.m_pEntry[2].GetSIMD();
        const __m128 packed=GetTranslateScale();
        const __m128 otherPacked=rhs.GetTranslateScale();
        const __m128 first=ComposeMatrixColumn(a,b,c,rhs.m_Rotate.m_pEntry[0].GetSIMD());
        const __m128 second=ComposeMatrixColumn(a,b,c,rhs.m_Rotate.m_pEntry[1].GetSIMD());
        const __m128 third=ComposeMatrixColumn(a,b,c,rhs.m_Rotate.m_pEntry[2].GetSIMD());
        __m128 transformed=ComposeMatrixColumn(a,b,c,otherPacked);
        transformed=_mm_or_ps(_mm_and_ps(transformed,DAT_142c49380),_mm_and_ps(otherPacked,DAT_142c49390));
        NiTransform result;
        result.m_Rotate.m_pEntry[0].SetSIMD(first);
        result.m_Rotate.m_pEntry[1].SetSIMD(second);
        result.m_Rotate.m_pEntry[2].SetSIMD(third);
        result.SetTranslateScale(_mm_add_ps(_mm_mul_ps(transformed,_mm_shuffle_ps(packed,packed,0xff)),
            _mm_and_ps(packed,DAT_142c49380)));
        return result;
    }
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};
class NiQuaternion { public: float m_fW,m_fX,m_fY,m_fZ; };
// Point and radius storage does not itself require SIMD alignment.
class NiBound
{
public:
    NiBound() : m_kCenter(DAT_145c08da0),m_iRadiusAsInt(0) {}
    NiPoint3 m_kCenter;
    union { float m_fRadius;int m_iRadiusAsInt; };
};
class NiCamera;class NiNode;class NiTimeController;class NiExtraDataContainer;class NiCollisionObject;
class NiUpdateData
{
public:
    NiUpdateData(float time=0.0f) : fTime(time),pCamera(0),Flags(0),RenderObjects(0),FadeNodeDepth(0) {}
    float fTime;
    NiCamera* pCamera;
    unsigned int Flags,RenderObjects,FadeNodeDepth;
};
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount() { unsigned int newRefCount=_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));if(newRefCount==0) DeleteThis(); }
    unsigned int m_uiRefCount;
};
template<class T> class NiPointer
{
public:
    NiPointer(const NiPointer& p) : m_pObject(p.m_pObject) { if(m_pObject) m_pObject->IncRefCount(); }
    ~NiPointer() { if(m_pObject) m_pObject->DecRefCount(); }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
    T* m_pObject;
};
namespace BSStringPool { class Entry; }
class NiObject : public NiRefObject {};
class NiObjectNET : public NiObject
{
public:
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* pExtra;
};
template<class T,class Owner> class NiTFlags
{
public:
    bool GetBit(unsigned int bit) const { return (Flags & (T(1)<<bit))!=0; }
    T Flags;
};
class NiAVObject : public NiObjectNET
{
public:
    void Update(NiUpdateData&);
    NiNode* m_pkParent;
    NiTransform m_kLocal,m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    NiTFlags<unsigned __int64,NiAVObject> m_uFlags;
    unsigned __int64 uiUserData;
    float fFadeAmount;
    unsigned char eMultType,cMeshLODFadingLevel,ucCurrentMeshLODLevel,ucPreviousMeshLODLevel;
};
class BaseFormComponent { public: virtual ~BaseFormComponent(); };
class TESFileArray;
class TESFileContainer { public: const TESFileArray* pArray; };
class TESForm : public BaseFormComponent
{
public:
    TESFileContainer SourceFiles;
    unsigned int iFormFlags,iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};
class TESBoundObject;
class BGSCreatedObjectManager { public: class BSTCreatedObjectSmartPointerPolicy; };
template<class T,class Policy> class BSTSmartPointer { public: T* pPtr;T* operator->() const { return pPtr; } };
struct BaseLoadedInventoryModel
{
    BSTSmartPointer<TESForm,BGSCreatedObjectManager::BSTCreatedObjectSmartPointerPolicy> spItemBase;
    TESBoundObject* pModelObj;
    NiPointer<NiAVObject> spModel;
    NiPoint2 PanMinima,PanMaxima;
    float fInitialDistance,fBoundRadius,HorizontalBound,VerticalBound,VerticalBoundOffset;
};
struct LoadedInventoryModel : public BaseLoadedInventoryModel
{
    // Unaccessed interpolator and lighting/camera suffix retains its measured extent.
    unsigned char unusedInterpolationAndLighting[96];
};
template<class T,class Allocator> class BSTArray : public Allocator,public BSTArrayBase
{
public:
    T& back() { return static_cast<T*>(this->data)[this->size-1]; }
};
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();
    bool InputEventHandlingEnabled;
};
namespace nsInventory3DManager { void CalcWorldBound(NiAVObject*,NiBound&); }
class Inventory3DManager : public BSInputEventUser
{
public:
    void RotateModel(const NiPoint2& arXY);
    bool bUseBoundForScale:1;
    bool bStartedZoomThisFrame:1;
    bool bUseStoredModelPosition:1;
    bool bRotating:1;
    bool bModelPositionInScreenCoords:1;
    bool bCenterOnBoundCenter:1;
    NiPoint3 ModelPosition;
    float ModelScale;
    // Measured unused member gap, not an alignment directive.
    unsigned char unusedBeforeLoadedModels[12];
    BSTArray<LoadedInventoryModel,BSTArrayHeapAllocator> LoadedModelsA;
    NiPoint3 InitialPosition,StoredPostion;
    NiMatrix3 InitialRotation;
    NiQuaternion StoredRotation;
    NiPoint2 PreviousInput;
    unsigned char unusedAfterPreviousInput[152];
};
inline void ClampModelRotation(float& value)
{
    if(value>0.08f) value=0.08f;
    else if(!(value>=-0.08f)) value=-0.08f;
}
// src: PC_PDB_2019 0x14128bf60
void Inventory3DManager::RotateModel(const NiPoint2& arXY)
{
    if(!LoadedModelsA.size) return;
    if(LoadedModelsA.back().spModel->m_uFlags.GetBit(0) || LoadedModelsA.back().spItemBase->cFormType==0x22) return;
    NiPointer<NiAVObject> model=LoadedModelsA.back().spModel;
    NiBound bound;
    nsInventory3DManager::CalcWorldBound(model,bound);
    const NiPoint3 pivot=bound.m_kCenter-model->m_kLocal.m_Translate;
    NiTransform translationMatrix,reverseTranslate;
    translationMatrix.MakeIdentity();
    reverseTranslate.MakeIdentity();
    translationMatrix.m_Translate=-pivot;
    reverseTranslate.m_Translate=pivot;
    NiTransform rotationTrans;
    rotationTrans.MakeIdentity();
    rotationTrans.m_Translate=DAT_145c08da0;
    rotationTrans.m_fScale=1.0f;
    NiPoint2 rotation=arXY;
    ClampModelRotation(rotation.x);
    ClampModelRotation(rotation.y);
    rotationTrans.m_Rotate.FromEulerAnglesZYX(rotation.x,0.0f,-rotation.y);
    NiTransform localTrans;
    localTrans.m_Translate=DAT_145c08da0;
    localTrans.m_fScale=1.0f;
    localTrans.m_Rotate=model->m_kLocal.m_Rotate;
    localTrans=reverseTranslate*rotationTrans*translationMatrix*localTrans;
    model->m_kLocal.m_Rotate=localTrans.m_Rotate;
    NiUpdateData updateData;
    model->Update(updateData);
    nsInventory3DManager::CalcWorldBound(model,bound);
    model->m_kLocal.m_Translate=model->m_kLocal.m_Translate+localTrans.m_Translate;
    model->Update(updateData);
}
static_assert(sizeof(NiPoint3)==12 && sizeof(NiPoint2)==8,"points");
static_assert(sizeof(NiPoint4)==16 && __alignof(NiPoint4)==16,"native row ABI");
static_assert(sizeof(NiMatrix3)==48,"matrix");
static_assert(sizeof(NiTransform)==64 && offsetof(NiTransform,m_Translate)==48,"transform");
static_assert(sizeof(NiBound)==16,"bound");
static_assert(sizeof(NiUpdateData)==32,"update data");
static_assert(sizeof(NiObjectNET)==40 && sizeof(NiAVObject)==288,"scene prefixes");
static_assert(offsetof(NiAVObject,m_kLocal)==48 && offsetof(NiAVObject,m_uFlags)==264,"scene fields");
static_assert(offsetof(TESForm,cFormType)==26,"form type");
static_assert(sizeof(BaseLoadedInventoryModel)==64 && sizeof(LoadedInventoryModel)==160,"model entries");
typedef BSTArray<LoadedInventoryModel,BSTArrayHeapAllocator> ModelArray;
static_assert(sizeof(ModelArray)==24 && offsetof(ModelArray,size)==16,"model array");
static_assert(sizeof(Inventory3DManager)==320 && offsetof(Inventory3DManager,LoadedModelsA)==48,"manager prefix");
}   // namespace f4m_14128bf60
