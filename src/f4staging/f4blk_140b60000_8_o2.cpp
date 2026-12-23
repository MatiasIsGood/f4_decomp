// src/f4staging/f4blk_140b60000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140b687d0
namespace f4m_140b687d0 {
// Generic value record: object handle, type word with flags, and a data word.
struct GenericValue {
    void* obj;              // +0x00
    unsigned int type;      // +0x08 (low 5 bits: kind, bit 6: refcounted)
    unsigned int pad;       // +0x0c
    void* data;             // +0x10
    char tail[8];           // +0x18
};

extern GenericValue DAT_145a67a80;

static inline bool IsObjectKind(unsigned int t) { return (t & 0x8f) == 0xa; }
static inline bool IsRefcounted(unsigned int t) { return ((t >> 6) & 1) != 0; }

unsigned int FUN_1420a1e60(void* obj, void* data);
void FUN_1420a5b50(void* obj, void* data, unsigned int index, GenericValue* out);
void FUN_1420a8060(void* obj, void* data, const char* name, GenericValue* out, bool isObject);
void FUN_1420d05e0(void* obj, void* data, const char* name, GenericValue* in, bool isObject);
void FUN_1420b9c80(void* obj, GenericValue* value, void* data);

// Walks a generic array; for each element whose filename matches, stores the source value into its dataObj member.
void FUN_140b687d0(const char* name, GenericValue* source)
{
    unsigned int count;
    if ((DAT_145a67a80.type & 0x8f) == 9)
        count = FUN_1420a1e60(DAT_145a67a80.obj, DAT_145a67a80.data);
    else
        count = 0;

    for (unsigned int i = 0; i < count; ++i) {
        GenericValue elem;
        GenericValue field;
        GenericValue member;
        elem.obj = nullptr; elem.type = 0;
        field.obj = nullptr; field.type = 0;
        member.obj = nullptr; member.type = 0;

        FUN_1420a5b50(DAT_145a67a80.obj, DAT_145a67a80.data, i, &elem);
        FUN_1420a8060(elem.obj, elem.data, "filename", &field, IsObjectKind(elem.type));
        void* fieldData = IsRefcounted(field.type) ? *static_cast<void**>(field.data) : field.data;
        if (_stricmp(name, static_cast<const char*>(fieldData)) == 0) {
            FUN_1420a8060(source->obj, source->data, "text", &member, IsObjectKind(source->type));
            FUN_1420d05e0(elem.obj, elem.data, "text", &member, IsObjectKind(elem.type));
            FUN_1420d05e0(elem.obj, elem.data, "dataObj", source, IsObjectKind(elem.type));
        }
        if (IsRefcounted(member.type)) {
            FUN_1420b9c80(member.obj, &member, member.data);
            member.obj = nullptr;
        }
        bool fieldRef = IsRefcounted(field.type);
        member.type = 0;
        if (fieldRef) {
            FUN_1420b9c80(field.obj, &field, field.data);
            field.obj = nullptr;
        }
        bool elemRef = IsRefcounted(elem.type);
        field.type = 0;
        if (elemRef) {
            FUN_1420b9c80(elem.obj, &elem, elem.data);
            elem.obj = nullptr;
        }
    }
}




}   // namespace f4m_140b687d0
