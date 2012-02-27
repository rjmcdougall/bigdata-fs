/* **********************************************************
 * Copyright 2009 VMware, Inc.  All rights reserved. -- VMware Confidential
 * **********************************************************/

/*
 * pageUtil.h --
 *
 *	Utilities on page contents.
 */

#ifndef _PAGE_UTIL_H
#define _PAGE_UTIL_H

#define INCLUDE_ALLOW_VMKERNEL
#define INCLUDE_ALLOW_VMMON
#define INCLUDE_ALLOW_MODULE
#define INCLUDE_ALLOW_VMCORE
#include "includeCheck.h"

#include "vm_basic_defs.h"
#include "vm_basic_types.h"
#include "vm_assert.h"

#ifndef HOSTED_COW_DISABLED
/* 
 * Classes of page contents. We divide all pages into two major groups
 * based on their contents. If contents of a page matches some simple
 * pattern then such a page is called patterned. Otherwise, page contents 
 * as well as the page itself are referred to as complex. In general, pages 
 * that contain some pattern have good temporal and spatial locality, can 
 * be efficiently recognized, tested for matching, and compressed. In 
 * comments below 'a' and 'b' are arbitrary 32-bit words, '0' is 32-bit
 * word of zeros, power notation is used to handle repetitions. E.g. 0^4
 * means four consecutive 32-bit zero words.
 *
 *   Class            Name      Pattern
 *
 *   PC_ZERO          "Z"       "zero page"
 *   PC_WORD5_32      "W5-32"   "0^4 a 0^1019"
 *   PC_WORD5_64      "W5-64"   "0^8 a b 0^1014"
 *   PC_LAST2         "L2"      "0^1022 a b"
 *   PC_PERIOD1       "P1"      "a^1024"
 *   PC_PERIOD2       "P2"      "(a b)^512"
 *   PC_PERIOD4_1_2   "P4-12"   "(a b 0 0)^256"
 *   PC_UNKNOWN       "U"       "unidentified"
 */
#endif /* !HOSTED_COW_DISABLED */

#define DEFINE_PAGE_CLASS \
   MDEF(PC_ZERO,         "Z"      ) \
   MDEF(PC_WORD5_32,     "W5-32"  ) \
   MDEF(PC_WORD5_64,     "W5-64"  ) \
   MDEF(PC_LAST2,        "L2"     ) \
   MDEF(PC_PERIOD1,      "P1"     ) \
   MDEF(PC_PERIOD2,      "P2"     ) \
   MDEF(PC_PERIOD4_1_2,  "P4-12"  ) \
   MDEF(PC_UNKNOWN,      "U"      )

typedef enum PageClass {
#define MDEF(_class, _name) _class,
   DEFINE_PAGE_CLASS
#undef MDEF
   NUM_PAGE_CLASSES
} PageClass;

typedef uint8 PageClassID;


#ifndef HOSTED_COW_DISABLED
/*
 *----------------------------------------------------------------------
 *
 * PageUtil_MatchAlmostZero --
 *
 *      Determines if contents of the page is zero or the page has at most
 *      two non-zero words at some well defined locations. Pages with such 
 *      patterns are good candidates for COW-sharing especially for Windows
 *      guests. Analyzing page data we actually learn more about the page
 *      than if it matches any of the supported "almost zero" patterns or not.
 *      For example, if first N words of a non-zero page are all zeroes, then
 *      the page cannot be periodic with the period less than or equal to N.
 *      Such "extra" knowledge might be useful in shortcutting subsequent
 *      analysis.
 *
 * Results:
 *      Returns identifier of a class to which the page belongs. Sets flag
 *      canBePeriodic to TRUE if page contents can theoretically be periodic 
 *      with the period of 4 or less. Otherwise, sets canBePeriodic to
 *      FALSE.
 *
 * Side effects:
 *      None.
 *
 *----------------------------------------------------------------------
 */

static INLINE PageClassID
PageUtil_MatchAlmostZero(const void *data, Bool *canBePeriodic)
{
   PageClassID classID = PC_UNKNOWN;
   uint64 *w64 = (uint64 *)data;

   if (w64[0] == 0 && w64[1] == 0) {
      uint32 *w32 = (uint32 *)data;
      *canBePeriodic = FALSE;
      if (w32[5] == 0 && w64[3] == 0) {
         if (w32[4] == 0) {
            if (w64[4] == 0) {
               classID = PC_ZERO;
            } else {
               classID = PC_WORD5_64;
            }
         } else if (w64[4] == 0) {
            classID = PC_WORD5_32;
         }
         if (classID != PC_UNKNOWN) {
            unsigned i = 5, n = PAGE_SIZE / sizeof(*w64);
            while (w64[i] == 0 && ++i < n);
            if (i != n) {
               if (i == n - 1 && classID == PC_ZERO) {
                  classID = PC_LAST2;
               } else {
                  classID = PC_UNKNOWN;
               }
            }
         }
      }
   } else {
      *canBePeriodic = TRUE;
   }
   return classID;
}


/*
 *----------------------------------------------------------------------
 *
 * PageUtil_MatchPeriodic --
 *
 *      Determines if page contents is of periodic nature. The unit of
 *      data for comparison is a 32-bit word. Currently we recognize 
 *      periods of 1, 2 and 4. For the period of 4 only pages with at
 *      most 2 different non-zero words are considered (one combination).
 *
 * Results:
 *      Returns identifier of a class to which the page belongs.
 *
 * Side effects:
 *      None.
 *
 *----------------------------------------------------------------------
 */

static INLINE PageClassID
PageUtil_MatchPeriodic(const void *data)
{
   PageClassID classID = PC_UNKNOWN;
   uint64 *w64 = (uint64 *)data;
   unsigned i = 2, n = PAGE_SIZE / sizeof(*w64);

   while (w64[i - 2] == w64[i] && ++i < n);
   if (i == n) {
      if (w64[0] == w64[1]) {
      uint32 *w32 = (uint32 *)data;
         classID = (w32[0] == w32[1] ? PC_PERIOD1 : PC_PERIOD2);
      } else if (w64[1] == 0) {
         classID = PC_PERIOD4_1_2;
      }
   }
   return classID;
}


/*
 *----------------------------------------------------------------------
 *
 * PageUtil_GetPageClass --
 *
 *      Determines if contents of the page matches some simple pattern.
 *
 * Results:
 *      Returns identifier of a class to which the page belongs.
 *
 * Side effects:
 *      None.
 *
 *----------------------------------------------------------------------
 */

static INLINE PageClassID
PageUtil_GetPageClass(const void *data)
{
   Bool canBePeriodic;
   PageClassID classID = PageUtil_MatchAlmostZero(data, &canBePeriodic);
   if (canBePeriodic) {
      ASSERT(classID == PC_UNKNOWN);
      classID = PageUtil_MatchPeriodic(data);
   }
   return classID;
}


/*
 *----------------------------------------------------------------------
 *
 * PageUtil_GetCanonicalData --
 *
 *      Given contents class of a page extracts canonical in-page data
 *      if such a data can fit into 8 bytes. We call in-page data
 *      canonical if it is enough to know that data and contents class
 *      of a page to reconstruct entire page contents. Currently we 
 *      are pessimistic about pages of PC_UNKNOWN class. For such pages
 *      we assume canonical data is the entire page.
 *
 * Results:
 *      Returns canonical data for the page if it fits into 8 bytes,
 *      returns 0 otherwise.
 *
 * Side effects:
 *      None.
 *
 *----------------------------------------------------------------------
 */

static INLINE uint64
PageUtil_GetCanonicalData(const void *data, PageClassID classID)
{
   uint64 key = 0, *buf = (uint64 *)data;

   switch (classID) {
   case PC_ZERO:
      break;
   case PC_WORD5_32:
      key = *(buf + 2);
      break;
   case PC_WORD5_64:
      key = *(buf + 4);
      break;
   case PC_LAST2:
      key = *(buf + 511);
      break;
   case PC_PERIOD1:
      key = (uint64)(*(uint32 *)buf);
      break;
   case PC_PERIOD2:
   case PC_PERIOD4_1_2:
      key = *buf;
      break;
   case PC_UNKNOWN:
      break;
   default: 
      ASSERT_NOT_IMPLEMENTED(FALSE);
   }
   ASSERT(classID == PC_ZERO || classID == PC_UNKNOWN || key != 0);
   return key;
}


/*
 *----------------------------------------------------------------------
 *
 * PageUtil_IsCanonical --
 *
 *      Determines if the contents of a page of a given contents class
 *      can be unambigously described with at most 8 bytes of in-page
 *      data. Such contents class is called canonical.
 *
 * Results:
 *      Returns true if contents class is canonical, returns FALSE
 *      otherwise.
 *
 * Side effects:
 *      None.
 *
 *----------------------------------------------------------------------
 */

static INLINE Bool
PageUtil_IsCanonical(PageClassID classID)
{
   return classID != PC_UNKNOWN;
}
#endif /* !HOSTED_COW_DISABLED */


/*
 *-----------------------------------------------------------------------------
 *
 * PageUtil_IsZeroPage --
 *
 *     Checks if the contents of a page is zero.
 *
 * Results:
 *     Returns TRUE for a zero page, returns FALSE otherwise.
 *
 * Side effects:
 *     None.
 *
 *-----------------------------------------------------------------------------
 */

static INLINE Bool 
PageUtil_IsZeroPage(const void *data) 
{
   uintptr_t *p = (uintptr_t *)data;
   unsigned i, n = PAGE_SIZE / sizeof(uintptr_t);
   for (i = 0; i < n; i++) {
      if (p[i] != 0) {
         return FALSE;
      }
   }
   return TRUE;
}


/*
 *-----------------------------------------------------------------------------
 *
 * PageUtil_ArePagesEqual --
 *
 *     Compare the contents of two memory pages.
 *
 * Results:
 *     TRUE iff the pages are equal.
 *
 * Side effects:
 *     None.
 *
 *-----------------------------------------------------------------------------
 */

static INLINE Bool
PageUtil_ArePagesEqual(const void *data1, const void *data2)
{
   uintptr_t *p1 = (uintptr_t *)data1, *p2 = (uintptr_t *)data2;
   unsigned i, n = PAGE_SIZE / sizeof(uintptr_t);
   for (i = 0; i < n; i++) {
      if (p1[i] != p2[i]) {
         return FALSE;
      }
   }
   return TRUE;
}
#endif
