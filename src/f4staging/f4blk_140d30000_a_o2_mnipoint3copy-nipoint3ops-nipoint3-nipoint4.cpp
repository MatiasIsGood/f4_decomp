// src/f4staging/f4blk_140d30000_a_o2_mnipoint3copy-nipoint3ops-nipoint3-nipoint4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#include "f4_common.h"
#include <new>
#include <stdlib.h>
#include <emmintrin.h>
#include "NiPoint3.h"
#include "NiPoint4.h"
#include "NiMatrix3.h"
#include "NiTransform.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "BSFixedString.h"
#include "Setting.h"
#include "TESForm.h"
#include "TESObjectREFR.h"

// @f4 0x140d3ab00
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT4_SPECIAL_MEMBERS")
namespace f4m_140d3ab00 {
#define NIPOINT4_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

extern "C" {
__declspec(dllimport) short __stdcall GetAsyncKeyState(int vKey);
__declspec(dllimport) int __stdcall CreateDirectoryA(const char *lpPathName, void *lpSecurityAttributes);
__declspec(dllimport) int __stdcall SetWindowTextA(void *hWnd, const char *lpString);
}
int FormatTextBuffer(char *apBuffer, unsigned __int64 auiBufferSize, const char *apFormat, ...);

class NiCamera;
class NiNode;
class NiTimeController;

class NiObject : public NiRefObject {};

class NiObjectNET : public NiObject {
public:
    BSFixedString m_kName;                         // 0x10
    NiPointer<NiTimeController> m_spControllers;   // 0x18
    void *m_pkExtraDataContainer;                  // 0x20
};

class NiUpdateData {
public:
    NiUpdateData(float afTime, unsigned int auiFlags)
        : fTime(afTime), pCamera(0), uiFlags(auiFlags), uiRenderObjects(0), uiFadeNodeDepth(0) {}
    float fTime;                    // 0x0
    NiCamera *pCamera;              // 0x8
    unsigned int uiFlags;           // 0x10
    unsigned int uiRenderObjects;   // 0x14
    unsigned int uiFadeNodeDepth;   // 0x18
};

class NiAVObject : public NiObjectNET {
public:
    void Update(NiUpdateData &arData);   // 0x141ba3be0
    NiNode *m_pkParent;      // 0x28
    NiTransform m_kLocal;    // 0x30
    NiTransform m_kWorld;    // 0x70
};

template <class T> class NiTObjectArray {
public:
    virtual ~NiTObjectArray();
    unsigned int GetSize() const { return m_usSize; }
    T &GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }
    T *m_pBase;                  // 0x8
    unsigned short m_usMaxSize;  // 0x10
    unsigned short m_usSize;     // 0x12
    unsigned short m_usESize;    // 0x14
    unsigned short m_usGrowBy;   // 0x16
};

class NiNode : public NiAVObject {
public:
    NiAVObject *GetAt(unsigned int i) const {
        if (m_kChildren.GetSize() <= i)
            return 0;
        return m_kChildren.GetAt(i);
    }
    unsigned char m_kAVObjectState[0x120 - 0xb0];      // 0xb0: m_kWorldBound .. fadeFields, not used here
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;   // 0x120
};

class BSSceneGraph : public NiNode {};

class NiTimeController : public NiObject {
public:
    unsigned short m_uFlags;   // 0x10
    float m_fFrequency;        // 0x14
    float m_fPhase;            // 0x18
    float m_fLoKeyTime;        // 0x1c
    float m_fHiKeyTime;        // 0x20
};

class PlayerCamera {
public:
    unsigned char cameraState[0x168];
    float worldFOV;   // 0x168
};

class Main {
public:
    void RunCameraPath();
    unsigned char mainState[0x30];
    void *hWnd;   // 0x30
};

namespace BSResource {
enum ErrorCode {};
}
namespace BSModelDB {
struct DBTraits {
    struct ArgsType {
        unsigned eLODFadeMult, uiLoadLevel;
        bool bPrepareAfterLoad : 1, bFaceGenModel : 1, bUseErrorMarker : 1, bPerformProcess : 1,
            bCreateFadeNode : 1, bLoadTextures : 1;
        ArgsType()
            : eLODFadeMult(0), uiLoadLevel(0), bPrepareAfterLoad(true), bFaceGenModel(false),
              bUseErrorMarker(true), bPerformProcess(true), bCreateFadeNode(false), bLoadTextures(true) {}
    };
};
BSResource::ErrorCode Demand(const char *apName, NiPointer<NiNode> &aspNode, const DBTraits::ArgsType &arArgs);
}
namespace SettingHandlerMap {
void SettingUpdated(const Setting &arSetting);
}
class BSShaderUtil {
public:
    static void SetCameraFOV(BSSceneGraph *apSceneGraph, float afFOV, bool abFirstPerson, NiCamera *apCamera, bool abForce);
};
class ImageSpaceManager {
public:
    static void Copy(int aiSource, int aiTarget);
};
namespace ScreenShot {
void TakeScreenShot(const char *apFileName, unsigned int auiFormat, unsigned int auiTarget);
}
NiTimeController *FindFirstNiTimeControllerRecurse(NiAVObject *apObject);
NiCamera *FindFirstNiCameraRecurse(NiAVObject *apObject);
TESForm *FUN_140152eb0(const char *apEditorID);   // TESForm::GetFormByEditorID (unbound in the map)
TESForm *FUN_140152c90(unsigned int auiFormID);   // TESForm::GetFormByNumericID (TESForm.h does not declare it)
// TESObjectREFR::GetOrientation(NiMatrix3&) const; TESObjectREFR.h does not declare it, so it is called as a free function
// taking the object.
NiMatrix3 &FUN_140408790(const TESObjectREFR *apRef, NiMatrix3 &arMatrix);

extern SettingT<INISettingCollection> bCameraPathStart;
extern SettingT<INISettingCollection> bCameraPathRecord;
extern SettingT<INISettingCollection> sCameraOffsetID;
extern SettingT<INISettingCollection> sCameraPathNif;
extern SettingT<INISettingCollection> iCameraPathFPS;
extern SettingT<INISettingCollection> sCameraPathDir;
extern SettingT<INISettingCollection> iCameraPathTake;

extern NiPointer<NiNode> DAT_145aa4398;   // the camera path scene
// PC_PDB_2019: Main::spWorldRoot is NiPointer<SceneGraph>.
extern NiPointer<BSSceneGraph> DAT_145aa4358;
extern PlayerCamera *DAT_1458ceb28;
extern Main *DAT_145aa4278;
extern bool DAT_145aa4266;                // recording
extern int DAT_145aa4270;                 // frame number
extern float DAT_145aa4510;               // path time
extern float DAT_145aa4514;               // recording start time
extern float DAT_145b5b6c8;
extern float DAT_145b5b6d0;
extern unsigned __int64 DAT_145b5b6d8;
extern NiTimeController *DAT_145aa4508;

// The function-local static NiPointer<TESObjectREFR> and its guard, written out on the game's addresses: the map has no
// names for a local static's object, guard and exit-time destructor.
extern NiPointer<TESObjectREFR> DAT_145aa4518;
extern unsigned int DAT_145aa4520;
void __cdecl FUN_142bdbfb0();

// NiMatrix3::operator*(const NiMatrix3&) as the game inlines it here (BS_USE_DIRECTX_MATH; kept copy 0x14013e380);
// NiMatrix3.h declares it out of line. MatrixRows3 and MulRows3 are our names.
// Q14: returning the three SIMD rows in a struct keeps row 0 live in xmm6 across row 1/2 (matching XMMATRIX return
// lifetime and shifting kTranslate/m_Rotate to xmm7..xmm12 with frame 0x3d0); storing directly gives 145 rows.
struct MatrixRows3 {
    __m128 r[3];
};
static __forceinline MatrixRows3 MulRows3(const NiMatrix3 &kLeft, const NiMatrix3 &kRight) {
    const __m128 kRow0 = _mm_load_ps(kRight.m_pEntry[0].m_pt);
    const __m128 kRow1 = _mm_load_ps(kRight.m_pEntry[1].m_pt);
    const __m128 kRow2 = _mm_load_ps(kRight.m_pEntry[2].m_pt);
    MatrixRows3 out;
    // Q14: loading kLeft1 before kLeft0/kLeft2 keeps kLeft2 in xmm5 and row 0 in xmm6 (other order swaps xmm5/xmm6).
    const __m128 kLeft1 = _mm_load_ps(kLeft.m_pEntry[1].m_pt);
    const __m128 kLeft0 = _mm_load_ps(kLeft.m_pEntry[0].m_pt);
    const __m128 kLeft2 = _mm_load_ps(kLeft.m_pEntry[2].m_pt);
    out.r[0] = _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(kRow0, kRow0, 0x55), kLeft1),
                                     _mm_mul_ps(_mm_shuffle_ps(kRow0, kRow0, 0x00), kLeft0)),
                          _mm_mul_ps(_mm_shuffle_ps(kRow0, kRow0, 0xaa), kLeft2));
    out.r[1] = _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(kRow1, kRow1, 0x55), kLeft1),
                                     _mm_mul_ps(_mm_shuffle_ps(kRow1, kRow1, 0x00), kLeft0)),
                          _mm_mul_ps(_mm_shuffle_ps(kRow1, kRow1, 0xaa), kLeft2));
    out.r[2] = _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(kRow2, kRow2, 0x55), kLeft1),
                                     _mm_mul_ps(_mm_shuffle_ps(kRow2, kRow2, 0x00), kLeft0)),
                          _mm_mul_ps(_mm_shuffle_ps(kRow2, kRow2, 0xaa), kLeft2));
    return out;
}
static __forceinline NiMatrix3 MultiplyRotation(const NiMatrix3 &kLeft, const NiMatrix3 &kRight) {
    MatrixRows3 m = MulRows3(kLeft, kRight);
    NiMatrix3 kResult;
    _mm_store_ps(kResult.m_pEntry[0].m_pt, m.r[0]);
    _mm_store_ps(kResult.m_pEntry[1].m_pt, m.r[1]);
    _mm_store_ps(kResult.m_pEntry[2].m_pt, m.r[2]);
    return kResult;
}

// The camera offset reference: sCameraOffsetID as an editor ID, else as a hexadecimal form ID.
static __forceinline void FindCameraOffset(NiPointer<TESObjectREFR> &spOffsetRef) {
    TESForm *pForm = FUN_140152eb0(sCameraOffsetID.uValue.str);
    if (pForm)
        spOffsetRef = pForm->IsReference();
    if (!spOffsetRef) {
        pForm = FUN_140152c90(strtoul(sCameraOffsetID.uValue.str, 0, 16));
        if (pForm)
            spOffsetRef = pForm->IsReference();
    }
}

// Kit gap stand-in (Q5 flag): the game's NiTransform has an inline default constructor (m_fScale = 1.0f) and a copy
// assignment that moves each 16-byte row and the translation with its scale as packed vectors; NiTransform.h has neither.
class CameraTransform : public NiTransform {
public:
    CameraTransform() { m_fScale = 1.0f; }
    CameraTransform &operator=(const NiTransform &src) {
        _mm_store_ps(m_Rotate.m_pEntry[0].m_pt, _mm_load_ps(src.m_Rotate.m_pEntry[0].m_pt));
        _mm_store_ps(m_Rotate.m_pEntry[1].m_pt, _mm_load_ps(src.m_Rotate.m_pEntry[1].m_pt));
        _mm_store_ps(m_Rotate.m_pEntry[2].m_pt, _mm_load_ps(src.m_Rotate.m_pEntry[2].m_pt));
        _mm_store_ps(&m_Translate.x, _mm_load_ps(&src.m_Translate.x));
        return *this;
    }
};

static __forceinline void StopCameraPath(NiPointer<TESObjectREFR> &spOffsetRef) {
    DAT_145aa4398 = 0;
    spOffsetRef = 0;
    BSShaderUtil::SetCameraFOV(DAT_145aa4358, DAT_1458ceb28->worldFOV, true, 0, false);
    if (DAT_145aa4266)
        DAT_145b5b6c8 = 0.0f;
    DAT_145aa4266 = false;
}

// src: PC_PDB_2019 0x140d3ab00
void Main::RunCameraPath() {
    if (!(DAT_145aa4520 & 1)) {
        DAT_145aa4520 |= 1;
        ::new (&DAT_145aa4518) NiPointer<TESObjectREFR>();
        atexit(FUN_142bdbfb0);
    }
    NiPointer<TESObjectREFR> &spOffsetRef = DAT_145aa4518;
    bool bLeftAlt = (GetAsyncKeyState(0xa4) >> 15) & 1;
    bool bRightAlt = (GetAsyncKeyState(0xa5) >> 15) & 1;
    if (bCameraPathStart.uValue.b) {
        bCameraPathStart.uValue.b = false;
        SettingHandlerMap::SettingUpdated(bCameraPathStart);
        if (bCameraPathRecord.uValue.b) {
            bLeftAlt = true;
            bCameraPathRecord.uValue.b = false;
            SettingHandlerMap::SettingUpdated(bCameraPathRecord);
        }
        if (DAT_145aa4398) {
            StopCameraPath(spOffsetRef);
        } else {
            DAT_145aa4266 = bLeftAlt || bRightAlt;
            BSModelDB::DBTraits::ArgsType kArgs;
            BSModelDB::Demand(sCameraPathNif.uValue.str, DAT_145aa4398, kArgs);
            if (DAT_145aa4398) {
                DAT_145aa4508 = FindFirstNiTimeControllerRecurse(DAT_145aa4398);
                if (!DAT_145aa4508) {
                    DAT_145aa4398 = 0;
                    DAT_145aa4266 = false;
                } else {
                    DAT_145aa4510 = 0.0f;
                    DAT_145aa4270 = 0;
                    DAT_145aa4514 = float(DAT_145b5b6d8);
                    if (*sCameraOffsetID.uValue.str)
                        FindCameraOffset(spOffsetRef);
                    if (DAT_145aa4266) {
                        char message[260];
                        ++iCameraPathTake.uValue.i;
                        SettingHandlerMap::SettingUpdated(iCameraPathTake);
                        FormatTextBuffer(message, sizeof(message), "%s%03d", sCameraPathDir.uValue.str,
                                         iCameraPathTake.uValue.i);
                        CreateDirectoryA(message, 0);
                        unsigned int uiFPS = iCameraPathFPS.uValue.u;
                        DAT_145b5b6c8 = uiFPS ? 1000.0f / float(uiFPS) : 0.0f;
                    }
                }
            }
        }
    }
    if (DAT_145aa4398 || DAT_145aa4266) {
        if (DAT_145aa4266 && DAT_145aa4510 > 0.0f) {
            char message[260];
            FormatTextBuffer(message, sizeof(message), "%s%03d\\%06d.png", sCameraPathDir.uValue.str,
                             iCameraPathTake.uValue.i, DAT_145aa4270);
            ImageSpaceManager::Copy(0, 63);
            ScreenShot::TakeScreenShot(message, 3, 63);
            if (DAT_145aa4270 && DAT_145aa4508 && DAT_145aa4398) {
                int iTotal = int(DAT_145aa4508->m_fHiKeyTime * iCameraPathFPS.uValue.i);
                int iSeconds = int((float(DAT_145b5b6d8) - DAT_145aa4514) * 0.001f / float(DAT_145aa4270) *
                                   float(iTotal - DAT_145aa4270));
                FormatTextBuffer(message, sizeof(message), "%s%03d (%d/%d) Time Remaining: %d:%02d",
                                 sCameraPathDir.uValue.str, iCameraPathTake.uValue.i, DAT_145aa4270, iTotal,
                                 iSeconds / 60, iSeconds % 60);
                SetWindowTextA(DAT_145aa4278->hWnd, message);
            }
            ++DAT_145aa4270;
        }
        if (DAT_145aa4266)
            DAT_145aa4510 += 1.0f / float(iCameraPathFPS.uValue.i);
        else
            DAT_145aa4510 += DAT_145b5b6d0;
        if (DAT_145aa4398) {
            NiUpdateData UpdateData1(DAT_145aa4510, 1);
            DAT_145aa4398->Update(UpdateData1);
            NiCamera *pCamera = FindFirstNiCameraRecurse(DAT_145aa4398);
            if (pCamera) {
                CameraTransform kcamTransform;
                kcamTransform = reinterpret_cast<NiAVObject *>(pCamera)->m_kWorld;
                // Q14: explicit 3-float construction (kTranslate is our name) creates the float field views of
                // kcamTransform.m_Translate before rot's inside operator*, matching the game's mulss operand order;
                // plain copy-initialization gives 85 rows.
                NiPoint3 kTranslate(kcamTransform.m_Translate.x, kcamTransform.m_Translate.y,
                                    kcamTransform.m_Translate.z);
                if (spOffsetRef) {
                    NiMatrix3 rot;
                    FUN_140408790(spOffsetRef, rot);
                    kTranslate = rot * kTranslate + spOffsetRef->data.Location;
                    DAT_145aa4358->GetAt(0)->m_kLocal.m_Rotate = MultiplyRotation(rot, kcamTransform.m_Rotate);
                } else {
                    DAT_145aa4358->GetAt(0)->m_kLocal.m_Rotate = kcamTransform.m_Rotate;
                }
                DAT_145aa4358->GetAt(0)->m_kLocal.m_Translate = kTranslate;
                NiUpdateData UpdateData2(0.0f, 0);
                DAT_145aa4358->GetAt(0)->Update(UpdateData2);
            }
            if (DAT_145aa4510 > DAT_145aa4508->m_fHiKeyTime)
                StopCameraPath(spOffsetRef);
        }
    }
}
}   // namespace f4m_140d3ab00
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT4_SPECIAL_MEMBERS")
