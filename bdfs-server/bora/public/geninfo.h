/* **********************************************************
 * Copyright (C) 2004 VMware, Inc.
 * All Rights Reserved
 *
 * The output of geninfo.[ch] is processed by
 * $VMTREE/support/scripts/genasminfo.pl.  See the perl script for
 * more detailed comments.
 *
 * **********************************************************/

#if !defined(_GENINFO_H)
#define _GENINFO_H

#define xstr(_s) #_s
#define str(_s) xstr(_s)
#define gensym(_e) XCONC(__, _e)
#define gensym_layout(_e) XCONC(__layout_, _e)

#define SECTION_PREFIX "meta_"
#define SYM_NAME_SIZE 64
#define INVARIANT_SIZE 256
/* FN: this macro creates a field name. */
#define FN(_struct, _field) __##_struct##_##_field

/* INVNUM: this macro generates a name for the invariant section */
#define INVNUM(_text, _line) _text str(_line)
#define GENINV(_line) XCONC(__invariant, _line)

typedef struct Label {
   const char   labelName[SYM_NAME_SIZE];
   const uint64 address;
} Label;

typedef struct ExternalReference {
   const char   varName[SYM_NAME_SIZE];
   const uint64 nBytes;
} ExternalReference;

typedef struct Array {
   const char arrayName[SYM_NAME_SIZE];
   const uint64 size;           /* size, in bytes, for whole array */
   const uint64 elemSize;       /* size, in bytes, for array element */
} Array;

typedef struct TypeSizeInteger {
   const char   typeName[SYM_NAME_SIZE];
   const uint64 value;
} TypeSizeInteger;

typedef struct CPPInteger {
   const char   macroName[SYM_NAME_SIZE];
   const uint64 value;
} CPPInteger;

typedef struct EnumInteger {
   const char   symbolName[SYM_NAME_SIZE];
   const uint64 value;
} EnumInteger;

typedef struct StructField {
   const char   structName[SYM_NAME_SIZE];
   const char   fieldName[SYM_NAME_SIZE];
   const char   exportedAs[SYM_NAME_SIZE];
   const uint64 structSize;
   const uint64 fieldSize;
   const uint64 fieldOffset;
} StructField;

typedef struct Invariant {
   const char   invariantText[INVARIANT_SIZE];
   const uint64 invariantValue;
} Invariant;

typedef struct VMMLayout {
   const char   sectionName[SYM_NAME_SIZE];
   const uint64 sectionStart;
   const uint64 sectionLength;
} VMMLayout;

/* Each item is put into a unique section to avoid padding produced by
 * the compiler.
 */
#define CPP(_expr)                                                          \
   CPPInteger __attribute__((section(SECTION_PREFIX "cpp_uint64_" #_expr))) \
      __##_expr = { #_expr, _expr }

#define ENUM(_expr)                                                               \
   EnumInteger __attribute__((section(SECTION_PREFIX "enum_uint64_" str(_expr)))) \
      gensym(_expr) = { str(_expr), _expr }

#define EXTERNAL(_var)                                                          \
   ExternalReference  __attribute__((section(SECTION_PREFIX "extern_" #_var)))  \
      __##_var = { #_var, sizeof(_var) }

#define FIELD(_struct, _field) FIELD_NAMED(_struct, _field, _struct ## _ ## _field)

#define FIELD_NAMED(_struct, _field, _exported)                                \
   static _struct _exported;                                                    \
   StructField                                                                  \
      __attribute__((section(SECTION_PREFIX "struct_" #_struct "_" #_exported)))\
      FN(_struct, _exported) = { #_struct, #_field, #_exported,                 \
                                 sizeof(_struct),                               \
                                 sizeof(_exported._field),                      \
                                 offsetof(_struct, _field) }

#define TYPESIZE(_typeName)                                                   \
   CPPInteger __attribute__((section(SECTION_PREFIX "typesize_uint64_" #_typeName))) \
      gensym(_typeName) = { #_typeName, sizeof(_typeName) }

#define INVARIANT(_expr)                        \
   Invariant __attribute__((section(SECTION_PREFIX "invariant_" str(__LINE__)))) \
      GENINV(__LINE__) = { #_expr, _expr }

#define ARRAY(_name, _accessor)                                                 \
   Array __attribute__((section(SECTION_PREFIX "array_" #_name)))               \
      gensym(_name) = { #_name, sizeof(_accessor), sizeof(_accessor[0]) }

#define MAKE_LABEL(_label, _address)                                    \
   Label __attribute__((section(SECTION_PREFIX "label_" #_label)))      \
      gensym(_label) = { #_label, _address }

#define ENUM_AS(_expr, _name)                                                \
   EnumInteger __attribute__((section(SECTION_PREFIX "enum_uint64_" _name))) \
      gensym(_expr) = { _name, _expr }

#define FIELD_OFFSET(_struct, _field, _name, _offset)                                      \
   static _struct _struct##_##_name;                                                       \
   StructField                                                                             \
      __attribute__((section(SECTION_PREFIX "struct_" #_struct "_" #_struct "_" #_name)))  \
      FN(_struct, _struct##_##_name) = { #_struct, #_name, #_struct "_" #_name,            \
                                          sizeof _struct##_##_name,                        \
                                          sizeof _struct##_##_name._field,                 \
                                          offsetof(_struct, _field) + _offset }

#define VMM_LAYOUT(_name)                                                    \
   VMMLayout __attribute__((section(SECTION_PREFIX "vmm_layout_" #_name))) \
      gensym_layout(_name) = { #_name, _asm_##_name##_START, _name##_LEN }
#endif
