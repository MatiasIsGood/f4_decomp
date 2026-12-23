// src/f4staging/f4blk_140870000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <type_traits>
#include "BSTArray.h"
#include "NiPoint3.h"
#include <new>

// @f4 0x140875010
namespace f4m_140875010 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.

extern uint32_t DAT_145a594fc;
extern uint32_t DAT_145a594f8;

struct Location
{
    uint8_t unknown000[0xc8];
    uint8_t unknown0c8;
};

uint32_t FUN_14108a550(const char* className);

uint8_t* FUN_140875010(Location* object, uint32_t typeId)
{
    uint32_t flags = DAT_145a594fc;
    uint32_t cachedTypeId;
    if ((flags & 1) == 0)
    {
        DAT_145a594fc = flags | 1;
        cachedTypeId = FUN_14108a550("CombatPathDestinationLocation");
        DAT_145a594f8 = cachedTypeId;
    }
    else
    {
        cachedTypeId = DAT_145a594f8;
    }
    if (cachedTypeId == typeId && object != NULL)
        return &object->unknown0c8;
    return NULL;
}
}   // namespace f4m_140875010

// @f4 0x140875080
namespace f4m_140875080 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.

extern uint32_t DAT_145a59504;
extern uint32_t DAT_145a59500;

struct Actor
{
    uint8_t unknown000[0x40];
    uint8_t unknown040;
};

uint32_t FUN_14108a550(const char* name);

uint8_t* FUN_140875080(Actor* actor, uint32_t typeId)
{
    uint32_t flags = DAT_145a59504;
    uint32_t cachedTypeId;
    if ((flags & 1) == 0)
    {
        DAT_145a59504 = flags | 1;
        cachedTypeId = FUN_14108a550("CombatPathDestinationActor");
        DAT_145a59500 = cachedTypeId;
    }
    else
    {
        cachedTypeId = DAT_145a59500;
    }
    if (cachedTypeId == typeId && actor != NULL)
        return &actor->unknown040;
    return NULL;
}
}   // namespace f4m_140875080

// @f4 0x1408750f0
namespace f4m_1408750f0 {
struct CombatPathDestinationLocation;

struct CombatPath
{
    std::aligned_storage<0x90, 8>::type pathState;
    unsigned char destinationStorage[1];
};

extern uint32_t DAT_145a594fc;
extern uint32_t DAT_145a594f8;
uint32_t FUN_14108a550(const char* typeName);

CombatPathDestinationLocation* FUN_1408750f0(CombatPath* path, uint32_t requestedType)
{
    uint32_t destinationType;
    if (!(DAT_145a594fc & 1))
    {
        DAT_145a594fc |= 1;
        destinationType = FUN_14108a550("CombatPathDestinationLocation");
        DAT_145a594f8 = destinationType;
    }
    else
    {
        destinationType = DAT_145a594f8;
    }
    if (destinationType == requestedType && path)
    {
        return reinterpret_cast<CombatPathDestinationLocation*>(path->destinationStorage);
    }
    return 0;
}
}   // namespace f4m_1408750f0

// @f4 0x140875160
namespace f4m_140875160 {
class BSNavmeshInfo;
class BSPathingCell;
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* get() const { return pObject; }
    T* operator->() const { return pObject; }
    T& operator*() const { return *pObject; }
    operator T*() const { return pObject; }

    T* pObject;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t GetSize() const { return BSTArrayBase::size; }
    bool empty() const { return BSTArrayBase::size == 0; }
    T& operator[](uint32_t index) { return static_cast<T*>(Allocator::data)[index]; }
    const T& operator[](uint32_t index) const { return static_cast<const T*>(Allocator::data)[index]; }
};

class BSPathingLocation {
public:
    BSPathingLocation& operator=(const BSPathingLocation& arOther);

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* pNavMeshes;
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};

class BSPathingNode : public BSPathingLocation {
public:
    char pad30[0x18];
};

class BSPathingSolution {
public:
    uint32_t GetNodeCount() const { return Nodes.GetSize(); }
    BSPathingNode* GetLastNode() {
        if (Nodes.GetSize() == 0) {
            return 0;
        }
        return &Nodes[Nodes.GetSize() - 1];
    }

    char pad00[0x90];
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> Nodes;
};

class CombatCoveredPath {
public:
    virtual bool GetPathDestination(BSPathingLocation& arDestination) const;

    char pad08[0x70];
};

template <class Base>
class CombatSharedPathT : public Base {
public:
    virtual bool GetPathDestination(BSPathingLocation& arDestination) const;

    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spPath;
};

// src: PC_PDB_2019 0x140875160
template <>
bool CombatSharedPathT<CombatCoveredPath>::GetPathDestination(BSPathingLocation& arDestination) const {
    bool bResult = true;
    if (spPath && spPath->GetNodeCount() != 0) {
        arDestination = *spPath->GetLastNode();
    } else {
        bResult = CombatCoveredPath::GetPathDestination(arDestination);
    }
    return bResult;
}
}   // namespace f4m_140875160

// @f4 0x1408751c0
namespace f4m_1408751c0 {
// src: PC_PDB_2019 0x1408751c0

class BSPathingLocation {
public:
    BSPathingLocation& operator=(const BSPathingLocation& other);
    unsigned char reserved[48];
};

struct PathNode {
    BSPathingLocation location;
    unsigned char reserved[24];
};

class BSPathingSolution {
public:
    unsigned char reserved[0x90];
    PathNode* pBuffer;
    unsigned int reserved2[2];
    union {
        unsigned int iSize;
        volatile unsigned int viSize;
    };
};

class CombatPath {
public:
    virtual bool GetPathDestination(BSPathingLocation& arDestination) const;
    unsigned char reserved[0x38];
};

// A smart path handle: the pointer is the first member and converts to bool.
struct SolutionHandle {
    BSPathingSolution* pPtr;
    operator bool() const { return pPtr != nullptr; }
    BSPathingSolution* operator->() const { return pPtr; }
};

template <class T> class CombatSharedPathT;

template <> class CombatSharedPathT<CombatPath> : public CombatPath {
public:
    SolutionHandle spPath;  // +0x40
    virtual bool GetPathDestination(BSPathingLocation& arDestination) const;
};

bool CombatSharedPathT<CombatPath>::GetPathDestination(BSPathingLocation& arDestination) const
{
    SolutionHandle path = spPath;
    if (!path || path->iSize == 0)
        return this->CombatPath::GetPathDestination(arDestination);

    unsigned int count = path->viSize;
    if (count == 0)
        arDestination = *(BSPathingLocation*)nullptr;
    else
        arDestination = path->pBuffer[count - 1].location;
    return true;
}
}   // namespace f4m_1408751c0

// @f4 0x140875220
namespace f4m_140875220 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x78];
    Object2* m78; // +0x78
    uint8_t pad80[0x48];
    int mc8; // +0xc8
};

struct Object2
{
    uint8_t pad0[0xa0];
    int ma0; // +0xa0
};

struct Object3
{
    int m0; // +0x0
};

bool FUN_1408ab830(Object*, Object3*, void*);

bool FUN_140875220(Object* arfPathDistance, Object3* apArg1)
{
    bool ret_p2;
    if (arfPathDistance->m78 != 0 && arfPathDistance->m78->ma0 != 0)
    {
        ret_p2 = true;
        apArg1->m0 = arfPathDistance->mc8; goto exit_p2;
    }
    auto t1 = arfPathDistance->m78;
    ret_p2 = FUN_1408ab830(arfPathDistance, apArg1, t1);
    exit_p2:
    return ret_p2;
}
}   // namespace f4m_140875220

// @f4 0x140875250
namespace f4m_140875250 {
struct PathData {
    uint32_t GetCount() const { return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(this) + 0xa0); }
};

struct CombatSharedPath {
    PathData* GetShared() const { return *reinterpret_cast<PathData* const*>(reinterpret_cast<const uint8_t*>(this) + 0x40); }
    uint32_t GetCachedValue() const { return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(this) + 0x90); }

    bool FUN_1411d9e00(uint32_t& value);
    bool FUN_140875250(uint32_t& value);
};

// Returns the cached value while the shared path has entries, otherwise asks the base path.
bool CombatSharedPath::FUN_140875250(uint32_t& value)
{
    bool result = true;
    PathData* shared = GetShared();
    if (shared && shared->GetCount() != 0) {
        value = GetCachedValue();
    } else {
        result = FUN_1411d9e00(value);
    }
    return result;
}
}   // namespace f4m_140875250

// @f4 0x140875280
namespace f4m_140875280 {
// src: reasoned name. An object that may give a float (vtable slot 10).
class FloatGiver {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual bool GetValue(float* value);  // 50
};

// src: reasoned name. The object's value, or -1 when it gives none.
float FUN_140875280(FloatGiver* giver)
{
    float value = 0.0f;
    if (giver->GetValue(&value)) {
        return value;
    }
    return -1.0f;
}
}   // namespace f4m_140875280

// @f4 0x1408752c0
namespace f4m_1408752c0 {
// src: reasoned name. An object that may be of a given type; its type part starts at +0x110.
struct TypedObject110 {
    char unk00[0x110];
    char typedPart[1];  // 110
};

uint32_t FUN_140871740(TypedObject110* object);  // the object's type id

// src: reasoned name (one instance of a typed-cast template). Returns the object's typed part when its type id
// is the one asked for, else null.
void* FUN_1408752c0(TypedObject110* object, uint32_t typeId)
{
    if (FUN_140871740(object) == typeId && object) {
        return object->typedPart;
    }
    return 0;
}
}   // namespace f4m_1408752c0

// @f4 0x140875300
namespace f4m_140875300 {
// The sub-object handed out at 0xD0.
struct SubObject
{
    int unk00;
};

// The object being queried.
struct SomeObject
{
    void* unk000;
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
    SubObject target;  // D0
};

uint32_t FUN_140871820(SomeObject* object);

// Hands out the sub-object when the object reports the wanted kind.
SubObject* FUN_140875300(SomeObject* object, uint32_t kind)
{
    if (FUN_140871820(object) == kind && object != 0)
        return &object->target;
    return 0;
}
}   // namespace f4m_140875300

// @f4 0x140875340
namespace f4m_140875340 {
// src: reasoned name. An object that may be of a given type; its type part starts at +0xd8.
struct TypedObjectd8 {
    char unk00[0xd8];
    char typedPart[1];  // d8
};

uint32_t FUN_140871740(TypedObjectd8* object);  // the object's type id

// src: reasoned name (one instance of a typed-cast template). Returns the object's typed part when its type id
// is the one asked for, else null.
void* FUN_140875340(TypedObjectd8* object, uint32_t typeId)
{
    if (FUN_140871740(object) == typeId && object) {
        return object->typedPart;
    }
    return 0;
}
}   // namespace f4m_140875340

// @f4 0x140875380
namespace f4m_140875380 {
struct Actor
{
    uint8_t unknown000[0x98];
    uint8_t unknown098;
};

uint32_t FUN_140871820(Actor* object, uint32_t typeId);

uint8_t* FUN_140875380(Actor* object, uint32_t typeId)
{
    if (FUN_140871820(object, typeId) == typeId && object != NULL)
        return &object->unknown098;
    return NULL;
}
}   // namespace f4m_140875380

// @f4 0x1408753c0
namespace f4m_1408753c0 {
// src: reasoned name. An object that may be of a given type; its type part starts at +0xb8.
struct TypedObjectb8 {
    char unk00[0xb8];
    char typedPart[1];  // b8
};

uint32_t FUN_140871740(TypedObjectb8* object);  // the object's type id

// src: reasoned name (one instance of a typed-cast template). Returns the object's typed part when its type id
// is the one asked for, else null.
void* FUN_1408753c0(TypedObjectb8* object, uint32_t typeId)
{
    if (FUN_140871740(object) == typeId && object) {
        return object->typedPart;
    }
    return 0;
}
}   // namespace f4m_1408753c0

// @f4 0x140875400
namespace f4m_140875400 {
struct Actor
{
    uint8_t unknown000[0x78];
    uint8_t unknown078;
};

uint32_t FUN_140871820(Actor* object);

uint8_t* FUN_140875400(Actor* object, uint32_t typeId)
{
    if (FUN_140871820(object) == typeId && object != NULL)
        return &object->unknown078;
    return NULL;
}
}   // namespace f4m_140875400

// @f4 0x140875440
namespace f4m_140875440 {
// src: reasoned name. An object that may be of a given type; its type part starts at +0x80.
struct TypedObject80 {
    char unk00[0x80];
    char typedPart[1];  // 80
};

uint32_t FUN_140871740(TypedObject80* object);  // the object's type id

// src: reasoned name (one instance of a typed-cast template). Returns the object's typed part when its type id
// is the one asked for, else null.
void* FUN_140875440(TypedObject80* object, uint32_t typeId)
{
    if (FUN_140871740(object) == typeId && object) {
        return object->typedPart;
    }
    return 0;
}
}   // namespace f4m_140875440

// @f4 0x140875480
namespace f4m_140875480 {
struct Actor
{
    uint8_t unknown000[0x40];
    uint8_t unknown040;
};

uint32_t FUN_140871820(Actor* object, uint32_t typeId);

uint8_t* FUN_140875480(Actor* object, uint32_t typeId)
{
    if (FUN_140871820(object, typeId) == typeId && object != NULL)
        return &object->unknown040;
    return NULL;
}
}   // namespace f4m_140875480

// @f4 0x1408754c0
namespace f4m_1408754c0 {
void FUN_140872020();

void FUN_1408754c0(void)
{
    FUN_140872020();
    return;
}
}   // namespace f4m_1408754c0

// @f4 0x1408754d0
namespace f4m_1408754d0 {
void FUN_140872020();

void FUN_1408754d0(void)
{
    FUN_140872020();
    return;
}
}   // namespace f4m_1408754d0

// @f4 0x1408754e0
namespace f4m_1408754e0 {
void FUN_1408720a0();

void FUN_1408754e0(void)
{
    FUN_1408720a0();
    return;
}
}   // namespace f4m_1408754e0

// @f4 0x1408754f0
namespace f4m_1408754f0 {
void FUN_1408720a0();

void FUN_1408754f0(void)
{
    FUN_1408720a0();
    return;
}
}   // namespace f4m_1408754f0

// @f4 0x140875500
namespace f4m_140875500 {
extern uint32_t DAT_145a59528, DAT_145a59524;
extern const char DAT_142d09110[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatCoveredPath; caches the registered type ID.
uint32_t FUN_140875500() {
    if (!(DAT_145a59528 & 1)) {
        DAT_145a59528 |= 1;
        return DAT_145a59524 = FUN_14108a550(DAT_142d09110);
    }
    return DAT_145a59524;
}
}   // namespace f4m_140875500

// @f4 0x140875540
namespace f4m_140875540 {
extern uint32_t DAT_145a59528, DAT_145a59524;
extern const char DAT_142d09110[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatCoveredPath; caches the registered type ID.
uint32_t FUN_140875540() {
    if (!(DAT_145a59528 & 1)) {
        DAT_145a59528 |= 1;
        return DAT_145a59524 = FUN_14108a550(DAT_142d09110);
    }
    return DAT_145a59524;
}
}   // namespace f4m_140875540

// @f4 0x140875580
namespace f4m_140875580 {
extern uint32_t DAT_145a594f4, DAT_145a594f0;
extern const char DAT_142d08f48[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPath; caches the registered type ID.
uint32_t FUN_140875580() {
    if (!(DAT_145a594f4 & 1)) {
        DAT_145a594f4 |= 1;
        return DAT_145a594f0 = FUN_14108a550(DAT_142d08f48);
    }
    return DAT_145a594f0;
}
}   // namespace f4m_140875580

// @f4 0x1408755c0
namespace f4m_1408755c0 {
extern uint32_t DAT_145a594f4, DAT_145a594f0;
extern const char DAT_142d08f48[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPath; caches the registered type ID.
uint32_t FUN_1408755c0() {
    if (!(DAT_145a594f4 & 1)) {
        DAT_145a594f4 |= 1;
        return DAT_145a594f0 = FUN_14108a550(DAT_142d08f48);
    }
    return DAT_145a594f0;
}
}   // namespace f4m_1408755c0

// @f4 0x140875620
namespace f4m_140875620 {
// src: reasoned name. An object with a void* field at +0x110.
struct FieldHolder_ptr_110 {
    char unk00[0x110];
    void* field;  // 110
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* FUN_140875620(const FieldHolder_ptr_110* holder)
{
    return holder->field;
}
}   // namespace f4m_140875620

// @f4 0x140875630
namespace f4m_140875630 {
// src: reasoned name. An object with a void* field at +0xd0.
struct FieldHolder_ptr_d0 {
    char unk00[0xd0];
    void* field;  // d0
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* FUN_140875630(const FieldHolder_ptr_d0* holder)
{
    return holder->field;
}
}   // namespace f4m_140875630

// @f4 0x140875640
namespace f4m_140875640 {
// src: reasoned name. An object with a void* field at +0xd8.
struct FieldHolder_ptr_d8 {
    char unk00[0xd8];
    void* field;  // d8
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* FUN_140875640(const FieldHolder_ptr_d8* holder)
{
    return holder->field;
}
}   // namespace f4m_140875640

// @f4 0x140875650
namespace f4m_140875650 {
// src: reasoned name. An object with a void* field at +0x98.
struct FieldHolder_ptr_98 {
    char unk00[0x98];
    void* field;  // 98
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* FUN_140875650(const FieldHolder_ptr_98* holder)
{
    return holder->field;
}
}   // namespace f4m_140875650

// @f4 0x140875660
namespace f4m_140875660 {
// src: reasoned name. An object with a void* field at +0xb8.
struct FieldHolder_ptr_b8 {
    char unk00[0xb8];
    void* field;  // b8
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* FUN_140875660(const FieldHolder_ptr_b8* holder)
{
    return holder->field;
}
}   // namespace f4m_140875660

// @f4 0x140875670
namespace f4m_140875670 {
// src: reasoned name. An object with a void* field at +0x78.
struct FieldHolder_ptr_78 {
    char unk00[0x78];
    void* field;  // 78
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* FUN_140875670(const FieldHolder_ptr_78* holder)
{
    return holder->field;
}
}   // namespace f4m_140875670

// @f4 0x140875680
namespace f4m_140875680 {
// src: reasoned name. An object with a void* field at +0x80.
struct FieldHolder_ptr_80 {
    char unk00[0x80];
    void* field;  // 80
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* FUN_140875680(const FieldHolder_ptr_80* holder)
{
    return holder->field;
}
}   // namespace f4m_140875680

// @f4 0x140875690
namespace f4m_140875690 {
// src: reasoned name. An object with a void* field at +0x40.
struct FieldHolder_ptr_40 {
    char unk00[0x40];
    void* field;  // 40
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* FUN_140875690(const FieldHolder_ptr_40* holder)
{
    return holder->field;
}
}   // namespace f4m_140875690

// @f4 0x1408756a0
namespace f4m_1408756a0 {
// src: reasoned name. An object with a void* field at +0x0.
struct FieldHolder_ptr_0 {
    void* field;  // 0
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* FUN_1408756a0(const FieldHolder_ptr_0* holder)
{
    return holder->field;
}
}   // namespace f4m_1408756a0

// @f4 0x1408756b0
namespace f4m_1408756b0 {
// src: reasoned name. An object with a void* field at +0x0.
struct FieldHolder_ptr_0 {
    void* field;  // 0
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* FUN_1408756b0(const FieldHolder_ptr_0* holder)
{
    return holder->field;
}
}   // namespace f4m_1408756b0

// @f4 0x1408756c0
namespace f4m_1408756c0 {
// src: reasoned name. An object with a void* field at +0x0.
struct FieldHolder_ptr_0 {
    void* field;  // 0
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* FUN_1408756c0(const FieldHolder_ptr_0* holder)
{
    return holder->field;
}
}   // namespace f4m_1408756c0

// @f4 0x1408756d0
namespace f4m_1408756d0 {
// src: reasoned name. An object with a void* field at +0x110.
struct FieldHolder_ptr_110 {
    char unk00[0x110];
    void* field;  // 110
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* FUN_1408756d0(const FieldHolder_ptr_110* holder)
{
    return holder->field;
}
}   // namespace f4m_1408756d0

// @f4 0x1408756e0
namespace f4m_1408756e0 {
// src: reasoned name. An object with a void* field at +0xd0.
struct FieldHolder_ptr_d0 {
    char unk00[0xd0];
    void* field;  // d0
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* FUN_1408756e0(const FieldHolder_ptr_d0* holder)
{
    return holder->field;
}
}   // namespace f4m_1408756e0

// @f4 0x1408756f0
namespace f4m_1408756f0 {
// src: reasoned name. An object with a void* field at +0xd8.
struct FieldHolder_ptr_d8 {
    char unk00[0xd8];
    void* field;  // d8
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* FUN_1408756f0(const FieldHolder_ptr_d8* holder)
{
    return holder->field;
}
}   // namespace f4m_1408756f0

// @f4 0x140875700
namespace f4m_140875700 {
// src: reasoned name. An object with a void* field at +0x98.
struct FieldHolder_ptr_98 {
    char unk00[0x98];
    void* field;  // 98
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* FUN_140875700(const FieldHolder_ptr_98* holder)
{
    return holder->field;
}
}   // namespace f4m_140875700

// @f4 0x140875710
namespace f4m_140875710 {
// src: reasoned name. An object with a void* field at +0xb8.
struct FieldHolder_ptr_b8 {
    char unk00[0xb8];
    void* field;  // b8
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* FUN_140875710(const FieldHolder_ptr_b8* holder)
{
    return holder->field;
}
}   // namespace f4m_140875710

// @f4 0x140875720
namespace f4m_140875720 {
// src: reasoned name. An object with a void* field at +0x78.
struct FieldHolder_ptr_78 {
    char unk00[0x78];
    void* field;  // 78
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* FUN_140875720(const FieldHolder_ptr_78* holder)
{
    return holder->field;
}
}   // namespace f4m_140875720

// @f4 0x140875730
namespace f4m_140875730 {
// src: reasoned name. An object with a void* field at +0x80.
struct FieldHolder_ptr_80 {
    char unk00[0x80];
    void* field;  // 80
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* FUN_140875730(const FieldHolder_ptr_80* holder)
{
    return holder->field;
}
}   // namespace f4m_140875730

// @f4 0x140875740
namespace f4m_140875740 {
// src: reasoned name. An object with a void* field at +0x40.
struct FieldHolder_ptr_40 {
    char unk00[0x40];
    void* field;  // 40
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* FUN_140875740(const FieldHolder_ptr_40* holder)
{
    return holder->field;
}
}   // namespace f4m_140875740

// @f4 0x140875750
namespace f4m_140875750 {
void FUN_140871740();

void FUN_140875750(void)
{
    FUN_140871740();
    return;
}
}   // namespace f4m_140875750

// @f4 0x140875760
namespace f4m_140875760 {
void FUN_140871820();

void FUN_140875760(void)
{
    FUN_140871820();
    return;
}
}   // namespace f4m_140875760

// @f4 0x140875770
namespace f4m_140875770 {
void FUN_140871740();

void FUN_140875770(void)
{
    FUN_140871740();
    return;
}
}   // namespace f4m_140875770

// @f4 0x140875780
namespace f4m_140875780 {
void FUN_140871820();

void FUN_140875780(void)
{
    FUN_140871820();
    return;
}
}   // namespace f4m_140875780

// @f4 0x140875790
namespace f4m_140875790 {
void FUN_140871740();

void FUN_140875790(void)
{
    FUN_140871740();
    return;
}
}   // namespace f4m_140875790

// @f4 0x1408757a0
namespace f4m_1408757a0 {
void FUN_140871820();

void FUN_1408757a0(void)
{
    FUN_140871820();
    return;
}
}   // namespace f4m_1408757a0

// @f4 0x1408757b0
namespace f4m_1408757b0 {
void FUN_140871740();

void FUN_1408757b0(void)
{
    FUN_140871740();
    return;
}
}   // namespace f4m_1408757b0

// @f4 0x1408757c0
namespace f4m_1408757c0 {
void FUN_140871820();

void FUN_1408757c0(void)
{
    FUN_140871820();
    return;
}
}   // namespace f4m_1408757c0

// @f4 0x1408757d0
namespace f4m_1408757d0 {
uint32_t* FUN_141b10470(uint32_t* id, const char* name, void* unk1, void* unk2);  // looks the type name up

extern uint32_t DAT_145a59548;  // initialization flags of the cached id below (bit 0 once computed)
extern uint32_t DAT_145a59544;  // the cached type id

// src: reasoned name. An object with the part for this type at +0x208.
struct TypedPartOwner208 {
    char unk000[0x208];
    char part[1];  // 208
};

// src: STRING "CombatPathingSearchPolicyCharge" (the type name looked up once and cached); reasoned name for the rest. Returns the
// object's part for this type when the id asked for is this type's id, else null.
void* FUN_1408757d0(TypedPartOwner208* object, uint32_t id)
{
    uint32_t typeId;
    if (!(DAT_145a59548 & 1)) {
        DAT_145a59548 |= 1;
        typeId = 0;
        FUN_141b10470(&typeId, "CombatPathingSearchPolicyCharge", 0, 0);
        DAT_145a59544 = typeId;
    }
    if (DAT_145a59544 == id && object) {
        return object->part;
    }
    return 0;
}
}   // namespace f4m_1408757d0

// @f4 0x140875850
namespace f4m_140875850 {
uint32_t* FUN_141b10470(uint32_t* id, const char* name, void* unk1, void* unk2);  // looks the type name up

extern uint32_t DAT_145a59548;  // initialization flags of the cached id below (bit 0 once computed)
extern uint32_t DAT_145a59544;  // the cached type id

// src: reasoned name. An object with the part for this type at +0x208.
struct TypedPartOwner208 {
    char unk000[0x208];
    char part[1];  // 208
};

// src: STRING "CombatPathingSearchPolicyCharge" (the type name looked up once and cached); reasoned name for the rest. Returns the
// object's part for this type when the id asked for is this type's id, else null.
void* FUN_140875850(TypedPartOwner208* object, uint32_t id)
{
    uint32_t typeId;
    if (!(DAT_145a59548 & 1)) {
        DAT_145a59548 |= 1;
        typeId = 0;
        FUN_141b10470(&typeId, "CombatPathingSearchPolicyCharge", 0, 0);
        DAT_145a59544 = typeId;
    }
    if (DAT_145a59544 == id && object) {
        return object->part;
    }
    return 0;
}
}   // namespace f4m_140875850

// @f4 0x1408758d0
namespace f4m_1408758d0 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.

struct SearchPolicyObject
{
    uint8_t unknown000[0x1f8];
    uint8_t unknown1f8;
};

extern int DAT_145a59550;
extern int DAT_145a5954c;

void FUN_141b10470(int* policyIndex, const char* policyName, int defaultIndex, int searchFlags);

uint8_t* FUN_1408758d0(SearchPolicyObject* object, int searchPolicy)
{
    int flags = DAT_145a59550;
    int policy;
    if ((flags & 1) == 0)
    {
        int policyIndex = 0;
        DAT_145a59550 |= 1;
        FUN_141b10470(&policyIndex, "CombatPathingSearchPolicyWithdraw", 0, 0);
        DAT_145a5954c = policyIndex;
        policy = policyIndex;
    }
    else
    {
        policy = DAT_145a5954c;
    }
    if (policy == searchPolicy && object != NULL)
        return &object->unknown1f8;
    return NULL;
}
}   // namespace f4m_1408758d0

// @f4 0x140875950
namespace f4m_140875950 {
extern int DAT_145a5954c;
extern int DAT_145a59550;
void FUN_141b10470(void*, const char*, int, int);

void* FUN_140875950(void* apArg1, int apArg2)
{
    if ((DAT_145a59550 & 1) == 0)
    {
        DAT_145a59550 = DAT_145a59550 | 1;
        int result = 0;
        FUN_141b10470(&result, "CombatPathingSearchPolicyWithdraw", 0, 0);
        DAT_145a5954c = result;
    }
    if (DAT_145a5954c == apArg2 && apArg1 != nullptr)
    {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x1f8);
    }
    return nullptr;
}
}   // namespace f4m_140875950

// @f4 0x140875a80
namespace f4m_140875a80 {
extern int DAT_145a5c7b0;
extern unsigned char DAT_145a5c7a8[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc4ef0();

void* FUN_140875a80()
{
    if ((DAT_145a5c7b0 & 1) == 0)
    {
        DAT_145a5c7b0 = DAT_145a5c7b0 | 1;
        FUN_141b41d40(DAT_145a5c7a8, "CombatBehaviorTreeConditionalNode");
        FUN_142936bcc(FUN_142bc4ef0);
    }
    return DAT_145a5c7a8;
}
}   // namespace f4m_140875a80

// @f4 0x140875ae0
namespace f4m_140875ae0 {
extern int DAT_145a5c7a0;
extern unsigned char DAT_145a5c798[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc4f00();

void* FUN_140875ae0()
{
    if ((DAT_145a5c7a0 & 1) == 0)
    {
        DAT_145a5c7a0 = DAT_145a5c7a0 | 1;
        FUN_141b41d40(DAT_145a5c798, "CombatBehaviorTreeConditionalNode");
        FUN_142936bcc(FUN_142bc4f00);
    }
    return DAT_145a5c798;
}
}   // namespace f4m_140875ae0

// @f4 0x140875b40
namespace f4m_140875b40 {
extern int DAT_145a5c790;
extern unsigned char DAT_145a5c788[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc4f10();

void* FUN_140875b40()
{
    if ((DAT_145a5c790 & 1) == 0)
    {
        DAT_145a5c790 = DAT_145a5c790 | 1;
        FUN_141b41d40(DAT_145a5c788, "CombatBehaviorTreeConditionalNode");
        FUN_142936bcc(FUN_142bc4f10);
    }
    return DAT_145a5c788;
}
}   // namespace f4m_140875b40

// @f4 0x140875ba0
namespace f4m_140875ba0 {
extern int DAT_145a5c780;
extern unsigned char DAT_145a5c778[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc4f20();

void* FUN_140875ba0()
{
    if ((DAT_145a5c780 & 1) == 0)
    {
        DAT_145a5c780 = DAT_145a5c780 | 1;
        FUN_141b41d40(DAT_145a5c778, "CombatBehaviorTreeConditionalNode");
        FUN_142936bcc(FUN_142bc4f20);
    }
    return DAT_145a5c778;
}
}   // namespace f4m_140875ba0

// @f4 0x140875c00
namespace f4m_140875c00 {
extern int DAT_145a5c698;
extern unsigned char DAT_145a5c690[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc4f30();

void* FUN_140875c00()
{
    if ((DAT_145a5c698 & 1) == 0)
    {
        DAT_145a5c698 = DAT_145a5c698 | 1;
        FUN_141b41d40(DAT_145a5c690, "CombatBehaviorTreeNodeExecuteFunction");
        FUN_142936bcc(FUN_142bc4f30);
    }
    return DAT_145a5c690;
}
}   // namespace f4m_140875c00

// @f4 0x140875c60
namespace f4m_140875c60 {
struct FixedString
{
    const char* text;
};

extern FixedString DAT_145a5c650;
extern uint32_t DAT_145a5c658;
void FUN_141b41d40(FixedString* destination, const char* text);
int FUN_142936bcc(void (*cleanup)());
void FUN_142bc4f40();

FixedString* FUN_140875c60()
{
    if (!(DAT_145a5c658 & 1))
    {
        DAT_145a5c658 |= 1;
        FixedString* name = &DAT_145a5c650;
        FUN_141b41d40(name, "CombatBehaviorTreeNodeExecuteFunction");
        FUN_142936bcc(FUN_142bc4f40);
    }
    return &DAT_145a5c650;
}
}   // namespace f4m_140875c60

// @f4 0x140875cc0
namespace f4m_140875cc0 {
extern int DAT_145a5c738;
extern unsigned char DAT_145a5c730[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc4f50();

void* FUN_140875cc0()
{
    if ((DAT_145a5c738 & 1) == 0)
    {
        DAT_145a5c738 = DAT_145a5c738 | 1;
        FUN_141b41d40(DAT_145a5c730, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bc4f50);
    }
    return DAT_145a5c730;
}
}   // namespace f4m_140875cc0

// @f4 0x140875d20
namespace f4m_140875d20 {
extern int DAT_145a5c6d8;
extern unsigned char DAT_145a5c6d0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc4f60();

void* FUN_140875d20()
{
    if ((DAT_145a5c6d8 & 1) == 0)
    {
        DAT_145a5c6d8 = DAT_145a5c6d8 | 1;
        FUN_141b41d40(DAT_145a5c6d0, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bc4f60);
    }
    return DAT_145a5c6d0;
}
}   // namespace f4m_140875d20

// @f4 0x140875d80
namespace f4m_140875d80 {
extern int DAT_145a5c618;
extern unsigned char DAT_145a5c610[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc4f70();

void* FUN_140875d80()
{
    if ((DAT_145a5c618 & 1) == 0)
    {
        DAT_145a5c618 = DAT_145a5c618 | 1;
        FUN_141b41d40(DAT_145a5c610, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bc4f70);
    }
    return DAT_145a5c610;
}
}   // namespace f4m_140875d80

// @f4 0x140875de0
namespace f4m_140875de0 {
struct NodeName
{
    const char* text;
};

extern NodeName DAT_145a5c670;
extern uint32_t DAT_145a5c678;

void FUN_141b41d40(NodeName* name, const char* text);
int FUN_142936bcc(void (*cleanup)());
void DAT_142bc4f80();

NodeName* FUN_140875de0()
{
    if (!(DAT_145a5c678 & 1))
    {
        DAT_145a5c678 |= 1;
        NodeName* name = &DAT_145a5c670;
        FUN_141b41d40(name, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(DAT_142bc4f80);
    }
    return &DAT_145a5c670;
}
}   // namespace f4m_140875de0

// @f4 0x140875e40
namespace f4m_140875e40 {
extern int DAT_145a5c6f8;
extern unsigned char DAT_145a5c6f0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc4f90();

void* FUN_140875e40()
{
    if ((DAT_145a5c6f8 & 1) == 0)
    {
        DAT_145a5c6f8 = DAT_145a5c6f8 | 1;
        FUN_141b41d40(DAT_145a5c6f0, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bc4f90);
    }
    return DAT_145a5c6f0;
}
}   // namespace f4m_140875e40

// @f4 0x140875ea0
namespace f4m_140875ea0 {
extern int DAT_145a5c638;
extern unsigned char DAT_145a5c630[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc4fa0();

void* FUN_140875ea0()
{
    if ((DAT_145a5c638 & 1) == 0)
    {
        DAT_145a5c638 = DAT_145a5c638 | 1;
        FUN_141b41d40(DAT_145a5c630, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bc4fa0);
    }
    return DAT_145a5c630;
}
}   // namespace f4m_140875ea0

// @f4 0x140875f00
namespace f4m_140875f00 {
extern int DAT_145a5c768;
extern unsigned char DAT_145a5c760[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc4fb0();

void* FUN_140875f00()
{
    if ((DAT_145a5c768 & 1) == 0)
    {
        DAT_145a5c768 = DAT_145a5c768 | 1;
        FUN_141b41d40(DAT_145a5c760, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bc4fb0);
    }
    return DAT_145a5c760;
}
}   // namespace f4m_140875f00

// @f4 0x140875f60
namespace f4m_140875f60 {
class BSFixedString {
public:
    BSFixedString(const char* string) throw();

    const char* data;
};

int FUN_142936bcc(void (*handler)()) throw();
void FUN_142bc4fc0();

extern BSFixedString DAT_145a5c6a0;
extern uint32_t DAT_145a5c6a8;

// Returns the shared "CombatBehaviorTreeNodeObject" fixed string, creating it and registering its exit-time destructor on first use.
BSFixedString* FUN_140875f60()
{
    if (!(DAT_145a5c6a8 & 1)) {
        DAT_145a5c6a8 |= 1;
        new (&DAT_145a5c6a0) BSFixedString("CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bc4fc0);
    }
    return &DAT_145a5c6a0;
}
}   // namespace f4m_140875f60

// @f4 0x140875fc0
namespace f4m_140875fc0 {
extern int DAT_145a5c758;
extern unsigned char DAT_145a5c750[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc4fd0();

void* FUN_140875fc0()
{
    if ((DAT_145a5c758 & 1) == 0)
    {
        DAT_145a5c758 = DAT_145a5c758 | 1;
        FUN_141b41d40(DAT_145a5c750, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bc4fd0);
    }
    return DAT_145a5c750;
}
}   // namespace f4m_140875fc0
