/* **********************************************************
 * Copyright 2008 VMware, Inc.  All rights reserved.
 * VMware Confidential
 * **********************************************************/

#ifndef _VNETBRIDGEHINT_H_
#define _VNETBRIDGEHINT_H_

#define INCLUDE_ALLOW_USERLEVEL
#define INCLUDE_ALLOW_MODULE

#include "includeCheck.h"
#include "vm_basic_types.h"

/*
 * Constant values for bridge hints.
 */

#define VNETBH_VERSION                 0x01

/* The ioctl used to update bridge hints takes a uint32 flags argument. */
#define VNETBH_IOCTLF_REBRIDGE         0x0001 // re-bridge after update 

typedef enum {
   VNETBH_HINT_TYPE_INVALID = 0xabcd,
   VNETBH_HINT_TYPE_REQUIRE,
   VNETBH_HINT_TYPE_PROHIBIT,
   VNETBH_HINT_TYPE_AFFINITY,
} VNetBH_HintType;

typedef enum {
   VNETBH_CRITERION_TYPE_INVALID = 0xdcba,
   VNETBH_CRITERION_TYPE_MEDIA,    /* uint16 */
   VNETBH_CRITERION_TYPE_NETWORK,  /* uint16 */
   VNETBH_CRITERION_TYPE_SUBSTR,   /* UTF16 on Windows, UTF8/ANSI elsewhere. */
} VNetBH_CriterionType;

#define VNETBH_MEDIAF_WIRED            0x0001
#define VNETBH_MEDIAF_WIRELESS         0x0002
#define VNETBH_MEDIAF_TEAMED           0x0004
#define VNETBH_MEDIAF_RESERVED         0xFFF8

#define VNETBH_NETF_DEFAULT_GATEWAY    0x0001
#define VNETBH_NETF_RESERVED           0xFFFE

/*
 * Size limitations.
 */

#define VNETBH_MAX_HINTS               32
#define VNETBH_MAX_CRITERIA_PER_HINT   4
#define VNETBH_MAX_CRITERION_SIZE      50

/*
 * Data structures.
 */

typedef void *(*VNetBH_MemAlloc)(size_t n);
typedef void (*VNetBH_MemFree)(void *);

/* vnetlib opts out of bora's /Zp4, but its callers might not */
#ifdef _WIN64
#   pragma pack(push, 16)
#elif defined(_WIN32)
#   pragma pack(push, 8)
#endif

typedef struct VNetBH_Criterion {
   struct VNetBH_Criterion *next;
   VNetBH_CriterionType type;
   union {
      void    *data;
      uint16  *mediaFlags;
      uint16  *netFlags;
#ifdef _WIN32
      WCHAR   *substr;
#else
      char    *substr;
#endif
   };
} VNetBH_Criterion;

typedef struct VNetBH_Hint {
   struct VNetBH_Hint *next;
   VNetBH_HintType type;
   int32 score;
   VNetBH_Criterion *criteria;
} VNetBH_Hint;

typedef struct VNetBH_Set {
   uint32 version;
   VNetBH_MemAlloc memAlloc;
   VNetBH_MemFree memFree;
   VNetBH_Hint *hints;
} VNetBH_Set;

#ifdef _WIN32
#   pragma pack(pop)
#endif

/*
 *----------------------------------------------------------------------------
 *
 * VNetBH_MakeHintSet --
 *
 *      Creates a new hint set. This hint set should be freed using
 *      VNetBH_FreeHintSet().
 *
 * Results:
 *      A pointer to the new struct, or NULL on failure.
 *
 * Side effects:
 *      May allocate memory.
 *
 *----------------------------------------------------------------------------
 */

static INLINE VNetBH_Set *
VNetBH_MakeHintSet(VNetBH_MemAlloc memAlloc,
                   VNetBH_MemFree memFree)
{
   VNetBH_Set *hs;

   if (!memAlloc || !memFree) {
      return NULL;
   }

   hs = (VNetBH_Set *) memAlloc(sizeof *hs);
   if (!hs) {
      return NULL;
   }
   memset(hs, 0, sizeof *hs);

   hs->version = VNETBH_VERSION;
   hs->memAlloc = memAlloc;
   hs->memFree = memFree;

   return hs;
}


/*
 *----------------------------------------------------------------------------
 *
 * VNetBH_MakeHint --
 *
 *      Creates a hint, and adds it to the provided hint set. This hint should
 *      not be freed directly.
 *
 * Results:
 *      A pointer to the new struct, or NULL on failure.
 *
 * Side effects:
 *      May allocate memory.
 *
 *----------------------------------------------------------------------------
 */

static INLINE VNetBH_Hint *
VNetBH_MakeHint(VNetBH_Set *hs,
                VNetBH_HintType type,
                int32 score) 
{
   VNetBH_Hint *h;

   if (!hs) {
      return NULL;
   }

   switch (type) {
      case VNETBH_HINT_TYPE_REQUIRE:
      case VNETBH_HINT_TYPE_PROHIBIT:
         if (score) {
            return NULL;
         }
         break;
      case VNETBH_HINT_TYPE_AFFINITY:
         break;
      default:
         return NULL;
   }

   h = (VNetBH_Hint *) hs->memAlloc(sizeof *h);
   if (!h) {
      return NULL;
   }
   memset(h, 0, sizeof *h);

   h->type = type;
   h->score = score;

   h->next = hs->hints;
   hs->hints = h;
   return h;
}


/*
 *----------------------------------------------------------------------------
 *
 * VNetBH_MakeHintCriterion --
 *
 *      Creates a new criterion, and adds it to the provided hint. This
 *      criterion should not be freed directly.
 *
 * Results:
 *      A pointer to the new struct, or NULL on failure.
 *
 * Side effects:
 *      May allocate memory.
 *
 *----------------------------------------------------------------------------
 */

static INLINE VNetBH_Criterion *
VNetBH_MakeHintCriterion(VNetBH_Set *hs,
                         VNetBH_Hint *h,
                         VNetBH_CriterionType type,
                         size_t length,
                         const void *data)
{
   VNetBH_Criterion *hc;

   if (!hs || !h || (length && !data)) {
      return NULL;
   }

   switch (type) {
      case VNETBH_CRITERION_TYPE_MEDIA:
         if (length != sizeof *hc->mediaFlags) {
            return NULL;
         }
         break;
      case VNETBH_CRITERION_TYPE_NETWORK:
         if (length != sizeof *hc->netFlags) {
            return NULL;
         }
         break;
      case VNETBH_CRITERION_TYPE_SUBSTR:
      {
         size_t i;
#ifdef _WIN32
         WCHAR *str = (WCHAR *)data;
#else
         char *str = (char *)data;
#endif

         /* Length should be an integral multiple of character width. */
         if (length % sizeof *str) {
            return NULL;
         }

         /* String should be NULL-terminated. */
         for (i = 0; (i < length) && str[i]; i++);
         if (str[i]) {
            return NULL;
         }

         break;
      }
      default:
         return NULL;
   }

   hc = (VNetBH_Criterion *) hs->memAlloc(sizeof *hc);
   if (!hc) {
      return NULL;
   }
   memset(hc, 0, sizeof *hc);

   hc->type = type;
   if (length) {
      hc->data = hs->memAlloc(length);
      if (!hc->data) {
         hs->memFree(hc);
         return NULL;
      }
      memcpy(hc->data, data, length);
   }

   hc->next = h->criteria;
   h->criteria = hc;
   return hc;
}


/*
 *----------------------------------------------------------------------------
 *
 * VNetBH_FreeHintSet --
 *
 *      Frees a hint set and all its constituent hints and criteria. If NULL is
 *      passed, the function will return immediately.
 *
 * Results:
 *      None.
 *
 * Side effects:
 *      May free memory.
 *
 *----------------------------------------------------------------------------
 */

static INLINE void 
VNetBH_FreeHintSet(VNetBH_Set *hs)  // IN: hint set to free.
{
   VNetBH_Hint *h;
   VNetBH_Criterion *hc;

   if (!hs) {
      return;
   }

   for (h = hs->hints; h; h = hs->hints) {
      hs->hints = h->next;
      for (hc = h->criteria; hc; hc = h->criteria) {
         h->criteria = hc->next;
         if (hc->data) {
            hs->memFree(hc->data);
         }
         hs->memFree(hc);
      }
      hs->memFree(h);
   }
   hs->memFree(hs);
}


/*
 *----------------------------------------------------------------------------
 *
 * VNetBH_FreeHint --
 *
 *      Removes a hint and all its constituent criteria from its parent hint
 *      set. The function will not do anything useful unless the hint set is
 *      the parent of this hint (ie, the hint is contained in the hint set's
 *      hint list).
 *
 * Results:
 *      None.
 *
 * Side effects:
 *      May free memory.
 *
 *----------------------------------------------------------------------------
 */

static INLINE void 
VNetBH_FreeHint(VNetBH_Set *hs,  // IN: parent hint set.
                VNetBH_Hint *h)  // IN: hint to free.
{
   VNetBH_Hint **prevPtr;
   VNetBH_Criterion *hc;

   if (!hs || !h) {
      return;
   }

   /* Remove this hint from the set, or return if not found. */
   prevPtr = &hs->hints;
   while (*prevPtr != h) {
      if (!*prevPtr) {
         return;
      }
      prevPtr = &(*prevPtr)->next;
   }
   *prevPtr = h->next;

   /* Free memory. */
   for (hc = h->criteria; hc; hc = h->criteria) {
      h->criteria = hc->next;
      if (hc->data) {
         hs->memFree(hc->data);
      }
      hs->memFree(hc);
   }
   hs->memFree(h);
}


/*
 *----------------------------------------------------------------------------
 *
 * VNetBH_FreeHintCriterion --
 *
 *      Removes a hint criterion from its parent hint and frees the memory
 *      allocated for it. The function will not do anything useful unless the
 *      hint is the parent of this criterion (ie, the criterion is contained in
 *      the hint's criteria list).
 *
 * Results:
 *      None.
 *
 * Side effects:
 *      May free memory.
 *
 *----------------------------------------------------------------------------
 */

static INLINE void 
VNetBH_FreeHintCriterion(VNetBH_Set *hs,        // IN: parent hint set.
                         VNetBH_Hint *h,        // IN: parent hint.
                         VNetBH_Criterion *hc)  // IN: criterion to free.
{
   VNetBH_Criterion **prevPtr;

   if (!hs || !h || !hc) {
      return;
   }

   /* Remove this criterion from the hint, or return if not found. */
   prevPtr = &h->criteria;
   while (*prevPtr != hc) {
      if (!*prevPtr) { 
         return;
      }
      prevPtr = &(*prevPtr)->next;
   }
   *prevPtr = hc->next;

   /* Free memory. */
   if (hc->data) {
      hs->memFree(hc->data);
   }
   hs->memFree(hc);
}

#endif // _VNETBRIDGEHINT_H_
