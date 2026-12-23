// src/f4staging/f4blk_140d90000_e_o2_mnipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include "NiPoint3.h"

// @f4 0x140d9ed50
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140d9ed50 {
#define NIPOINT3_SPECIAL_MEMBERS







class BGSBodyPart;

class NiNode;

class NiTimeController;

class NiExtraDataContainer;



// src: PC_PDB_2019 NiPoint4::NiPoint4Struct

struct NiPoint4Struct {

    float x;

    float y;

    float z;

    float w;

};



// src: PC_PDB_2019 NiPoint4 (16 bytes; 16-byte alignment: src: reasoned, the game moves it with movaps)

class __declspec(align(16)) NiPoint4 {

public:

    // src: PC_PDB_2019 NiPoint4::operator= (kept copy 0x140042b20); body from its disassembly

    NiPoint4& operator=(const NiPoint4& kPt) {

        Set(kPt.v.x, kPt.v.y, kPt.v.z, kPt.v.w);

        return *this;

    }



    // src: reasoned (sets the four components; the kept copy of operator= reads all four before it writes)

    void Set(float fX, float fY, float fZ, float fW) {

        v.x = fX;

        v.y = fY;

        v.z = fZ;

        v.w = fW;

    }



    union {

        NiPoint4Struct v;   // 0x0

        float m_pt[4];   // 0x0

    };

};



// src: PC_PDB_2019 NiMatrix3

class NiMatrix3 {

public:

    NiPoint4 m_pEntry[3];   // 0x0

};



// src: PC_PDB_2019 NiTransform

class NiTransform {

public:

    NiTransform operator*(const NiTransform& kXform) const;   // src: PC_PDB_2019 (map 0x1401a0d00)



    NiMatrix3 m_Rotate;   // 0x0

    NiPoint3 m_Translate;   // 0x30

    float m_fScale;   // 0x3c

};



// src: PC_PDB_2019 NiPointer<NiTimeController>

template <class T>

class NiPointer {

public:

    T* m_pObject;   // 0x0

};



// src: PC_PDB_2019 NiObject (NiRefObject base, no fields)

class NiObject : public NiRefObject {

};



// src: PC_PDB_2019 NiObjectNET

class NiObjectNET : public NiObject {

public:

    BSFixedString m_kName;   // 0x10

    NiPointer<NiTimeController> m_spControllers;   // 0x18

    NiExtraDataContainer* pExtra;   // 0x20

};



// src: PC_PDB_2019 NiAVObject (fields up to the last one used)

class NiAVObject : public NiObjectNET {

public:

    NiNode* m_pkParent;   // 0x28

    NiTransform m_kLocal;   // 0x30

    NiTransform m_kWorld;   // 0x70

};



// src: PC_PDB_2019 Actor (method only; Actor.h is flag-only)

class Actor {

public:

    void SetupDismembermentGoreTransform(const BGSBodyPart& arBodyPart, const NiAVObject& arGoreObject, float afCutXOffset, NiTransform& arTransform);

};



extern const NiMatrix3 DAT_143848810;   // identity rotation the game copies (no name in the map)



// src: PC_PDB_2019 0x140d9ed50

void Actor::SetupDismembermentGoreTransform(const BGSBodyPart& arBodyPart, const NiAVObject& arGoreObject, float afCutXOffset, NiTransform& arTransform) {

    NiTransform offset;
    offset.m_Translate.x = afCutXOffset;
    offset.m_Translate.y = 0.0f;
    offset.m_Translate.z = 0.0f;
    offset.m_Rotate = DAT_143848810;   // NiMatrix3::IDENTITY
    offset.m_fScale = 1.0f;

    arTransform = arGoreObject.m_kWorld * offset;

}
}   // namespace f4m_140d9ed50
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
