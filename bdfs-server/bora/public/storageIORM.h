/* **********************************************************
 * Copyright 2009 VMware, Inc.  All rights reserved.
 * -- VMware Confidential
 * **********************************************************/

/*
 * storageIORM.h --
 *
 *    This files defines packed structures used to communicate with storage
 *    i/o control (resource manager).
 *
 */
#if !defined (STORAGEIORM_H)
#define STORAGEIORM_H

#include <vm_basic_types.h>
#include <vm_assert.h>

// BEGIN: These parameters need to be in sync with the similar
// paramters used by Storage DRS in VC
// vpx/public/vpxDrmStats.h and vpx/drm/drmStorageIO.cpp
/*
 * BASIL parameters
 *
 * BASIL_K3 is not currently used.
 */
#define BASIL_K1 2
#define BASIL_K2 20
#define BASIL_K3 0.05
#define BASIL_K4 0.4

// This is the worst case OIO capacity assigned to any datastore and
// used when the slope/intercept model predicts a poorer performance
// This can be converted in to a value of slope and intercept using
// SIOC congestion threshold.
// OIO = (congestionThreshold_in_ms - intercept)/slope_in_ms
#define MIN_DATASTORE_CAPACITY_IN_OIO (4)

// This is the default performance assigned to a datastore
// when the device model is not present
// Default SIO capacity for a datastore in IOPS -> slope = 2.0
#define DEFAULT_SIOCAPACITY_IN_IOPS         (500.0)
// Default intercept value for storage device model in SDRS
#define DEFAULT_STORAGE_DEVICE_INTERCEPT    (5.0)

// Worst case bounds on OIO values for vmdk and datastore
#define MAX_OIO_VMDK      (128)
#define MAX_OIO_DATASTORE (1024)
#define MAX_IO_SIZE_BYTES (512*1024)

// END

/*
 * Latency Threshold bounds for SIOC
 */
#define SIOC_MIN_LATENCY_THRESHOLD  5   // lower bound on latency threshold in ms
#define SIOC_MAX_LATENCY_THRESHOLD  100 // upper bound on latency threshold in ms


/*
 * Delay used by client to check if injector is still running after sending
 * a signal to SIOC (seconds).
 */
#define SIOC_INJECTOR_STATE_SLEEP   2

/*
 * Use this structure to pack/unpack uint64 value of
 * VSI_NODE_storage_scsifw_devices_iormEnabled.
 */
typedef struct {
   /*
    * Iorm state: 1 - iorm enabled, 0 - iorm disabled.
    */
   unsigned int _iormEnabled:1;

   /*
    * Latency/congestion threshold (ms)
    */
   unsigned int _latencyThreshold:8;

   unsigned int _resvd:7;

   /*
    * Enable/disable stats collection. 0 => disabled, 1 => enabled.
    */
   unsigned int _statsEnabled:1;

   /*
    * Reserved for the future use
    */
   unsigned long long int _reserved:47;

} __attribute__((packed)) IormStatePacked;


/*
 * Use this structure to pack/unpack uint64 value of
 * VSI_NODE_storage_scsifw_devices_iormInfo.
 */
typedef struct {
   /*
    * Cluster-wide I/O size normalized datastore average latency calculated
    * by I/O RM (100s of microseconds).
    */
   unsigned int _clusterWideNormalizedLatency:18;

   /*
    * Cluster-wide datastore average I/O per second number calculated by
    * IORM.
    */
   unsigned int _clusterWideIops:20;

   /*
    * Reserved for the future use.
    */
   unsigned int _reserved:26;

} __attribute__((packed)) IormInfoPacked;


#endif // STORAGEIORM_H

