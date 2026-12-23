// src/f4staging/f4blk_140530000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x14053a0c0
namespace f4m_14053a0c0 {
struct BSFixedString_14053a0c0;
struct ObjectTypeInfo_14053a0c0;
struct PropertyInfo_14053a0c0;
struct RefObject_14053a0c0;
struct IndexArray_14053a0c0;

extern void FUN_141b41ca0(BSFixedString_14053a0c0* str);
extern void FUN_141b41ed0(BSFixedString_14053a0c0* dest, const BSFixedString_14053a0c0* src);
extern const char* FUN_141b41fe0(const BSFixedString_14053a0c0* str);
extern bool FUN_141b46ab0(const char* candidate, const char* pattern, uint32_t flags);
extern void FUN_142936bcc(void* data);
extern PropertyInfo_14053a0c0* FUN_1426f3970(ObjectTypeInfo_14053a0c0* obj, PropertyInfo_14053a0c0* out,
                                              const BSFixedString_14053a0c0* name, bool flag);
extern bool FUN_1426f4590(ObjectTypeInfo_14053a0c0* obj, BSFixedString_14053a0c0* out, uint32_t index);
extern uint32_t FUN_140545e30(IndexArray_14053a0c0* array, const BSFixedString_14053a0c0* name, void* callback);
extern void FUN_140532bc0();
extern void FUN_14003ada0(IndexArray_14053a0c0* array, uint32_t index, int flag);
extern void FUN_140539ff0(void* arg);
extern bool FUN_140532e60(void* arg1, ObjectTypeInfo_14053a0c0** arg2, uint32_t index,
                          const BSFixedString_14053a0c0* name, void* arg5);

extern uint32_t DAT_1458d4178;
extern BSFixedString_14053a0c0 DAT_1458d4170;
extern char DAT_142c4bb83;
extern void* DAT_142b57d10;

extern void FUN_141b41d40(BSFixedString_14053a0c0* str, const char* text);
extern void FUN_141b41d70(BSFixedString_14053a0c0* dest, const BSFixedString_14053a0c0* src);
extern void FUN_141b41e60(BSFixedString_14053a0c0* str);

struct BSFixedString_14053a0c0 {
    ~BSFixedString_14053a0c0() { FUN_141b41e60(this); }
    const char* data;                      
};

struct RefObject_14053a0c0 {
    virtual void Release(int flags) = 0;
    long refCount;                         
};

struct RefPtr_14053a0c0 {
    ~RefPtr_14053a0c0() {
        RefObject_14053a0c0* held = ptr;
        if (held && _InterlockedDecrement(&held->refCount) == 0)
            held->Release(1);
    }
    RefObject_14053a0c0* ptr;              
};

struct PropertyInfo_14053a0c0 {
    BSFixedString_14053a0c0 name;          
    BSFixedString_14053a0c0 unk08;         
    union { uint64_t unk10; struct { uint32_t lo; uint32_t hi; }; };
    uint32_t found;                        
    RefPtr_14053a0c0 unk20;                
    RefPtr_14053a0c0 unk28;                
    uint32_t index;                        
    uint32_t unk34;                        
    BSFixedString_14053a0c0 unk38;         
};

struct ObjectTypeInfo_14053a0c0 {
    virtual void Release(int flags) = 0;
    long refCount;                         
    union { uint64_t unk10; struct { uint32_t lo; uint32_t hi; }; };
    ObjectTypeInfo_14053a0c0* parent;      
};

struct IndexArray_14053a0c0 {
    uint64_t unk00;                        
    uint64_t unk08;                        
    union { uint64_t unk10; struct { uint32_t lo; uint32_t hi; }; };
    uint32_t count;                        
};

struct TypeInfoPtr_14053a0c0 {
    ObjectTypeInfo_14053a0c0* ptr;
    ObjectTypeInfo_14053a0c0* operator->() const { return ptr; }
    ObjectTypeInfo_14053a0c0* get() const { return ptr; }
    operator ObjectTypeInfo_14053a0c0*() const { return ptr; }
};
struct Context_14053a0c0 {
    const char* name;                      
    BSFixedString_14053a0c0* matchName;    
    ObjectTypeInfo_14053a0c0** typeInfo;   
    void* unk18;                           
    void* unk20;                           
    void* unk28;                           
    IndexArray_14053a0c0* unk30;           
    bool* unk38;                           
};

static inline void AssignRef_14053a0c0(RefObject_14053a0c0*& slot, RefObject_14053a0c0* incoming)
{
    RefObject_14053a0c0* previous = slot;
    if (incoming != previous) {
        if (incoming)
            _InterlockedIncrement(&incoming->refCount);
        slot = incoming;
        if (previous && _InterlockedDecrement(&previous->refCount) == 0)
            previous->Release(1);
    }
}

static inline void CopyPropertyInfo_14053a0c0(PropertyInfo_14053a0c0* dest, const PropertyInfo_14053a0c0* src)
{
    FUN_141b41ed0(&dest->name, &src->name);
    FUN_141b41ed0(&dest->unk08, &src->unk08);
    dest->unk10 = src->unk10;
    dest->found = src->found;
    AssignRef_14053a0c0(dest->unk20.ptr, src->unk20.ptr);
    AssignRef_14053a0c0(dest->unk28.ptr, src->unk28.ptr);
    dest->index = src->index;
    dest->unk34 = src->unk34;
    FUN_141b41ed0(&dest->unk38, &src->unk38);
}

enum ForEachResult_14053a0c0 { kStop_14053a0c0 = 0, kContinue_14053a0c0 = 1 };
ForEachResult_14053a0c0 FUN_14053a0c0(Context_14053a0c0* context, BSFixedString_14053a0c0* name)
{
    if (context->name[0] != 0) {
        const char* matchText = FUN_141b41fe0(context->matchName);
        const char* nameText = FUN_141b41fe0(name);
        if (!FUN_141b46ab0(nameText, matchText, 0))
            return kContinue_14053a0c0;
    }

    ObjectTypeInfo_14053a0c0* typeInfo = *context->typeInfo;
    if (typeInfo)
        _InterlockedIncrement(&typeInfo->refCount);

    {
        PropertyInfo_14053a0c0 info;
        FUN_141b41ca0(&info.name);
        FUN_141b41ca0(&info.unk08);
        info.index = 0xFFFFFFFF;
        info.unk10 = 0;
        info.found = 0;
        info.unk34 = 0;
        info.unk20.ptr = 0;
        info.unk28.ptr = 0;
        info.lo = 0;

        if ((DAT_1458d4178 & 1) == 0) {
            DAT_1458d4178 |= 1;
            FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
            FUN_142936bcc(&DAT_142b57d10);
        }
        FUN_141b41d70(&info.unk38, &DAT_1458d4170);

        for (;;) {
            {
                PropertyInfo_14053a0c0 temp;
                PropertyInfo_14053a0c0* result = FUN_1426f3970(typeInfo, &temp, name, true);
                CopyPropertyInfo_14053a0c0(&info, result);
            }

            ObjectTypeInfo_14053a0c0* parent = typeInfo->parent;
            if (parent != typeInfo) {
                ObjectTypeInfo_14053a0c0* previous = typeInfo;
                typeInfo = parent;
                if (parent)
                    _InterlockedIncrement(&parent->refCount);
                if (previous && _InterlockedDecrement(&previous->refCount) == 0)
                    previous->Release(1);
            }
            if (typeInfo == 0 || info.found != 0)
                break;
        }

        if (info.index != -1) {
            FUN_140539ff0(context->unk18);
            uint32_t index = static_cast<uint32_t>(info.index);
            if (FUN_140532e60(context->unk20, context->typeInfo, index, name, context->unk28)) {
                BSFixedString_14053a0c0 variableName;
                FUN_141b41ca0(&variableName);
                if (FUN_1426f4590(*(TypeInfoPtr_14053a0c0*)context->typeInfo, &variableName, index)) {
                    uint32_t slot = FUN_140545e30(context->unk30, &variableName, (void*)&FUN_140532bc0);
                    if (slot < context->unk30->count)
                        FUN_14003ada0(context->unk30, slot, 1);
                }
                *context->unk38 = true;
            }
        }
    }

    if (typeInfo && _InterlockedDecrement(&typeInfo->refCount) == 0)
        typeInfo->Release(1);
    return kContinue_14053a0c0;
}
}   // namespace f4m_14053a0c0

// @f4 0x14053a500
namespace f4m_14053a500 {
struct BSFixedString_14053a500;
struct ObjectTypeInfo_14053a500;
struct PropertyInfo_14053a500;
struct RefObject_14053a500;
struct IndexArray_14053a500;

extern void FUN_141b41ca0(BSFixedString_14053a500* str);
extern void FUN_141b41ed0(BSFixedString_14053a500* dest, const BSFixedString_14053a500* src);
extern const char* FUN_141b41fe0(const BSFixedString_14053a500* str);
extern bool FUN_141b46ab0(const char* candidate, const char* pattern, uint32_t flags);
extern void FUN_142936bcc(void* data);
extern PropertyInfo_14053a500* FUN_1426f3970(ObjectTypeInfo_14053a500* obj, PropertyInfo_14053a500* out,
                                              const BSFixedString_14053a500* name, bool flag);
extern bool FUN_1426f4590(ObjectTypeInfo_14053a500* obj, BSFixedString_14053a500* out, uint32_t index);
extern uint32_t FUN_140545e30(IndexArray_14053a500* array, const BSFixedString_14053a500* name, void* callback);
extern void FUN_140532bc0();
extern void FUN_14003ada0(IndexArray_14053a500* array, uint32_t index, int flag);
extern void FUN_14053a430(void* arg);
extern bool FUN_140532e60(void* arg1, ObjectTypeInfo_14053a500** arg2, uint32_t index,
                          const BSFixedString_14053a500* name, void* arg5);

extern uint32_t DAT_1458d4178;
extern BSFixedString_14053a500 DAT_1458d4170;
extern char DAT_142c4bb83;
extern void* DAT_142b57d10;

extern void FUN_141b41d40(BSFixedString_14053a500* str, const char* text);
extern void FUN_141b41d70(BSFixedString_14053a500* dest, const BSFixedString_14053a500* src);
extern void FUN_141b41e60(BSFixedString_14053a500* str);

struct BSFixedString_14053a500 {
    ~BSFixedString_14053a500() { FUN_141b41e60(this); }
    const char* data;                      
};

struct RefObject_14053a500 {
    virtual void Release(int flags) = 0;
    long refCount;                         
};

struct RefPtr_14053a500 {
    ~RefPtr_14053a500() {
        RefObject_14053a500* held = ptr;
        if (held && _InterlockedDecrement(&held->refCount) == 0)
            held->Release(1);
    }
    RefObject_14053a500* ptr;              
};

struct PropertyInfo_14053a500 {
    BSFixedString_14053a500 name;          
    BSFixedString_14053a500 unk08;         
    union { uint64_t unk10; struct { uint32_t lo; uint32_t hi; }; };
    uint32_t found;                        
    RefPtr_14053a500 unk20;                
    RefPtr_14053a500 unk28;                
    uint32_t index;                        
    uint32_t unk34;                        
    BSFixedString_14053a500 unk38;         
};

struct ObjectTypeInfo_14053a500 {
    virtual void Release(int flags) = 0;
    long refCount;                         
    union { uint64_t unk10; struct { uint32_t lo; uint32_t hi; }; };
    ObjectTypeInfo_14053a500* parent;      
};

struct IndexArray_14053a500 {
    uint64_t unk00;                        
    uint64_t unk08;                        
    union { uint64_t unk10; struct { uint32_t lo; uint32_t hi; }; };
    uint32_t count;                        
};

struct TypeInfoPtr_14053a500 {
    ObjectTypeInfo_14053a500* ptr;
    ObjectTypeInfo_14053a500* operator->() const { return ptr; }
    ObjectTypeInfo_14053a500* get() const { return ptr; }
    operator ObjectTypeInfo_14053a500*() const { return ptr; }
};
struct Context_14053a500 {
    const char* name;                      
    BSFixedString_14053a500* matchName;    
    ObjectTypeInfo_14053a500** typeInfo;   
    void* unk18;                           
    void* unk20;                           
    void* unk28;                           
    IndexArray_14053a500* unk30;           
    bool* unk38;                           
};

static inline void AssignRef_14053a500(RefObject_14053a500*& slot, RefObject_14053a500* incoming)
{
    RefObject_14053a500* previous = slot;
    if (incoming != previous) {
        if (incoming)
            _InterlockedIncrement(&incoming->refCount);
        slot = incoming;
        if (previous && _InterlockedDecrement(&previous->refCount) == 0)
            previous->Release(1);
    }
}

static inline void CopyPropertyInfo_14053a500(PropertyInfo_14053a500* dest, const PropertyInfo_14053a500* src)
{
    FUN_141b41ed0(&dest->name, &src->name);
    FUN_141b41ed0(&dest->unk08, &src->unk08);
    dest->unk10 = src->unk10;
    dest->found = src->found;
    AssignRef_14053a500(dest->unk20.ptr, src->unk20.ptr);
    AssignRef_14053a500(dest->unk28.ptr, src->unk28.ptr);
    dest->index = src->index;
    dest->unk34 = src->unk34;
    FUN_141b41ed0(&dest->unk38, &src->unk38);
}

enum ForEachResult_14053a500 { kStop_14053a500 = 0, kContinue_14053a500 = 1 };
ForEachResult_14053a500 FUN_14053a500(Context_14053a500* context, BSFixedString_14053a500* name)
{
    if (context->name[0] != 0) {
        const char* matchText = FUN_141b41fe0(context->matchName);
        const char* nameText = FUN_141b41fe0(name);
        if (!FUN_141b46ab0(nameText, matchText, 0))
            return kContinue_14053a500;
    }

    ObjectTypeInfo_14053a500* typeInfo = *context->typeInfo;
    if (typeInfo)
        _InterlockedIncrement(&typeInfo->refCount);

    {
        PropertyInfo_14053a500 info;
        FUN_141b41ca0(&info.name);
        FUN_141b41ca0(&info.unk08);
        info.index = 0xFFFFFFFF;
        info.unk10 = 0;
        info.found = 0;
        info.unk34 = 0;
        info.unk20.ptr = 0;
        info.unk28.ptr = 0;
        info.lo = 0;

        if ((DAT_1458d4178 & 1) == 0) {
            DAT_1458d4178 |= 1;
            FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
            FUN_142936bcc(&DAT_142b57d10);
        }
        FUN_141b41d70(&info.unk38, &DAT_1458d4170);

        for (;;) {
            {
                PropertyInfo_14053a500 temp;
                PropertyInfo_14053a500* result = FUN_1426f3970(typeInfo, &temp, name, true);
                CopyPropertyInfo_14053a500(&info, result);
            }

            ObjectTypeInfo_14053a500* parent = typeInfo->parent;
            if (parent != typeInfo) {
                ObjectTypeInfo_14053a500* previous = typeInfo;
                typeInfo = parent;
                if (parent)
                    _InterlockedIncrement(&parent->refCount);
                if (previous && _InterlockedDecrement(&previous->refCount) == 0)
                    previous->Release(1);
            }
            if (typeInfo == 0 || info.found != 0)
                break;
        }

        if (info.index != -1) {
            FUN_14053a430(context->unk18);
            uint32_t index = static_cast<uint32_t>(info.index);
            if (FUN_140532e60(context->unk20, context->typeInfo, index, name, context->unk28)) {
                BSFixedString_14053a500 variableName;
                FUN_141b41ca0(&variableName);
                if (FUN_1426f4590(*(TypeInfoPtr_14053a500*)context->typeInfo, &variableName, index)) {
                    uint32_t slot = FUN_140545e30(context->unk30, &variableName, (void*)&FUN_140532bc0);
                    if (slot < context->unk30->count)
                        FUN_14003ada0(context->unk30, slot, 1);
                }
                *context->unk38 = true;
            }
        }
    }

    if (typeInfo && _InterlockedDecrement(&typeInfo->refCount) == 0)
        typeInfo->Release(1);
    return kContinue_14053a500;
}
}   // namespace f4m_14053a500
