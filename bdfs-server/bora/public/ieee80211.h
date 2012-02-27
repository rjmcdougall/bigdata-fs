/* **********************************************************
 * Copyright 2008 VMware, Inc.  All rights reserved.
 * VMware Confidential
 * **********************************************************/

/*
 * ieee80211.h --
 *    
 *    IEEE 802.11 (2007) definitions and utility functions.
 */

#ifndef _IEEE80211_H_
#define _IEEE80211_H_

#include <string.h>
#include "vm_basic_types.h"

#define IEEE80211_ADDR_LEN       6      // address length (section 5.5)
#define IEEE80211_MAX_SSID_LEN   32     // maximum SSID length (section 7.3.2.1)
#define IEEE80211_MSDU_MTU       2304   // maximum data payload (section 6.2.1.1.2)

typedef enum { /* Ieee80211_FrameType: 2 bits */
   IEEE80211_FRAME_TYPE_MGMT = 0,
   IEEE80211_FRAME_TYPE_CTRL,
   IEEE80211_FRAME_TYPE_DATA,
   // reserved: 11b
} Ieee80211_FrameType;

typedef enum { /* Ieee80211_MgmtSubtype: 4 bits */
   IEEE80211_MGMT_SUBTYPE_ASSOC_REQ = 0,
   IEEE80211_MGMT_SUBTYPE_ASSOC_RESP,
   IEEE80211_MGMT_SUBTYPE_REASSOC_REQ,
   IEEE80211_MGMT_SUBTYPE_REASSOC_RESP,
   IEEE80211_MGMT_SUBTYPE_PROBE_REQ,
   IEEE80211_MGMT_SUBTYPE_PROBE_RESP,
   // reserved: 0110b through 0111b
   IEEE80211_MGMT_SUBTYPE_BEACON = 8,
   IEEE80211_MGMT_SUBTYPE_ATIM,
   IEEE80211_MGMT_SUBTYPE_DISASSOC,
   IEEE80211_MGMT_SUBTYPE_AUTH,
   IEEE80211_MGMT_SUBTYPE_DEAUTH,
   IEEE80211_MGMT_SUBTYPE_ACTION,
   // reserved: 1110b through 1111b
} Ieee80211_MgmtSubtype;

typedef enum { /* Ieee80211_CtrlSubtype: 4 bits */
   // reserved: 0000b through 0111b
   IEEE80211_CTRL_SUBTYPE_BLOCK_ACK_REQ = 8,
   IEEE80211_CTRL_SUBTYPE_BLOCK_ACK,
   IEEE80211_CTRL_SUBTYPE_PS_POLL,
   IEEE80211_CTRL_SUBTYPE_RTS,
   IEEE80211_CTRL_SUBTYPE_CTS,
   IEEE80211_CTRL_SUBTYPE_ACK,
   IEEE80211_CTRL_SUBTYPE_CF_END,
   IEEE80211_CTRL_SUBTYPE_CF_END_ACK,
} Ieee80211_CtrlSubtype;

typedef enum { /* Ieee80211_DataSubtype: 4 bits */
   IEEE80211_DATA_SUBTYPE_DATA = 0,
   IEEE80211_DATA_SUBTYPE_DATA_CF_ACK,
   IEEE80211_DATA_SUBTYPE_DATA_CF_POLL,
   IEEE80211_DATA_SUBTYPE_DATA_CF_ACK_POLL,

   IEEE80211_DATA_SUBTYPE_NULL,
   IEEE80211_DATA_SUBTYPE_CF_ACK,
   IEEE80211_DATA_SUBTYPE_CF_POLL,
   IEEE80211_DATA_SUBTYPE_CF_ACK_POLL,

   IEEE80211_DATA_SUBTYPE_QOS,
   IEEE80211_DATA_SUBTYPE_QOS_DATA_CF_ACK,
   IEEE80211_DATA_SUBTYPE_QOS_DATA_CF_POLL,
   IEEE80211_DATA_SUBTYPE_QOS_DATA_CF_ACK_POLL,

   IEEE80211_DATA_SUBTYPE_QOS_NULL,
   // reserved: 1101b
   IEEE80211_DATA_SUBTYPE_QOS_CF_POLL = 14,
   IEEE80211_DATA_SUBTYPE_QOS_CF_ACK_POLL,
} Ieee80211_DataSubtype;

/* data subtype is really a bitmask: */
#define IEEE80211_DATA_SUBTYPE_CF_ACK_BIT  1
#define IEEE80211_DATA_SUBTYPE_CF_POLL_BIT 2
#define IEEE80211_DATA_SUBTYPE_NULL_BIT    4
#define IEEE80211_DATA_SUBTYPE_QOS_BIT     8


/* flags for the capability information field of management frames */
#define IEEE80211_CAP_INFO_FLAG_ESS             0x0001
#define IEEE80211_CAP_INFO_FLAG_IBSS            0x0002
#define IEEE80211_CAP_INFO_FLAG_CF_POLL         0x0004
#define IEEE80211_CAP_INFO_FLAG_CF_POLL_REQ     0x0008
#define IEEE80211_CAP_INFO_FLAG_PRIVACY         0x0010
#define IEEE80211_CAP_INFO_FLAG_SHORT_PREAMBLE  0x0020
#define IEEE80211_CAP_INFO_FLAG_PBCC            0x0040
#define IEEE80211_CAP_INFO_FLAG_AGILITY         0x0080
#define IEEE80211_CAP_INFO_FLAG_SPECTRUM_MGMT   0x0100
#define IEEE80211_CAP_INFO_FLAG_QOS             0x0200
#define IEEE80211_CAP_INFO_FLAG_SHORT_SLOT      0x0400
#define IEEE80211_CAP_INFO_FLAG_APSD            0x0800
#define IEEE80211_CAP_INFO_FLAG_DSSS_OFDM       0x2000
#define IEEE80211_CAP_INFO_FLAG_DELAYED_BA      0x4000
#define IEEE80211_CAP_INFO_FLAG_IMMED_BA        0x8000


/* information element IDs (Table 7-26: Element IDs) */
typedef enum {
   IEEE80211_IE_SSID = 0x00,
   IEEE80211_IE_RATES,
   IEEE80211_IE_FH_PARAM,
   IEEE80211_IE_DS_PARAM,
   IEEE80211_IE_CF_PARAM,
   IEEE80211_IE_TIM,
   IEEE80211_IE_IBSS_PARAM,
   IEEE80211_IE_COUNTRY,
   IEEE80211_IE_HOP_PARAM,
   IEEE80211_IE_HOP_TABLE,
   IEEE80211_IE_REQUEST,
   IEEE80211_IE_BSS_LOAD,
   IEEE80211_IE_EDCA_PARAM,
   IEEE80211_IE_TSPEC,
   IEEE80211_IE_TCLAS,
   IEEE80211_IE_SCHED,
   IEEE80211_IE_CHALLENGE,
   /* reserved: 0x11 through 0x1f */
   IEEE80211_IE_POWER_CONSTRAINT = 0x20,
   IEEE80211_IE_POWER_CAP,
   IEEE80211_IE_TPC_REQ,
   IEEE80211_IE_TPC_REPORT,
   IEEE80211_IE_CHANNELS,
   IEEE80211_IE_CHANNEL_SWITCH,
   IEEE80211_IE_MEASURE_REQ,
   IEEE80211_IE_MEASURE_REPORT,
   IEEE80211_IE_QUIET,
   IEEE80211_IE_IBSS_DFS,
   IEEE80211_IE_ERP_INFO,
   IEEE80211_IE_TS_DELAY,
   IEEE80211_IE_TCLAS_PROCESSING,
   /* reserved: 0x2d */
   IEEE80211_IE_QOS_CAP = 0x2e,
   /* reserved: 0x2f */
   IEEE80211_IE_RSN = 0x30,
   /* reserved: 0x31 */
   IEEE80211_IE_EXT_RATES = 0x32,
   /* reserved: 0x33 - 0x7e */
   IEEE80211_IE_EXT_CAPS = 0x7f,
   /* reserved: 0x80 - 0xdc */
   IEEE80211_IE_VENDOR_SPEC = 0xdd,
   /* reserved: 0xde - 0xff */
} Ieee80211_InfoElemId;


/* association ID (section 7.3.1.8) */
#define IEEE80211_GET_AID(_a)        ((_a) & 0x3fff)

#define IEEE80211_IS_AID_VALID(_a)   (((_a) >> 14) == 3) && \
                                     (IEEE80211_GET_AID(_a) >= 1) && \
                                     (IEEE80211_GET_AID(_a) <= 2007)


/* action IDs (Table 7-24: Category values) */
typedef enum {
   IEEE80211_ACTION_SPEC_MGMT = 0x00,
   IEEE80211_ACTION_QOS,
   IEEE80211_ACTION_DLS,
   IEEE80211_ACTION_BLOCK_ACK,
   /* reserved: 0x04 through 0x7e */
   IEEE80211_ACTION_VENDOR_SPEC = 0x7f,
   /* error: 0x80 through 0xff */
} Ieee80211_ActionId;

/* action error bit (section 7.3.1.11) */
#define IEEE80211_ACTION_ERROR_FLAG 0x80


/* supported rates (section 7.3.2.2) */
#define IEEE80211_GET_RATE(_r)       ((float)((_r) & 0x7f) / 2)

#define IEEE80211_IS_BASIC_RATE(_r)  (((_r) & 0x80) != 0)


/* rsn/wpa IE fields, values, and accessors */
#define IEEE80211_IE_RSN_VERSION             0x0001
#define IEEE80211_IE_WPA_VERSION             0x0001

/* the wpa "OUI" is actually a microsoft OUI with a single-byte type field */
static const uint8 IEEE80211_IE_WPA_OUI[4] = { 0x00, 0x50, 0xf2, 0x01 };
static const uint8 IEEE80211_IE_RSN_OUI[3] = { 0x00, 0x0f, 0xac };

/* rsn/wpa ciphers (section 7.3.2.25.1) */
#define IEEE80211_IE_RSN_CIPHER_EQ_GROUP     0x00
#define IEEE80211_IE_RSN_CIPHER_WEP40        0x01
#define IEEE80211_IE_RSN_CIPHER_TKIP         0x02
#define IEEE80211_IE_RSN_CIPHER_CCMP         0x04
#define IEEE80211_IE_RSN_CIPHER_WEP104       0x05

/* rsn/wpa auth key management (section 7.3.2.25.2) */
#define IEEE80211_IE_RSN_AKM_PMKSA           0x01
#define IEEE80211_IE_RSN_AKM_PSK             0x02

/* rsn capabilities (section 7.3.2.25.3) */
#define IEEE80211_IE_RSN_CAPSF_PREAUTH       0x0001
#define IEEE80211_IE_RSN_CAPSF_NO_PAIR       0x0002
#define IEEE80211_IE_RSN_CAPSF_PEERKEY_EN    0x0200

#define IEEE80211_IE_RSN_CAPS_GET_PTKSA_REPLAY(_x)  (((_x) >> 2) & 0x3)
#define IEEE80211_IE_RSN_CAPS_GET_GTKSA_REPLAY(_x)  (((_x) >> 4) & 0x3)

#define IEEE80211_IE_RSN_CAPS_SET_PTKSA_REPLAY(_x, _v) \
   do { \
      ASSERT((_v) < 4); \
      (_x) |= (((_v) & 0x3) << 2); \
   } while(0)

#define IEEE80211_IE_RSN_CAPS_SET_GTKSA_REPLAY(_x, _v) \
   do { \
      ASSERT((_v) < 4); \
      (_x) |= (((_v) & 0x3) << 4); \
   } while(0)


#define IEEE80211_FRAME_CTRL_VERSION   0

typedef
#include "vmware_pack_begin.h"
struct Ieee80211_FrameCtrl { // 7.1.3.1: Frame Control field
   uint8 version:2;
   uint8 type:2;
   uint8 subtype:4;
   union {
      struct {
         uint8 toDS:1;
         uint8 fromDS:1;
         uint8 moreFrag:1;
         uint8 retry:1;
         uint8 pwrMgmt:1;
         uint8 moreData:1;
         uint8 protect:1;
         uint8 order:1;
      };
      uint8 flags;
   };
}
#include "vmware_pack_end.h"
Ieee80211_FrameCtrl;


typedef
#include "vmware_pack_begin.h"
struct Ieee80211_Header { // 7.1.2: General Frame Format
   Ieee80211_FrameCtrl fc;
   uint16 duration;

   uint8  addr1[IEEE80211_ADDR_LEN];
   uint8  addr2[IEEE80211_ADDR_LEN];
   uint8  addr3[IEEE80211_ADDR_LEN];

   uint16 fragNum:4;
   uint16 seqNum:12;

   // optional field: uint8  addr4[IEEE80211_ADDR_LEN];
   // optional field: uint16 qos;
}
#include "vmware_pack_end.h"
Ieee80211_Header;


typedef
#include "vmware_pack_begin.h"
struct Ieee80211_InfoElem { // 7.3.2: Information Elements
   uint8 id;
   uint8 len;
   /* data here */
}
#include "vmware_pack_end.h"
Ieee80211_InfoElem;

typedef
#include "vmware_pack_begin.h"
struct Ieee80211_FHParam { // 7.3.2.3: FH Parameter Set element
   uint16 dwell;
   uint8  hopSet;
   uint8  hopPattern;
   uint8  hopIndex;
}
#include "vmware_pack_end.h"
Ieee80211_FHParam;

typedef
#include "vmware_pack_begin.h"
struct Ieee80211_DSParam { // 7.3.2.4: DS Parameter Set element
   uint8 channel;
}
#include "vmware_pack_end.h"
Ieee80211_DSParam;

typedef
#include "vmware_pack_begin.h"
struct Ieee80211_CFParam { // 7.3.2.5: CF Paramter Set element
   uint8 cfpCount;
   uint8 cfpPeriod;
   uint16 cfpMaxDuration;
   uint16 cfpDurRemaining;
}
#include "vmware_pack_end.h"
Ieee80211_CFParam;

typedef
#include "vmware_pack_begin.h"
struct Ieee80211_IBSSParam { // 7.3.2.7: IBSS Parameter Set element
   uint16 atimWindow;
}
#include "vmware_pack_end.h"
Ieee80211_IBSSParam;

typedef
#include "vmware_pack_begin.h"
struct Ieee80211_CountryInfoTriplet { // 7.3.2.9: Country information element
   union {
      struct {
         uint8 firstChan;
         uint8 numChans;
         int8 maxTxPower;
      };
      struct {
         uint8 regExtId;
         uint8 regClass;
         uint8 coverageClass;
      };
   };
}
#include "vmware_pack_end.h"
Ieee80211_CountryInfoTriplet;

typedef
#include "vmware_pack_begin.h"
struct Ieee80211_HTCaps {  // 7.3.2.46 HT Capabilities element (11n D1.04)
   uint16 htCaps;
   union {
      uint8  aMpduParams;
      uint8  aMpduMaxRxFactor:2;
      uint8  aMpduDensity:3;
      uint8  aMpduResv:3;
   };
   uint8  mcsSet[16];
   uint16 htExtCaps;
   uint32 txbfCaps;
   uint8  aselCaps;
}
#include "vmware_pack_end.h"
Ieee80211_HTCaps;


/* general-purpose struct for accessing mgmt frame contents */
typedef struct Ieee80211_MgmtBodyInfo {
   /* absolute pointers to the frame body and the first IE */
   uint8 *body;
   uint32 bodyLen;
   Ieee80211_InfoElem *infoElems;
   uint32              infoElemsLen;

   /* static-length fields */
   uint16 authAlg;         // 7.3.1.1:  Authentication Algorithm
   uint16 authSeqNum;      // 7.3.1.2:  Authentication Transaction Seq. Num.
   uint16 beaconInt;       // 7.3.1.3:  Beacon Interval
   uint16 capability;      // 7.3.1.4:  Capability Information
   uint8  currentAp[IEEE80211_ADDR_LEN];  // 7.3.1.5: Current AP Address
   uint16 listenInt;       // 7.3.1.6:  Listen Interval
   uint16 reason;          // 7.3.1.7:  Reason
   uint16 aid;             // 7.3.1.8:  AID
   uint16 status;          // 7.3.1.9:  Status
   uint64 timestamp;       // 7.3.1.10: Timestamp
   uint8  actionId;        // 7.3.1.11: Action
   uint8  dialog;          // 7.3.1.12: Dialog Token
   uint16 dlsTimeout;      // 7.3.1.13: DLS Timeout Value
   uint16 blockAck;        // 7.3.1.14: Block Ack Parameter Set
   uint16 blockAckTimeout; // 7.3.1.15: Block Ack Timeout Value
   uint16 blockAckSeqCtrl; // 7.2.1.7:  Block Ack Request (Figure 7-14)
   uint16 delba;           // 7.3.1.16: DELBA Paramter Set
   uint8  qos;             // 7.3.1.17: QoS Info

   uint8  actionValue;     // 7.4: Action frame format details

   uint8  dstAddr[IEEE80211_ADDR_LEN];  // 7.4.3: DLS Action frame format details
   uint8  srcAddr[IEEE80211_ADDR_LEN];

   uint8  vendorOui[3];    // 7.4.5: Vendor-specific action details
} Ieee80211_MgmtBodyInfo;


typedef enum {
   IEEE80211_BSS_TYPE_UNKNOWN,
   IEEE80211_BSS_TYPE_INFRASTRUCTURE,
   IEEE80211_BSS_TYPE_IBSS,
} Ieee80211_BssType;


#define IEEE80211_RADIOTAP_VERSION 0

#define IEEE80211_RADIOTAP_TYPE_TSFT               0x00000001
#define IEEE80211_RADIOTAP_TYPE_FLAGS              0x00000002
#define IEEE80211_RADIOTAP_TYPE_RATE               0x00000004
#define IEEE80211_RADIOTAP_TYPE_CHANNEL            0x00000008
#define IEEE80211_RADIOTAP_TYPE_FHSS               0x00000010
#define IEEE80211_RADIOTAP_TYPE_DBM_ANTSIGNAL      0x00000020
#define IEEE80211_RADIOTAP_TYPE_DBM_ANTNOISE       0x00000040
#define IEEE80211_RADIOTAP_TYPE_LOCK_QUALITY       0x00000080
#define IEEE80211_RADIOTAP_TYPE_TX_ATTENUATION     0x00000100
#define IEEE80211_RADIOTAP_TYPE_DB_TX_ATTENUATION  0x00000200
#define IEEE80211_RADIOTAP_TYPE_DBM_TX_POWER       0x00000400
#define IEEE80211_RADIOTAP_TYPE_ANTENNA            0x00000800
#define IEEE80211_RADIOTAP_TYPE_DB_ANTSIGNAL       0x00001000
#define IEEE80211_RADIOTAP_TYPE_DB_ANTNOISE        0x00002000
#define IEEE80211_RADIOTAP_TYPE_RX_FLAGS           0x00004000
#define IEEE80211_RADIOTAP_TYPE_TX_FLAGS           0x00008000
#define IEEE80211_RADIOTAP_TYPE_RTS_RETRIES        0x00010000
#define IEEE80211_RADIOTAP_TYPE_DATA_RETRIES       0x00020000
#define IEEE80211_RADIOTAP_TYPE_EXT                0x80000000 

typedef struct
#include "vmware_pack_begin.h"
Ieee80211_RadiotapHeader {
   uint8 version;
   uint8 pad;
   uint16 len;
   uint32 present;
}
#include "vmware_pack_end.h"
Ieee80211_RadiotapHeader;

typedef struct Ieee80211_RadiotapBodyInfo {
   uint32 present;
   struct {
      uint8 cfp:1;
      uint8 shortPreamble:1;
      uint8 wep:1;
      uint8 frag:1;
      uint8 fcs:1;
      uint8 datapad:1;
      uint8 resv:2;
   } flags;
   uint8  rate;
   union {
      uint32 channel;
      struct {
         uint16 chanFreq;
         uint16 chanFlags;
      };
   };
   int8   dbmAntSignal;
   uint8  dbAntSignal;
} Ieee80211_RadiotapBodyInfo;


/*
 *----------------------------------------------------------------------------
 *
 * Ieee80211_GetAddrBssid --
 *
 *      Gets the BSSID from an 802.11 frame.
 *
 * Results:
 *      A pointer to the appropriate address field or NULL.
 *
 * Side effects:
 *      Dereferences frame control field.
 *
 *----------------------------------------------------------------------------
 */

static INLINE uint8 *
Ieee80211_GetAddrBssid(Ieee80211_Header *hdr)
{
   uint8 *addr = NULL;

   switch (hdr->fc.type) {
   case IEEE80211_FRAME_TYPE_MGMT:
      addr = hdr->addr3;
      break; 

   case IEEE80211_FRAME_TYPE_CTRL:
      switch (hdr->fc.subtype) {
      case IEEE80211_CTRL_SUBTYPE_PS_POLL:
         addr = hdr->addr1;
         break;
      case IEEE80211_CTRL_SUBTYPE_CF_END:
      case IEEE80211_CTRL_SUBTYPE_CF_END_ACK:
         addr = hdr->addr2;
         break;
      }
      break;

   case IEEE80211_FRAME_TYPE_DATA:
      if (hdr->fc.toDS && !hdr->fc.fromDS) {
         addr = hdr->addr1;
      } else if (!hdr->fc.toDS && hdr->fc.fromDS) {
         addr = hdr->addr2;
      } else if (!hdr->fc.toDS && !hdr->fc.fromDS) {
         addr = hdr->addr3;
      }
      break;

   default:
      break;
   }

   return addr;
}


/*
 *----------------------------------------------------------------------------
 *
 * Ieee80211_GetAddrDA --
 *
 *      Gets the destination address from an 802.11 frame.
 *
 * Results:
 *      A pointer to the appropriate address field or NULL.
 *
 * Side effects:
 *      Dereferences frame control field.
 *
 *----------------------------------------------------------------------------
 */

static INLINE uint8 *
Ieee80211_GetAddrDA(Ieee80211_Header *hdr)
{
   uint8 *addr = NULL;

   switch (hdr->fc.type) {
   case IEEE80211_FRAME_TYPE_MGMT:
      addr = hdr->addr1;
      break;
   case IEEE80211_FRAME_TYPE_DATA:
      if (!hdr->fc.toDS) {
         addr = hdr->addr1;
      } else {
         addr = hdr->addr3;
      }
      break;
   case IEEE80211_FRAME_TYPE_CTRL:
   default:
      break;
   }

   return addr;
}


/*
 *----------------------------------------------------------------------------
 *
 * Ieee80211_GetAddrSA --
 *
 *      Gets the sender address from an 802.11 frame.
 *
 * Results:
 *      A pointer to the appropriate address field or NULL.
 *
 * Side effects:
 *      Dereferences frame control field.
 *
 *----------------------------------------------------------------------------
 */

static INLINE uint8 *
Ieee80211_GetAddrSA(Ieee80211_Header *hdr)
{
   uint8 *addr = NULL;

   switch (hdr->fc.type) {
   case IEEE80211_FRAME_TYPE_MGMT:
      addr = hdr->addr2;
      break;
   case IEEE80211_FRAME_TYPE_DATA:
      if (!hdr->fc.fromDS) {
         addr = hdr->addr2;
      } else {
         if (!hdr->fc.toDS) {
            addr = hdr->addr3;
         } else {
            /* 4th address always follows frag/seq */
            addr = (uint8 *)&hdr[1];
         }
      } 
      break;
   case IEEE80211_FRAME_TYPE_CTRL:
   default:
      break;
   }

   return addr;
}


/*
 *----------------------------------------------------------------------------
 *
 * Ieee80211_GetAddrRA --
 *
 *      Gets the receiver address from an 802.11 frame.
 *
 * Results:
 *      A pointer to the appropriate address field or NULL.
 *
 * Side effects:
 *      Dereferences frame control field.
 *
 *----------------------------------------------------------------------------
 */

static INLINE uint8 *
Ieee80211_GetAddrRA(Ieee80211_Header *hdr)
{
   return hdr->addr1;
}


/*
 *----------------------------------------------------------------------------
 *
 * Ieee80211_GetAddrTA --
 *
 *      Gets the transmitter address from an 802.11 frame.
 *
 * Results:
 *      A pointer to the appropriate address field or NULL.
 *
 * Side effects:
 *      Dereferences frame control field.
 *
 *----------------------------------------------------------------------------
 */

static INLINE uint8 *
Ieee80211_GetAddrTA(Ieee80211_Header *hdr)
{
   if (hdr->fc.type == IEEE80211_FRAME_TYPE_CTRL &&
       (hdr->fc.subtype == IEEE80211_CTRL_SUBTYPE_CTS ||
        hdr->fc.subtype == IEEE80211_CTRL_SUBTYPE_ACK)) {
      // CTS and ACK frames only have an RA
      return NULL;
   }

   // All other frame formats interpret addr2 as TA.
   return hdr->addr2;
}


/*
 *----------------------------------------------------------------------------
 *
 * Ieee80211_GetBody --
 *
 *      Retrieve pointer to frame body of an 802.11 frame.
 *
 * Results:
 *      Pointer, or NULL if frame has no body.
 *
 * Side effects:
 *      Dereferences frame control field.
 *
 *----------------------------------------------------------------------------
 */

static INLINE uint8 *
Ieee80211_GetBody(Ieee80211_Header *hdr)
{
   uint8 *addr = NULL;

   switch (hdr->fc.type) {
   case IEEE80211_FRAME_TYPE_MGMT:
      addr = (uint8 *)&hdr[1];
      break;

   case IEEE80211_FRAME_TYPE_DATA:
      addr = (uint8 *)&hdr[1];

      if (hdr->fc.fromDS && hdr->fc.toDS) {
         // header has 4th address field
         addr += IEEE80211_ADDR_LEN;
      }
      if (hdr->fc.subtype & IEEE80211_DATA_SUBTYPE_QOS_BIT) {
         // header has 2-byte qos field
         addr += sizeof(uint16);
      }
      break;

   case IEEE80211_FRAME_TYPE_CTRL:
   default:
      break;
   }

   return addr;
}


/*
 *----------------------------------------------------------------------------
 *
 * Ieee80211_GetDataQosField --
 *
 *      Retrieves the QoS field from the header of an 802.11 data frame,
 *      since this field can be in one of two places, depending on how
 *      many addresses it has.
 *
 * Results:
 *      Pointer, or NULL if the frame is of the wrong type.
 *
 * Side effects:
 *      Dereferences frame control field.
 *
 *----------------------------------------------------------------------------
 */

static INLINE uint16 *
Ieee80211_GetDataQosField(Ieee80211_Header *hdr)
{
   uint16 *qos = NULL;

   if (hdr->fc.type == IEEE80211_FRAME_TYPE_DATA) {
      qos = (uint16 *)&hdr[1];

      if (hdr->fc.fromDS && hdr->fc.toDS) {
         // header has 4th address field
         qos = (uint16 *)((uint8 *)qos + IEEE80211_ADDR_LEN);
      }
   }

   return qos;
}

/*
 *----------------------------------------------------------------------------
 *
 * Ieee80211_MgmtGetBodyInfo --
 *
 *      Retrieve static-length elements from a management frame and
 *      pack them into a user-supplied struct for easy access. Also
 *      sets pointers for the frame body and the start of any IEs
 *      that follow.
 *
 *      If function succeeds, all fields applicable to this packet
 *      type will be filled in, and both pointers will be correct.
 *
 *      See sections 7.2.3, 7.3.1, and 7.4.
 *
 * Results:
 *      0 on success, -1 on failure.
 *
 * Side effects:
 *      Dereferences lots of memory. Whole packet should be mapped
 *      in memory before calling this function.
 *
 *----------------------------------------------------------------------------
 */

static INLINE int
Ieee80211_MgmtGetBodyInfo(Ieee80211_Header *hdr,         // IN: frame pointer
                          uint32 len,                    // IN: frame length
                          Ieee80211_MgmtBodyInfo *mgmt)  // OUT: mgmt info
{
   uint32 offset;

   if (len < sizeof(Ieee80211_FrameCtrl)) {
      return -1;
   }

   if (!hdr || !mgmt || hdr->fc.type != IEEE80211_FRAME_TYPE_MGMT) {
      return -1;
   }

   memset(mgmt, 0, sizeof *mgmt);
   mgmt->body = Ieee80211_GetBody(hdr);
   if (!mgmt->body) {
      return -1;
   }

   offset = (uint32)((uint8 *)mgmt->body - (uint8 *)hdr);
   mgmt->bodyLen = len - offset;

#define GET_FIELD(_dst) \
   if (offset + sizeof(_dst) > len) { \
      return -1; \
   } \
   memcpy(&(_dst), (uint8 *)hdr + offset, sizeof(_dst)); \
   offset += sizeof(_dst); \

   switch (hdr->fc.subtype) {

   case IEEE80211_MGMT_SUBTYPE_ASSOC_REQ:
      GET_FIELD(mgmt->capability);
      GET_FIELD(mgmt->listenInt);
      break;

   case IEEE80211_MGMT_SUBTYPE_REASSOC_REQ:
      GET_FIELD(mgmt->capability);
      GET_FIELD(mgmt->listenInt);
      GET_FIELD(mgmt->currentAp);
      break;

   case IEEE80211_MGMT_SUBTYPE_ASSOC_RESP:
   case IEEE80211_MGMT_SUBTYPE_REASSOC_RESP:
      GET_FIELD(mgmt->capability);
      GET_FIELD(mgmt->status);
      GET_FIELD(mgmt->aid);
      break;

   case IEEE80211_MGMT_SUBTYPE_PROBE_RESP:
   case IEEE80211_MGMT_SUBTYPE_BEACON:
      GET_FIELD(mgmt->timestamp);
      GET_FIELD(mgmt->beaconInt);
      GET_FIELD(mgmt->capability);
      break;

   case IEEE80211_MGMT_SUBTYPE_AUTH:
      GET_FIELD(mgmt->authAlg);
      GET_FIELD(mgmt->authSeqNum);
      GET_FIELD(mgmt->status);
      break;

   case IEEE80211_MGMT_SUBTYPE_DISASSOC:
   case IEEE80211_MGMT_SUBTYPE_DEAUTH:
      GET_FIELD(mgmt->reason);
      break;

   case IEEE80211_MGMT_SUBTYPE_ACTION:
      GET_FIELD(mgmt->actionId);

      switch(mgmt->actionId & ~IEEE80211_ACTION_ERROR_FLAG) {
      case IEEE80211_ACTION_SPEC_MGMT: {  // 7.4.1: Spectrum Management action
         GET_FIELD(mgmt->actionValue);
         switch(mgmt->actionValue) {
         case 0:  // measurement request
         case 1:  // measurement response
         case 2:  // tpc request
         case 3:  // tpc response
            GET_FIELD(mgmt->dialog);
            break;
         case 4:  // channel switch announcement
            break;
         default:
            return -1;
         }
         break;
      }
      case IEEE80211_ACTION_QOS: {        // 7.4.2: QoS Action frame details
         GET_FIELD(mgmt->actionValue);
         switch(mgmt->actionValue) {
         case 0:  // addts request
            GET_FIELD(mgmt->dialog);
            break;
         case 1:  // addts response
            GET_FIELD(mgmt->dialog);
            GET_FIELD(mgmt->status);
            break;
         case 2:  // delts

            /*
             * XXX: Table 7-48 suggests that static elem follows IE? If you
             * encounter this assert in the wild, please examine the frame to
             * validate the layout of the frame against the IEEE spec, so we
             * can do the right thing here.
             */

            ASSERT(0);
            GET_FIELD(mgmt->reason);
            break;
         case 3:  // schedule
            break;
         default:
            return -1;
         }
         break;
      }
      case IEEE80211_ACTION_DLS: {        // 7.4.3: DLS Action frame details
         GET_FIELD(mgmt->actionValue);
         switch(mgmt->actionValue) {
         case 0:  // dls request
            GET_FIELD(mgmt->dstAddr);
            GET_FIELD(mgmt->srcAddr);
            GET_FIELD(mgmt->capability);
            GET_FIELD(mgmt->dlsTimeout);
            break;
         case 1:  // dls response
            GET_FIELD(mgmt->status);
            GET_FIELD(mgmt->dstAddr);
            GET_FIELD(mgmt->srcAddr);
            GET_FIELD(mgmt->capability);
            break;
         case 2:  // dls teardown
            GET_FIELD(mgmt->dstAddr);
            GET_FIELD(mgmt->srcAddr);
            GET_FIELD(mgmt->reason);
            break;
         default:
            return -1;
         }
         break;
      }
      case IEEE80211_ACTION_BLOCK_ACK: {  // 7.4.4: Block Ack Action frame details
         GET_FIELD(mgmt->actionValue);
         switch(mgmt->actionValue) {
         case 0:  // addba request
            GET_FIELD(mgmt->dialog);
            GET_FIELD(mgmt->blockAck);
            GET_FIELD(mgmt->blockAckTimeout);
            GET_FIELD(mgmt->blockAckSeqCtrl);
            break;
         case 1:  // addba response
            GET_FIELD(mgmt->dialog);
            GET_FIELD(mgmt->status);
            GET_FIELD(mgmt->blockAck);
            GET_FIELD(mgmt->blockAckTimeout);
            break;
         case 2:  // delba
            GET_FIELD(mgmt->delba);
            GET_FIELD(mgmt->reason);
            break;
         default:
            return -1;
         }
         break;
      }
      case IEEE80211_ACTION_VENDOR_SPEC: { // 7.4.5: Vendor-specific action details
         GET_FIELD(mgmt->actionValue);
         GET_FIELD(mgmt->vendorOui);
         return -1; // IE offset unknown
      }
      default:
         return -1;
      }

   case IEEE80211_MGMT_SUBTYPE_PROBE_REQ:
   case IEEE80211_MGMT_SUBTYPE_ATIM:
      break;
   default:
      return -1;
   }

#undef GET_FIELD

   /* one final length check */
   if (offset > len) {
      return -1;
   }

   mgmt->infoElems = (Ieee80211_InfoElem *)((uint8 *)hdr + offset);
   mgmt->infoElemsLen = len - offset;
   return 0;
}


/*
 *----------------------------------------------------------------------------
 *
 * Ieee80211_ChanToFreq --
 *
 *      Convert an 802.11 channel number to its corresponding 
 *      frequency in MHz.
 *
 *      Shortcomings: JPN 10MHz channels 7, 8, 9, 11 not handled properly,
 *      since these channel numbers do not uniquely identify a band.
 *
 * Results:
 *      The frequency, or 0 on failure.
 *
 * Side effects:
 *      None.
 *
 *----------------------------------------------------------------------------
 */

static INLINE uint16
Ieee80211_ChanToFreq(uint8 channel)
{
   if (channel >= 1 && channel <= 13) {
      /* US, EU, JPN */
      return 2412 + (5 * (channel-1));

   } else if (channel == 14) {
      /* JPN */
      return 2484;

   } else if (channel >= 36 && channel <= 64 && (channel % 4 == 0)) {
      /* US, EU, JPN */
      return 5180 + (5 * (channel-36));

   } else if (channel >= 100 && channel <= 140 && (channel % 4 == 0)) {
      /* US, EU */
      return 5500 + (5 * (channel-100));

   } else if (channel >= 149 && channel <= 165 && (channel % 4 == 1)) {
      /* US */
      return 5745 + (5 * (channel-149));

   } else if (channel >= 183 && channel <= 189 && channel != 186) {
      /* JPN */
      return 4915 + (5 * (channel-183));
   
   } else if (channel == 192 || channel == 196) {
      /* JPN */
      return 4960 + (5 * (channel-192));

   } else if (channel >= 208 && channel <= 216 && (channel % 4 == 0)) {
      /* JPN */
      return 5040 + (5 * (channel-208));
   }

   return 0;
}


/*
 *----------------------------------------------------------------------------
 *
 * Ieee80211_RadiotapGetBodyInfo --
 *
 *      Retrieves metadata from the provided radiotap header, and
 *      puts it into a fixed structure for easy access.
 *
 *      Due to laziness, this function currently only cares about
 *      the fields that have entries in Ieee80211_RadiotapBodyInfo.
 *
 * Results:
 *      0 on success, -1 on failure.
 *
 * Side effects:
 *      None.
 *
 *----------------------------------------------------------------------------
 */

static INLINE int
Ieee80211_RadiotapGetBodyInfo(Ieee80211_RadiotapHeader *hdr,
                              uint32 len,
                              Ieee80211_RadiotapBodyInfo *rtap)
{
   uint32 present;
   uint16 offset;
   uint8 id;
   uint8 rtap_field_len[18] = {8,1,1,4,2,1,1,2,2,2,1,1,1,1,2,2,1,1};

   /* check length */
   if ((len < sizeof *hdr) || (hdr->len > len)) {
      return -1;
   }

   present = rtap->present = hdr->present;
   offset = sizeof *hdr;

   for (id = 0; id < (sizeof rtap_field_len); id++) {
      uint8 *p = (uint8 *)hdr + offset;

      if ((present & (1 << id)) == 0) {
         continue;
      }

      if (offset + rtap_field_len[id] > hdr->len) {
         return -1;
      }

#define RTAP_FIELD_CASE(dst, name) \
      case IEEE80211_RADIOTAP_TYPE_##name: \
         memcpy(&dst, p, rtap_field_len[id]); \
         break;

      switch (1 << id) {
         RTAP_FIELD_CASE(rtap->flags,        FLAGS)
         RTAP_FIELD_CASE(rtap->rate,         RATE)
         RTAP_FIELD_CASE(rtap->channel,      CHANNEL)
         RTAP_FIELD_CASE(rtap->dbmAntSignal, DBM_ANTSIGNAL)
         RTAP_FIELD_CASE(rtap->dbAntSignal,  DB_ANTSIGNAL)
      }

#undef RTAP_FIELD_CASE

      offset = offset + rtap_field_len[id];
      present &= ~(1 << id);
   }

   return 0;
}

#endif // _IEEE80211_H_
