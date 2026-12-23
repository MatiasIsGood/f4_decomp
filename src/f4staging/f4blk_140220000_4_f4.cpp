// src/f4staging/f4blk_140220000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <stdlib.h>
#include <new>

// @f4 0x140224130
namespace f4m_140224130 {
struct NiExtraData;
class TESObjectREFR;

struct RefVTable
{
    char pad0000[0x460];
    void* (*get3D)(const TESObjectREFR*);
};

class TESObjectREFR
{
public:
    RefVTable* vtable;
};

extern "C" BSFixedString DAT_146542bc0;
extern "C" BSFixedString DAT_1458e0b10;
extern "C" unsigned int DAT_1458e0b18;
extern "C" void* DAT_1458d5470;

extern "C" void FUN_142b602a0();
extern "C" void FUN_141b41d40(BSFixedString* self, const char* text);
extern "C" void FUN_142936bcc(void (*cleanup)());
extern "C" NiExtraData* FUN_141b97a10(void* object, const BSFixedString* name);

struct ConnectPoint
{
    char pad0000[0x10];
    void* type;                 // +0x10
};

struct Visitor
{
};

struct ConnectPointParents
{
    char pad0000[0x18];
    ConnectPoint** items;       // +0x18
    char pad0020[0x08];
    unsigned int count;         // +0x28

    class iterator
    {
    public:
        iterator(ConnectPoint** apItem) : pItem(apItem) {}
        ~iterator() {}
        bool operator!=(const iterator& arRHS) const { return pItem != arRHS.pItem; }
        ConnectPoint* operator*() const { return *pItem; }
        iterator& operator++() { ++pItem; return *this; }
        ConnectPoint** pItem;
    };

    iterator begin() const { return iterator(count == 0 ? 0 : items); }
    iterator end() const { return iterator(count == 0 ? 0 : items + count); }
};

struct ParentVisitor
{
    const BSFixedString** filter;
    const Visitor* visitor;
};

extern "C" void FUN_140221c10(void* parents, ParentVisitor* visitor);
extern "C" int FUN_1401ff750(const Visitor& visitor, ConnectPoint** point);

void FUN_140224130(const TESObjectREFR* ref, const Visitor& visitor, bool parents,
                   const BSFixedString* filter)
{
    if (!ref)
        return;

    void* node = ref->vtable->get3D(ref);
    if (!node)
        return;

    if (!parents)
    {
        ConnectPointParents* nonParentData =
            reinterpret_cast<ConnectPointParents*>(FUN_141b97a10(node, &DAT_146542bc0));
        if (!nonParentData)
            return;

        for (ConnectPointParents::iterator it = nonParentData->begin(), itEnd = nonParentData->end();
             it != itEnd; ++it)
        {
            ConnectPoint* point = *it;
            if (point->type == DAT_1458d5470)
            {
                if (FUN_1401ff750(visitor, it.pItem) != 1)
                    break;
            }
        }
        return;
    }

    ConnectPointParents* parentData =
        reinterpret_cast<ConnectPointParents*>(FUN_141b97a10(node, &DAT_146542bc0));
    if (!parentData)
        return;

    if ((DAT_1458e0b18 & 1) == 0)
    {
        DAT_1458e0b18 |= 1;
        FUN_141b41d40(&DAT_1458e0b10, "WorkshopConnectPoints");
        FUN_142936bcc(FUN_142b602a0);
    }

    ParentVisitor parentVisitor = { &filter, &visitor };
    FUN_140221c10(reinterpret_cast<char*>(parentData) + 0x18, &parentVisitor);
}
}   // namespace f4m_140224130

// @f4 0x140224240
namespace f4m_140224240 {
struct NiExtraData;
class TESObjectREFR;

struct RefVTable
{
    char pad0000[0x460];
    void* (*get3D)(const TESObjectREFR*);
};

class TESObjectREFR
{
public:
    RefVTable* vtable;
};

extern "C" BSFixedString DAT_146542bc0;
extern "C" BSFixedString DAT_1458e0b30;
extern "C" unsigned int DAT_1458e0b38;
extern "C" void* DAT_1458d5470;

extern "C" void FUN_142b602b0();
extern "C" void FUN_141b41d40(BSFixedString* self, const char* text);
extern "C" void FUN_142936bcc(void (*cleanup)());
extern "C" NiExtraData* FUN_141b97a10(void* object, const BSFixedString* name);

struct ConnectPoint
{
    char pad0000[0x10];
    void* type;                 // +0x10
};

struct Visitor
{
};

struct ConnectPointParents
{
    char pad0000[0x18];
    ConnectPoint** items;       // +0x18
    char pad0020[0x08];
    unsigned int count;         // +0x28

    class iterator
    {
    public:
        iterator(ConnectPoint** apItem) : pItem(apItem) {}
        ~iterator() {}
        bool operator!=(const iterator& arRHS) const { return pItem != arRHS.pItem; }
        ConnectPoint* operator*() const { return *pItem; }
        iterator& operator++() { ++pItem; return *this; }
        ConnectPoint** pItem;
    };

    iterator begin() const { return iterator(count == 0 ? 0 : items); }
    iterator end() const { return iterator(count == 0 ? 0 : items + count); }
};

struct ParentVisitor
{
    const BSFixedString** filter;
    const Visitor* visitor;
};

extern "C" void FUN_140222130(void* parents, ParentVisitor* visitor);
extern "C" int FUN_1402001f0(const Visitor& visitor, ConnectPoint** point);

void FUN_140224240(const TESObjectREFR* ref, const Visitor& visitor, bool parents,
                   const BSFixedString* filter)
{
    if (!ref)
        return;

    void* node = ref->vtable->get3D(ref);
    if (!node)
        return;

    if (!parents)
    {
        ConnectPointParents* nonParentData =
            reinterpret_cast<ConnectPointParents*>(FUN_141b97a10(node, &DAT_146542bc0));
        if (!nonParentData)
            return;

        for (ConnectPointParents::iterator it = nonParentData->begin(), itEnd = nonParentData->end();
             it != itEnd; ++it)
        {
            ConnectPoint* point = *it;
            if (point->type == DAT_1458d5470)
            {
                if (FUN_1402001f0(visitor, it.pItem) != 1)
                    break;
            }
        }
        return;
    }

    ConnectPointParents* parentData =
        reinterpret_cast<ConnectPointParents*>(FUN_141b97a10(node, &DAT_146542bc0));
    if (!parentData)
        return;

    if ((DAT_1458e0b38 & 1) == 0)
    {
        DAT_1458e0b38 |= 1;
        FUN_141b41d40(&DAT_1458e0b30, "WorkshopConnectPoints");
        FUN_142936bcc(FUN_142b602b0);
    }

    ParentVisitor parentVisitor = { &filter, &visitor };
    FUN_140222130(reinterpret_cast<char*>(parentData) + 0x18, &parentVisitor);
}
}   // namespace f4m_140224240

// @f4 0x140224350
namespace f4m_140224350 {
struct NiExtraData;
class TESObjectREFR;

struct RefVTable
{
    char pad0000[0x460];
    void* (*get3D)(const TESObjectREFR*);
};

class TESObjectREFR
{
public:
    RefVTable* vtable;
};

extern "C" BSFixedString DAT_146542bc0;
extern "C" BSFixedString DAT_1458e0b40;
extern "C" unsigned int DAT_1458e0b48;
extern "C" void* DAT_1458d5470;

extern "C" void FUN_142b602c0();
extern "C" void FUN_141b41d40(BSFixedString* self, const char* text);
extern "C" void FUN_142936bcc(void (*cleanup)());
extern "C" NiExtraData* FUN_141b97a10(void* object, const BSFixedString* name);

struct ConnectPoint
{
    char pad0000[0x10];
    void* type;                 // +0x10
};

struct Visitor
{
};

struct ConnectPointParents
{
    char pad0000[0x18];
    ConnectPoint** items;       // +0x18
    char pad0020[0x08];
    unsigned int count;         // +0x28

    class iterator
    {
    public:
        iterator(ConnectPoint** apItem) : pItem(apItem) {}
        ~iterator() {}
        bool operator!=(const iterator& arRHS) const { return pItem != arRHS.pItem; }
        ConnectPoint* operator*() const { return *pItem; }
        iterator& operator++() { ++pItem; return *this; }
        ConnectPoint** pItem;
    };

    iterator begin() const { return iterator(count == 0 ? 0 : items); }
    iterator end() const { return iterator(count == 0 ? 0 : items + count); }
};

struct ParentVisitor
{
    const BSFixedString** filter;
    const Visitor* visitor;
};

extern "C" void FUN_140222060(void* parents, ParentVisitor* visitor);
extern "C" int FUN_140200590(const Visitor& visitor, ConnectPoint** point);

void FUN_140224350(const TESObjectREFR* ref, const Visitor& visitor, bool parents,
                   const BSFixedString* filter)
{
    if (!ref)
        return;

    void* node = ref->vtable->get3D(ref);
    if (!node)
        return;

    if (!parents)
    {
        ConnectPointParents* nonParentData =
            reinterpret_cast<ConnectPointParents*>(FUN_141b97a10(node, &DAT_146542bc0));
        if (!nonParentData)
            return;

        for (ConnectPointParents::iterator it = nonParentData->begin(), itEnd = nonParentData->end();
             it != itEnd; ++it)
        {
            ConnectPoint* point = *it;
            if (point->type == DAT_1458d5470)
            {
                if (FUN_140200590(visitor, it.pItem) != 1)
                    break;
            }
        }
        return;
    }

    ConnectPointParents* parentData =
        reinterpret_cast<ConnectPointParents*>(FUN_141b97a10(node, &DAT_146542bc0));
    if (!parentData)
        return;

    if ((DAT_1458e0b48 & 1) == 0)
    {
        DAT_1458e0b48 |= 1;
        FUN_141b41d40(&DAT_1458e0b40, "WorkshopConnectPoints");
        FUN_142936bcc(FUN_142b602c0);
    }

    ParentVisitor parentVisitor = { &filter, &visitor };
    FUN_140222060(reinterpret_cast<char*>(parentData) + 0x18, &parentVisitor);
}
}   // namespace f4m_140224350

// @f4 0x140224460
namespace f4m_140224460 {
struct NiExtraData;
class TESObjectREFR;

struct RefVTable
{
    char pad0000[0x460];
    void* (*get3D)(const TESObjectREFR*);
};

class TESObjectREFR
{
public:
    RefVTable* vtable;
};

extern "C" BSFixedString DAT_146542bc0;
extern "C" BSFixedString DAT_1458e0b20;
extern "C" unsigned int DAT_1458e0b28;
extern "C" void* DAT_1458d5470;

extern "C" void FUN_142b602d0();
extern "C" void FUN_141b41d40(BSFixedString* self, const char* text);
extern "C" void FUN_142936bcc(void (*cleanup)());
extern "C" NiExtraData* FUN_141b97a10(void* object, const BSFixedString* name);

struct ConnectPoint
{
    char pad0000[0x10];
    void* type;                 // +0x10
};

struct Visitor
{
};

struct ConnectPointParents
{
    char pad0000[0x18];
    ConnectPoint** items;       // +0x18
    char pad0020[0x08];
    unsigned int count;         // +0x28

    class iterator
    {
    public:
        iterator(ConnectPoint** apItem) : pItem(apItem) {}
        ~iterator() {}
        bool operator!=(const iterator& arRHS) const { return pItem != arRHS.pItem; }
        ConnectPoint* operator*() const { return *pItem; }
        iterator& operator++() { ++pItem; return *this; }
        ConnectPoint** pItem;
    };

    iterator begin() const { return iterator(count == 0 ? 0 : items); }
    iterator end() const { return iterator(count == 0 ? 0 : items + count); }
};

struct ParentVisitor
{
    const BSFixedString** filter;
    const Visitor* visitor;
};

extern "C" void FUN_140222200(void* parents, ParentVisitor* visitor);
extern "C" int FUN_1401ff910(const Visitor& visitor, ConnectPoint** point);

void FUN_140224460(const TESObjectREFR* ref, const Visitor& visitor, bool parents,
                   const BSFixedString* filter)
{
    if (!ref)
        return;

    void* node = ref->vtable->get3D(ref);
    if (!node)
        return;

    if (!parents)
    {
        ConnectPointParents* nonParentData =
            reinterpret_cast<ConnectPointParents*>(FUN_141b97a10(node, &DAT_146542bc0));
        if (!nonParentData)
            return;

        for (ConnectPointParents::iterator it = nonParentData->begin(), itEnd = nonParentData->end();
             it != itEnd; ++it)
        {
            ConnectPoint* point = *it;
            if (point->type == DAT_1458d5470)
            {
                if (FUN_1401ff910(visitor, it.pItem) != 1)
                    break;
            }
        }
        return;
    }

    ConnectPointParents* parentData =
        reinterpret_cast<ConnectPointParents*>(FUN_141b97a10(node, &DAT_146542bc0));
    if (!parentData)
        return;

    if ((DAT_1458e0b28 & 1) == 0)
    {
        DAT_1458e0b28 |= 1;
        FUN_141b41d40(&DAT_1458e0b20, "WorkshopConnectPoints");
        FUN_142936bcc(FUN_142b602d0);
    }

    ParentVisitor parentVisitor = { &filter, &visitor };
    FUN_140222200(reinterpret_cast<char*>(parentData) + 0x18, &parentVisitor);
}
}   // namespace f4m_140224460

// @f4 0x140224570
namespace f4m_140224570 {
struct NiExtraData;
class TESObjectREFR;

struct RefVTable
{
    char pad0000[0x460];
    void* (*get3D)(const TESObjectREFR*);
};

class TESObjectREFR
{
public:
    RefVTable* vtable;
};

extern "C" BSFixedString DAT_146542bc0;
extern "C" BSFixedString DAT_1458e0af0;
extern "C" unsigned int DAT_1458e0af8;
extern "C" void* DAT_1458d5470;

extern "C" void FUN_142b602e0();
extern "C" void FUN_141b41d40(BSFixedString* self, const char* text);
extern "C" void FUN_142936bcc(void (*cleanup)());
extern "C" NiExtraData* FUN_141b97a10(void* object, const BSFixedString* name);

struct ConnectPoint
{
    char pad0000[0x10];
    void* type;                 // +0x10
};

struct Visitor
{
};

struct ConnectPointParents
{
    char pad0000[0x18];
    ConnectPoint** items;       // +0x18
    char pad0020[0x08];
    unsigned int count;         // +0x28

    class iterator
    {
    public:
        iterator(ConnectPoint** apItem) : pItem(apItem) {}
        ~iterator() {}
        bool operator!=(const iterator& arRHS) const { return pItem != arRHS.pItem; }
        ConnectPoint* operator*() const { return *pItem; }
        iterator& operator++() { ++pItem; return *this; }
        ConnectPoint** pItem;
    };

    iterator begin() const { return iterator(count == 0 ? 0 : items); }
    iterator end() const { return iterator(count == 0 ? 0 : items + count); }
};

struct ParentVisitor
{
    const BSFixedString** filter;
    const Visitor* visitor;
};

extern "C" void FUN_140222bf0(void* parents, ParentVisitor* visitor);
extern "C" int FUN_1401ff200(const Visitor& visitor, ConnectPoint** point);

void FUN_140224570(const TESObjectREFR* ref, const Visitor& visitor, bool parents,
                   const BSFixedString* filter)
{
    if (!ref)
        return;

    void* node = ref->vtable->get3D(ref);
    if (!node)
        return;

    if (!parents)
    {
        ConnectPointParents* nonParentData =
            reinterpret_cast<ConnectPointParents*>(FUN_141b97a10(node, &DAT_146542bc0));
        if (!nonParentData)
            return;

        for (ConnectPointParents::iterator it = nonParentData->begin(), itEnd = nonParentData->end();
             it != itEnd; ++it)
        {
            ConnectPoint* point = *it;
            if (point->type == DAT_1458d5470)
            {
                if (FUN_1401ff200(visitor, it.pItem) != 1)
                    break;
            }
        }
        return;
    }

    ConnectPointParents* parentData =
        reinterpret_cast<ConnectPointParents*>(FUN_141b97a10(node, &DAT_146542bc0));
    if (!parentData)
        return;

    if ((DAT_1458e0af8 & 1) == 0)
    {
        DAT_1458e0af8 |= 1;
        FUN_141b41d40(&DAT_1458e0af0, "WorkshopConnectPoints");
        FUN_142936bcc(FUN_142b602e0);
    }

    ParentVisitor parentVisitor = { &filter, &visitor };
    FUN_140222bf0(reinterpret_cast<char*>(parentData) + 0x18, &parentVisitor);
}
}   // namespace f4m_140224570

// @f4 0x140224680
namespace f4m_140224680 {
struct NiExtraData;
class TESObjectREFR;

struct RefVTable
{
    char pad0000[0x460];
    void* (*get3D)(const TESObjectREFR*);
};

class TESObjectREFR
{
public:
    RefVTable* vtable;
};

extern "C" BSFixedString DAT_146542bc0;
extern "C" BSFixedString DAT_1458e0da0;
extern "C" unsigned int DAT_1458e0da8;
extern "C" void* DAT_1458d5470;

extern "C" void FUN_142b602f0();
extern "C" void FUN_141b41d40(BSFixedString* self, const char* text);
extern "C" void FUN_142936bcc(void (*cleanup)());
extern "C" NiExtraData* FUN_141b97a10(void* object, const BSFixedString* name);

struct ConnectPoint
{
    char pad0000[0x10];
    void* type;                 // +0x10
};

struct Visitor
{
};

struct ConnectPointParents
{
    char pad0000[0x18];
    ConnectPoint** items;       // +0x18
    char pad0020[0x08];
    unsigned int count;         // +0x28

    class iterator
    {
    public:
        iterator(ConnectPoint** apItem) : pItem(apItem) {}
        ~iterator() {}
        bool operator!=(const iterator& arRHS) const { return pItem != arRHS.pItem; }
        ConnectPoint* operator*() const { return *pItem; }
        iterator& operator++() { ++pItem; return *this; }
        ConnectPoint** pItem;
    };

    iterator begin() const { return iterator(count == 0 ? 0 : items); }
    iterator end() const { return iterator(count == 0 ? 0 : items + count); }
};

struct ParentVisitor
{
    const BSFixedString** filter;
    const Visitor* visitor;
};

extern "C" void FUN_140221d30(void* parents, ParentVisitor* visitor);
extern "C" int FUN_1402142b0(const Visitor& visitor, ConnectPoint** point);

void FUN_140224680(const TESObjectREFR* ref, const Visitor& visitor, bool parents,
                   const BSFixedString* filter)
{
    if (!ref)
        return;

    void* node = ref->vtable->get3D(ref);
    if (!node)
        return;

    if (!parents)
    {
        ConnectPointParents* nonParentData =
            reinterpret_cast<ConnectPointParents*>(FUN_141b97a10(node, &DAT_146542bc0));
        if (!nonParentData)
            return;

        for (ConnectPointParents::iterator it = nonParentData->begin(), itEnd = nonParentData->end();
             it != itEnd; ++it)
        {
            ConnectPoint* point = *it;
            if (point->type == DAT_1458d5470)
            {
                if (FUN_1402142b0(visitor, it.pItem) != 1)
                    break;
            }
        }
        return;
    }

    ConnectPointParents* parentData =
        reinterpret_cast<ConnectPointParents*>(FUN_141b97a10(node, &DAT_146542bc0));
    if (!parentData)
        return;

    if ((DAT_1458e0da8 & 1) == 0)
    {
        DAT_1458e0da8 |= 1;
        FUN_141b41d40(&DAT_1458e0da0, "WorkshopConnectPoints");
        FUN_142936bcc(FUN_142b602f0);
    }

    ParentVisitor parentVisitor = { &filter, &visitor };
    FUN_140221d30(reinterpret_cast<char*>(parentData) + 0x18, &parentVisitor);
}
}   // namespace f4m_140224680
