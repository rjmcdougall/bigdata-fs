/* ****************************************************************************
 * Copyright 2009 VMware, Inc.  All rights reserved. -- VMware Confidential
 * ****************************************************************************/

/*
 * vmwvaudio.h --
 *
 *      Public interface for the VMware Virtual Audio driver.
 */

#ifndef _VMWVAUDIO_H_
#define _VMWVAUDIO_H_

/*
 * Applications/libraries that includes this header must also
 * #include <winioctl.h>.
 */
#include <Mmreg.h>
#include <Mmsystem.h>
#include "vm_basic_types.h"
#include "vm_basic_defs.h"

/*
 * Version Declarations --
 */
#define AUDIODEVTAP_MAJOR_VERSION	0
#define AUDIODEVTAP_MINOR_VERSION	4

#define AUDIODEVTAP_VERSION		((AUDIODEVTAP_MAJOR_VERSION << 16) | \
					 (AUDIODEVTAP_MINOR_VERSION))

/*
 * The named device handle for user applications.
 */
static const char* AUDIODEVTAP_IOCTL_FILENAME = "\\\\.\\VMWVAudio";

/*
 * Type Declarations --
 */

/* PCM Info */
#define MIN_CHANNELS_PCM             2       /* Min Channels. */
#define MAX_CHANNELS_PCM	     2       /* Max Channels. */
#define MIN_BITS_PER_SAMPLE_PCM      16       /* Min Bits Per Sample. */
#define MAX_BITS_PER_SAMPLE_PCM      16      /* Max Bits Per Sample. */
#define MIN_SAMPLE_RATE              48000    /* Min Sample Rate. */
#define MAX_SAMPLE_RATE              48000   /* Max Sample Rate. */

typedef enum {
   /*
    * 0x0* --
    *      Return status of AudioDevTap Ioctl calls.
    */
   AudioDevTapStatus_Success = 0x00000000,
   AudioDevTapStatus_UnknownError,
   AudioDevTapStatus_InvalidParameter,
   AudioDevTapStatus_InvalidVersion,
   AudioDevTapStatus_InvalidFileHandle,
   AudioDevTapStatus_InvalidDeviceHandle,
   AudioDevTapStatus_InvalidRegistration,
   AudioDevTapStatus_TooManyClients,
   AudioDevTapStatus_NotAttached,

   /*
    * 0x1* --
    *      Status updates related to audio data.
    */
   AudioDevTapStatus_NoChange		= 0x10000000,
   AudioDevTapStatus_FormatChange       = 0x10000001,
   AudioDevTapStatus_MixerChange        = 0x10000002,
   AudioDevTapStatus_BufferOverrun      = 0x10000004,
   AudioDevTapStatus_BufferUnderrun     = 0x10000008,
} AudioDevTapStatus;

#define AUDIODEVTAP_SUCCESS(x) ((x) == AudioDevTapStatus_Success)
#define AUDIODEVTAP_NOCHANGE(x) ((x) == AudioDevTapStatus_NoChange)

/*
 * Structure used to specify the format of the current audio stream, assumed to
 * be WAVE_FORMAT_PCM.
 */
typedef struct AudioDevTapFormat {
   WORD			channels;
   DWORD		samplesPerSec;
   WORD			bitsPerSample;
} AudioDevTapFormat;

/*
 * The AudioDevTapMixer definition.
 */
typedef struct AudioDevTapMixer {
   BOOL  masterMute;
   LONG  masterVolume[MAX_CHANNELS_PCM];
   LONG  masterBass[MAX_CHANNELS_PCM];
   LONG  masterTreble[MAX_CHANNELS_PCM];
} AudioDevTapMixer;

/*
 * The AudioDevTapInfo definition.
 */
typedef struct AudioDevTapInfo {
   AudioDevTapFormat	format;
   AudioDevTapMixer	mixer;
   /*
    * 'len' is the total number of bytes of audio data that follows this header.
    */
   ULONG		len;
   BOOL                 isSilence;
} AudioDevTapInfo;

/*
 * If an "Out" structure is not defined, the ioctl call will return an
 * AudioDevTap specific status code using this struct.
 */
typedef
#include "vmware_pack_begin.h"
struct AudioDevTapIoctlOut {
   AudioDevTapStatus		status;
}
#include "vmware_pack_end.h"
AudioDevTapIoctlOut;

/*
 * Version return struct.
 */
typedef
#include "vmware_pack_begin.h"
struct AudioDevTapVersionOut{
   UINT32		version;
   AudioDevTapStatus	status;
}
#include "vmware_pack_end.h"
AudioDevTapVersionOut;

/*
 * Struct used to register a client when attaching to the device.
 */
typedef
#include "vmware_pack_begin.h"
struct AudioDevTapRegisterIn{
   HANDLE		event; /* Event handle */
}
#include "vmware_pack_end.h"
AudioDevTapRegisterIn;

/*
 * Structure used to read data from the device.  Each Read() Ioctl
 * can contain different AudioDevTapInfo samples.
 */
typedef
#include "vmware_pack_begin.h"
struct AudioDevTapReadOut{
   AudioDevTapStatus	status;		/* Status codes */
   UINT32		numPackets;	/* The number of header/data pairs
                                         * returned. */
   /* Followed by [AudioDevTapInfo:data, AudioDevTapInfo:data:...] */
}
#include "vmware_pack_end.h"
AudioDevTapReadOut;

/*
 * Custom IOCTL's that accompany the common read/write control codes.
 * Use ReadFile and WriteFile() on the device handle to get and put
 * data to the driver.
 */
static const ULONG AUDIODEVTAP_IOCTL_TYPE    = 40000;
static const ULONG AUDIODEVTAP_IOCTL_INDEX   = 0x900;
static const ULONG IO_METHOD		     = METHOD_BUFFERED;

/*
 * Get the current driver version.
 */
#define AUDIODEVTAP_IOCTL_GET_VERSION					\
   CTL_CODE(AUDIODEVTAP_IOCTL_TYPE, AUDIODEVTAP_IOCTL_INDEX,		\
            IO_METHOD, FILE_ANY_ACCESS)

/*
 * Register an event that will be used to notify the application that data is
 * available.
 */
#define AUDIODEVTAP_IOCTL_REGISTER_EVENT				\
   CTL_CODE(AUDIODEVTAP_IOCTL_TYPE, AUDIODEVTAP_IOCTL_INDEX + 1,	\
            IO_METHOD, FILE_ANY_ACCESS)

#endif /* __VMWVAUDIO_H__ */
