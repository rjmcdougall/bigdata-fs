/* **********************************************************
 * Copyright 2007 VMware, Inc.  All rights reserved. -- VMware Confidential
 * **********************************************************/

#ifndef _BINLOG_H
#define _BINLOG_H

/*
 * binlog.h --
 *
 * Fast, structured binary logging. This is an alternative to our
 * generic printf-style logging, intended for high-bandwidth API
 * tracing and dumping large structures (like textures) to disk
 * efficiently.
 *
 * The binary logging format is hierarchial and extensible. Every log
 * entry has a beginning and an end, both of which are timestamped.
 * The beginning of a log entry identifies that entry's type using an
 * ASCII string.
 *
 * Log entries may contain:
 *
 *   - Other log entries
 *
 *   - Attrs, typed key-value pairs which may contain any C data type.
 *
 *   - References to external data (such as portions of the SVGA framebuffer)
 *
 *   - Printf-style text messages
 *
 * For user documentation on enabling binary logging and processing
 * the resulting log files, see bora/apps/log-analyzer/README.
 *
 * This file contains only the implementation-independent portions of
 * the binary logging API. All the macros here depend on internal
 * macros implemented by an implementation-dependent header:
 *
 *    - BLOGINT_GET_FLAGS()
 *
 *    - BLOGINT_MSG_VAR((...))
 *
 *    - BLOGINT_MSG_2(fmt, arg1, arg2)
 *
 *    - BLOGINT_BEGIN(tag)
 *
 *    - BLOGINT_END()
 *
 *    - BLOGINT_ATTR(type, name, value, size)
 *
 *    - BLOGINT_FBDATA(offset, width, height, pitch)
 *
 *    - BLOGINT_HIDE_COUNTER()
 *        Must be an lvalue, guaranteed to only be accessed
 *        when BLOG_FLAG_ENABLED is set.
 *
 *    - BLOGINT_STACK_PUSH(string)
 *    - BLOGINT_STACK_POP(string)
 *        Can be used to implement pairing checks for
 *        BLOG_BEGIN/BLOG_END.  The implementation for PUSH should
 *        store 'string' on a stack, and POP should pop an element
 *        from the stack and compare it to 'string'.  If either string
 *        is NULL, the comparison is skipped. If the comparison fails,
 *        there is a pairing error.  If the pairing checks aren't
 *        desired, these macros can be defined as no-ops.
 */

#include "vm_basic_defs.h"


/*
 * Flags to customize the runtime behaviour of the binary logging
 * system.  These flags are set in an implementation-dependent way,
 * and tested using HAS_BLOG_FLAG().
 */

#define BLOG_FLAG_ENABLED           (1 << 0)  /* Master enable flag for binary logging */
#define BLOG_FLAG_ATTRIBUTES        (1 << 1)  /* BLOG_VAR/PTR/etc */
#define BLOG_FLAG_ALWAYS_PANIC      (1 << 2)  /* Panic on code errors */
#define BLOG_FLAG_TEXTURE_CONTENT   (1 << 3)  /* SVGA: Log texture contents */
#define BLOG_FLAG_RT_CONTENT        (1 << 4)  /* SVGA: Log render target contents */
#define BLOG_FLAG_EXEC_CONTENT      (1 << 5)  /* SVGA: Log execute buffer contents */
#define BLOG_FLAG_VMGL              (1 << 6)  /* MKS: Log all vmGL calls */
#define BLOG_FLAG_VMGL_SYNC         (1 << 7)  /* MKS: Make all vmGL calls synchronous */
#define BLOG_FLAG_USAGE_CONTENT     (1 << 8)  /* SVGA: Log all buffers as they're used */
#define BLOG_FLAG_HOSTOPS           (1 << 9)  /* MKS: Logging for 2D hostops */
#define BLOG_FLAG_GDI               (1 << 10) /* SVGA: All GDI commands */
#define BLOG_FLAG_HOST_RT_CONTENT   (1 << 11) /* MKS: Host side RT content logging */

#define BLOG_FLAG_DEFAULTS          (BLOG_FLAG_ENABLED | \
                                     BLOG_FLAG_ATTRIBUTES | \
                                     BLOG_FLAG_TEXTURE_CONTENT | \
                                     BLOG_FLAG_EXEC_CONTENT)

#define BLOG_DEFINE_FLAG_NAMES \
      { "enabled",           BLOG_FLAG_ENABLED }, \
      { "attributes",        BLOG_FLAG_ATTRIBUTES }, \
      { "always-panic",      BLOG_FLAG_ALWAYS_PANIC }, \
      { "texture-content",   BLOG_FLAG_TEXTURE_CONTENT }, \
      { "rt-content",        BLOG_FLAG_RT_CONTENT }, \
      { "exec-content",      BLOG_FLAG_EXEC_CONTENT }, \
      { "vmgl",              BLOG_FLAG_VMGL }, \
      { "vmgl-sync",         BLOG_FLAG_VMGL_SYNC }, \
      { "usage-content",     BLOG_FLAG_USAGE_CONTENT }, \
      { "hostops",           BLOG_FLAG_HOSTOPS }, \
      { "gdi",               BLOG_FLAG_GDI }, \
      { "host-rt-content",   BLOG_FLAG_HOST_RT_CONTENT }, \
      { "defaults",          BLOG_FLAG_DEFAULTS },


/*
 * Debugging macros, conditional both at compile-time and at run-time.
 */

#ifdef VMX86_DEVEL
#define HAS_BLOG_FLAG(name)   (BLOGINT_GET_FLAGS() & BLOG_FLAG_ ## name)
#define DO_BLOG()             (HAS_BLOG_FLAG(ENABLED) && BLOGINT_HIDE_COUNTER() == 0)
#define BLOG_ONLY(x)          if (DO_BLOG()) { x }
#define BLOG_FLAG_ONLY(f,x)   if (DO_BLOG() && HAS_BLOG_FLAG(f)) { x }
#else
#define HAS_BLOG_FLAG(name)   FALSE
#define DO_BLOG()             FALSE
#define BLOG_ONLY(x)
#define BLOG_FLAG_ONLY(f,x)
#endif

#if defined(VMX86_DEVEL) & defined(VMX86_DEBUG)
#define BLOG_STACK_PUSH(x)    BLOGINT_STACK_PUSH(x)
#define BLOG_STACK_POP(x)     BLOGINT_STACK_POP(x)
#else
#define BLOG_STACK_PUSH(x)
#define BLOG_STACK_POP(x)
#endif

/*
 * Begin/end a logging entry. Logging entries typically mark the
 * beginning and end of a function, though they may also mark
 * arbitrary logical blocks within your code. (For example, loop
 * iterations)
 *
 * BLOG_BEGIN/BLOG_BEGIN_FUNC *must* be paired exactly with BLOG_END.
 * Make sure that all return paths will hit BLOG_END.
 *
 * These macros also include calls to the optional BLOGINT_STACK_PUSH
 * and BLOGINT_STACK_POP macros, which can be used to verify the
 * pairing of BLOG_BEGIN_FUNC and BLOG_END. The BLOG_END_ANY() macro
 * is a variant of BLOG_END() which disables the pairing checks.
 *
 * Note that the STACK_PUSH/STACK_POP macros are enabled/disabled at
 * compile-time only. If this build type supports binary logging, the
 * stack verifier will always be enabled. There are two reasons for
 * this:
 *
 *   - It makes BLOG pairing errors detectable on any devel+debug
 *     build, not just while logging is enabled.
 *
 *   - If the stack verifier were enabled/disabled at runtime
 *     (for example, for single-frame capture) the verifier
 *     would detect a mismatch.
 */

#define BLOG_BEGIN(tag)                       \
   do {                                       \
      BLOG_ONLY({                             \
         BLOGINT_BEGIN(#tag);                 \
      });                                     \
      BLOG_STACK_PUSH(NULL);                  \
   } while (0)

#define BLOG_BEGIN_FUNC()                     \
   do {                                       \
      BLOG_ONLY({                             \
         BLOGINT_BEGIN(__FUNCTION__);         \
      });                                     \
      BLOG_STACK_PUSH(__FUNCTION__);          \
   } while (0)

#define BLOG_END()                            \
   do {                                       \
      BLOG_ONLY({                             \
         BLOGINT_END();                       \
      });                                     \
      BLOG_STACK_POP(__FUNCTION__);           \
   } while (0)

#define BLOG_END_ANY()                        \
   do {                                       \
      BLOG_ONLY({                             \
         BLOGINT_END();                       \
      });                                     \
      BLOG_STACK_POP(NULL);                   \
   } while (0)

/*
 * Printf-style logging. This works much like Log(), except it's much
 * faster.  Note that expressions contained herein will not be
 * evaluated if logging is disabled. The log message does not need to
 * have a trailing newline. Multi-line log messages may be supported,
 * depending on the log post-processor.
 *
 * Warning:
 *   Due to limitations in the C preprocessor, the exact arguments
 *   accepted by this macro may be implementation dependant. Currently
 *   this requires 'ppdev' as its first argument in the SVGA driver,
 *   but not in the MKS.
 *
 * Example:
 *   BLOG((ppdev, "There are %d snakes outside", this->numSnakes));
 */

#define BLOG(x)               BLOG_ONLY({ BLOGINT_MSG_VAR(x); })

/*
 * Log an arbitrary typed expression as an attribute, with an
 * arbitrary name.  This can be used to log computed expressions, or
 * to log a value after its type has been coerced. Note that
 * expressions contained herein will not be evaluated if logging is
 * disabled.
 *
 * Example:
 *   BLOG_EXPR(float, pi, 3.14159);
 *   BLOG_EXPR(uint32, bit3, (x >> 3) & 1);
 */
#define BLOG_EXPR(type, name, value)  BLOG_FLAG_ONLY(ATTRIBUTES, { \
                                         type _blog_temp = (value); \
                                         BLOGINT_ATTR(#type, #name, \
                                                      &_blog_temp, \
                                                      sizeof _blog_temp); \
                                      })

/*
 * Log any value that we can take the address of, using its own name.
 * The provided type must match the variable's actual type
 * exactly. Type coersion will not be performed.
 *
 * Example:
 *   BLOG_VAR(uint32, count);
 *   BLOG_VAR(DDSURFACEDESC, *lpDDSD);
 *
 * NB: We could use sizeof(name) instead of sizeof(type) here, but
 *     sizeof(type) will catch typo's in the type name at compile-time.
 */
#define BLOG_VAR(type, name)  BLOG_FLAG_ONLY(ATTRIBUTES, { \
                                 ASSERT_ON_COMPILE(sizeof(type) == sizeof(name)); \
                                 BLOGINT_ATTR(#type, #name, \
                                              &(name), sizeof(type)); \
                              })

/*
 * Log both the value of a pointer and the value of the data it points
 * to.  Note that the variable name itself should be a pointer,
 * whereas the specified type should be the type the pointer points
 * to. This will write two separate attribute log entries. The two
 * groups of log statements are equivalent:
 *
 *   BLOG_VAR(struct foo*, pFoo);
 *   if (pFoo) {
 *      BLOG_VAR(struct foo, *pFoo);
 *   }
 *
 *   BLOG_PTR(struct foo, pFoo);
 */
#define BLOG_PTR(type, name)  BLOG_FLAG_ONLY(ATTRIBUTES, { \
                                 ASSERT_ON_COMPILE(sizeof(type) == sizeof(*(name))); \
                                 BLOGINT_ATTR(#type "*", #name, \
                                              &(name), sizeof(void*)); \
                                 if (name) { \
                                    BLOGINT_ATTR(#type, "*" #name, \
                                                 (name), sizeof(type)); \
                                 } \
                              })

/*
 * Log a variable-sized array. The specified type should be the type
 * of an individual element, not the type of the array itself.
 */
#define BLOG_ARRAY(type, name, numElements) \
                              BLOG_FLAG_ONLY(ATTRIBUTES, { \
                                 BLOGINT_ATTR(#type "[]", #name, \
                                              (name), sizeof(type) * (numElements)); \
                              })

/*
 * Log a fixed-size array. In fact, this is the same as BLOG_VAR
 * except that we know not to use the '&' operator to get the array's
 * address. 'type' should include an array size. For example, "char[5]".
 */
#define BLOG_FIXED_ARRAY(type, name)  BLOG_FLAG_ONLY(ATTRIBUTES, { \
                                         BLOGINT_ATTR(#type, #name, \
                                                      (name), sizeof(type)); \
                                      })

/*
 * Log a rectangular region of framebuffer memory. Width and pitch are
 * both specified in bytes. Note that framebuffer data blocks in the
 * log are not named, so you should ensure that the name of the
 * enclosing log entry is descriptive of this data block. If
 * necessary, BLOG_BEGIN a new entry just for the framebuffer data.
 *
 * Note that the framebuffer data will be compressed by the
 * mksBinlogPlugin.  Logging all-black textures, for example, will use
 * some host CPU time but it won't use much disk space.
 */
#define BLOG_FB_RECT(offset, width, height, pitch) \
                              BLOG_ONLY({ \
                                 BLOGINT_FBDATA((uint32)(offset),\
                                                (width), (height), (pitch)); \
                              })

/*
 * Log a rectangular region of memory.  Just like BLOG_FB_RECT
 * except the memory only needs to be guest addressable.  The
 * memory is copied into the FIFO and can be freed or clobbered
 * immediately after this call.
 */
#define BLOG_BITMAP_ARRAY(base, widthbytes, height, pitch) \
                                      BLOG_FLAG_ONLY(ATTRIBUTES, { \
                                         BLOGINT_BITMAP_ARRAY(#base, (base), \
                                                              widthbytes, \
                                                              height, pitch); \
                                      })
/*
 * Log a linear region of framebuffer memory. The same guidelines as
 * with BLOG_FB_RECT() apply here.
 */
#define BLOG_FB_LINEAR(offset, size)  BLOG_FB_RECT((offset), (size), 1, (size))

/*
 * Generate a log entry that marks a coding error. This is the binlog
 * equivalent to _ASSERT_PANIC() in vm_assert.h. Code errors can be easily
 * flagged by the log viewer, and they all contain a message with source
 * file and line number.
 */
#define BLOG_CODE_ERROR(msg)  BLOG_ONLY({ \
                                 BLOGINT_BEGIN("Binlog_CodeError"); \
                                 BLOGINT_MSG_2("%s:%d " msg, __FILE__, __LINE__); \
                                 BLOGINT_END(); \
                              })

/*
 * Binary logging equivalent to NOT_TESTED.
 */
#define BLOG_NOT_TESTED()     BLOG_CODE_ERROR("NOT_TESTED")

/*
 * Mark a code path which has not been implemented. There are two
 * variants of this- one implying that the path will be implemented
 * someday but hasn't yet, and one implying that it will never be
 * implemented.
 *
 * The codepath in question must still function in a nondestructive
 * way, even if it isn't yet correct. This means that you should
 * still return an error code, free memory, etc. In release builds
 * of course, these macros compile out completely.
 *
 * By default, in developer builds these macros will insert log
 * entries which generate highly visible "code error" warnings in the
 * log viewer. Sometimes you want to panic at this point, to make it
 * easier to attach a debugger. This can be achieved with the
 * ALWAYS_PANIC blog flag.
 *
 * With this flag set, BLOG_NOT_IMPLEMENTED will call NOT_IMPLEMENTED,
 * and BLOG_NOT_YET_IMPLEMENTED will call NOT_YET_IMPLEMENTED. This
 * means BLOG_NOT_IMPLEMENTED will alwaays panic on debug builds, and
 * BLOG_NOT_YET_IMPLEMENTED will panic if compiled with PARANOID set.
 */
#define BLOG_NOT_IMPLEMENTED()      do { \
                                       BLOG_CODE_ERROR("NOT_IMPLEMENTED"); \
                                       DEBUG_ONLY({ \
                                          if (HAS_BLOG_FLAG(ALWAYS_PANIC)) { \
                                             NOT_IMPLEMENTED(); \
                                          } \
                                       }); \
                                    } while (0)

#define BLOG_NOT_YET_IMPLEMENTED()  do { \
                                       BLOG_CODE_ERROR("NOT_YET_IMPLEMENTED"); \
                                       DEBUG_ONLY({ \
                                          if (HAS_BLOG_FLAG(ALWAYS_PANIC)) { \
                                             NOT_YET_IMPLEMENTED(); \
                                          } \
                                       }); \
                                    } while (0)

/*
 * A Binary logging version of ASSERT. Note that the traditional
 * ASSERT should always be used in situations where the error caused
 * memory corruption or is otherwise unrecoverable. This ASSERT should
 * be used for non-fatal programming errors that should only be tested
 * for in debug builds.
 *
 * On failure, these ASSERTs will log a BLOG_CODE_ERROR() and jump to
 * the provided label. As above, blogAlwaysPanic will turn these
 * into traditional ASSERTs which panic on failure.
 */
#define BLOG_ASSERT(label, condition)   DEBUG_ONLY({ \
                                           if (!(condition)) { \
                                              BLOG_CODE_ERROR("ASSERT"); \
                                              if (HAS_BLOG_FLAG(ALWAYS_PANIC)) { \
                                                 ASSERT(0); \
                                              } else { \
                                                 goto label; \
                                              } \
                                           } \
                                        })


/*
 * These two macros allow temporarily disabling the binary logger during
 * a particular execution path. This can be used to mask log output when
 * making very frequent or uninteresting calls to common functions which
 * always write to the log.
 *
 * Calls to BLOG_HIDE() must always be paired with calls to BLOG_SHOW().
 * BLOG_HIDE() can be nested: the log is only actually enabled once an
 * equal number of BLOG_SHOW calls have been made.
 *
 * Note that this macro will only hide BLOGs within this particular
 * implementation of binlog. For example, a BLOG_HIDE in the SVGA driver
 * will not hide BLOG entries written by the MKS.
 */
#define BLOG_HIDE()     DEVEL_ONLY({ \
                           if (HAS_BLOG_FLAG(ENABLED)) { \
                              BLOGINT_HIDE_COUNTER()++; \
                              ASSERT(BLOGINT_HIDE_COUNTER() > 0); \
                           } \
                        })

#define BLOG_SHOW()     DEVEL_ONLY({ \
                           if (HAS_BLOG_FLAG(ENABLED)) { \
                              ASSERT(BLOGINT_HIDE_COUNTER() > 0); \
                              BLOGINT_HIDE_COUNTER()--; \
                           } \
                        })

#endif /* _BINLOG_H */
