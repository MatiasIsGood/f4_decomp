// src/f4staging/f4blk_1411e0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1411e1d30
namespace f4m_1411e1d30 {

struct RefCounted;

struct RefCountedVtable
{
    void* (*destroy)(RefCounted* object, uint32_t flags);
};

struct RefCounted
{
    const RefCountedVtable* vtable;
    uint32_t refCount;
    uint32_t field_0c;
};

struct RefPtr
{
    RefCounted* object;

    RefPtr() : object(0) {}
    RefPtr(const RefPtr& other) : object(other.object)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
    }
    RefPtr& operator=(const RefPtr& other)
    {
        RefPtr copy(other);
        RefCounted* previous = object;
        if (previous != copy.object) {
            object = copy.object;
            copy.object = previous;
        }
        return *this;
    }
    ~RefPtr() { Release(object); }

    static void Release(RefCounted* target)
    {
        if (target && _InterlockedDecrement(reinterpret_cast<long*>(&target->refCount)) == 0) {
            target->vtable->destroy(target, 1);
        }
    }
};

struct Source;

struct SourceVtable
{
    void* reserved[13];
    void (*fetch)(Source* source, RefPtr* result);
};

struct Source
{
    const SourceVtable* vtable;
    uint8_t field_08[8];
};

extern void FUN_140f3fa20(Source* source);
extern void FUN_140f3fa40(Source* source);

struct SourceScope
{
    Source source;
    SourceScope() { FUN_140f3fa20(&source); }
    ~SourceScope() { FUN_140f3fa40(&source); }
};

// Fetches a reference-counted object from a temporary source and stores it in a smart pointer.
void FUN_1411e1d30(RefPtr* destination)
{
    SourceScope scope;
    RefPtr fetched;
    scope.source.vtable->fetch(&scope.source, &fetched);
    *destination = fetched;
}







}   // namespace f4m_1411e1d30

// @f4 0x1411e1dd0
namespace f4m_1411e1dd0 {

struct RefCounted;

struct RefCountedVtable
{
    void* (*destroy)(RefCounted* object, uint32_t flags);
};

struct RefCounted
{
    const RefCountedVtable* vtable;
    uint32_t refCount;
    uint32_t field_0c;
};

struct RefPtr
{
    RefCounted* object;

    RefPtr() : object(0) {}
    RefPtr(const RefPtr& other) : object(other.object)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
    }
    RefPtr& operator=(const RefPtr& other)
    {
        RefPtr copy(other);
        RefCounted* previous = object;
        if (previous != copy.object) {
            object = copy.object;
            copy.object = previous;
        }
        return *this;
    }
    ~RefPtr() { Release(object); }

    static void Release(RefCounted* target)
    {
        if (target && _InterlockedDecrement(reinterpret_cast<long*>(&target->refCount)) == 0) {
            target->vtable->destroy(target, 1);
        }
    }
};

struct Source;

struct SourceVtable
{
    void* reserved[13];
    void (*fetch)(Source* source, RefPtr* result);
};

struct Source
{
    const SourceVtable* vtable;
    uint8_t field_08[8];
};

extern void FUN_140f3fa20(Source* source);
extern void FUN_140f3fa40(Source* source);

struct SourceScope
{
    Source source;
    SourceScope() { FUN_140f3fa20(&source); }
    ~SourceScope() { FUN_140f3fa40(&source); }
};

// Fetches a reference-counted object from a temporary source and stores it in a smart pointer.
void FUN_1411e1dd0(RefPtr* destination)
{
    SourceScope scope;
    RefPtr fetched;
    scope.source.vtable->fetch(&scope.source, &fetched);
    *destination = fetched;
}







}   // namespace f4m_1411e1dd0
