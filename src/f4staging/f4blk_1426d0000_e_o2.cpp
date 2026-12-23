// src/f4staging/f4blk_1426d0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <algorithm>
#include <utility>

// @f4 0x1426de4c0
namespace f4m_1426de4c0 {
extern uint8_t DAT_143079280;
extern uint8_t DAT_143079238;

struct GameData_1426de4c0
{
    uint8_t pad00[0x22648];
    void* unk22648;
};

void* FUN_14267f480(void* gameData, int index, void* extra);

// FUN_1426de4c0: 57 bytes. No name is bound to this address in the symbol map.
void* FUN_1426de4c0(GameData_1426de4c0* gameData, int index, void* extra)
{
    switch (index)
    {
    case 0x190:
        return &DAT_143079238;
    case 0x191:
        if (index == index)
            return &DAT_143079280;
        break;
    }
    void* result = gameData->unk22648;
    if (result != 0)
        return (char*)result + 0x258;
    return FUN_14267f480(gameData, index, extra);
}
}   // namespace f4m_1426de4c0

// @f4 0x1426de660
namespace f4m_1426de660 {
extern "C" int FUN_14259b6d0(void* self, const char* name);

extern "C" const char DAT_1430591f8[];
extern "C" const char DAT_143059238[];
extern "C" const char DAT_143079358[];
extern "C" const char DAT_1430711d8[];
extern "C" const char DAT_143071200[];
extern "C" const char DAT_143079370[];
extern "C" const char DAT_143079380[];
extern "C" const char DAT_143059210[];

extern "C" int FUN_1426de660(void* self)
{
    if (FUN_14259b6d0(self, DAT_1430591f8) == 0) {
        return 0;
    }
    if (FUN_14259b6d0(self, DAT_143059238) == 0) {
        return 1;
    }
    if (FUN_14259b6d0(self, DAT_143079358) == 0) {
        return 2;
    }
    if (FUN_14259b6d0(self, DAT_1430711d8) == 0) {
        return 2;
    }
    if (FUN_14259b6d0(self, DAT_143071200) == 0) {
        return 4;
    }
    if (FUN_14259b6d0(self, DAT_143079370) == 0) {
        return 5;
    }
    if (FUN_14259b6d0(self, DAT_143079380) == 0) {
        return 6;
    }
    int r = FUN_14259b6d0(self, DAT_143059210) != 0;
    return r + 7;
}
}   // namespace f4m_1426de660

// @f4 0x1426de750
namespace f4m_1426de750 {
extern "C" int FUN_14269f780(void* self);
extern "C" void FUN_142694bc0(void* self, const char* fmt, void* arg1, void* arg2);

struct Obj_1426de750 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

extern "C" bool FUN_1426de750(Obj_1426de750* self, void* arg_rdx, void* arg_r8, uint8_t arg_r9b)
{
    if (FUN_14269f780(self->unk08) == 0) {
        return true;
    }
    if (arg_r9b == 0) {
        FUN_142694bc0(self->unk18, "%s: \"%s\" not found in JSON", self->unk00, arg_rdx);
        uint64_t* p = static_cast<uint64_t*>(self->unk10);
        *p = 0x2000000000005ULL;
    }
    return false;
}
}   // namespace f4m_1426de750

// @f4 0x1426de7d0
namespace f4m_1426de7d0 {
// Reads one named value out of a JSON object and records a diagnostic on failure.
// The context pointer is forwarded to the lookup helper.

int FUN_14269f800(void* value, const char* name, void* context);
void FUN_142694bc0(void* errorLog, const char* format, const char* owner, const char* name);

struct JSONField
{
    const char* owner;   // 0x00
    void* value;         // 0x08
    uint64_t* result;    // 0x10
    void* errorLog;      // 0x18
};

bool FUN_1426de7d0(JSONField* field, const char* name, void* context, bool optional, bool allowNull)
{
    int status = FUN_14269f800(field->value, name, context);
    if (status == 0)
        return true;
    if (status == 0x22) {
        if (!allowNull) {
            FUN_142694bc0(field->errorLog, "%s: \"%s\" was null in JSON", field->owner, name);
            *field->result = 0x2000000000006;
        }
    } else if (!optional) {
        if (status == 0x21) {
            FUN_142694bc0(field->errorLog, "%s: \"%s\" not found in JSON", field->owner, name);
            *field->result = 0x2000000000005;
        } else {
            FUN_142694bc0(field->errorLog, "%s: \"%s\" was invalid in JSON", field->owner, name);
            *field->result = 0x2000000000006;
        }
    }
    return false;
}
}   // namespace f4m_1426de7d0

// @f4 0x1426de890
namespace f4m_1426de890 {
extern "C" int FUN_14269fa40(void* self);
extern "C" void FUN_142694bc0(void* self, const char* fmt, void* arg1, void* arg2);

struct Obj_1426de750 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

extern "C" bool FUN_1426de890(Obj_1426de750* self, void* arg_rdx, void* arg_r8, uint8_t arg_r9b)
{
    if (FUN_14269fa40(self->unk08) == 0) {
        return true;
    }
    if (arg_r9b == 0) {
        FUN_142694bc0(self->unk18, "%s: \"%s\" not found in JSON", self->unk00, arg_rdx);
        uint64_t* p = static_cast<uint64_t*>(self->unk10);
        *p = 0x2000000000005ULL;
    }
    return false;
}
}   // namespace f4m_1426de890

// @f4 0x1426de910
namespace f4m_1426de910 {
union Status_1426de910 {
    struct { uint32_t code; uint32_t sub; };
    uint64_t raw;
};

struct Json_1426de910 {
    const char* name;           // 0x00
    void* node;                 // 0x08
    Status_1426de910* status;   // 0x10
    void* log;                  // 0x18
};

int FUN_14269f8a0(void* node, const char* key, uint64_t extra);
void FUN_142694bc0(void* log, const char* fmt, const char* a, const char* b);

extern const char DAT_14306a278[];

bool FUN_1426de910(Json_1426de910* self, const char* key, uint64_t extra, bool optional)
{
    if (FUN_14269f8a0(self->node, key, extra) == 0)
        return true;
    if (!optional)
    {
        FUN_142694bc0(self->log, DAT_14306a278, self->name, key);
        self->status->raw = 0x2000000000005ull;
    }
    return false;
}
}   // namespace f4m_1426de910

// @f4 0x1426de990
namespace f4m_1426de990 {
int FUN_14269ff50(void* json, const char* key, void* value);              // 0 when found
void FUN_142694bc0(void* log, const char* format, ...);

// Reads named values from a JSON object, logging missing required keys.
class JsonReader_1426de990
{
public:
    bool FUN_1426de990(const char* key, void* value, bool optional);

    const char* name;       // 0x00
    void* json;             // 0x08
    uint64_t* error;        // 0x10
    void* log;              // 0x18
};

// True when the key was read; a missing required key logs and sets error 0x0002000000000005.
bool JsonReader_1426de990::FUN_1426de990(const char* key, void* value, bool optional)
{
    if (FUN_14269ff50(json, key, value) == 0)
        return true;
    if (!optional)
    {
        FUN_142694bc0(log, "%s: \"%s\" not found in JSON", name, key);
        *error = 0x0002000000000005ULL;
    }
    return false;
}
}   // namespace f4m_1426de990

// @f4 0x1426dea10
namespace f4m_1426dea10 {
// Reads one named value out of a JSON object and records a diagnostic on failure.
// The context pointer is forwarded to the lookup helper.

int FUN_1426a0070(void* value, const char* name, void* context);
void FUN_142694bc0(void* errorLog, const char* format, const char* owner, const char* name);

struct JSONField
{
    const char* owner;   // 0x00
    void* value;         // 0x08
    uint64_t* result;    // 0x10
    void* errorLog;      // 0x18
};

bool FUN_1426dea10(JSONField* field, const char* name, void* context, bool optional, bool allowNull)
{
    int status = FUN_1426a0070(field->value, name, context);
    if (status == 0)
        return true;
    if (status == 0x22) {
        if (!allowNull) {
            FUN_142694bc0(field->errorLog, "%s: \"%s\" was null in JSON", field->owner, name);
            *field->result = 0x2000000000006;
        }
    } else if (!optional) {
        if (status == 0x21) {
            FUN_142694bc0(field->errorLog, "%s: \"%s\" not found in JSON", field->owner, name);
            *field->result = 0x2000000000005;
        } else {
            FUN_142694bc0(field->errorLog, "%s: \"%s\" was invalid in JSON", field->owner, name);
            *field->result = 0x2000000000006;
        }
    }
    return false;
}
}   // namespace f4m_1426dea10

// @f4 0x1426deb10
namespace f4m_1426deb10 {
int FUN_14259b790(const char* apFirst, const char* apSecond, unsigned __int64 auiCount);   // std::char_traits<char>::compare

// A view of a string: where it is and how long.
struct StringRef_1426deb10 {
    const char* data() const { return pText; }
    unsigned __int64 size() const { return uiLength; }
    int compare(const StringRef_1426deb10& arOther) const
    {
        int iResult = FUN_14259b790(data(), arOther.data(), std::min(size(), arOther.size()));
        if (iResult == 0 && size() != arOther.size())
            return size() > arOther.size() ? 1 : -1;
        return iResult;
    }

    const char* pText;
    unsigned __int64 uiLength;
};

struct ElementNode_1426deb10;

// A node's children: their count and where they are; moving hands them over.
struct ChildArray_1426deb10 {
    ChildArray_1426deb10& operator=(ChildArray_1426deb10&& arOther)
    {
        uiCount = arOther.uiCount;
        pNodes = arOther.pNodes;
        arOther.uiCount = 0;
        arOther.pNodes = 0;
        return *this;
    }

    unsigned __int64 uiCount;
    ElementNode_1426deb10* pNodes;
};

// One node of a parsed reply (0x48 bytes); moving it hands its children over.
struct ElementNode_1426deb10 {
    ElementNode_1426deb10& operator=(ElementNode_1426deb10&& arOther)
    {
        iType = arOther.iType;
        kName = arOther.kName;
        kValue = arOther.kValue;
        uiValue = arOther.uiValue;
        kChildren = std::move(arOther.kChildren);
        pParent = arOther.pParent;
        return *this;
    }

    int iType;                                  // 0x00
    StringRef_1426deb10 kName;                  // 0x08
    StringRef_1426deb10 kValue;                 // 0x18
    unsigned __int64 uiValue;                   // 0x28
    ChildArray_1426deb10 kChildren;             // 0x30

    ElementNode_1426deb10* pParent;             // 0x40
};

// Orders nodes by their names.
struct NameLess_1426deb10 {
    bool operator()(const ElementNode_1426deb10& arLeft, const ElementNode_1426deb10& arRight) const
    {
        return arLeft.kName.compare(arRight.kName) < 0;
    }
};

void FUN_1426df570(ElementNode_1426deb10* apFirst, __int64 aiHole, __int64 aiTop, ElementNode_1426deb10&& arValue, NameLess_1426deb10 akPred);   // std::_Push_heap

// src: reasoned name 0x1426deb10: std::_Adjust_heap over the nodes ordered by name (Visual C++ 2012 <algorithm>).
void FUN_1426deb10(ElementNode_1426deb10* _First, __int64 _Hole, __int64 _Bottom, ElementNode_1426deb10&& _Val, NameLess_1426deb10 _Pred)
{
    __int64 _Top = _Hole;
    __int64 _Idx = 2 * _Hole + 2;

    for (; _Idx < _Bottom; _Idx = 2 * _Idx + 2) {
        if (_Pred(*(_First + _Idx), *(_First + (_Idx - 1))))
            --_Idx;
        *(_First + _Hole) = std::move(*(_First + _Idx));
        _Hole = _Idx;
    }

    if (_Idx == _Bottom) {
        *(_First + _Hole) = std::move(*(_First + (_Bottom - 1)));
        _Hole = _Bottom - 1;
    }
    FUN_1426df570(_First, _Hole, _Top, std::move(_Val), _Pred);
}
}   // namespace f4m_1426deb10

// @f4 0x1426defc0
namespace f4m_1426defc0 {
struct Reference { void *value; };
void FUN_1426dece0(void *a, void *b, void *c, bool flag);

void FUN_1426defc0(void *a, Reference unused, void *c)
{
    FUN_1426dece0(a, unused.value, c, false);
}
}   // namespace f4m_1426defc0

// @f4 0x1426defe0
namespace f4m_1426defe0 {
struct NodeAllocator
{
    virtual void Slot0();
    virtual void Free(void* apBlock);
};

struct EmptyPredicate
{
};

struct ElementNodeSlot;

void FUN_142681ee0(ElementNodeSlot* apNode);

struct NodeChildrenSlot
{
    unsigned __int64 m_uiCount;
    ElementNodeSlot* m_pElements;

    NodeChildrenSlot& operator=(NodeChildrenSlot&& arOther)
    {
        m_uiCount = arOther.m_uiCount;
        m_pElements = arOther.m_pElements;
        arOther.m_uiCount = 0;
        arOther.m_pElements = 0;
        return *this;
    }
};

struct ElementNodeSlot
{
    unsigned int m_uiType;
    const char* m_pKey;
    unsigned __int64 m_uiKeyLength;
    unsigned __int64 m_uiValue0;
    unsigned __int64 m_uiValue1;
    NodeAllocator* m_pAllocator;
    NodeChildrenSlot m_kChildren;
    unsigned __int64 m_uiFlags;

    ElementNodeSlot(ElementNodeSlot&& arOther)
    {
        NodeChildrenSlot& rChildren = arOther.m_kChildren;
        m_uiType = arOther.m_uiType;
        m_pKey = arOther.m_pKey;
        m_uiKeyLength = arOther.m_uiKeyLength;
        m_uiValue0 = arOther.m_uiValue0;
        m_uiValue1 = arOther.m_uiValue1;
        m_pAllocator = arOther.m_pAllocator;
        m_kChildren = static_cast<NodeChildrenSlot&&>(rChildren);
        m_uiFlags = arOther.m_uiFlags;
    }

    ~ElementNodeSlot()
    {
        ElementNodeSlot* pBlock = m_kChildren.m_pElements;
        if (pBlock) {
            unsigned __int64 uiLeft = m_kChildren.m_uiCount;
            if (uiLeft != 0) {
                ElementNodeSlot* pChild = pBlock;
                do {
                    if (pChild)
                        FUN_142681ee0(pChild);
                    ++pChild;
                    --uiLeft;
                } while (uiLeft != 0);
            }
            m_pAllocator->Free(pBlock);
        }
    }
};

void FUN_1426deb10(ElementNodeSlot* apFirst, __int64 aiHole, __int64 aiBottom, ElementNodeSlot&& arValue, EmptyPredicate akPred);

void FUN_1426defe0(ElementNodeSlot* apFirst, ElementNodeSlot* apLast, EmptyPredicate akPred, __int64* apDiff, ElementNodeSlot* apValue)
{
    __int64 iBottom = apLast - apFirst;
    for (__int64 iHole = iBottom / 2; 0 < iHole;) {
        --iHole;
        ElementNodeSlot kValue(std::move(*(apFirst + iHole)));
        FUN_1426deb10(apFirst, iHole, iBottom, std::move(kValue), akPred);
    }
}
}   // namespace f4m_1426defe0
