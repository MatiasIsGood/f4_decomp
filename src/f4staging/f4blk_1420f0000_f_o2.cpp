// src/f4staging/f4blk_1420f0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1420ff050
namespace f4m_1420ff050 {
struct Base {
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void a3();
    virtual void a4();
    virtual void a5();
    virtual void a6();
    virtual void a7();
    virtual void a8();
    virtual void a9();
    virtual void a10();
    virtual void a11();
    virtual void a12();
    virtual void a13();
    virtual void a14();
    virtual void a15();
    virtual void a16();
    virtual void a17();
    virtual void a18();
    virtual void a19();
    virtual void a20();
    virtual void a21();
    virtual void a22();
    virtual void a23();
    virtual void a24();
    virtual void a25();
    virtual void a26();
    virtual void a27();
    virtual void a28();
    virtual void a29();
    virtual void a30();
    virtual void a31();
    virtual void a32();
    virtual void a33();
    virtual void a34();
    virtual void a35();
    virtual void a36();
    virtual void a37();
    virtual void a38();
    virtual void a39();
    virtual void a40();
    virtual void a41();
    virtual void a42();
    virtual void a43();
    virtual void a44();
    virtual void a45();
    virtual void a46();
    virtual void target();
};
struct Obj {
    char m_pad[0x18];
    Base* m_obj;
};

void FUN_1420ff050(Obj* self) { self->m_obj->target(); }
}   // namespace f4m_1420ff050

// @f4 0x1420ff120
namespace f4m_1420ff120 {
class Target_1420ff120
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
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
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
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
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Invoke();      // 0x180
};

class Forwarder_1420ff120
{
public:
    void FUN_1420ff120();

    char pad00[0x18];
    Target_1420ff120* target;   // 0x18
};

// Forwards to the target's slot-48 function.
void Forwarder_1420ff120::FUN_1420ff120()
{
    target->Invoke();
}
}   // namespace f4m_1420ff120

// @f4 0x1420ff480
namespace f4m_1420ff480 {
class FUN_1420ff480_Target
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk01A();
    virtual void Unk01B();
    virtual void Unk01C();
    virtual void Unk01D();
    virtual void Unk01E();
    virtual void Unk01F();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk02A();
    virtual void Unk02B();
    virtual void Unk02C();
    virtual void Unk02D();    virtual void* Handle(void* a, void* b, void* c, void* d); // 0x170
};

// Reasoned: forwards to the object at 0x18.
struct FUN_1420ff480_Forwarder
{
    void* FUN_1420ff480(void* a, void* b, void* c, void* d);

    uint8_t         unk00[0x18];
    FUN_1420ff480_Target* target; // 0x18
};

void* FUN_1420ff480_Forwarder::FUN_1420ff480(void* a, void* b, void* c, void* d)
{
    return target->Handle(a, b, c, d);
}
}   // namespace f4m_1420ff480

// @f4 0x1420ff490
namespace f4m_1420ff490 {
struct Base {
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void a3();
    virtual void a4();
    virtual void a5();
    virtual void a6();
    virtual void a7();
    virtual void a8();
    virtual void a9();
    virtual void a10();
    virtual void a11();
    virtual void a12();
    virtual void a13();
    virtual void a14();
    virtual void a15();
    virtual void a16();
    virtual void a17();
    virtual void a18();
    virtual void a19();
    virtual void a20();
    virtual void a21();
    virtual void a22();
    virtual void a23();
    virtual void a24();
    virtual void a25();
    virtual void a26();
    virtual void a27();
    virtual void a28();
    virtual void a29();
    virtual void a30();
    virtual void a31();
    virtual void a32();
    virtual void a33();
    virtual void a34();
    virtual void a35();
    virtual void a36();
    virtual void a37();
    virtual void a38();
    virtual void a39();
    virtual void a40();
    virtual void a41();
    virtual void a42();
    virtual void a43();
    virtual void target();
};
struct Obj {
    char m_pad[0x18];
    Base* m_obj;
};

void FUN_1420ff490(Obj* self) { self->m_obj->target(); }
}   // namespace f4m_1420ff490

// @f4 0x1420ff4a0
namespace f4m_1420ff4a0 {
struct Base {
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void a3();
    virtual void a4();
    virtual void a5();
    virtual void a6();
    virtual void a7();
    virtual void a8();
    virtual void a9();
    virtual void a10();
    virtual void a11();
    virtual void a12();
    virtual void a13();
    virtual void a14();
    virtual void a15();
    virtual void a16();
    virtual void a17();
    virtual void a18();
    virtual void a19();
    virtual void a20();
    virtual void a21();
    virtual void a22();
    virtual void a23();
    virtual void a24();
    virtual void a25();
    virtual void a26();
    virtual void a27();
    virtual void a28();
    virtual void a29();
    virtual void a30();
    virtual void a31();
    virtual void a32();
    virtual void a33();
    virtual void a34();
    virtual void a35();
    virtual void a36();
    virtual void a37();
    virtual void a38();
    virtual void a39();
    virtual void a40();
    virtual void a41();
    virtual void a42();
    virtual void a43();
    virtual void a44();
    virtual void target();
};
struct Obj {
    char m_pad[0x18];
    Base* m_obj;
};

void FUN_1420ff4a0(Obj* self) { self->m_obj->target(); }
}   // namespace f4m_1420ff4a0

// @f4 0x1420ff4b0
namespace f4m_1420ff4b0 {
struct Vector3
{
    // Sets this vector to the cross product left x right.
    void FUN_1420ff4b0(const Vector3& left, const Vector3& right);

    float x;
    float y;
    float z;
};

void Vector3::FUN_1420ff4b0(const Vector3& left, const Vector3& right)
{
    x = left.y * right.z - left.z * right.y;
    y = left.z * right.x - left.x * right.z;
    z = left.x * right.y - left.y * right.x;
}
}   // namespace f4m_1420ff4b0

// @f4 0x1420ff510
namespace f4m_1420ff510 {
// Counts how many objects have been deleted through this entry point.
// src: reasoned name
extern "C" int32_t DAT_14657d410;

// The object being destroyed; its first vtable slot is the deleting destructor.
// src: reasoned name
struct CountedObject {
    void** vtable;   // +0x00
};

// Bumps the deletion counter and runs the object's deleting destructor.
// src: reasoned name
void FUN_1420ff510(CountedObject* self)
{
    ++DAT_14657d410;
    reinterpret_cast<void(__fastcall*)(CountedObject*, int)>(self->vtable[0])(self, 0);
}
}   // namespace f4m_1420ff510

// @f4 0x1420ff520
namespace f4m_1420ff520 {
class Object;

class Object
{

public:
	virtual void V0(unsigned int);
};

extern unsigned int DAT_14657d410;

void FUN_1420ff520(Object* apThis)
{
	++DAT_14657d410;
	apThis->V0(0);
}
}   // namespace f4m_1420ff520

// @f4 0x1420ff530
namespace f4m_1420ff530 {
// Does nothing (an empty override or callback).
void FUN_1420ff530()
{
}
}   // namespace f4m_1420ff530

// @f4 0x1420ff540
namespace f4m_1420ff540 {
extern "C" {
    void FUN_142128e20(void* param);
}

void FUN_1420ff540(void* param) {
    void* sub_ptr = *(void**)((uint8_t*)param + 0x8);
    if (sub_ptr != nullptr) {
        FUN_142128e20(sub_ptr);
    }
    void* first_ptr = *reinterpret_cast<void**>(param);
    if (first_ptr != nullptr) {
        FUN_142128e20(first_ptr);
    }
}
}   // namespace f4m_1420ff540

// @f4 0x1420ff570
namespace f4m_1420ff570 {
extern "C" void FUN_14210ecb0(void* ptr);
extern "C" void FUN_142141350(void* ptr);

struct FUN_1420ff570_Struct {
    void* unk00;
    void* unk08;
    void* unk10;
};

extern "C" void FUN_1420ff570(FUN_1420ff570_Struct* self)
{
    if (self->unk10 != nullptr) {
        FUN_14210ecb0(self->unk10);
    }
    if (self->unk08 != nullptr) {
        FUN_14210ecb0(self->unk08);
    }
    void* p = self->unk00;
    if (p != nullptr) {
        if (--*reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(p) + 8) == 0) {
            FUN_142141350(p);
        }
    }
}
}   // namespace f4m_1420ff570

// @f4 0x1420ff640
namespace f4m_1420ff640 {
// src: Scaleform SDK (Alg::DestructArray shape): destroys count 32-byte entries from the last to the first; each
// entry releases its two Ptr members (Release = FUN_14210ecb0) and its counted owner (64-bit count at +8, freed by
// FUN_142141350 on the last release). Entry type name unknown.

struct Object1420ff640
{
    void FUN_14210ecb0() throw();   // Release
};

struct Owner1420ff640
{
    void Release() throw()
    {
        if (--RefCount == 0)
            FUN_142141350();
    }
    void FUN_142141350() throw();

    void* vtable;        // 00
    int64_t RefCount;    // 08
};

template <class T>
struct Ptr1420ff640
{
    ~Ptr1420ff640() throw()
    {
        if (pObject)
            pObject->FUN_14210ecb0();
    }

    T* pObject;
};

struct OwnerPtr1420ff640
{
    ~OwnerPtr1420ff640() throw()
    {
        if (pObject)
            pObject->Release();
    }

    Owner1420ff640* pObject;
};

struct Entry1420ff640
{
    OwnerPtr1420ff640 owner;           // 00
    Ptr1420ff640<Object1420ff640> first;    // 08
    Ptr1420ff640<Object1420ff640> second;   // 10
    void* unk18;                       // 18
};

void DestructEntries1420ff640(Entry1420ff640* pobj, size_t count)
{
    pobj += count - 1;
    for (size_t i = 0; i < count; ++i, --pobj)
        pobj->~Entry1420ff640();
}
}   // namespace f4m_1420ff640

// @f4 0x1420ff6b0
namespace f4m_1420ff6b0 {
extern "C" void FUN_142128e20(void* ptr);

extern "C" void FUN_1420ff6b0(void* base, uint64_t count)
{
    if (count == 0) {
        return;
    }
    uint8_t* p = reinterpret_cast<uint8_t*>(base) - 8 + (count << 4);
    do {
        void* ptr = *reinterpret_cast<void**>(p);
        if (ptr != nullptr) {
            FUN_142128e20(ptr);
        }
        p -= 0x10;
    } while (--count);
}
}   // namespace f4m_1420ff6b0

// @f4 0x1420ff700
namespace f4m_1420ff700 {
void FUN_14210ec90(void* p) throw();

void FUN_1420ff700(void** items, uint64_t count)
{
    uint64_t i = count;
    void** p = items + (count - 1);
    while (i != 0)
    {
        if (*p)
            FUN_14210ec90(*p);
        --p;
        --i;
    }
}
}   // namespace f4m_1420ff700

// @f4 0x1420ff750
namespace f4m_1420ff750 {
class MemoryHeap {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void Free(void* pointer);
};

extern MemoryHeap* DAT_146577eb0;

struct RefCounted {
    int32_t refCount;
};

__forceinline void Release(RefCounted* object) {
    if (object && --object->refCount == 0) {
        DAT_146577eb0->Free(object);
    }
}

// Releases count references, last to first.
void FUN_1420ff750(RefCounted** objects, size_t count) {
    RefCounted** current = objects + count - 1;
    while (count) {
        Release(*current);
        --current;
        --count;
    }
}
}   // namespace f4m_1420ff750

// @f4 0x1420ff830
namespace f4m_1420ff830 {
void FUN_1420ff850(void*, void*);

void* FUN_1420ff830(void* apArg1, void* apArg2)
{
    FUN_1420ff850(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_1420ff830

// @f4 0x1420ff850
namespace f4m_1420ff850 {
// src: PC_PDB_2019 0x1420ff850 (function name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts, template arguments)
namespace Scaleform
{
    namespace Alg
    {
        // src: PDB 1.10.155 (function names and parameters)
        template <class Operand>
        inline const Operand Min(const Operand a, const Operand b)
        {
            return (a < b) ? a : b;
        }

        template <class Operand>
        inline const Operand Max(const Operand a, const Operand b)
        {
            return (b < a) ? a : b;
        }
    }

    namespace Render
    {
        // src: PDB 1.10.155 (members, constructors, SetPoint, assignment and their parameters)
        template <class Element>
        class Point
        {
        public:
            Point() {}
            Point(Element x2, Element y2) { SetPoint(x2, y2); }
            Point(const Point& pt) { SetPoint(pt); }

            void SetPoint(Element x2, Element y2)
            {
                x = x2;
                y = y2;
            }

            void SetPoint(const Point& pt) { SetPoint(pt.x, pt.y); }

            const Point& operator=(const Point& pt)
            {
                SetPoint(pt);
                return *this;
            }

            Element x;
            Element y;
        };

        // src: PDB 1.10.155 (members)
        template <class Element>
        class RectData
        {
        public:
            Element x1;
            Element y1;
            Element x2;
            Element y2;
        };

        // src: PDB 1.10.155 (base, methods and their parameters)
        template <class Element>
        class Rect : public RectData<Element>
        {
        public:
            void SetRect(Element l, Element t, Element r, Element b)
            {
                this->x1 = l;
                this->y1 = t;
                this->x2 = r;
                this->y2 = b;
            }

            void SetRect(const Point<Element>& tl, const Point<Element>& bottomRight)
            {
                SetRect(tl.x, tl.y, bottomRight.x, bottomRight.y);
            }

            Point<Element> TopLeft() const { return Point<Element>(this->x1, this->y1); }
            Point<Element> TopRight() const { return Point<Element>(this->x2, this->y1); }
            Point<Element> BottomLeft() const { return Point<Element>(this->x1, this->y2); }
            Point<Element> BottomRight() const { return Point<Element>(this->x2, this->y2); }

            Rect& ExpandToPoint(const Point<Element>& pt) { return ExpandToPoint(pt.x, pt.y); }

            Rect& ExpandToPoint(Element x, Element y)
            {
                this->x1 = Alg::Min<Element>(this->x1, x);
                this->y1 = Alg::Min<Element>(this->y1, y);
                this->x2 = Alg::Max<Element>(this->x2, x);
                this->y2 = Alg::Max<Element>(this->y2, y);
                return *this;
            }
        };

        // src: PDB 1.10.155 (member)
        template <class Element>
        class Matrix3x4Data
        {
        public:
            Element M[3][4];
        };

        // src: PDB 1.10.155 (base, methods and their parameters)
        template <class Element>
        class Matrix3x4 : public Matrix3x4Data<Element>
        {
        public:
            void Transform(Point<Element>* result, const Point<Element>& p) const { *result = Transform(p); }

            // a point of the plane z = 1
            Point<Element> Transform(const Point<Element>& p) const
            {
                Element z = 1;
                return Point<Element>(this->M[0][0] * p.x + this->M[0][1] * p.y + this->M[0][2] * z + this->M[0][3],
                                      this->M[1][0] * p.x + this->M[1][1] * p.y + this->M[1][2] * z + this->M[1][3]);
            }

            void EncloseTransform(Rect<Element>* pr, const Rect<Element>& r) const;
        };

        // The axis-aligned bounds of rectangle r under this transform: its four corners transformed, then enclosed.
        template <>
        void Matrix3x4<float>::EncloseTransform(Rect<float>* pr, const Rect<float>& r) const
        {
            Point<float> topLeft;
            Point<float> topRight;
            Point<float> bottomRight;
            Point<float> bottomLeft;
            Transform(&topLeft, r.TopLeft());
            Transform(&topRight, r.TopRight());
            Transform(&bottomRight, r.BottomRight());
            Transform(&bottomLeft, r.BottomLeft());

            pr->SetRect(topLeft, topLeft);
            pr->ExpandToPoint(topRight);
            pr->ExpandToPoint(bottomRight);
            pr->ExpandToPoint(bottomLeft);
        }
    }
}
}   // namespace f4m_1420ff850

// @f4 0x1420ffc50
namespace f4m_1420ffc50 {
namespace Scaleform {
class MemoryHeap;
class RefCountNTSImpl {
public:
    virtual ~RefCountNTSImpl();
    void AddRef() const { ++refCount; }
    void Release() const;

private:
    mutable int refCount;
};

template <class T> class Ptr {
public:
    Ptr(T* object) : pointer(object) { if (pointer) pointer->AddRef(); }
    ~Ptr() { if (pointer) pointer->Release(); }
    operator T*() const { return pointer; }

private:
    T* pointer;
};

struct ArrayDefaultPolicy { size_t capacity; };
template <class T, int Stat> struct AllocatorDH {};
template <class T, class Allocator, class Policy> class ArrayDataBase {
public:
    void ResizeNoConstruct(const void* heap, size_t size);
    T* data;
    size_t size;
    Policy policy;
};
template <class T, int Stat, class Policy> class ArrayDH {
public:
    void Clear() { array.ResizeNoConstruct(heap, 0); }
    size_t GetSize() const { return array.size; }

private:
    ArrayDataBase<T, AllocatorDH<T, Stat>, Policy> array;
    MemoryHeap* heap;
};
namespace Alg {
template <class ArrayType, class Less>
void QuickSortSliced(ArrayType&, size_t, size_t, Less);
}

namespace GFx {
class MovieImpl;
class Sprite;
class TabIndexSortFunctor {};
class AutoTabSortFunctor {};
extern TabIndexSortFunctor DAT_146577ea7;
extern AutoTabSortFunctor DAT_146577ea8;
class InteractiveObject : public RefCountNTSImpl {
public:
    struct FillTabableParams;
    bool IsDisplayObjContainer() const { return (flags & 0x200) != 0; }

private:
    char objectData[0x5a];
    uint16_t flags;
};
class DisplayObject : public InteractiveObject {};
class DisplayObjContainer : public DisplayObject {
public:
    void FillTabableArray(InteractiveObject::FillTabableParams*);
};
class Sprite : public DisplayObjContainer {};
class CharacterHandle {
public:
    DisplayObject* ResolveCharacter(MovieImpl*) const;
};
typedef ArrayDH<Ptr<InteractiveObject>, 0x147, ArrayDefaultPolicy> TabableArray;
struct InteractiveObject::FillTabableParams {
    FillTabableParams(TabableArray& tabable, bool include)
        : array(&tabable), indexed(false), filterFlag(false) {
        includeFocusEnabled = include;
    }

    TabableArray* array;
    bool indexed;
    bool includeFocusEnabled;
    bool filterFlag;
    char remainingFields[16];
};
struct FocusGroupDescr {
    enum TabableFlags {
        TabableInitialized = 1,
        TabableIncludesFocusEnabled = 2
    };

    Sprite* GetModalClip(MovieImpl* movie);

    char focusPrefix[8];
    TabableArray tabable;
    char lastFocused[8];
    CharacterHandle* modalClip;
    char focusState[0x19];
    uint8_t tabableFlags;
};

inline Sprite* FocusGroupDescr::GetModalClip(MovieImpl* movie) {
    if (modalClip)
        return Ptr<Sprite>(static_cast<Sprite*>(modalClip->ResolveCharacter(movie)));
    return nullptr;
}
struct ProcessFocusKeyInfo {
    FocusGroupDescr* focusGroup;
    char keyData[0x33];
    bool includeFocusEnabled;
};

class MovieImpl {
protected:
    void FillTabableArray(const ProcessFocusKeyInfo* key);

private:
    struct LevelInfo {
        int level;
        DisplayObjContainer* sprite;
    };
    DisplayObjContainer* const& GetLevelSpriteSlot(size_t levelOffset) const {
        const char* data = reinterpret_cast<const char*>(levels);
        const char* slot = data + levelOffset + offsetof(LevelInfo, sprite);
        return *reinterpret_cast<DisplayObjContainer* const*>(slot);
    }

    char movieData[0x58];
    LevelInfo* levels;
    int levelCount;
};

// src: PC_PDB_2019 0x1420ffc50
void MovieImpl::FillTabableArray(const ProcessFocusKeyInfo* key) {
    FocusGroupDescr* group = key->focusGroup;
    if (key->includeFocusEnabled &&
        (group->tabableFlags & FocusGroupDescr::TabableInitialized) &&
        !(group->tabableFlags & FocusGroupDescr::TabableIncludesFocusEnabled)) {
        group->tabable.Clear();
        group->tabableFlags = 0;
    }
    if (!(group->tabableFlags & FocusGroupDescr::TabableInitialized)) {
        InteractiveObject::FillTabableParams params(group->tabable, key->includeFocusEnabled);
        Sprite* modal = group->GetModalClip(this);
        if (modal) {
            modal->FillTabableArray(&params);
        } else {
            int64_t count = levelCount;
            if (count > 0) {
                size_t levelOffset = sizeof(LevelInfo) * static_cast<size_t>(count) - sizeof(LevelInfo);
                do {
                    DisplayObjContainer* const& sprite = GetLevelSpriteSlot(levelOffset);
                    if (sprite->IsDisplayObjContainer())
                        sprite->FillTabableArray(&params);
                    --count;
                    levelOffset -= sizeof(LevelInfo);
                } while (count > 0);
            }
        }
        TabableArray& tabable = group->tabable;
        if (params.indexed)
            Alg::QuickSortSliced(tabable, 0, tabable.GetSize(), DAT_146577ea7);
        else
            Alg::QuickSortSliced(tabable, 0, tabable.GetSize(), DAT_146577ea8);
        group->tabableFlags = FocusGroupDescr::TabableInitialized;
        if (key->includeFocusEnabled)
            group->tabableFlags |= FocusGroupDescr::TabableIncludesFocusEnabled;
    }
}
}
}
}   // namespace f4m_1420ffc50

// @f4 0x1420fff00
namespace f4m_1420fff00 {
struct Query_1420fff00;
struct Object_1420fff00;

bool FUN_1421f98f0(Object_1420fff00* object, void* a, void* b, int flag) throw();
bool FUN_1421f87d0(Object_1420fff00* object, Object_1420fff00* other) throw();

struct Link_1420fff00;

struct LinkBase_1420fff00
{
    void* unknown;                  // +0x00
    Link_1420fff00* next;           // +0x08
};

struct Link_1420fff00 : LinkBase_1420fff00
{
    virtual void Slot0();
    void* pad18;
    Object_1420fff00* object;       // 0x20
};

class Owner_1420fff00
{
public:
    bool FUN_1420fff00(Object_1420fff00* start, void* a, void* b);

    char pad00[0x70];
    LinkBase_1420fff00 list;        // 0x70
};


static Link_1420fff00* SentinelOf(LinkBase_1420fff00* base) throw()
{
    return static_cast<Link_1420fff00*>(base);
}

bool Owner_1420fff00::FUN_1420fff00(Object_1420fff00* start, void* a, void* b)
{
    if (FUN_1421f98f0(start, a, b, 0))
        return true;
    Object_1420fff00* best = start;
    for (Link_1420fff00* link = list.next; link != SentinelOf(&list); link = link->next)
    {
        if (link->object != start && FUN_1421f87d0(link->object, best))
        {
            if (FUN_1421f98f0(link->object, a, b, 0))
                return true;
            best = link->object;
        }
    }
    return false;
}
}   // namespace f4m_1420fff00

// @f4 0x1420fffc0
namespace f4m_1420fffc0 {
template <class T>
struct ListLink
{
    T* prev;
    T* next;
};

struct Binding : ListLink<Binding>
{
    virtual ~Binding();

    uint64_t unk18;
    const void* key;
    uint64_t unk28;
    uint64_t unk30;
    void* value;
};

struct BindingList
{
    ListLink<Binding> root;

    Binding* GetFirst() const { return root.next; }
    bool IsEnd(const Binding* entry) const { return entry == static_cast<const Binding*>(&root); }
};

struct BindingOwner
{
    uint8_t unk00[0x70];
    BindingList bindings;

    void* FUN_1420fffc0(const void* key);
};

// Returns the value of the first binding for key that has one.
void* BindingOwner::FUN_1420fffc0(const void* key)
{
    for (Binding* entry = bindings.GetFirst(); !bindings.IsEnd(entry); entry = entry->next) {
        if (entry->key == key && entry->value)
            return entry->value;
    }
    return 0;
}
}   // namespace f4m_1420fffc0
