// src/f4staging/f4blk_140320000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140324310
namespace f4m_140324310 {
class BaseFormComponent { public: virtual ~BaseFormComponent(); };
class TESForm : public BaseFormComponent {
public:
    void* SourceFiles;
    unsigned int iFormFlags,iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
    TESForm();
};
class TESObject : public TESForm {};
class NiNPShortPoint3 {
public:short x,y,z;
    NiNPShortPoint3& operator=(const NiNPShortPoint3& other) { x=other.x;y=other.y;z=other.z;return *this; }
};
extern NiNPShortPoint3 DAT_1458e3850;
extern unsigned int DAT_1458e3858;
inline const NiNPShortPoint3& ZeroBoundPoint() {
    if(!(DAT_1458e3858&1)) {
        DAT_1458e3858|=1;
        DAT_1458e3850.x=0;DAT_1458e3850.y=0;DAT_1458e3850.z=0;
    }
    return DAT_1458e3850;
}
extern "C" void FUN_141b10fd0(BSTArrayHeapAllocator*);
extern "C" void FUN_141b10d00(BSTArrayBase*);
class ArrayAllocatorConstructor : public BSTArrayHeapAllocator {
public:ArrayAllocatorConstructor() { FUN_141b10fd0(this); }
};
class ArrayBaseConstructor : public BSTArrayBase {
public:ArrayBaseConstructor() { FUN_141b10d00(this); }
};
template<class T> class BSTArray : public ArrayAllocatorConstructor,public ArrayBaseConstructor {};
namespace BGSMod { namespace Template {
class Item;
class Items : public BaseFormComponent {
public:
    BSTArray<Item*> ItemA;
    Items() {}
    virtual ~Items();
};
}}
class BGSTransform;
class BGSPreviewTransform : public BaseFormComponent {
public:BGSTransform* pTransform; BGSPreviewTransform();
};
class BGSSoundTagComponent : public BaseFormComponent {
public:BGSSoundTagComponent();
};
class TESBoundObject : public TESObject {
public:
    struct BOUND_DATA { NiNPShortPoint3 BoundMin,BoundMax; } BoundData;
    BGSMod::Template::Items ObjectTemplate;
    BGSPreviewTransform PreviewTransform;
    BGSSoundTagComponent SoundTagComponent;
    TESBoundObject();
    virtual ~TESBoundObject();
};

// src: PC_PDB_2019 0x140324310
TESBoundObject::TESBoundObject() {
    BoundData.BoundMin=ZeroBoundPoint();
    BoundData.BoundMax=ZeroBoundPoint();
}


}   // namespace f4m_140324310
