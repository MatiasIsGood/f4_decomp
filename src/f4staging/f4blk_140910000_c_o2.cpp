// src/f4staging/f4blk_140910000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x14091ce80
namespace f4m_14091ce80 {
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;

namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class Line;
class LineSegment;
class AABB;

template <class ShapeT>
class SweptShape;

// The functions of one shape type.
struct ShapeFunctions
{
    uint32_t nameHash;
    void (*getPosition)(const Shape& shape, NiPoint3& position);
    void (*setPosition)(Shape& shape, const NiPoint3& position);
    bool (*calculateLineIntersection)(const Line& line, const Shape& shape, float& entry, float& exit);
    bool (*calculateSegmentIntersection)(const LineSegment& segment, const Shape& shape, float& entry, float& exit);
    void (*save)(BGSSaveGameBuffer* buffer, const Shape& shape);
    void (*load)(BGSLoadGameBuffer* buffer, Shape& shape);
    uint64_t unk38;
};

}

extern CombatMathUtilities::ShapeFunctions* DAT_145a5cf48;    // the table, indexed by shape type

namespace CombatMathUtilities {

// src: reasoned name (the shape table's line entry; for HalfSpace the table holds CalculateIntersection)
// Without a version of its own a shape goes through the table again.
template <class ShapeT>
bool CalculateIntersection(const Line& line, const Shape& shape, float& entry, float& exit)
{
    return DAT_145a5cf48[shape.type].calculateLineIntersection(line, shape, entry, exit);
}

template bool CalculateIntersection<SweptShape<SweptShape<AABB> >>(const Line& line, const Shape& shape, float& entry, float& exit);

}
}   // namespace f4m_14091ce80

// @f4 0x14091cea0
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace f4m_14091cea0 {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
struct DispatchKey { unsigned short id; unsigned char kind; };
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* DAT_145a5cf48;
#endif

void FUN_14091cea0(void* context, const DispatchKey* key, void* input, void* output)
{
    DAT_145a5cf48[key->kind].handlers[3](context, key, input, output);
}
}   // namespace f4m_14091cea0
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091cec0
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace f4m_14091cec0 {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
struct DispatchKey { unsigned short id; unsigned char kind; };
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* DAT_145a5cf48;
#endif

void FUN_14091cec0(void* context, const DispatchKey* key, void* input, void* output)
{
    DAT_145a5cf48[key->kind].handlers[3](context, key, input, output);
}
}   // namespace f4m_14091cec0
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091cee0
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace f4m_14091cee0 {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
struct DispatchKey { unsigned short id; unsigned char kind; };
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* DAT_145a5cf48;
#endif

void FUN_14091cee0(void* context, const DispatchKey* key, void* input, void* output)
{
    DAT_145a5cf48[key->kind].handlers[3](context, key, input, output);
}
}   // namespace f4m_14091cee0
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091cf00
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace f4m_14091cf00 {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
struct DispatchKey { unsigned short id; unsigned char kind; };
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* DAT_145a5cf48;
#endif

void FUN_14091cf00(void* context, const DispatchKey* key, void* input, void* output)
{
    DAT_145a5cf48[key->kind].handlers[3](context, key, input, output);
}
}   // namespace f4m_14091cf00
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091cf20
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace f4m_14091cf20 {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
struct DispatchKey { unsigned short id; unsigned char kind; };
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* DAT_145a5cf48;
#endif

void FUN_14091cf20(void* context, const DispatchKey* key, void* input, void* output)
{
    DAT_145a5cf48[key->kind].handlers[3](context, key, input, output);
}
}   // namespace f4m_14091cf20
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091cf40
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace f4m_14091cf40 {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
struct DispatchKey { unsigned short id; unsigned char kind; };
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* DAT_145a5cf48;
#endif

void FUN_14091cf40(void* context, const DispatchKey* key, void* input, void* output)
{
    DAT_145a5cf48[key->kind].handlers[3](context, key, input, output);
}
}   // namespace f4m_14091cf40
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091cf60
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace f4m_14091cf60 {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
struct DispatchKey { unsigned short id; unsigned char kind; };
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* DAT_145a5cf48;
#endif

void FUN_14091cf60(void* context, const DispatchKey* key, void* input, void* output)
{
    DAT_145a5cf48[key->kind].handlers[3](context, key, input, output);
}
}   // namespace f4m_14091cf60
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091cf80
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace f4m_14091cf80 {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
struct DispatchKey { unsigned short id; unsigned char kind; };
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* DAT_145a5cf48;
#endif

void FUN_14091cf80(void* context, const DispatchKey* key, void* input, void* output)
{
    DAT_145a5cf48[key->kind].handlers[3](context, key, input, output);
}
}   // namespace f4m_14091cf80
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091cfa0
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace f4m_14091cfa0 {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
struct DispatchKey { unsigned short id; unsigned char kind; };
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* DAT_145a5cf48;
#endif

void FUN_14091cfa0(void* context, const DispatchKey* key, void* input, void* output)
{
    DAT_145a5cf48[key->kind].handlers[3](context, key, input, output);
}
}   // namespace f4m_14091cfa0
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091cfc0
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace f4m_14091cfc0 {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
struct DispatchKey { unsigned short id; unsigned char kind; };
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* DAT_145a5cf48;
#endif

void FUN_14091cfc0(void* context, const DispatchKey* key, void* input, void* output)
{
    DAT_145a5cf48[key->kind].handlers[3](context, key, input, output);
}
}   // namespace f4m_14091cfc0
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091cfe0
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace f4m_14091cfe0 {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
struct DispatchKey { unsigned short id; unsigned char kind; };
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* DAT_145a5cf48;
#endif

void FUN_14091cfe0(void* context, const DispatchKey* key, void* input, void* output)
{
    DAT_145a5cf48[key->kind].handlers[3](context, key, input, output);
}
}   // namespace f4m_14091cfe0
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")
