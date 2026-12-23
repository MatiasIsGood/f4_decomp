// src/f4staging/f4blk_140680000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x14068e130
namespace f4m_14068e130 {
extern "C" {
void FUN_14068e000(void* apTriShape);
void FUN_140692570(void* apRoot, void* apVisitor);
}

struct DumpVtable
{
    char pad0[0x408];
    void* (__fastcall* GetFaceNodeSkinned)(void* thisPtr);
};

struct DumpRef
{
    DumpVtable* vtable;
};

struct FaceVisitor
{
    void** apFace;
    void** apHairline;
    void** apHair;
    void** apEyes;
};

void FUN_14068e130(void* apRefObject) // BSFaceGenUtils::HighlightHair  // src: PDB 1.10.155
{
    void* pFace = nullptr;
    void* pHair = nullptr;
    void* pHairline = nullptr;
    void* pEyes = nullptr;

    DumpRef* ref = (DumpRef*)apRefObject;
    void* faceNode = ref->vtable->GetFaceNodeSkinned(ref);

    FaceVisitor visitor;
    visitor.apFace = &pFace;
    visitor.apHairline = &pHairline;
    visitor.apHair = &pHair;
    visitor.apEyes = &pEyes;

    FUN_140692570(faceNode, &visitor);
    FUN_14068e000(pHair);
    FUN_14068e000(pHairline);
}
}   // namespace f4m_14068e130

// @f4 0x14068e1b0
namespace f4m_14068e1b0 {
// A visitor whose virtual function at vtable offset 0x408 returns the object
// that receives the collected arguments.
struct Visitor {
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void Unk78();
    virtual void Unk80();
    virtual void Unk88();
    virtual void Unk90();
    virtual void Unk98();
    virtual void UnkA0();
    virtual void UnkA8();
    virtual void UnkB0();
    virtual void UnkB8();
    virtual void UnkC0();
    virtual void UnkC8();
    virtual void UnkD0();
    virtual void UnkD8();
    virtual void UnkE0();
    virtual void UnkE8();
    virtual void UnkF0();
    virtual void UnkF8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual void Unk198();
    virtual void Unk1A0();
    virtual void Unk1A8();
    virtual void Unk1B0();
    virtual void Unk1B8();
    virtual void Unk1C0();
    virtual void Unk1C8();
    virtual void Unk1D0();
    virtual void Unk1D8();
    virtual void Unk1E0();
    virtual void Unk1E8();
    virtual void Unk1F0();
    virtual void Unk1F8();
    virtual void Unk200();
    virtual void Unk208();
    virtual void Unk210();
    virtual void Unk218();
    virtual void Unk220();
    virtual void Unk228();
    virtual void Unk230();
    virtual void Unk238();
    virtual void Unk240();
    virtual void Unk248();
    virtual void Unk250();
    virtual void Unk258();
    virtual void Unk260();
    virtual void Unk268();
    virtual void Unk270();
    virtual void Unk278();
    virtual void Unk280();
    virtual void Unk288();
    virtual void Unk290();
    virtual void Unk298();
    virtual void Unk2A0();
    virtual void Unk2A8();
    virtual void Unk2B0();
    virtual void Unk2B8();
    virtual void Unk2C0();
    virtual void Unk2C8();
    virtual void Unk2D0();
    virtual void Unk2D8();
    virtual void Unk2E0();
    virtual void Unk2E8();
    virtual void Unk2F0();
    virtual void Unk2F8();
    virtual void Unk300();
    virtual void Unk308();
    virtual void Unk310();
    virtual void Unk318();
    virtual void Unk320();
    virtual void Unk328();
    virtual void Unk330();
    virtual void Unk338();
    virtual void Unk340();
    virtual void Unk348();
    virtual void Unk350();
    virtual void Unk358();
    virtual void Unk360();
    virtual void Unk368();
    virtual void Unk370();
    virtual void Unk378();
    virtual void Unk380();
    virtual void Unk388();
    virtual void Unk390();
    virtual void Unk398();
    virtual void Unk3A0();
    virtual void Unk3A8();
    virtual void Unk3B0();
    virtual void Unk3B8();
    virtual void Unk3C0();
    virtual void Unk3C8();
    virtual void Unk3D0();
    virtual void Unk3D8();
    virtual void Unk3E0();
    virtual void Unk3E8();
    virtual void Unk3F0();
    virtual void Unk3F8();
    virtual void Unk400();
    virtual void* GetTarget();
};

// The four values handed to the callee, in the order it expects them.
struct CallArgs {
    void* first;
    void* second;
    void* third;
    void* fourth;
};

void FUN_140692570(void* target, CallArgs* args);

void FUN_14068e1b0(Visitor* visitor, void* a, void* b, void* c, void* d)
{
    void* target = visitor->GetTarget();
    CallArgs args;
    args.first = a;
    args.second = c;
    args.third = b;
    args.fourth = d;
    FUN_140692570(target, &args);
}
}   // namespace f4m_14068e1b0

// @f4 0x14068e4b0
namespace f4m_14068e4b0 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_14068e4b0(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_14068e4b0

// @f4 0x14068e4e0
namespace f4m_14068e4e0 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_14068e4e0(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_14068e4e0

// @f4 0x14068e500
namespace f4m_14068e500 {
// Formats a file name from a path: the last extension is dropped, then the
// stem and two affixes are joined through the engine's text formatter.
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

bool FUN_14068e500(char* path, const char* fileName, const char* extra, const char* tail, char** result)
{
	char stem[260];
	strcpy_s(stem, 260, fileName);
	char* dot = strrchr(stem, '.');
	if (!dot)
		return false;
	*dot = 0;
	FormatTextBuffer(path, 260, "%s%s%s", stem, extra, tail);
	*result = path;
	return true;
}
}   // namespace f4m_14068e500

// @f4 0x14068e5c0
namespace f4m_14068e5c0 {
extern "C" void FUN_14067f4e0(void* self, uint32_t count, void* ptr);

struct FUN_14068e5c0_Struct {
    void** unk00;
    uint32_t* unk08;
};

extern "C" int FUN_14068e5c0(FUN_14068e5c0_Struct* self, void** param)
{
    uint32_t* counter = self->unk08;
    void* ptr = *param;
    void* inner = *self->unk00;
    FUN_14067f4e0(inner, *counter, reinterpret_cast<uint8_t*>(ptr) + 0x10);
    ++*self->unk08;
    return 1;
}
}   // namespace f4m_14068e5c0

// @f4 0x14068ebb0
namespace f4m_14068ebb0 {
// The demand lookup the lambda runs first.  src: traced callee
extern "C" void FUN_14068e6f0(void* p);

// A reference-counted object whose second virtual slot releases it.  src: reasoned name
class RefObject {
public:
    virtual void v0();
    virtual void Release();      // slot 1
    volatile long m_uiRefCount;  // +0x08
};

// The intrusive pointer the lambda shares.  src: reasoned name
struct SmartPointer {
    RefObject* m_pObject;   // +0x00
};

// The closure.  src: PC_PDB_2019 0x14068ebb0 (lambda_2cbd58e2)
struct Lambda {
    uint8_t m_pad000[8];
    SmartPointer* m_pSp;    // +0x08 (captured by reference)
    uint8_t m_pad010[8];
    void* m_pField18;       // +0x18
};

// Runs the lookup and rebinds the destination smart pointer.
void FUN_14068ebb0(Lambda* self, SmartPointer* arDest)
{
    FUN_14068e6f0(self->m_pField18);

    RefObject* pNew = self->m_pSp->m_pObject;
    RefObject* pOld = arDest->m_pObject;
    if (pOld != pNew)
    {
        if (pNew)
            _InterlockedIncrement(&pNew->m_uiRefCount);
        arDest->m_pObject = pNew;
        if (pOld)
        {
            long refs = _InterlockedDecrement(&pOld->m_uiRefCount);
            if (refs == 0)
                pOld->Release();
        }
    }
}
}   // namespace f4m_14068ebb0

// @f4 0x14068ec40
namespace f4m_14068ec40 {
struct First;
struct Second;
struct Item;
void FUN_14068bbc0(First* first, Second* second, Item* item);

// A callback's captured pair.  src: reasoned name
struct Pair {
    First* first;
    Second* second;
};

// Hands each item to the captured pair; always continues.
int FUN_14068ec40(const Pair* pair, Item* item)
{
    FUN_14068bbc0(pair->first, pair->second, item);
    return 1;
}
}   // namespace f4m_14068ec40

// @f4 0x14068eca0
namespace f4m_14068eca0 {
struct First;
struct Second;
struct Item;
void FUN_14068b6e0(First* first, Item* item, Second* second, bool flag);

// A callback's captured state.  src: reasoned name
struct Capture {
    First* first;
    Second* second;
    bool flag;
};

// Hands each item to the captured state; always continues.
int FUN_14068eca0(const Capture* capture, Item* item)
{
    FUN_14068b6e0(capture->first, item, capture->second, capture->flag);
    return 1;
}
}   // namespace f4m_14068eca0

// @f4 0x14068ece0
namespace f4m_14068ece0 {
extern "C" void FUN_1405b1850(void* a, void* b);

struct Cls_14068ece0 {
    void* unk00;
};

struct Cls_14068ece0_arg {
    void* vtable;
    uint8_t unk08[0x138];
    void* ptr140;
};

extern "C" int FUN_14068ece0(Cls_14068ece0* self, Cls_14068ece0_arg* arg)
{
    if (arg != nullptr) {
        void* vt = arg->vtable;
        typedef void* (__fastcall *Fn_58)(Cls_14068ece0_arg*);
        void* r = reinterpret_cast<Fn_58>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(vt) + 0x58))(arg);
        if (r != nullptr) {
            void* p = arg->ptr140;
            if (p != nullptr) {
                void* a = self->unk00;
                void* b = *reinterpret_cast<void**>(a);
                FUN_1405b1850(b, p);
            }
        }
    }
    return 1;
}
}   // namespace f4m_14068ece0

// @f4 0x14068ed50
namespace f4m_14068ed50 {
struct Item;

void FUN_14068bfc0(void* owner, Item* item, void* first, void* second);

// Visitor that forwards each item to FUN_14068bfc0 with its three captured values and keeps going.
struct ItemVisitor
{
    void* owner;
    void* first;
    void* second;

    int FUN_14068ed50(Item* item);
};

int ItemVisitor::FUN_14068ed50(Item* item)
{
    FUN_14068bfc0(owner, item, first, second);
    return 1;
}
}   // namespace f4m_14068ed50

// @f4 0x14068ede0
namespace f4m_14068ede0 {
struct Object_14068ede0 {
    uint32_t unk00;  
    uint32_t unk04;  
    uint32_t unk08;  
};

struct Target_14068ede0 {
    Object_14068ede0 unk00;  
    Object_14068ede0 unk0c;  
    Object_14068ede0 unk18;  
    Object_14068ede0 unk24;  
};

struct Context_14068ede0 {
    Target_14068ede0* unk00;        
    const Object_14068ede0* unk08;  
};

static inline void CopyVector_14068ede0(Object_14068ede0& dst, const Object_14068ede0& src)
{
    dst.unk08 = src.unk08;
    uint64_t combined = ((uint64_t)src.unk04 << 32) | src.unk00;
    dst.unk00 = (uint32_t)combined;
    dst.unk04 = (uint32_t)(combined >> 32);
}

void FUN_14068ede0(Context_14068ede0* context)
{
    CopyVector_14068ede0(context->unk00->unk00, *context->unk08);
    CopyVector_14068ede0(context->unk00->unk0c, *context->unk08);
    CopyVector_14068ede0(context->unk00->unk18, *context->unk08);
    CopyVector_14068ede0(context->unk00->unk24, *context->unk08);
}
}   // namespace f4m_14068ede0

// @f4 0x14068ee90
namespace f4m_14068ee90 {
struct Object;

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
};



Object* FUN_14068ee90(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4, unsigned __int64 auiArg5)
{
	apThis->u0 = auiArg1;
	apThis->u8 = auiArg2;
	apThis->u18 = auiArg4;
	apThis->u10 = auiArg3;
	apThis->u20 = auiArg5;
	return apThis;
}
}   // namespace f4m_14068ee90

// @f4 0x14068eec0
namespace f4m_14068eec0 {
// src: PC_PDB_2019 0x14068eec0

// BSResource::FileID / BSResource::ID are not in include/ yet.
namespace BSResource
{
    struct FileID
    {
        unsigned int uiFile;    // 0x0
        unsigned int uiExt;     // 0x4

        FileID() : uiFile(0), uiExt(0) {}
        // A file id is handled as one 64-bit value (ext above file); a copy goes through it and is split again.
        operator unsigned long long() const { return ((unsigned long long)uiExt << 32) | uiFile; }
        FileID& operator=(unsigned long long auiRaw)
        {
            uiFile = (unsigned int)auiRaw;
            uiExt = (unsigned int)(auiRaw >> 32);
            return *this;
        }
        FileID& operator=(const FileID& aRhs) { return *this = (unsigned long long)aRhs; }
        // Q14: the two halves are combined with &, not &&, so the comparison stays branchless inside loops.
        bool operator==(const FileID& aRhs) const { return (unsigned long long)*this == (unsigned long long)aRhs; }
    };

    struct ID : public FileID
    {
        unsigned int uiDir;     // 0x8

        ID() : FileID(), uiDir(0) {}
        // Q14: the directory is combined with & for the same branchless comparison.
        bool operator==(const ID& aRhs) const { return FileID::operator==(aRhs) & (uiDir == aRhs.uiDir); }
        // Q14: the directory is stored before the file id, as every copy of the engine's unit does.
        ID& operator=(const ID& aRhs)
        {
            uiDir = aRhs.uiDir;
            FileID::operator=(aRhs);
            return *this;
        }
    };
}

namespace BSFaceGenUtils
{
    // One layer of a face: its texture ids (a list of up to 0x80 entries, one per layer slot).
    class FaceGenLayer
    {
    public:
        unsigned char unk000[0x48];
        unsigned int unk048;               // +0x048  number of entries
        unsigned char unk04C[0x14];
        const BSResource::ID* unk060;      // +0x060  the entries
    };

    class FaceGenData
    {
    public:
        unsigned int unk000;               // +0x000  reference count
        unsigned int unk004;               // +0x004
        FaceGenLayer* unk008[4];           // +0x008  the four layers
        void* unk028;                      // +0x028
        unsigned int unk030;               // +0x030
        unsigned int unk034[128];          // +0x034  last use of every table slot
        unsigned int unk234;               // +0x234  use counter, bumped per generation

        unsigned int FindLayer(const BSResource::ID* apIDs) const;
    };

    // Defined in the same unit as its callers, as in the game's: the call is then known to only read memory.
    // src: PC_PDB_2019 0x140687890
    unsigned int FaceGenData::FindLayer(const BSResource::ID* apIDs) const
    {
        for (unsigned int i = 0; i < 0x80; i++) {
            bool bSame = true;
            for (unsigned int j = 0; j < 4; j++) {
                const BSResource::ID& rID = apIDs[j];
                const FaceGenLayer* pLayer = unk008[j];
                if (!pLayer)
                    bSame &= (rID == BSResource::ID());
                else if (pLayer->unk048 <= i)
                    bSame = false;
                else
                    bSame &= (pLayer->unk060[i] == rID);
            }
            if (bSame)
                return i;
        }
        return 0xFFFFFFFF;
    }
}

// The lambda of StartFaceCustomizationGenerationForNPC, written out as the closure the compiler generates:
// the face gen data, the four texture ids of the current tint layer, the 4 x 128 table of layer texture ids,
// and the customization buffer's per-entry layer indices and entry count.
struct lambda_5f145208cd0bec82bd14a76f920a1553 {
    BSFaceGenUtils::FaceGenData* pData;              // +0x00
    BSResource::ID (*pIDs)[4];                       // +0x08
    BSResource::ID (*pTable)[4][128];                // +0x10
    unsigned int** ppLayerIndices;                   // +0x18
    unsigned int* puiCount;                          // +0x20

    void operator()() const;
};

// src: PC_PDB_2019 0x14068eec0
void lambda_5f145208cd0bec82bd14a76f920a1553::operator()() const {
    // The layer the face gen data already holds, else a table slot with these very textures, else the least recently used slot.
    unsigned int uiIndex = pData->FindLayer(&(*pIDs)[0]);
    if (uiIndex == 0xFFFFFFFF) {
        bool bFound = false;
        for (uiIndex = 0; uiIndex < 128; uiIndex++) {
            bool bSame = true;
            for (unsigned int j = 0; j < 4; j++)
                bSame &= ((*pTable)[j][uiIndex] == (*pIDs)[j]);
            if (bSame) {
                bFound = true;
                break;
            }
        }
        if (!bFound) {
            unsigned int uiMinStamp = pData->unk234;
            uiIndex = 0;
            for (unsigned int i = 0; i < 128; i++) {
                if (pData->unk034[i] < uiMinStamp) {
                    uiMinStamp = pData->unk034[i];
                    uiIndex = i;
                }
            }
        }
    }
    for (unsigned int j = 0; j < 4; j++) {
        (*pTable)[j][uiIndex] = (*pIDs)[j];
        (*ppLayerIndices)[*puiCount * 4 + j] = uiIndex;
    }
    pData->unk034[uiIndex] = pData->unk234;
}
}   // namespace f4m_14068eec0
