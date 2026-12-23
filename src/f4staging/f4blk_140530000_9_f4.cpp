// src/f4staging/f4blk_140530000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140539400
namespace f4m_140539400 {
struct BSFixedString_140539400;
struct ObjectTypeInfo_140539400;
struct PropertyInfo_140539400;
struct RefObject_140539400;
struct IndexArray_140539400;

extern void FUN_141b41ca0(BSFixedString_140539400* str);
extern void FUN_141b41ed0(BSFixedString_140539400* dest, const BSFixedString_140539400* src);
extern const char* FUN_141b41fe0(const BSFixedString_140539400* str);
extern bool FUN_141b46ab0(const char* candidate, const char* pattern, uint32_t flags);
extern void FUN_142936bcc(void* data);
extern PropertyInfo_140539400* FUN_1426f3970(ObjectTypeInfo_140539400* obj, PropertyInfo_140539400* out,
                                              const BSFixedString_140539400* name, bool flag);
extern bool FUN_1426f4590(ObjectTypeInfo_140539400* obj, BSFixedString_140539400* out, uint32_t index);
extern uint32_t FUN_140545e30(IndexArray_140539400* array, const BSFixedString_140539400* name, void* callback);
extern void FUN_140532bc0();
extern void FUN_14003ada0(IndexArray_140539400* array, uint32_t index, int flag);
extern void FUN_140539330(void* arg);
extern bool FUN_140532e60(void* arg1, ObjectTypeInfo_140539400** arg2, uint32_t index,
                          const BSFixedString_140539400* name, void* arg5);

extern uint32_t DAT_1458d4178;
extern BSFixedString_140539400 DAT_1458d4170;
extern char DAT_142c4bb83;
extern void* DAT_142b57d10;

extern void FUN_141b41d40(BSFixedString_140539400* str, const char* text);
extern void FUN_141b41d70(BSFixedString_140539400* dest, const BSFixedString_140539400* src);
extern void FUN_141b41e60(BSFixedString_140539400* str);

struct BSFixedString_140539400 {
    ~BSFixedString_140539400() { FUN_141b41e60(this); }
    const char* data;                      
};

struct RefObject_140539400 {
    virtual void Release(int flags) = 0;
    long refCount;                         
};

struct RefPtr_140539400 {
    ~RefPtr_140539400() {
        RefObject_140539400* held = ptr;
        if (held && _InterlockedDecrement(&held->refCount) == 0)
            held->Release(1);
    }
    RefObject_140539400* ptr;              
};

struct PropertyInfo_140539400 {
    BSFixedString_140539400 name;          
    BSFixedString_140539400 unk08;         
    union { uint64_t unk10; struct { uint32_t lo; uint32_t hi; }; };
    uint32_t found;                        
    RefPtr_140539400 unk20;                
    RefPtr_140539400 unk28;                
    uint32_t index;                        
    uint32_t unk34;                        
    BSFixedString_140539400 unk38;         
};

struct ObjectTypeInfo_140539400 {
    virtual void Release(int flags) = 0;
    long refCount;                         
    union { uint64_t unk10; struct { uint32_t lo; uint32_t hi; }; };
    ObjectTypeInfo_140539400* parent;      
};

struct IndexArray_140539400 {
    uint64_t unk00;                        
    uint64_t unk08;                        
    union { uint64_t unk10; struct { uint32_t lo; uint32_t hi; }; };
    uint32_t count;                        
};

struct TypeInfoPtr_140539400 {
    ObjectTypeInfo_140539400* ptr;
    ObjectTypeInfo_140539400* operator->() const { return ptr; }
    ObjectTypeInfo_140539400* get() const { return ptr; }
    operator ObjectTypeInfo_140539400*() const { return ptr; }
};
struct Context_140539400 {
    const char* name;                      
    BSFixedString_140539400* matchName;    
    ObjectTypeInfo_140539400** typeInfo;   
    void* unk18;                           
    void* unk20;                           
    void* unk28;                           
    IndexArray_140539400* unk30;           
    bool* unk38;                           
};

static inline void AssignRef_140539400(RefObject_140539400*& slot, RefObject_140539400* incoming)
{
    RefObject_140539400* previous = slot;
    if (incoming != previous) {
        if (incoming)
            _InterlockedIncrement(&incoming->refCount);
        slot = incoming;
        if (previous && _InterlockedDecrement(&previous->refCount) == 0)
            previous->Release(1);
    }
}

static inline void CopyPropertyInfo_140539400(PropertyInfo_140539400* dest, const PropertyInfo_140539400* src)
{
    FUN_141b41ed0(&dest->name, &src->name);
    FUN_141b41ed0(&dest->unk08, &src->unk08);
    dest->unk10 = src->unk10;
    dest->found = src->found;
    AssignRef_140539400(dest->unk20.ptr, src->unk20.ptr);
    AssignRef_140539400(dest->unk28.ptr, src->unk28.ptr);
    dest->index = src->index;
    dest->unk34 = src->unk34;
    FUN_141b41ed0(&dest->unk38, &src->unk38);
}

enum ForEachResult_140539400 { kStop_140539400 = 0, kContinue_140539400 = 1 };
ForEachResult_140539400 FUN_140539400(Context_140539400* context, BSFixedString_140539400* name)
{
    if (context->name[0] != 0) {
        const char* matchText = FUN_141b41fe0(context->matchName);
        const char* nameText = FUN_141b41fe0(name);
        if (!FUN_141b46ab0(nameText, matchText, 0))
            return kContinue_140539400;
    }

    ObjectTypeInfo_140539400* typeInfo = *context->typeInfo;
    if (typeInfo)
        _InterlockedIncrement(&typeInfo->refCount);

    {
        PropertyInfo_140539400 info;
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
                PropertyInfo_140539400 temp;
                PropertyInfo_140539400* result = FUN_1426f3970(typeInfo, &temp, name, true);
                CopyPropertyInfo_140539400(&info, result);
            }

            ObjectTypeInfo_140539400* parent = typeInfo->parent;
            if (parent != typeInfo) {
                ObjectTypeInfo_140539400* previous = typeInfo;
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
            FUN_140539330(context->unk18);
            uint32_t index = static_cast<uint32_t>(info.index);
            if (FUN_140532e60(context->unk20, context->typeInfo, index, name, context->unk28)) {
                BSFixedString_140539400 variableName;
                FUN_141b41ca0(&variableName);
                if (FUN_1426f4590(*(TypeInfoPtr_140539400*)context->typeInfo, &variableName, index)) {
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
    return kContinue_140539400;
}
}   // namespace f4m_140539400

// @f4 0x140539840
namespace f4m_140539840 {
struct BSFixedString_140539840;
struct ObjectTypeInfo_140539840;
struct PropertyInfo_140539840;
struct RefObject_140539840;
struct IndexArray_140539840;

extern void FUN_141b41ca0(BSFixedString_140539840* str);
extern void FUN_141b41ed0(BSFixedString_140539840* dest, const BSFixedString_140539840* src);
extern const char* FUN_141b41fe0(const BSFixedString_140539840* str);
extern bool FUN_141b46ab0(const char* candidate, const char* pattern, uint32_t flags);
extern void FUN_142936bcc(void* data);
extern PropertyInfo_140539840* FUN_1426f3970(ObjectTypeInfo_140539840* obj, PropertyInfo_140539840* out,
                                              const BSFixedString_140539840* name, bool flag);
extern bool FUN_1426f4590(ObjectTypeInfo_140539840* obj, BSFixedString_140539840* out, uint32_t index);
extern uint32_t FUN_140545e30(IndexArray_140539840* array, const BSFixedString_140539840* name, void* callback);
extern void FUN_140532bc0();
extern void FUN_14003ada0(IndexArray_140539840* array, uint32_t index, int flag);
extern void FUN_140539770(void* arg);
extern bool FUN_140532e60(void* arg1, ObjectTypeInfo_140539840** arg2, uint32_t index,
                          const BSFixedString_140539840* name, void* arg5);

extern uint32_t DAT_1458d4178;
extern BSFixedString_140539840 DAT_1458d4170;
extern char DAT_142c4bb83;
extern void* DAT_142b57d10;

extern void FUN_141b41d40(BSFixedString_140539840* str, const char* text);
extern void FUN_141b41d70(BSFixedString_140539840* dest, const BSFixedString_140539840* src);
extern void FUN_141b41e60(BSFixedString_140539840* str);

struct BSFixedString_140539840 {
    ~BSFixedString_140539840() { FUN_141b41e60(this); }
    const char* data;                      
};

struct RefObject_140539840 {
    virtual void Release(int flags) = 0;
    long refCount;                         
};

struct RefPtr_140539840 {
    ~RefPtr_140539840() {
        RefObject_140539840* held = ptr;
        if (held && _InterlockedDecrement(&held->refCount) == 0)
            held->Release(1);
    }
    RefObject_140539840* ptr;              
};

struct PropertyInfo_140539840 {
    BSFixedString_140539840 name;          
    BSFixedString_140539840 unk08;         
    union { uint64_t unk10; struct { uint32_t lo; uint32_t hi; }; };
    uint32_t found;                        
    RefPtr_140539840 unk20;                
    RefPtr_140539840 unk28;                
    uint32_t index;                        
    uint32_t unk34;                        
    BSFixedString_140539840 unk38;         
};

struct ObjectTypeInfo_140539840 {
    virtual void Release(int flags) = 0;
    long refCount;                         
    union { uint64_t unk10; struct { uint32_t lo; uint32_t hi; }; };
    ObjectTypeInfo_140539840* parent;      
};

struct IndexArray_140539840 {
    uint64_t unk00;                        
    uint64_t unk08;                        
    union { uint64_t unk10; struct { uint32_t lo; uint32_t hi; }; };
    uint32_t count;                        
};

struct TypeInfoPtr_140539840 {
    ObjectTypeInfo_140539840* ptr;
    ObjectTypeInfo_140539840* operator->() const { return ptr; }
    ObjectTypeInfo_140539840* get() const { return ptr; }
    operator ObjectTypeInfo_140539840*() const { return ptr; }
};
struct Context_140539840 {
    const char* name;                      
    BSFixedString_140539840* matchName;    
    ObjectTypeInfo_140539840** typeInfo;   
    void* unk18;                           
    void* unk20;                           
    void* unk28;                           
    IndexArray_140539840* unk30;           
    bool* unk38;                           
};

static inline void AssignRef_140539840(RefObject_140539840*& slot, RefObject_140539840* incoming)
{
    RefObject_140539840* previous = slot;
    if (incoming != previous) {
        if (incoming)
            _InterlockedIncrement(&incoming->refCount);
        slot = incoming;
        if (previous && _InterlockedDecrement(&previous->refCount) == 0)
            previous->Release(1);
    }
}

static inline void CopyPropertyInfo_140539840(PropertyInfo_140539840* dest, const PropertyInfo_140539840* src)
{
    FUN_141b41ed0(&dest->name, &src->name);
    FUN_141b41ed0(&dest->unk08, &src->unk08);
    dest->unk10 = src->unk10;
    dest->found = src->found;
    AssignRef_140539840(dest->unk20.ptr, src->unk20.ptr);
    AssignRef_140539840(dest->unk28.ptr, src->unk28.ptr);
    dest->index = src->index;
    dest->unk34 = src->unk34;
    FUN_141b41ed0(&dest->unk38, &src->unk38);
}

enum ForEachResult_140539840 { kStop_140539840 = 0, kContinue_140539840 = 1 };
ForEachResult_140539840 FUN_140539840(Context_140539840* context, BSFixedString_140539840* name)
{
    if (context->name[0] != 0) {
        const char* matchText = FUN_141b41fe0(context->matchName);
        const char* nameText = FUN_141b41fe0(name);
        if (!FUN_141b46ab0(nameText, matchText, 0))
            return kContinue_140539840;
    }

    ObjectTypeInfo_140539840* typeInfo = *context->typeInfo;
    if (typeInfo)
        _InterlockedIncrement(&typeInfo->refCount);

    {
        PropertyInfo_140539840 info;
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
                PropertyInfo_140539840 temp;
                PropertyInfo_140539840* result = FUN_1426f3970(typeInfo, &temp, name, true);
                CopyPropertyInfo_140539840(&info, result);
            }

            ObjectTypeInfo_140539840* parent = typeInfo->parent;
            if (parent != typeInfo) {
                ObjectTypeInfo_140539840* previous = typeInfo;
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
            FUN_140539770(context->unk18);
            uint32_t index = static_cast<uint32_t>(info.index);
            if (FUN_140532e60(context->unk20, context->typeInfo, index, name, context->unk28)) {
                BSFixedString_140539840 variableName;
                FUN_141b41ca0(&variableName);
                if (FUN_1426f4590(*(TypeInfoPtr_140539840*)context->typeInfo, &variableName, index)) {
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
    return kContinue_140539840;
}
}   // namespace f4m_140539840

// @f4 0x140539c80
namespace f4m_140539c80 {
struct BSFixedString_140539c80;
struct ObjectTypeInfo_140539c80;
struct PropertyInfo_140539c80;
struct RefObject_140539c80;
struct IndexArray_140539c80;

extern void FUN_141b41ca0(BSFixedString_140539c80* str);
extern void FUN_141b41ed0(BSFixedString_140539c80* dest, const BSFixedString_140539c80* src);
extern const char* FUN_141b41fe0(const BSFixedString_140539c80* str);
extern bool FUN_141b46ab0(const char* candidate, const char* pattern, uint32_t flags);
extern void FUN_142936bcc(void* data);
extern PropertyInfo_140539c80* FUN_1426f3970(ObjectTypeInfo_140539c80* obj, PropertyInfo_140539c80* out,
                                              const BSFixedString_140539c80* name, bool flag);
extern bool FUN_1426f4590(ObjectTypeInfo_140539c80* obj, BSFixedString_140539c80* out, uint32_t index);
extern uint32_t FUN_140545e30(IndexArray_140539c80* array, const BSFixedString_140539c80* name, void* callback);
extern void FUN_140532bc0();
extern void FUN_14003ada0(IndexArray_140539c80* array, uint32_t index, int flag);
extern void FUN_140539bb0(void* arg);
extern bool FUN_140532e60(void* arg1, ObjectTypeInfo_140539c80** arg2, uint32_t index,
                          const BSFixedString_140539c80* name, void* arg5);

extern uint32_t DAT_1458d4178;
extern BSFixedString_140539c80 DAT_1458d4170;
extern char DAT_142c4bb83;
extern void* DAT_142b57d10;

extern void FUN_141b41d40(BSFixedString_140539c80* str, const char* text);
extern void FUN_141b41d70(BSFixedString_140539c80* dest, const BSFixedString_140539c80* src);
extern void FUN_141b41e60(BSFixedString_140539c80* str);

struct BSFixedString_140539c80 {
    ~BSFixedString_140539c80() { FUN_141b41e60(this); }
    const char* data;                      
};

struct RefObject_140539c80 {
    virtual void Release(int flags) = 0;
    long refCount;                         
};

struct RefPtr_140539c80 {
    ~RefPtr_140539c80() {
        RefObject_140539c80* held = ptr;
        if (held && _InterlockedDecrement(&held->refCount) == 0)
            held->Release(1);
    }
    RefObject_140539c80* ptr;              
};

struct PropertyInfo_140539c80 {
    BSFixedString_140539c80 name;          
    BSFixedString_140539c80 unk08;         
    union { uint64_t unk10; struct { uint32_t lo; uint32_t hi; }; };
    uint32_t found;                        
    RefPtr_140539c80 unk20;                
    RefPtr_140539c80 unk28;                
    uint32_t index;                        
    uint32_t unk34;                        
    BSFixedString_140539c80 unk38;         
};

struct ObjectTypeInfo_140539c80 {
    virtual void Release(int flags) = 0;
    long refCount;                         
    union { uint64_t unk10; struct { uint32_t lo; uint32_t hi; }; };
    ObjectTypeInfo_140539c80* parent;      
};

struct IndexArray_140539c80 {
    uint64_t unk00;                        
    uint64_t unk08;                        
    union { uint64_t unk10; struct { uint32_t lo; uint32_t hi; }; };
    uint32_t count;                        
};

struct TypeInfoPtr_140539c80 {
    ObjectTypeInfo_140539c80* ptr;
    ObjectTypeInfo_140539c80* operator->() const { return ptr; }
    ObjectTypeInfo_140539c80* get() const { return ptr; }
    operator ObjectTypeInfo_140539c80*() const { return ptr; }
};
struct Context_140539c80 {
    const char* name;                      
    BSFixedString_140539c80* matchName;    
    ObjectTypeInfo_140539c80** typeInfo;   
    void* unk18;                           
    void* unk20;                           
    void* unk28;                           
    IndexArray_140539c80* unk30;           
    bool* unk38;                           
};

static inline void AssignRef_140539c80(RefObject_140539c80*& slot, RefObject_140539c80* incoming)
{
    RefObject_140539c80* previous = slot;
    if (incoming != previous) {
        if (incoming)
            _InterlockedIncrement(&incoming->refCount);
        slot = incoming;
        if (previous && _InterlockedDecrement(&previous->refCount) == 0)
            previous->Release(1);
    }
}

static inline void CopyPropertyInfo_140539c80(PropertyInfo_140539c80* dest, const PropertyInfo_140539c80* src)
{
    FUN_141b41ed0(&dest->name, &src->name);
    FUN_141b41ed0(&dest->unk08, &src->unk08);
    dest->unk10 = src->unk10;
    dest->found = src->found;
    AssignRef_140539c80(dest->unk20.ptr, src->unk20.ptr);
    AssignRef_140539c80(dest->unk28.ptr, src->unk28.ptr);
    dest->index = src->index;
    dest->unk34 = src->unk34;
    FUN_141b41ed0(&dest->unk38, &src->unk38);
}

enum ForEachResult_140539c80 { kStop_140539c80 = 0, kContinue_140539c80 = 1 };
ForEachResult_140539c80 FUN_140539c80(Context_140539c80* context, BSFixedString_140539c80* name)
{
    if (context->name[0] != 0) {
        const char* matchText = FUN_141b41fe0(context->matchName);
        const char* nameText = FUN_141b41fe0(name);
        if (!FUN_141b46ab0(nameText, matchText, 0))
            return kContinue_140539c80;
    }

    ObjectTypeInfo_140539c80* typeInfo = *context->typeInfo;
    if (typeInfo)
        _InterlockedIncrement(&typeInfo->refCount);

    {
        PropertyInfo_140539c80 info;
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
                PropertyInfo_140539c80 temp;
                PropertyInfo_140539c80* result = FUN_1426f3970(typeInfo, &temp, name, true);
                CopyPropertyInfo_140539c80(&info, result);
            }

            ObjectTypeInfo_140539c80* parent = typeInfo->parent;
            if (parent != typeInfo) {
                ObjectTypeInfo_140539c80* previous = typeInfo;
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
            FUN_140539bb0(context->unk18);
            uint32_t index = static_cast<uint32_t>(info.index);
            if (FUN_140532e60(context->unk20, context->typeInfo, index, name, context->unk28)) {
                BSFixedString_140539c80 variableName;
                FUN_141b41ca0(&variableName);
                if (FUN_1426f4590(*(TypeInfoPtr_140539c80*)context->typeInfo, &variableName, index)) {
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
    return kContinue_140539c80;
}
}   // namespace f4m_140539c80
