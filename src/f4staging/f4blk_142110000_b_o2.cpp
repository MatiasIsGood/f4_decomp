// src/f4staging/f4blk_142110000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"

// @f4 0x14211bb10
namespace f4m_14211bb10 {
class NiColorA {
public:
    NiColorA(float red, float green, float blue, float alpha) : r(red), g(green), b(blue), a(alpha) {}
    float r, g, b, a;
};

union PackedRGBA {
    struct {
        unsigned char alpha, blue, green, red;
    } channels;
    unsigned short halves[2];
    uint32_t value;
};

extern "C" const PackedRGBA DAT_143867c40;

namespace Scaleform {
class String;
namespace Render {
class Color {
public:
    Color(unsigned int red, unsigned int green, unsigned int blue, unsigned int alpha)
    {
        channels.Red = static_cast<unsigned char>(red);
        channels.Green = static_cast<unsigned char>(green);
        channels.Blue = static_cast<unsigned char>(blue);
        channels.Alpha = static_cast<unsigned char>(alpha);
    }

    Color(const Color& other) : Raw(other.Raw) {}

private:
    union {
        uint32_t Raw;
        struct {
            unsigned char Blue, Green, Red, Alpha;
        } channels;
    };
};
}

namespace GFx {
class DrawText {
public:
    virtual ~DrawText();
    virtual void SetText(const String& text);
    virtual void SetText(const wchar_t* text, size_t length);
    virtual void SetText(const char* text, size_t length);
    virtual String GetText() const;
    virtual void SetHtmlText(const String& text);
    virtual void SetHtmlText(const wchar_t* text, size_t length);
    virtual void SetHtmlText(const char* text, size_t length);
    virtual String GetHtmlText() const;
    virtual void SetColor(Render::Color color, size_t begin, size_t end);
};
}
}

struct DebugTextData {
    char textState[0x2c];
    NiColorA color;
    Scaleform::GFx::DrawText* drawText;
};

class DebugText {
public:
    static void SetColor(DebugTextData& text, const NiColorA* color);
};

// src: PC_PDB_2019 0x14211bb10
void DebugText::SetColor(DebugTextData& text, const NiColorA* color)
{
    if (color) {
        text.color = *color;
    } else {
        const float normalize = 1.0f / 255.0f;
        text.color = NiColorA(static_cast<int>(DAT_143867c40.channels.red) * normalize,
                             static_cast<unsigned short>(DAT_143867c40.halves[1] & 0xFF) * normalize,
                             static_cast<int>(DAT_143867c40.channels.blue) * normalize,
                             static_cast<float>(DAT_143867c40.value & 0xFF) * normalize);
    }
    const float scale = 255.0f;
    const Scaleform::Render::Color packed(static_cast<unsigned int>(text.color.r * scale),
                                          static_cast<unsigned int>(text.color.g * scale),
                                          static_cast<unsigned int>(text.color.b * scale),
                                          static_cast<unsigned int>(text.color.a * scale));
    text.drawText->SetColor(packed, 0, size_t(-1));
}
}   // namespace f4m_14211bb10

// @f4 0x14211bc20
namespace f4m_14211bc20 {
extern "C" void FUN_14211bc70(void* self, uint32_t value);

struct Cls_14211bc20 {
    void** vtable;
    uint8_t unk08[0x20];
    void* ptr28;
};

extern "C" void FUN_14211bc20(Cls_14211bc20* self, uint32_t value)
{
    if (self == nullptr) {
        return;
    }
    void* result = reinterpret_cast<void*(*)(Cls_14211bc20*)>(self->vtable[4])(self);
    if (result == nullptr) {
        result = self->ptr28;
        if (result == nullptr) {
            return;
        }
    }
    FUN_14211bc70(result, value);
}
}   // namespace f4m_14211bc20

// @f4 0x14211bc70
namespace f4m_14211bc70 {
// src: PC_PDB_2019 0x14211bc70

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();
};

template <class T>
struct BSAutoLockReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

struct ListNode {
    void* item;
    ListNode* next;
};

struct NodeVTable {
    void* reserved[2];
    ListNode* (*GetList)(void* self);
};

struct PrintData {
    NodeVTable* vtable;
    uint64_t reserved0[2];
    void* child;
    uint64_t reserved1[2];
    int height;
};

struct TargetVTable {
    void* reserved[61];
    void (*RemoveChild)(void* self, void* child);
};

class NiNode {
public:
    TargetVTable* vtable;
    uint64_t reserved[3];
    void* printData;
};

struct PrintDataArray {
    void** items;
    uint64_t reserved0;
    uint32_t count;
    uint32_t reserved1;
    BSReadWriteLock lock;
};

class DebugText {
public:
    static void ClearFloatingText(NiNode* apTarget, int aiHeight);
};

extern ListNode DAT_146578a18;

// Walks a node chain looking for the sentinel; the sentinel test is at the
// head of the loop and the null test guards the back edge.
static inline bool ContainsSentinel(ListNode* node, ListNode* sentinel)
{
    do {
        if (node == sentinel)
            return true;
        node = node->next;
    } while (node);
    return false;
}

// Removes the floating-text entries whose node list contains the sentinel;
// a negative height removes all entries.
void DebugText::ClearFloatingText(NiNode* apTarget, int aiHeight)
{
    ListNode* const sentinel = &DAT_146578a18;
    uint16_t index = 0;

    for (;;) {
        PrintDataArray* array = (PrintDataArray*)apTarget->printData;
        if (!array)
            return;

        uint32_t count;
        {
            BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> guard(array->lock);
            count = array->count;
        }
        if (index >= (uint16_t)count)
            return;

        PrintData* data;
        PrintDataArray* current = (PrintDataArray*)apTarget->printData;
        if (current) {
            BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> guard(current->lock);
            data = (PrintData*)current->items[index];
        } else {
            data = 0;
        }
        ++index;
        if (!data)
            continue;

        ListNode* node = data->vtable->GetList(data);
        if (!node)
            continue;

        // Walk the list: test the sentinel at the head of the loop, advance at
        // the tail, and leave when the chain ends.
        if (!ContainsSentinel(node, sentinel))
            continue;

        if (aiHeight < 0) {
            apTarget->vtable->RemoveChild(apTarget, data->child);
            continue;
        }
        if (aiHeight != data->height)
            continue;
        apTarget->vtable->RemoveChild(apTarget, data->child);
        return;
    }
}
}   // namespace f4m_14211bc70

// @f4 0x14211bd90
namespace f4m_14211bd90 {
class FUN_14211bd90_Object
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();    virtual void Stop(); // 0x20
};

// Reasoned: stops the object, if any; always returns false.
bool FUN_14211bd90(FUN_14211bd90_Object* object)
{
    if (object)
        object->Stop();
    return false;
}
}   // namespace f4m_14211bd90

// @f4 0x14211bdc0
namespace f4m_14211bdc0 {
struct SpinLock;
void FUN_141b10930(SpinLock* lock);
void FUN_141b10bf0(SpinLock* lock);

struct SpinLock
{
    uint32_t ownerThread;
    uint32_t lockCount;
};

struct ReadScope
{
    SpinLock* lock;

    void Enter(SpinLock* lock)
    {
        this->lock = lock;
        FUN_141b10930(lock);
    }

    void Leave()
    {
        if (lock)
            FUN_141b10bf0(lock);
    }
};

struct SceneType
{
    const char* name;
    const SceneType* base;
};

extern const SceneType DAT_146578a18;

struct SceneChild
{
    virtual ~SceneChild();
    virtual void DeleteThis();
    virtual const SceneType* RuntimeType() const;

    uint32_t referenceCount;
    void* name;
    void* controller;
    void* parent;
    void* properties;
    uint32_t key;
    uint32_t value;

    bool IsType(const SceneType* expected) const
    {
        for (const SceneType* type = RuntimeType(); type; type = type->base)
        {
            if (type == expected)
                return true;
        }
        return false;
    }
};

struct ChildList
{
    SceneChild** entries;
    size_t capacity;
    uint32_t count;
    uint32_t allocationFlags;
    SpinLock lock;
};

struct SceneParent
{
    void* dispatch;
    void* name;
    void* controller;
    void* parent;
    ChildList* children;

    uint32_t ChildCount() const
    {
        ChildList* list = children;
        if (!list)
            return 0;
        ReadScope scope;
        scope.Enter(&list->lock);
        const uint32_t count = list->count;
        scope.Leave();
        return count;
    }

    SceneChild* ChildAt(uint16_t index) const
    {
        ChildList* list = children;
        if (list)
        {
            ReadScope scope;
            scope.Enter(&list->lock);
            SceneChild* child = list->entries[index];
            scope.Leave();
            return child;
        }
        return 0;
    }
};

SceneChild* FUN_14211bdc0(const SceneParent* parent, const void* searchContext, uint32_t key, uint32_t* value)
{
    if (!parent)
        return 0;

    uint16_t index = 0;
    SceneChild* result = 0;
    while (index < static_cast<uint16_t>(parent->ChildCount()))
    {
        SceneChild* child = parent->ChildAt(index);
        ++index;
        if (child && child->IsType(&DAT_146578a18))
        {
            *value = child->value;
            result = child;
            if (key == child->key)
                break;
            result = 0;
        }
    }
    return result;
}
}   // namespace f4m_14211bdc0
