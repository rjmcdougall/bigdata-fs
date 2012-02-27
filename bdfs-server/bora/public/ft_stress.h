/* **********************************************************
 * Copyright 2007 VMware, Inc.  All rights reserved. -- VMware Confidential
 * **********************************************************/

/*
 * ft_stress.h 
 *
 *	FT stress options.
 */

#ifndef _FT_STRESS_H
#define _FT_STRESS_H

#define INCLUDE_ALLOW_VMKERNEL
#define INCLUDE_ALLOW_VMCORE
#include "includeCheck.h"

/********************************************************************
 * 
 * Normal operation.
 *
 ********************************************************************/
/*
 * Fail GetNextLogEntry in the vmkstatelogger module after N seconds.
 *
 * Set stress option on the backup or primary.
 *
 * PRIMARY: Goes live
 * BACKUP:  Go live or VM panic if not at golive point.
 */
#define FT_STRESS_GET_NEXT_LOG_ENTRY			1

/*
 * Declare other host dead in the vmkstatelogger module after N seconds.
 *
 * Set stress option on the backup or primary.
 *
 * PRIMARY: Goes live
 * BACKUP:  Goes live
 */
#define FT_STRESS_DECLARE_OTHER_HOST_DEAD		2

/*
 * Fail backup connecting to primary.
 * 
 * Set stress option on the backup.
 *
 * PRIMARY: Goes live
 * BACKUP:  Suicide
 */
#define FT_STRESS_BACKUP_CONNECT			3

/* 
 * Ack read fails after N seconds.
 *
 * Set stress option on the primary.
 *
 * PRIMARY: Goes live
 * BACKUP:  Suicide
 */
#define FT_STRESS_ACK_READ_ERROR			4

/* 
 * No acks from backup after N seconds.
 *
 * Set stress option on the primary.
 *
 * PRIMARY: Goes live
 * BACKUP:  Suicide
 */
#define FT_STRESS_ACK_READ_TIMEOUT			5

/*
 * No log messages from primary after N seconds.
 * 
 * Set stress option on the primary.
 *
 * PRIMARY: Suicide
 * BACKUP:  Goes live
 */
#define FT_STRESS_PRIMARY_NO_LOGS			6

/********************************************************************
 * 
 * Primary migration.
 *
 ********************************************************************/

/*
 * Backup fails during the pre-copy phase of a primary migration.
 * 
 * Set stress option the primary.
 *
 * PRIMARY: Abort migration, go live
 * BACKUP:  Suicide
 */
#define FT_STRESS_BACKUP_FAIL_ON_PRE_COPY		7

/*
 * Backup fails during the checkpoint phase of a primary migration.
 *
 * Set stress option on the primary.
 *
 * PRIMARY: Continue migration, go live on other side.
 * BACKUP:  Suicide
 */
#define FT_STRESS_BACKUP_FAIL_ON_CPT			8


/********************************************************************
 * 
 * Backup migration.
 *
 ********************************************************************/

/*
 * Primary fails during the pre-copy phase of a backup migration.
 * 
 * Set stress option on the backup.
 *
 * PRIMARY: Suicide
 * BACKUP:  Abort migration, goes live
 */
#define FT_STRESS_PRIMARY_FAIL_ON_PRE_COPY		9

/********************************************************************
 * 
 * Primary and backup migration.
 *
 ********************************************************************/

/*
 * Primary fails during reconnect.
 *
 * Set stress option on the primary.
 *
 * PRIMARY: Suicide
 * BACKUP:  Go live
 */
#define FT_STRESS_PRIMARY_FAIL_ON_RECONNECT		10

/*
 * Backup fails during reconnect.
 *
 * Set stress option on the backup.
 *
 *  PRIMARY: Goes live
 *  BACKUP:  Suicide
 */
#define FT_STRESS_BACKUP_FAIL_ON_RECONNECT		11

/*
 * Migration fails during pre-copy
 * 
 * For primary migration, set stress option on the primary.
 * For backup migration, set stress option on the primary. 
 *
 * PRIMARY: Continue logging
 * BACKUP:  Continue replaying
 */
#define FT_STRESS_FAIL_PRE_COPY				12

/*
 * Migration on source fails immediately during checkpoint
 * 
 * For primary migration, set stress option on the primary.
 *
 * PRIMARY: Continue logging, backup timeouts lowered
 * BACKUP:  Continue logging
 *
 * For backup migration, set stress option on the backup. 
 *
 * PRIMARY: Suicide
 * BACKUP: Goes live
 */
#define FT_STRESS_FAIL_CPT_FAST				13

/*
 * Migration on source fails during checkpoint in more than N seconds where is
 * larger than the connection and logging timeouts.
 *
 * For primary migration, set stress option on the primary
 *
 * PRIMARY: Suicide
 * BACKUP:  Goes live
 *
 * For backup migration, set stress option on the backup.
 *
 * PRIMARY: Goes live
 * BACKUP: Suicide
 */
#define FT_STRESS_FAIL_CPT_SLOW				14

/*
 * Migration takes too long (more than N seconds)
 *
 * For primary set stress option on the primary.
 *
 * PRIMARY: Suicide on other side
 * BACKUP:  Goes live
 *
 * For backup set stress option on the backup
 *
 * PRIMARY: Goes live
 * BACKUP: Suicide on source side because backup can't resume from checkpoint
 */
#define FT_STRESS_MIG_SLOW				15

/*
 * Corrupt the log being read by the backup.
 *
 * Applies only to backup -- set stress option on the backup only
 *
 * BACKUP: Goes live
 */
#define FT_STRESS_INVALID_LOG_ENTRY			16

/*
 * Command fails on the backup while it succeeded on the primary (every N
 * seconds), command is reissued
 *
 * Applies only to backup, set stress option on the backup
 *
 * BACKUP: Command that succeeded on the primary is reissued on the secondary
 */
#define FT_STRESS_BACKUP_FAIL_COMMAND			17

/*
 * Backup gets EOF in the middle of a log-read-data entry.
 *
 * Applies only to backup, set stress option on the backup
 *
 * BACKUP: Goes live, continues correctly.
 */
#define FT_STRESS_BACKUP_TRUNCATED_READ_DATA		18

/*
 * Primary/Backup sleeps N microseconds on GetNextLogEntry every time 
 * canBlock is set to TRUE.
 *
 * PRIMARY: Logs slowly.
 * BACKUP: Replays slowly.
 * 
 */
#define FT_STRESS_CANBLOCK_WILL_SLEEP                   19

/*
 * Command fails on the primary (every N seconds).
 *
 * Applies only to primary, set stress option on the primary
 *
 * PRIMARY: For reads, the data written to memory is logged and used
 * by the backup.  For writes with non-shared disk, the IO is reissued
 * until it succeeds.
 */
#define FT_STRESS_PRIMARY_FAIL_COMMAND			20


#endif

