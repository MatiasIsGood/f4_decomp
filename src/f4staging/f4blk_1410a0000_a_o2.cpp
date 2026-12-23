// src/f4staging/f4blk_1410a0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"
#include <new>

// @f4 0x1410aa020
namespace f4m_1410aa020 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1410aa020(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1410aa020

// @f4 0x1410aa0a0
namespace f4m_1410aa0a0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1410aa0a0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1410aa0a0

// @f4 0x1410aa130
namespace f4m_1410aa130 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1410aa130 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1410aa130 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1410aa130* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry1410aa130* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_1410aa130(void* context, Entry1410aa130** item)
{
    EntryManager1410aa130* manager = DAT_1438ccfd0;
    Entry1410aa130* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1410aa130

// @f4 0x1410aa180
namespace f4m_1410aa180 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1410aa180(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1410aa180

// @f4 0x1410aa200
namespace f4m_1410aa200 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1410aa200(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1410aa200

// @f4 0x1410aa220
namespace f4m_1410aa220 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_1410aa220(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1410aa220

// @f4 0x1410aa250
namespace f4m_1410aa250 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1410aa250(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1410aa250

// @f4 0x1410aa2a0
namespace f4m_1410aa2a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1410aa2a0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1410aa2a0

// @f4 0x1410aa340
namespace f4m_1410aa340 {
struct Rec_1410aa340 { char b[0xa0]; };

Rec_1410aa340* FUN_1410aa340(Rec_1410aa340* dst, const Rec_1410aa340* src) {
    memcpy_s(dst, 0xa0, src, 0x44);
    return dst;
}
}   // namespace f4m_1410aa340

// @f4 0x1410aa370
namespace f4m_1410aa370 {
uint64_t FUN_1410aa370(uint64_t arg1, uint64_t arg2)
{
    static_cast<uint32_t>(memcpy_s(reinterpret_cast<void*>(arg1), static_cast<size_t>(static_cast<uint32_t>(static_cast<uint64_t>(0x48) + 0x58)), reinterpret_cast<const void*>(arg2), static_cast<size_t>(0x48)));
    return arg1;
}
}   // namespace f4m_1410aa370

// @f4 0x1410aa3a0
namespace f4m_1410aa3a0 {
struct RefObj_1410aa3a0 {
    virtual ~RefObj_1410aa3a0();
    virtual void DeleteThis();
    volatile long refCount;
};

struct NiPtr_1410aa3a0 {
    RefObj_1410aa3a0* ptr;

    __forceinline ~NiPtr_1410aa3a0() {
        RefObj_1410aa3a0* p = ptr;
        if (p) {
            long c = _InterlockedDecrement(&p->refCount);
            if (c == 0) {
                p->DeleteThis();
            }
        }
    }

    __forceinline NiPtr_1410aa3a0& operator=(const NiPtr_1410aa3a0& o) {
        RefObj_1410aa3a0* old = ptr;
        RefObj_1410aa3a0* np = o.ptr;
        if (old != np) {
            if (np) {
                _InterlockedIncrement(&np->refCount);
            }
            ptr = np;
            if (old) {
                long c = _InterlockedDecrement(&old->refCount);
                if (c == 0) {
                    old->DeleteThis();
                }
            }
        }
        return *this;
    }
};

struct ScatterEntry_1410aa3a0 {
    uint32_t key;
    NiPtr_1410aa3a0 value;
    ScatterEntry_1410aa3a0* next;

    __forceinline ~ScatterEntry_1410aa3a0() {
        next = 0;
    }
};

struct ExtractFunctor_1410aa3a0 {
    NiPtr_1410aa3a0* outValue;
};

struct ScatterTable_1410aa3a0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1410aa3a0* sentinel;

    bool ConditionalRemoveAt(ScatterEntry_1410aa3a0* entries, uint32_t hash, const uint32_t* key, ExtractFunctor_1410aa3a0* pred);
};

// src: PC_PDB_2019 0x1410aa3a0
bool ScatterTable_1410aa3a0::ConditionalRemoveAt(ScatterEntry_1410aa3a0* entries, uint32_t hash, const uint32_t* key, ExtractFunctor_1410aa3a0* pred) {
    bool removed = false;
    if (entries) {
        ScatterEntry_1410aa3a0* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            ScatterEntry_1410aa3a0* prev = 0;
            do {
                if (cur->key == *key) {
                    *pred->outValue = cur->value;
                    ScatterEntry_1410aa3a0* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->~ScatterEntry_1410aa3a0();
                    } else {
                        cur->~ScatterEntry_1410aa3a0();
                        memcpy_s(cur, sizeof(ScatterEntry_1410aa3a0), next, sizeof(ScatterEntry_1410aa3a0));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_1410aa3a0

// @f4 0x1410aa530
namespace f4m_1410aa530 {
extern "C" uint32_t DAT_145a5cff4;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(const NiPoint3& r) : x(r.x), y(r.y), z(r.z) {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    float SqrLength() const {
        return x * x + y * y + z * z;
    }
};

namespace CombatMathUtilities {

class Shape {
public:
    uint16_t usUnk00;
    uint8_t ucType;
    union {
        char cFlags;
        struct {
            bool bFlag0 : 1;
            bool bMoved : 1;
        };
    };

    Shape() {}
    explicit Shape(uint32_t a_type) : usUnk00(0), ucType(static_cast<uint8_t>(a_type)), cFlags(0) {}
};

template <class Derived>
class ShapeT : public Shape {
public:
    ShapeT() {}
    explicit ShapeT(uint32_t a_type) : Shape(a_type) {}
};

class Sphere : public ShapeT<Sphere> {
public:
    NiPoint3 Center;
    float fRadius;
};

class Capsule : public ShapeT<Capsule> {
public:
    NiPoint3 P1;
    NiPoint3 P2;
    float fRadius;
    float fLength;
};

class Cone : public ShapeT<Cone> {
public:
    NiPoint3 Apex;
    NiPoint3 Axis;
    float fAngleCos;
    float fAngleSin;
    float fLength;
};

template <class T>
class SweptShape : public ShapeT<SweptShape<T> > {
public:
    T mShape;
    NiPoint3 Translation;

    SweptShape(const T& arShape, const NiPoint3& arTrans, bool abMoved)
        : ShapeT<SweptShape<T> >(DAT_145a5cff4), mShape(arShape), Translation(arTrans) {
        this->bMoved = abMoved;
    }
};

class GenericShape {
public:
    uint8_t data[0xa0];

    template <class T>
    explicit GenericShape(const T& arShape) {
        memcpy_s(data, sizeof(data), &arShape, sizeof(T));
    }
};

template <class T>
GenericShape CreateGenericMovingShape(const T& arShape, const NiPoint3& arTranslation);

// src: PC_PDB_2019 0x1410aa530
template <>
GenericShape CreateGenericMovingShape<SweptShape<Capsule>>(
    const SweptShape<Capsule>& arShape,
    const NiPoint3& arTranslation) {
    return (arTranslation.SqrLength() > 1e-4f)
        ? GenericShape(SweptShape<SweptShape<Capsule>>(arShape, arTranslation, true))
        : GenericShape(arShape);
}

}  // namespace CombatMathUtilities
}   // namespace f4m_1410aa530

// @f4 0x1410aa710
namespace f4m_1410aa710 {
extern "C" uint32_t DAT_145a5cff8;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(const NiPoint3& r) : x(r.x), y(r.y), z(r.z) {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    float SqrLength() const {
        return x * x + y * y + z * z;
    }
};

namespace CombatMathUtilities {

class Shape {
public:
    uint16_t usUnk00;
    uint8_t ucType;
    union {
        char cFlags;
        struct {
            bool bFlag0 : 1;
            bool bMoved : 1;
        };
    };

    Shape() {}
    explicit Shape(uint32_t a_type) : usUnk00(0), ucType(static_cast<uint8_t>(a_type)), cFlags(0) {}
};

template <class Derived>
class ShapeT : public Shape {
public:
    ShapeT() {}
    explicit ShapeT(uint32_t a_type) : Shape(a_type) {}
};

class Sphere : public ShapeT<Sphere> {
public:
    NiPoint3 Center;
    float fRadius;
};

class Capsule : public ShapeT<Capsule> {
public:
    NiPoint3 P1;
    NiPoint3 P2;
    float fRadius;
    float fLength;
};

class Cone : public ShapeT<Cone> {
public:
    NiPoint3 Apex;
    NiPoint3 Axis;
    float fAngleCos;
    float fAngleSin;
    float fLength;
};

template <class T>
class SweptShape : public ShapeT<SweptShape<T> > {
public:
    T mShape;
    NiPoint3 Translation;

    SweptShape(const T& arShape, const NiPoint3& arTrans, bool abMoved)
        : ShapeT<SweptShape<T> >(DAT_145a5cff8), mShape(arShape), Translation(arTrans) {
        this->bMoved = abMoved;
    }
};

class GenericShape {
public:
    uint8_t data[0xa0];

    template <class T>
    explicit GenericShape(const T& arShape) {
        memcpy_s(data, sizeof(data), &arShape, sizeof(T));
    }
};

template <class T>
GenericShape CreateGenericMovingShape(const T& arShape, const NiPoint3& arTranslation);

// src: PC_PDB_2019 0x1410aa710
template <>
GenericShape CreateGenericMovingShape<SweptShape<Cone>>(
    const SweptShape<Cone>& arShape,
    const NiPoint3& arTranslation) {
    return (arTranslation.SqrLength() > 1e-4f)
        ? GenericShape(SweptShape<SweptShape<Cone>>(arShape, arTranslation, true))
        : GenericShape(arShape);
}

}  // namespace CombatMathUtilities
}   // namespace f4m_1410aa710

// @f4 0x1410aa900
namespace f4m_1410aa900 {
extern "C" uint32_t DAT_145a5cfdc;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(const NiPoint3& r) : x(r.x), y(r.y), z(r.z) {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    float SqrLength() const {
        return x * x + y * y + z * z;
    }
};

namespace CombatMathUtilities {

class Shape {
public:
    uint16_t usUnk00;
    uint8_t ucType;
    union {
        char cFlags;
        struct {
            bool bFlag0 : 1;
            bool bMoved : 1;
        };
    };

    Shape() {}
    explicit Shape(uint32_t a_type) : usUnk00(0), ucType(static_cast<uint8_t>(a_type)), cFlags(0) {}
};

template <class Derived>
class ShapeT : public Shape {
public:
    ShapeT() {}
    explicit ShapeT(uint32_t a_type) : Shape(a_type) {}
};

class Sphere : public ShapeT<Sphere> {
public:
    NiPoint3 Center;
    float fRadius;
};

class Capsule : public ShapeT<Capsule> {
public:
    NiPoint3 P1;
    NiPoint3 P2;
    float fRadius;
    float fLength;
};

class Cone : public ShapeT<Cone> {
public:
    NiPoint3 Apex;
    NiPoint3 Axis;
    float fAngleCos;
    float fAngleSin;
    float fLength;
};

template <class T>
class SweptShape : public ShapeT<SweptShape<T> > {
public:
    T mShape;
    NiPoint3 Translation;

    SweptShape(const T& arShape, const NiPoint3& arTrans, bool abMoved)
        : ShapeT<SweptShape<T> >(DAT_145a5cfdc), mShape(arShape), Translation(arTrans) {
        this->bMoved = abMoved;
    }
};

class GenericShape {
public:
    uint8_t data[0xa0];

    template <class T>
    explicit GenericShape(const T& arShape) {
        memcpy_s(data, sizeof(data), &arShape, sizeof(T));
    }
};

template <class T>
GenericShape CreateGenericMovingShape(const T& arShape, const NiPoint3& arTranslation);

// src: PC_PDB_2019 0x1410aa900
template <>
GenericShape CreateGenericMovingShape<Capsule>(
    const Capsule& arShape,
    const NiPoint3& arTranslation) {
    return (arTranslation.SqrLength() > 1e-4f)
        ? GenericShape(SweptShape<Capsule>(arShape, arTranslation, true))
        : GenericShape(arShape);
}

}  // namespace CombatMathUtilities
}   // namespace f4m_1410aa900

// @f4 0x1410aaac0
namespace f4m_1410aaac0 {
extern "C" uint32_t DAT_145a5cfc4;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(const NiPoint3& r) : x(r.x), y(r.y), z(r.z) {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    float SqrLength() const {
        return x * x + y * y + z * z;
    }
};

namespace CombatMathUtilities {

class Shape {
public:
    uint16_t usUnk00;
    uint8_t ucType;
    union {
        char cFlags;
        struct {
            bool bFlag0 : 1;
            bool bMoved : 1;
        };
    };

    Shape() {}
    explicit Shape(uint32_t a_type) : usUnk00(0), ucType(static_cast<uint8_t>(a_type)), cFlags(0) {}
};

template <class Derived>
class ShapeT : public Shape {
public:
    ShapeT() {}
    explicit ShapeT(uint32_t a_type) : Shape(a_type) {}
};

class Sphere : public ShapeT<Sphere> {
public:
    NiPoint3 Center;
    float fRadius;
};

class Capsule : public ShapeT<Capsule> {
public:
    NiPoint3 P1;
    NiPoint3 P2;
    float fRadius;
    float fLength;
};

class Cone : public ShapeT<Cone> {
public:
    NiPoint3 Apex;
    NiPoint3 Axis;
    float fAngleCos;
    float fAngleSin;
    float fLength;
};

template <class T>
class SweptShape : public ShapeT<SweptShape<T> > {
public:
    T mShape;
    NiPoint3 Translation;

    SweptShape(const T& arShape, const NiPoint3& arTrans, bool abMoved)
        : ShapeT<SweptShape<T> >(DAT_145a5cfc4), mShape(arShape), Translation(arTrans) {
        this->bMoved = abMoved;
    }
};

class GenericShape {
public:
    uint8_t data[0xa0];

    template <class T>
    explicit GenericShape(const T& arShape) {
        memcpy_s(data, sizeof(data), &arShape, sizeof(T));
    }
};

template <class T>
GenericShape CreateGenericMovingShape(const T& arShape, const NiPoint3& arTranslation);

// src: PC_PDB_2019 0x1410aaac0
template <>
GenericShape CreateGenericMovingShape<Cone>(
    const Cone& arShape,
    const NiPoint3& arTranslation) {
    return (arTranslation.SqrLength() > 1e-4f)
        ? GenericShape(SweptShape<Cone>(arShape, arTranslation, true))
        : GenericShape(arShape);
}

}  // namespace CombatMathUtilities
}   // namespace f4m_1410aaac0

// @f4 0x1410aac80
namespace f4m_1410aac80 {
extern "C" uint32_t DAT_145a5cfbc;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(const NiPoint3& r) : x(r.x), y(r.y), z(r.z) {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    float SqrLength() const {
        return x * x + y * y + z * z;
    }
};

namespace CombatMathUtilities {

class Shape {
public:
    uint16_t usUnk00;
    uint8_t ucType;
    union {
        char cFlags;
        struct {
            bool bFlag0 : 1;
            bool bMoved : 1;
        };
    };

    Shape() {}
    explicit Shape(uint32_t a_type) : usUnk00(0), ucType(static_cast<uint8_t>(a_type)), cFlags(0) {}
};

template <class Derived>
class ShapeT : public Shape {
public:
    ShapeT() {}
    explicit ShapeT(uint32_t a_type) : Shape(a_type) {}
};

class Sphere : public ShapeT<Sphere> {
public:
    NiPoint3 Center;
    float fRadius;
};

class Capsule : public ShapeT<Capsule> {
public:
    NiPoint3 P1;
    NiPoint3 P2;
    float fRadius;
    float fLength;
};

class Cone : public ShapeT<Cone> {
public:
    NiPoint3 Apex;
    NiPoint3 Axis;
    float fAngleCos;
    float fAngleSin;
    float fLength;
};

template <class T>
class SweptShape : public ShapeT<SweptShape<T> > {
public:
    T mShape;
    NiPoint3 Translation;

    SweptShape(const T& arShape, const NiPoint3& arTrans, bool abMoved)
        : ShapeT<SweptShape<T> >(DAT_145a5cfbc), mShape(arShape), Translation(arTrans) {
        this->bMoved = abMoved;
    }
};

class GenericShape {
public:
    uint8_t data[0xa0];

    template <class T>
    explicit GenericShape(const T& arShape) {
        memcpy_s(data, sizeof(data), &arShape, sizeof(T));
    }
};

template <class T>
GenericShape CreateGenericMovingShape(const T& arShape, const NiPoint3& arTranslation);

// src: PC_PDB_2019 0x1410aac80
template <>
GenericShape CreateGenericMovingShape<Sphere>(
    const Sphere& arShape,
    const NiPoint3& arTranslation) {
    return (arTranslation.SqrLength() > 1e-4f)
        ? GenericShape(SweptShape<Sphere>(arShape, arTranslation, true))
        : GenericShape(arShape);
}

}  // namespace CombatMathUtilities
}   // namespace f4m_1410aac80

// @f4 0x1410aae10
namespace f4m_1410aae10 {
void FUN_1410aae30(void* apA, void* apB, void* apC, void* apOut);

void FUN_1410aae10(void* apA, void* apB, void* apC)
{
	char acBuffer[8];
	FUN_1410aae30(apA, apB, apC, acBuffer);
}
}   // namespace f4m_1410aae10

// @f4 0x1410aaf50
namespace f4m_1410aaf50 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A pointer that holds a reference on its object.  src: RTTI (NiPointer); layout src: reasoned
template <class T>
class NiPointer {
public:
    operator T*() const { return ptr; }

    T* ptr;
};

// The buffer a save game is written to.  src: modding community (Buffout 4 PDB, name)
class BGSSaveGameBuffer {
public:
    // BGSSaveGameBuffer::SaveFormID  // src: modding community (Buffout 4 PDB)
    void FUN_140d09a20(uint32_t formID, uint32_t flags);
};

// A combat object that can be saved.  src: modding community (Buffout 4 PDB, name)
class CombatObject {
};

// A threat known to a combat group.  src: modding community (Buffout 4 PDB, name)
class CombatThreat : public CombatObject {
};

// The save and load of combat objects.  src: modding community (Buffout 4 PDB, name)
struct CombatObjectSaver {
    // CombatObjectT<CombatObject,CombatObjectSaveLoadManager,BGSSaveGameBuffer,BGSLoadGameBuffer>::Save  // src: modding community (Buffout 4 PDB)
    static void FUN_14108bbf0(BGSSaveGameBuffer* buffer, CombatObject* object);
};

// A hash table: ids to combat threats.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class ThreatTable {
public:
    struct Entry {
        uint32_t key;
        NiPointer<CombatThreat> value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_382bbbf87f95e89384b6439a3acf70c8_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void FUN_1410aaf50(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_382bbbf87f95e89384b6439a3acf70c8_: saves each threat with its id (its type has no name in C++).
struct SaveThreats {
    BGSSaveGameBuffer*& buffer;

    BSContainer::ForEachResult operator()(uint32_t& id, NiPointer<CombatThreat>& threat)
    {
        buffer->FUN_140d09a20(id, 0);
        CombatObjectSaver::FUN_14108bbf0(buffer, threat);
        return BSContainer::kContinue;
    }
};

// Calls the functor on each used entry until it says to stop.
template <>
void ThreatTable::FUN_1410aaf50<SaveThreats>(SaveThreats& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_1410aaf50
