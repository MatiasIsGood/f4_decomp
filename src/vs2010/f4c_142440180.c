/* PCRE 8.21 pcre_try_flipped.c, _pcre_try_flipped (Visual C++ 2010 route, /TC /Ob1).
   byteflip() is the static helper in the same file; named FUN_142440140 so it binds to its game address. */
typedef unsigned long pcre_uint32;
typedef unsigned short pcre_uint16;
typedef unsigned char uschar;

#define MAGIC_NUMBER 0x50435245UL

typedef struct real_pcre {
  pcre_uint32 magic_number;
  pcre_uint32 size;
  pcre_uint32 options;
  pcre_uint16 flags;
  pcre_uint16 dummy1;
  pcre_uint16 top_bracket;
  pcre_uint16 top_backref;
  pcre_uint16 first_byte;
  pcre_uint16 req_byte;
  pcre_uint16 name_table_offset;
  pcre_uint16 name_entry_size;
  pcre_uint16 name_count;
  pcre_uint16 ref_count;
  const unsigned char *tables;
  const unsigned char *nullpad;
} real_pcre;

typedef struct pcre_study_data {
  pcre_uint32 size;
  pcre_uint32 flags;
  uschar start_bits[32];
  pcre_uint32 minlength;
} pcre_study_data;

static unsigned long int
FUN_142440140(unsigned long int value, int n)
{
if (n == 2) return ((value & 0x00ff) << 8) | ((value & 0xff00) >> 8);
return ((value & 0x000000ff) << 24) |
       ((value & 0x0000ff00) <<  8) |
       ((value & 0x00ff0000) >>  8) |
       ((value & 0xff000000) >> 24);
}

real_pcre *
FUN_142440180(const real_pcre *re, real_pcre *internal_re,
  const pcre_study_data *study, pcre_study_data *internal_study)
{
if (FUN_142440140(re->magic_number, sizeof(re->magic_number)) != MAGIC_NUMBER)
  return 0;

*internal_re = *re;
internal_re->size = FUN_142440140(re->size, sizeof(re->size));
internal_re->options = FUN_142440140(re->options, sizeof(re->options));
internal_re->flags = (pcre_uint16)FUN_142440140(re->flags, sizeof(re->flags));
internal_re->top_bracket =
  (pcre_uint16)FUN_142440140(re->top_bracket, sizeof(re->top_bracket));
internal_re->top_backref =
  (pcre_uint16)FUN_142440140(re->top_backref, sizeof(re->top_backref));
internal_re->first_byte =
  (pcre_uint16)FUN_142440140(re->first_byte, sizeof(re->first_byte));
internal_re->req_byte =
  (pcre_uint16)FUN_142440140(re->req_byte, sizeof(re->req_byte));
internal_re->name_table_offset =
  (pcre_uint16)FUN_142440140(re->name_table_offset, sizeof(re->name_table_offset));
internal_re->name_entry_size =
  (pcre_uint16)FUN_142440140(re->name_entry_size, sizeof(re->name_entry_size));
internal_re->name_count =
  (pcre_uint16)FUN_142440140(re->name_count, sizeof(re->name_count));

if (study != 0)
  {
  *internal_study = *study;
  internal_study->size = FUN_142440140(study->size, sizeof(study->size));
  internal_study->flags = FUN_142440140(study->flags, sizeof(study->flags));
  internal_study->minlength = FUN_142440140(study->minlength,
    sizeof(study->minlength));
  }

return internal_re;
}
